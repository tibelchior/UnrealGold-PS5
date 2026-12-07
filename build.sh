#!/bin/bash
# Builds Unreal Gold for the PS5 from the local engine source and your own game files.
#   ./build.sh toolchain once: PS5 SDK, RADV and signing tool into the Docker volume (1-2 h)
#   ./build.sh title     engine + SDL2 + RADV + glue, linked into dist/<TITLE_ID>
#   ./build.sh package   your game files and the port's ini files into the title
# Also: sources, sdl2, compile. Options: BUILD_VOLUME=<name> (default dirt2ps5-build-data, shared with the other ports)
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
source "$HERE/tools/pins.env"
STEP=${1:-title}
IMAGE=dirt2ps5-build VOLUME=${BUILD_VOLUME:-dirt2ps5-build-data} NAME=unrealps5
ROOT=$HERE/../..
SRC=$ROOT/$ENGINE_SRC_REL
die() { echo "error: $*" >&2; exit 1; }

package() {
    local out=$HERE/dist/$TITLE_ID game=${GAME_DIR:-$ROOT/$UNREAL_DATA_REL} ut=${UT_DIR:-$ROOT/$UT_DATA_REL}
    [ -f "$out/eboot.bin" ] || die "no title yet: run ./build.sh title first"
    [ -f "$game/SYSTEM/UnrealShare.u" ] || die "$game is not the Unreal Gold disc (set GAME_DIR)"
    for f in Core.u Engine.u Fire.u; do [ -f "$ut/System/$f" ] || die "$ut/System/$f missing (set UT_DIR)"; done
    echo "== game files into $out/Unreal"
    rm -rf "$out/Unreal" "$out/port"
    mkdir -p "$out/Unreal" "$out/port/System" "$out/data/System" "$out/data/Save" "$out/data/Cache"
    local pair
    for pair in SYSTEM:System MAPS:Maps TEXTURES:Textures SOUNDS:Sounds MUSIC:Music; do
        rsync -a --chmod=u+w --exclude '.DS_Store' --exclude '*.dll' --exclude '*.exe' --exclude '*.EXE' "$game/${pair%:*}/" "$out/Unreal/${pair#*:}/"
    done
    chmod -R u+rwX,go+rX "$out/Unreal"   # the disc's files are owner-only
    # The engine here is Unreal Tournament's, so its three engine script packages replace Unreal Gold's.
    for f in Core.u Engine.u Fire.u; do cp -f "$ut/System/$f" "$out/Unreal/System/$f"; done
    python3 "$HERE/tools/make_ini.py" "$game/SYSTEM" /app0/Unreal "$out/port/System"
    # The music player linked into eboot.bin is MIT licensed: its notice travels with the title.
    mkdir -p "$out/licenses"
    if [ -f "$SRC/Thirdparty/libxmp-lite/README" ]; then cp -f "$SRC/Thirdparty/libxmp-lite/README" "$out/licenses/libxmp-lite.txt"; fi
    echo "Done: $out  ->  copy to /data/homebrew/$TITLE_ID on the console"
}
if [ "$STEP" = package ]; then package; exit 0; fi

docker info > /dev/null 2>&1 || die "Docker is not running."
docker image inspect "$IMAGE" > /dev/null 2>&1 || docker build -q -t "$IMAGE" "$HERE/docker" > /dev/null
docker rm -f "$NAME" > /dev/null 2>&1 || true
mkdir -p "$HERE/dist"
docker run -d --name "$NAME" -v "$VOLUME":/build -v "$HERE":/work -v "$SRC":/ut99src:ro -v "$ROOT/$SDL_SRC_REL":/ut99sdl:ro "$IMAGE" sleep infinity > /dev/null
trap 'docker rm -f "$NAME" > /dev/null 2>&1 || true' EXIT
run() { docker exec -e VOL=/build "$NAME" bash "/work/tools/container/$1.sh"; }
case $STEP in
    toolchain) run toolchain ;;
    sources) run sources ;;
    sdl2) run sdl2 ;;
    compile) run sources; run sdl2; run compile ;;
    # compile may fail only at the stock launcher's own link; title.sh links the real one and checks the libraries.
    title) run sources; run sdl2; run compile || true; run title ;;
    *) die "unknown step '$STEP' (toolchain, sources, sdl2, compile, title, package)" ;;
esac
