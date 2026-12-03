#pragma once
#include "DataManager.h"
#include "../Product/Product.h"

class DataSeeder {
public:
    [[nodiscard]] static std::expected<void, DataError> seed(DataManager &dm);
};
