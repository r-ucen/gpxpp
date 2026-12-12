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
     * @return The elapsed time between the two given timepoints in seconds
     */
    std::chrono::seconds elapsedTime(std::chrono::sys_seconds t1, std::chrono::sys_seconds t2);

    /**
     *
     * @param p1 The first point
     * @param p2 The second point
     * @return The elapsed time between the two points in seconds
     */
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

    /// Requires that the result of calling T with two const TrackPoint& arguments can be added to R using the += operator
    template <typename T, typename U>
    concept AccumulableFromTrackPointPairCallable = requires
    (T& fn, U& result, const TrackPoint& p1, const TrackPoint& p2) {
        result += std::invoke(fn, p1, p2);
    };

    // FUNCTION TEMPLATES ----------------------------------------------------------------------------------------------

    struct AlwaysTrue {
        bool operator()(const TrackPoint&, const TrackPoint&) const { return true; }
    };

    /**
     *  Applies a callable to every pair of adjacent points if the predicate results in true and sums the results
     *
     * @tparam T A range of TrackPoints
     * @tparam U A callable which takes two TrackPoints as parameters and its return type supports addition with type V
     * @tparam V The type of the result
     * @tparam W A callable which takes two TrackPoints as parameters and returns __boolean_testable value
     * @param points The range of points to iterate over
     * @param fn The callable invoked with each pair of adjacent points
     * @param init The initial value, 0.0 double by default
     * @param predicate The predicate that decides whether the result of fn() call gets added to the final result, results in true by default
     * @return The sum of fn over all adjacent pairs of points
     */
    template <typename T, typename U, typename V = double, typename W = AlwaysTrue> requires
    TrackPointRange<T>
    && AccumulableFromTrackPointPairCallable<U, V>
    && std::predicate<W&, const TrackPoint&, const TrackPoint&>
    V sumAdjacent(T&& points, U&& fn, V init = V{}, W&& predicate = W{});

    // DEFINITIONS -----------------------------------------------------------------------------------------------------

    template <typename T, typename U, typename V, typename W> requires
    TrackPointRange<T>
    && AccumulableFromTrackPointPairCallable<U, V>
    && std::predicate<W&, const TrackPoint&, const TrackPoint&>
    V sumAdjacent(T&& points, U&& fn, V init, W&& predicate) {
        V result { init };

        auto it { std::ranges::begin(points) };
        auto end { std::ranges::end(points) };

        if (it == end) { return {}; }

        TrackPoint previous = *it;
        ++it;
        for (; it != end; ++it) {
            const TrackPoint& current = *it;
            if (predicate(previous, current)) {
                result += std::invoke(fn, previous, current);
            }
            previous = current;
        }

        return result;
    }
}
