#pragma once
#include <expected>
#include <string>
#include <vector>

#include "Collection.h"
#include "../Product/Product.h"
#include "../Table/Table.h"
#include "DataError.h"
#include "../Order/Order.h"

struct OrderLine {
    uint64_t productId;
    uint32_t quantity;
};

struct TableLine {
    uint64_t orderId;
    std::string productName;
    uint32_t quantity;
    uint64_t unitPrice;
    uint64_t lineTotal;
};

struct TableSummary {
    uint64_t tableId = 0;
    std::vector<TableLine> lines;
    uint64_t total = 0;
};

class DataManager {
public:
    Collection<Product> products;
    Collection<Table> tables;
    Collection<Order> orders;

    DataManager() = default;

    // [[nodiscard]] std::expected<uint64_t, ProductError> addProduct(ProductType type, std::string name,
    // uint64_t priceCents);
    // [[nodiscard]] std::expected<uint64_t, TableError> addTable(uint64_t id, std::string name);

    // [[nodiscard]] const Product *findProductById(uint64_t id) const;
    // [[nodiscard]] const Table *findTableById(uint64_t id) const;
    // bool removeProduct(uint64_t id);
    // bool removeTable(uint64_t id);

    [[nodiscard]] std::expected<uint64_t, DataError> placeOrder(uint64_t tableId, const std::vector<OrderLine> &lines);
    [[nodiscard]] std::vector<const Order *> openOrders() const;
    [[nodiscard]] std::vector<const Order *> ordersForTable(uint64_t tableId) const;
    [[nodiscard]] const Order *openOrderForTable(uint64_t tableId) const;
    [[nodiscard]] std::expected<TableSummary, DataError> tableSummary(uint64_t tableId) const;
    [[nodiscard]] std::expected<uint64_t, DataError> addToTable(uint64_t tableId, const std::vector<OrderLine> &lines);
    [[nodiscard]] std::expected<void, DataError> payTable(uint64_t tableId);
    [[nodiscard]] std::expected<void, DataError> cancelTable(uint64_t tableId);
    std::expected<uint64_t, DataError> addProduct(ProductType type, const std::string &name, uint64_t priceCents);

    [[nodiscard]] std::expected<void, DataError> save(const std::string &filename) const;
    std::expected<void, DataError> load(const std::string &filename);

    // [[nodiscard]] const std::vector<Product> &getProducts() const { return m_products; }

    // private:
    // std::vector<Table> m_tables;
    // std::vector<Product> m_products;
    // uint64_t m_nextId = 1;
};
