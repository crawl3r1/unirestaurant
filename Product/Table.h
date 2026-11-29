#pragma once
#include <cstdint>
#include <expected>
#include <string>

#include "../vendor/json.hpp"

using json = nlohmann::json;

/*
 * We need to understand which exact errors may occur here.
 * invalidId & duplicateId for sure
 * emptyName
 * missingKey
 * FileOpenFailed,
 * FileWriteFailed,
 * ParseFailed,
 * NotInitialized
 *
 * Most likely in the future: TableOpenFailed, TableCloseFailed, TableCreationFailed
 */
enum class TableError {
    InvalidId,
    DuplicateId,
    EmptyName,
    MissingKey,
    WrongType,
    FileOpenFailed,
    FileWriteFailed,
    ParseFailed,
    NotInitialized
};

constexpr std::string_view toString(TableError e) {
    switch (e) {
        case TableError::InvalidId: return "invalid id";
        case TableError::DuplicateId: return "id is duplicated";
        case TableError::EmptyName: return "product_name is empty";
        case TableError::MissingKey: return "required key missing";
        case TableError::WrongType: return "value has the wrong type";
        case TableError::FileOpenFailed: return "cannot open file";
        case TableError::FileWriteFailed: return "write failed";
        case TableError::ParseFailed: return "invalid JSON";
        case TableError::NotInitialized: return "not initialized";
    }
    return "unknown error";
}

class Table {
private:
    uint64_t m_id = 0;
    std::string m_name;

public:
    /*
     * We need
     * open table
     * --- fetch information from the table using json, that is get all the orders with this exact table id
     * close table
     * --- go back to tables part
     * create table [done]
     * --- first of all we need to have tables column
     * --- then in tables column we need to contain all the tables.
     * --- to create table, we need to write data inside of it, that is only id and table_name at this point.
     * --- we also need to somehow understand how to get external keys from table, to get orders by table id, so reference table from orders.
     * --- for that, when we open a table we need to set currentTableId to table id gathered from json, when clicked or selected this table.
     * --- then, on every order addition we need to set table_id to currentTableId.
     * delete table [done]
     * --- get data via table's id and erase it in json
     * fromJson [done]
     * --- This is a function to fetch data from json.
     * --- to iterate through json we need to initially create ifstream in(filename) object,
     *     then use json::parse(in, nullptr, false) function to parse data from it
     * --- Then, we just do const auto& item: j["columnName"], and then all of the operations inside of it
     * --- To find something, if it is there, we can use std::ranges::any_of function
     * toJson [done]
     * --- Just returns json object with all the columns and private members that we have in the class.
     */
    std::expected<Table, TableError> openTable();
    std::expected<Table, TableError> closeTable();
    static std::expected<Table, TableError> createTable(uint64_t id, const std::string &name);
    static std::expected<bool, TableError> deleteTable(uint64_t id, json& j);

    [[nodiscard]] json toJson() const;
    [[nodiscard]] static std::expected<Table, TableError> fromJson(const json &j);

    [[nodiscard]] uint64_t getId() const { return m_id; }
    [[nodiscard]] const std::string &getName() const { return m_name; }

private:
    Table(uint64_t id, std::string name) : m_id(id), m_name(std::move(name)) {
    };
};
