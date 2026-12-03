#include "DataSeeder.h"

namespace {
    struct ProductSeed {
        ProductType type;
        std::string name;
        uint64_t priceCents;
    };

    struct TableSeed {
        uint16_t seats;
        std::string name;
    };

    const std::vector<ProductSeed> kProducts = {
        {.type = ProductType::Coffee, .name = "Espresso", .priceCents = 250},
        {.type = ProductType::Coffee, .name = "Latte", .priceCents = 320},
        {.type = ProductType::Tea, .name = "Green Tea", .priceCents = 180},
        {.type = ProductType::Drink, .name = "Cola", .priceCents = 200},
        {.type = ProductType::Food, .name = "Croissant", .priceCents = 320},
    };

    const std::vector<TableSeed> kTables = {
        {.seats = 2, .name = "Table 1"},
        {.seats = 1, .name = "Table 2"},
        {.seats = 2, .name = "Table 3"},
    };
}

std::expected<void, DataError> DataSeeder::seed(DataManager &dm) {
    for (const auto &product: kProducts) {
        auto r = dm.products.add([&](uint64_t id) {
            return Product::create(id, product.type, product.name, product.priceCents);
        });
        if (!r)
            return std::unexpected(r.error());
    }

    for (const auto &table : kTables) {
        auto r = dm.tables.add([&](uint64_t id) {
            return Table::create(id, table.seats, table.name);
        });
        if (!r)
            return std::unexpected(r.error());
    }

    return {};
}
