#!/bin/bash
# SEN TARZI bitiş: bash bitir-sen.sh <cikti-sesli.mp4> <cikti-sessiz.mp4>   (önce dizgi.py; film.c, olay.json hazır olmalı)
set -e
SN=$(python3 -c "import re;print(re.search(r'SURE ([\d.]+)',open('zaman.h').read()).group(1))"); N=$(python3 -c "print(round($SN*30))"); Y=$((N/2)); K=$(python3 -c "print(min(9000,int(24*8000/$SN-200)))")
gcc -O3 -march=native -ffast-math film.c -o film $(pkg-config --cflags --libs cairo) -lm
python3 ses.py $SN sesli; python3 karistir.py
r(){ ./film $1 $2 | ffmpeg -v error -y -f rawvideo -pix_fmt bgra -s 1080x1920 -r 30 -i - -c:v libx264 -preset faster -crf 17 -maxrate ${K}k -bufsize ${K}k -pix_fmt yuv420p $3; }
r 0 $Y a.mp4 & A=$!; r $Y $N b.mp4 & B=$!; wait $A; wait $B
printf "file 'a.mp4'\nfile 'b.mp4'\n" > l.txt; ffmpeg -v error -y -f concat -i l.txt -c copy v.mp4
I=$(ffmpeg -hide_banner -i konusma.wav -af ebur128 -f null - 2>&1 | grep 'I:' | tail -1 | grep -oE '\-?[0-9.]+ LUFS' | cut -d' ' -f1); G=$(python3 -c "print(round(min(12,max(-6,-14-($I))),1))")
ffmpeg -v error -y -i v.mp4 -i konusma.wav -map 0:v -map 1:a -c:v copy -af "volume=${G}dB,alimiter=limit=0.84:level=false" -ar 48000 -c:a aac -b:a 192k -t $SN -movflags +faststart "$1"
ffmpeg -v error -y -i v.mp4 -i mix-sesli.wav -map 0:v -map 1:a -c:v copy -af volume=-9dB -c:a aac -b:a 160k -t $SN -movflags +faststart "$2"
./film cover; for i in 1 2; do convert kapak$i.png -quality 90 kapak$i.jpg; done
[ -f kapak.json ] && python3 kapak.py || echo "UYARI: yeni düzen kapak yok, kapak.json yazıp python3 kapak.py çalıştır"
rm -f z*.png; ffmpeg -v error -y -i "$1" -vf "fps=10/$SN,scale=300:-1" z%02d.png; montage z*.png kapak1.jpg kapak2.jpg -resize 300x -tile 6x -geometry +6+6 -quality 86 son.jpg
ffprobe -v error -show_entries stream=codec_name,width,height,duration -of csv "$1"; ffmpeg -hide_banner -i "$1" -af ebur128 -f null - 2>&1 | grep 'I:' | tail -1; ls -la "$1"
