#pragma once

#include "Utils/ApiError.hpp"
#include "Utils/JsonResponse.hpp"
#include "Utils/WebUtils.hpp"

namespace SongDownloader::Json {
    template<class T>
    std::optional<T> Decode(std::string_view service, long code, std::string_view body, std::string& lastError) {
        std::string error;
        auto result = Parse<T>(service, code, body, error);
        SetError(lastError, std::move(error));
        return result;
    }

    template<class T>
    std::optional<T> Get(std::string_view service, std::string url, std::string& lastError) {
        std::string body;
        const auto code = WebUtils::Get(std::move(url), body);
        return Decode<T>(service, code, body, lastError);
    }

    template<class T>
    void GetAsync(std::string service, std::string url, std::string& lastError,
                  std::function<void(std::optional<T>)> finished) {
        WebUtils::GetAsync(std::move(url),
            [service = std::move(service), &lastError, finished = std::move(finished)](long code, std::string body) {
                auto result = Decode<T>(service, code, body, lastError);
                if (finished) finished(std::move(result));
            });
    }
}
