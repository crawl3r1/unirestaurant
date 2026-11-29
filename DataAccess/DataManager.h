#pragma once
#include <expected>
#include <string>
#include <vector>
#include "../Product/Product.h"

class Product;
enum class ProductError;

class DataManager {
public:
    DataManager() = default;

    [[nodiscard]] std::expected<uint64_t, ProductError> addProduct(ProductType type, std::string name, uint64_t priceCents);

    [[nodiscard]] const Product* findById(uint64_t id) const;
    bool remove(uint64_t id);

    [[nodiscard]] std::expected<void, ProductError> save(const std::string& filename) const;
    std::expected<void, ProductError> load(const std::string& filename);

    const std::vector<Product>& products() const { return m_products; }

private:
    std::vector<Product> m_products;
    uint64_t m_nextId = 1;
};
