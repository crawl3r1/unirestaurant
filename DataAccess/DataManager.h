#pragma once
#include <expected>
#include <string>
#include <vector>

#include "Collection.h"
#include "../Product/Product.h"
#include "../Product/Table.h"
#include "DataError.h"

class DataManager {
public:
    Collection<Product> products;
    Collection<Table> tables;
    // Collection<Order> in the future;

    DataManager() = default;

    // [[nodiscard]] std::expected<uint64_t, ProductError> addProduct(ProductType type, std::string name,
                                                                   // uint64_t priceCents);
    // [[nodiscard]] std::expected<uint64_t, TableError> addTable(uint64_t id, std::string name);

    // [[nodiscard]] const Product *findProductById(uint64_t id) const;
    // [[nodiscard]] const Table *findTableById(uint64_t id) const;
    // bool removeProduct(uint64_t id);
    // bool removeTable(uint64_t id);

    [[nodiscard]] std::expected<void, DataError> save(const std::string &filename) const;
    std::expected<void, DataError> load(const std::string &filename);

    // [[nodiscard]] const std::vector<Product> &getProducts() const { return m_products; }

// private:
    // std::vector<Table> m_tables;
    // std::vector<Product> m_products;
    // uint64_t m_nextId = 1;
};
