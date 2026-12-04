#include <iostream>

#include "Interface/PosApp.h"

int main() {
    PosApp app("../Data/data.json");
    return app.run();
}
