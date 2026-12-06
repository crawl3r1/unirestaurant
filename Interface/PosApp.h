#pragma once
#include "../DataAccess/DataManager.h"
#include "../DataAccess/IStorage.h"

class IStorage;

class PosApp {
private:
    DataManager m_dm;
    std::unique_ptr<IStorage> m_storage;

    bool initialize();
    void persist();

    void printMenu() const;
    void printProducts() const;
    void printTables() const;
    void printTableSummary(uint64_t tableId) const;

    void addItemAction();
    void addProductAction();
    void closeTableAction(bool pay);
public:
    explicit PosApp(std::unique_ptr<IStorage> storage)
       : m_storage(std::move(storage)) {}
    int run();
};
