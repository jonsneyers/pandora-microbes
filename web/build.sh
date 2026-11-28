#!/bin/bash
# Web build of Pandora Microbes (Emscripten + SDL2 ports)
set -e
cd "$(dirname "$0")"
mkdir -p out
SRC="src/sdl12compat.cpp src/ui.cpp src/util.cpp src/enemy.cpp src/level.cpp src/text.cpp src/board.cpp src/sound.cpp src/hiscores.cpp src/menu.cpp src/story.cpp src/replay.cpp src/main.cpp"
FLAGS="${OPT:--O2} --profiling-funcs -Isrc -DPANDORA -D__LINUX__ -sUSE_SDL=2 -sUSE_SDL_IMAGE=2 -sSDL2_IMAGE_FORMATS=[\"png\"] -sUSE_SDL_TTF=2 -sUSE_SDL_MIXER=2 -sSDL2_MIXER_FORMATS=[\"ogg\"] -fexceptions"
emcc -c src/SDL_gfx/SDL_gfxPrimitives.c -o out/SDL_gfxPrimitives.o -O2 -std=gnu89 -Wno-implicit-int -Isrc -sUSE_SDL=2
emcc -c src/SDL_gfx/neon_fallback.c -o out/neon_fallback.o -O2 -sUSE_SDL=2
# The original has files that differ only in case (bigA.png and biga.png, shootA.ogg and shoota.ogg, ...).
# macOS can't keep both in one folder, so the lower-case ones live in casefix/ and are mapped back here.
CASEFIX=""
for f in casefix/*__*; do
  d=$(basename "$f"); dir=${d%%__*}; name=${d#*__}
  CASEFIX="$CASEFIX --preload-file $f@/app/${dir//_//}/$name"
done
em++ $FLAGS $SRC out/SDL_gfxPrimitives.o out/neon_fallback.o -o out/microbes.js \
  -sASYNCIFY -sASYNCIFY_STACK_SIZE=65536 -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=1048576 \
  -lidbfs.js -sEXPORTED_RUNTIME_METHODS=[\"FS\",\"callMain\"] -sEXPORTED_FUNCTIONS=[\"_main\",\"_web_key\"] -sFORCE_FILESYSTEM \
  --preload-file data@/app/data --preload-file levels_a@/app/levels_a \
  --preload-file levelpacks@/app/levelpacks --preload-file icon.png@/app/icon.png --preload-file story.txt@/app/story.txt --preload-file credits.txt@/app/credits.txt \
  --exclude-file '*.mp3' $CASEFIX
cp shell/index.html out/index.html
cp shell/manifest.webmanifest out/manifest.webmanifest
cp icon.png out/icon.png
