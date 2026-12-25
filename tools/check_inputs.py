#!/usr/bin/env python3
"""Check that every original file the build is compared with is there and is the right one.

usage: tools/check_inputs.py CONFIG.yaml ...   (run by `make verify`)

Each splat config names its original file (target_path) and that file's SHA1. A plain `make`
skips overlays that were not extracted; this fails on them, so nothing goes unchecked.
"""
import hashlib, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
bad = 0
for cfg in sys.argv[1:]:
    text = (ROOT / cfg).read_text()
    want = re.search(r"^sha1: *([0-9a-f]{40})", text, re.M)[1]
    path = re.search(r"^ *target_path: *(\S+)", text, re.M)[1]
    f = ROOT / path
    if not f.exists():
        print(f"MISSING: {path} ({cfg})")
    elif hashlib.sha1(f.read_bytes()).hexdigest() != want:
        print(f"WRONG FILE: {path} does not have the SHA1 in {cfg}")
    else:
        continue
    bad += 1
if bad:
    sys.exit(f"{bad} of {len(sys.argv) - 1} original files missing or wrong: see docs/building.md for how to extract them")
print(f"{len(sys.argv) - 1} original files present, all with the right SHA1")
