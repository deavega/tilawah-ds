#!/bin/bash
# simulator: bash sim.sh skrip...   (keluaran /tmp/ds/*.png)
cd "$(dirname "$0")"; mkdir -p /tmp/ds; rm -f /tmp/ds/*.ppm; gcc -g -O1 -fsanitize=address,undefined -fno-sanitize=alignment -DHOST -Wall -Wno-misleading-indentation -Wno-format-truncation -Wno-unused-function src/app.c src/gambar.c src/host.c -o /tmp/ds/host || exit 1
echo "$@" | ASAN_OPTIONS=detect_leaks=0 /tmp/ds/host data/quran.dat ${SV:-/tmp/ds/save.dat} /tmp/ds; for f in /tmp/ds/*.ppm; do [ -f $f ] && convert $f -filter point ${f%.ppm}.png; done
