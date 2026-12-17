#pragma once

#include <algorithm>

#include "common.h"
#include "gpxpp/types/document.h"
#include "gpxpp/types/track.h"
#include "gpxpp/types/track_segment.h"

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
     * A struct holding the minimum and maximum elevation values
     */
    struct ElevationExtremes {
        /**
         * Defaulted to the maximum value that can be stored in a double
         */
        double min { std::numeric_limits<double>::max() };
        /**
         * Defaulted to the minimum value that can be stored in a double
         */
        double max { std::numeric_limits<double>::lowest() };
    };

    // FUNCTIONS -------------------------------------------------------------------------------------------------------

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

    // CONCEPTS --------------------------------------------------------------------------------------------------------

    // Requires that the T has a method allPoints() which returns a forward_range of TrackPoints
    template <typename T>
    concept HasAllPointsMethod = requires
    (const T& t) {
       { t.allPoints() } -> TrackPointRange;
    };

    /// Requires that elevationGain() can be called with an element of range T
    /// and returns a value convertible to double
    template <typename T>
    concept ElevationGainCalculableElementOfRange = requires
    (std::ranges::range_reference_t<T> element, ElevationOptions options) {
        { elevationGain(element, options) } -> std::convertible_to<double>;
    };

    /// Requires T to be a forward_range whose elements are not TrackPoints and can be passed to elevationGain()
    template <typename T>
    concept ElevationGainCalculableRange = OtherThanTrackPointRange<T>
    && ElevationGainCalculableElementOfRange<T>;

    /// Requires that elevationLoss() can be called with an element of range T
    /// and returns a value convertible to double
    template <typename T>
    concept ElevationLossCalculableElementOfRange = requires
    (std::ranges::range_reference_t<T> element, ElevationOptions options) {
        { elevationLoss(element, options) } -> std::convertible_to<double>;
    };

    /// Requires T to be a forward_range whose elements are not TrackPoints and can be passed to elevationLoss()
    template <typename T>
    concept ElevationLossCalculableRange = OtherThanTrackPointRange<T>
    && ElevationLossCalculableElementOfRange<T>;

    // FUNCTION TEMPLATES ----------------------------------------------------------------------------------------------

    /**
     * Returns the maximum and minimum elevation value for the given points
     *
     * @tparam T A range of TrackPoints
     * @param points The given points
     * @return A minimum and maximum elevation, if no points with valid elevation exist, returns an empty optional
     */
    template <typename T> requires TrackPointRange<T>
    std::optional<ElevationExtremes> elevationExtremes(T&& points);

    /**
     * Returns the maximum and minimum elevation value for the given element
     *
     * @tparam T A type having a allPoints method which returns a forward_range of TrackPoints
     * @param element The given element
     * @return A minimum and maximum elevation, if no points with valid elevation exist in the element, returns an empty optional
     */
    template <typename T> requires HasAllPointsMethod<T>
    std::optional<ElevationExtremes> elevationExtremes(const T& element);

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

    // DEFINITIONS -----------------------------------------------------------------------------------------------------

    template<typename T> requires TrackPointRange<T>
    std::optional<ElevationExtremes> elevationExtremes(T &&points) {
        auto filtered { std::forward<T>(points) | std::views::filter([](const TrackPoint& p) {
            return p.elevation.has_value();
        }) };

        auto [min, max] { std::ranges::minmax_element(filtered, {}, [](const TrackPoint& p) {
            return p.elevation.value();
        }) };

        if (min == std::ranges::end(filtered)) { return {}; }
        ElevationExtremes result { .min = min->elevation.value(), .max = max->elevation.value() };
        return result;
    }

    template <typename T> requires HasAllPointsMethod<T>
    std::optional<ElevationExtremes> elevationExtremes(const T& element) {
        return elevationExtremes(element.allPoints());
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
}
