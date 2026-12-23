#pragma once

#include <optional>
#include <vector>

#include "Leaderboard.hpp"
#include "Metadata.hpp"

namespace ScoreSaber {
    struct Leaderboards {
        std::vector<ScoreSaber::Leaderboard> leaderboards;
        std::optional<Metadata_t> metadata;

        const std::vector<ScoreSaber::Leaderboard>& GetLeaderboards() const { return leaderboards; }
        std::optional<Metadata_t> GetMetadata() const { return metadata; }

        bool operator==(const Leaderboards&) const = default;
    };
}
