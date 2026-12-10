#pragma once

#include "common.h"
#include "gpxpp/types/document.h"
#include "gpxpp/types/track.h"
#include "gpxpp/types/track_segment.h"

namespace gpxpp {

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

    // CONCEPTS --------------------------------------------------------------------------------------------------------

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

    // TEMPLATE FUNCTIONS ----------------------------------------------------------------------------------------------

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

    // DEFINITIONS -----------------------------------------------------------------------------------------------------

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
}
