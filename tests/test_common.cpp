#include <gtest/gtest.h>

#include "gpxpp/gpxpp.h"

using namespace std::chrono;

TEST(Common, ElapsedTimeTimePointNormalCase) {
    constexpr sys_seconds timepoint1 {
        sys_days{2026y / December / 25d} + 9h + 0min + 0s
    };

    constexpr sys_seconds timepoint2 {
        sys_days{2026y / December / 25d} + 9h + 0min + 30s
    };

    const auto result { gpxpp::elapsedTime(timepoint1, timepoint2) };

    EXPECT_EQ(result, seconds{30});
}


TEST(Common, ElapsedTimePointNormalCase) {

    constexpr gpxpp::TrackPoint point1 {
        .lat = 40.0,
        .lon = 40.0,
        .elevation = 100.0,
        .time = sys_days{2026y / December / 25d} + 9h + 0min + 0s
    };

    constexpr gpxpp::TrackPoint point2 {
        .lat = 40.0,
        .lon = 40.0,
        .elevation = 100.0,
        .time = sys_days{2026y / December / 25d} + 9h + 0min + 30s
    };

    const auto result { gpxpp::elapsedTime(point1, point2) };

    EXPECT_EQ(result, seconds{30});
}

TEST(Common, HaversineDistanceNormalCase) {
    /*
    distance between
    the White House in Washington, D.C. (latitude 38.898° N, longitude 77.037° W) and
    the Eiffel Tower in Paris (latitude 48.858° N, longitude 2.294° E)
    */
    const gpxpp::Latitude lat1 { 38.898 };
    const gpxpp::Longitude lon1 { -77.037 };

    const gpxpp::Latitude lat2 { 48.858 };
    const gpxpp::Longitude lon2 { 2.294 };

    const auto result { gpxpp::haversineDistance(lat1, lon1, lat2, lon2) };

    EXPECT_NEAR(result, 6161.6, 0.5);
}

TEST(Common, HaversineDistancePointsNormalCase) {
    /*
    distance between
    the White House in Washington, D.C. (latitude 38.898° N, longitude 77.037° W) and
    the Eiffel Tower in Paris (latitude 48.858° N, longitude 2.294° E)
    */

    constexpr gpxpp::TrackPoint point1 {
        .lat = 38.898,
        .lon = -77.037,
        .elevation = 100.0,
        .time = sys_days{2026y / December / 25d} + 9h + 0min + 0s
    };

    constexpr gpxpp::TrackPoint point2 {
        .lat = 48.858,
        .lon = 2.294,
        .elevation = 100.0,
        .time = sys_days{2026y / December / 25d} + 9h + 0min + 30s
    };

    const auto result { gpxpp::haversineDistance(point1, point2) };

    EXPECT_NEAR(result, 6161.6, 0.5);
}

TEST(Common, SpeedNormalCase) {

    constexpr gpxpp::TrackPoint point1 {
        .lat = 38.898,
        .lon = -77.037,
        .elevation = 100.0,
        .time = sys_days{2026y / December / 25d} + 9h + 0min + 0s
    };

    constexpr gpxpp::TrackPoint point2 {
        .lat = 48.858,
        .lon = 2.294,
        .elevation = 100.0,
        .time = sys_days{2026y / December / 25d} + 10h + 0min + 0s
    };

    const auto result { gpxpp::speed(point1, point2) };
    const double expectedResult { (gpxpp::haversineDistance(point1, point2) * 1000) / (60 * 60) };

    EXPECT_NEAR(result, expectedResult, 1e-9);
}

TEST(Common, ToRadians) {
    EXPECT_NEAR(gpxpp::toRadians(0), 0, 0);
    EXPECT_NEAR(gpxpp::toRadians(30), std::numbers::pi / 6, 1e-3);
    EXPECT_NEAR(gpxpp::toRadians(45), std::numbers::pi / 4, 1e-3);
    EXPECT_NEAR(gpxpp::toRadians(60), std::numbers::pi / 3, 1e-3);
    EXPECT_NEAR(gpxpp::toRadians(90), std::numbers::pi / 2, 1e-3);
    EXPECT_NEAR(gpxpp::toRadians(180), std::numbers::pi, 1e-3);
    EXPECT_NEAR(gpxpp::toRadians(360), 2 * std::numbers::pi, 1e-3);
}

TEST(Common, ToKph) {
    EXPECT_NEAR(gpxpp::toKph(1), 3.6, 0);
    EXPECT_NEAR(gpxpp::toKph(0), 0, 0);
    EXPECT_NEAR(gpxpp::toKph(25.8), 25.8 * 3.6, 1e-3);
}