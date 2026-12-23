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

## JSON and consumer compatibility

Both services use ReflectCPP for response parsing. The models own their data,
so results can be moved out of callbacks. Existing getters and request signatures
are preserved. **Rebuild native consumers against the matching QPKG** because
the model layouts changed. Code using the old generated serialization methods
can use `rfl::json::read<T>(body)` and `rfl::json::write(model)`.

Missing or null optional values are accepted. Required fields and their types
are checked, and unknown fields are ignored. The legacy integer `GetBpm()`
truncates fractional BPM. The exact value is available as `song.bpm.exact`.

For packaging, use a QPM2 build that reads bs-cordl's game metadata. Build
`e2de850` fills both fields. Build `dc60c1f` leaves `packageId` and
`packageVersion` empty in the QMOD.

## JSON regression tests

After configuring the mod, run the standalone ARM64 tests on a connected Quest.
These tests use a simulated HTTP transport and the restored ReflectCPP library.
They do not require Beat Saber to be running.

```sh
cmake --build build --target songdownloader-json-tests
adb shell mkdir -p /data/local/tmp/songdownloader-tests
adb push build/songdownloader-json-tests extern/libs/libreflectcpp.so /data/local/tmp/songdownloader-tests/
adb shell 'cd /data/local/tmp/songdownloader-tests && chmod 755 songdownloader-json-tests && LD_LIBRARY_PATH=. ./songdownloader-json-tests'
```

## Credits

* [Sc2ad](https://github.com/Sc2ad) and [jakibaki](https://github.com/jakibaki) - [beatsaber-hook](https://github.com/sc2ad/beatsaber-hook)
* [raftario](https://github.com/raftario) - [vscode-bsqm](https://github.com/raftario/vscode-bsqm) and [this template](https://github.com/raftario/bmbf-mod-template)
* [lolPants](https://github.com/lolPants) - [BeatSaverSharp](https://github.com/lolPants/BeatSaverSharp)
* [Kylemc1413](https://github.com/Kylemc1413) - [BeatSaverDownloader](https://github.com/Kylemc1413/BeatSaverDownloader/)


ScoreSaber browsing uses [the v2 maps API](https://scoresaber.com/api/docs#tag/maps/GET/api/v2/maps).
`GetMaps`, `GetListAsync`, and `SearchAsync` now return `ScoreSaber::Maps` instead of
`ScoreSaber::Leaderboards`; consumers must rebuild against the updated headers.
Read entries with `GetData()`, hashes with `Map::GetHash()`, covers with
`Map::GetCoverUrl()`, and pagination with `GetMetadata().GetTotalPages()`.
The legacy `unique` parameter is ignored because results are already grouped by map.
