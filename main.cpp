#include <iostream>

#include "DataAccess/JsonStorage.h"
#include "Interface/PosApp.h"

int main() {
    PosApp app(std::make_unique<JsonStorage>("../Data/data.json"));
    return app.run();
}
