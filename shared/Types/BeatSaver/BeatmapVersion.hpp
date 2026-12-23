#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "../../_config.h"
#include "Difficulty.hpp"

namespace BeatSaver {
    struct Beatmap;
    struct BeatmapVersion;
    namespace API {
        SONGDOWNLOADER_EXPORT void DownloadBeatmapAsync(const BeatSaver::Beatmap& beatmap, const BeatSaver::BeatmapVersion& beatmapVer, std::function<void(bool)> finished, std::function<void(float)> progressUpdate);
        SONGDOWNLOADER_EXPORT void GetCoverImageAsync(const BeatSaver::BeatmapVersion& beatmap, std::function<void(std::vector<uint8_t>)> finished, std::function<void(float)> progressUpdate);
    }

    struct BeatmapVersion {
        std::string createdAt;
        std::optional<int> sageScore;
        std::vector<BeatSaver::BeatmapDifficulty> diffs;
        std::optional<std::string> feedback;
        std::string hash;
        std::optional<std::string> key;
        std::string state;
        std::string downloadURL;
        std::string coverURL;
        std::string previewURL;

        const std::string& GetCreatedAt() const { return createdAt; }
        std::optional<int> GetSageScore() const { return sageScore; }
        const std::vector<BeatSaver::BeatmapDifficulty>& GetDiffs() const { return diffs; }
        std::optional<std::string> GetFeedback() const { return feedback; }
        const std::string& GetHash() const { return hash; }
        std::optional<std::string> GetKey() const { return key; }
        const std::string& GetState() const { return state; }
        const std::string& GetDownloadURL() const { return downloadURL; }
        const std::string& GetCoverURL() const { return coverURL; }
        const std::string& GetPreviewURL() const { return previewURL; }

        inline void DownloadBeatmapAsync(const BeatSaver::Beatmap& beatmap, std::function<void(bool)> finished, std::function<void(float)> progressUpdate) const {
            BeatSaver::API::DownloadBeatmapAsync(beatmap, *this, finished, progressUpdate);
        }
        inline void GetCoverImageAsync(std::function<void(std::vector<uint8_t>)> finished, std::function<void(float)> progressUpdate) const {
            BeatSaver::API::GetCoverImageAsync(*this, finished, progressUpdate);
        }

        bool operator==(const BeatmapVersion&) const = default;
    };
}
