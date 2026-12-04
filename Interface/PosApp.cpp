#include "PosApp.h"

#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#include "../DataAccess/DataSeeder.h"
#include "../Money/Money.h"

namespace {
    int readInt(const std::string &prompt) {
        int value;
        std::cout << prompt;

        while (!(std::cin >> value)) {
            if (std::cin.eof())
                return 0;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Please enter a number: ";
        }
        std::cin.ignore(10000, '\n');
        return value;
    }

    std::string readText(const std::string &prompt) {
        std::string text;
        std::cout << prompt;
        std::getline(std::cin, text);
        return text;
    }
}

int PosApp::run() {
    if (!initialize())
        return 1;

    bool running = true;
    while (running) {
        printMenu();
        int choice = readInt("> ");

        switch (choice) {
            case 1:
                printProducts();
                break;
            case 2:
                printTables();
                break;
            case 3: {
                int tableId = readInt("Table id: ");
                printTableSummary(tableId);
                break;
            }
            case 4:
                addItemAction();
                break;
            case 5:
                closeTableAction(true);
                break;
            case 6:
                closeTableAction(false);
                break;
            case 7:
                addProductAction();
                break;
            case 0:
                running = false;
                break;
            default:
                std::cout << "Unknown option.\n";
        }
    }
    return 0;
}


bool PosApp::initialize() {
    if (std::filesystem::exists(m_file)) {
        auto result = m_dm.load(m_file);
        if (!result) {
            std::cout << "Load failed: " << toString(result.error()) << "\n";
            return false;
        }
        return true;
    }

    auto seeded = DataSeeder::seed(m_dm);
    if (!seeded) {
        std::cout << "Seeding failed: " << toString(seeded.error()) << "\n";
        return false;
    }

    auto saved = m_dm.save(m_file);
    if (!saved) {
        std::cout << "Save failed: " << toString(saved.error()) << "\n";
        return false;
    }
    return true;
}

void PosApp::persist() {
    auto result = m_dm.save(m_file);
    if (!result)
        std::cout << "could not save: " << toString(result.error()) << "\n";
}

void PosApp::printMenu() const {
    std::cout << "\n=== POS ===\n";
    std::cout << "1) List products\n";
    std::cout << "2) List tables\n";
    std::cout << "3) Show table\n";
    std::cout << "4) Add item to table\n";
    std::cout << "5) Pay table\n";
    std::cout << "6) Cancel table order\n";
    std::cout << "7) Add product\n";
    std::cout << "0) Exit\n";
}

void PosApp::printProducts() const {
    std::cout << "--- Products ---\n";
    for (const Product &p: m_dm.products.all()) {
        std::cout << "  #" << p.id() << "  " << p.name() << "  $";
        Money::printPrice(p.unitPrice());
        std::cout << "\n";
    }
}

void PosApp::printTables() const {
    std::cout << "--- Tables ---\n";
    for (const Table &t: m_dm.tables.all()) {
        std::cout << "  #" << t.id() << "  seats: " << t.seats();
        if (m_dm.openOrderForTable(t.id()) != nullptr)
            std::cout << "  [occupied]";
        std::cout << "\n";
    }
}

void PosApp::printTableSummary(uint64_t tableId) const {
    auto summary = m_dm.tableSummary(tableId);
    if (!summary) {
        std::cout << "Error: " << toString(summary.error()) << "\n";
        return;
    }
    if (summary->lines.empty()) {
        std::cout << "Table " << tableId << " is empty\n";
        return;
    }

    std::cout << "Table " << summary->tableId << ":\n";
    for (const TableLine &line: summary->lines) {
        std::cout << "  " << line.quantity << " x " << line.productName << " @ $";
        Money::printPrice(line.unitPrice);
        std::cout << " = $";
        Money::printPrice(line.lineTotal);
        std::cout << "\n";
    }
    std::cout << "  Total: $";
    Money::printPrice(summary->total);
    std::cout << "\n";
}


void PosApp::addItemAction() {
    printTables();
    int tableId = readInt("Table id: ");

    printProducts();
    int productId = readInt("Product id: ");

    int quantity = readInt("Quantity: ");
    if (quantity <= 0) {
        std::cout << "Quantity must be at least 1.\n";
        return;
    }

    OrderLine line;
    line.productId = productId;
    line.quantity = quantity;

    std::vector<OrderLine> lines;
    lines.push_back(line);

    auto result = m_dm.addToTable(tableId, lines);
    if (!result) {
        std::cout << "Could not add: " << toString(result.error()) << "\n";
        return;
    }

    std::cout << "Added to order #" << *result << "\n";
    persist();
}

void PosApp::addProductAction() {
    std::string name = readText("Name: ");

    std::cout << "Type: 1=Food 2=Drink 3=Coffee 4=Tea\n";
    int typeChoice = readInt("Type: ");

    ProductType type = ProductType::Invalid;
    switch (typeChoice) {
        case 1: type = ProductType::Food;
            break;
        case 2: type = ProductType::Drink;
            break;
        case 3: type = ProductType::Coffee;
            break;
        case 4: type = ProductType::Tea;
            break;
        default:
            std::cout << "Invalid type.\n";
            return;
    }

    int price = readInt("Price in cents: ");
    if (price < 0) {
        std::cout << "Price cannot be negative.\n";
        return;
    }

    auto result = m_dm.addProduct(type, name, price);
    if (!result) {
        std::cout << "Could not add: " << toString(result.error()) << "\n";
        return;
    }

    std::cout << "Added product #" << *result << "\n";
    persist();
}

void PosApp::closeTableAction(bool pay) {
    int tableId = readInt("Table id: ");

    printTableSummary(tableId); // show what is being closed

    if (pay) {
        auto result = m_dm.payTable(tableId);
        if (!result) {
            std::cout << "Failed: " << toString(result.error()) << "\n";
            return;
        }
        std::cout << "Paid.\n";
    } else {
        auto result = m_dm.cancelTable(tableId);
        if (!result) {
            std::cout << "Failed: " << toString(result.error()) << "\n";
            return;
        }
        std::cout << "Cancelled.\n";
    }

    persist();
}
