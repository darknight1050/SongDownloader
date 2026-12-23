#pragma once

#include <optional>

namespace BeatSaver {
    struct Stats {
        static constexpr int unknown = -1;

        std::optional<int> plays;
        std::optional<int> downloads;
        int upvotes{};
        int downvotes{};
        float score{};

        const int& GetPlays() const { return plays ? *plays : unknown; }
        const int& GetDownloads() const { return downloads ? *downloads : unknown; }
        const int& GetUpVotes() const { return upvotes; }
        const int& GetDownVotes() const { return downvotes; }
        const float& GetScore() const { return score; }

        bool operator==(const Stats&) const = default;
    };
}
