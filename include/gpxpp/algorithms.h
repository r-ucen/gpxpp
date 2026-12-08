#pragma once
#include <algorithm>
#include <ranges>
#include <concepts>
#include <functional>
#include <chrono>
#include <utility>

#include "gpxpp/types/track_point.h"
#include "gpxpp/types/track_segment.h"
#include "gpxpp/types/document.h"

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

    /**
     * Calculates the total elapsed time of all tracks in the document
     *
     * @param document The document containing tracks
     * @return The total elapsed time in seconds
     */
    inline std::chrono::seconds totalElapsedTime(const Document& document);

    /**
     * Calculates the total elapsed time of all segments in the track
     *
     * @param track The track to get total elapsed of
     * @return The total elapsed time in seconds
     */
    inline std::chrono::seconds totalElapsedTime(const Track& track);

    /**
     * Calculates the total elapsed time of points in the segment
     *
     * @param segment The segment to get total elapsed of
     * @return The total elapsed time in seconds
     */
    inline std::chrono::seconds totalElapsedTime(const TrackSegment& segment);

    /**
     * Calculates the total distance of all tracks in the document
     *
     * @param document The document containing tracks that get measured
     * @return The total distance of tracks in kilometers
     */
    inline double totalDistance(const Document& document);

    /**
     * Calculates the total distance of all segments in the track
     *
     * @param track The track to measure
     * @return The total distance of the track in kilometers
     */
    inline double totalDistance(const Track& track);

    /**
     *  Calculated the total distance of all points in a given segment
     *
     * @param segment The segment to be measured
     * @return The total distance of points in the given segment
     */
    inline double totalDistance(const TrackSegment& segment);

    /**
     *  Calculates the total elevation gain of all tracks in the document
     *
     * @param document The document containing tracks
     * @param options Configuration parameters controlling smoothing and elevation threshold
     * @return The total elevation gain of all tracks in the document in meters
     */
    inline double elevationGain(const Document& document, ElevationOptions options = {});
    /**
     *  Calculates the total elevation gain of all segments in the track
     *
     * @param track The track used to calculate the elevation gain
     * @param options Configuration parameters controlling smoothing and elevation threshold
     * @return The total elevation gain of all segments in the given track in meters
     */
    inline double elevationGain(const Track& track, ElevationOptions options = {});
    /**
     * Calculates the total elevation gain of all points in the given segment
     *
     * @param segment The segment containing points for elevation gain calculation
     * @param options Configuration parameters controlling smoothing and elevation threshold
     * @return The total elevation gain of the points in the segment in meters
     */
    inline double elevationGain(const TrackSegment& segment, ElevationOptions options = {});

    /**
     *  Calculates the total elevation loss of all tracks in the document
     *
     * @param document The document containing tracks
     * @param options Configuration parameters controlling smoothing and elevation threshold
     * @return The total elevation loss of all tracks in the document in meters
     */
    inline double elevationLoss(const Document& document, ElevationOptions options = {});
    /**
     *  Calculates the total elevation loss of all segments in the track
     *
     * @param track The track used to calculate the elevation loss
     * @param options Configuration parameters controlling smoothing and elevation threshold
     * @return The total elevation loss of all segments in the given track in meters
     */
    inline double elevationLoss(const Track& track, ElevationOptions options = {});
    /**
     * Calculates the total elevation loss of all points in the given segment
     *
     * @param segment The segment containing points for elevation loss calculation
     * @param options Configuration parameters controlling smoothing and elevation threshold
     * @return The total elevation loss of the points in the segment in meters
     */
    inline double elevationLoss(const TrackSegment& segment, ElevationOptions options = {});

    /**
     * Calculates the average speed of all tracks/segments in the document
     *
     * @param document The given document to calculate speed on
     * @return Speed in m/s
     */
    inline double averageSpeed(const Document& document);
    /**
     * Calculates the average speed of all segments in the track
     *
     * @param track The given track to calculate speed on
     * @return Speed in m/s
     */
    inline double averageSpeed(const Track& track);
    /**
     * Calculates the average speed of all points with valid time in the segment
     *
     * @param segment The given segment to calculate speed on
     * @return Speed in m/s
     */
    inline double averageSpeed(const TrackSegment& segment);

    /**
     * Calculates the sum of elapsed times and distances
     *
     * @param document The given document to calculate the data for
     * @return The sum of elapsed times in seconds and distances in kilometers
     */
    inline TimeDistance timedDistance(const Document& document);
    /**
     * Calculates the sum of elapsed times and distances
     *
     * @param track The given track to calculate the data for
     * @return The sum of elapsed times in seconds and distances in kilometers
     */
    inline TimeDistance timedDistance(const Track& track);
    /**
     * Calculates the sum of elapsed times and distances
     *
     * @param segment The given segment to calculate the data for
     * @return The sum of elapsed times in seconds and distances in kilometers
     */
    inline TimeDistance timedDistance(const TrackSegment& segment);

    /**
     * Calculates the speed from the given distance & time
     *
     * @param distanceTime An object holding a distance in kilometers and time in seconds
     * @return Speed in m/s
     */
    double toSpeed(const TimeDistance& distanceTime);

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

    /**
     * Calculates the elapsed time of the given points
     *
     * @tparam T A range of TrackPoints
     * @param points The points for which to get the total elapsed time
     * @return The total elapsed time in seconds from the first point with valid timestamp to the last point with valid timestamp
     */
    template <typename T> requires TrackPointRange<T>
    std::chrono::seconds totalElapsedTime(T&& points);


    /**
     * Calculates the total elapsed time of a range of elements
     *
     * Each element is measured on its own and the results are summed,
     * so the gaps between consecutive elements (for example, between two segments) are not being take in account
     *
     * @tparam T  A range of elements that have a totalElapsedTime() of their own, such as TrackSegment, Track; the elements must satisfy the ElapsedTimeCalculableRange concept
     * @param elements The given elements, for which to sum the elapsed times
     * @return The sum of elapsed times of all elements in seconds
     */
    template <typename T> requires ElapsedTimeCalculableRange<T>
    std::chrono::seconds totalElapsedTime(T&& elements);

    /**
     * Calculates the total distance of all given points
     *
     * Careful when using this function on multiple segments/tracks flattened into a range of points - the result will
     * contain also the distances between those tracks/segments
     *
     * @tparam T A range of TrackPoints
     * @param points The points to measure
     * @return The total distance of the points in kilometers
     */
    template <typename T> requires TrackPointRange<T>
    double totalDistance(T&& points);

    /**
     *  Calculates the total distance of a range of elements
     *
     *  Each element is measured on its own and the results are summed,
     *  so the gaps between consecutive elements (for example, between two segments) are not being take in account
     *
     * @tparam T A range of elements that have a totalDistance() of their own, such as TrackSegment, Track; the elements must satisfy the DistanceCalculableRange concept
     * @param elements The elements to measure
     * @return The sum of distances of all elements
     */
    template <typename T> requires DistanceCalculableRange<T>
    double totalDistance(T&& elements);

    /**
     * Smooths the elevation of TrackPoints in a given range using centered moving average.
     *
     * @tparam T A range of TrackPoints to be smoothed by the elevation
     * @param points The points to be smoothed by the elevation
     * @param windowSize The size of the moving average window
     * @return A range view of TrackPoints with smoothed elevation data
     */
    template <typename T> requires TrackPointRange<T>
    auto movingAverageElevation(T&& points, int windowSize = 5);

    /**
     * Calculates the total elevation gain and loss of the given range of TrackPoints
     *
     * @tparam T A range of TrackPoints to calculate elevation data from
     * @param points The points used in the elevation calculation
     * @param options Configuration parameters controlling smoothing and elevation threshold
     * @return The total elevation gain and loss of the points in meters
     */
    template<typename T> requires TrackPointRange<T>
    Elevation elevation(T&& points, ElevationOptions options = {});

    /**
     * Calculates the total elevation gain of the given range of TrackPoints
     *
     * @tparam T A range of TrackPoints to calculate elevation gain from
     * @param points The points used in the elevation gain calculation
     * @param options Configuration parameters controlling smoothing and elevation threshold
     * @return The total elevation gain of the points in meters
     */
    template <typename T> requires TrackPointRange<T>
    auto elevationGain(T&& points, ElevationOptions options = {});

    /**
     * Calculates the total elevation gain of the given elements
     *
     * @tparam T A range of elements that have an elevationGain() of their own such as TrackSegment, Track; the elements must satisfy the ElevationGainCalculableRange concept
     * @param elements The elements to sum up their elevation gain
     * @param options Configuration parameters controlling smoothing and elevation threshold
     * @return The total elevation gain of the given elements in meters
     */
    template <typename T> requires ElevationGainCalculableRange<T>
    double elevationGain(T&& elements, ElevationOptions options = {});

    /**
     * Calculates the total elevation loss of the given range of TrackPoints
     *
     * @tparam T A range of TrackPoints to calculate elevation loss from
     * @param points The points used in the elevation loss calculation
     * @param options Configuration parameters controlling smoothing and elevation threshold
     * @return The total elevation loss of the points in meters
     */
    template <typename T> requires TrackPointRange<T>
    auto elevationLoss(T&& points, ElevationOptions options = {});

    /**
     * Calculates the total elevation loss of the given elements
     *
     * @tparam T A range of elements that have an elevationLoss() of their own such as TrackSegment, Track; the elements must satisfy the ElevationLossCalculableRange concept
     * @param elements The elements to sum up their elevation loss
     * @param options Configuration parameters controlling smoothing and elevation threshold
     * @return The total elevation loss of the given elements in meters
     */
    template <typename T> requires ElevationLossCalculableRange<T>
    double elevationLoss(T&& elements, ElevationOptions options = {});

    /**
     * Calculates the average speed of all points having a valid time
     *
     * @tparam T A range of points that satisfies the TrackPointRange concept
     * @param points The points to calculate the speed on
     * @return Speed in m/s
     */
    template <typename T> requires TrackPointRange<T>
    double averageSpeed(T&& points);

    /**
     * Calculates elapsed times and distances
     *
     * @tparam T A range of points that satisfies the TrackPointRange concept
     * @param points The points to calculate the data for
     * @return Elapsed time in seconds and distance in kilometers
     */
    template <typename T> requires TrackPointRange<T>
    TimeDistance timedDistance(T&& points);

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

    template <typename T> requires TrackPointRange<T>
    std::chrono::seconds totalElapsedTime(T&& points) {
        auto validPoints { points | std::views::filter([](const TrackPoint& p){ return p.time.has_value(); }) };

        auto it { std::ranges::begin(validPoints) };
        auto end { std::ranges::end(validPoints) };

        if (it == end) { return std::chrono::seconds(0); }

        const auto firstTime { it->time.value() };
        auto lastTime { firstTime };

        for (; it != end; ++it) {
            lastTime = it->time.value();
        }

        return elapsedTime(firstTime, lastTime);
    }

    inline std::chrono::seconds totalElapsedTime(const Document& document) { return totalElapsedTime(document.tracks); }
    inline std::chrono::seconds totalElapsedTime(const Track& track) { return totalElapsedTime(track.segments); }
    inline std::chrono::seconds totalElapsedTime(const TrackSegment& segment) { return totalElapsedTime(segment.points); }

    template <typename T> requires ElapsedTimeCalculableRange<T>
    std::chrono::seconds totalElapsedTime(T&& elements) {
        std::chrono::seconds result {};
        for (const auto& element : elements) {
            result += totalElapsedTime(element);
        }

        return result;
    }

    template <typename T> requires TrackPointRange<T>
    double totalDistance(T&& points) {
        // haversineDistance is overloaded so using a lambda to resolve correct call
        return sumAdjacent(points, [](const TrackPoint& p1, const TrackPoint& p2) {
            return haversineDistance(p1, p2);
        });
    }

    inline double totalDistance(const Document& document) { return totalDistance(document.tracks); }
    inline double totalDistance(const Track& track) { return totalDistance(track.segments); }
    inline double totalDistance(const TrackSegment& segment) { return totalDistance(segment.points); }

    template <typename T> requires DistanceCalculableRange<T>
    double totalDistance(T&& elements) {
        double result { 0.0 };
        for (const auto& element : elements) {
            result += totalDistance(element);
        }

        return result;
    }

    template <typename T> requires TrackPointRange<T>
    auto movingAverageElevation(T&& points, int windowSize) {
        // When returning some kind of a view, std::forward needs to be called on the points,
        // this is important when calling the movingAverage function with an rvalue

        // points itself is an lvalue
        // the && in T&& points is a forwarding reference in a function template, it binds to both lvalues and rvalues

        // reference collapsing:
        // U& + && collapses to U&
        // U + && stays U&&

        // std::forward just casts points via the above two rules using reference collapsing
        // (std::forward<T>(x) == static_cast<T&&>(x))


        // if caller passes lvalue of U, T is deduced as U&, std::forward makes it U& (static_cast<U& &&>(points)
        // which collapses from U& && to U&), and that is lvalue reference keeping it lvalue

        // if caller passes rvalue of U, T is deduced as U, std::forward makes it U&& (static_cast<U&&>(points),
        // which is rvalue reference making it rvalue again


        // Lets say we call movingAverage like this:
        // auto result = movingAverage(getData());

        // getData() returns a temporary vector

        // owning_view is a view that has unique ownership of a range. It is move-only and stores that range within it.
        // ref_view is a view of the elements of some other range. It wraps a reference to that range.


        // With std::forward, points itself is an lvalue, std::forward casts it back to its original type which in
        // this case is rvalue and the temporary vector gets moved into an owning_view inside the returned pipeline

        // without std::forward, points itself is an lvalue, so the ranges lib sees it as lvalue and creates a ref_view
        // pointing at the temporary vector, the temporary dies at the end of auto result = movingAverage(getData());
        // and we get a dangling result

        return std::forward<T>(points)
            | std::views::filter([](const auto& point){ return point.elevation.has_value(); })
            | std::views::slide(windowSize)
            | std::views::transform([windowSize](auto window) {

                const auto sum {
                    // Cannot use std::accumulate because the begin and end iterators of win are of a different type
                    std::ranges::fold_left(window, 0.0, [](double sum, const TrackPoint& point) {
                        return sum + point.elevation.value();
                    })
                };

                auto smoothedPointByElevation { *std::ranges::next(std::ranges::begin(window), windowSize / 2) };
                smoothedPointByElevation.elevation = sum / static_cast<double>(windowSize);
                return smoothedPointByElevation;
            });
    }

    template<typename T> requires TrackPointRange<T>
    Elevation elevation(T&& points, const ElevationOptions options) {
        auto validPoints = std::forward<T>(points)
            | std::views::filter([](const TrackPoint& point) { return point.elevation.has_value(); });

        auto calculateElevation = [threshold = options.threshold](auto&& range) -> Elevation {
            auto it { std::ranges::begin(range) };
            auto end { std::ranges::end(range) };

            if (it == end) { return {}; }

            Elevation totalElevation {};
            double anchor { (*it).elevation.value() };
            ++it;

            for (; it != end; ++it) {
                const double currentElevation { (*it).elevation.value() };
                const auto difference { currentElevation - anchor };

                if (difference >= threshold) {
                    anchor = currentElevation;
                    totalElevation.gain += difference;
                } else if (difference <= -threshold) {
                    anchor = currentElevation;
                    totalElevation.loss += -difference;
                }
            }

            return totalElevation;
        };

        if (options.movingAverageWindowSize <= 1) { return calculateElevation(validPoints); }

        auto it { std::ranges::begin(validPoints) };
        const auto end { std::ranges::end(validPoints) };
        int count { 0 };
        while (it != end && count < options.movingAverageWindowSize) {
            ++count;
            ++it;
        }
        if (count < options.movingAverageWindowSize) { return calculateElevation(validPoints); }

        return calculateElevation(movingAverageElevation(validPoints, options.movingAverageWindowSize));
    }

    template<typename T> requires TrackPointRange<T>
    auto elevationGain(T&& points, const ElevationOptions options) {
        return elevation(std::forward<T>(points), options).gain;
    }

    inline double elevationGain(const Document& document, const ElevationOptions options) {
        return elevationGain(document.tracks, options);
    }
    inline double elevationGain(const Track& track, const ElevationOptions options) {
        return elevationGain(track.segments, options);
    }
    inline double elevationGain(const TrackSegment& segment, const ElevationOptions options) {
        return elevationGain(segment.points, options);
    }

    template <typename T> requires ElevationGainCalculableRange<T>
    double elevationGain(T&& elements, const ElevationOptions options) {
        double result { 0.0 };
        for (const auto& element : elements) {
            result += elevationGain(element, options);
        }

        return result;
    }

    template<typename T> requires TrackPointRange<T>
    auto elevationLoss(T&& points, const ElevationOptions options) {
        return elevation(std::forward<T>(points), options).loss;
    }

    inline double elevationLoss(const Document& document, const ElevationOptions options) {
        return elevationLoss(document.tracks, options);
    }
    inline double elevationLoss(const Track& track, const ElevationOptions options) {
        return elevationLoss(track.segments, options);
    }
    inline double elevationLoss(const TrackSegment& segment, const ElevationOptions options) {
        return elevationLoss(segment.points, options);
    }

    template <typename T> requires ElevationLossCalculableRange<T>
    double elevationLoss(T&& elements, const ElevationOptions options) {
        double result { 0.0 };
        for (const auto& element : elements) {
            result += elevationLoss(element, options);
        }

        return result;
    }

    template<typename T> requires TrackPointRange<T>
    double averageSpeed(T &&points) {
        return toSpeed(timedDistance(std::forward<T>(points)));
    }

    inline double averageSpeed(const Document& document) {
        return toSpeed(timedDistance(document));
    }
    inline double averageSpeed(const Track& track) {
        return toSpeed(timedDistance(track));
    }
    inline double averageSpeed(const TrackSegment& segment) {
        return toSpeed(timedDistance(segment));
    }

    template<typename T> requires TrackPointRange<T>
    TimeDistance timedDistance(T &&points) {
        auto valid { std::forward<T>(points) | std::views::filter([](const TrackPoint& point) {
            return point.time.has_value();
        }) };

        return { .time = totalElapsedTime(valid), .distance = totalDistance(valid) };
    }

    inline TimeDistance timedDistance(const Document& document) {
        TimeDistance result {};
        for (const auto& track : document.tracks) {
            const auto [time, distance] { timedDistance(track) };
            result.time += time;
            result.distance += distance;
        }
        return result;
    }
    inline TimeDistance timedDistance(const Track& track) {
        TimeDistance result {};
        for (const auto& segment : track.segments) {
            const auto [time, distance] { timedDistance(segment) };
            result.time += time;
            result.distance += distance;
        }
        return result;
    }
    inline TimeDistance timedDistance(const TrackSegment& segment) {
        return timedDistance(segment.points);
    }
}
