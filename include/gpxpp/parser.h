#pragma once
#include <string_view>
#include <optional>
#include <chrono>
#include <expected>
#include <filesystem>

#include "gpxpp/types/document.h"

namespace gpxpp {

    enum class DocumentParseError {
        LoadFileFailed,
        GpxNodeMissing
    };

    std::string toString(DocumentParseError error);

    std::expected<Document, DocumentParseError> loadDocument(const std::filesystem::path& path);
    std::optional<std::chrono::sys_seconds> parseTime(std::string_view sv);

}
