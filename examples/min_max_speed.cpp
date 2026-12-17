#include <iostream>

#include "gpxpp/gpxpp.h"

int main() {
    auto document { gpxpp::loadDocument(DATA_DIR "test.gpx") };
    if (!document.has_value()) {
        std::cout << toString(document.error()) << std::endl;
        return 1;
    }

    auto documentExtremes { gpxpp::speedExtremes(document.value()) };
    if (!documentExtremes) { std::cout << "Unable to get document speed extremes" << std::endl; }
    auto [documentMinSpeed, documentMaxSpeed] { documentExtremes.value() };

    std::cout << std::format("Document: Min speed: {} m/s = {} km/h, max speed: {} m/s = {} km/h",
        documentMinSpeed, gpxpp::toKph(documentMinSpeed), documentMaxSpeed, gpxpp::toKph(documentMaxSpeed));



    auto trackExtremes { gpxpp::speedExtremes(document.value().tracks.at(0)) };
    if (!trackExtremes) { std::cout << "Unable to get track speed extremes" << std::endl;  };
    auto [trackMinSpeed, trackMaxSpeed] { trackExtremes.value() };

    std::cout << std::format("\nTrack: Min speed: {} m/s = {} km/h, max speed: {} m/s = {} km/h",
        trackMinSpeed, gpxpp::toKph(trackMinSpeed), trackMaxSpeed, gpxpp::toKph(trackMaxSpeed));



    auto segmentExtremes { gpxpp::speedExtremes(document.value().tracks.at(0).segments.at(1)) };
    if (!segmentExtremes) { std::cout << "Unable to get segment speed extremes" << std::endl; }
    auto [segmentMinSpeed, segmentMaxSpeed] { segmentExtremes.value() };

    std::cout << std::format("\nSegment: Min speed: {} m/s = {} km/h, max speed: {} m/s = {} km/h",
        segmentMinSpeed, gpxpp::toKph(segmentMinSpeed), segmentMaxSpeed, gpxpp::toKph(segmentMaxSpeed));

}