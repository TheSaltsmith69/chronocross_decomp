#!/usr/bin/env python3
"""Fill branch delay slots the way Sony's ASPSX does for gcc 2.7.2 output.

gcc 2.7.2 leaves some jumps to the assembler in reorder mode, e.g.

        sw      $2,0($3)                lw      $31,20($sp)
        jal     func                    lw      $16,16($sp)
                                        addu    $sp,$sp,24
                                        j       $31

ASPSX moves the instruction just before such a jump into its delay slot.
maspsx always pads the slot with a nop instead, so this filter does the
move first, writing the pair as an explicit noreorder block. The
instruction is left where it is when:
  - it is a load, a branch, or a multi-instruction macro (other than `la`);
  - the jump reads the register it writes;
  - the jump is a jal and the instruction uses $31;
  - moving it would leave a load right before a jump that reads the loaded
    register (e.g. `lw $31` followed by `j $31`).
For `la` and stores to a symbol, only the final instruction moves into the
slot. A `move` that the branch reads is propagated into the branch.
Reads stdin, writes stdout.
"""
import re
import sys

JUMP = re.compile(r'^\t(j|jal|jr|beq|bne|beqz|bnez|bgez|bltz|blez|bgtz)\t(\S+)$')
INSN = re.compile(r'^\t([a-z][a-z0-9.]*)\t?(.*)$')
LOADS = {'lw', 'lh', 'lhu', 'lb', 'lbu', 'lwl', 'lwr', 'lwc2', 'ulw', 'ulh', 'ulhu'}
NO_MOVE = LOADS | {'j', 'jal', 'jr', 'jalr', 'b', 'beq', 'bne', 'beqz', 'bnez', 'blez',
                   'bgtz', 'bltz', 'bgez', 'bal', 'div', 'divu', 'mult', 'multu',
                   'mflo', 'mfhi', 'mtlo', 'mthi', 'mfc0', 'mtc0', 'mfc2', 'mtc2',
                   'cfc2', 'ctc2', 'syscall', 'break', 'nop', 'rem', 'remu'}
REG = re.compile(r'\$(\d+|sp|fp|ra)')
# `sw $4,sym` / `sb $4,sym($2)` / `sw $4,sym+8`: stores the assembler expands
SYM_STORE = re.compile(r'^\t(sw|sh|sb)\t(\$\d+),([A-Za-z_.][\w.]*(?:[+-]\d+)?)(?:\((\$\d+)\))?\s*(?:#.*)?$')


def regs(text):
    out = []
    for r in REG.findall(text):
        out.append({'sp': '29', 'fp': '30', 'ra': '31'}.get(r, r))
    return out


def parse(line):
    m = INSN.match(line)
    if not m:
        return None
    op, args = m.group(1), m.group(2).split('#')[0].strip()
    return op, args


def dest_reg(op, args):
    if op in ('sw', 'sh', 'sb', 'swl', 'swr', 'swc2', 'usw', 'ush'):
        return None
    r = regs(args.split(',')[0])
    return r[0] if r else None


def simple_li(args):
    v = args.split(',')[1].strip()
    try:
        n = int(v, 0)
    except ValueError:
        return False
    return -0x8000 <= n <= 0xFFFF or (n & 0xFFFF) == 0


# `lbu $3,sym($2)`: ASPSX builds the address in the destination register
# (lui $3 / addu $3,$3,$2 / lbu $3,%lo(sym)($3)); maspsx would use $at.
SYM_LOAD = re.compile(r'^\t(lw|lh|lhu|lb|lbu)\t(\$\d+),([A-Za-z_.][\w.]*(?:[+-]\d+)?)\((\$\d+)\)\s*(?:#.*)?$')


def expand_sym_loads(lines):
    res = []
    for line in lines:
        m = SYM_LOAD.match(line)
        if m and m.group(2) != m.group(4) and m.group(2) != '$0':
            op, rd, sym, rb = m.groups()
            res += ['\tlui\t%s,%%hi(%s)' % (rd, sym),
                    '\taddu\t%s,%s,%s' % (rd, rd, rb),
                    '\t%s\t%s,%%lo(%s)(%s)' % (op, rd, sym, rd)]
        else:
            res.append(line)
    return res


# This gcc 2.7.2 build reserves stack space it never uses in some leaf
# functions with loops (`.frame $sp,16 # vars= 16, regs= 0/0`); the
# original compiler did not. Drop such a frame when nothing else in the
# function touches $sp.
FRAME = re.compile(r'^\t\.frame\t\$sp,(\d+),\$31\t\t# vars= (\d+), regs= 0/0, args= 0, extra= 0$')


def drop_unused_frames(lines):
    res = []
    i = 0
    while i < len(lines):
        if lines[i].startswith('\t.ent\t'):
            j = i
            while j < len(lines) and not lines[j].startswith('\t.end\t'):
                j += 1
            body = lines[i:j + 1]
            fr = [k for k, l in enumerate(body) if FRAME.match(l)]
            if fr:
                n = FRAME.match(body[fr[0]]).group(1)
                adj = {'\tsubu\t$sp,$sp,%s' % n, '\taddu\t$sp,$sp,%s' % n}
                others = [l for l in body if '$sp' in l and l not in adj and not l.startswith('\t.frame')]
                if n != '0' and not others:
                    body = [l for l in body if l not in adj]
                    body = [re.sub(r'^\t\.frame\t\$sp,\d+,\$31\t\t# vars= \d+',
                                   '\t.frame\t$sp,0,$31\t\t# vars= 0', l) for l in body]
            res += body
            i = j + 1
        else:
            res.append(lines[i])
            i += 1
    return res


def after_filled_slot(out, k):
    """Is the label out[k] right behind a delay slot that cc1 filled itself?"""
    while k >= 0 and (out[k].strip() == '' or out[k].lstrip().startswith('#') or
                      out[k].strip().endswith(':')):
        k -= 1
    return k >= 0 and out[k].split() == ['.set', 'reorder']


src = sys.stdin.read()
# The SN Systems cc1 (cygnus-2.7.2-970404): for its `lw $31 / addu $sp / j $31`
# epilogues ASPSX still moves the addu into the slot, with a nop for the load.
# With -mmips-as the same cc1 writes for ASPSX itself (no split %hi/%lo) and the
# epilogues are filled as for the plain gcc 2.7.2; its volatile markers are
# directives there, not comments, so drop them.
MIPS_AS = '-mmips-as' in src
CDK = 'cygnus-2.7.2-970404' in src and not MIPS_AS
if MIPS_AS:
    src = re.sub(r'(?m)^\t\.set\t(?:no)?volatile\n', '', src)
lines = expand_sym_loads(drop_unused_frames(src.split('\n')))
out = []
reorder = True
for line in lines:
    s = line.strip()
    if s == '.set\tnoreorder' or s == '.set noreorder':
        reorder = False
    elif s == '.set\treorder' or s == '.set reorder':
        reorder = True
    jm = JUMP.match(line) if reorder else None
    hazard_nop = False
    if jm:
        # the previous real instruction, with nothing but comments in between
        k = len(out) - 1
        while k >= 0 and (out[k].strip() == '' or out[k].lstrip().startswith('#')):
            k -= 1
        prev = parse(out[k]) if k >= 0 else None
        ok = prev is not None and not out[k].strip().endswith(':')
        if ok:
            op, args = prev
            jop, jarg = jm.group(1), jm.group(2)
            jreads = regs(jarg)  # `j $31` / `jr $31`; labels have no registers
            d = dest_reg(op, args)
            if op in NO_MOVE or op.startswith('.'):
                ok = False
            elif op == 'li' and not simple_li(args):
                ok = False
            elif d is not None and d in jreads:
                # ASPSX propagates a copy into the branch: `move $2,$4; bgez $2,L`
                # becomes `bgez $4,L` with the move in the delay slot
                src = regs(args)[1:] if op == 'move' else []
                if src and src[0] != d and (d == '2' or not MIPS_AS):
                    line = re.sub(r'\$%s\b' % d, '$' + src[0], line)
                else:
                    ok = False
            elif jop == 'jal' and '31' in regs(args):
                ok = False
            elif jop == 'jal' and jreads and op in ('sw', 'sh', 'sb'):
                ok = False  # `sw $0,8($2)` / `jal $31,$4`: a store stays before a jalr
            else:
                # the instruction that would end up next to the jump
                w = k - 1
                while w >= 0 and (out[w].strip() == '' or out[w].lstrip().startswith('#') or
                                  out[w].lstrip().startswith('.')):
                    w -= 1  # comments and directives (incl. the end of a noreorder block)
                wp = parse(out[w]) if w >= 0 else None
                if wp is None and w >= 0 and not out[w].strip().endswith(':'):
                    ok = False  # a directive: leave things alone
                elif MIPS_AS and wp is None and jop == 'j' and after_filled_slot(out, w):
                    ok = False  # filled slot / `L1:` / `sh $2,0($3)` / `j L2`: stays
                elif op == 'la' or SYM_STORE.match(out[k]):
                    pass  # the lui of the macro stays between the load and the jump
                elif wp and wp[0] in LOADS and dest_reg(*wp) in jreads:
                    if CDK and jop == 'j' and jreads == ['31']:
                        hazard_nop = True
                    else:
                        ok = False
        if ok:
            op, args = prev
            moved = out[k]
            # `lw $2,x` / `#nop` / `sw $2,y` / jump: the load-delay nop stays
            # when the store moves into the slot
            if (MIPS_AS and op in ('sw', 'sh', 'sb') and k > 0 and out[k - 1].strip() == '#nop'):
                out[k - 1] = '\tnop'
            if hazard_nop:
                out[k] = '\tnop'
                out += ['\t.set\tnoreorder', '\t.set\tnomacro', line, moved,
                        '\t.set\tmacro', '\t.set\treorder']
                hazard_nop = False
                continue
            sm = SYM_STORE.match(out[k])
            if op == 'la':
                r, sym = [a.strip() for a in args.split(',', 1)]
                out[k] = '\tlui\t%s,%%hi(%s)' % (r, sym)
                moved = '\taddiu\t%s,%s,%%lo(%s)' % (r, r, sym)
            elif sm:
                # a store to a symbol is a macro (lui $at [+ addu $at,base]);
                # only the final store goes into the slot
                sop, r, sym, base = sm.groups()
                pre = ['\tlui\t$1,%%hi(%s)' % sym]
                if base:
                    pre.append('\taddu\t$1,$1,%s' % base)
                out[k:k + 1] = pre
                moved = '\t%s\t%s,%%lo(%s)($1)' % (sop, r, sym)
                out += ['\t.set\tnoreorder', '\t.set\tnomacro', line, moved,
                        '\t.set\tmacro', '\t.set\treorder']
                continue
            else:
                del out[k]
            out += ['\t.set\tnoreorder', '\t.set\tnomacro', line, moved,
                    '\t.set\tmacro', '\t.set\treorder']
            continue
    out.append(line)


def reads(op, args):
    r = regs(args)
    d = None if MIPS_AS and op[0] in 'bj' and op != 'break' else dest_reg(op, args)
    if d is not None and r and r[0] == d:
        r = r[1:]
    return r


# Load delay across a label: for `lw $3,x` / `$L:` / `lhu $2,4($3)` ASPSX
# puts the nop before the label, maspsx after it (inside a loop, that
# moves the branch target). Write the nop out explicitly.
final = []
reorder = True
for i, line in enumerate(out):
    final.append(line)
    s = line.strip()
    if s in ('.set\tnoreorder', '.set noreorder'):
        reorder = False
    elif s in ('.set\treorder', '.set reorder'):
        reorder = True
    p = parse(line) if reorder else None
    if not p or p[0] not in LOADS:
        continue
    d = dest_reg(*p)
    j = i + 1
    saw_label = False
    while j < len(out) and (out[j].strip() == '' or out[j].lstrip().startswith('#')
                            or out[j].strip().endswith(':')
                            or MIPS_AS and out[j].startswith('\t.set\t')):
        saw_label = saw_label or out[j].strip().endswith(':')
        j += 1
    if saw_label and j < len(out):
        q = parse(out[j])
        if q and d in reads(*q):
            final.append('\tnop')


# `remu $2,$5,$4` / `beq $2,...` and `div $4,$4,$2` / `sll $2,$4,1`: the PsyQ
# objects have no nop after the mfhi/mflo, but maspsx adds one when it expands
# the macro itself. Expand it here instead.
DIV = re.compile(r'^\t(div|divu|rem|remu)\t(\$\d+),(\$\d+),(\$\d+)\s*(?:#.*)?$')


def expand_div(lines):
    res = []
    for i, line in enumerate(lines):
        m = DIV.match(line)
        if m and m.group(2) != '$0':
            j = i + 1
            while j < len(lines) and (parse(lines[j]) is None or lines[j].startswith('\t.')):
                j += 1
            q = parse(lines[j]) if j < len(lines) else None
            if q and regs(m.group(2))[0] in reads(*q):
                op, rd, rs, rt = m.groups()
                res += ['\t%s\t$0,%s,%s' % ('divu' if op[-1] == 'u' else 'div', rs, rt),
                        '\t.set\tnoreorder', '\t.set\tnoat',
                        '\tbnez\t%s,.Ldiv_%d' % (rt, i), '\tnop', '\t.word\t0x7000d',  # break 7
                        '.Ldiv_%d:' % i]
                if op[-1] != 'u':  # signed: trap on -0x80000000 / -1
                    res += ['\taddiu\t$1,$0,-1', '\tbne\t%s,$1,.Ldivs_%d' % (rt, i),
                            '\tlui\t$1,0x8000', '\tbne\t%s,$1,.Ldivs_%d' % (rs, i),
                            '\tnop', '\t.word\t0x6000d',  # break 6
                            '.Ldivs_%d:' % i]
                res += ['\t.set\tat', '\t.set\treorder',
                        '\t%s\t%s' % ('mfhi' if op[:3] == 'rem' else 'mflo', rd)]
                continue
        res.append(line)
    return res


# A load whose stack offset does not fit 16 bits builds the address in its own
# destination register (GNU as would use $at).
BIG = re.compile(r'^\t(lw|lhu?|lbu?)\t(\$\d+),(\d+)\((\$\w+)\)\s*(?:#.*)?$')


def expand_big_loads(lines):
    res = []
    for line in lines:
        m = BIG.match(line)
        if m and int(m.group(3)) > 0x7FFF and m.group(2) != m.group(4):
            op, rd, off, base = m.groups()
            off = int(off)
            res += ['\tlui\t%s,0x%x' % (rd, (off + 0x8000) >> 16), '\taddu\t%s,%s,%s' % (rd, rd, base),
                    '\t%s\t%s,%d(%s)' % (op, rd, ((off + 0x8000) & 0xFFFF) - 0x8000, rd)]
        else:
            res.append(line)
    return res


if MIPS_AS:
    final = expand_div(final)
    final = expand_big_loads(final)
sys.stdout.write('\n'.join(final))
