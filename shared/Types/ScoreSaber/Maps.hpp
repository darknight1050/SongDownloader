#pragma once

#include <algorithm>
#include <optional>
#include <string>
#include <vector>

namespace ScoreSaber {
    struct MapRealm {
        std::string leaderboardStatus;
        float stars{};
        std::optional<std::string> rankedAt;
        std::optional<std::string> qualifiedAt;
        std::optional<std::string> lovedAt;

        const std::string& GetLeaderboardStatus() const { return leaderboardStatus; }
        const float& GetStars() const { return stars; }
        std::optional<std::string> GetRankedAt() const { return rankedAt; }
        std::optional<std::string> GetQualifiedAt() const { return qualifiedAt; }
        std::optional<std::string> GetLovedAt() const { return lovedAt; }

        bool operator==(const MapRealm&) const = default;
    };

    struct MapLeaderboard {
        int id{};
        int difficulty{};
        std::string gameMode;
        std::string rawDifficulty;
        MapRealm realm;

        const int& GetId() const { return id; }
        const int& GetDifficulty() const { return difficulty; }
        const std::string& GetGameMode() const { return gameMode; }
        const std::string& GetRawDifficulty() const { return rawDifficulty; }
        const MapRealm& GetRealm() const { return realm; }

        bool operator==(const MapLeaderboard&) const = default;
    };

    struct Map {
        int id{};
        std::string hash;
        std::optional<std::string> bsid;
        std::string songName;
        std::string songSubName;
        std::string songAuthorName;
        std::string levelAuthorName;
        std::string coverUrl;
        int totalScores{};
        int dailyScores{};
        std::vector<MapLeaderboard> leaderboards;

        const int& GetId() const { return id; }
        const std::string& GetHash() const { return hash; }
        std::optional<std::string> GetBsid() const { return bsid; }
        const std::string& GetSongName() const { return songName; }
        const std::string& GetSongSubName() const { return songSubName; }
        const std::string& GetSongAuthorName() const { return songAuthorName; }
        const std::string& GetLevelAuthorName() const { return levelAuthorName; }
        const std::string& GetCoverUrl() const { return coverUrl; }
        const int& GetTotalScores() const { return totalScores; }
        const int& GetDailyScores() const { return dailyScores; }
        const std::vector<MapLeaderboard>& GetLeaderboards() const { return leaderboards; }

        bool GetRanked() const {
            return std::any_of(leaderboards.begin(), leaderboards.end(), [](const auto& leaderboard) {
                return leaderboard.GetRealm().GetLeaderboardStatus() == "RANKED";
            });
        }

        bool operator==(const Map&) const = default;
    };

    struct MapsMetadata {
        int page{};
        int itemsPerPage{};
        unsigned int totalItems{};
        int totalPages{};

        const int& GetPage() const { return page; }
        const int& GetItemsPerPage() const { return itemsPerPage; }
        const unsigned int& GetTotalItems() const { return totalItems; }
        const int& GetTotalPages() const { return totalPages; }

        bool operator==(const MapsMetadata&) const = default;
    };

    struct Maps {
        std::vector<Map> data;
        MapsMetadata metadata;

        const std::vector<Map>& GetData() const { return data; }
        const MapsMetadata& GetMetadata() const { return metadata; }

        bool operator==(const Maps&) const = default;
    };
}
