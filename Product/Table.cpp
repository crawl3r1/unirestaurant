#include "Table.h"

std::expected<Table, TableError> Table::openTable() {
}

std::expected<Table, TableError> Table::closeTable() {
}

std::expected<Table, TableError> Table::createTable(uint64_t id, const std::string &name) {
    if (id == 0) {
        return std::unexpected(TableError::InvalidId);
    }
    if (name.empty()) {
        return std::unexpected(TableError::EmptyName);
    }
    return Table(id, name);
}

std::expected<bool, TableError> Table::deleteTable(uint64_t id, json &j) {
    if (!j.is_object()) {
        return std::unexpected(TableError::WrongType);
    }
    if (id == 0) {
        return std::unexpected(TableError::InvalidId);
    }

    /*
     * This whole finding and deleting part is probably should be removed later,
     * but we will stick with this version for some time till we establish working DataManager's delete and find functions.
     */
    auto &arr = j["tables"];
    const auto it = std::ranges::find_if(arr, [id](const json &t) {
        return t.contains("id") && t["id"] == id;
    });
    if (it != arr.end()) {
        return std::unexpected(TableError::ParseFailed);
    }

    return true;
}

json Table::toJson() const {
    return json{
        {"id", m_id},
        {"name", m_name}
    };
}

std::expected<Table, TableError> Table::fromJson(const json &j) {
    if (!j.is_object()) {
        return std::unexpected(TableError::WrongType);
    }
    for (const char *key: {"id", "name"}) {
        if (!j.contains(key)) {
            return std::unexpected(TableError::MissingKey);
        }
    }

    if (!j["id"].is_number_unsigned() ||
        !j["name"].is_string()) {
        return std::unexpected(TableError::WrongType);
    }

    return createTable(
        j["id"].get<uint64_t>(),
        j["name"].get<std::string>()
    );
}
