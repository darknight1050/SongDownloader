#pragma once

namespace ScoreSaber {
    struct Metadata_t {
        unsigned int total{};
        int page{};
        int itemsPerPage{};

        const unsigned int& GetTotal() const { return total; }
        const int& GetPage() const { return page; }
        const int& GetItemsPerPage() const { return itemsPerPage; }

        bool operator==(const Metadata_t&) const = default;
    };
}
