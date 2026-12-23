#pragma once

#include <optional>
#include <string>

#include "ParitySummary.hpp"

namespace BeatSaver {
    struct BeatmapDifficulty {
        float njs{};
        float offset{};
        int notes{};
        int bombs{};
        int obstacles{};
        double nps{};
        double length{};
        std::string characteristic;
        std::string difficulty;
        int events{};
        bool chroma{};
        bool me{};
        bool ne{};
        bool cinema{};
        double seconds{};
        BeatSaver::BeatmapParitySummary paritySummary;
        std::optional<float> stars;

        const float& GetNJS() const { return njs; }
        const float& GetOffset() const { return offset; }
        const int& GetNotes() const { return notes; }
        const int& GetBombs() const { return bombs; }
        const int& GetObstacles() const { return obstacles; }
        const double& GetNPS() const { return nps; }
        const double& GetLength() const { return length; }
        const std::string& GetCharacteristic() const { return characteristic; }
        const std::string& GetDifficulty() const { return difficulty; }
        const int& GetEvents() const { return events; }
        const bool& GetChroma() const { return chroma; }
        const bool& GetME() const { return me; }
        const bool& GetNE() const { return ne; }
        const bool& GetCinema() const { return cinema; }
        const double& GetSeconds() const { return seconds; }
        const BeatSaver::BeatmapParitySummary& GetParitySummary() const { return paritySummary; }
        std::optional<float> GetStars() const { return stars; }

        bool operator==(const BeatmapDifficulty&) const = default;
    };
}
