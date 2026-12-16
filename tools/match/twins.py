#!/usr/bin/env python3
"""twins.py [--list] [--lock] [FUNC...] -- free matches from code the game has more than once.

Two functions are twins when their assembly is the same once the addresses relocations fill in
are masked: %hi/%lo symbols and jal/j targets become "?", branch labels become offsets from the
function's start. Overlays that load at the same address (ov_party, ov_party2, ov_monmenu, ...)
and helpers compiled into several modules are full of them.

For every function still INCLUDE_ASM whose twin is already C, the twin's C (with the
declarations just above it) is copied with the names its relocations refer to swapped for the
ones this function's relocations name, in instruction order (its own name too). A name the two
use inconsistently (one donor symbol -> two target symbols) makes that donor unusable. Several
matched twins are tried in turn. Each candidate goes through trycc.py (instructions compared with
relocations masked), like any hand-written candidate.

    twins.py --list          only list the twin groups that have a matched and an unmatched member
    twins.py                 try them all; matches go to permuter/twins/matched.c (candidate file)
    twins.py --lock          also lock the matches: full build with all of them, reverted if the
                             build doesn't match (then each is built on its own to find the bad one)
    twins.py FUNC ...        only these targets (NAME or NAME@MODULE)

The idea comes from decompdecomp (RetroReversing, twins.py); this is our own implementation.
Output: permuter/twins/ (tried.c, matched.c, log.txt).
"""
import argparse, glob, os, re, subprocess, sys, time
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
OUT = os.path.join(ROOT, "permuter", "twins")
PY = os.path.join(ROOT, ".venv", "bin", "python3")

INSN = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]+) [0-9A-F]+ \*/\s+(\S+)\s*(.*)$")
LABEL = re.compile(r"\.L([0-9A-F]{8})\b")
RELOC = re.compile(r"%(hi|lo|gp_rel)\(([A-Za-z_.$][\w.$]*)((?:\s*[+-]\s*0x[0-9A-Fa-f]+|\s*[+-]\s*\d+)?)\)")
JUMP_OPS = {"jal", "j"}
INC = re.compile(r'^INCLUDE_ASM\(\s*"([^"]+)"\s*,\s*(\w+)\s*\);', re.M)


def log(msg, fh=None):
    print(msg, flush=True)
    if fh:
        fh.write(time.strftime("%H:%M:%S ") + msg + "\n")


def signature(path):
    """(masked instruction tuple, [symbols in reloc order]) of a splat .s file, or None."""
    insns, syms, start = [], [], None
    for line in open(path, errors="replace"):
        m = INSN.match(line)
        if not m:
            continue
        vram, op, args = int(m.group(1), 16), m.group(2), m.group(3).strip()
        if start is None:
            start = vram

        def rel(mm):
            syms.append(mm.group(2))
            return f"%{mm.group(1)}(?{mm.group(3).replace(' ', '')})"
        args = RELOC.sub(rel, args)
        args = LABEL.sub(lambda mm: f".L+{int(mm.group(1), 16) - start:X}", args)
        if op in JUMP_OPS and re.fullmatch(r"[A-Za-z_]\w*", args):
            syms.append(args)
            args = "?"
        insns.append(f"{op} {args}")
    if len(insns) < 4:                      # too short: a few instructions match anything
        return None
    return tuple(insns), syms


def load_src():
    texts = {p: open(p, errors="replace").read() for p in glob.glob(f"{ROOT}/src/**/*.c", recursive=True)}
    pending, dir_src = set(), {}             # (asmdir, name) still asm; asmdir -> src file
    for p, t in texts.items():
        for d, n in INC.findall(t):
            pending.add((d, n))
            dir_src.setdefault(d, p)
    # a file with no INCLUDE_ASM left still owns its asm folder (a fully matched overlay is a donor):
    # src/ov_X/f.c <-> asm/ov_X/nonmatchings/f, src/<rest>.c <-> asm/nonmatchings/<rest>
    for p in texts:
        rel = os.path.relpath(p, os.path.join(ROOT, "src"))[:-2]
        top, _, rest = rel.partition(os.sep)
        d = f"asm/{top}/nonmatchings/{rest}" if top.startswith("ov_") and rest else f"asm/nonmatchings/{rel}"
        if os.path.isdir(os.path.join(ROOT, d)):
            dir_src.setdefault(d, p)
    return texts, pending, dir_src


def module_of(src):
    return os.path.relpath(src, os.path.join(ROOT, "src")).split(os.sep)[0]


def defines(text, name):
    return re.search(r"^[A-Za-z_][^;\n(]*\b" + re.escape(name) + r"\s*\([^;]*?\)\s*\{", text, re.M)


def ref_of(name, src, texts):
    """NAME or NAME@MODULE (when another source file also has NAME as asm or C)."""
    others = [p for p, t in texts.items() if p != src and (re.search(r"\b" + name + r"\)", t) and
              INC.search(t) and any(n == name for _, n in INC.findall(t)) or defines(t, name))]
    return f"{name}@{module_of(src)}" if others else name


def donor_c(text, name):
    """NAME's definition with the declarations directly above it (back to the previous
    INCLUDE_ASM / closing brace / blank line), like llm_iterate.c_definition."""
    m = defines(text, name)
    if not m:
        return None
    start = m.start()
    depth, i = 0, text.index("{", m.start())
    while i < len(text):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                break
        i += 1
    lines = text[:start].splitlines()
    k = len(lines)
    while k > 0 and lines[k - 1].strip() and not lines[k - 1].startswith(("INCLUDE_ASM", "INCLUDE_RODATA", "}")):
        k -= 1
    # a comment above the function hides the declarations from it (blank line between):
    # take the declaration block above too, back to the previous function/INCLUDE_ASM/#include
    if k < len(lines) and lines[k].lstrip().startswith("/*"):
        j = k
        while j > 0 and not lines[j - 1].startswith(("INCLUDE_ASM", "INCLUDE_RODATA", "}", "#")):
            j -= 1
        decl = [l for l in lines[j:k] if l.strip() and "=" not in l and l.rstrip().endswith(";")]
        lines = lines[:j] + decl + lines[k:]
        k = j
    head = "\n".join(lines[k:])
    return (head + "\n" if head else "") + text[start:i + 1]


ALIAS = re.compile(r"\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)?(?:\([^;{]*\)\s*)?asm\(\s*\"(\w+)\"\s*\)")


def rename(code, mapping):
    if not mapping:
        return code
    pat = re.compile(r"\b(" + "|".join(sorted(map(re.escape, mapping), key=len, reverse=True)) + r")\b")
    code = pat.sub(lambda m: mapping[m.group(1)], code)
    # a C alias (`void f_x(void) asm("func_...")`) now names another symbol: give the alias a name
    # of its own, so two twins in one file can't declare one alias name for two symbols
    renamed = set(mapping.values())
    aliases = {m.group(1): f"{m.group(1)}_{m.group(2)[-6:]}" for m in ALIAS.finditer(code)
               if m.group(2) in renamed and m.group(1) != m.group(2)}
    if aliases:
        pat = re.compile(r"\b(" + "|".join(map(re.escape, aliases)) + r")\b")
        code = pat.sub(lambda m: aliases[m.group(1)], code)
    return code


def main():
    ap = argparse.ArgumentParser(usage=__doc__.split("\n")[0])
    ap.add_argument("funcs", nargs="*")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--lock", action="store_true")
    a = ap.parse_args()
    os.makedirs(OUT, exist_ok=True)
    fh = open(os.path.join(OUT, "log.txt"), "a")
    texts, pending, dir_src = load_src()

    groups = defaultdict(list)               # signature -> [(asmdir, name, syms)]
    for path in glob.glob(f"{ROOT}/asm/**/nonmatchings/**/*.s", recursive=True):
        d = os.path.relpath(os.path.dirname(path), ROOT)
        s = signature(path)
        if s:
            groups[s[0]].append((d, os.path.basename(path)[:-2], s[1]))

    want = {f.partition("@")[0] for f in a.funcs}
    jobs = []                                # (target ref, target syms, [donor (src, name, syms)])
    for members in groups.values():
        done = [(d, n, s) for d, n, s in members if (d, n) not in pending]
        todo = [(d, n, s) for d, n, s in members if (d, n) in pending]
        if not done or not todo:
            continue
        donors = []
        for d, n, s in done:
            src = dir_src.get(d) or next((p for p, t in texts.items() if defines(t, n)), None)
            if src and defines(texts[src], n):
                donors.append((src, n, s))
        if not donors:
            continue
        for d, n, s in todo:
            if want and n not in want:
                continue
            jobs.append((ref_of(n, dir_src[d], texts), n, s, donors))

    log(f"twins: {len(jobs)} unmatched function(s) with a matched twin", fh)
    if a.list:
        for ref, n, s, donors in sorted(jobs):
            print(f"{ref}: " + ", ".join(f"{dn} ({os.path.relpath(src, ROOT)})" for src, dn, _ in donors))
        return

    tried, blocks = [], {}
    for ref, n, s, donors in sorted(jobs):
        variants = []
        for src, dn, ds in donors:
            mapping, ok = {dn: n}, True
            for x, y in zip(ds, s):
                if mapping.setdefault(x, y) != y:
                    ok = False
                    break
            if not ok or len(ds) != len(s):
                continue
            code = donor_c(texts[src], dn)
            if code:
                variants.append((dn, rename(code, {k: v for k, v in mapping.items() if k != v})))
        if variants:
            blocks[ref] = variants
            for dn, code in variants:
                tried.append(f"// @@{ref}\n/* twin of {dn} */\n{code}\n")
        else:
            log(f"{ref}: twins found, but their symbols don't line up one to one; skipped", fh)
    if not tried:
        log("twins: nothing to try", fh)
        return
    tried_p = os.path.join(OUT, "tried.c")
    with open(tried_p, "w") as f:
        f.write("\n".join(tried))
    log(f"twins: trying {sum(map(len, blocks.values()))} candidate(s) for {len(blocks)} function(s) (trycc)", fh)
    r = subprocess.run([PY, os.path.join(HERE, "trycc.py"), tried_p], cwd=ROOT, capture_output=True, text=True)
    out = r.stdout + r.stderr
    ok = set()
    for line in out.splitlines():
        if line.strip().startswith("OK:"):
            ok |= set(line.split(":", 1)[1].split())
    # which variant matched: trycc tries variant 0 of every block first, then 1, ... (rounds)
    matched = []
    for ref in sorted(blocks):
        if ref in ok or ref.partition("@")[0] in ok:
            matched.append(ref)
    for ref in sorted(blocks):
        log(f"{ref}: {'MATCH' if ref in matched else 'no match'} (from {', '.join(dn for dn, _ in blocks[ref])})", fh)
    log(f"twins: {len(matched)} of {len(blocks)} matched (trycc)", fh)
    if not matched:
        return
    # keep the matching variant of each: rerun per function to find which variant it was
    keep = []
    for ref in matched:
        for dn, code in blocks[ref]:
            p = os.path.join(OUT, ".one.c")
            with open(p, "w") as f:
                f.write(f"// @@{ref}\n{code}\n")
            rr = subprocess.run([PY, os.path.join(HERE, "trycc.py"), p], cwd=ROOT, capture_output=True, text=True)
            if re.search(r"1/1 match", rr.stdout):
                keep.append(f"// @@{ref}\n/* twin of {dn} */\n{code}\n")
                break
    matched_p = os.path.join(OUT, "matched.c")
    with open(matched_p, "w") as f:
        f.write("\n".join(keep))
    log(f"twins: matching candidates in {os.path.relpath(matched_p, ROOT)}", fh)
    if a.lock:
        log("twins: locking with a full build (fullbuild.sh)...", fh)
        r = subprocess.run(["bash", os.path.join(HERE, "fullbuild.sh"), matched_p], cwd=ROOT,
                           capture_output=True, text=True)
        log(r.stdout.strip().splitlines()[-1] if r.stdout.strip() else "fullbuild: no output", fh)
        if "FULLBUILD MATCH" not in r.stdout and len(keep) > 1:
            log("twins: the full build failed with all of them; locking one at a time", fh)
            for blk in keep:
                p = os.path.join(OUT, ".one.c")
                with open(p, "w") as f:
                    f.write(blk)
                rr = subprocess.run(["bash", os.path.join(HERE, "fullbuild.sh"), p], cwd=ROOT,
                                    capture_output=True, text=True)
                ref = blk.split("\n", 1)[0][5:]
                log(f"{ref}: {'locked' if 'FULLBUILD MATCH' in rr.stdout else 'full build failed, left as asm'}", fh)


if __name__ == "__main__":
    main()
