#pragma once

#include "common.h"
#include "gpxpp/types/document.h"
#include "gpxpp/types/track.h"
#include "gpxpp/types/track_segment.h"
#include "gpxpp/statistics/total_time.h"
#include "gpxpp/statistics/total_distance.h"

namespace gpxpp {
    // TYPES -----------------------------------------------------------------------------------------------------------

    /**
     * A struct holding time and distance data
     */
    struct TimeDistance {
        std::chrono::seconds time {};
        double distance {};

        TimeDistance& operator+=(const TimeDistance& rhs) {
            time += rhs.time;
            distance += rhs.distance;
            return *this;
        }
    };

    /**
     * A struct holding the minimum and maximum speed values
     */
    struct SpeedExtremes {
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
     * Calculates the minimum and maximum speed between two adjacent points in the document
     *
     * @param document The document in which to search for the speed extremes
     * @return The minimum and maximum speed between two adjacent points in the document
     */
    inline std::optional<SpeedExtremes> speedExtremes(const Document& document);
    /**
     * Calculates the minimum and maximum speed between two adjacent points in the track
     *
     * @param track The track in which to search for the speed extremes
     * @return The minimum and maximum speed between two adjacent points in the track
     */
    inline std::optional<SpeedExtremes> speedExtremes(const Track& track);
    /**
     * Calculates the minimum and maximum speed between two adjacent points in the segment
     *
     * @param segment The segment in which to search for the speed extremes
     * @return The minimum and maximum speed between two adjacent points in the segment
     */
    inline std::optional<SpeedExtremes> speedExtremes(const TrackSegment& segment);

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
    inline double toSpeed(const TimeDistance& distanceTime);

    // FUNCTION TEMPLATES ----------------------------------------------------------------------------------------------

    /**
     * Calculates the minimum and maximum speed between two adjacent points
     *
     * @tparam T A range of points that satisfies the TrackPointRange concept
     * @param points The points for which to calculate the extremes
     * @return The minimum and maximum speed between two adjacent points in the segment
     */
    template <typename T> requires TrackPointRange<T>
    std::optional<SpeedExtremes> speedExtremes(T&& points);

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

    inline double toSpeed(const TimeDistance& distanceTime) {
        if (distanceTime.time.count() > 0) {
            return distanceTime.distance * 1000 / static_cast<double>(distanceTime.time.count());
        }
        return 0;
    }

    inline std::optional<SpeedExtremes> speedExtremes(const Document& document) {
        SpeedExtremes result {};
        for (const auto& track : document.tracks) {
            const auto extremes { gpxpp::speedExtremes(track) };
            if (!extremes) { continue; }
            result.max = std::max(result.max, extremes.value().max);
            result.min = std::min(result.min, extremes.value().min);
        }
        return result;
    }
    inline std::optional<SpeedExtremes> speedExtremes(const Track& track) {
        SpeedExtremes result {};
        for (const auto& segment : track.segments) {
            const auto extremes { gpxpp::speedExtremes(segment) };
            if (!extremes) { continue; }
            result.max = std::max(result.max, extremes.value().max);
            result.min = std::min(result.min, extremes.value().min);
        }
        return result;
    }
    inline std::optional<SpeedExtremes> speedExtremes(const TrackSegment& segment) { return speedExtremes(segment.points); }

    template<typename T> requires TrackPointRange<T>
    std::optional<SpeedExtremes> speedExtremes(T &&points) {
        auto filtered { std::forward<T>(points)
            | std::views::filter([](const TrackPoint& p) { return p.time.has_value(); }) };

        SpeedExtremes result {};

        auto it { std::ranges::begin(filtered) };
        auto end { std::ranges::end(filtered) };

        if (it == end) { return {}; }

        TrackPoint previous = *it;
        ++it;
        if (it == end) { return {}; }

        for (; it != end; ++it) {
            const TrackPoint& current = *it;
            const auto speed { gpxpp::speed(previous, current) };
            result.max = std::max(result.max, speed);
            result.min = std::min(result.min, speed);
            previous = current;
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
            result += timedDistance(track);
        }
        return result;
    }
    inline TimeDistance timedDistance(const Track& track) {
        TimeDistance result {};
        for (const auto& segment : track.segments) {
            result += timedDistance(segment);
        }
        return result;
    }
    inline TimeDistance timedDistance(const TrackSegment& segment) {
        return timedDistance(segment.points);
    }
}
