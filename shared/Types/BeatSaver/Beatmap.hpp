#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <variant>
#include <vector>

#include "../../_config.h"
#include "User.hpp"
#include "Metadata.hpp"
#include "Stats.hpp"
#include "BeatmapVersion.hpp"

namespace BeatSaver {
    struct Beatmap;
    namespace API {
        SONGDOWNLOADER_EXPORT void DownloadBeatmapAsync(const BeatSaver::Beatmap& beatmap, std::function<void(bool)> finished, std::function<void(float)> progressUpdate);
        SONGDOWNLOADER_EXPORT void GetCoverImageAsync(const BeatSaver::Beatmap& beatmap, std::function<void(std::vector<uint8_t>)> finished, std::function<void(float)> progressUpdate);
    }

    // BeatSaver returns a user object for curated maps. Older responses used a string.
    struct Curator {
        std::string name;
        bool operator==(const Curator&) const = default;
    };

    struct Beatmap {
        std::string id;
        std::string name;
        std::string description;
        BeatSaver::UserDetail uploader;
        BeatSaver::Metadata metadata;
        BeatSaver::Stats stats;
        std::string uploaded;
        bool automapper{};
        bool ranked{};
        bool qualified{};
        std::vector<BeatSaver::BeatmapVersion> versions;
        std::optional<std::variant<std::string, Curator>> curator;

        const std::string& GetId() const { return id; }
        const std::string& GetName() const { return name; }
        const std::string& GetDescription() const { return description; }
        const BeatSaver::UserDetail& GetUploader() const { return uploader; }
        const BeatSaver::Metadata& GetMetadata() const { return metadata; }
        const BeatSaver::Stats& GetStats() const { return stats; }
        const std::string& GetUploaded() const { return uploaded; }
        const bool& GetAutomapper() const { return automapper; }
        const bool& GetRanked() const { return ranked; }
        const bool& GetQualified() const { return qualified; }
        const std::vector<BeatSaver::BeatmapVersion>& GetVersions() const { return versions; }
        std::optional<std::string> GetCurator() const {
            if (!curator) return std::nullopt;
            if (auto text = std::get_if<std::string>(&*curator)) return *text;
            return std::get<Curator>(*curator).name;
        }

        inline void DownloadLatestBeatmapAsync(std::function<void(bool)> finished, std::function<void(float)> progressUpdate) const {
            BeatSaver::API::DownloadBeatmapAsync(*this, finished, progressUpdate);
        }
        inline void GetLatestCoverImageAsync(std::function<void(std::vector<uint8_t>)> finished, std::function<void(float)> progressUpdate) const {
            BeatSaver::API::GetCoverImageAsync(*this, finished, progressUpdate);
        }

        bool operator==(const Beatmap&) const = default;
    };
}
