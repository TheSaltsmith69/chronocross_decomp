#!/usr/bin/env python3
"""Pad `mflo; load; mult` the way ASPSX does.

The R3000 needs two instructions between mflo/mfhi and the next mult/div.
maspsx adds the missing nop when the one instruction in between is an ALU
instruction, but not when it is a load whose result the mult does not use:

        mflo    $4
        lh      $2,0($19)
        nop                     <- missing in maspsx's output
        mult    $3,$18

Also caps rodata alignment at 4, as FIXALIGN does for the other objects.
Reads stdin, writes stdout.
"""
import re
import sys

LOAD = re.compile(r'\t(?:lb|lbu|lh|lhu|lw)\t(\$\w+),\S*\(\$\w+\)')
MULDIV = re.compile(r'\t(?:mult|multu|div|divu|rem|remu)\t(.*)')

lines = [re.sub(r'^\t\.align\t3$', '\t.align\t2', x) for x in sys.stdin.read().split('\n')]
insns = [i for i, x in enumerate(lines) if x.startswith('\t') and not re.match(r'\t[.#]', x)]
pad = set()
for a, b, c in zip(insns, insns[1:], insns[2:]):
    load, mul = LOAD.match(lines[b]), MULDIV.match(lines[c])
    if re.match(r'\t(mflo|mfhi)\t', lines[a]) and load and mul \
            and load.group(1) not in re.findall(r'\$\w+', mul.group(1)):
        pad.add(b)
for i, x in enumerate(lines):
    lines[i] = x + '\n\tnop' if i in pad else x
sys.stdout.write('\n'.join(lines))
