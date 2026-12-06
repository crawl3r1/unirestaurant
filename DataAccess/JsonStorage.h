#pragma once
#include <string>
#include <utility>
#include "IStorage.h"

class JsonStorage : public IStorage {
private:
    std::string m_filename;

public:
    explicit JsonStorage(std::string filename) : m_filename(std::move(filename)) {
    }

    [[nodiscard]] bool exists() const override;
    [[nodiscard]] std::expected<void, DataError> save(const DataManager &dm) const override;
    std::expected<void, DataError> load(DataManager &dm) const override;
};
