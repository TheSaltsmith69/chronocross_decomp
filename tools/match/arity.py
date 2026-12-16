"""Argument counts of asm functions, read from their .s files.

m2c only knows how many arguments a call passes from the callee's prototype. For a callee that
is still asm and not declared where the caller sits, it guesses from the argument registers the
caller sets before the jal, so a register that still holds the caller's own argument (passed
straight through) is left out of the call: `f(arg0, arg1, arg2, 0x808080, arg3)` comes out as
`f(0x808080, arg3)`. decomp.py declares such callees with the count found here.

arity(NAME, near=PATH) scans NAME's .s in order and counts:
  - $a0-$a3 read before they are written (an `sw $aN` home store counts as a read)
  - stack arguments: loads/stores at frame+0x10 and up (arg 4, 5, ...)
  - registers still untouched when it calls another function that takes them (pass-through)
A function that calls through a pointer (jalr) with argument registers it never set is a
wrapper whose count depends on the target: arity() returns None for it (no prototype).
The scan is linear over the whole function (branches ignored), so a register written on one
path and read on another counts as written: it can only miss an argument, not invent one.
"""
import glob, os, re

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
AREG = {"$a0": 0, "$a1": 1, "$a2": 2, "$a3": 3}
# first operand is a source too (stores, branches, moves to coprocessors, jr/jalr, mult/div)
ALL_SRC = re.compile(r"^(s[bhw]|sw[lr]|swc\d|b\w*|jr|jalr|mult\w*|div\w*|mt\w+|ct\w+|teq|tne)$")
JUMP = re.compile(r"^(j|jal|jalr|jr|b\w*)$")
INSN = re.compile(r"^\s*/\*.*?\*/\s+(\S+)\s*(.*)$")
_cache = {}


def find_asm(name, near=None):
    """NAME's .s file: the one next to NEAR (the caller's .s) if there is one, else the only one."""
    if near:
        p = os.path.join(os.path.dirname(near), name + ".s")
        if os.path.exists(p):
            return p
    hits = glob.glob(f"{ROOT}/asm/**/{name}.s", recursive=True)
    return hits[0] if len(hits) == 1 else None


def insns(path):
    out = []
    for l in open(path):
        m = INSN.match(l)
        if m and not m.group(1).startswith("."):          # skip .word etc. (rodata in the file)
            ops = [o.strip() for o in m.group(2).split("#")[0].split(",") if o.strip()]
            out.append((m.group(1), ops))
    return out


def arity(name, near=None, depth=2):
    key = (name, near)
    if key in _cache:
        return _cache[key]
    path = find_asm(name, near)
    if not path:
        return None
    _cache[key] = None          # recursion guard
    code = insns(path)
    frame = 0
    for op, ops in code[:8]:
        if op == "addiu" and ops[:2] == ["$sp", "$sp"] and ops[2].startswith("-"):
            frame = int(ops[2][1:], 0)
    # a jump's or branch's delay slot runs before it takes effect: scan it first
    code = list(code)
    i = 0
    while i < len(code) - 1:
        if JUMP.match(code[i][0]):
            code[i], code[i + 1] = code[i + 1], code[i]
            i += 2
        else:
            i += 1
    written, n = set(), 0
    for op, ops in code:
        if not ops:
            continue
        srcs = ops if ALL_SRC.match(op) else ops[1:]
        dst = None if ALL_SRC.match(op) else ops[0]
        for s in srcs:
            for r in re.findall(r"\$a[0-3]", s):
                if r not in written:
                    n = max(n, AREG[r] + 1)
            m = re.match(r"^(-?(?:0x)?[0-9A-Fa-f]+)\(\$sp\)$", s)
            if m and frame:
                off = int(m.group(1), 0) - frame
                if off >= 0x10:
                    n = max(n, 4 + (off - 0x10) // 4 + 1)
                elif off >= 0 and op.startswith("l"):
                    n = max(n, off // 4 + 1)       # a home slot read back
        if op == "jalr" and any(r not in written for r in AREG):
            # calls a function pointer with registers it never set: a wrapper that hands its
            # arguments on, so how many it takes depends on the target (unknown)
            _cache[key] = None
            return None
        tail = op == "j" and not ops[0].startswith(".")      # j func_X: a tail call
        if (op == "jal" or tail) and depth:
            k = arity(ops[0], path, depth - 1)
            if k is None and any(r not in written for r in AREG) and find_asm(ops[0], path):
                _cache[key] = None                           # hands them to an unknown count
                return None
            for r, i in AREG.items():
                if i < (k or 0) and r not in written:
                    n = max(n, i + 1)
        if dst in AREG:
            written.add(dst)
        if op in ("jal", "jalr"):
            written.update(AREG)          # the call clobbers $a0-$a3: later reads are scratch
    _cache[key] = n
    return n


def callees(path):
    """Functions the .s at PATH calls directly (jal), in order, without repeats."""
    seen = []
    for op, ops in insns(path):
        if op == "jal" and ops and ops[0] not in seen and not ops[0].startswith("."):
            seen.append(ops[0])
    return seen


if __name__ == "__main__":
    import sys
    for a in sys.argv[1:]:
        print(a, arity(a))
