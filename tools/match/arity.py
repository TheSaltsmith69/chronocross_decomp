"""Argument counts of asm functions, read from their .s files.

m2c only knows how many arguments a call passes from the callee's prototype. For a callee that
is still asm and not declared where the caller sits, it guesses from the argument registers the
caller sets before the jal, so a register that still holds the caller's own argument (passed
straight through) is left out of the call: `f(arg0, arg1, arg2, 0x808080, arg3)` comes out as
`f(0x808080, arg3)`. decomp.py declares such callees with the count found here.

arity(NAME, near=PATH) is the number of arguments NAME reads:
  - $a0-$a3 live on entry (liveness over the function's control flow, delay slots executed
    before their jump; a call clobbers $a0-$a3 and reads the ones its callee takes)
  - stack arguments: loads/stores at frame+0x10 and up (arg 4, 5, ...), and home slots read back
A function that calls through a pointer (jalr), or calls one whose count is unknown, with argument
registers it never set is a wrapper whose count depends on the target: arity() returns None.
"""
import glob, os, re

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
AREG = {"$a0": 0, "$a1": 1, "$a2": 2, "$a3": 3}
# first operand is a source too (stores, branches, moves to coprocessors, jr/jalr, mult/div)
ALL_SRC = re.compile(r"^(s[bhw]|sw[lr]|swc\d|b\w*|jr|jalr|mult\w*|div\w*|mt\w+|ct\w+|teq|tne)$")
JUMP = re.compile(r"^(j|jal|jalr|jr|b\w*)$")
INSN = re.compile(r"^\s*/\*.*?\*/\s+(\S+)\s*(.*)$")
LABEL = re.compile(r"^\s*(\.L\w+):")
_cache = {}


def find_asm(name, near=None):
    """NAME's .s file: the one next to NEAR (the caller's .s) if there is one, else the only one."""
    if near:
        p = os.path.join(os.path.dirname(near), name + ".s")
        if os.path.exists(p):
            return p
    hits = glob.glob(f"{ROOT}/asm/**/{name}.s", recursive=True)
    return hits[0] if len(hits) == 1 else None


def insns(path, labels=None):
    """[(mnemonic, [operands])] of the function's instructions (directives such as .word skipped).
    With a LABELS dict, also fills it with label -> index of the instruction it marks."""
    out, pend = [], []
    for l in open(path):
        lm = LABEL.match(l)
        if lm:
            pend.append(lm.group(1))
            continue
        m = INSN.match(l)
        if m and not m.group(1).startswith("."):          # skip .word etc. (rodata in the file)
            ops = [o.strip() for o in m.group(2).split("#")[0].split(",") if o.strip()]
            if labels is not None:
                for p in pend:
                    labels[p] = len(out)
            pend = []
            out.append((m.group(1), ops))
    return out


def _regs(op, ops):
    """(argument registers read, argument registers written) by one instruction."""
    srcs = ops if ALL_SRC.match(op) else ops[1:]
    use = {AREG[r] for s in srcs for r in re.findall(r"\$a[0-3]", s)}
    dst = None if ALL_SRC.match(op) else (ops[0] if ops else None)
    return use, ({AREG[dst]} if dst in AREG else set())


def arity(name, near=None, depth=2):
    key = (name, near)
    if key in _cache:
        return _cache[key]
    path = find_asm(name, near)
    if not path:
        return None
    _cache[key] = None          # recursion guard
    labels = {}
    code = insns(path, labels)
    frame = 0
    for op, ops in code[:8]:
        if op == "addiu" and ops[:2] == ["$sp", "$sp"] and ops[2].startswith("-"):
            frame = int(ops[2][1:], 0)
    # stack arguments and home slots read back (any path)
    n = 0
    for op, ops in code:
        for s in (ops if ALL_SRC.match(op) else ops[1:]):
            m = re.match(r"^(-?(?:0x)?[0-9A-Fa-f]+)\(\$sp\)$", s)
            if m and frame:
                off = int(m.group(1), 0) - frame
                if off >= 0x10:
                    n = max(n, 4 + (off - 0x10) // 4 + 1)
                elif off >= 0 and op.startswith("l"):
                    n = max(n, off // 4 + 1)
    # control flow: a jump's delay slot runs first, so model the pair as (slot, jump)
    N = len(code)
    order = list(range(N))
    for i in range(N - 1):
        if JUMP.match(code[i][0]):
            order[i], order[i + 1] = i + 1, i
    pos = {ix: k for k, ix in enumerate(order)}          # original index -> position in order
    succ = []
    for k, ix in enumerate(order):
        op, ops = code[ix]
        nxt = [k + 1] if k + 1 < N else []
        tgt = [pos[labels[o]] for o in ops if o in labels]
        if JUMP.match(op) and ix + 1 < N and order[k - 1] == ix + 1 if k else False:
            pass
        if op == "jr":
            succ.append([])                               # return (or a jump table: rare)
        elif op == "j":
            succ.append(tgt if tgt else [])               # a tail call j func_X ends the path
        elif op.startswith("b"):
            succ.append(nxt + tgt)
        else:
            succ.append(nxt)
    calls = {}
    for k, ix in enumerate(order):
        op, ops = code[ix]
        if op == "jal" or (op == "j" and ops and not ops[0].startswith(".")):
            if depth:
                c = arity(ops[0], path, depth - 1)
                calls[k] = c if c is not None else ("?" if find_asm(ops[0], path) else 0)
            else:
                calls[k] = 0
        elif op == "jalr":
            calls[k] = "?"

    def live_in_entry(unknown_reads_all):
        use, defs = [], []
        for k, ix in enumerate(order):
            u, d = _regs(*code[ix])
            if k in calls:
                c = calls[k]
                u = u | (set(range(4)) if c == "?" and unknown_reads_all else set(range(min(c, 4))) if c != "?" else set())
                d = d | set(range(4))                     # the call clobbers $a0-$a3
            use.append(u)
            defs.append(d)
        live = [set() for _ in range(N)]
        changed = True
        while changed:
            changed = False
            for k in range(N - 1, -1, -1):
                out = set().union(*(live[s] for s in succ[k])) if succ[k] else set()
                new = use[k] | (out - defs[k])
                if new != live[k]:
                    live[k], changed = new, True
        return live[0] if N else set()

    base = live_in_entry(False)
    if live_in_entry(True) != base:                       # depends on what a pointer/unknown call takes
        return None
    n = max([n] + [r + 1 for r in base])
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
