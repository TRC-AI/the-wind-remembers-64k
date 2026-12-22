#!/bin/bash
# Rendert eine Fassung auf dem Mac per GPU in ein MP4 (1920x1080, H.264, Stereo-AAC).
#
#   macos/render-mac.sh [projektordner] [ausgabe.mp4] [fps] [von_s] [bis_s] [mbit]
#
#   macos/render-mac.sh                                    -> aktuelle Fassung, videos/aktuell.mp4, 60 fps
#   macos/render-mac.sh ../GPT-6.3-Astra videos/original.mp4   -> das Original
#   macos/render-mac.sh . test.mp4 60 30 45                -> nur Sekunde 30 bis 45
#
# Benötigt nur die Xcode Command Line Tools (clang, python3):  xcode-select --install
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
ROOT=$(cd "$HERE/.." && pwd)
PROJ=$(cd "${1:-$ROOT}" && pwd)
NAME=$(basename "$PROJ"); [ "$PROJ" = "$ROOT" ] && NAME=aktuell
mkdir -p "$ROOT/videos"
OUT=${2:-$ROOT/videos/$NAME.mp4}
FPS=${3:-60}; FROM=${4:-0}; MBIT=${6:-30}
[ -f "$PROJ/grand/show.c" ] || { echo "Kein MORPH-64k-Projekt: $PROJ"; exit 1; }
# Länge der Fassung aus ihrer Partitur (60 s bis v4, 75 s ab v5)
LEN=$(grep -o "LEN = [0-9]*" "$PROJ/grand/score.c" | grep -o "[0-9]*$" || echo 60)
TO=${5:-$LEN}
command -v clang >/dev/null || { echo "clang fehlt. Bitte zuerst: xcode-select --install"; exit 1; }
BUILD="$HERE/.build/$NAME"; mkdir -p "$BUILD"
echo "== Baue $NAME"
(cd "$PROJ" && python3 grand/shaders.py) > "$BUILD/grand.h"
clang -O2 -ffast-math -w -I"$HERE" -I"$BUILD" -I"$PROJ/common" -c "$PROJ/grand/show.c" -o "$BUILD/show.o"
clang -O2 -ffast-math -w -c "$PROJ/grand/score.c" -o "$BUILD/score.o"
clang -O2 -fobjc-arc -w -c "$HERE/writer.m" -o "$BUILD/writer.o"
clang -o "$BUILD/morph-render" "$BUILD/show.o" "$BUILD/score.o" "$BUILD/writer.o" \
  -framework OpenGL -framework AVFoundation -framework CoreMedia -framework CoreVideo \
  -framework AudioToolbox -framework Foundation
case "$OUT" in /*) ;; *) OUT="$PWD/$OUT";; esac
echo "== Rendere $NAME -> $OUT  ($FPS fps, ${FROM}-${TO} s)"
"$BUILD/morph-render" "$OUT" "$FPS" "$FROM" "$TO" "$MBIT"
