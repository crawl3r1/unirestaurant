#pragma once
#include <cstdint>
#include <expected>
#include <string>

#include "../DataAccess/DataError.h"
#include "../vendor/json.hpp"

using json = nlohmann::json;

class Table {
private:
    uint64_t m_id = 0;
    std::string m_name;
    uint16_t m_seats = 0;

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
    std::expected<Table, DataError> openTable();
    std::expected<Table, DataError> closeTable();
    static std::expected<Table, DataError> create(uint64_t id, uint16_t seats, const std::string &name);

    [[nodiscard]] json toJson() const;
    [[nodiscard]] static std::expected<Table, DataError> fromJson(const json &j);

    [[nodiscard]] uint64_t id() const { return m_id; }
    [[nodiscard]] uint16_t seats() const { return m_seats; }
    [[nodiscard]] const std::string &name() const { return m_name; }

private:
    Table(uint64_t id, uint16_t seats, std::string name) : m_id(id), m_name(std::move(name)), m_seats(seats) {
    };
};
