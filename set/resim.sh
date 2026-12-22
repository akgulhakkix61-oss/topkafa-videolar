#!/bin/bash
# kullanım: bash resim.sh <ad> <url>  -> yeni Leonardo resmini indirir: arka/<ad>.jpg (saklanacak) ve resim/<ad>.png (filmin kullandığı)
#           bash resim.sh <ad>        -> arka/ içinde hazır duran resmi kullanıma hazırlar
set -e
mkdir -p arka resim
if [ -n "$2" ]; then case "$2" in https://cdn.leonardo.ai/*) ;; *) echo "yalnız cdn.leonardo.ai"; exit 2;; esac
 curl -fsS -m 60 -o "resim/$1.ham" "$2"; convert "resim/$1.ham" -filter Lanczos -resize 1080x1920^ -gravity center -extent 1080x1920 -unsharp 0x1 -quality 88 "arka/$1.jpg"; rm "resim/$1.ham"; fi
convert "arka/$1.jpg" "resim/$1.png"; identify "resim/$1.png"
