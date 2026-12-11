#include "pugixml.hpp"
#include "gpxpp/parser.h"

#include <iostream>
#include <sstream>
#include <string_view>
#include <chrono>
#include <expected>
#include <filesystem>

#include "gpxpp/types/document.h"

namespace gpxpp {
    std::string toString(const DocumentParseError error) {
        switch (error) {
            case DocumentParseError::GpxNodeMissing:
                return "The file has no <gpx> node";
            case DocumentParseError::LoadFileFailed:
                return "Failed to load the file";
            default:
                return "An error occurred while parsing the file";
        }
    }

    std::expected<Document, DocumentParseError> loadDocument(const std::filesystem::path& path) {
        pugi::xml_document xmlDocument;

        if (!xmlDocument.load_file(path.c_str())) {
            return std::unexpected(DocumentParseError::LoadFileFailed);
        }

        pugi::xml_node gpxNode { xmlDocument.child("gpx") };
        if (!gpxNode) {
            return std::unexpected(DocumentParseError::GpxNodeMissing);
        }

        Document document;

        for (pugi::xml_node trkNode : gpxNode.children("trk")) {
            Track track;

            if (pugi::xml_node trkName = trkNode.child("name")) { track.name = trkName.text().as_string(); }
            if (pugi::xml_node trkDes = trkNode.child("desc")) { track.description = trkDes.text().as_string(); }
            if (pugi::xml_node trkType = trkNode.child("type")) { track.type = trkType.text().as_string(); }

            for (pugi::xml_node trksegNode : trkNode.children("trkseg")) {
                TrackSegment trackSegment;

                for (pugi::xml_node trkptNode : trksegNode.children("trkpt")) {
                    TrackPoint trackPoint {
                        .lat = trkptNode.attribute("lat").as_double(),
                        .lon = trkptNode.attribute("lon").as_double()
                    };

                    if (pugi::xml_node eleNode = trkptNode.child("ele")) {
                        trackPoint.elevation = eleNode.text().as_double();
                    }

                    if (pugi::xml_node timeNode = trkptNode.child("time")) {
                        trackPoint.time = parseTime(timeNode.text().as_string());
                    }

                    trackSegment.points.push_back(trackPoint);
                }

                track.segments.push_back(trackSegment);
            }

            document.tracks.push_back(track);
        }

        return document;
    }

    std::optional<std::chrono::sys_seconds> parseTime(std::string_view sv) {
        std::istringstream iss { std::string { sv } };
        std::chrono::sys_seconds out {};

        iss >> std::chrono::parse("%FT%TZ", out);
        if (iss.fail()) {
            return {};
        }
        return out;
    }

}
