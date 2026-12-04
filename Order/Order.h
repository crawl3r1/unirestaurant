#pragma once
#include <expected>
#include "../DataAccess/DataError.h"
#include "../Product/Product.h"
#include "../vendor/json.hpp"

/*
 * Order is a collection of data, so we treat it exactly like Collection.
 * It needs to understand which table is currently opened, thus contain tableId inside of it.
 * The order needs to contain all the order items, which should have following fields inherited from Product class:
 * [id, quantity, unit price]
 *
 */

/*
 * IDEALLY IT NEEDS TO CONTAIN DATE AND TIME WHEN IT WAS CREATED but i think its just too much for this small project.
 */

using json = nlohmann::json;

enum class OrderStatus {
    Invalid,
    Open,
    Paid,
    Cancelled
};

NLOHMANN_JSON_SERIALIZE_ENUM(OrderStatus, {
                             {OrderStatus::Invalid, nullptr},
                             {OrderStatus::Open, "open"},
                             {OrderStatus::Paid, "paid"},
                             {OrderStatus::Cancelled, "cancelled"}
                             });

struct OrderItem {
    uint64_t productId = 0;
    uint32_t quantity = 0;
    uint64_t unitPrice = 0;
};

class Order {
private:
    Order(uint64_t id, uint64_t tableId, OrderStatus status, std::vector<OrderItem> items) : m_id(id),
        m_tableId(tableId), m_status(status), m_items(std::move(items)) {
    }

    uint64_t m_id = 0;
    uint64_t m_tableId = 0;
    OrderStatus m_status;
    std::vector<OrderItem> m_items;

public:
    static std::expected<Order, DataError> create(uint64_t id, uint64_t tableId, OrderStatus status,
                                                  std::vector<OrderItem> items);

    [[nodiscard]] static std::expected<Order, DataError> fromJson(const json &j);
    [[nodiscard]] json toJson() const;

    [[nodiscard]] std::expected<void, DataError> addItem(uint64_t productId, uint32_t quantity, uint64_t unitPrice);

    [[nodiscard]] std::expected<void, DataError> pay();
    [[nodiscard]] std::expected<void, DataError> cancel();

    [[nodiscard]] uint64_t id() const { return m_id; }
    [[nodiscard]] uint64_t tableId() const { return m_tableId; }
    [[nodiscard]] OrderStatus status() const { return m_status; }
    [[nodiscard]] const std::vector<OrderItem> &items() const { return m_items; }
    [[nodiscard]] uint64_t total() const;
};
