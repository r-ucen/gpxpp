#include <iostream>

#include "gpxpp/gpxpp.h"

int main() {
    auto document { gpxpp::loadDocument(DATA_DIR "test.gpx") };
    if (!document.has_value()) {
        std::cout << toString(document.error()) << std::endl;
        return 1;
    }
    return 0;
}
