#pragma once

#include <mutex>
#include <string>
#include <utility>

namespace SongDownloader::Json {
    // The UI snapshots the error on the completing thread before scheduling
    // the row update. A concurrent request can replace the public last error.
    inline thread_local std::string requestError;

    inline void SetError(std::string& lastError, std::string value) {
        requestError = std::move(value);
        static std::mutex mutex;
        std::lock_guard lock(mutex);
        lastError = requestError;
    }
}
