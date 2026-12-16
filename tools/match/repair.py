#!/usr/bin/env python3
"""repair.py FUNC_OR_DIR... | --all [options] -- targeted rewrites for near misses.

Each target is a permuter job: FUNC (or FUNC@MODULE) for permuter/nonmatchings/FUNC, or the folder
itself. --all takes every job not marked .matched. They run one after another.

Runs decomp-repair (tools/setup_tools.sh installs it; github.com/RetroReversing/decomp-repair)
over a permuter job's C. Where the permuter makes thousands of random changes, decomp-repair
proposes a few hundred deliberate ones, each aimed at something old compilers are sensitive to:
declaration order, a hoisted temporary, which register carries an argument, operand order, a
dummy wide local that breaks a register-allocation tie, and so on. It only proposes; every
proposal is compiled with the job's own compile.sh and scored with decomp-permuter's scorer,
exactly as the permuter scores, so the numbers are comparable.

Search: a small beam. Round 1 proposes from the job's base.c, or from its best output when that
scores better (permute_all.sh normally has base.c there already). Each later round proposes from the best few results of the
round before (--beam, default 3), including equal-score siblings, so it can walk across a
plateau. It stops at a match, after --rounds rounds (default 4), after --minutes (default 5), or
when a round finds nothing new at or below the best score.

A function that is already C in src/ (no INCLUDE_ASM left) is skipped: its permuter job is a
leftover from before it was matched. The time limit is checked between steps, so a single
decomp-repair proposal step on a very large function (about a minute) can run past it.

Proposals that read a local before it is set (decomp-repair's initialization check) are
dropped, so this never "improves" by producing undefined C.

Results go where the permuter puts its own: DIR/output-SCORE-N/ (source.c, score.txt, diff.txt)
plus repair.txt naming the chain of rewrite families that led there. So permute_all.sh starts
its next visit from a repair result, and llm_iterate.py --permuted picks it up too. Only
results that beat the best score so far are written.

DIR/repair.from records which base.c a pass has already run on (its hash), so a second call on
the same base does nothing (--force runs it anyway). One line per pass goes to
permuter/repair.log and stdout.

Options:
    --minutes M   time limit (default 5)          --rounds R   beam rounds (default 4)
    --beam B      parents per round (default 3)   -j N         parallel compiles (default 8)
    --force       run even if this base.c was already done
    --dry-run     propose and score, but write nothing
PERM_EXTRA (env) is read for --stack-diffs and --algorithm, so scores match the permuter run.
"""
import argparse
import hashlib
import os
import re
import shlex
import sys
import time
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
PERMUTER = os.path.join(ROOT, "tools", "decomp-permuter")
sys.path.insert(0, PERMUTER)

from src.compiler import Compiler          # noqa: E402  (decomp-permuter)
from src.preprocess import preprocess      # noqa: E402
from src.scorer import Scorer              # noqa: E402

INF = 10 ** 9


def read(p, default=""):
    try:
        with open(p, errors="replace") as f:
            return f.read()
    except OSError:
        return default


def log(msg):
    print(msg, flush=True)
    with open(os.path.join(ROOT, "permuter", "repair.log"), "a") as f:
        f.write(time.strftime("%Y-%m-%d %H:%M ") + msg + "\n")


def cc1_flags(compile_sh):
    """The cc1 flags of the job's compile.sh (some repair families read -O level, -G, ...)."""
    m = re.search(r"/cc1 (.*?)\|", read(compile_sh))
    return m.group(1).strip() if m else ""


def still_asm(tag):
    """Whether FUNC (or FUNC@MODULE) is still INCLUDE_ASM somewhere under src/ (src/MODULE/).
    A job left over from before the function was matched would otherwise 'match' again."""
    name, _, module = tag.partition("@")
    pat = re.compile(r"INCLUDE_ASM\([^)]*,\s*" + re.escape(name) + r"\s*\)")
    top = os.path.join(ROOT, "src", module) if module else os.path.join(ROOT, "src")
    for dirpath, _, files in os.walk(top):
        for n in files:
            if n.endswith(".c") and pat.search(read(os.path.join(dirpath, n))):
                return True
    return False


def best_output_score(d):
    s = [int(m.group(1)) for n in os.listdir(d) for m in [re.fullmatch(r"output-(\d+)-\d+", n)] if m]
    return min(s) if s else None


def write_output(d, score, source, diff, chain):
    ctr = 0
    while True:
        ctr += 1
        out = os.path.join(d, f"output-{score}-{ctr}")
        try:
            os.mkdir(out)
            break
        except FileExistsError:
            pass
    for name, text in (("source.c", source), ("score.txt", f"{score}\n"), ("diff.txt", diff + "\n"),
                       ("repair.txt", "decomp-repair: " + " -> ".join(chain) + "\n")):
        with open(os.path.join(out, name), "w") as f:
            f.write(text)
    return out


def unified_diff(a, b):
    import difflib
    return "\n".join(difflib.unified_diff([l.strip() for l in a.split("\n")], [l.strip() for l in b.split("\n")],
                                          fromfile="before", tofile="after", lineterm=""))


class Judge:
    """Compile + score the permuter's way, with a cache keyed on the source text."""

    def __init__(self, d, perm_extra):
        extra = shlex.split(perm_extra or "")
        algo = "difflib"
        if "--algorithm" in extra:
            algo = extra[extra.index("--algorithm") + 1]
        for a in extra:
            if a.startswith("--algorithm="):
                algo = a.split("=", 1)[1]
        self.compiler = Compiler(os.path.join(d, "compile.sh"), show_errors=False, debug_mode=False)
        self.scorer = Scorer(os.path.join(d, "target.o"), stack_differences="--stack-diffs" in extra,
                             algorithm=algo, debug_mode=False,
                             ign_branch_targets="--no-ignore-branch-targets" not in extra,
                             objdump_command=None)
        self.cache = {}
        self.compiles = 0

    def score(self, source):
        key = hashlib.sha1(source.encode()).hexdigest()
        if key in self.cache:
            return self.cache[key]
        self.compiles += 1
        o = self.compiler.compile(source)
        if not o:
            s = INF
        else:
            try:
                s = self.scorer.score(o)[0]
            finally:
                try:
                    os.remove(o)
                except OSError:
                    pass
        self.cache[key] = s
        return s


def proposals(source, func, asm, flags, timeout=None):
    """proposals_now() in a forked child, killed after `timeout` seconds.

    decomp-repair is pure Python with no time limit of its own, and some of its regexes
    backtrack catastrophically on big functions (search_exit_loop_repairs._break_search ran
    for 4+ hours on func_801C7204), so the --minutes budget has to be enforced from outside."""
    if timeout is None:
        return proposals_now(source, func, asm, flags)
    import multiprocessing as mp
    ctx = mp.get_context("fork")
    rd, wr = ctx.Pipe(duplex=False)

    def child():
        try:
            wr.send(("ok", proposals_now(source, func, asm, flags)))
        except BaseException as e:
            wr.send(("err", f"{type(e).__name__}: {e}"))

    proc = ctx.Process(target=child, daemon=True)
    proc.start()
    wr.close()
    try:
        if not rd.poll(max(timeout, 1)):
            raise TimeoutError(f"decomp-repair took over {max(timeout, 1):.0f}s, stopped")
        kind, val = rd.recv()
    except EOFError:
        raise RuntimeError(f"decomp-repair died (exit code {proc.exitcode})")
    finally:
        if proc.is_alive():
            proc.kill()
        proc.join()
        rd.close()
    if kind == "err":
        raise RuntimeError(val)
    return val


def proposals_now(source, func, asm, flags):
    """[(family, source)] from decomp-repair, minus those that read a local before it is set."""
    from decomprepair.propose import propose
    try:
        from decomprepair.permuter_initialization import unsafe_temporary
    except ImportError:
        unsafe_temporary = None
    report = propose(source, func, arch="mips", asm=asm, flags=flags)
    out = []
    for p in report.proposals:
        if unsafe_temporary is not None:
            try:
                if unsafe_temporary(source, p.source, func):
                    continue
            except Exception:
                pass                    # the check couldn't read it: keep it, the judge decides
        out.append((p.family, p.source))
    return out


def run_one(d, a):
    func = read(os.path.join(d, "settings.toml"))
    m = re.search(r'func_name\s*=\s*"([^"]+)"', func)
    func = m.group(1) if m else os.path.basename(d).split("@")[0]
    tag = os.path.basename(d)
    if not still_asm(tag):
        print(f"{tag}: already C in src/ (no INCLUDE_ASM), skipped")
        return
    try:
        import decomprepair  # noqa: F401
    except ImportError:
        sys.exit("repair.py: decomp-repair is not installed (bash tools/setup_tools.sh)")

    base_p = os.path.join(d, "base.c")
    start_p = base_p                # or the best output, when base.c hasn't moved on to it yet
    prior = best_output_score(d)
    if prior is not None:
        try:
            from_score = int(read(os.path.join(d, "base.from")).strip())
        except ValueError:
            from_score = None
        if from_score is None or prior < from_score:
            outs = sorted((int(m.group(2)), n) for n in os.listdir(d)
                          for m in [re.fullmatch(r"output-(\d+)-(\d+)", n)] if m and int(m.group(1)) == prior)
            if outs and os.path.exists(os.path.join(d, outs[0][1], "source.c")):
                start_p = os.path.join(d, outs[0][1], "source.c")
    base_raw = read(start_p)
    # an un-minimized base.c (import.py's parser failed; see permute.py) still holds every
    # function of its source file, and its scores mean nothing: never "repair" those
    bodies = len(re.findall(r'^[A-Za-z_][^;{}()]*\b\w+\s*\([^;{}]*\)\s*\{', base_raw, re.M))
    if bodies > 1:
        log(f"{tag}: repair: base.c was not minimized ({bodies} function bodies), skipped; re-import the job")
        return
    stamp = hashlib.sha1(base_raw.encode()).hexdigest()
    mark = os.path.join(d, "repair.from")
    if not a.force and read(mark).strip() == stamp:
        print(f"{tag}: repair pass already ran on this base.c, skipped")
        return
    start_t = time.time()
    deadline = start_t + a.minutes * 60
    judge = Judge(d, os.environ.get("PERM_EXTRA", ""))
    base = preprocess(start_p)                      # what the permuter compiles
    asm, flags = read(os.path.join(d, "target.s")), cc1_flags(os.path.join(d, "compile.sh"))

    base_score = judge.score(base)
    if base_score >= INF:
        log(f"{tag}: repair: base.c does not compile, skipped")
        return
    # base.c is still the original draft: record its score for the panel's base -> best
    # (permute_all.sh otherwise takes it from the permuter's log, which a new job doesn't have yet)
    if not a.dry_run and start_p == base_p and not os.path.exists(os.path.join(d, "base.orig.c")) \
            and not os.path.exists(os.path.join(d, "base.score")):
        with open(os.path.join(d, "base.score"), "w") as f:
            f.write(f"{base_score}\n")
    prior = best_output_score(d)
    best = min(base_score, prior if prior is not None else INF)   # what must be beaten to write
    log(f"{tag}: repair pass from base score {base_score} (best so far {best})")

    frontier = [(base_score, base, [])]
    seen = {hashlib.sha1(base.encode()).hexdigest()}
    found = None                                     # (score, source, chain) best this pass
    rounds = 0
    with ThreadPoolExecutor(max_workers=a.j) as pool:
        for rounds in range(1, a.rounds + 1):
            if time.time() > deadline:
                break
            children = []
            for _, src, chain in frontier:
                if time.time() > deadline:          # proposing for a big function can take a while
                    break
                try:
                    props = proposals(src, func, asm, flags, timeout=deadline - time.time())
                except Exception as e:
                    log(f"{tag}: repair: decomp-repair failed ({type(e).__name__}: {e})")
                    continue
                for fam, s in props:
                    h = hashlib.sha1(s.encode()).hexdigest()
                    if h not in seen:
                        seen.add(h)
                        children.append((fam, s, chain))
            if not children:
                break
            scored = []
            futs = [(c, pool.submit(judge.score, c[1])) for c in children]
            for (fam, s, chain), f in futs:
                left = deadline - time.time()
                if left <= 0:
                    for _, g in futs:               # drop every compile that hasn't started
                        g.cancel()
                    break
                try:
                    sc = f.result(timeout=left)
                except Exception:
                    continue
                if sc < INF:
                    scored.append((sc, s, chain + [fam]))
            if not scored:
                break
            scored.sort(key=lambda t: t[0])
            top = scored[0]
            if found is None or top[0] < found[0]:
                found = top
                if top[0] < best and not a.dry_run:
                    out = write_output(d, top[0], top[1], unified_diff(base, top[1]), top[2])
                    log(f"{tag}: repair: score {top[0]} ({' -> '.join(top[2])}), {os.path.basename(out)}")
                    best = top[0]
            if top[0] == 0:
                break
            # next parents: the best few at or below the frontier's best (plateau walking)
            floor = min(f[0] for f in frontier)
            frontier = [t for t in scored if t[0] <= floor][:a.beam]
            if not frontier:
                break

    if not a.dry_run:
        with open(mark, "w") as f:
            f.write(stamp + "\n")
    mins = (time.time() - start_t) / 60
    res = f"best {found[0]} via {' -> '.join(found[2])}" if found else "nothing compiled"
    improved = found is not None and found[0] < base_score
    log(f"{tag}: repair pass done: base {base_score}, {res}, {'improved' if improved else 'no improvement'}"
        f" ({judge.compiles} compiles, {rounds} rounds, {mins:.1f}m)")


def targets(names, everything):
    """Permuter job folders for NAMES (a folder path, FUNC or FUNC@MODULE) or, with EVERYTHING,
    every job not marked .matched. Names with no job folder are reported and left out."""
    nonm = os.path.join(ROOT, "permuter", "nonmatchings")
    if everything:
        return sorted(os.path.join(nonm, n) for n in os.listdir(nonm)
                      if not n.endswith(".matched") and os.path.isdir(os.path.join(nonm, n)))
    out = []
    for n in names:
        d = n if os.path.isdir(n) else os.path.join(nonm, n)
        if os.path.isdir(d):
            out.append(os.path.abspath(d))
        elif os.path.isdir(d + ".matched"):
            print(f"{n}: already matched, skipped")
        else:
            print(f"{n}: no permuter job yet (draft it with m2c or run the permuter first), skipped")
    return out


def main():
    ap = argparse.ArgumentParser(usage=__doc__.split("\n")[0])
    ap.add_argument("dirs", nargs="*", metavar="FUNC_OR_DIR")
    ap.add_argument("--all", action="store_true", help="every permuter job not marked .matched")
    ap.add_argument("--minutes", type=float, default=5)
    ap.add_argument("--rounds", type=int, default=4)
    ap.add_argument("--beam", type=int, default=3)
    ap.add_argument("-j", type=int, default=8)
    ap.add_argument("--force", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args()
    ds = targets(a.dirs, a.all)
    for i, d in enumerate(ds, 1):
        if len(ds) > 1:
            print(f"[{i}/{len(ds)}] {os.path.basename(d)}", flush=True)
        run_one(d, a)


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        sys.exit(130)
