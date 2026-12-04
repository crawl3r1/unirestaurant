#include "Order.h"

namespace {
    std::expected<OrderItem, DataError> itemFromJson(const json &j) {
        if (!j.is_object())
            return std::unexpected(DataError::WrongType);
        for (const char *key: {"product_id", "quantity", "unit_price"})
            if (!j.contains(key))
                return std::unexpected(DataError::MissingKey);
        if (!j["product_id"].is_number_unsigned() ||
            !j["quantity"].is_number_unsigned() ||
            !j["unit_price"].is_number_unsigned())
            return std::unexpected(DataError::WrongType);

        const uint64_t quantity = j["quantity"].get<uint64_t>();
        if (quantity == 0 || quantity > UINT32_MAX)
            return std::unexpected(DataError::InvalidQuantity);

        return OrderItem{
            .productId = j["product_id"].get<uint64_t>(),
            .quantity = static_cast<uint32_t>(quantity),
            .unitPrice = j["unit_price"].get<uint64_t>()
        };
    }

    json itemToJson(const OrderItem &item) {
        return {
            {"product_id", item.productId},
            {"quantity", item.quantity},
            {"unit_price", item.unitPrice}
        };
    }
}

std::expected<Order, DataError> Order::create(uint64_t id, uint64_t tableId, OrderStatus status,
                                              std::vector<OrderItem> items) {
    if (id == 0 || tableId == 0)
        return std::unexpected(DataError::InvalidId);
    if (status == OrderStatus::Invalid)
        return std::unexpected(DataError::InvalidStatus);
    if (items.empty())
        return std::unexpected(DataError::EmptyOrder);

    for (const auto &item: items) {
        if (item.productId == 0)
            return std::unexpected(DataError::InvalidId);
        if (item.quantity == 0)
            return std::unexpected(DataError::InvalidQuantity);
    }
    return Order(id, tableId, status, std::move(items));
}

std::expected<Order, DataError> Order::fromJson(const json &j) {
    if (!j.is_object())
        return std::unexpected(DataError::WrongType);
    for (const char *key: {"id", "table_id", "status", "items"})
        if (!j.contains(key))
            return std::unexpected(DataError::MissingKey);
    if (!j["id"].is_number_unsigned() ||
        !j["table_id"].is_number_unsigned() ||
        !j["status"].is_string() ||
        !j["items"].is_array()) {
        return std::unexpected(DataError::WrongType);
    }

    std::vector<OrderItem> items;
    for (const auto &ij: j["items"]) {
        auto item = itemFromJson(ij);
        if (!item)
            return std::unexpected(item.error());
        items.push_back(*item);
    }

    return create(j["id"].get<uint64_t>(),
                  j["table_id"].get<uint64_t>(),
                  j["status"].get<OrderStatus>(),
                  std::move(items));
}

json Order::toJson() const {
    json items = json::array();
    for (const auto &item: m_items)
        items.push_back(itemToJson(item));

    return {
        {"id", m_id},
        {"table_id", m_tableId},
        {"status", m_status},
        {"items", items}
    };
}

std::expected<void, DataError> Order::addItem(uint64_t productId, uint32_t quantity, uint64_t unitPrice) {
    if (m_status != OrderStatus::Open)
        return std::unexpected(DataError::InvalidTransition);
    if (productId == 0)
        return std::unexpected(DataError::InvalidId);
    if (quantity == 0)
        return std::unexpected(DataError::InvalidQuantity);

    for (auto &item: m_items) {
        if (item.productId == productId && item.unitPrice == unitPrice) {
            item.quantity += quantity;
            return {};
        }
    }
    m_items.push_back({productId, quantity, unitPrice});
    return {};
}

uint64_t Order::total() const {
    uint64_t sum = 0;
    for (const auto &item: m_items)
        sum += static_cast<uint64_t>(item.quantity) * item.unitPrice;
    return sum;
}

std::expected<void, DataError> Order::pay() {
    if (m_status != OrderStatus::Open)
        return std::unexpected(DataError::InvalidTransition);
    m_status = OrderStatus::Paid;
    return {};
}

std::expected<void, DataError> Order::cancel() {
    if (m_status != OrderStatus::Open)
        return std::unexpected(DataError::InvalidTransition);
    m_status = OrderStatus::Cancelled;
    return {};
}
