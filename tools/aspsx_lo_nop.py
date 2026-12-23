#!/usr/bin/env python3
"""Keep the load-delay nop in front of a `%lo(sym)(reg)` access.

gcc marks the slot with `#nop`. maspsx takes a symbolic operand for one that
expands through $at and leaves the nop out, but here the address register is
the one just loaded, so the nop is needed (and is in the original):

        lw      $10,84($sp)
        #nop                    <- dropped by maspsx
        lw      $2,%lo(D_800E3A44)($10)

Also caps rodata alignment at 4, as FIXALIGN does for the other objects.
Reads stdin, writes stdout.
"""
import re
import sys

LOAD = re.compile(r'\t(?:lb|lbu|lh|lhu|lw)\t(\$\w+),')
LO = re.compile(r'\t[ls]\w+\t\$\w+,%lo\([^)]*\)\((\$\w+)\)')

lines = [re.sub(r'^\t\.align\t3$', '\t.align\t2', x) for x in sys.stdin.read().split('\n')]
for i in range(1, len(lines) - 1):
    a, b = LOAD.match(lines[i - 1]), LO.match(lines[i + 1])
    if lines[i] == '\t#nop' and a and b and a.group(1) == b.group(1):
        lines[i] = '\tnop'
sys.stdout.write('\n'.join(lines))
