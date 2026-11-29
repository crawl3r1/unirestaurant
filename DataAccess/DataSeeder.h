#pragma once
#include "DataManager.h"
#include "../Product/Product.h"

struct ProductSeed {
    ProductType type;
    std::string name;
    uint64_t priceCents;
};

class DataSeeder {
private:
    const std::vector<ProductSeed> seeds = {
        {.type = ProductType::Coffee, .name = "Espresso", .priceCents = 250},
        {.type = ProductType::Coffee, .name = "Latte", .priceCents = 320},
        {.type = ProductType::Tea, .name = "Green Tea", .priceCents = 180},
        {.type = ProductType::Drink, .name = "Cola", .priceCents = 200},
        {.type = ProductType::Food, .name = "Croissant", .priceCents = 320},
    };

public:
    std::expected<void, ProductError> seedDefaults(DataManager &dm);
};
