#!/usr/bin/env python3
"""permcand.py REF... [-o OUT.c] [--llm] [--all-best] -- permuter output -> lockable candidate block.

A permuter job's output-*/source.c is a standalone file: it carries its own basic typedefs
(`typedef unsigned char u8;`), its own copies of struct typedefs and its own externs and
prototypes. Dropped into the function's real source file it fails to compile (duplicate
typedefs, struct layouts that differ from the headers, conflicting prototypes), so trycc
reports COMPILE FAILED even for a score-0 match. This writes a block that compiles there:

  - basic-type typedefs (u8, s16, ...) are dropped
  - a typedef whose name the source file or its headers already use is renamed NAME_l
  - every extern and prototype gets a block-local asm alias (NAME_bK asm("NAME"))

It takes the job's best output (score order), or the LLM loop's best.c with --llm. Check the
result with trycc.py and lock it with fullbuild.sh as usual.
"""
import argparse, glob, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import funcref, gui_diff

ROOT = funcref.ROOT
BASIC = re.compile(r"typedef\s+((un)?signed\s+)?(char|short|int|long)\s+\w+;$|typedef\s+\w+\s+(u8|s8|u16|s16|u32|s32)\s*;$")


def best_output(ref):
    outs = []
    for o in glob.glob(f"{ROOT}/permuter/nonmatchings/{ref}/output-*"):
        m = re.match(r"output-(\d+)-(\d+)$", os.path.basename(o))
        if m and os.path.exists(o + "/source.c"):
            outs.append((int(m.group(1)), int(m.group(2)), o + "/source.c"))
    return min(outs)[2] if outs else None


def known_text(src):
    """The source file plus the headers it can see (its folder's and include/)."""
    hs = glob.glob(os.path.join(os.path.dirname(src), "*.h")) + glob.glob(f"{ROOT}/include/**/*.h", recursive=True)
    return open(src).read() + "".join(open(h, errors="ignore").read() for h in hs)


def sanitize(code, name, known):
    nd = gui_diff.find_def(code, name)
    if not nd:
        raise ValueError(f"no definition of {name}")
    keep = [st for st in gui_diff.top_statements(code[: nd[0]]) if not BASIC.match(st)]
    text = "\n".join(keep) + "\n" + code[nd[0]:]
    for st in keep:
        n = gui_diff.declared(st)
        if st.startswith("typedef") and n and re.search(r"\b" + re.escape(n) + r"\b", known):
            text = re.sub(r"\b" + re.escape(n) + r"\b", n + "_l", text)
    return text


def alias(block, k=0):
    """Give the block's top-level externs and prototypes block-local asm-alias names."""
    head, _, rest = block.partition("\n")
    fname = head[5:].split("@")[0]
    m = re.search(r"(?m)^[^\n;]*\b" + re.escape(fname) + r"\s*\([^;]*?\)\s*\{", rest)
    if not m:
        return block
    hdr, body = rest[: m.start()], rest[m.start():]
    ren, new = {}, []
    for line in hdr.split("\n"):
        s = line.strip()
        if s.endswith(";") and not s.startswith(("typedef", "struct", "union", "enum", "#")):
            am = re.search(r'\s*asm\("([^"]+)"\)\s*;$', s)
            core = s[: am.start()] + ";" if am else s
            fm = re.match(r"^(?:extern\s+)?[\w\s\*]*?\b(\w+)\s*\((.*)\)\s*;$", core)
            vm = re.match(r"^extern\s+[\w\s\*]*?\b(\w+)\s*((?:\[[^\]]*\])*)\s*;$", core)
            hit = fm if (fm and fm.group(1) != fname and "(*" not in core) else (vm if vm and vm.group(1) != fname else None)
            if hit:
                n = hit.group(1); tgt = am.group(1) if am else n
                ren[n] = f"{n}_b{k}"
                line = re.sub(r"\b" + n + r"\b", ren[n], core[:-1], count=1) + f' asm("{tgt}");'
        new.append(line)
    for n, r in ren.items():
        body = re.sub(r"\b" + re.escape(n) + r"\b", r, body)
    return head + "\n" + "\n".join(new) + body


def block_for(ref, llm=False, k=0):
    name, _ = funcref.split(ref)
    src = funcref.find(ref)
    path = f"{ROOT}/permuter/llm/{ref}/best.c" if llm else best_output(ref)
    if not path or not os.path.exists(path):
        raise ValueError("no LLM best.c" if llm else "no permuter output")
    code = sanitize(open(path).read(), name, known_text(src))
    return alias(f"// @@{ref}\n" + code.strip() + "\n", k), path


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("refs", nargs="+")
    ap.add_argument("-o", "--out", help="write the blocks here (default: stdout)")
    ap.add_argument("--llm", action="store_true", help="use permuter/llm/REF/best.c instead")
    a = ap.parse_args()
    out = []
    for k, ref in enumerate(a.refs):
        try:
            b, path = block_for(ref, a.llm, k)
        except (ValueError, SystemExit) as e:
            print(f"{ref}: skipped: {e}", file=sys.stderr)
            continue
        print(f"{ref}: from {os.path.relpath(path, ROOT)}", file=sys.stderr)
        out.append(b)
    if a.out:
        open(a.out, "w").write("".join(out))
    else:
        sys.stdout.write("".join(out))
