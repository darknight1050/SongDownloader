#pragma once

#include <vector>

#include "Song.hpp"

namespace ScoreSaber {
    struct Page {
        std::vector<ScoreSaber::Song> songs;

        const std::vector<ScoreSaber::Song>& GetSongs() const { return songs; }

        bool operator==(const Page&) const = default;
    };
}
