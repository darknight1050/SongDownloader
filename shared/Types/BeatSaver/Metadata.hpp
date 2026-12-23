#pragma once

#include <string>

namespace BeatSaver {
    struct Metadata {
        float bpm{};
        int duration{};
        std::string songName;
        std::string songSubName;
        std::string songAuthorName;
        std::string levelAuthorName;

        const float& GetBPM() const { return bpm; }
        const int& GetDuration() const { return duration; }
        const std::string& GetSongName() const { return songName; }
        const std::string& GetSongSubName() const { return songSubName; }
        const std::string& GetSongAuthorName() const { return songAuthorName; }
        const std::string& GetLevelAuthorName() const { return levelAuthorName; }

        bool operator==(const Metadata&) const = default;
    };
}
