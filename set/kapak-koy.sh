#!/bin/bash
# KAPAĞI VİDEONUN İÇİNE KOYAR: bash kapak-koy.sh <giris.mp4> <kapak1.jpg> <cikti.mp4>   (giriş ve çıktı aynı dosya olabilir)
# İlk 3 karenin (0,1 sn) yerine kapak gelir. Süre, ses ve altyazı zamanı değişmez. Uygulamalar ilk kareyi kapak olarak alır.
set -e
G=$1; J=$2; O=$3; T=$(mktemp -d)/v.mp4
q(){ ffprobe -v error -select_streams v:0 -show_entries "$1" -of csv=p=0 "$G" | head -1 | tr -d ','; }
SN=$(q format=duration); M=$(q stream=color_space); [ "$M" = bt709 ] && M=bt709 || M=bt601
K=$(python3 -c "print(max(2500,min(9000,int(26*8000/$SN-200))))")
ffmpeg -nostdin -v error -y -i "$G" -i "$J" -filter_complex "[1:v]scale=1080:1920:force_original_aspect_ratio=increase:out_color_matrix=$M:out_range=tv,crop=1080:1920,setsar=1,format=yuv420p[k];[0:v][k]overlay=0:0:enable='lt(n,3)':format=yuv420,format=yuv420p[o]" \
 -map '[o]' -map 0:a? -c:v libx264 -preset fast -crf 20 -maxrate ${K}k -bufsize ${K}k -force_key_frames 'expr:eq(n,3)' -c:a copy -movflags +faststart "$T"
a=$(q stream=nb_frames); b=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$T" | tr -d ',')
[ "$a" = "$b" ] || { echo "HATA: kare sayısı değişti $a -> $b"; exit 1; }
mv "$T" "$O"; echo "kapak içinde: $O $(stat -c%s "$O") bayt, $b kare"
