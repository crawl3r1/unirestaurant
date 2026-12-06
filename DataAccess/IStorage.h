#pragma once
#include <expected>
#include "DataError.h"

class DataManager;

class IStorage {
public:
    virtual ~IStorage() = default;

    [[nodiscard]] virtual bool exists() const = 0;

    [[nodiscard]] virtual std::expected<void, DataError> save(const DataManager& dm) const = 0;
    virtual std::expected<void, DataError> load(DataManager& dm) const = 0;
};