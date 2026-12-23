#pragma once

#include "GlobalNamespace/LoadingControl.hpp"
#include "UnityEngine/GameObject.hpp"
#include "UnityEngine/Transform.hpp"
#include "UnityEngine/UI/Button.hpp"
#include "HMUI/ViewController.hpp"
#include "HMUI/ImageView.hpp"
#include "HMUI/InputFieldView.hpp"
#include "TMPro/TextMeshProUGUI.hpp"

#include "custom-types/macros.hpp"
#include "beatsaber-hook/safeptr.hpp"
#include "GlobalNamespace/LevelSelectionFlowCoordinator.hpp"
#include "GlobalNamespace/SoloFreePlayFlowCoordinator.hpp"
#include "Types/BeatSaver/Page.hpp"
#include "Types/ScoreSaber/Page.hpp"
#include "Types/ScoreSaber/Maps.hpp"

#include "songcore/SongCore.hpp"

#include "BeatSaverAPI.hpp"
#include "ScoreSaberAPI.hpp"

#include "bsml/BSML.hpp"
#include "bsml/BSML/MainThreadScheduler.hpp"

#include <atomic>
#include <vector>

#define MAX_SPRITES 150

#define ENTRIES_PER_PAGE 20

namespace SongDownloader {
    class SearchEntry {
        BeatSaver::Beatmap map;
        ScoreSaber::Map SSsong;
        // Native row storage is not described by the controller's managed fields.
        safe_ptr<UnityEngine::GameObject*> gameObject;
        safe_ptr<TMPro::TextMeshProUGUI*> line1Component;
        safe_ptr<TMPro::TextMeshProUGUI*> line2Component;
        safe_ptr<HMUI::ImageView*> coverImageView;
        safe_ptr<UnityEngine::UI::Button*> downloadButton;

    public:
        enum class MapType {
            BeatSaver,
            ScoreSaber
        };
        enum DownloadStatus {
            NotDownloaded = 0,
            Downloading = 1,
            Downloaded = 2,
            Loaded = 3,
            Failed = 4,
            Unavailable = 5,
        };

        DownloadStatus status = DownloadStatus::NotDownloaded;

        float downloadProgress = -1.0f;

        SearchEntry() = default;

        SearchEntry(UnityEngine::GameObject* _gameObject, TMPro::TextMeshProUGUI* _line1Component, TMPro::TextMeshProUGUI* _line2Component, HMUI::ImageView* _coverImageView, UnityEngine::UI::Button* _downloadButton);

        const BeatSaver::Beatmap& GetBeatmap();

        const ScoreSaber::Map& GetSongScoreSaber();

        MapType MapType;

        void SetBeatmap(const BeatSaver::Beatmap& _map);

        void SetBeatmap(const ScoreSaber::Map& _song);

        void UpdateDownloadProgress(bool checkLoaded);

        std::string GetSongHash();

        void Disable();

        bool IsEnabled();
    };

}

DECLARE_CLASS_CODEGEN(SongDownloader, DownloadSongsSearchViewController, HMUI::ViewController) {

public:

    void CreateEntries(UnityEngine::Transform* parent);

    static void Search();

    static void SetPage(int page);
    bool UpdatePagination(const BeatSaver::Page& page);
    bool UpdatePagination(const ScoreSaber::Maps& page);
    bool UpdatePagination(std::size_t resultCount, std::optional<int> pageCount);
    void GoToSong(SongDownloader::SearchEntry entry);
    void EnterSolo(GlobalNamespace::BeatmapLevel* level);

    static std::atomic<int> searchIndex;

    static int searchPage;
    static int lastSearchPage;

    static std::string SearchQuery;

    SearchEntry searchEntries[ENTRIES_PER_PAGE];

    DECLARE_OVERRIDE_METHOD_MATCH(void, DidActivate, &HMUI::ViewController::DidActivate, bool firstActivation, bool addedToHierarchy, bool screenSystemEnabling);
    DECLARE_OVERRIDE_METHOD_MATCH(void, OnDestroy, &HMUI::ViewController::OnDestroy);

    DECLARE_INSTANCE_FIELD(GlobalNamespace::LoadingControl*, loadingControl);

    DECLARE_INSTANCE_FIELD(HMUI::InputFieldView*, SearchField);

    DECLARE_INSTANCE_FIELD(BSML::IncrementSetting*, pageIncrement);

    DECLARE_INSTANCE_FIELD(UnityW<GlobalNamespace::SoloFreePlayFlowCoordinator>, soloFreePlayFlowCoordinator);
    
    DECLARE_INSTANCE_METHOD(void, SearchSongs, int);

    DECLARE_INSTANCE_METHOD(void, SearchUser, int);

    DECLARE_INSTANCE_METHOD(void, SearchKey, int);

    DECLARE_INSTANCE_METHOD(void, GetTrending, int);

    DECLARE_INSTANCE_METHOD(void, GetLatestRanked, int);

    DECLARE_INSTANCE_METHOD(void, GetTopPlayed, int);

    DECLARE_INSTANCE_METHOD(void, GetTopRanked, int);

    DECLARE_DEFAULT_CTOR();
};

namespace SongDownloader {
    extern DownloadSongsSearchViewController* searchViewController;
}
