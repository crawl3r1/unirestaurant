#include <iostream>
#include "DataAccess/DataManager.h"
#include "DataAccess/DataSeeder.h"
#include "Money/Money.h"

int main() {
    const std::string file = "../Data/data.json";
    DataManager dataManager;
    DataSeeder dataSeeder;

    // Load existing products if they exist.
    if (std::filesystem::exists(file)) {
        if (auto r = dataManager.load(file); !r) {
            std::cerr << "Load failed: " << toString(r.error()) << '\n';
            return 1;
        }
    } else {
        if (auto r = dataSeeder.seed(dataManager); !r) {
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

    // Save
    if (auto r = dataManager.save(file); !r) {
        std::cerr << "Save failed: " << toString(r.error()) << "\n";
        return 1;
    }

    // Read

    return 0;
}
