#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
binary="$(mktemp "${TMPDIR:-/tmp}/nuvio-merge-escala.XXXXXX")"
trap 'rm -f "$binary"' EXIT
sources=()
for source in src/*.c src/dts/*.c; do
  case "$source" in src/main.c|src/ajustes.c) continue;; esac
  sources+=("$source")
done
if [ "$(uname -s)" = Darwin ]; then
  cc "${sources[@]}" tests/ajustes_merge_escala.c -Isrc -Itests -O1 -g -o "$binary" \
    -I/opt/homebrew/include -I/opt/homebrew/include/SDL2 \
    -L/opt/homebrew/lib -lSDL2 -lSDL2_image -lSDL2_ttf -lz -framework OpenGL
else
  objs=("${sources[@]}")
  if [ -n "${NUVIO_TEST_OBJS:-}" ]; then objs=("$NUVIO_TEST_OBJS"/*.o); fi
  cc "${objs[@]}" tests/ajustes_merge_escala.c -Isrc -Itests -O1 -g -o "$binary" \
    $(pkg-config --cflags --libs sdl2 SDL2_image SDL2_ttf glesv2 egl zlib) \
    -lm -lpthread -ldl
fi
"$binary"
