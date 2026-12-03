#include <iostream>
#include "DataAccess/DataManager.h"
#include "DataAccess/DataSeeder.h"
#include "Money/Money.h"

std::expected<void, DataError> initialize(DataManager &dataManager, const std::string &file) {
    if (std::filesystem::exists(file))
        return dataManager.load(file);

    if (auto r = DataSeeder::seed(dataManager); !r)
        return r;
    return dataManager.save(file);
}

int main() {
    const std::string file = "../Data/data.json";
    DataManager dataManager;

    // Load existing products if they exist.
    if (std::filesystem::exists(file)) {
        if (auto r = dataManager.load(file); !r) {
            std::cerr << "Load failed: " << toString(r.error()) << '\n';
            return 1;
        }
    } else {
        if (auto r = DataSeeder::seed(dataManager); !r) {
            std::cerr << "Failed to seed data: " << toString(r.error()) << '\n';
        }
        if (auto r = dataManager.save(file); !r) {
            std::cerr << "Failed to save data: " << toString(r.error()) << '\n';
        }
    }

    // Items creation
    auto productId = dataManager.products.add([](uint64_t id) {
        return Product::create(id, ProductType::Coffee, "Espresso", 250);
    });

    auto tableId = dataManager.tables.add([](uint64_t id) {
        return Table::create(id, 4, "Table 1");
    });

    auto orderId = dataManager.placeOrder(1, {
                                              {.productId = 1, .quantity = 1},
                                              {.productId = *productId, .quantity = 1}
                                          });
    std::cout << "Placed order #" << *orderId << "\n";

    // Save
    if (auto r = dataManager.save(file); !r) {
        std::cerr << "Save failed: " << toString(r.error()) << "\n";
        return 1;
    }

    // Read

    return 0;
}
