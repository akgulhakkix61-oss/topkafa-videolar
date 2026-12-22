#!/bin/bash
# kullanım: bash kare.sh 0.2 1.4 2.6 ...  -> derler, anları çizer, hepsini tek resimde toplar: kareler.jpg. İlk 4 an panel önizlemesi olur: on1.jpg .. on4.jpg
set -e
gcc -O3 -march=native -ffast-math film.c -o film $(pkg-config --cflags --libs cairo) -lm
rm -f k[0-9]*.png; ./film still "$@"
montage k[0-9]*.png -resize 360x -tile 5x -geometry +8+8 -quality 86 kareler.jpg
i=1; for t in "${@:1:4}"; do convert $(printf 'k%05.2f.png' $t) -resize 540x -quality 84 on$i.jpg; i=$((i+1)); done; identify kareler.jpg
