#pragma once

#include <string>

namespace ScoreSaber {
    struct Difficulty_t {
        int leaderboardId{};
        int difficulty{};
        std::string gameMode;
        std::string difficultyRaw;

        const int& GetLeaderboardId() const { return leaderboardId; }
        const int& GetDifficulty() const { return difficulty; }
        const std::string& GetGameMode() const { return gameMode; }
        const std::string& GetDifficultyRaw() const { return difficultyRaw; }

        bool operator==(const Difficulty_t&) const = default;
    };
}
