#!/bin/bash
# kullanım: bash sesli.sh <saniye> <sessiz.mp4> <ses.mp3> <yazi.json> <sesli.mp4>   görüntü yeniden çizilmez
set -e
python3 ses.py $1 sesli
python3 seslendir.py $3 $4 mix-sesli.wav konusma.wav
I=$(ffmpeg -hide_banner -i konusma.wav -af ebur128 -f null - 2>&1 | grep 'I:' | tail -1 | grep -oE '\-?[0-9.]+ LUFS' | cut -d' ' -f1)
G=$(python3 -c "print(round(min(12,max(-6,-14-($I))),1))")
ffmpeg -v error -y -i $2 -i konusma.wav -map 0:v -map 1:a -c:v copy -af "volume=${G}dB,alimiter=limit=0.84:level=false" -ar 48000 -c:a aac -b:a 192k -t $1 -movflags +faststart "$5"
ffprobe -v error -show_entries stream=codec_name,duration -of csv "$5"; ls -la "$5"
