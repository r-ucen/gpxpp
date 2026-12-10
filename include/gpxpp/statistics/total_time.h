#pragma once
#include <chrono>

#include "common.h"
#include "gpxpp/types/document.h"
#include "gpxpp/types/track.h"
#include "gpxpp/types/track_segment.h"

namespace gpxpp {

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

    // CONCEPTS --------------------------------------------------------------------------------------------------------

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

    // TEMPLATE FUNCTIONS ----------------------------------------------------------------------------------------------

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

    // DEFINITIONS -----------------------------------------------------------------------------------------------------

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

}
