#pragma once
#include <cstdint>
#include <expected>
#include <string>
#include <string_view>
#include <utility>

#include "../DataAccess/DataError.h"
#include "../vendor/json.hpp"

using json = nlohmann::json;

enum class ProductType { Invalid, Food, Drink, Coffee, Tea };

NLOHMANN_JSON_SERIALIZE_ENUM(ProductType, {
                             {ProductType::Invalid, nullptr},
                             {ProductType::Food, "food"},
                             {ProductType::Drink, "drink"},
                             {ProductType::Coffee, "coffee"},
                             {ProductType::Tea, "tea"}
                             })

constexpr bool isValid(ProductType t) {
    switch (t) {
        case ProductType::Food:
        case ProductType::Drink:
        case ProductType::Coffee:
        case ProductType::Tea:
            return true;
        default:
            return false;
    }
}

class Product {
public:
    [[nodiscard]] static std::expected<Product, DataError>
    create(uint64_t id, ProductType type, std::string name, uint64_t unitPriceCents);

    [[nodiscard]] static std::expected<Product, DataError>
    fromJson(const json &j);

    [[nodiscard]] json toJson() const;

    [[nodiscard]] uint64_t id() const { return m_id; }
    [[nodiscard]] ProductType type() const { return m_type; }
    [[nodiscard]] const std::string &name() const { return m_name; }
    [[nodiscard]] uint64_t unitPrice() const { return m_unitPrice; }

private:
    Product(uint64_t id, ProductType type, std::string name, uint64_t price)
        : m_id(id), m_type(type), m_name(std::move(name)), m_unitPrice(price) {
    }

    uint64_t m_id;
    ProductType m_type;
    std::string m_name;
    uint64_t m_unitPrice; // cents
};
