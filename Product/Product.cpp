#include "Product.h"

std::expected<Product, ProductError> Product::create(uint64_t id, ProductType type, std::string name,
                                                     uint64_t unitPriceCents) {
    if (id == 0) {
        return std::unexpected(ProductError::InvalidId);
    }
    if (!isValid(type)) {
        return std::unexpected(ProductError::InvalidType);
    }
    if (name.empty()) {
        return std::unexpected(ProductError::EmptyName);
    }
    return Product(id, type, std::move(name), unitPriceCents);
}

std::expected<Product, ProductError> Product::fromJson(const json &j) {
    if (!j.is_object()) {
        return std::unexpected(ProductError::WrongType);
    }

    for (const char *key: {"id", "product_type", "product_name", "unit_price"}) {
        if (!j.contains(key)) {
            return std::unexpected(ProductError::MissingKey);
        }
    }

    if (!j["id"].is_number_unsigned() ||
        !j["product_type"].is_string() ||
        !j["product_name"].is_string() ||
        !j["unit_price"].is_number_unsigned()) {
        return std::unexpected(ProductError::WrongType);
    }
    return create(j["id"].get<uint64_t>(),
                  j["product_type"].get<ProductType>(),
                  j["product_name"].get<std::string>(),
                  j["unit_price"].get<uint64_t>());
}

json Product::toJson() const {
    return json{
        {"id", m_id},
        {"product_type", m_type},
        {"product_name", m_name},
        {"unit_price", m_unitPrice}
    };
}
