#include <iostream>

#include "gpxpp/gpxpp.h"

int main() {
    auto document { gpxpp::loadDocument(DATA_DIR "test.gpx") };
    if (!document.has_value()) {
        std::cout << toString(document.error()) << std::endl;
        return 1;
    }

    std::cout << "MANUAL CALCULATION --------------------------------------------------------------------" << std::endl;

    const auto& firstSegment { document.value().tracks.at(0).segments.at(0).points };
    const auto& p1 { firstSegment.at(0) };
    const auto& p2 { firstSegment.at(firstSegment.size() - 1) };

    std::cout << std::format("Elapsed time between points: \n") << std::endl;
    std::cout << p1 << std::endl;
    std::cout << p2 << std::endl;

    auto elapsedTime { gpxpp::elapsedTime(p1.time.value_or({}), p2.time.value_or({})).count() };

    auto distanceInMeters { gpxpp::sumAdjacent(firstSegment,
        [](const gpxpp::TrackPoint& point1, const gpxpp::TrackPoint& point2) {
            return gpxpp::haversineDistance(point1, point2);
        }) * 1000 };

    auto speed { distanceInMeters / static_cast<double>(elapsedTime) };

    std::cout << std::format("Elapsed time = {} s", elapsedTime) << std::endl;
    std::cout << std::format("Distance = {} m", distanceInMeters) << std::endl;
    std::cout << std::format("Speed = {} m/s", speed) << std::endl;

    std::cout << "\nAUTOMATIC CALCULATION -----------------------------------------------------------------" << std::endl;

    const auto& firstS { document.value().tracks.at(0).segments.at(0) };
    auto elapsedTimeOfTheFirstSegment { gpxpp::totalElapsedTime(firstS) };
    auto distanceOfTheFirstSegment { gpxpp::totalDistance(firstS) * 1000 };
    std::cout << std::format("Elapsed time = {} s", elapsedTimeOfTheFirstSegment.count()) << std::endl;
    std::cout << std::format("Distance = {} m", distanceOfTheFirstSegment) << std::endl;

    auto documentSpeed { gpxpp::averageSpeed(document.value()) };
    std::cout << std::format("Speed of document = {} m/s = {} km/h", documentSpeed, gpxpp::toKph(documentSpeed)) << std::endl;

    auto firstTrackSpeed { gpxpp::averageSpeed(document.value().tracks.at(0)) };
    std::cout << std::format("Speed of first track = {} m/s = {} km/h", firstTrackSpeed, gpxpp::toKph(firstTrackSpeed)) << std::endl;

    auto firstSegmentSpeed { gpxpp::averageSpeed(document.value().tracks.at(0).segments.at(0)) };
    std::cout << std::format("Speed of first segment = {} m/s = {} km/h", firstSegmentSpeed, gpxpp::toKph(firstSegmentSpeed)) << std::endl;

    auto firstThreePoints { gpxpp::averageSpeed(document.value().tracks.at(0).segments.at(0).points | std::views::take(3)) };
    std::cout << std::format("Speed of first three points in the first segment = {} m/s = {} km/h", firstThreePoints, gpxpp::toKph(firstThreePoints)) << std::endl;
}
