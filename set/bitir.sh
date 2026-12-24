#!/bin/bash
# kullanım: bash bitir.sh <saniye> <cikti.mp4>  -> ses, görüntü, birleştirme, iki kapak ve son denetim resmi (son.jpg) tek seferde
set -e
SN=$1; O=$2; N=$((SN*30)); Y=$((N/2))
# dosya 27 MB'ı geçmesin diye (panel sınırı 32 MB) görüntü hızı süreye göre sınırlanır; ses 192k ayrıca düşülür
K=$((27*8000/SN-200)); [ $K -gt 9000 ] && K=9000
gcc -O3 -march=native -ffast-math film.c -o film $(pkg-config --cflags --libs cairo) -lm
python3 ses.py $SN & P=$!
r(){ ./film $1 $2 | ffmpeg -v error -y -f rawvideo -pix_fmt bgra -s 1080x1920 -r 30 -i - -c:v libx264 -preset $([ $SN -gt 60 ] && echo faster || echo veryfast) -crf 16 -maxrate ${K}k -bufsize ${K}k -pix_fmt yuv420p $3; }
r 0 $Y a.mp4 & A=$!; r $Y $N b.mp4 & B=$!; wait $A; wait $B; wait $P
printf "file 'a.mp4'\nfile 'b.mp4'\n" > l.txt
ffmpeg -v error -y -f concat -i l.txt -c copy v.mp4
ffmpeg -v error -y -i v.mp4 -i mix.wav -map 0:v -map 1:a -c:v copy -af loudnorm=I=-14:TP=-1.5:LRA=11 -ar 48000 -c:a aac -b:a 192k -t $SN -movflags +faststart "$O"
./film cover; for i in 1 2; do convert kapak$i.png -quality 90 kapak$i.jpg; done
[ -f kapak.json ] && python3 kapak.py || echo "UYARI: yeni düzen kapak yok, kapak.json yazıp python3 kapak.py çalıştır"
rm -f z*.png; ffmpeg -v error -y -i "$O" -vf "fps=8/$SN,scale=300:-1" z%02d.png
montage z*.png -resize 300x -tile 4x -geometry +6+6 zz.jpg; montage kapak1.jpg kapak2.jpg -resize 300x -tile 2x -geometry +6+6 zk.jpg; convert zz.jpg zk.jpg -append -quality 86 son.jpg
ffprobe -v error -show_entries stream=codec_name,width,height,duration,nb_frames -of csv "$O"; ffmpeg -i "$O" -af volumedetect -f null - 2>&1 | grep -o '\(mean\|max\)_volume.*'; ls -la "$O"
