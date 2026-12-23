#include "ScoreSaberAPI.hpp"

#include "CustomLogger.hpp"

#include "Utils/JsonRequest.hpp"
#include "Utils/MediaRequest.hpp"
#include "Utils/ScoreSaberRequest.hpp"

#define BASE_URL "https://scoresaber.com"
#define API_URL_DEPRECATED BASE_URL "/api.php?function=get-leaderboards"

namespace ScoreSaber::API {

    namespace Media = SongDownloader::Media;
    namespace Json = SongDownloader::Json;
    std::string exception;

    std::optional<ScoreSaber::Page> GetTrending(bool ranked, int pageIndex, int amount) {
        return Json::Get<Page>("ScoreSaber", fmt::format(API_URL_DEPRECATED "&cat=0&limit={}&page={}&ranked={}", amount, ++pageIndex, int(ranked)), exception);
    }

    std::optional<ScoreSaber::Page> GetLatestRanked(bool ranked, int pageIndex, int amount) {
        return Json::Get<Page>("ScoreSaber", fmt::format(API_URL_DEPRECATED "&cat=1&limit={}&page={}&ranked={}", amount, ++pageIndex, int(ranked)), exception);
    }

    std::optional<ScoreSaber::Page> GetTopPlayed(bool ranked, int pageIndex, int amount) {
        return Json::Get<Page>("ScoreSaber", fmt::format(API_URL_DEPRECATED "&cat=2&limit={}&page={}&ranked={}", amount, ++pageIndex, int(ranked)), exception);
    }

    std::optional<ScoreSaber::Page> GetTopRanked(bool ranked, int pageIndex, int amount) {
        return Json::Get<Page>("ScoreSaber", fmt::format(API_URL_DEPRECATED "&cat=3&limit={}&page={}&ranked={}", amount, ++pageIndex, int(ranked)), exception);
    }

    std::optional<ScoreSaber::Maps> GetMaps(ListCategory list, std::optional<bool> ranked, std::optional<bool> qualified, std::optional<bool> unique, int pageIndex) {
        try {
            auto url = Detail::MapsURL(list, {}, ranked, qualified, pageIndex);
            LOG_DEBUG("Request: {}", url);
            return Json::Get<Maps>("ScoreSaber", std::move(url), exception);
        } catch (const std::exception& e) {
            Json::SetError(exception, e.what());
            return std::nullopt;
        }
    }

    std::vector<uint8_t> GetCoverImage(const ScoreSaber::Map& map) {
        return Media::Get(map.GetCoverUrl());
    }

    std::vector<uint8_t> GetCoverImage(const ScoreSaber::Song& song) {
        return Media::Get(Detail::CoverURL(song.GetImage()));
    }

    std::vector<uint8_t> GetCoverImage(const ScoreSaber::Leaderboard& ldb) {
        return Media::Get(ldb.GetCoverImage());
    }

    void GetTrendingAsync(std::function<void(std::optional<ScoreSaber::Page>)> finished, bool ranked, int pageIndex, int amount) {
        Json::GetAsync("ScoreSaber", fmt::format(API_URL_DEPRECATED "&cat=0&limit={}&page={}&ranked={}", amount, ++pageIndex, int(ranked)), exception, std::move(finished));
    }

    void GetLatestRankedAsync(std::function<void(std::optional<ScoreSaber::Page>)> finished, bool ranked, int pageIndex, int amount) {
        Json::GetAsync("ScoreSaber", fmt::format(API_URL_DEPRECATED "&cat=1&limit={}&page={}&ranked={}", amount, ++pageIndex, int(ranked)), exception, std::move(finished));
    }

    void GetTopPlayedAsync(std::function<void(std::optional<ScoreSaber::Page>)> finished, bool ranked, int pageIndex, int amount) {
        Json::GetAsync("ScoreSaber", fmt::format(API_URL_DEPRECATED "&cat=2&limit={}&page={}&ranked={}", amount, ++pageIndex, int(ranked)), exception, std::move(finished));
    }

    void GetTopRankedAsync(std::function<void(std::optional<ScoreSaber::Page>)> finished, bool ranked, int pageIndex, int amount) {
        Json::GetAsync("ScoreSaber", fmt::format(API_URL_DEPRECATED "&cat=3&limit={}&page={}&ranked={}", amount, ++pageIndex, int(ranked)), exception, std::move(finished));
    }

    void GetListAsync(ListCategory list, std::function<void(std::optional<ScoreSaber::Maps>)> finished, std::optional<bool> ranked, std::optional<bool> qualified, std::optional<bool> unique, int pageIndex) {
        SearchAsync({}, list, finished, ranked, qualified, unique, pageIndex);
    }

    void SearchSSAsync(std::string query, SearchType list, std::function<void(std::optional<ScoreSaber::Page>)> finished, bool ranked, int pageIndex, int amount) {
        Json::GetAsync("ScoreSaber", fmt::format(API_URL_DEPRECATED "&cat={}&limit={}&page={}&ranked={}&search={}", static_cast<int>(list), amount, ++pageIndex, int(ranked), WebUtils::EncodeQueryValue(query)), exception, std::move(finished));
    }

    void SearchAsync(std::string query, ListCategory list, std::function<void(std::optional<ScoreSaber::Maps>)> finished, std::optional<bool> ranked, std::optional<bool> qualified, std::optional<bool> unique, int pageIndex) {
        std::string url;
        try {
            url = Detail::MapsURL(list, query, ranked, qualified, pageIndex);
        } catch (const std::exception& e) {
            Json::SetError(exception, e.what());
            if (finished) finished(std::nullopt);
            return;
        }
        LOG_DEBUG("Request: {}", url);
        Json::GetAsync("ScoreSaber", std::move(url), exception, std::move(finished));
    }

    void GetCoverImageAsync(const ScoreSaber::Map& map, std::function<void(std::vector<uint8_t>)> finished, std::function<void(float)> progressUpdate) {
        Media::GetAsync(map.GetCoverUrl(), std::move(finished), std::move(progressUpdate));
    }

    void GetCoverImageAsync(const ScoreSaber::Song& song, std::function<void(std::vector<uint8_t>)> finished, std::function<void(float)> progressUpdate) {
        Media::GetAsync(Detail::CoverURL(song.GetImage()), std::move(finished), std::move(progressUpdate));
    }

    void GetCoverImageAsync(const ScoreSaber::Leaderboard& ldb, std::function<void(std::vector<uint8_t>)> finished, std::function<void(float)> progressUpdate) {
        Media::GetAsync(ldb.GetCoverImage(), std::move(finished), std::move(progressUpdate));
    }

}
