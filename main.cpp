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
        if (auto r = dataSeeder.seedDefaults(dataManager); !r) {
            std::cerr << "Failed to seed data: " << toString(r.error()) << '\n';
        }
        if (auto r = dataManager.save(file); !r) {
            std::cerr << "Failed to save data: " << toString(r.error()) << '\n';
        }
    }

    std::string name;
    uint64_t price;
    int typeChoice;

    std::cout << "Type [1: Food | 2: Drink | 3: Coffee | 4: Tea] \n";
    std::cout << "Enter variant: ";
    std::cin >> typeChoice;

    std::cout << "Product name: ";
    std::cin >> std::ws;
    std::getline(std::cin, name);

    std::cout << "Price in cents: ";
    std::cin >> price;

    auto type = static_cast<ProductType>(typeChoice);
    if (auto r = dataManager.addProduct(type, name, price); !r) {
        std::cerr << toString(r.error()) << '\n';
    } else {
        std::cout << "Added product with id: " << *r << '\n';
    }

    // Save
    if (auto r = dataManager.save(file); !r) {
        std::cerr << "Save failed: " << toString(r.error()) << "\n";
        return 1;
    }

    // Read
    for (const Product &product: dataManager.products()) {
        std::cout << product.name() << " - $";
        Money::printPrice(product.unitPrice());
        std::cout << "\n";
    }

    return 0;
}
