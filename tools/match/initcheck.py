#!/usr/bin/env python3
"""initcheck.py [FUNC...] -- C that reads a local before it is set.

The permuter's random rewrites (and sometimes the LLM) can leave a local that is read before
anything is stored in it. Such C can score well, because the register it happens to land in
already holds the right value, but it is wrong code: lock it and the function is broken.

This uses decomp-repair's initialization check (decomprepair.permuter_initialization; it only
judges plain integer/pointer locals and says nothing when it can't follow the control flow).

    initcheck.py                every unmatched permuter job: its best output and the LLM's best.c
    initcheck.py FUNC ...       only these

control_gui.py calls check() for the code views of the function window.
"""
import glob, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
NONM = os.path.join(ROOT, "permuter", "nonmatchings")
_cache = {}


def unset_reads(text, func):
    """Locals of FUNC in TEXT that are read before they are set ([] when none, or when the
    check isn't installed or can't read the code)."""
    key = (hash(text), func)
    if key in _cache:
        return _cache[key]
    try:
        from decomprepair.permuter_initialization import _initialization_verdicts
        r = sorted(v for v, bad in _initialization_verdicts(text, func.partition("@")[0], "").items() if bad is True)
    except Exception:
        r = []
    if len(_cache) > 2000:
        _cache.clear()
    _cache[key] = r
    return r


def check(func, path):
    try:
        with open(path, errors="replace") as f:
            return unset_reads(f.read(), func)
    except OSError:
        return []


def best_output(d):
    outs = [(int(m.group(1)), int(m.group(2)), o) for o in glob.glob(os.path.join(d, "output-*", "source.c"))
            for m in [re.search(r"output-(\d+)-(\d+)", o)] if m]
    return min(outs)[2] if outs else None


def main(funcs):
    dirs = [os.path.join(NONM, f) for f in funcs] if funcs else \
        sorted(d for d in glob.glob(os.path.join(NONM, "*")) if not d.endswith(".matched"))
    bad = 0
    for d in dirs:
        func = os.path.basename(d)
        for label, p in (("permuter best", best_output(d)),
                         ("LLM best.c", os.path.join(ROOT, "permuter", "llm", func, "best.c"))):
            if p and os.path.exists(p):
                v = check(func, p)
                if v:
                    bad += 1
                    print(f"{func}: {label} ({os.path.relpath(p, ROOT)}) reads {', '.join(v)} before setting it")
    print(f"{bad} file(s) read a local before it is set")


if __name__ == "__main__":
    main(sys.argv[1:])
