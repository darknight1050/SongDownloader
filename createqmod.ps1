param(
    [string]$qmodName = "SongDownloader",
    [switch]$help
)

if ($help) {
    Write-Output "Build SongDownloader.qmod with QPM2 and optionally copy it to <qmodName>.qmod."
    exit 0
}

& qpm2 qmod zip
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
if ($qmodName -and $qmodName -ne "SongDownloader") {
    Copy-Item -LiteralPath ./SongDownloader.qmod -Destination "$qmodName.qmod" -ErrorAction Stop
}
