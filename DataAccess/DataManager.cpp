#include "DataManager.h"
#include <fstream>

#include "../Product/Table.h"

std::expected<uint64_t, ProductError> DataManager::addProduct(ProductType type, std::string name, uint64_t priceCents) {
    // Try or_else for unexpected
    auto p = Product::create(m_nextId, type, std::move(name), priceCents);
    if (!p) {
        return std::unexpected(p.error());
    }
    m_products.push_back(std::move(*p));
    return m_nextId++;
}

std::expected<uint64_t, TableError> DataManager::addTable(uint64_t id, std::string name) {
    // auto table = Table::createTable();
}

/*
 * TODO: Create collection class to avoid repetitive behaviour and make sure that we dont need to write exactly same functions for different types
 * That means that Table, Product, Order classes are eventually going to have the same parameters, such as ids, names, addition and remove functions, find by id, etc.
 */
const Product *DataManager::findProductById(uint64_t id) const {
    const auto it = std::ranges::find(m_products, id, &Product::id);
    return it != m_products.end() ? &*it : nullptr;
}

const Table * DataManager::findTableById(uint64_t id) const {
    const auto it = std::ranges::find(m_tables, id, &Table::getId);
    return it != m_tables.end() ? &*it : nullptr;
}

bool DataManager::removeProduct(uint64_t id) {
    return std::erase_if(m_products, [id](const Product &p) { return p.id() == id; });
}

bool DataManager::removeTable(uint64_t id) {
    return std::erase_if(m_tables, [id](const Table &t) { return t.getId() == id; });
}

std::expected<void, ProductError> DataManager::load(const std::string &filename) {
    std::ifstream in(filename);
    if (!in.is_open())
        return std::unexpected(ProductError::FileOpenFailed);

    json j = json::parse(in, nullptr, /*allow_exceptions=*/false);
    if (j.is_discarded())
        return std::unexpected(ProductError::ParseFailed);

    if (!j.is_object() || !j.contains("products"))
        return std::unexpected(ProductError::MissingKey);
    if (!j["products"].is_array())
        return std::unexpected(ProductError::WrongType);

    std::vector<Product> loaded;
    uint64_t maxId = 0;
    for (const auto &item: j["products"]) {
        auto p = Product::fromJson(item);
        if (!p)
            return std::unexpected(p.error());
        bool duplicate = std::ranges::any_of(loaded, [&](const Product& q){return q.id() == p->id();});
        if (duplicate) {
            return std::unexpected(ProductError::DuplicateId);
        }

        maxId = std::max(maxId, p->id());
        loaded.push_back(*p);
    }

    uint64_t nextId = maxId + 1;
    if (j.contains("next_id") && j["next_id"].is_number_unsigned()) {
        nextId = std::max(nextId, j["next_id"].get<uint64_t>());
    }

    m_products = std::move(loaded);
    m_nextId = nextId;
    return {};
}

std::expected<void, ProductError> DataManager::save(const std::string &filename) const {
    json arr = json::array();
    for (const auto &p: m_products)
        arr.push_back(p.toJson());

    std::ofstream out(filename);
    if (!out.is_open())
        return std::unexpected(ProductError::FileOpenFailed);

    out << json{{"next_id", m_nextId},{"products", arr}}.dump(2);
    out.flush();

    if (!out)
        return std::unexpected(ProductError::FileWriteFailed);
    return {};
}
