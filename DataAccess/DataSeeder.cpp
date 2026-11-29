#include "DataSeeder.h"

std::expected<void, ProductError> DataSeeder::seedDefaults(DataManager &dm) {
    for (const auto &s: seeds) {
        if (auto r = dm.addProduct(s.type, s.name, s.priceCents); !r) {
            return std::unexpected(r.error());
        }
    }
    return {};
}
