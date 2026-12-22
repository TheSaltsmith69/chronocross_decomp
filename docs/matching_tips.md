# Matching tips

What has worked when a C draft compiles to almost the right bytes. Game code is gcc 2.8.1 with
maspsx (ASPSX 2.79); library files are mostly gcc 2.7.2. Every tip below fixed at least one real
function; the function in brackets is the example to read in `src`.

Work from the symptom: find the kind of difference you have, then try the cheap edits first.

## Wrong registers, right instructions

- Drop local pointers and use the global directly: `D_800DDBD0[n].x`, not `q->x` (800B8614,
  801EE850@enct). When a local pointer is needed, assign it after the first direct use of the
  global, not in the declaration (800BF078@battle).
- Give each part of the function its own variables. One `i` or one pointer reused across sections
  gets a different register than two (800B8D74@battle). The reverse also happens: if later values
  land in the same register as earlier ones, the original reused the variable.
- Repeat a call or statement in both arms of an `if`. The compiler merges the copies after
  registers are chosen, so the arms end up sharing them (800395D4).
- `do { ... } while (0);` around a statement raises the priority of the variables inside it and
  starts a new block. 801F117C@enct needed three, probably macros in the original.
- `n = b->w8 >> 6; n &= 0xFF;` in two steps raises the priority of `n` (800413F8, still open).
- `u32 o = t->o[n]; i = 0; q = (u8 *)(o + (s32)t);` puts the counter's `move` between the load
  and the add (800C14F8@battle, 8004257C).
- Two separate pointer locals for two similar blocks, instead of one pointer reused, can settle the
  registers of a whole function (800D90A8).
- `q = f(); m = *q;` with two locals gives a different allocation from reusing one variable for both.
- A block-local pointer or value, declared in the one branch that needs it, frees its register
  elsewhere (800B6FA8, 801F080C).
- `do { stmt } while (0);` raises the priority of what it uses (800AF694).

## Wrong order of loads, stores or constants

- Swap plain field stores. `w274 |= 0x100; w228 += 2;` and the reverse compile differently, and
  two branches of one function can need different orders (800BD30C, 800BCEF4, both field).
- If the original loads an array element before several stores, put the statement that reads it
  first, even when its own store comes last in the assembly (800BD30C@field).
- Split read-modify-write into steps: `w = *src; c = *src2; w &= M; w |= s; c += w; *dst = c;`
  (8004257C).
- Declaring a global `volatile` explains repeated loads and stores in a fixed order. Code run from
  an interrupt callback uses it a lot (800DA288@field).
- In a `for` header, `for (i = 0, w = 0xFFFF; ...)` and separate statements load constants in
  different orders.
- To stop two constants being added together, use a second statement: `t = y - 0x30; y = t + c;`.
- A store that should stay before later global loads: declare those globals as arrays and read `[0]`,
  so the compiler cannot prove they are separate (801C7714).
- A store left outside a `jal` delay slot, or a loop that rereads a flag, points to `volatile`
  (801F07BC, 801D2900, 801D8844).
- Read a base pointer into a local just before the last block when its `lui` comes early (800D60C0).
- Try every order of a run of plain field stores by script; it settled 800B9248 and 801CB134.
- `bit = D_x = 1;` stores first and copies after; `D_x = bit = 1;` does the reverse (8004E0D0).

## Address arithmetic

- `base[i]` adds index first, `base + i * size` adds base first. To force the other order write the
  arithmetic out: `((P8 *)(P->w22C * 8 + (s32)P))[55].x` (800BCEF4@field),
  `*(Pl *)(i * 0xCC + (s32)src)` (801EE0B0@playinit).
- A flat array changes the grouping: `D[n * 80 + i * 10 + j]` instead of `D[n][i][j]`
  (801F117C@enct).
- A splat symbol can be a field of a bigger struct or array. If the compiler shares one base where
  the original loads two, try declaring the struct, and the reverse.
- A `lui` whose result is never used is a local pointer to a global that ran out of registers:
  `s32 *ot = D_800DA6C8;` at the top of the function (800C14F8@battle).
- `q = &D[i]; q->f` adds base then index, `D[i].f` index then base, when `D` is a pointer global.
- `s32 m = k * 0x30; s32 h = c[k] + 0x18; D[m + h]` stops the constant being folded into the address
  (801F080C).

## Extra or missing instructions

- An unsigned 16-bit local for a value that is ORed into a `u16` field stops the compiler folding
  `b - 1 - i` into `b - (i + 1)` and sharing the load (801F117C@enct).
- A bitfield tested as `(w >> 9) & 1` and one declared `u32 f9 : 1` give different code. The
  original usually has `srl; andi`, which both can produce: try the other.
- `if (cond) k = a; else k = b; x |= k;` differs from `x |=` in each arm. Look for one shared
  read-modify-write after the join (801F117C@enct).
- `s32 fl[2];` keeps a value on the stack. `s32 unused[2];` only grows the frame by 8.
- An 8 or 16 byte struct copy with `lwl/lwr` is a struct of `s16`s or bytes; with `lw` it has `s32`s.
- `value &= ~0xFF` on a word is `li -256; and`. A `u32 f : 8` field cleared to 0 becomes a byte
  store instead (801EE0B0@playinit).
- Parameters stored to their stack homes as halfwords are `u16`/`s16` parameters whose address is
  taken (801C619C).
- An unused `s32 pad[n]` accounts for a frame that is too small; its place in the declarations sets
  which locals move.
- `(u8)` locals for colour maths keep `srl; andi 0xff; sll` apart (801CB134).

## Loops

- When the exit code sits inside the loop, write it there:
  `while (1) { ...; if (++cnt >= 10) { ...; break; } }` (800BB320@battle).
- `for (i = 0; i < n; i++)` normally tests before the first pass. If the original has no such test,
  the limit was constant or the loop is a `do`.
- A list walk that ends with an extra `move` is often a small `static __inline__` function.
- Starting values loaded before the compiler's own strength-reduced ones belong to hand-written
  induction variables, updated in the source (800AD664).
- One statement after an if/else can show up as `li` in both arms: the delay slot took a copy
  (8004E0D0). Write it once.

## MATCH in the tester, mismatch in the full build

- Nearly always `.rodata`: a jump table that needs a zero word next to it, a string with an exact
  size, or the same literal used twice and stored twice (`static const char fmt_a[] = "...";`).
- A jump table at an address ending in 4 or C means the original source file started there. It needs
  a file split, not padding: 801F1AE4@result matches but cannot go in until that is done.
- `undefined symbol` in an overlay: the same address can have another name there (`D_...` for data
  against `func_...` in the EXE).
- `T m = CONST;` copied from `.rodata` that only this function uses: write `T m = {{...}};`. An
  `extern` matches in the tester and then fails to link (801D8844).

## Not worth another attempt as plain C

- Hand-written assembly: 800A4124, 800AA698 and 800A4154 (field, battle).
- 801EA000 to 801EAEA0, 801EA4A4, 801EA070 and 801EFB50 in `ov_result` look like the library's
  software floating point.
- 801D28B0, 801D2DB4 and 801D2EE4 in `ov_menu` look like library code from a compiler older than
  2.7.2 (2.6.3 is the likely one, not tested); they need that compiler, their own file and a
  Makefile rule.
