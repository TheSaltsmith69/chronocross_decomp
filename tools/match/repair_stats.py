#!/usr/bin/env python3
"""repair_stats.py -- which decomp-repair rewrite families have paid off here.

Reads permuter/repair.log (one "repair pass done" line per pass, written by repair.py) and
counts, per rewrite family: the passes where it was part of the chain that improved a function,
the points those passes gained, and the matches it took part in. A chain's gain is credited to
every family in it. Only the latest pass per starting score of a function is counted, so
re-running a function doesn't double its numbers.

control_gui.py shows this in the Repair card (stats()); run it here for a table.
"""
import os, re

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
LOG = os.path.join(ROOT, "permuter", "repair.log")
DONE = re.compile(r"^\S+ \S+ (\S+): repair pass done: base (\d+), best (\d+) via (.+?), (improved|no improvement)"
                  r" \((\d+) compiles")


def passes():
    seen = {}
    try:
        lines = open(LOG, errors="replace").read().splitlines()
    except OSError:
        return []
    for l in lines:
        m = DONE.match(l)
        if m:
            func, base, best, chain, verdict, compiles = m.groups()
            seen[(func, int(base))] = {"func": func, "base": int(base), "best": int(best),
                                       "chain": chain.split(" -> "), "improved": verdict == "improved",
                                       "compiles": int(compiles)}
    return list(seen.values())


def stats():
    ps = passes()
    fam = {}
    for p in ps:
        if not p["improved"]:
            continue
        for f in dict.fromkeys(p["chain"]):
            s = fam.setdefault(f, {"family": f, "improved": 0, "points": 0, "matches": 0, "funcs": []})
            s["improved"] += 1
            s["points"] += p["base"] - p["best"]
            s["matches"] += p["best"] == 0
            s["funcs"].append(p["func"])
    rows = sorted(fam.values(), key=lambda s: (-s["matches"], -s["improved"], -s["points"]))
    return {"passes": len(ps), "improved": sum(p["improved"] for p in ps),
            "matches": sum(p["improved"] and p["best"] == 0 for p in ps),
            "compiles": sum(p["compiles"] for p in ps), "families": rows}


if __name__ == "__main__":
    s = stats()
    print(f"{s['passes']} passes, {s['improved']} improved, {s['matches']} reached 0, {s['compiles']} compiles")
    print(f"{'family':34} {'improved':>8} {'points':>8} {'matches':>8}")
    for r in s["families"]:
        print(f"{r['family']:34} {r['improved']:8} {r['points']:8} {r['matches']:8}")
