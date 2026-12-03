#include "Table.h"

/*
 * So what is going to happen, is we need to open a table, and this table needs to show which orders it has inside of it.
 * For this we need to access orders column in json, find all data using current tableId, and display every order item it has.
 * It means that we need to initially write Order class with some seeded data, to make sure that we understand what we are doing.
 */

std::expected<Table, DataError> Table::openTable() {
}

std::expected<Table, DataError> Table::closeTable() {
}

std::expected<Table, DataError> Table::create(uint64_t id, uint16_t seats, const std::string &name) {
    if (id == 0)
        return std::unexpected(DataError::InvalidId);
    if (seats == 0)
        return std::unexpected(DataError::InvalidSeats);
    if (name.empty())
        return std::unexpected(DataError::EmptyName);

    return Table(id, seats, name);
}

std::expected<Table, DataError> Table::fromJson(const json &j) {
    if (!j.is_object())
        return std::unexpected(DataError::WrongType);

    for (const char *key: {"id", "seats", "name"})
        if (!j.contains(key))
            return std::unexpected(DataError::MissingKey);

    if (!j["id"].is_number_unsigned() || !j["seats"].is_number_unsigned() || !j["name"].is_string())
        return std::unexpected(DataError::WrongType);

    uint64_t seats = j["seats"].get<uint64_t>();
    if (seats > UINT16_MAX)
        return std::unexpected(DataError::InvalidSeats);

    return create(
        j["id"].get<uint64_t>(),
        j["seats"].get<uint16_t>(),
        j["name"].get<std::string>()
    );
}

json Table::toJson() const {
    return json{
        {"id", m_id},
        {"seats", m_seats},
        {"name", m_name}
    };
}
