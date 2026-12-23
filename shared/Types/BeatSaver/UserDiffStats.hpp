#pragma once

namespace BeatSaver {
    struct UserDiffStats {
        int total{};
        int easy{};
        int normal{};
        int hard{};
        int expert{};
        int expertPlus{};

        const int& GetTotal() const { return total; }
        const int& GetEasy() const { return easy; }
        const int& GetNormal() const { return normal; }
        const int& GetHard() const { return hard; }
        const int& GetExpert() const { return expert; }
        const int& GetExpertPlus() const { return expertPlus; }

        bool operator==(const UserDiffStats&) const = default;
    };
}
