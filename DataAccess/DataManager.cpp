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
