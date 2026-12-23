#!/bin/bash
# kullanım: bash kur.sh sahne   (3 boyutlu ve hazır sahneler + tarifler, ~5 sn)
#           bash kur.sh cizim   (48 çizim stili, ~40 sn)
# Paketler npm'den, sürümü sabit listeyle gelir. Depoya node_modules gönderilmez.
set -e; cd "$(dirname "${BASH_SOURCE[0]}")"
case "$1" in
 sahne) cd sahne/kit; [ -d node_modules/three ] || npm ci --no-audit --no-fund --silent; mkdir -p vendor; cp node_modules/gsap/dist/gsap.min.js vendor/;;
 cizim) cd cizim; [ -d node_modules/remotion ] || npm ci --no-audit --no-fund --silent;;
 *) sed -n 2,3p "$0"; exit 2;; esac; echo "$1 hazır"
