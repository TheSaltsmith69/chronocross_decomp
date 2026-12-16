#!/usr/bin/env python3
"""neartwins.py [--list] [--min N] [FUNC...] -- matches from functions shaped like matched ones.

twins.py finds exact copies (the same assembly once addresses are masked). Much more of the game
is near copies: the same instruction sequence with other struct offsets, strides, constants and
registers (an effect callback per overlay, a draw helper per record type). Two functions are
near-twins here when their mnemonic sequences are the same.

For every unmatched function with a matched near-twin, the twin's C is copied with
  - the names its relocations refer to swapped in (as twins.py does), and
  - every immediate that differs mapped to this function's value: the instructions are paired up
    in order, each differing immediate gives a pair donor -> target, and the pairs must agree
    (one donor value, one target value); each integer literal in the C with a donor value is
    rewritten to the target value (same notation)
and checked with trycc.py. A donor whose symbols or immediates don't line up one to one is
skipped, as are pairs whose registers differ (the C would need more than renumbering).

    neartwins.py --list      the groups: unmatched functions with a matched near-twin, and groups of
                             unmatched near-twins with no matched member yet (one fix, several matches)
    neartwins.py             try them; matches go to permuter/twins/near_matched.c
    neartwins.py --min N     only functions of at least N instructions (default 6)

Output: permuter/twins/ (near_tried.c, near_matched.c, near_log.txt).
"""
import argparse, glob, os, re, subprocess, sys
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import twins

ROOT, OUT, PY = twins.ROOT, twins.OUT, twins.PY
NUM = re.compile(r"(?<![\w.%$])(-?(?:0x[0-9A-Fa-f]+|\d+))(?![\w])")
REG = re.compile(r"\$\w+")
CNUM = re.compile(r"(?<![\w.])(-?)(0[xX][0-9A-Fa-f]+|\d+)([uUlL]*)(?![\w.])")


def shape(path):
    """(mnemonics, [operand text per insn], [reloc symbols]) of a .s, or None."""
    ops, args, syms, start = [], [], [], None
    for line in open(path, errors="replace"):
        m = twins.INSN.match(line)
        if not m:
            continue
        vram, op, a = int(m.group(1), 16), m.group(2), m.group(3).strip()
        if start is None:
            start = vram

        def rel(mm):
            syms.append(mm.group(2))
            return "%R"
        a = twins.RELOC.sub(rel, a)
        a = twins.LABEL.sub(lambda mm: f".L+{int(mm.group(1), 16) - start:X}", a)
        if op in twins.JUMP_OPS and re.fullmatch(r"[A-Za-z_]\w*", a):
            syms.append(a)
            a = "?"
        ops.append(op)
        args.append(a)
    return (tuple(ops), args, syms) if ops else None


def imm_map(dargs, targs):
    """donor value -> target value for the immediates that differ, or None when they don't line up
    (different registers, inconsistent pairs, operands that differ in more than numbers)."""
    mp, same = {}, set()
    for x, y in zip(dargs, targs):
        if REG.findall(x) != REG.findall(y):
            return None
        nx, ny = NUM.findall(x), NUM.findall(y)
        if len(nx) != len(ny) or NUM.sub("#", x) != NUM.sub("#", y):
            return None
        for a, b in zip(nx, ny):
            va, vb = int(a, 0), int(b, 0)
            if va == vb:
                same.add(va)
                continue
            if mp.setdefault(va, vb) != vb:
                return None
    return mp, same & set(mp)


def literals(code, mp):
    """Start offsets of the integer literals (outside strings/comments) whose value is in MP."""
    out = []
    for m in CNUM.finditer(code):
        if in_text(code, m.start()):
            continue
        if int(m.group(2), 0) * (-1 if m.group(1) else 1) in mp:
            out.append(m.start())
    return out


def in_text(code, pos):
    for m in re.finditer(r'"(?:\\.|[^"\\])*"|/\*.*?\*/|//[^\n]*', code, re.S):
        if m.start() <= pos < m.end():
            return True
    return False


def rewrite_nums(code, mp, keep=()):
    """Integer literals with a donor value rewritten to the target value, in the same notation,
    except those starting at the offsets in KEEP. A literal's sign is taken with it (`- 4` stays a
    subtraction; `-4` is the value -4)."""
    if not mp:
        return code
    keep = set(keep)

    def sub(m, base=0):
        neg, digits, suf = m.group(1), m.group(2), m.group(3)
        v = int(digits, 0) * (-1 if neg else 1)
        if v not in mp or base + m.start() in keep:
            return m.group(0)
        w = mp[v]
        s = (hex(abs(w)).upper().replace("0X", "0x") if digits.lower().startswith("0x") else str(abs(w)))
        return ("-" if w < 0 else ("" if not neg else "")) + s + suf if (neg or w < 0) else s + suf
    out, i = [], 0
    for m in re.finditer(r'"(?:\\.|[^"\\])*"|/\*.*?\*/|//[^\n]*', code, re.S):   # leave strings/comments
        out.append(CNUM.sub(lambda mm, b=i: sub(mm, b), code[i:m.start()]))
        out.append(m.group(0))
        i = m.end()
    out.append(CNUM.sub(lambda mm, b=i: sub(mm, b), code[i:]))
    return "".join(out)


def num_variants(code, mp, ambiguous, cap=32):
    """Rewritten C. A value that changes in some instructions and stays in others (4 -> -4 in one
    offset, 4 elsewhere) leaves it open which C literals to rewrite: every subset of those literals
    is tried (up to CAP variants), the plain all-rewritten one first."""
    amb = [pos for pos in literals(code, {v: 0 for v in ambiguous})]
    outs = [rewrite_nums(code, mp)]
    if amb:
        import itertools
        for k in range(1, len(amb) + 1):
            for keep in itertools.combinations(amb, k):
                outs.append(rewrite_nums(code, mp, keep))
                if len(outs) >= cap:
                    return outs
    return outs


def main():
    ap = argparse.ArgumentParser(usage=__doc__.split("\n")[0])
    ap.add_argument("funcs", nargs="*")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--min", type=int, default=6)
    a = ap.parse_args()
    os.makedirs(OUT, exist_ok=True)
    fh = open(os.path.join(OUT, "near_log.txt"), "a")
    texts, pending, dir_src = twins.load_src()

    exact = set()
    groups = defaultdict(list)               # mnemonics -> [(asmdir, name, args, syms, exact sig)]
    for path in glob.glob(f"{ROOT}/asm/**/nonmatchings/**/*.s", recursive=True):
        s = shape(path)
        if not s or len(s[0]) < a.min:
            continue
        d = os.path.relpath(os.path.dirname(path), ROOT)
        groups[s[0]].append((d, os.path.basename(path)[:-2], s[1], s[2]))

    want = {f.partition("@")[0] for f in a.funcs}
    jobs, orphan = [], []
    for mn, members in groups.items():
        done = [m for m in members if (m[0], m[1]) not in pending]
        todo = [m for m in members if (m[0], m[1]) in pending]
        if not todo:
            continue
        if not done:
            if len(todo) > 1:
                orphan.append((len(todo), len(mn), [twins.ref_of(n, dir_src[d], texts) for d, n, _, _ in todo]))
            continue
        donors = []
        for d, n, args, syms in done:
            src = dir_src.get(d) or next((p for p, t in texts.items() if twins.defines(t, n)), None)
            if src and twins.defines(texts[src], n):
                donors.append((src, n, args, syms))
        for d, n, args, syms in todo:
            if want and n not in want:
                continue
            if donors:
                jobs.append((twins.ref_of(n, dir_src[d], texts), n, args, syms, donors, len(mn)))

    twins.log(f"neartwins: {len(jobs)} unmatched function(s) with a matched near-twin; "
              f"{len(orphan)} groups ({sum(o[0] for o in orphan)} functions) of unmatched near-twins "
              f"with no matched member", fh)
    if a.list:
        for ref, n, args, syms, donors, k in sorted(jobs):
            print(f"{ref} ({k} insns): " + ", ".join(dn for _, dn, _, _ in donors[:4]) + (" ..." if len(donors) > 4 else ""))
        print("\nunmatched groups, biggest first (size x insns):")
        for cnt, k, refs in sorted(orphan, key=lambda o: (-o[0], -o[1])):
            print(f"  {cnt} x {k}: {' '.join(refs[:8])}{' ...' if len(refs) > 8 else ''}")
        return

    tried, blocks = [], {}
    skipped = 0
    for ref, n, targs, tsyms, donors, k in sorted(jobs):
        variants = []
        for src, dn, dargs, dsyms in donors:
            if len(dsyms) != len(tsyms):
                continue
            names, ok = {dn: n}, True
            for x, y in zip(dsyms, tsyms):
                if names.setdefault(x, y) != y:
                    ok = False
                    break
            r = imm_map(dargs, targs) if ok else None
            if r is None:
                continue
            mp, amb = r
            code = twins.donor_c(texts[src], dn)
            if not code:
                continue
            code = twins.rename(code, {x: y for x, y in names.items() if x != y})
            for c in num_variants(code, mp, amb):
                variants.append((dn, c, len(mp)))
            if len({v[0] for v in variants}) >= 3:
                break
        if variants:
            blocks[ref] = variants
            for dn, code, nm in variants:
                tried.append(f"// @@{ref}\n/* near-twin of {dn} ({nm} immediates changed) */\n{code}\n")
        else:
            skipped += 1
    twins.log(f"neartwins: {len(blocks)} with a usable donor, {skipped} skipped (registers or "
              f"immediates don't line up)", fh)
    if not tried:
        return
    tried_p = os.path.join(OUT, "near_tried.c")
    open(tried_p, "w").write("\n".join(tried))
    keep = []
    for ref in sorted(blocks):                 # one at a time: donor C copied into the same file clashes
        for dn, code, nm in blocks[ref]:
            p = os.path.join(OUT, ".near_one.c")
            open(p, "w").write(f"// @@{ref}\n{code}\n")
            rr = subprocess.run([PY, os.path.join(HERE, "trycc.py"), p], cwd=ROOT, capture_output=True, text=True)
            if re.search(r"1/1 match", rr.stdout):
                keep.append(f"// @@{ref}\n/* near-twin of {dn} ({nm} immediates changed) */\n{code}\n")
                twins.log(f"{ref}: MATCH (from {dn})", fh)
                break
        else:
            twins.log(f"{ref}: no match", fh)
    matched_p = os.path.join(OUT, "near_matched.c")
    open(matched_p, "w").write("\n".join(keep))
    twins.log(f"neartwins: {len(keep)} of {len(blocks)} matched (trycc) -> {os.path.relpath(matched_p, ROOT)}", fh)


if __name__ == "__main__":
    main()
