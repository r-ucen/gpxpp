#include "gpxpp/statistics.h"
#include <cmath>
#include <numbers>

namespace gpxpp {
    std::chrono::seconds elapsedTime(const std::chrono::sys_seconds t1, const std::chrono::sys_seconds t2) {
        return t2 - t1;
    }

    std::chrono::seconds elapsedTime(const TrackPoint& p1, const TrackPoint& p2) {
        return p2.time.value() - p1.time.value();
    }

    double speed(const TrackPoint &p1, const TrackPoint &p2) {
        const auto distanceInMeters { haversineDistance(p1, p2) * 1000 };
        const auto time { elapsedTime(p1, p2).count() };

        return distanceInMeters / static_cast<double>(time);
    }

    double haversineDistance(const TrackPoint &p1, const TrackPoint &p2) {
        return haversineDistance(p1.lat, p1.lon, p2.lat, p2.lon);
    }

    double haversineDistance(Latitude lat1, Longitude lon1, Latitude lat2, Longitude lon2) {
        constexpr double r { 6'371 }; // Average radius of the Earth in kilometers

        const double deltaLat { toRadians(lat2.value - lat1.value) };
        const double deltaLon { toRadians(lon2.value - lon1.value) };

        const double haversineOfCentralAngle {
            std::pow(std::sin(deltaLat / 2.0), 2)
            + std::cos(toRadians(lat1.value))
            * cos(toRadians(lat2.value))
            * std::pow(std::sin(deltaLon / 2.0), 2) };

        const double centralAngle { 2.0 * std::asin(std::sqrt(haversineOfCentralAngle)) };

        return r * centralAngle;
    }

    double toRadians(const double value) {
        return value * (std::numbers::pi / 180);
    }

    double toKph(const double metersPerSecond) {
        return metersPerSecond * 3.6;
    }
}
