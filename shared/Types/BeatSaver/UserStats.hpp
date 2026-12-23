#pragma once

#include <optional>
#include <string>

#include "UserDiffStats.hpp"

namespace BeatSaver {
    struct UserStats {
        static constexpr int noCount = 0;
        static constexpr float noAverage = 0.0f;

        std::optional<int> totalUpvotes;
        std::optional<int> totalDownvotes;
        std::optional<int> totalMaps;
        std::optional<int> rankedMaps;
        std::optional<float> avgBpm;
        std::optional<float> avgScore;
        std::optional<float> avgDuration;
        std::optional<std::string> firstUpload;
        std::optional<std::string> lastUpload;
        BeatSaver::UserDiffStats diffStats;

        const int& GetTotalUpvotes() const { return totalUpvotes ? *totalUpvotes : noCount; }
        const int& GetTotalDownvotes() const { return totalDownvotes ? *totalDownvotes : noCount; }
        const int& GetTotalMaps() const { return totalMaps ? *totalMaps : noCount; }
        const int& GetRankedMaps() const { return rankedMaps ? *rankedMaps : noCount; }
        const float& GetAvgBpm() const { return avgBpm ? *avgBpm : noAverage; }
        const float& GetAvgScore() const { return avgScore ? *avgScore : noAverage; }
        const float& GetAvgDuration() const { return avgDuration ? *avgDuration : noAverage; }
        std::optional<std::string> GetFirstUpload() const { return firstUpload; }
        std::optional<std::string> GetLastUpload() const { return lastUpload; }
        const BeatSaver::UserDiffStats& GetDiffStats() const { return diffStats; }

        bool operator==(const UserStats&) const = default;
    };
}
