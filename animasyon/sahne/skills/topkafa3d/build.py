#!/usr/bin/env python3
"""3 boyutlu Topkafa sahnesi: ayar.json -> mp4. kullanım: build.py <ayar.json> [--snap 1.5,3.2]
ayar.json: {"template": "benim.html", "sure": 4}   (template: bu klasördeki template.html kopyası, sahnesi değiştirilmiş)"""
import sys, json
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / 'kit'))
import anim  # noqa: E402
if __name__ == '__main__':
    anim.build(HERE / 'template.html', {'sure': 4}, duration=lambda s: float(s['sure']), three=True)
