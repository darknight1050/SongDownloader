# SongDownloader

## Building

Use QPM2 and Android NDK 30. Initialize the ZIP submodule before building.

```sh
git submodule update --init --recursive
qpm2 restore
qpm2 ndk resolve
qpm2 qmod zip
qpm2 qpkg --no-build songdownloader.qpkg
```

The QMOD gets the Beat Saber version from bs-cordl. Consumers can include
`<songdownloader/BeatSaverAPI.hpp>` and `<songdownloader/ScoreSaberAPI.hpp>`.

## Credits

* [Sc2ad](https://github.com/Sc2ad) and [jakibaki](https://github.com/jakibaki) - [beatsaber-hook](https://github.com/sc2ad/beatsaber-hook)
* [raftario](https://github.com/raftario) - [vscode-bsqm](https://github.com/raftario/vscode-bsqm) and [this template](https://github.com/raftario/bmbf-mod-template)
* [lolPants](https://github.com/lolPants) - [BeatSaverSharp](https://github.com/lolPants/BeatSaverSharp)
* [Kylemc1413](https://github.com/Kylemc1413) - [BeatSaverDownloader](https://github.com/Kylemc1413/BeatSaverDownloader/)


ScoreSaber browsing uses [the v2 maps API](https://scoresaber.com/api/docs#tag/maps/GET/api/v2/maps).
`GetList`, `GetListAsync`, and `SearchAsync` now return `ScoreSaber::Maps` instead of
`ScoreSaber::Leaderboards`; consumers must rebuild against the updated headers.
Read entries with `GetData()`, hashes with `Map::GetHash()`, covers with
`Map::GetCoverUrl()`, and pagination with `GetMetadata().GetTotalPages()`.
The legacy `unique` parameter is ignored because results are already grouped by map.
