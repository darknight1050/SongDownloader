#include "BeatSaverAPI.hpp"

#include "CustomLogger.hpp"

#include "Utils/JsonRequest.hpp"
#include "Utils/MediaRequest.hpp"
#include "Utils/ScoreSaberDownload.hpp"
#include "Utils/FileUtils.hpp"

#include "zip.h"

#include "songcore/SongCore.hpp"

#include "playlistcore/PlaylistCore.hpp"
#include "playlistcore/Utils.hpp"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <sstream>

#define BASE_URL "beatsaver.com"
#define FALLBACK_URL "beatmaps.io"
#define API_URL "https://api." BASE_URL
#define CDN_URL "https://cdn." BASE_URL "/"

namespace BeatSaver::API {

    namespace Media = SongDownloader::Media;
    namespace Json = SongDownloader::Json;
    std::string exception;

    std::optional<BeatSaver::Beatmap> GetBeatmapByKey(std::string key) {
        return Json::Get<Beatmap>("BeatSaver", fmt::format(API_URL "/maps/id/{}", key), exception);
    }

    std::optional<BeatSaver::Beatmap> GetBeatmapByHash(std::string hash) {
        return Json::Get<Beatmap>("BeatSaver", fmt::format(API_URL "/maps/hash/{}", hash), exception);
    }

    std::optional<BeatSaver::UserDetail> GetUserById(int id) {
        return Json::Get<UserDetail>("BeatSaver", fmt::format(API_URL "/users/id/{}", id), exception);
    }

    std::optional<BeatSaver::UserDetail> GetUserByName(std::string username) {
        return Json::Get<UserDetail>("BeatSaver", fmt::format(API_URL "/users/name/{}", username), exception);
    }

    std::optional<BeatSaver::Page> SearchPaged(std::string query, int pageIndex, std::string sortOrder, std::string ME, std::string NE, std::string Chroma) {
        std::stringstream searchStream;
        searchStream << API_URL "/search/text/" << pageIndex;
        searchStream << "?sortOrder=" << sortOrder;
        if (!query.empty()) searchStream << "&q=" << WebUtils::EncodeQueryValue(query);
        if (!ME.empty()) searchStream << "&me=" << ME;
        if (!NE.empty()) searchStream << "&noodle=" << NE;
        if (!Chroma.empty()) searchStream << "&chroma=" << Chroma;
        auto searchPath = searchStream.str();
        return Json::Get<Page>("BeatSaver", std::move(searchPath), exception);
    }

    std::optional<BeatSaver::Page> LatestPaged(bool automapper, std::string after) {
        auto url = after.empty() ? fmt::format(API_URL "/maps/latest?automapper={}", automapper)
                                 : fmt::format(API_URL "/maps/latest?after={}&automapper={}", WebUtils::EncodeQueryValue(after), automapper);
        return Json::Get<Page>("BeatSaver", std::move(url), exception);
    }

    std::optional<BeatSaver::Page> PlaysPaged(int pageIndex) {
        return Json::Get<Page>("BeatSaver", fmt::format(API_URL "/maps/plays/{}", pageIndex), exception);
    }

    bool DownloadBeatmap(const BeatSaver::Beatmap& beatmap) {
        if (beatmap.GetVersions().empty()) return true;
        auto levelsPath = SongCore::API::Loading::GetPreferredCustomLevelPath();
        auto targetFolderName = FileUtils::FixIlegalName(fmt::format("{} ({} - {})", beatmap.GetId(), beatmap.GetMetadata().GetSongName(), beatmap.GetMetadata().GetLevelAuthorName()));
        auto targetFolder = levelsPath / targetFolderName;
        std::string data;
        const auto status = WebUtils::Get(beatmap.GetVersions().front().GetDownloadURL(), Media::Timeout, data);
        if (status < 200 || status >= 300 || data.empty()) return true;
        int args = 2;
        int statusCode = zip_stream_extract(data.data(), data.length(), targetFolder.c_str(), +[](const char* name, void* arg) -> int {
            return 0;
            }, &args);
        return statusCode;
    }

    std::vector<uint8_t> GetPreview(const BeatSaver::Beatmap& beatmap) {
        if (beatmap.GetVersions().empty()) return {};
        return Media::Get(beatmap.GetVersions().front().GetPreviewURL());
    }

    std::vector<uint8_t> GetCoverImage(const BeatSaver::Beatmap& beatmap) {
        if (beatmap.GetVersions().empty()) return {};
        return Media::Get(beatmap.GetVersions().front().GetCoverURL());
    }

    static std::string CoverURL(std::string hash) {
        std::ranges::transform(hash, hash.begin(), [](unsigned char c) { return std::tolower(c); });
        return fmt::format(CDN_URL "{}.jpg", hash);
    }

    std::optional<std::vector<uint8_t>> GetCoverImage(std::string hash) {
        auto bytes = Media::Get(CoverURL(std::move(hash)));
        if (bytes.empty()) return std::nullopt;
        return bytes;
    }

    void GetBeatmapByKeyAsync(std::string key, std::function<void(std::optional<BeatSaver::Beatmap>)> finished) {
        Json::GetAsync("BeatSaver", fmt::format(API_URL "/maps/id/{}", key), exception, std::move(finished));
    }

    void GetBeatmapByHashAsync(std::string hash, std::function<void(std::optional<BeatSaver::Beatmap>)> finished) {
        Json::GetAsync("BeatSaver", fmt::format(API_URL "/maps/hash/{}", hash), exception, std::move(finished));
    }

    void GetBeatmapByUserIdAsync(int userID, int page, std::function<void(std::optional<BeatSaver::Page>)> finished) {
        std::string searchPath = fmt::format(API_URL "/maps/uploader/{}/{}", userID, page);
        LOG_DEBUG("GetBeatmapByUserIdAsync: {}", searchPath);
        Json::GetAsync("BeatSaver", std::move(searchPath), exception, std::move(finished));
    }

    void GetUserByNameAsync(std::string username, std::function<void(std::optional<BeatSaver::UserDetail>)> finished) {
        std::string searchPath = fmt::format(API_URL "/users/name/{}", username);
        LOG_DEBUG("GetUserByNameAsync: {}", searchPath);
        Json::GetAsync("BeatSaver", std::move(searchPath), exception, std::move(finished));
    }

    void GetUserByIdAsync(int id, std::function<void(std::optional<BeatSaver::UserDetail>)> finished) {
        auto searchPath = fmt::format(API_URL "/users/id/{}", id);
        LOG_DEBUG("GetUserByIdAsync: {}", searchPath);
        Json::GetAsync("BeatSaver", std::move(searchPath), exception, std::move(finished));
    }

    void SearchPagedAsync(std::string query, int pageIndex, std::function<void(std::optional<BeatSaver::Page>)> finished, std::string sortOrder, std::string automapper, std::string ranked, std::string ME, std::string NE, std::string Chroma) {
        std::stringstream searchStream;
        searchStream << API_URL "/search/text/" << pageIndex;
        searchStream << "?sortOrder=" << sortOrder;
        if (!query.empty()) searchStream << "&q=" << WebUtils::EncodeQueryValue(query);
        if (!automapper.empty()) searchStream << "&automapper=" << automapper;
        if (!ranked.empty()) searchStream << "&ranked=" << ranked;
        if (!ME.empty()) searchStream << "&me=" << ME;
        if (!NE.empty()) searchStream << "&noodle=" << NE;
        if (!Chroma.empty()) searchStream << "&chroma=" << Chroma;
        auto searchPath = searchStream.str();
        LOG_DEBUG("SearchPagedAsync: {}", searchPath);
        Json::GetAsync("BeatSaver", std::move(searchPath), exception, std::move(finished));
    }

    void DownloadBeatmapAsync(const BeatSaver::Beatmap& beatmap, std::function<void(bool)> finished, std::function<void(float)> progressUpdate) {
        if (beatmap.GetVersions().empty()) {
            if (finished) finished(true);
            return;
        }
        DownloadBeatmapAsync(beatmap, beatmap.GetVersions().front(), std::move(finished), std::move(progressUpdate));
    }

    void DownloadBeatmapAsync(const BeatSaver::Beatmap& beatmap, const BeatSaver::BeatmapVersion& beatmapVer, std::function<void(bool)> finished, std::function<void(float)> progressUpdate) {
        WebUtils::GetAsync(beatmapVer.GetDownloadURL(), Media::Timeout,
            [beatmap, finished](long httpCode, std::string data) {
                if (httpCode < 200 || httpCode >= 300 || data.empty()) {
                    if (finished) finished(true);
                    return;
                }
                auto levelsPath = SongCore::API::Loading::GetPreferredCustomLevelPath();
                auto targetFolderName = FileUtils::FixIlegalName(fmt::format("{} ({} - {})", beatmap.GetId(), beatmap.GetMetadata().GetSongName(), beatmap.GetMetadata().GetLevelAuthorName()));
                auto targetFolder = levelsPath / targetFolderName;

                int args = 2;
                int statusCode = zip_stream_extract(data.data(), data.length(), targetFolder.c_str(), +[](const char* name, void* arg) -> int {
                    return 0;
                    }, &args);
                if (finished) finished(statusCode);
            }, progressUpdate
        );
    }

    void DownloadBeatmapAsync(const ScoreSaber::Song& song, std::function<void(bool)> finished, std::function<void(float)> progressUpdate) {
        // Probably a deprecated method of downloading maps, but at least will work if map has isn't up to date https://api.beatsaver.com/download/key/1b236
        std::string hash = song.GetId();
        if (!Detail::IsBeatSaverHash(hash)) {
            if (finished) finished(true);
            return;
        }
        std::transform(hash.begin(), hash.end(), hash.begin(), tolower);
        WebUtils::GetAsync(fmt::format(CDN_URL "{}.zip", hash), Media::Timeout,
            [song, finished](long httpCode, std::string data) {
                if (httpCode < 200 || httpCode >= 300 || data.empty()) {
                    if (finished) finished(true);
                    return;
                }
                auto levelsPath = SongCore::API::Loading::GetPreferredCustomLevelPath();
                auto targetFolderName = FileUtils::FixIlegalName(fmt::format("{} ({} - {})", song.GetUid(), song.GetName(), song.GetLevelAuthorName()));
                auto targetFolder = levelsPath / targetFolderName;

                int args = 2;
                int statusCode = zip_stream_extract(data.data(), data.length(), targetFolder.c_str(), +[](const char* name, void* arg) -> int {
                    return 0;
                    }, &args);
                if (finished) finished(statusCode);
            }, progressUpdate
        );
    }

    void DownloadBeatmapAsync(const ScoreSaber::Map& map, std::function<void(bool)> finished, std::function<void(float)> progressUpdate) {
        Detail::DownloadScoreSaberMap(map, std::move(finished), std::move(progressUpdate), nullptr);
    }

    void Detail::DownloadScoreSaberMap(const ScoreSaber::Map& map, std::function<void(bool)> finished,
                                      std::function<void(float)> progressUpdate, std::function<void()> unavailable) {
        if (!IsBeatSaverHash(map.GetHash())) {
            if (unavailable) unavailable();
            else if (finished) finished(true);
            return;
        }
        GetBeatmapByHashAsync(map.GetHash(), [hash = map.GetHash(), finished, progressUpdate, unavailable]
            (const std::optional<BeatSaver::Beatmap>& beatmap) {
                if (beatmap) {
                    if (const auto* version = FindVersion(*beatmap, hash)) {
                        DownloadBeatmapAsync(*beatmap, *version, finished, progressUpdate);
                        return;
                    }
                    if (unavailable) {
                        unavailable();
                        return;
                    }
                }
                if (finished) finished(true);
            });
    }

    void GetCoverImageAsync(const BeatSaver::Beatmap& beatmap, std::function<void(std::vector<uint8_t>)> finished, std::function<void(float)> progressUpdate) {
        if (beatmap.GetVersions().empty()) {
            if (finished) finished({});
            return;
        }
        GetCoverImageAsync(beatmap.GetVersions().front(), std::move(finished), std::move(progressUpdate));
    }

    void GetCoverImageAsync(const BeatSaver::BeatmapVersion& beatmap, std::function<void(std::vector<uint8_t>)> finished, std::function<void(float)> progressUpdate) {
        Media::GetAsync(beatmap.GetCoverURL(), std::move(finished), std::move(progressUpdate));
    }

    void GetCoverImageByHashAsync(std::string hash, std::function<void(std::vector<uint8_t>)> finished, std::function<void(float)> progressUpdate) {
        Media::GetAsync(CoverURL(std::move(hash)), std::move(finished), std::move(progressUpdate));
    }

    void GetPreviewAsync(const BeatSaver::Beatmap& beatmap, std::function<void(std::vector<uint8_t>)> finished, std::function<void(float)> progressUpdate) {
        if (beatmap.GetVersions().empty()) {
            if (finished) finished({});
            return;
        }
        Media::GetAsync(beatmap.GetVersions().front().GetPreviewURL(), std::move(finished), std::move(progressUpdate));
    }

    void DownloadMissingSongsFromPlaylist(PlaylistCore::Playlist* playlist, std::function<void()> finished, std::function<void(int, int)> progressUpdate) {
        // find number of songs that need to be in the queue before downloading
        int quantity = PlaylistCore::PlaylistHasMissingSongs(playlist);
        if(quantity == 0) {
            if(finished)
                finished();
            return;
        }
        if(progressUpdate)
            progressUpdate(0, quantity);
        // queue songs
        auto songQueue = std::vector<std::string>{};
        // track actual downloads
        auto downloads = new std::atomic_int(0);
        // add all nonpresent song hashes to queue
        for(auto& song : playlist->playlistJSON.songs) {
            bool hasSong = false;
            // search in songs in playlist instead of all songs
            // we need to treat the list as an array because it is initialized as an array elsewhere
            auto levelList = playlist->playlistCS->_beatmapLevels;
            for(auto& level : levelList) {
                std::string hash = level->levelID;
                if(hash.starts_with("custom_level")) {
                    hash = hash.substr(13);
                }
                if(song.hash == std::move(hash)) {
                    hasSong = true;
                    break;
                }
            }
            if(!hasSong && song.hash)
                songQueue.emplace_back(song.hash.value());
        }
        // recursive (because threads) callback for each time a beatmap is recieved from beatsaver
        static void(*onBeatmap)(std::vector<std::string>, std::optional<Beatmap>, std::function<void()>, std::function<void(int, int)>, int, std::atomic_int*)
                = *[](std::vector<std::string> songQueue, std::optional<Beatmap> beatmap, std::function<void()> finished, std::function<void(int, int)> progressUpdate, int quantity, std::atomic_int* downloads) mutable {
            // start next beatmap
            if(!songQueue.empty()) {
                GetBeatmapByHashAsync(songQueue.back(), [songQueue = std::move(songQueue), finished, progressUpdate, quantity, downloads](std::optional<Beatmap> beatmap) mutable {
                    songQueue.pop_back();
                    onBeatmap(std::move(songQueue), std::move(beatmap), finished, progressUpdate, quantity, downloads);
                });
            }
            // download if beatmap is found, but update downloads and potentially run finish either way
            if(beatmap.has_value()) {
                DownloadBeatmapAsync(beatmap.value(), [finished, progressUpdate, quantity, downloads](bool _) {
                    bool complete = (*downloads)++ == quantity - 1;
                    if(progressUpdate)
                        progressUpdate(*downloads, quantity);
                    if(complete && finished) {
                        finished();
                        delete downloads;
                    }
                });
            } else {
                LOG_INFO("Beatmap not found on beatsaver");
                bool complete = (*downloads)++ == quantity - 1;
                if(progressUpdate)
                    progressUpdate(*downloads, quantity);
                if(complete && finished) {
                    finished();
                    delete downloads;
                }
            }
        };
        GetBeatmapByHashAsync(songQueue.back(), [songQueue = std::move(songQueue), finished, progressUpdate, quantity, downloads](std::optional<Beatmap> beatmap) mutable {
            songQueue.pop_back();
            onBeatmap(std::move(songQueue), std::move(beatmap), finished, progressUpdate, quantity, downloads);
        });
    }

}
