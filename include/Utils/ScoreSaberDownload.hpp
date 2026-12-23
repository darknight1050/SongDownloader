#pragma once

#include "BeatSaverAPI.hpp"
#include <algorithm>
#include <cctype>
#include <string_view>

namespace BeatSaver::API::Detail {
    // ScoreSaber also lists built-in songs and legacy 32-character identifiers.
    inline bool IsBeatSaverHash(std::string_view hash) {
        return hash.size() == 40 && hash.find_first_not_of("0123456789abcdefABCDEF") == std::string_view::npos;
    }

    // A lookup by an older hash can return the current upload of the same map.
    inline const BeatmapVersion* FindVersion(const Beatmap& map, std::string_view hash) {
        for (const auto& version : map.GetVersions()) {
            if (std::ranges::equal(version.GetHash(), hash, [](unsigned char a, unsigned char b) {
                return std::toupper(a) == std::toupper(b);
            })) return &version;
        }
        return nullptr;
    }

    void DownloadScoreSaberMap(const ScoreSaber::Map& map, std::function<void(bool)> finished,
                               std::function<void(float)> progressUpdate, std::function<void()> unavailable);
}
