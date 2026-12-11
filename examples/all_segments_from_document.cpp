#include <iostream>
#include <ranges>

#include "gpxpp/gpxpp.h"

int main() {
    auto document { gpxpp::loadDocument(DATA_DIR "test.gpx") };
    if (!document.has_value()) {
        std::cout << toString(document.error()) << std::endl;
        return 1;
    }

    auto allSegments { document.value().allSegments() };
    std::size_t segmentNumber {};
    for (const auto& segment : allSegments) {
        std::cout << "Size of segment " << segmentNumber << ": " << segment.points.size() << std::endl;
        ++segmentNumber;
    }
}
