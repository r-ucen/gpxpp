#pragma once


namespace gpxpp {
    // TYPES -----------------------------------------------------------------------------------------------------------

    /**
     * Holds the configuration for the moving time algorithm
     */
    struct MovingTimeOptions {
        /**
         * A minimum speed in m/s between two adjacent points for the time between them to count as moving time, default 0.2 m/s
         */
        double threshold { 0.2 };

        static constexpr MovingTimeOptions walking(){ return { .threshold = 0.2 }; } // Matches Strava walking activity
        static constexpr MovingTimeOptions running(){ return { .threshold = 1609.344 / 1800.0 }; } // Strava uses this value for the running activity type (pace of 30min/mile)
    };

    // FUNCTIONS -------------------------------------------------------------------------------------------------------

    /**
     * Calculates the moving time of all tracks in the document
     *
     * @param document The document to get the moving time of
     * @return The total moving time in seconds
     */
    inline std::chrono::seconds movingTime(const Document& document);
    /**
     * Calculates the moving time of all segments in the track
     *
     * @param track The track to get the moving time of
     * @return The total moving time in seconds
     */
    inline std::chrono::seconds movingTime(const Track& track);
    /**
     * Calculates the moving time of all points with valid time in the segment
     *
     * @param segment The segment to get the moving time of
     * @return The total moving time in seconds
     */
    inline std::chrono::seconds movingTime(const TrackSegment& segment);

    // CONCEPTS --------------------------------------------------------------------------------------------------------

    /// Requires that movingTime() can be called with an element of range T
    /// and returns a value convertible to std::chrono::seconds
    template <typename T>
    concept MovingTimeCalculableElementOfRange = requires
    (std::ranges::range_reference_t<T> element) {
        { movingTime(element) } -> std::convertible_to<std::chrono::seconds>;
    };

    /// Requires T to be a forward_range whose elements are not TrackPoints and can be passed to movingTime()
    template <typename T>
    concept MovingTimeCalculableRange = OtherThanTrackPointRange<T>
    && MovingTimeCalculableElementOfRange<T>;

    // FUNCTION TEMPLATES ----------------------------------------------------------------------------------------------

    /**
     * Calculates the moving time of a range of elements
     *
     * Each element is measured on its own and the results are summed,
     * so the gaps between consecutive elements (for example, between two segments) are not being take in account
     *
     * @tparam T  A range of elements that have a movingTime() of their own, such as TrackSegment, Track; the elements must satisfy the MovingTimeCalculableRange concept
     * @param elements The given elements, for which to sum the moving times
     * @return The sum of moving times of all elements in seconds
     */
    template <typename T> requires MovingTimeCalculableRange<T>
    std::chrono::seconds movingTime(T&& elements);

    /**
     * Calculates the moving time of the given points
     *
     * The time between two adjacent points is counted only if the speed between them is above options.threshold.
     * Points without a timestamp are ignored
     *
     * @tparam T A range of TrackPoints
     * @param points The points for which to calculate the moving time
     * @param options Configuration parameters controlling the speed threshold
     * @return The moving time in seconds
     */
    template <typename T> requires TrackPointRange<T>
    std::chrono::seconds movingTime(T&& points, MovingTimeOptions options = {});

    // DEFINITIONS -----------------------------------------------------------------------------------------------------

    template <typename T> requires TrackPointRange<T>
    std::chrono::seconds movingTime(T&& points, MovingTimeOptions options) {
        auto filtered { std::forward<T>(points) | std::views::filter([](const TrackPoint& p) {
            return p.time.has_value();
        }) };

        return sumAdjacent(
            filtered,
            [](const TrackPoint& p1, const TrackPoint& p2){ return elapsedTime(p1, p2); },
            std::chrono::seconds { 0 },
            [options](const TrackPoint& p1, const TrackPoint& p2) {
                return speed(p1, p2) > options.threshold;
                }
            );
    }

    inline std::chrono::seconds movingTime(const Document& document) { return movingTime(document.tracks); }
    inline std::chrono::seconds movingTime(const Track& track) { return movingTime(track.segments); }
    inline std::chrono::seconds movingTime(const TrackSegment& segment) { return movingTime(segment.points); }

    template <typename T> requires MovingTimeCalculableRange<T>
    std::chrono::seconds movingTime(T&& elements) {
        std::chrono::seconds result {};
        for (const auto& element : elements) {
            result += movingTime(element);
        }

        return result;
    }
}
