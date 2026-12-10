#pragma once
#include <chrono>
#include <functional>

#include "gpxpp/types/track_point.h"

namespace gpxpp {
    // TYPES -----------------------------------------------------------------------------------------------------------

    /**
     * Configuration parameters for elevation gain and loss calculations
     */
    struct ElevationOptions {
        /// Minimum elevation change in meters required to register a climb or descent
        double threshold { 1.0 };

        /// The size of the window used by the moving average algorithm
        /// Set to 1 or less to disable smoothing
        int movingAverageWindowSize { 5 };
    };

    /**
     * A struct holding elevation gain and loss data
     */
    struct Elevation {
        double gain { 0.0 };
        double loss { 0.0 };
    };

    /**
     * A struct holding time and distance data
     */
    struct TimeDistance {
        std::chrono::seconds time {};
        double distance {};
    };

    // FUNCTIONS -------------------------------------------------------------------------------------------------------

    /**
     * Converts a speed in m/s to km/h
     *
     * @param metersPerSecond A speed value in m/s
     * @return Speed in km/h
     */
    double toKph(double metersPerSecond);

    /**
     *
     * @param t1 The first timepoint
     * @param t2 The second timepoint
     * @return The elapsed time between the two given timepoints
     */
    std::chrono::seconds elapsedTime(std::chrono::sys_seconds t1, std::chrono::sys_seconds t2);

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

    // CONCEPTS --------------------------------------------------------------------------------------------------------

    /// Requires T to be a forward_range and the values in that range to be of type TrackPoint
    template <typename T>
    concept TrackPointRange = std::ranges::forward_range<T> && std::same_as<std::ranges::range_value_t<T>, TrackPoint>;

    /// Requires T to be a forward_range of any values other than TrackPoint
    template <typename T>
    concept OtherThanTrackPointRange =
        std::ranges::forward_range<T>
    && !std::same_as<std::ranges::range_value_t<T>, TrackPoint>;

    /// Requires an element of a range to be so when passed into the totalElapsedTime function,
    /// the function successfully returns a std::chrono::seconds value
    template <typename T>
    concept ElapsedTimeCalculableElementOfRange = requires
    (std::ranges::range_reference_t<T> element) {
       { totalElapsedTime(element) } -> std::convertible_to<std::chrono::seconds>;
    };

    /// Requires T to be a forward_range of any values other than TrackPoint
    /// and requires this forward_range elements to be so when passed into the totalElapsedTime function,
    /// the function successfully returns a std::chrono::seconds value
    template <typename T>
    concept ElapsedTimeCalculableRange = OtherThanTrackPointRange<T>
    && ElapsedTimeCalculableElementOfRange<T>;

    /// Requires an element of a range to be so when passed into the totalDistance function,
    /// the function successfully returns a double value
    template <typename T>
    concept DistanceCalculableElementOfRange = requires
    (std::ranges::range_reference_t<T> element) {
        { totalDistance(element) } -> std::convertible_to<double>;
    };

    /// Requires T to be a forward_range of any values other than TrackPoint
    /// and requires this forward_range elements to be so when passed into the totalDistance function,
    /// the function successfully returns a double value
    template <typename T>
    concept DistanceCalculableRange = OtherThanTrackPointRange<T>
    && DistanceCalculableElementOfRange<T>;

    /// Requires an element of a range to be so when passed into the elevationGain function,
    /// the function successfully returns a double value
    template <typename T>
    concept ElevationGainCalculableElementOfRange = requires
    (std::ranges::range_reference_t<T> element, ElevationOptions options) {
        { elevationGain(element, options) } -> std::convertible_to<double>;
    };

    /// Requires T to be a forward_range of any values other than TrackPoint
    /// and requires this forward_range elements to be so when passed into the elevationGain function,
    /// the function successfully returns a double value
    template <typename T>
    concept ElevationGainCalculableRange = OtherThanTrackPointRange<T>
    && ElevationGainCalculableElementOfRange<T>;

    /// Requires an element of a range to be so when passed into the elevationLoss function,
    /// the function successfully returns a double value
    template <typename T>
    concept ElevationLossCalculableElementOfRange = requires
    (std::ranges::range_reference_t<T> element, ElevationOptions options) {
        { elevationLoss(element, options) } -> std::convertible_to<double>;
    };

    /// Requires T to be a forward_range of any values other than TrackPoint
    /// and requires this forward_range elements to be so when passed into the elevationLoss function,
    /// the function successfully returns a double value
    template <typename T>
    concept ElevationLossCalculableRange = OtherThanTrackPointRange<T>
    && ElevationLossCalculableElementOfRange<T>;

    /// Requires T to be a callable which takes two TrackPoints as parameters an returns a double
    template <typename T>
    concept DoubleFromTrackPointPairCallable = requires
    (T& fn, const TrackPoint& p1, const TrackPoint& p2) {
        { std::invoke(fn, p1, p2) } -> std::convertible_to<double>;
    };

    // TEMPLATE FUNCTIONS ----------------------------------------------------------------------------------------------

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
