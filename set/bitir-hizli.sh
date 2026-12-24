#!/bin/bash
# HIZLI MERAK bitiş: bash bitir-hizli.sh cikti-sesli.mp4 cikti-sessiz.mp4   (önce hizli.py; film.c ve olay.json hazır olmalı)
set -e
SN=$(python3 -c "import re;print(re.search(r'SURE ([\d.]+)',open('zaman.h').read()).group(1))"); N=$(python3 -c "print(round($SN*30))"); Y=$((N/2))
gcc -O3 -march=native -ffast-math film.c -o film $(pkg-config --cflags --libs cairo) -lm
python3 ses.py $SN sesli; python3 karistir.py
r(){ ./film $1 $2 | ffmpeg -v error -y -f rawvideo -pix_fmt bgra -s 1080x1920 -r 30 -i - -c:v libx264 -preset faster -crf 19 -maxrate 3800k -bufsize 7600k -pix_fmt yuv420p $3; }
r 0 $Y a.mp4 & A=$!; r $Y $N b.mp4 & B=$!; wait $A; wait $B
printf "file 'a.mp4'\nfile 'b.mp4'\n" > l.txt; ffmpeg -v error -y -f concat -i l.txt -c copy v.mp4
I=$(ffmpeg -hide_banner -i konusma.wav -af ebur128 -f null - 2>&1 | grep 'I:' | tail -1 | grep -oE '\-?[0-9.]+ LUFS' | cut -d' ' -f1); G=$(python3 -c "print(round(min(12,max(-6,-14-($I))),1))")
ffmpeg -v error -y -i v.mp4 -i konusma.wav -map 0:v -map 1:a -c:v copy -af "volume=${G}dB,alimiter=limit=0.84:level=false" -ar 48000 -c:a aac -b:a 192k -t $SN -movflags +faststart "$1"
ffmpeg -v error -y -i v.mp4 -f lavfi -i anullsrc=r=48000:cl=stereo -c:v copy -c:a aac -t $SN -movflags +faststart "$2"
ls -la "$1" "$2"; ffprobe -v error -show_entries stream=codec_name,width,height,duration -of csv=p=0 "$1"
