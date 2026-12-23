#pragma once

namespace BeatSaver {
    struct BeatmapParitySummary {
        int errors{};
        int warns{};
        int resets{};

        const int& GetErrors() const { return errors; }
        const int& GetWarns() const { return warns; }
        const int& GetResets() const { return resets; }

        bool operator==(const BeatmapParitySummary&) const = default;
    };
}
