#!/bin/bash
# Packs the built title into dist/UnrealGold-PS5-v<version>.zip: the title only, with none of the game's files.
#   tools/package-release.sh 1.0.0
# Run ./build.sh title and ./build.sh package first. The zip holds one folder, PPSA99791:
#   eboot.bin, sce_sys/, sce_module/, licenses/, port/System/*.ini
# The player adds the game's folders and three engine packages from Unreal Tournament; see README.md.
set -euo pipefail
HERE=$(cd "$(dirname "$0")/.." && pwd)
source "$HERE/tools/pins.env"
VERSION=${1:?usage: tools/package-release.sh <version>}
SRC=$HERE/dist/$TITLE_ID
[ -f "$SRC/eboot.bin" ] || { echo "error: no title: run ./build.sh title first" >&2; exit 1; }
[ -f "$SRC/port/System/UnrealTournament.ini" ] || { echo "error: no port ini: run ./build.sh package first" >&2; exit 1; }
[ -f "$SRC/licenses/libxmp-lite.txt" ] || { echo "error: no music library or its notice: see README.md, Building" >&2; exit 1; }
STAGE=$(mktemp -d)
trap 'rm -rf "$STAGE"' EXIT
mkdir -p "$STAGE/$TITLE_ID/port/System" "$STAGE/$TITLE_ID/Unreal"
cp "$SRC/eboot.bin" "$STAGE/$TITLE_ID/"
cp -R "$SRC/sce_sys" "$SRC/sce_module" "$SRC/licenses" "$STAGE/$TITLE_ID/"
for f in UnrealTournament.ini Default.ini User.ini DefUser.ini; do cp "$SRC/port/System/$f" "$STAGE/$TITLE_ID/port/System/"; done
cat > "$STAGE/$TITLE_ID/Unreal/PUT_THE_GAME_FILES_HERE.txt" <<'TXT'
1. Copy System, Maps, Textures, Sounds and Music from your own Unreal Gold (original disc, version 226) into this
   folder, with exactly these folder names.
2. Then copy Core.u, Engine.u and Fire.u from the System folder of your Unreal Tournament (v400) into System here,
   replacing Unreal Gold's three files of the same names.
TXT
find "$STAGE" -name .DS_Store -delete
OUT=$HERE/dist/UnrealGold-PS5-v$VERSION.zip
rm -f "$OUT"
(cd "$STAGE" && zip -qr "$OUT" "$TITLE_ID")
echo "wrote $OUT ($(du -h "$OUT" | cut -f1))"
unzip -l "$OUT" | tail -n +4 | head -30
