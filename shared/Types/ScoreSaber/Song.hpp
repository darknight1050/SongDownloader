#pragma once

#include <charconv>
#include <limits>
#include <stdexcept>
#include <string>
#include <variant>

namespace ScoreSaber {
    // The legacy endpoint sends both quoted and numeric IDs.
    struct LegacyUid {
        using ReflectionType = std::variant<int, std::string>;
        int value{};

        static LegacyUid from_reflection(const ReflectionType& id) {
            if (auto number = std::get_if<int>(&id)) return {*number};
            const auto& text = std::get<std::string>(id);
            int result;
            const auto end = text.data() + text.size();
            auto [ptr, ec] = std::from_chars(text.data(), end, result);
            if (ec != std::errc{} || ptr != end) throw std::invalid_argument("Invalid ScoreSaber uid");
            return {result};
        }

        ReflectionType reflection() const { return value; }
        bool operator==(const LegacyUid&) const = default;
    };

    // Keep the integer getter for consumers even when the API sends a fractional BPM.
    struct LegacyBpm {
        using ReflectionType = double;
        double exact{};
        int value{};

        static LegacyBpm from_reflection(double bpm) {
            if (!(bpm >= 0 && bpm <= std::numeric_limits<int>::max()))
                throw std::invalid_argument("Invalid ScoreSaber bpm");
            return {bpm, static_cast<int>(bpm)};
        }

        double reflection() const { return exact; }
        bool operator==(const LegacyBpm&) const = default;
    };

    struct Song {
        LegacyUid uid;
        std::string id;
        std::string name;
        std::string songSubName;
        std::string songAuthorName;
        std::string levelAuthorName;
        LegacyBpm bpm;
        std::string diff;
        std::string scores;
        int scores_day{};
        int ranked{};
        float stars{};
        std::string image;

        const int& GetUid() const { return uid.value; }
        const std::string& GetId() const { return id; }
        const std::string& GetName() const { return name; }
        const std::string& GetSongSubName() const { return songSubName; }
        const std::string& GetSongAuthorName() const { return songAuthorName; }
        const std::string& GetLevelAuthorName() const { return levelAuthorName; }
        const int& GetBpm() const { return bpm.value; }
        const std::string& GetDiff() const { return diff; }
        const std::string& GetScores() const { return scores; }
        const int& GetScores_day() const { return scores_day; }
        const int& GetRanked() const { return ranked; }
        const float& GetStars() const { return stars; }
        const std::string& GetImage() const { return image; }

        bool operator==(const Song&) const = default;
    };
}
