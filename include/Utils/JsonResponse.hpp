#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <rfl/FailFast.hpp>
#include <rfl/Flatten.hpp>
#include <rfl/json.hpp>

namespace SongDownloader::Json {
    struct ApiError {
        std::optional<int> statusCode;
        std::optional<bool> success;
        std::optional<std::string> error;
        std::optional<std::string> message;
        std::optional<std::vector<std::string>> errors;

        bool Failed() const {
            return error || statusCode.value_or(0) >= 400 || !success.value_or(true) || (errors && !errors->empty());
        }

        std::string Message(std::string fallback) const {
            if (message && !message->empty()) return *message;
            if (error && !error->empty()) return *error;
            if (errors && !errors->empty() && !errors->front().empty()) return errors->front();
            return fallback;
        }
    };

    template<class T>
    struct Response {
        rfl::Flatten<T> payload;
        rfl::Flatten<ApiError> status;
    };

    template<class T>
    std::optional<T> Parse(std::string_view service, long httpCode, std::string_view body, std::string& error) {
        error.clear();
        const bool ok = httpCode >= 200 && httpCode < 300;
        const auto fallback = [&] {
            return std::string(service) + " request failed (HTTP " + std::to_string(httpCode) + ")";
        };
        if (ok) {
            // Check for embedded errors even in a complete 200 response.
            auto result = rfl::json::read<Response<T>, rfl::FailFast>(body);
            if (result) {
                const auto& status = result->status.get();
                if (!status.Failed()) return std::move(result->payload.get());
                error = status.Message(fallback());
                return std::nullopt;
            }
            error = result.error().what();
        }

        // Error-only responses generally omit the required payload fields.
        auto status = rfl::json::read<ApiError>(body);
        if (!status) error = fallback();
        else if (!ok || status->Failed()) error = status->Message(fallback());
        return std::nullopt;
    }
}
