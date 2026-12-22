#!/usr/bin/env python3
"""Load double constants from .rdata, as ASPSX does for some PsyQ library objects.

cc1 writes `li.d $16,1.0`. maspsx turns that into immediates, but in objects
such as libmath's square root the constant sits in .rdata and is loaded with
one `lui $at` and two `lw`. This filter reads cc1's output on stdin.
"""
import re
import struct
import sys

count = 0
for line in sys.stdin:
    m = re.match(r"\s*li\.d\s+\$(\d+),(\S+)", line)
    if not m:
        sys.stdout.write(line)
        continue
    reg, (lo, hi) = int(m[1]), struct.unpack("<2I", struct.pack("<d", float(m[2])))
    label = f"$LD{count}"
    count += 1
    print(f"\t.rdata\n\t.align\t2\n{label}:\n\t.word\t0x{lo:08x}\n\t.word\t0x{hi:08x}\n\t.text")
    print("\t.set\tnoat")
    print(f"\tlui\t$1,%hi({label})")
    print(f"\tlw\t${reg},%lo({label})($1)")
    print(f"\tlw\t${reg + 1},%lo({label}+4)($1)")
    print("\t.set\tat")
