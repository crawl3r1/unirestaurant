#pragma once
#include "../DataAccess/DataManager.h"

class PosApp {
private:
    DataManager m_dm;
    std::string m_file;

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
    explicit PosApp(std::string file) : m_file(std::move(file)) {}
    int run();
};
