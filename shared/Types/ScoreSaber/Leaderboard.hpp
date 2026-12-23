#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "../../_config.h"
#include "Difficulty.hpp"

namespace ScoreSaber {
    struct Leaderboard;
    namespace API {
        SONGDOWNLOADER_EXPORT void GetCoverImageAsync(const ScoreSaber::Leaderboard& ldb, std::function<void(std::vector<uint8_t>)> finished, std::function<void(float)> progressUpdate);
    }

    struct Leaderboard {
        int id{};
        std::string songHash;
        std::string songName;
        std::string songSubName;
        std::string songAuthorName;
        std::string levelAuthorName;
        Difficulty_t difficulty;
        int maxScore{};
        std::optional<int> maxScoreEx;
        std::string createdDate;
        std::optional<std::string> rankedDate;
        std::optional<std::string> qualifiedDate;
        std::optional<std::string> lovedDate;
        bool ranked{};
        bool qualified{};
        bool loved{};
        float maxPP{};
        float stars{};
        int plays{};
        int dailyPlays{};
        bool positiveModifiers{};
        std::string coverImage;
        std::optional<std::vector<Difficulty_t>> difficulties;

        const int& GetId() const { return id; }
        const std::string& GetSongHash() const { return songHash; }
        const std::string& GetSongName() const { return songName; }
        const std::string& GetSongSubName() const { return songSubName; }
        const std::string& GetSongAuthorName() const { return songAuthorName; }
        const std::string& GetLevelAuthorName() const { return levelAuthorName; }
        const Difficulty_t& GetDifficulty() const { return difficulty; }
        const int& GetMaxScore() const { return maxScore; }
        std::optional<int> GetMaxScoreEx() const { return maxScoreEx; }
        const std::string& GetCreatedDate() const { return createdDate; }
        std::optional<std::string> GetRankedDate() const { return rankedDate; }
        std::optional<std::string> GetQualifiedDate() const { return qualifiedDate; }
        std::optional<std::string> GetLovedDate() const { return lovedDate; }
        const bool& GetRanked() const { return ranked; }
        const bool& GetQualified() const { return qualified; }
        const bool& GetLoved() const { return loved; }
        float GetMaxPP() const { return maxPP; }
        float GetStars() const { return stars; }
        const int& GetPlays() const { return plays; }
        const int& GetDailyPlays() const { return dailyPlays; }
        const bool& GetPositiveModifiers() const { return positiveModifiers; }
        const std::string& GetCoverImage() const { return coverImage; }
        std::optional<std::vector<Difficulty_t>> GetDifficulties() const { return difficulties; }

        inline void GetCoverImageAsync(std::function<void(std::vector<uint8_t>)> finished, std::function<void(float)> progressUpdate = nullptr) const {
            ScoreSaber::API::GetCoverImageAsync(*this, finished, progressUpdate);
        }

        bool operator==(const Leaderboard&) const = default;
    };
}
