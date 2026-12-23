#pragma once

#include <optional>
#include <string>

#include "UserStats.hpp"

namespace BeatSaver {
    struct UserDetail {
        int id{};
        std::string name;
        std::optional<std::string> hash;
        std::string avatar;
        std::optional<bool> testplay;
        std::optional<BeatSaver::UserStats> stats;

        const int& GetId() const { return id; }
        const std::string& GetUsername() const { return name; }
        std::optional<std::string> GetHash() const { return hash; }
        const std::string& GetAvatarURL() const { return avatar; }
        std::optional<bool> GetTestplay() const { return testplay; }
        std::optional<BeatSaver::UserStats> GetStats() const { return stats; }

        bool operator==(const UserDetail&) const = default;
    };
}
