#!/usr/bin/env bash
# Builds the SD card folder for Link's Awakening DS HD (ladxhd-3ds) from YOUR copy of Link's Awakening DX HD v2.0.6.
#
#   ./prepare_sd.sh "<LADX HD folder>" [output folder]
#
#   <LADX HD folder>  the folder that holds Data/ and Content/
#   output folder     default: ./sd
#
# Result: <output>/3ds/ladxhd/{Data,Content,cache}. Copy the "3ds" folder to the root of
# the console's SD card (merge it with the "3ds" folder already there).
#
# Needs: bash, python3, g++, pkg-config and libpng headers (Linux, macOS or WSL).
set -euo pipefail

ROOT="$(cd "$(dirname "$0")" && pwd)"

if [ $# -lt 1 ] || [ "$1" = "-h" ] || [ "$1" = "--help" ]; then
    sed -n '2,13p' "$0" | sed 's/^# \{0,1\}//'
    exit 1
fi

GAME="${1%/}"
OUT="${2:-$ROOT/sd}"
DEST="$OUT/3ds/ladxhd"

for dir in Data Content; do
    if [ ! -d "$GAME/$dir" ]; then
        echo "Error: \"$GAME\" has no $dir/ folder. Point this script at the folder that holds Data/ and Content/." >&2
        exit 1
    fi
done
for tool in python3 pkg-config "${CXX:-g++}"; do
    if ! command -v "$tool" >/dev/null 2>&1; then
        echo "Error: '$tool' not found. Install python3, g++, pkg-config and the libpng development package." >&2
        exit 1
    fi
done
if ! pkg-config --exists libpng; then
    echo "Error: libpng development files not found (Debian/Ubuntu: sudo apt install libpng-dev)." >&2
    exit 1
fi

mkdir -p "$DEST/cache" "$ROOT/build"

echo "[1/5] Copying Data/ and Content/ (about 80 MB)..."
cp -r "$GAME/Data" "$GAME/Content" "$DEST/"

echo "[2/5] Sound effect pack..."
"${CXX:-g++}" -O2 -std=c++17 -I"$ROOT/runtime" "$ROOT/tools/mksfxpack.cpp" -o "$ROOT/build/mksfxpack"
"$ROOT/build/mksfxpack" --quiet "$GAME/Content/SoundEffects" "$DEST/Content/SoundEffects.pack"

echo "[3/5] Texture pack..."
bash "$ROOT/tools/make_texpack.sh" "$GAME" "$DEST/cache/textures.pak"

echo "[4/5] Animation pack..."
python3 "$ROOT/tools/pack_animations.py" "$GAME" "$DEST/cache/animations.pak"

echo "[5/5] Map pack..."
python3 "$ROOT/tools/pack_maps.py" "$GAME" "$DEST/cache/maps.pak" "$DEST/cache/textures.pak"

echo
echo "Done: $OUT/3ds"
echo "Copy that \"3ds\" folder to the root of the SD card, then install ladxhd3ds.cia with FBI."
