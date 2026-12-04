#include "DataManager.h"
#include <fstream>

#include "../Order/Order.h"
#include "../Table/Table.h"

/*
 * TODO: Create collection class to avoid repetitive behaviour and make sure that we dont need to write exactly same functions for different types
 * That means that Table, Product, Order classes are eventually going to have the same parameters, such as ids, names, addition and remove functions, find by id, etc.
 */
using json = nlohmann::json;

namespace {
    template<typename T>
    json sectionToJson(const Collection<T> &collection) {
        json items = json::array();
        for (const auto &item: collection.all()) {
            items.push_back(item.toJson());
        }
        return {{"next_id", collection.nextId()}, {"items", std::move(items)}};
    }

    template<typename T>
    std::expected<void, DataError> sectionFromJson(const json &root, const char *key, Collection<T> &out) {
        if (!root.contains(key)) {
            return std::unexpected(DataError::MissingKey);
        }

        const json &section = root[key];
        if (!section.is_object() || !section.contains("items")) {
            return std::unexpected(DataError::MissingKey);
        }
        if (!section["items"].is_array()) {
            return std::unexpected(DataError::WrongType);
        }

        std::vector<T> items;
        for (const auto &j: section["items"]) {
            auto item = T::fromJson(j);
            if (!item)
                return std::unexpected(item.error());
            items.push_back(std::move(*item));
        }

        uint64_t savedNext = 1;
        if (section.contains("next_id") && section["next_id"].is_number_unsigned())
            savedNext = section["next_id"].get<uint64_t>();

        return out.restore(std::move(items), savedNext);
    }
}


std::expected<uint64_t, DataError> DataManager::placeOrder(uint64_t tableId, const std::vector<OrderLine> &lines) {
    if (!tables.findById(tableId))
        return std::unexpected(DataError::NotFound);

    std::vector<OrderItem> items;
    for (const auto &line: lines) {
        const Product *p = products.findById(line.productId);
        if (!p)
            return std::unexpected(DataError::NotFound);
        items.push_back(
            {
                .productId = p->id(),
                .quantity = line.quantity,
                .unitPrice = p->unitPrice()
            });
    }

    return orders.add([&](uint64_t id) {
        return Order::create(id, tableId, OrderStatus::Open, items);
    });
}

std::vector<const Order *> DataManager::openOrders() const {
    return orders.findAll([](const Order &o) {
        return o.status() == OrderStatus::Open;
    });
}

std::vector<const Order *> DataManager::ordersForTable(uint64_t tableId) const {
    std::vector<const Order*> result;
    for (const Order& o : orders.all()) {
        if (o.tableId() == tableId)
            result.push_back(&o);
    }
    return result;
}

const Order *DataManager::openOrderForTable(uint64_t tableId) const {
    for (const Order& o : orders.all()) {
        if (o.tableId() == tableId && o.status() == OrderStatus::Open)
            return &o;
    }
    return nullptr;
}

std::expected<TableSummary, DataError> DataManager::tableSummary(uint64_t tableId) const {
    if (tables.findById(tableId) == nullptr)
        return std::unexpected(DataError::NotFound);

    TableSummary summary;
    summary.tableId = tableId;

    for (const Order& o : orders.all()) {
        if (o.tableId() != tableId || o.status() != OrderStatus::Open)
            continue;

        for (const OrderItem& item : o.items()) {
            TableLine line;
            line.orderId = o.id();
            line.quantity = item.quantity;
            line.unitPrice = item.unitPrice;
            line.lineTotal = static_cast<uint64_t>(item.quantity) * item.unitPrice;

            const Product* p = products.findById(item.productId);
            if (p != nullptr)
                line.productName = p->name();
            else
                line.productName = "(deleted product)";

            summary.lines.push_back(line);
            summary.total += line.lineTotal;
        }
    }
    return summary;
}

std::expected<uint64_t, DataError> DataManager::addToTable(uint64_t tableId, const std::vector<OrderLine> &lines) {
    if (!tables.findById(tableId))
        return std::unexpected(DataError::NotFound);
    if (lines.empty())
        return std::unexpected(DataError::EmptyOrder);

    // Validation
    std::vector<OrderItem> items;
    for (const auto &line: lines) {
        if (line.quantity == 0)
            return std::unexpected(DataError::InvalidQuantity);
        const Product *product = products.findById(line.productId);
        if (!product)
            return std::unexpected(DataError::NotFound);
        items.push_back({product->id(), line.quantity, product->unitPrice()});
    }

    uint64_t existingId = 0;
    if (const Order *open = openOrderForTable(tableId))
        existingId = open->id();

    if (existingId != 0) {
        Order *order = orders.findById(existingId);
        for (const auto &item: items)
            if (auto r = order->addItem(item.productId, item.quantity, item.unitPrice); !r)
                return std::unexpected(r.error());
        return existingId;
    }

    return orders.add([&](uint64_t id) {
        return Order::create(id, tableId, OrderStatus::Open, items);
    });
}

std::expected<void, DataError> DataManager::payTable(uint64_t tableId) {
    const Order *open = openOrderForTable(tableId);
    if (!open)
        return std::unexpected(DataError::NotFound);
    return orders.findById(open->id())->pay();
}

std::expected<void, DataError> DataManager::cancelTable(uint64_t tableId) {
    const Order *open = openOrderForTable(tableId);
    if (!open)
        return std::unexpected(DataError::NotFound);
    return orders.findById(open->id())->cancel();
}

std::expected<uint64_t, DataError> DataManager::addProduct(ProductType type, const std::string &name,
    uint64_t priceCents) {
    return products.add([&](uint64_t id) {
        return Product::create(id, type, name, priceCents);
    });
}

std::expected<void, DataError> DataManager::load(const std::string &filename) {
    std::ifstream in(filename);
    if (!in.is_open())
        return std::unexpected(DataError::FileOpenFailed);

    json root = json::parse(in, nullptr, false);
    if (root.is_discarded())
        return std::unexpected(DataError::ParseFailed);
    if (!root.is_object())
        return std::unexpected(DataError::WrongType);

    Collection<Product> newProducts;
    Collection<Table> newTables;
    Collection<Order> newOrders;

    if (auto r = sectionFromJson(root, "products", newProducts); !r) return r;
    if (auto r = sectionFromJson(root, "tables", newTables); !r) return r;
    if (auto r = sectionFromJson(root, "orders", newOrders); !r) return r;

    products = std::move(newProducts);
    tables = std::move(newTables);
    orders = std::move(newOrders);
    return {};
}

std::expected<void, DataError> DataManager::save(const std::string &filename) const {
    json root;
    root["products"] = sectionToJson(products);
    root["tables"] = sectionToJson(tables);
    root["orders"] = sectionToJson(orders);

    std::ofstream out(filename);
    if (!out.is_open()) {
        return std::unexpected(DataError::FileOpenFailed);
    }

    out << root.dump(2);
    out.flush();

    if (!out)
        return std::unexpected(DataError::FileWriteFailed);
    return {};
}
