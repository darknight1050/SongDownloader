#include "BeatSaverAPI.hpp"
#include "ScoreSaberAPI.hpp"
#include "Utils/JsonRequest.hpp"
#include "Utils/MediaRequest.hpp"
#include "Utils/ScoreSaberRequest.hpp"
#include "Utils/ScoreSaberDownload.hpp"

#include <atomic>
#include <cstdlib>
#include <iostream>
#include <thread>

namespace {
    int checks = 0;

    void Check(bool condition, const char* expression, int line) {
        ++checks;
        if (!condition) {
            std::cerr << "Line " << line << " failed: " << expression << '\n';
            std::exit(1);
        }
    }

#define CHECK(condition) Check(bool(condition), #condition, __LINE__)

    using SongDownloader::Json::Parse;

    template<class T>
    T Read(std::string_view body) {
        std::string error = "stale";
        auto result = Parse<T>("API", 200, body, error);
        if (!result) std::cerr << error << '\n';
        CHECK(result && error.empty());
        auto roundTrip = rfl::json::read<T>(rfl::json::write(*result));
        CHECK(roundTrip && *roundTrip == *result);
        return std::move(*result);
    }

    void BeatSaverTests() {
        const auto page = Read<BeatSaver::Page>(R"({
          "docs":[{"id":"abc","name":"Example","description":"\u2605","uploaded":"today",
            "uploader":{"id":5,"name":"mapper","avatar":"url","hash":null},
            "metadata":{"bpm":170,"duration":119,"songName":"song","songSubName":"",
              "songAuthorName":"artist","levelAuthorName":"mapper"},
            "stats":{"upvotes":1,"downvotes":0,"score":0.75,"downloads":null},
            "curator":{"id":3,"name":"reviewer"},"automapper":false,"ranked":true,"qualified":false,
            "versions":[{"createdAt":"today","hash":"h","state":"Published","key":null,"sageScore":3,
              "downloadURL":"zip","coverURL":"img","previewURL":"mp3",
              "diffs":[{"njs":12,"offset":-0.5,"notes":123,"bombs":0,"obstacles":1,"nps":2.5,
                "length":30,"characteristic":"Standard","difficulty":"Hard","events":8,"chroma":true,
                "me":false,"ne":true,"cinema":false,"seconds":90,"stars":4.75,
                "paritySummary":{"errors":0,"warns":0,"resets":1}}]}]}],
          "info":{"total":21,"pages":2},"user":null,"future":[1,2]
        })");
        CHECK(page.GetInfo()->GetPages() == 2 && !page.GetUser());
        const auto& map = page.GetDocs().at(0);
        CHECK(map.GetId() == "abc" && map.GetDescription() == "\u2605");
        CHECK(map.GetUploader().GetUsername() == "mapper" && !map.GetUploader().GetHash());
        CHECK(map.GetMetadata().GetBPM() == 170 && map.GetMetadata().GetLevelAuthorName() == "mapper");
        CHECK(map.GetStats().GetPlays() == -1 && map.GetStats().GetDownloads() == -1);
        CHECK(map.GetStats().GetUpVotes() == 1 && map.GetStats().GetScore() == 0.75f);
        CHECK(map.GetCurator() == "reviewer");
        const auto& version = map.GetVersions().at(0);
        CHECK(!version.GetKey() && !version.GetFeedback() && version.GetSageScore() == 3);
        CHECK(version.GetCoverURL() == "img" && version.GetDownloadURL() == "zip" && version.GetPreviewURL() == "mp3");
        const auto& diff = version.GetDiffs().at(0);
        CHECK(diff.GetNE() && diff.GetChroma() && !diff.GetME() && diff.GetStars() == 4.75f);
        CHECK(diff.GetParitySummary().GetResets() == 1);
        auto legacy = map;
        legacy.curator = "text";
        CHECK(Read<BeatSaver::Beatmap>(rfl::json::write(legacy)).GetCurator() == "text");
        auto user = Read<BeatSaver::UserDetail>(R"({"id":5,"name":"user","avatar":"","testplay":false,
          "stats":{"totalUpvotes":12,"avgDuration":15,"lastUpload":null,
            "diffStats":{"total":1,"easy":0,"normal":0,"hard":0,"expert":0,"expertPlus":1}}})");
        CHECK(user.GetTestplay() == false && user.GetStats()->GetTotalUpvotes() == 12);
        CHECK(user.GetStats()->GetRankedMaps() == 0 && user.GetStats()->GetAvgBpm() == 0);
        CHECK(user.GetStats()->GetDiffStats().GetExpertPlus() == 1);
        CHECK(Read<BeatSaver::Page>(R"({"docs":[]})").GetDocs().empty());
    }

    void ScoreSaberTests() {
        auto maps = Read<ScoreSaber::Maps>(R"({
          "data":[{"id":7,"hash":"h","bsid":null,"songName":"song","songSubName":"",
            "songAuthorName":"artist","levelAuthorName":"mapper","coverUrl":"cover",
            "totalScores":12,"dailyScores":5,"leaderboards":[
              {"id":1,"difficulty":3,"gameMode":"mode","rawDifficulty":"normal",
               "realm":{"leaderboardStatus":"UNRANKED","stars":0,"rankedAt":null}},
              {"id":2,"difficulty":5,"gameMode":"mode","rawDifficulty":"hard",
               "realm":{"leaderboardStatus":"RANKED","stars":3.25,"rankedAt":"today"}}]}],
          "metadata":{"page":1,"itemsPerPage":20,"totalItems":42,"totalPages":3}
        })");
        CHECK(maps.GetMetadata().GetTotalPages() == 3 && maps.GetMetadata().GetTotalItems() == 42);
        const auto& map = maps.GetData().at(0);
        CHECK(map.GetRanked() && map.GetCoverUrl() == "cover" && !map.GetBsid());
        CHECK(map.GetLeaderboards().back().GetRealm().GetStars() == 3.25f);
        maps.data.front().leaderboards.pop_back();
        CHECK(!map.GetRanked());
        maps.data.clear();
        CHECK(Read<ScoreSaber::Maps>(rfl::json::write(maps)).GetData().empty());

        auto page = Read<ScoreSaber::Page>(R"({"songs":[{"uid":"123","id":"abc","name":"song","songSubName":"",
          "songAuthorName":"","levelAuthorName":"","bpm":123.75,"scores_day":2,"scores":"23",
          "ranked":1,"stars":4,"image":"pic","diff":"Expert"}]})");
        CHECK(page.GetSongs().at(0).GetUid() == 123 && page.GetSongs().at(0).GetBpm() == 123);
        CHECK(page.GetSongs().at(0).GetScores_day() == 2);
        CHECK(page.GetSongs().at(0).bpm.exact == 123.75);
        CHECK(!rfl::json::read<ScoreSaber::LegacyUid>(R"("34abc")"));
        CHECK(!rfl::json::read<ScoreSaber::LegacyUid>(R"("9999999999999")"));
        CHECK(!rfl::json::read<ScoreSaber::LegacyBpm>("1e60"));

        auto boards = Read<ScoreSaber::Leaderboards>(R"({"leaderboards":[{"id":3,"songHash":"h","songName":"song",
          "songSubName":"","songAuthorName":"","levelAuthorName":"","maxScore":123,"createdDate":"now",
          "ranked":true,"qualified":false,"loved":false,"maxPP":15,"stars":2.25,"plays":5,"dailyPlays":1,
          "positiveModifiers":false,"coverImage":"img","difficulties":null,
          "difficulty":{"leaderboardId":3,"difficulty":9,"gameMode":"solo","difficultyRaw":"expert"}}]})");
        const auto& board = boards.GetLeaderboards().at(0);
        CHECK(board.GetMaxPP() == 15 && board.GetStars() == 2.25f);
        CHECK(!boards.GetMetadata() && !board.GetDifficulties());
        CHECK(board.GetDifficulty().GetLeaderboardId() == 3);
        using namespace ScoreSaber::API;
        auto url = Detail::MapsURL(ListCategory::TopRanked, "a & b", {}, {}, 1);
        CHECK(url.contains("page=2&") && url.contains("search=a%20%26%20b") && url.contains("status=RANKED"));
    }

    void RequestTests() {
        using WebUtils::EncodeQueryValue;
        CHECK(EncodeQueryValue("Rock & Roll") == "Rock%20%26%20Roll");
        CHECK(EncodeQueryValue("R&B") == "R%26B");
        CHECK(EncodeQueryValue("C++ #1 100%") == "C%2B%2B%20%231%20100%25");
        CHECK(EncodeQueryValue("a=b&c") == "a%3Db%26c");
        CHECK(EncodeQueryValue("2020-01-08T00:00:00.000+02:00") == "2020-01-08T00%3A00%3A00.000%2B02%3A00");

        using namespace ScoreSaber::API;
        CHECK(!Detail::MapsURL(ListCategory::Trending, "", {}, {}, 0).contains("status="));
        CHECK(Detail::MapsURL(ListCategory::Trending, "", true, {}, 0).ends_with("&status=RANKED"));
        CHECK(Detail::MapsURL(ListCategory::Trending, "", false, {}, 0).ends_with("&status=UNRANKED,QUALIFIED,LOVED"));
        CHECK(BeatSaver::API::Detail::IsBeatSaverHash("0B0AD0F34B2D0687A9794BCF5019100FDA06971E"));
        CHECK(BeatSaver::API::Detail::IsBeatSaverHash("e0f1a577cc8f78ca508b73d48bd624ade7a05a45"));
        CHECK(!BeatSaver::API::Detail::IsBeatSaverHash(""));
        CHECK(!BeatSaver::API::Detail::IsBeatSaverHash("ost_GoneForGood"));
        CHECK(!BeatSaver::API::Detail::IsBeatSaverHash("CF9CB604BF1D8F17021BB20CD5CDE220"));
        CHECK(!BeatSaver::API::Detail::IsBeatSaverHash("0B0AD0F34B2D0687A9794BCF5019100FDA06971Z"));
    }

    void VersionTests() {
        using BeatSaver::API::Detail::FindVersion;
        BeatSaver::Beatmap map;
        constexpr auto oldHash = "407B451A54CD193889BE6772296C3A549C0B3F8D";
        CHECK(!FindVersion(map, oldHash));
        map.versions.emplace_back().hash = "91c70392fc1b3e2888405e9ad9831cac066c3615";
        CHECK(!FindVersion(map, oldHash));
        CHECK(FindVersion(map, "91C70392FC1B3E2888405E9AD9831CAC066C3615") == &map.versions.front());
        map.versions.emplace_back().hash = oldHash;
        CHECK(FindVersion(map, oldHash) == &map.versions.back());
    }

    void MediaTests() {
        namespace Media = SongDownloader::Media;
        using ScoreSaber::API::Detail::CoverURL;
        CHECK(CoverURL("/imports/images/songs/ABC.png") == "https://cdn.scoresaber.com/covers/ABC.png");
        CHECK(CoverURL("https://cdn.scoresaber.com/covers/ABC.png") == "https://cdn.scoresaber.com/covers/ABC.png");
        CHECK(CoverURL("/other.png") == "https://scoresaber.com/other.png");
        CHECK(Media::Get("missing").empty());
        CHECK(Media::Get("image") == Media::Bytes({255, 0, 216}));
        int callbacks = 0;
        for (auto url : {"image", "missing", "timeout"}) {
            Media::GetAsync(url, [&](Media::Bytes bytes) {
                ++callbacks;
                if (std::string_view(url) == "image") CHECK(bytes == Media::Bytes({255, 0, 216}));
                else CHECK(bytes.empty());
            }, nullptr);
        }
        CHECK(callbacks == 3);
    }

    void ErrorTests() {
        std::string error;
        for (auto body : {"", "null", "true", "[]", "{}", "{", "<html>", R"({"docs":null})",
                          R"({"docs":[]}{})", R"({"docs":[{}]})", R"({"docs":[],"error":"no"})"}) {
            CHECK(!Parse<BeatSaver::Page>("BeatSaver", 200, body, error) && !error.empty());
        }
        CHECK(!Parse<BeatSaver::Page>("BeatSaver", 404, R"({"success":false,"errors":["Not Found"]})", error));
        CHECK(error == "Not Found");
        CHECK(!Parse<BeatSaver::Page>("BeatSaver", 503, R"({"docs":[]})", error));
        CHECK(error == "BeatSaver request failed (HTTP 503)");
        CHECK(!Parse<ScoreSaber::Maps>("ScoreSaber", 500, R"({"statusCode":500,"message":"down"})", error));
        CHECK(error == "down");
        CHECK(!Parse<ScoreSaber::Maps>("ScoreSaber", 200, R"({"statusCode":400,"error":"bad","message":"why"})", error));
        CHECK(error == "why");
        CHECK(!Parse<ScoreSaber::Maps>("ScoreSaber", 0, "", error));
        CHECK(error == "ScoreSaber request failed (HTTP 0)");
        CHECK(!Parse<ScoreSaber::Maps>("ScoreSaber", 200, R"({"data":[]})", error));
        CHECK(!Parse<BeatSaver::Stats>("BeatSaver", 200, R"({"score":0,"downvotes":2})", error));
        CHECK(!Parse<BeatSaver::Stats>("BeatSaver", 200, R"({"score":0,"downvotes":2,"upvotes":"5"})", error));
    }
}

// Test the real sync/async adapters with a deterministic transport.
namespace WebUtils {
    long Get(std::string url, long, std::string& body) {
        body = url == "image" ? std::string("\xff\0\xd8", 3) : "Error";
        return url == "image" ? 200 : url == "missing" ? 404 : 0;
    }
    void GetAsync(std::string url, long timeout, std::function<void(long, std::string)> done, std::function<void(float)>) {
        std::string body;
        auto status = Get(url, timeout, body);
        done(status, std::move(body));
    }
    long Get(std::string url, std::string& body) {
        body = std::move(url);
        return 200;
    }
    void GetAsync(std::string url, std::function<void(long, std::string)> done, std::function<void(float)>) {
        done(200, std::move(url));
    }
}

int main() {
    BeatSaverTests();
    ScoreSaberTests();
    RequestTests();
    VersionTests();
    ErrorTests();
    MediaTests();
    namespace Json = SongDownloader::Json;
    std::string error;
    CHECK(!Json::Get<BeatSaver::Page>("BeatSaver", "{}", error) && !error.empty());
    CHECK(Json::Get<BeatSaver::Page>("BeatSaver", R"({"docs":[]})", error) && error.empty());
    std::atomic<int> callbacks{}, valid{};
    {
        std::vector<std::jthread> workers;
        for (int i = 0; i < 4; ++i) workers.emplace_back([&] {
            for (int j = 0; j < 100; ++j) {
                const bool success = j % 2 == 0;
                Json::GetAsync<BeatSaver::Page>("BeatSaver", success ? R"({"docs":[]})" : "{}", error,
                    [&, success](std::optional<BeatSaver::Page> result) {
                        ++callbacks;
                        if (result.has_value() == success && Json::requestError.empty() == success) ++valid;
                    });
            }
        });
    }
    CHECK(callbacks == 400 && valid == 400);
    std::cout << checks << " checks passed, including " << callbacks << " concurrent completions\n";
}
