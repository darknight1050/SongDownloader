#pragma once

#include "Utils/WebUtils.hpp"
#include <cstdint>
#include <utility>
#include <vector>

namespace SongDownloader::Media {
    using Bytes = std::vector<uint8_t>;
    inline constexpr long Timeout = 64;

    inline Bytes Decode(long status, const std::string& body) {
        if (status < 200 || status >= 300) return {};
        return {body.begin(), body.end()};
    }

    inline Bytes Get(std::string url) {
        std::string body;
        const auto status = WebUtils::Get(std::move(url), Timeout, body);
        return Decode(status, body);
    }

    inline void GetAsync(std::string url, std::function<void(Bytes)> finished, std::function<void(float)> progress) {
        WebUtils::GetAsync(std::move(url), Timeout,
            [finished = std::move(finished)](long status, std::string body) {
                if (finished) finished(Decode(status, body));
            }, std::move(progress));
    }
}
