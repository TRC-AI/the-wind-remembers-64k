#!/bin/bash
# Rendert die 64k-Produktion unter Linux offline in ein Video (60 fps, Stereo).
# Nutzt den Vorschau-Build (gleicher Code, gleiche Shader) und ffmpeg.
#
#   tools/render-linux.sh [ausgabe.mp4] [fps] [von_s] [bis_s]
set -euo pipefail
cd "$(dirname "$0")/.."
OUT=${1:-morph-64k.mp4}; FPS=${2:-60}; FROM=${3:-0}; TO=${4:-75}
case "$OUT" in /*) ;; *) OUT="$PWD/$OUT";; esac
make preview >/dev/null
T=$(mktemp -d)
gcc -O2 -ffast-math -o "$T/score" -x c - grand/score.c -lm -lpthread <<'C'
#include <stdio.h>
#include <stdlib.h>
void compose(float*);
int main(void){float *m=calloc(75*48000*2,4);compose(m);fwrite(m,4,75*48000*2,stdout);return 0;}
C
"$T/score" > "$T/music.f32"
BEATS=$(python3 -c "import sys;f,a,b=int(sys.argv[1]),float(sys.argv[2]),float(sys.argv[3]);print(','.join('%.5f'%((a+i/f)*128/60) for i in range(int((b-a)*f))))" "$FPS" "$FROM" "$TO")
BEATS=$BEATS ./.build/grand.preview 2>/dev/null | ffmpeg -y -loglevel error \
  -f rawvideo -pix_fmt bgra -s 1920x1080 -r "$FPS" -i - \
  -f f32le -ar 48000 -ac 2 -ss "$FROM" -t "$(python3 -c "print($TO-$FROM)")" -i "$T/music.f32" \
  -c:v libx264 -preset medium -crf 18 -g "$FPS" -pix_fmt yuv420p -c:a aac -b:a 256k -shortest "$OUT"
rm -rf "$T"
echo "Fertig: $OUT"
