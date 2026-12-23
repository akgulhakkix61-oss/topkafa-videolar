#!/bin/bash
# kullanım: bash kur.sh   (~3 sn). Kare çekmek için gereken tek paketi kurar; tarayıcı bulutta hazırdır.
set -e; cd "$(dirname "${BASH_SOURCE[0]}")"; [ -d node_modules/playwright-core ] || npm ci --no-audit --no-fund --silent; echo hazır
