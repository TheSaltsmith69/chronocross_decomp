#!/usr/bin/env python3
"""lockready.py [--dry-run] [FUNC...] -- lock every "Ready to lock" result in one step.

Ready (as the control panel marks it): still INCLUDE_ASM, not in special.txt, and a permuter output
scoring 0 or an LLM-loop MATCH. Results that arrive after a bulk lock otherwise sit there: a
permuter output only compiles in its source file after permcand.py, and nothing ran that. Per
function:

  1. the block: permcand.py's (best permuter output, else the LLM loop's best.c)
  2. trycc.py on it alone; held back if it doesn't match, reads a local before setting it
     (initcheck.py), or has M2C/saved_reg/asm/static-array leftovers (fake debug-string arrays
     etc. need a hand look)
  3. one full build with all the good ones (fullbuild.sh, reverted on mismatch); if that fails,
     each on its own, so one bad block doesn't keep the rest out

A locked permuter job is renamed FUNC.matched (permute_all.sh then skips it). Afterwards the new
matches are donors: twins.py --lock and neartwins.py run, and near-twin matches are locked the same
way (--no-twins skips that).
Log: permuter/lockready.log. --dry-run stops after step 2.
"""
import argparse, glob, os, re, subprocess, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import funcref, permcand

ROOT = funcref.ROOT
PY = os.path.join(ROOT, ".venv", "bin", "python3")
NONM = os.path.join(ROOT, "permuter", "nonmatchings")
SUS = [r"\bM2C", r"saved_reg", r"\basm\s*\(\s*\"[^\"]*\$", r"__asm__", r"static\s+(const\s+)?(u?s?8|char|s16|u16)\s+\w+\s*\[",
       r"INCLUDE_ASM"]
LOG = os.path.join(ROOT, "permuter", "lockready.log")


def log(msg):
    line = f"{time.strftime('%Y-%m-%d %H:%M')} {msg}"
    print(line, flush=True)
    with open(LOG, "a") as f:
        f.write(line + "\n")


def ready_refs(texts):
    out = {}
    for d in glob.glob(os.path.join(NONM, "*")):
        ref = os.path.basename(d)
        if ref.endswith(".matched") or not glob.glob(os.path.join(d, "output-0-*")):
            continue
        out[ref] = "perm"
    for l in open(os.path.join(ROOT, "permuter", "llm", "summary.txt"), errors="replace") if os.path.exists(
            os.path.join(ROOT, "permuter", "llm", "summary.txt")) else []:
        m = re.match(r"\S+ \S+ ([A-Za-z_]\w*(?:@\w+)?): MATCH", l)
        if m:
            out.setdefault(m.group(1), "llm")
    special = funcref.special()
    keep = {}
    for ref, kind in out.items():
        name, mod = funcref.split(ref)
        srcs = funcref.sources(name, texts)
        if mod:
            srcs = [s for s in srcs if funcref.module_of_src(s) == mod]
        if srcs and ref not in special and not (ref == name and name in special):
            keep[ref] = kind
    return keep


def trycc_one(block, tag):
    p = os.path.join(ROOT, "permuter", f".lockready_{tag}.c")
    open(p, "w").write(block)
    r = subprocess.run([PY, os.path.join(HERE, "trycc.py"), p], cwd=ROOT, capture_output=True, text=True)
    return bool(re.search(r"\b1/1 match", r.stdout + r.stderr))


def unset_reads(block, name):
    try:
        import initcheck
        return initcheck.unset_reads(block, name)
    except Exception:
        return []


def fullbuild(blocks, tag):
    p = os.path.join(ROOT, "permuter", f".lockready_{tag}.c")
    open(p, "w").write("".join(blocks))
    r = subprocess.run(["bash", os.path.join(HERE, "fullbuild.sh"), p], cwd=ROOT, capture_output=True, text=True)
    return "FULLBUILD MATCH" in r.stdout


def main():
    ap = argparse.ArgumentParser(usage=__doc__.split("\n")[0])
    ap.add_argument("funcs", nargs="*")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--no-twins", action="store_true", help="don't run twins.py/neartwins.py afterwards")
    a = ap.parse_args()
    texts = {p: open(p).read() for p in sorted(glob.glob(f"{ROOT}/src/**/*.c", recursive=True))}
    ready = ready_refs(texts)
    if a.funcs:
        ready = {r: k for r, k in ready.items() if r in a.funcs or funcref.split(r)[0] in a.funcs}
    log(f"lockready: {len(ready)} ready ({sum(k == 'perm' for k in ready.values())} permuter, "
        f"{sum(k == 'llm' for k in ready.values())} LLM)")
    good = []                                   # (ref, block)
    for k, (ref, kind) in enumerate(sorted(ready.items())):
        try:
            block, path = permcand.block_for(ref, llm=(kind == "llm"), k=k)
        except (ValueError, SystemExit) as e:
            log(f"{ref}: no block ({e})")
            continue
        name = funcref.split(ref)[0]
        flags = [s for s in SUS if re.search(s, block)]
        unset = unset_reads(block, name)
        if flags or unset:
            log(f"{ref}: held for a hand look ({', '.join(flags + [f'reads {u} unset' for u in unset])})")
            continue
        if not trycc_one(block, "one"):
            log(f"{ref}: doesn't match in its source file (trycc), held")
            continue
        log(f"{ref}: ok ({kind}, {os.path.relpath(path, ROOT)})")
        good.append((ref, block if block.endswith("\n") else block + "\n"))
    if a.dry_run or not good:
        log(f"lockready: {len(good)} would be locked" if a.dry_run else "lockready: nothing to lock")
        return
    locked = []
    if fullbuild([b for _, b in good], "all"):
        locked = [r for r, _ in good]
    else:
        log("lockready: the full build with all of them failed; one at a time")
        for ref, b in good:
            if fullbuild([b], "one"):
                locked.append(ref)
            else:
                log(f"{ref}: full build failed (trycc can't see swapped globals or data), left as asm")
    for ref in locked:
        d = os.path.join(NONM, ref)
        if os.path.isdir(d) and not os.path.exists(d + ".matched"):
            os.rename(d, d + ".matched")
    log(f"lockready: locked {len(locked)} of {len(good)}: {' '.join(locked)}")
    if locked and not a.no_twins:
        spread()


def spread():
    """New matches are new donors: run twins.py (exact copies, locks its own) and neartwins.py
    (same shape, other constants), and lock the near-twin matches too."""
    log("lockready: looking for twins of the new matches (twins.py --lock)")
    r = subprocess.run([PY, os.path.join(HERE, "twins.py"), "--lock"], cwd=ROOT, capture_output=True, text=True)
    for l in (r.stdout + r.stderr).splitlines():
        if re.search(r"matched|locked|failed", l):
            log("  " + l.strip())
    log("lockready: near-twins (neartwins.py)")
    r = subprocess.run([PY, os.path.join(HERE, "neartwins.py")], cwd=ROOT, capture_output=True, text=True)
    near = os.path.join(ROOT, "permuter", "twins", "near_matched.c")
    blocks = [b for b in re.split(r"(?m)^(?=// @@)", open(near).read()) if b.startswith("// @@")] \
        if os.path.exists(near) and "matched (trycc)" in r.stdout else []
    if not blocks:
        log("lockready: no near-twin matches")
        return
    import permcand
    blocks = [permcand.alias(b, 900 + k) for k, b in enumerate(blocks)]
    if fullbuild(blocks, "near"):
        log(f"lockready: locked {len(blocks)} near-twin(s): " + " ".join(b.split(chr(10), 1)[0][5:] for b in blocks))
        return
    for b in blocks:
        ref = b.split("\n", 1)[0][5:]
        log(f"{ref}: near-twin {'locked' if fullbuild([b], 'one') else 'failed the full build, left as asm'}")


if __name__ == "__main__":
    main()
