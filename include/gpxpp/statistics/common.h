#pragma once
#include <chrono>
#include <functional>

#include "gpxpp/types/track_point.h"

namespace gpxpp {
    // FUNCTIONS -------------------------------------------------------------------------------------------------------

    /**
     *
     * @param t1 The first timepoint
     * @param t2 The second timepoint
     * @return The elapsed time between the two given timepoints
     */
    std::chrono::seconds elapsedTime(std::chrono::sys_seconds t1, std::chrono::sys_seconds t2);

    std::chrono::seconds elapsedTime(const TrackPoint& p1, const TrackPoint& p2);

    /**
     * Calculates speed between two given points
     *
     * @param p1 First point
     * @param p2 Second point
     * @return Speed between the two given points in m/s
     */
    double speed(const TrackPoint& p1, const TrackPoint& p2);

    /**
     * Calculates the distance in kilometers between two points using the haversine formula
     *
     * @param p1 The first point
     * @param p2 The second point
     * @return The distance between the given points in kilometers
     */
    double haversineDistance(const TrackPoint& p1, const TrackPoint& p2);

    /**
     * Calculates the distance in kilometers between two points using the haversine formula
     *
     * @param lat1 Latitude of point1
     * @param lon1 Longitude of point1
     * @param lat2 Latitude of point2
     * @param lon2 Longitude of point2
     * @return The distance between the given points in kilometers
     */
    double haversineDistance(Latitude lat1, Longitude lon1, Latitude lat2, Longitude lon2);

    /**
     *
     * @param value The angle to be converted
     * @return The given angle in radians
     */
    double toRadians(double value);

    /**
     * Converts a speed in m/s to km/h
     *
     * @param metersPerSecond A speed value in m/s
     * @return Speed in km/h
     */
    double toKph(double metersPerSecond);

    // CONCEPTS --------------------------------------------------------------------------------------------------------

    /// Requires T to be a forward_range and the values in that range to be of type TrackPoint
    template <typename T>
    concept TrackPointRange = std::ranges::forward_range<T> && std::same_as<std::ranges::range_value_t<T>, TrackPoint>;

    /// Requires T to be a forward_range of any values other than TrackPoint
    template <typename T>
    concept OtherThanTrackPointRange =
        std::ranges::forward_range<T>
    && !std::same_as<std::ranges::range_value_t<T>, TrackPoint>;

    /// Requires T to be a callable which takes two TrackPoints as parameters and returns a value convertible to double
    template <typename T>
    concept DoubleFromTrackPointPairCallable = requires
    (T& fn, const TrackPoint& p1, const TrackPoint& p2) {
        { std::invoke(fn, p1, p2) } -> std::convertible_to<double>;
    };

    // FUNCTION TEMPLATES ----------------------------------------------------------------------------------------------

    /**
     *  Applies a callable to every pair of adjacent points and sums the results
     *
     * @tparam T A range of TrackPoints
     * @tparam U A callable which takes two TrackPoints as parameters and returns a value convertible to double
     * @param points The range of points to iterate over
     * @param fn The callable invoked with each pair of adjacent points
     * @return The sum of fn over all adjacent pairs of points
     */
    template <typename T, typename U> requires TrackPointRange<T> && DoubleFromTrackPointPairCallable<U>
    double sumAdjacent(T&& points, U&& fn);

    // DEFINITIONS -----------------------------------------------------------------------------------------------------

    template <typename T, typename U> requires TrackPointRange<T> && DoubleFromTrackPointPairCallable<U>
    double sumAdjacent(T&& points, U&& fn) {
        double result { 0.0 };

        auto it { std::ranges::begin(points) };
        auto end { std::ranges::end(points) };

        if (it == end) { return 0.0; }

        TrackPoint previous = *it;
        ++it;
        for (; it != end; ++it) {
            const TrackPoint& current = *it;
            result += std::invoke(fn, previous, current);
            previous = current;
        }

        return result;
    }
}
