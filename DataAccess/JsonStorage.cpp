#include "JsonStorage.h"

#include <fstream>

#include "Collection.h"
#include "DataManager.h"
#include "../vendor/json.hpp"

using json = nlohmann::json;

namespace {
    template<typename T>
    json sectionToJson(const Collection<T> &collection) {
        json items = json::array();
        for (const T &item: collection.all())
            items.push_back(item.toJson());

        json section;
        section["next_id"] = collection.nextId();
        section["items"] = items;
        return section;
    }

    template<typename T>
    std::expected<void, DataError> sectionFromJson(const json &root, const char *key, Collection<T> &out) {
        if (!root.contains(key))
            return std::unexpected(DataError::MissingKey);

        const json &section = root[key];
        if (!section.is_object() || !section.contains("items"))
            return std::unexpected(DataError::MissingKey);
        if (!section["items"].is_array())
            return std::unexpected(DataError::WrongType);

        std::vector<T> items;
        for (const json &j: section["items"]) {
            auto item = T::fromJson(j);
            if (!item)
                return std::unexpected(item.error());
            items.push_back(*item);
        }

        uint64_t savedNext = 1;
        if (section.contains("next_id") && section["next_id"].is_number_unsigned())
            savedNext = section["next_id"].get<uint64_t>();

        return out.restore(std::move(items), savedNext);
    }
}

bool JsonStorage::exists() const {
    return std::filesystem::exists(m_filename);
}

std::expected<void, DataError> JsonStorage::save(const DataManager &dm) const {
    json root;
    root["products"] = sectionToJson(dm.products);
    root["tables"] = sectionToJson(dm.tables);
    root["orders"] = sectionToJson(dm.orders);

    std::ofstream out(m_filename);
    if (!out.is_open())
        return std::unexpected(DataError::FileOpenFailed);

    out << root.dump(2);
    out.flush();

    if (!out)
        return std::unexpected(DataError::FileWriteFailed);
    return {};
}

std::expected<void, DataError> JsonStorage::load(DataManager &dm) const {
    std::ifstream in(m_filename);
    if (!in.is_open())
        return std::unexpected(DataError::FileOpenFailed);

    json root = json::parse(in, nullptr, false); // false = don't throw
    if (root.is_discarded())
        return std::unexpected(DataError::ParseFailed);
    if (!root.is_object())
        return std::unexpected(DataError::WrongType);

    // Load into temporaries first, so a bad file can't leave dm half-filled
    Collection<Product> newProducts;
    Collection<Table> newTables;
    Collection<Order> newOrders;

    if (auto r1 = sectionFromJson(root, "products", newProducts); !r1) return r1;
    if (auto r2 = sectionFromJson(root, "tables", newTables); !r2) return r2;
    if (auto r3 = sectionFromJson(root, "orders", newOrders); !r3) return r3;

    dm.products = std::move(newProducts);
    dm.tables = std::move(newTables);
    dm.orders = std::move(newOrders);
    return {};
}
