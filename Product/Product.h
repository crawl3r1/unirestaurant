#pragma once
#include <cstdint>
#include <expected>
#include <string>
#include <string_view>
#include <utility>
#include "../vendor/json.hpp"

using json = nlohmann::json;

enum class ProductError {
    InvalidId,
    DuplicateId,
    InvalidType,
    EmptyName,
    InvalidPrice,
    MissingKey,
    WrongType,
    FileOpenFailed,
    FileWriteFailed,
    ParseFailed,
    NotInitialized
};

enum class ProductType { Invalid, Food, Drink, Coffee, Tea };

NLOHMANN_JSON_SERIALIZE_ENUM(ProductType, {
    {ProductType::Invalid, nullptr},
    {ProductType::Food,    "food"},
    {ProductType::Drink,   "drink"},
    {ProductType::Coffee,  "coffee"},
    {ProductType::Tea,     "tea"}
})

constexpr std::string_view toString(ProductError e) {
    switch (e) {
        case ProductError::InvalidId:       return "invalid id";
        case ProductError::DuplicateId:    return "id is duplicated";
        case ProductError::InvalidType:     return "product_type is invalid";
        case ProductError::EmptyName:       return "product_name is empty";
        case ProductError::InvalidPrice:    return "unit_price is invalid";
        case ProductError::MissingKey:      return "required key missing";
        case ProductError::WrongType:       return "value has the wrong type";
        case ProductError::FileOpenFailed:  return "cannot open file";
        case ProductError::FileWriteFailed: return "write failed";
        case ProductError::ParseFailed:     return "invalid JSON";
        case ProductError::NotInitialized:  return "not initialized";
    }
    return "unknown error";
}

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
    [[nodiscard]] static std::expected<Product, ProductError>
    create(uint64_t id, ProductType type, std::string name, uint64_t unitPriceCents);

    [[nodiscard]] static std::expected<Product, ProductError>
    fromJson(const json& j);

    [[nodiscard]] json toJson() const;

    [[nodiscard]] uint64_t id() const { return m_id; }
    [[nodiscard]] ProductType type() const { return m_type; }
    [[nodiscard]] const std::string& name() const { return m_name; }
    [[nodiscard]] uint64_t unitPrice() const { return m_unitPrice; }

private:
    Product(uint64_t id, ProductType type, std::string name, uint64_t price)
        : m_id(id), m_type(type), m_name(std::move(name)), m_unitPrice(price) {}

    uint64_t m_id;
    ProductType m_type;
    std::string m_name;
    uint64_t    m_unitPrice;   // cents
};