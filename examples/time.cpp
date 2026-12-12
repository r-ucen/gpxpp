#include <iostream>
#include <format>

#include "gpxpp/gpxpp.h"

int main() {
    auto document { gpxpp::loadDocument(DATA_DIR "test.gpx") };

    if (!document.has_value()) {
        std::cout << toString(document.error()) << std::endl;
        return -1;
    }

    const auto totalTime { gpxpp::totalElapsedTime(document.value()) };
    std::chrono::hh_mm_ss hms { totalTime };
    std::cout << std::format("Total elapsed time: {}", hms) << std::endl;

    const auto movingTimeDocument { gpxpp::movingTime(document.value()) };
    const auto movingTimeTrack { gpxpp::movingTime(document.value().tracks.at(0)) };
    const auto movingTimeSegment { gpxpp::movingTime(document.value().tracks.at(0).segments.at(0)) };
    const auto movingTimeSegment2 { gpxpp::movingTime(document.value().tracks.at(0).segments.at(1)) };
    const auto movingTimeAllPoints { gpxpp::movingTime(document.value().allPoints()) };
    std::cout << std::format("\nMoving times---------\n"
                             "Document: {} might not be equal to allPoints {} "
                             "\n1st track: {}"
                             "\n1st segment of 1st track: {}"
                             " + 2nd segment of 1st track {} = "
                             "{}",
        std::chrono::hh_mm_ss{movingTimeDocument},
        std::chrono::hh_mm_ss{movingTimeAllPoints},
        std::chrono::hh_mm_ss{movingTimeTrack},
        std::chrono::hh_mm_ss{movingTimeSegment},
        std::chrono::hh_mm_ss{movingTimeSegment2},
        std::chrono::hh_mm_ss{movingTimeSegment + movingTimeSegment2}
        )
    << std::endl;
}
