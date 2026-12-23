#pragma once

#include <optional>
#include <vector>

#include "Beatmap.hpp"
#include "User.hpp"

namespace BeatSaver {
    struct SearchInfo {
        int total{};
        int pages{};

        const int& GetTotal() const { return total; }
        const int& GetPages() const { return pages; }

        bool operator==(const SearchInfo&) const = default;
    };

    struct Page {
        std::vector<BeatSaver::Beatmap> docs;
        std::optional<BeatSaver::SearchInfo> info;
        std::optional<BeatSaver::UserDetail> user;

        const std::vector<BeatSaver::Beatmap>& GetDocs() const { return docs; }
        std::optional<BeatSaver::SearchInfo> GetInfo() const { return info; }
        std::optional<BeatSaver::UserDetail> GetUser() const { return user; }

        bool operator==(const Page&) const = default;
    };
}
