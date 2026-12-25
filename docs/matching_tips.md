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
- `if (x) b = 0; else if (y) b = 0;` gives `b` a higher register priority than `if (x || y) b = 0;`;
  gcc merges the two stores later, so the length is the same.
- A result only wants the argument register (`a1`) when it is its own variable at each use. One `t` reused in
  three blocks conflicts with something in one of them and gets `v1` everywhere.
- A loop index shared with a later loop is heavier than two separate ones (func_801EEF50@ov_monmenu).
- A copied struct in the wrong register pair: try `__builtin_memcpy(&dst, f(), n)` (saveWrite@ov_menu).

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
- `*q = (*q & 0xC000) | x` through an `s16 *` keeps -0x4000 in a register (`and`); through a `u16 *` it is
  `andi 0xc000` (effectPipForm@ov_battle).
- Two loads before two stores (`lbu; lbu; sb; sb`): read both into locals first.
- The place of a constant in a sum matters: `0x7762 + (a << 16) + (b << 24)` differs from adding it last.
- A spilled loop constant keeps its `li; slt` form when it is a local set before the loop (`mx = 12;`), with
  `i = 0;` between it and the next pointer setup (func_801C71A0@ov_eff_monfish and its three twins).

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
- `x->a = x->b = 0;` reads the pointer once; separate statements reload it each time
  (enctLoadScripts@ov_enct).
- `strcpy` of a literal is only expanded to `lwl/lwr` copies when it has no prototype of its own in the file.
- One `nop` short at `mflo; load; mult`: maspsx misses that hazard. Only func_801C663C and func_801C6848
  @ov_eff_46black have it; `tools/aspsx_mflo_nop.py` adds it for that object.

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
- A jump table at an address ending in 4 or C: the table is 8-aligned counted from an object start that
  ends in 4. Keep gcc's own `.align 3` for that object (`FIXALIGN := cat` in the Makefile, as for
  `ov_result/result.c` and the files of `ov_menu`). When one file has tables of both kinds, it was more than one
  object once: split it between them, and the padding written by hand is not needed any more. That is how
  the big files were taken apart (the battle, the field, `src/actor`, camera and particles).
- A function that matches only with everything before it in its file does not have the right source yet
  (`shadowFlatten`: 40 lines of `do { } while (0)` gone, `while (--n != -1)` was the original loop).
- `undefined symbol` in an overlay: the same address can have another name there (`D_...` for data
  against `func_...` in the EXE).
- `T m = CONST;` copied from `.rodata` that only this function uses: write `T m = {{...}};`. An
  `extern` matches in the tester and then fails to link (801D8844).
- gcc shares equal string literals within a file, but an original built from several objects has a copy in
  each. If `.rodata` comes out short, write the later one as `"TEXT\0"` where the padding allows it and mark
  it FAKE (saveWrite@ov_menu). The object's `.rodata` size in `build/ov_*.map` shows the shortfall.
- A nonzero byte after a string in the original is a separate `const u8` placed after the function.

## Not worth another attempt as plain C

- Hand-written assembly: 800A4124 and 800A4154@field.

## Library code from other compilers

- 801EA000 to 801EADDF in `ov_result` is PsyQ's double-precision maths library, one object per function, matched in
  `src/ov_result/libmath*.c`. Two compilers made it: gcc 2.7.2-psx with ASPSX delay-slot filling (`jr ra` slot holds the
  `addiu sp`), and gcc 2.7.2-cdk without it (slot is a `nop`). `src/lib/libmath` (`__gedf2`, `__fixdfsi`, square root) is the
  same library, and `ov_result/libmath.h` has the types for both.
- Telling the two 2.7.2 compilers apart: after a store to a stack argument (`sw x,16(sp)`), 2.7.2-psx reloads struct words from
  memory and 2.7.2-cdk reuses the registers.
- Soft-float code: copy the `double` parameters into `union { double d; struct { u32 lo; s32 hi; } w; }` locals (they stay in
  register pairs) and use a plain `struct { u32 lo, hi; }` for values that live on the stack.
- `lui $at` followed by two `lw` through it is a `double` literal (`1.0`) in the C, not a global. ASPSX put the constant in
  .rdata: use `tools/aspsx_li_d.py` for that object and give the C file the 16 bytes of `.rodata`.
- gcc 2.7.2 leaves a delay slot empty when it thinks the register is still in use; it only forgets dead registers at a label.
  A label at the start of the branch body, kept with `__asm__("" : : "i"(&&label));`, fills the slot (marked FAKE).
- A frame 8 bytes too large with no use of the extra slot: a sign test `x & 0x80000000` left a dead register behind. Put the
  mask in a variable first and write the first test as `(s32)x < 0`.
- Two identical `return 0;` exits: which one a branch goes to depends on which copy carries the label.
- Same call in both arms of an `if` (`s = f(a); g(s);` twice) instead of once after it changes the register order before it.
- 801D28B0, 801D2DB4 and 801D2EE4 in `ov_menu` fit gcc 2.7.2-psx, not 2.6.3. They need their own file too.

## GTE functions

- `lwc2`/`mfc2`/`ctc2` do not mean hand-written: most are plain C with the PsyQ inline macros. See
  `src/ov_eff_saraman`, `src/ov_eff_jakotu` and `src/actor/`. Two styles exist: the pointer as an
  asm operand, or copied to `$t4`-`$t6` first (func_801C6DF8@lasdes2).
- Advance the packet pointer with `p++;` as its own statement after `AddPrim(&ot[otz], p);`. With `p++`
  inside the call the pointer base comes out as `p` instead of `p + 7`.
- Copy UVs as `*(u32 *)&p->u0 = ...` where `u0` is a smaller field. A store through a plain struct field
  lets gcc move loads of address-taken locals (`dp`, `otz`) in front of it.
- `if (otz >> (0xE - shift)) continue;` is the depth check after `otz >>= shift;`.
- Load order `srl`, `andi` for a packed index pair: write the high half first (`i1 = w >> 16; i0 = w & 0xFFFF;`).
- If the code around `otz >>= ...` comes out reordered, wrap that statement in `do { } while (0)`.
- Address-taken scalars get their stack slots after all arrays, in order of first use. Spilled variables
  come after those, in declaration order, so the declaration order of spilled locals matters
  (groundDrawShaded@battle).
- Some loops have one stack slot that nothing uses, and no plain C found so far makes it. An empty asm
  that only names an unused variable reproduces it: `__asm__ ("" : "=m"(x));` for a slot next to the
  address-taken locals, `__asm__ ("" : : "g"(y));` for one after the spills. Try without it first, and
  mark the line `/* FAKE: unused stack slot */` so it can be found and replaced later.
- addPrim in C: use a bitfield struct, `typedef struct { u32 addr : 24, len : 8; } Tag;`, then
  `((Tag *)p)->addr = ((Tag *)o)->addr; ((Tag *)o)->addr = (u32)p;`. The masks come out in the right
  registers and get hoisted out of loops (modelDrawFT4, shadowsDraw@field).
- If a store to a packet must not let loads of address-taken locals move over it, write it through a cast
  to a different type than the field: `*(u16 *)&p->uv2 = ...` for a `s16` field. If the original does move
  them, use the plain field.
- `*(s8 *)&c.r = t < 0x100 ? t : -1;` gives the `li -1; lbu` colour clamp.
- Address sums keep the order they are written in: `(u32 *)(n * 4 + (otz * 4 + (u32)ot))` and
  `&ot[otz + n]` differ, and `(E *)(i * 0x278 + (u32)base)` swaps the operands of `&base[i]`.
- Vertices used by several GTE calls: keep pointers to them (`va = &q->b;`) and set each one next to the
  call or load it sits beside in the listing (trailDrawPiece@battle).
- `D = cond ? f : g;` loads the high half of D's address before the branch, `if/else` after it
  (actorUpdateMotion).
- `case 2:` and `case 3:` compared one by one, not as a range: the body was written twice and gcc merged it.
- The same end code written in both branches gets merged as well, but it doubles the register weight of
  the variables in it (floorFind@field).
- Three neighbours of a table entry: `k = f + i;` and then `tab[k]`, `tab[k + 1]`, `tab[k + 2]`; without
  `k` gcc makes a second pointer (shadowDraw@battle).
- When two variables only swap registers, dump `-dl -dg` and compare refs and length in `.lreg`. Equal
  priority means one instruction more or less in the life of either one decides it.
- A long function that uses `table[i].field` everywhere: write the full expression each time and let gcc reload it.
  Use a local pointer only where the listing keeps the address in a saved register (objectsPlace@field).
- Which locals share a variable decides the registers. If the length is right and only registers differ, group the
  values by the register the original gives them and try every way of splitting each group into variables;
  150 variants took 20 seconds and one matched (objectsMove@field).
- An index that must not become a second loop pointer: build it in a variable that is also set elsewhere in the
  loop (`i = j + 1; k = i * 3;` with `i` reused later). gcc only strength-reduces variables with one setting
  (shadowDrawSideBig@battle).
- Two neighbours per step, `pt[n]` and `pt[n + 1]` with `n += 2`, differ from `pt[i * 2 - 1]` and `pt[i * 2]`.
- `x == 1` on a one-bit value keeps the compare with 1 only when `x` is a bitfield; `(w >> 9) & 1` drops it
  (objectsCheckVisible@field).
- An unmasked `lbu`/`lhu` of one byte of a flags word plus `andi 1` or `srl 7` is a bitfield at bit 7, 16 or 24.
- A function whose prototype is already in the file with other types: declare
  `extern void f_b(...) asm("f");` and define `f_b`.
- Textured packet writers: put `abr <<= 5;` before the check for free packet space (modelDrawGT3).
- Argument loads that come before the `lbu` of the argument itself, with the pointer step last (`li a0,1; lbu a1,0(s0);
  move a2; move a3; addu s0,s0,a0`, or the step in the delay slot of the `jal`): the step is its own statement *after*
  the call, `w += f(1, *s, i, d); s++;`. gcc's scheduler lifts it over the call. `f(1, *s++, i, d)` loads the byte
  first (wordWidth, textWidth@field).
- To see why two instructions are in the wrong order, run cc1 with `-dS -dR` on the function alone and read the
  `ready list` lines in `.sched`/`.sched2`: equal priorities mean source order decides.
- A register that still holds a parameter at a shared call (`jal` reached with a0 not set) means the call was written
  with the parameter itself in both branches (`f(a, 0x31)` / `f(a, 0)`), not with the constant it was compared to.
- The address of a global computed twice in a row (`lui s0 ... lui v0; addiu s0,v0`): the assignment `s = D;` comes
  after the `if/else`, not at the end of each branch (wordWidth@field).
- `(k << 6) + (i * 4 + 0x200)` is regrouped by gcc; a cast around the inner sum, `(s16)(i * 4 + 0x200)` or
  `(s32)((u32)(i * 4) + 0x200u)`, or `(i + 0x80) * 4` changes the grouping (resultTextToVram@result).
- A flags halfword that is loaded again after a store to another halfword: declare it `volatile` (menuProgramRun@field).
- `extern s16 D_1F800010` gives `lui v0; lh a0,16(v0)`; `*(s16 *)0x1F800010` uses one register for both.
- `D = x ? a : b` with both constants loaded in the same register: write the store in both arms (listMove@battle).
- Two jump tables in one function with a zero word between them: `__asm__(".section .rodata\n.word 0\n.section .text");`
  between the two switches (marked FAKE). Look at the end of each table in the asm file: a trailing `.word 0` is padding
  that is needed, no trailing word means none. After the function it is `const s32 jtbl_X_pad = 0;`.

## Round 12

- **Constants that stop being hoisted late in a long loop.** Each move out of a loop lowers gcc's limit by 3, so the
  last constants may stay inside and take saved registers. Look at the `not desirable` lines in the `-dL` dump. Either
  compute loop values before the loop, or keep a constant in one function-level variable: `s32 tp = 0xAE, cl = 0x7F50;`
  used for every sprite took settingsDrawWindow@ov_menu from 73 different instructions to 7.
- One pointer variable for all packets of a function and one variable per packet give very different registers. Try
  both, and every split in between, before touching single statements (func_801E8110).
- The step of a counter can be in the middle of the body: `q->x0 = x + m * 64; m++; q->x1 = x + m * 64;` gives
  `sh s3; move s3,s1; sh s3` (func_801E8110).
- Order of two instructions that no source order changes: read `ready list` in the `-dS -dR` dump. When the priorities
  are equal the later one in the source wins the later place. For an argument copy, `register T *r __asm__("$4") = q;`
  (marked FAKE) moves it up.
- `y = i * 24 + K` in its own variable per loop, not shared between loops, keeps the steps apart. The order in
  `for (...; p++, y += 0x18, i++)` is the order of the additions (statusDraw@ov_menu).
- Block-local variables per use (`s32 no`, `s32 id` in each block) instead of one shared `id` (keyItemPage@ov_menu).
  One pointer shared by two loops keeps the same register (growthWorkOut@ov_result).
- `({ T *t = BASE; t + i; })[0].f`, `(BASE + i)->f` and `BASE[i].f` differ in the operand order of the address add
  (menuGrid@ov_battle).
- Straight-line drawing code: write every coordinate as a plain expression (`x + w / 2`, `y + h + 8`), without
  temporaries (windowDraw@ov_battle).
- An inline helper with a `u16` local and a `u8` result keeps an extra `andi 0xff` on one branch (gridPrepare@ov_battle).
- Bodies written once per branch and merged later by gcc make a loop longer, so fewer constants leave it
  (resourceUnuse, gridPrepare).
- Three neighbours as separate scalars (`asm("D_801F4054+2")` for the middle one) give a `lui` per access instead of a
  shared base (menuMain@ov_menu).
- Real `double` operators: alias them with `.set __floatsidf, func_...`, and convert each int into its own `double`
  first. `double min = 0.0;` as a variable for clamps.
- A loop that starts with `if (x) break;` gets rotated; `goto found;` prevents that.
- `switch ((EnumType)ev)` with duplicated bodies tests ==1, ==0, ==2, ==3 without `slti`.
- Unaligned block copies are assignments of `struct { u8 b[N]; }`. Local arrays with initialisers give `lwl/lwr` copies.
- `a = b = c = 0` stores the last target first and loads the addresses from first to last.
- Stack switches in inline asm: one `__asm__` per instruction, with `"memory"` on the last ones (statusPage@ov_menu).
- A string that is in the function's own `.rodata` in the asm file must be a literal in the C. An `extern` matches in
  the tester and then fails to link (func_801DD30C).

## Round 13

- **Do two halves of a function use different registers for the same thing? They are different variables.** Block-local
  copies in the first half (`Cb *r, *p; Sb *q;`) and function-level ones in the second fixed all of the second half at
  once (hitGather@ov_battle). An `if (a) { ...; return; }` leaves a second `jr ra` in the middle.
- **The reverse: a register that is the counter everywhere is one shared `i`**, also where it holds an index
  (`i = D.bEC;` in doAction@ov_battle).
- **Close calls in register order: read the numbers, do not guess.** gcc allocates by
  `floor(log2(refs)) * refs / live length`, and refs count more inside loops. Wrapping a loop body in a
  `do { } while (0)` macro raises the refs of everything in it without adding code; that turned 24 different
  instructions into 0 (saveUnpack@ov_menu).
- An extra `andi x,0xff` on one branch: `(u8)j` of an `s32` that can hold more than a byte. gcc drops the mask when every
  value stored in `j` is known to fit.
- A clearing loop with its own pointer: `for (i = 6, z = (u8 *)&D + i; i >= 0; i--, z--) z[0x8F] = 0;` gives
  `addu v0,v0,a0; sb zero,143(v0)`.
- `v = 999; if (x < 1000) v = x; x = v;` (a temporary) and `x = x < 1000 ? x : 999;` give different clamps. A colour chosen
  by a condition: `col = a < b ? X : Y;` against a default plus `if` (menuDrawMember@ov_menu).
- gcc shares equal string literals within a file. If a later function has its own copy in the original, give it
  `static const char str_X[] = "...";` (mainPageDrawCharacters@ov_menu). It is a sign of an original file boundary.
- Range test: `a > 0x400 && a <= 0xC00` keeps `sltiu s2,v0`.
- Write the struct pointer expression out in full instead of keeping a local (objectSay@ov_field).
- `(ARRAY + 1)[j]` against `ARRAY[j + 1]` keeps a second base (placeSoundsStep@ov_field); `(D + 1)->s = D->s` against
  `D[1].s = D[0].s` makes the copy use the array base (func_801EE254@ov_monmenu).
- A signed and an unsigned load of the same halfword are not shared; compute into a temporary after the store
  (trackNextNote@game).
- A constant that is loaded before the loop counter: put it in a variable before the loop (`n = 0xFFFF;`).
- A store or load through a plain pointer (`*(u16 *)((u8 *)p + 0xA6)`) keeps its order against scalar globals
  (ordersStep@ov_battle).
- `m = x & MASK; f = m == 0;` with `m` reused stops the `srl/xori` form (finishAction@ov_battle).
- `if (f(0)) g(1); else g(0);` for a call that looks merged; `goto` into a shared tail; one variable per `case`
  (settingsPage@ov_menu).
- Setter macros through a pointer (`SRECT(p, ...)`) give `s1 = s2 + 0x14` bases; `(P->arr + j)->f` and `P->arr[j].f` differ
  in the operand order of the add; `u = v = 0` stores `v` first (func_801EE254).
- `n = i * sizeof(T); p = (T *)(n + (s32)base);` fixes the operand order of the address add (fieldStateRestore@ov_field).
- Effects made of nearly equal cases: write every case out in full. gcc merges the tails by itself
  (func_801C7984@ov_eff_ripple). A case without `break` keeps its own copy.

## Round 14

- Rank variants by register-blind difference while the frame size or the length is wrong. The plain count is dominated by
  shifted lines.
- `x = p[1]; ... x += (s32)p;` in two statements gives an in-place `addu`. A `move sN,v0` that looks like the delay slot of
  the next call is the previous call's return value (statusPageInit@ov_menu).
- Spilled locals get their stack slots in declaration order. Read the slots in the original, then order the declarations
  (wavesDraw@ov_field, enctLoadMonster@ov_enct).
- `(p - 1)->x` and `p[-1].x` differ, and so do `(x + 1) | 0`-style rewrites of an index. Write an index the same way
  everywhere, so cse can fold it.
- Rectangle setup: write it in full in both arms of the `if`. The constants are reloaded and the tails merge
  (movieRun@ov_field).
- `D = c = alloc(n); src = D2; memcpy(c, src, n);` places the `lui` of D right. `D2 = (u += 0x84); D2 += k * 64;` stores twice
  (areaSetUp and fieldMenuOpen@ov_field).
- `extern u16 D_b asm("D_a+2")`: separate scalars instead of an array stop gcc from sharing the base (savePack@ov_menu).
- `do { x = ...; } while (0)` round a single statement raises the priority of its variables and can swap two s-registers.
  `a + (w = expr)` stops constant folding across the plus (enctLoadMember@ov_enct).
- `f(p->x = D = v)` and the two stores followed by `f(p->x)` give a `move a0,v1`; storing and passing the variable itself lets
  it live in a0 (enctLoadMonster@ov_enct).
- A sum of a global and a value that arrives later: load the global into its own local first (`w = D[0]; m = ...; base = w + E;`),
  then the load stays at the top while the `lui` is shared with `D[slot]` (enctLoadMonster@ov_enct).
- `sll x,4; ori 8` for an index: the element type is small and the source has the `|` inside the index
  (`((s16 *)D)[slot * 8 | 4]`), not `D[slot * 2 + 1]` (enctLoadMonster@ov_enct).
- `a->b2D = T[i]; id = a->b2D;` against `id = T[i]; a->b2D = id;` changes which register the value is loaded in.
- A zero word after a jump table in the original asm belongs to the file. Add `const s32 jtbl_X_pad = 0;`, otherwise everything
  after it is 8 bytes early (fieldMenuOpen@ov_field).
- Scheduler: a variable that is set once and used later is moved down as far as possible; one that is set more than once is not.

### PsyQ library code (`src/lib`)

- Built with SN's gcc 2.7.2 (`tools/gcc-2.7.2-cdk`) and `-mmips-as`. Write the natural PsyQ source with real structs: the base
  stays in a register (`la v1,D; sb zero,2(v1)`), so symbol-offset tricks and FAKE lines are not needed.
- A struct whose own symbol does not exist: `asm("D_neighbour-4")`. The tester does not see undefined symbols, the link does.
- `p[i].x` with the base in a global and `for (i = 0;; i++)` puts the pointer copy after the hoisted constants; a pointer
  variable puts it before them (_SpuIsInAllocateArea).
- A function pointer or register that is loaded twice (`if (cb) cb();`) is a `volatile` pointer (_spu_FiDMA).
- Declare `setjmp` under its real name: gcc ends common-subexpression tracking there (startIntr).
- `s32 f(u32 *a, s32 n0) { s32 n = n0; ...` can swap two s-registers (_otc).

### Game code

- Loop invariants: about 21-26 x savings x life must reach the loop's instruction count, minus 3 for each constant already moved.
- `extern T *const D_1F8000xx` lets scratchpad pointer loads leave loops in order of use. Writing an else-store in both else paths
  raises the priority of its registers (taskAlloc).
- A scratchpad value declared as a one-member struct keeps its load below struct stores (actorColorTask, softFadeTask@ov_battle).
- `volatile` on a byte global and one neighbour stops a store from moving into a delay slot (func_801C65BC@ov_eff_miyademo).
- Copy a parameter as the first local (`Pa *q = a; s32 t = q->h8;`) (func_801C6004@ov_eff_spark). Set a table pointer inside the
  block and write the index first (`*(k + t)`) (func_801EEAAC@ov_monmenu).
- `(x << 3) * 9000 >> 12`: decode shift chains back to the multiplication before matching (func_801C7BF0@ov_eff_fnoise).
- A ternary or an expression assigned directly to a global, read back from the global afterwards (boneListPose, func_801C7538).
- `Id *t = (Id *)((u32)q + (s16)id * 8)` for base-first adds (aiShowText@ov_battle).
- addPrim as PsyQ bitfields (`u32 addr : 24, len : 8`) and as `& 0xFFFFFF` hoist differently in loops.
- A result used only between two calls: declare it in its own block. A value used in two places: give each its own local.
- `volatile s32 *p = &N; s32 n = *p; A[n] = c; *p = n + 1;` for a counter that is stored through a pointer.

## Round 15

**Measure register-blind first.** A variant whose instructions and order are right but whose registers rotate can show 20 or more
differences and still be one small edit from a match (evFlyAngle@ov_field: 24 differing instructions, blind difference 0). Rank by the
difference with registers masked, then change only things that influence register choice. These solved most of the round's large functions:

- **A local gets an argument register when it is also passed in that position somewhere else.** `w` moved from v1 to a1 once the same
  variable held the second argument of an unrelated earlier call (`w = f(p); m->wC = w; g(m, w);`, Kz_ActionStart@ov_battle).
- Priority is about log2(uses) x uses / life. `do { } while (0)` once, twice or three times round one statement or a short run raises it
  (evFlyAngle@ov_field, func_801C6000@ov_eff_monfish, partyOrderStart@ov_battle).
- Give one use of a variable its own local, or let two separate uses share one local (actorCountCluts, func_801C6204@ov_eff_daimou_d).
- The type of a short-lived local: `u16 c = *p` instead of `s32 c` moved another constant to v0 (pauseMakeGrey).
- `v -= p->x; v /= t;` keeps the result in the register of `v`; `v = (v - p->x) / t;` makes a temporary (cmdSongPanFade).
- Two read-modify-write statements (`q->w8 = q->w8 & A; q->w8 = q->w8 & B;`) instead of a shared temporary (func_801C7B6C@ov_eff_wipeoff).

Other things that worked:

- A global declared as a one-member struct instead of a scalar no longer moves above stores through pointers (func_801C7000@ov_eff_fnoise,
  fighterLoadElements@ov_battle).
- An unsigned local gives `srl`, a signed one `sra`, for the same byte field with a signed comparison (elemFitsLevel@ov_menu).
- `(T *)(i * sizeof(T) + (s32)base)` against `base + i` decides the operand order of the `addu` (evZoneHeightCall@ov_field).
- Two digits in an inline helper: `s32 a = (u8)(n / 10); s32 c = (u8)(n % 10); return a | (...)` masks the quotient early; `+` does not
  (fighterLoadPlace@ov_battle).
- Identical branches, `if (a) { X } else { X }`, are merged late and stop earlier sharing. Mark such lines `/* FAKE */`.
- `move a0,zero` before stores to globals that could go first: those globals are `volatile` (SpuQuit).
- `lui $at,%hi(sym)` in a game file means the function was built with the library compiler (SpuQuit in `src/lib/libspu/s_q.c`),
  unless it is hand-written GTE code.

### Callee return types change the caller's registers (biggest find of round 15)

A callee declared `void` that really returns a value (`RotMatrix`, `CompMatrix`, `sprintf`, ...) gives
different registers in the *whole* caller, even far away from the call and even when the value is ignored.
With a value, the call insn sets a `$2` pseudo, and gcc then keeps other values out of `$2`.

- Typical sign: the original has `mflo t4; sra v0,t4,12`, `mfhi t5; sra v0,t5,2` or `mflo s0; sra v0,s0,12`
  and ours has `mflo v0; sra v0,v0,12`. No change to the arithmetic itself fixes this.
- Fix: declare the ignored-result callees as `s32`. Try all at once, then one at a time
  (`retmut.py` in the matching folder does void <-> s32, single, sets and all).
- Solved func_801DB9B0, func_801DB154 (menu), func_801DE288, func_801DE804 (shop), func_801C61C8 (theend).
- Do this *before* any register work: variants tuned with the wrong return types are tuned to the wrong target.
- After it, go back to the plain expression: `y = (t[i] - D) / 10 * E + D; D = y;` matched, the split-up forms did not.

### Write the function afresh

Most large functions at the end of round 15 came from a new version written from the original asm (or from a matched twin), not
from editing an old near miss. Write 100-200 structural variants and rank them register-blind.

- **The function's own return type.** An unfilled delay slot (`nop`) before a `return`, or v0 avoided on the last lines, means the
  function is `s32` without a `return` statement, not `void` (scriptByteSet@ov_field, nameGet@ov_name, smithDrawSellList@ov_shop, traderDrawItems@ov_shop).
- Parameter types of callees (`u8`, `s16`) change hoisting and registers too (func_801D5210, func_801DD220).
- Loop counters: write `y = i * 0x18 + 0x20;` inside the loop and let gcc make the counter; `y += 0x18` starts it too early.
  Several such counters are created in reverse order of the source.
- `for (i = 0, l = x; i < n; i++, l = x)` keeps a copy that `l = x;` in the body loses.
- Narrow locals for coordinates (`u16 x = 0xA; s16 k;`): 134 to 8 differences in traderDrawElements@ov_shop.
- One plain local for a product: `t = c * D; p[i].y += t / 5;` with the callee returning `s32` (func_801C6A44@ov_eff_malchera,
  func_801C6AD8@ov_eff_spark).
- A field that is read, changed and used again gets its own `s16` local: `y = b.y + 1; b.y = y; f(.., y - 1);` (func_801C5F04@ov_eff_155slot).
- Split a long sum: `v = a; v += b; v += c;` (func_801C82EC@ov_eff_ripple).
- `D[i].f` gives `addu off,base`; `({ T *q_ = D; q_ + i; })->f` gives `addu base,off`.
- An address of a local that is hoisted out of a loop: use `((u8 *)&col)[1]` directly, no pointer variable.
- Dead zeros: `i = 0; tu = (i >> 4) << 7; for (; i < n; i++)` (shopDrawTilesSel@ov_shop).
- Menu text: `static __inline__ char *msg(s32 n) { return func_801D68A8(D_800E6968, n); }` stops the address of D_800E6968 from
  moving out of the loop (buttonsDrawBattle@ov_menu, buttonsDrawField@ov_menu).
- Separate variables per branch (`h`, `h2`) change the counter order (func_801E9390, buttonsDrawBattleMore@ov_menu).
- An address rebuilt with `lui`/`addiu` at each use inside a loop was hoisted by a real outer loop, so use `do { } while (1)`, not `goto`
  (elemFillFind@ov_menu).
- Strings and tables used only by the replaced asm disappear with it: define them in the C, or the link fails with an undefined reference.

## Round 16

- **Library code: extra `nop` after `mflo`.** PsyQ objects have none when the next instruction uses the quotient of a signed `div`;
  `expand_div` in `tools/aspsx_delay_slots.py` now handles signed and unsigned (ratan2, SetFogNearFar).
- Three zero words at the end of a library object: `__asm__(".word 0, 0, 0");` (SetFogNearFar).
- Offsets into the middle of a table (`D_80063598[a]`) are the real table with a constant taken off the index: `gSinTable[a - 0x800]`.
- A variable that shares its register with an earlier, finished one is often the same variable: `x = f->next; ... x = h; ... x = h->next;`
  (memMoveUp).
- A counter set with `move s3,zero` while another register already holds 0: the other variables have a different type, for example
  `s16 ox, oy` next to `s32 i` (targetDrawMarker@ov_battle). It also fixes the operand order of `ox + p->x`.
- A `lui`/`addiu` pair set just before a loop and used inside it: a local pointer to the table (`vt = D_800D8C88;`, targetDrawMarker).
- A global loaded twice, `lhu` and then `lh`, round a store through a pointer: it is a struct member, so the store may change it
  (backColorTask@ov_battle, near miss).
- Finish one sum, including its division, before starting the next: `x = (sum >> 2) / 1024;` in one statement
  (groundSortFlat, groundSortShaded@ov_battle).
- A retry loop whose result is used after it: `while (1) { D = f(); n = D; if (test on D) { use n; break; } }` puts the table
  addresses in front of the loop (effectBigCatch@ov_battle).

## Round 17

- **Same code at the end of both branches:** if the original keeps `lui s1,0x1f80` from the top of the function and uses `4(s1)` in the
  part where the branches meet, write that part twice, once in each branch, with plain `D_1F800004`. gcc shares the upper half of the
  address along each path and merges the two copies afterwards (evSurface@ov_field).
- **A copy that disappears (`move v1,a1` missing before the loop test):** use the helper variable outside the loop too, so it is live
  in more than one block: `j = D.n - 1; ... i = j; while (i > 0) { ...; j = i - 1; i = j; }` (lineListUp@ov_field).
- `do { } while (0)` also stops the scheduler moving loads across it. Wrap only the one statement before the load.
- A load can move up past a store only if the store goes to a struct member through a pointer and the loaded global is a plain extern.
  `*(u32 *)((u8 *)h + 4) = x` blocks it, `((T *)h)->w = x` does not (memTake, near miss).
- Chained assignment `n = D->b = 128;` gives `li s3; ...; move v0,s3; sb v0`.
- A parameter declared `s32 a` and passed on as `(u8)a` changes the order of the first instructions.
- Neighbouring bytes with a separate `lui` each: separate externs (`asm("D_800DDFC8 + 1")`).
- One shared variable for the minimum in several loops, not one per loop.
- Heap links: `(T *)(((h->prev & 0x7FFFFF) << 2) | 0x80000000)` keeps the mask in a register for the later links (memFree).
- Loop code that computes `x + i * 4` each time instead of stepping `y`.
- PsyQ draw mode word: `0xE1000000 | 0x200 | (((tp & 3) << 5) & 0x9FF)`. The `& 0x9FF` stops part of it moving out of the loop
  (modelDrawLines).
- A pointer to a local array set inside `if (k != 0) { pid = id; do { } while (k != 0); }` instead of before it (modelDrawLines).
- Constants copied into local structs with `lwl`/`lwr` are initial values: `Color a = { 0xFF, 0xFF, 0xFF, 0 };` (modelDrawLines).

## Round 18

- **One variable used for several unrelated values** is the most productive idea so far: the original often reuses `i`, `t` or `f` for a
  pointer, then a mask, then a counter. When two values share a register in the asm, try one variable (trailFadeColor@ov_battle,
  voicesFreeFixed, actorStartMotion, func_801C60C0@ov_eff_muteki, func_801C6380@ov_eff_lasdes1: `d = -d; d = d * q; d /= r;`).
- **Parameter in the wrong saved register:** gcc 2.8.1 can count a parameter's live length twice, so it is allocated late. Copying it first
  (`T *p = arg;`) halves the length and moves it forward (particleDrawActor: 174 to 87 insns, s1/s2 swapped back).
- **Destination address first:** `while (d = &D, (d->a = f(...)) == 0)` puts the `lui` of the destination before those of the arguments
  (filmPictureShow@ov_field). Same idea: `void **d = &D; void *p = X; *d = p;` (enctOpening@ov_enct) and
  `m = &TABLE[i]; s3 = G; m->h2 = v;` (monsterListMake@ov_battle).
- Two counters that run side by side: `i++` right after the `break` and a second `n++` after the store (fighterSetName@ov_battle).
- `(u16 *)(j * 2 + (s32)tab[i])` gives `addu t0,t0,v0`; `&tab[i][j]` gives the other operand order and new registers
  (func_801C633C@ov_eff_ki_deth). Results go into new `u8` variables instead of back into the inputs.
- The same code at the end of both branches, with a block-local pointer in each (func_801F2E44); block-scoped locals per `case`
  (controllerRead, func_801C5E04@ov_eff_k_monk).
- Re-read a global in each half (`func(D_800D86F8)`) instead of keeping the pointer in a variable (Kz_resourceOpenExec@ov_battle).
- Clearing backwards through a pointer: `i = 1; p = tab + i; for (; i >= 0; i--) *p-- = 0;` (resultReadButtons@ov_result).
- An argument computed in every switch arm, with the call after the switch, leaves `jal; nop` at the join (controllerRead).
- `move s0,zero` in a branch delay slot can be the first statement of the *else* arm (shopTakeFromGrid@ov_shop).
- A scratchpad global read again after a pointer store: `lh` means it is a struct member (`extern struct { s16 v; } S asm("D_1F800010")`),
  `volatile` gives `lhu` and shifts (screenColorTask@ov_battle).

## Round 19

Loops and hoisting (gcc's loop pass; `loopcnt.sh` lists what it moved):
- `li t0,CONST` or `lui a3; addiu a3` reloaded inside a loop: a function-level variable (`k = 0x1C49;`, `dd = &D;` at the top) that found
  no register. The same constant written in place leaves a stray `lui` at the top instead (func_801C71F8@ov_eff_theend,
  func_800A3314@ov_miyatest: `s16 x = -0x4000` declared once).
- An address that must not be hoisted out of a loop although it is used twice: reach the second use through another symbol
  (`D_800DDEF0[0x28]` for `D_800DDF40`), so that gcc sees two single uses (targetNextOnScreen@ov_battle, FAKE).
- A value stored in only one arm but computed before the loop: compute it at the top of the loop body (`s = (t + zz) >> 6;`), use it in the
  arm (func_801C71F8).
- Test `one = c & 1;` between `i = 0;` and `k = 0;` in front of the loop: the order of the three lines sets the registers (targetNextOnScreen).
- One pointer variable set before the loop and again inside it (`w = &D[a]; ... w = &D[i];`) (targetNextOnScreen).

Order and registers:
- Signed/unsigned mismatch between a call's return type and the variable (`u32 D = (s32) f()`) makes gcc take the address of the variable
  *before* the arguments. Same types: after them (filmStart@ov_field).
- A local-alloc register is stolen when `uses / length` of another variable is higher, even by a hair. `ra2.sh` shows both numbers;
  test the theory with a few `asm volatile ("");` lines before trying anything else (filmStart).
- `s16 v = vol;` in front of the branch plus `vol` itself in the other arm gives `move s2,s8` in the delay slot (filmStart).
- Copy tricks with `s16`: an `s16` copy of an already masked value blocks cse, and combine later turns the extension into a plain `move`
  (wallSlide). Same for an index: `a[m >> 1]` once and `a[(u16)(m >> 1)]` once gives two address computations (healFindElements@ov_result).
- `do { } while (0)` round a run of statements is a scheduler barrier (songContinueKept); round one pointer load it keeps that load in place.
- Global read as struct member instead of scalar changes load order (songContinueKept, func_801C61EC@ov_eff_41grav).
- `T **q = D; q += a; (*q)->f` fixes the `lw`/`sll` order; `Pp *t = D; p = t + k;` puts the `lui` before the multiply (aiEndTurn@ov_battle).
- `D[k].h = -1; ... p = &D[k];`: use the element once before the pointer is set to get the extra `move` (gridLayOut@ov_battle).
- Reuse a parameter as the result variable to load a stack argument early (`slot = tab[slot]`), and set a constant before the loop
  (`e = 0x4000;`) (equipmentListMake@ov_field).
- `s32 o = i * 0x438;` with `(Pp *)((u8 *)D + (j * 2 + o))` for one access and `&D[i]` for the others (func_801F0D24).
- `v[i].x > o.x` and `o.x < v[i].x` load in different orders.

Control flow:
- `if (A && B) { X } else if (C) { X }` with X written twice is merged later (func_801C7280@ov_eff_ki_deth, equipmentListMake, targetNextOnScreen).
- Case fallthrough and `Ob *q = *o;` (func_801C5E04@ov_eff_lasdes2); two-statement divisions and a `next` pointer (lensFlareDraw);
  digit loop and duplicated cases (dbgPrintf).
- Look for a matched sibling in the same file first: it gives the struct types for free (func_801C71F8, filmStart).

Build:
- A jump table at 4 mod 8: see `ALIGN8_OBJS` in the Makefile.

## Round 20

Method: untouched functions of 300-1,100 instructions written fresh from the asm. First get the length right, then the register-blind
difference, then the registers. Splitting one local into several short ones was the biggest single step (func_801E1DC8: diff 724 -> 65).

Locals and registers:
- If registers shift all over a long function, give every block its own locals: reusing one variable for two purposes merges them into one
  long-lived register (func_801E1DC8, func_801E150C).
- A value used in a second basic block is allocated globally, one used in a single block locally (evPartyPlaces@ov_field).
- A hidden return value (`return t;`) when v0 is avoided or a value sits in v0 at the end (soundTick).
- Load a global into a local before the small calculation (`s32 yb = D; s32 o = d - 8; f(x, yb - o)`) to keep `addiu`/`subu` apart and put
  its `lui` early (func_801E1DC8).
- `do { block } while (0)` raises the priority of everything inside (soundUpdateSpu).

Expressions:
- An inline helper `static __inline__ s32 wd(s32 w) { return w + 0x10; }` stops gcc from folding `px + (f() + 0x10)` into `(px + 0x10) + f()`
  (func_801E1DC8). A constant argument of an inline function gives `li` + `mult` (frameUpdate).
- Calls or a whole tail written in both if/else arms with different constants are merged afterwards (func_801EB7C0, func_801E1DC8).
- `if (c == CONST)` whose arms are the same leaves a dead `lui` (func_801E150C, func_801E1DC8).
- Write the common expression in place; `y &= ~m;` as its own statement (soundUpdateSpu).
- `*(u8 *)(D[j] + (s32)D)` sets the operand order of the `addu`.
- A type mismatch between a call's return and the global it is stored in takes the address early, so the `lui` can leave the loop
  (areaRun@ov_field).
- Return width: `PadInfoAct` declared `s32` removes an `andi 0xff` (pauseRun).

Loops:
- Counters that start at 15, 0, 22 and step 24 on the stack are strength-reduced `i * 24 + k`. gcc sets them up in **reverse** order of their
  computations in the body, so the last one computed gets the first stack slot. An `i * 24` that is computed again in a later block counts from
  there. Define each one in a block-local variable right at its use, otherwise an extra copy stays behind (func_801E1DC8).
- Such a counter is made only if its lifetime times benefit is large enough: `ldx.sh one.c L loop "giv|biv"` shows the numbers.
- Coordinates as `x + i * 64` give a `move` in the preheader; advancing the packet pointer right after storing it gives `move v0,v1`
  (func_801EBF68).
- Repeated blocks: inline helper with pointer and value parameters, and a separate counter per loop (updateParticles).
- Wait loop: inline helper with a `goto` loop and a separate negated variable (frameUpdate).

Scheduling:
- An empty `do {} while (0);` is a scheduling and cse barrier that does not change use weights. A call result kept in a temp and copied after it
  stays in v0; before a second use of a pointer it gives a `move s0,a1` copy (func_801E150C).

Other:
- Scratchpad stack switch and `break 1` (`asm volatile(".word 0x1000D");`): see frameUpdate and `L8003F63C` in `src/game/frame.c`.
- A `switch` with case 0 may turn into a jump table; test `!= 0` first and switch over the rest (func_801E1DC8).
- The last string of an object needs padding written out: `"disp key %B\n\0\0\0"`.

## Round 21

Method:
- A large `switch` interpreter is easier than its size suggests. effectCommand (1,249 instructions, 100 cases) matched in four batches: write each case
  in address order, let gcc merge the tails, then fix the few cases that differ.
- When only registers differ, look at the priorities first (`refs * log2(refs) / length`). resultKeepBattle@ov_result needed one more use for one variable.
- A masked listing hides branch targets. If a variant shows no difference but is not a match, print the raw words.

Variables and registers:
- One loop counter for all loops if the original keeps the same s-register, separate ones if the registers differ.
- A parameter copied into two typed locals (`Cm *c = p0; s16 *arg = p0;`) and still used itself gives `move s1,a1; move a2,a1` (effectCommand).
- A `u8` flag set only to 0 and 1 and tested in a later block keeps `andi v0,s5,0xff`, if it is not reused for another value (targetDrawName@ov_battle).
- Reusing one variable (`b = dir; b *= a;`) forces the late load in a `mult`.
- Spill slots follow the declaration order of the locals. Reduced loop addresses are numbered from the one computed last to the first.
- gcc hoists a constant out of a loop only if savings * lifetime is large enough for the size of the loop. Placing other address computations
  between its definition and its last use makes the lifetime longer (drawPanels@ov_battle).

Addresses:
- `(T *)(i * 36 + (s32)p)` and `(W->k + i)->f` put the index first in the `addu`; `W->k[i].f` puts it second.
- cse rewrites `w + 80` as `s + 68` when it knows `w = s - 12`. `n = 12 - (s32)s; w = (T *)-n;` hides that and still becomes one `addiu`
  (func_801EE694@ov_party).
- `((p = &S)->g + idx)->r0 = ...`, with `p` set again in every line, keeps the address of a stack struct inside a loop.
- `asm("D_801F5088-12")` names an address that has no symbol. A load relative to another symbol means that both are members of one struct.
- Testing through a local pointer while the loop uses the global gives the extra `move a2,a1` (targetDrawName@ov_battle).

Expressions:
- `(a == 0) & (b >= 3)` gives the `and` of two compares. `t1 = 99; if (v < 100) t1 = v; v = t1;` is a MIN.
- `(u32)f() >> 10` for `srl`; `(x >> 8) & 1` keeps the shift, `x & 0x100` does not.
- `a + b + ~-c` keeps `(a + b) + (c - 1)` in that order. `y + (dy = v * 18 + 0x1E)` stops constant folding.
- A bitfield tag struct (`addr:24, len:8`) for AddPrim blocks; chained zero assignment of bitfields loads the base once.
- `id = CONST; id += rand() % 4 << 24;` puts the constant into an s-register before the call.
- `if (cd) f("a"); else f("b");` loads the string directly into a0, a ternary goes through v0.

Data:
- `.rodata` that is 4 or 8 bytes short: an own copy of a shared string, or a function-local `static const char fmt[] = "%3d";`.
- Debug strings can be padded with spaces (`"INIT    "`); the squeezed listings hide that.

## Round 22

The eleven effect overlays that draw a model with shaded vertices and break it into shards are done
(`ov_eff_*`: 801C6330 and relatives). They differ only in how the shade is made, whether the primitive
buffer is checked, and what the last block throws. When one member of such a family matches, write the
others as edits of its text. Everything below came from those last differences.

Loop hoisting (gcc's loop pass):
- An address (`lui`) leaves a loop when `threshold * savings * life >= instructions in the loop`. The
  threshold starts at 29 in a loop with calls and falls by 3 with every move. The instructions are counted
  before the later passes delete anything, so C that computes the same thing twice can decide it without
  changing the final code: `D[(q->i0 >> 1) / 8].pad = (q->i0 >> 1) / 8;` instead of `v0->pad = ...` (801C68F0@lasdes1).
- For a register that was already moved out of an inner loop, the instruction count is doubled again for each
  such register. Only the first few reach the outermost loop, so one address less in front of them moves another one further out.
- An index declared inside the loop (`s32 n;`) instead of a reused function variable saves a copy.
- `if (A && B)` and nested `if`s give lives that differ by one.

Registers:
- A block wrapped in `do { ... } while (0)` counts its uses at one loop level more. That broke a tie between two
  registers in four functions at once (the record block in 801C6964@dorured, 801C6B30@darkfeit, 801C6BBC@lasdes3).
- Of two variables set to zero before a loop, gcc uses the longest-lived one in the first loop test and moves
  its `= 0` down. `i = 0; if (num > 0) { do { ... } while (i < num); }` keeps both stores in source order.
- `h = &pts[cnt++]` with a block-local `h` keeps `h` apart from the reduced loop pointer.
- Spill slots: a pointer declared in the `case` that uses it is numbered after the addresses computed in earlier cases (801C8708@lasdes2).

Expressions:
- `while (--n != -1)` keeps the -1 in a register; `while (n-- > 0)` gives copy, `addi`, `bgtz`.
- `p++; n -= 2; q = (T *)*p++;` and `n -= 2; p++; ...` differ in which of the two spilled variables loads first.
- `(buf + ((r - k) & 0x1F))->x` puts the index first in the `addu`, `buf[...].x` second. The same for
  `idx * 4 + (s32)D - (s32)e`.
- Copying a struct of `s16` fields (0x30 bytes) gives the run-time test for alignment (`or`, `andi 3`) and two copy loops.
- `k + (8 - h)` gives `addiu` then `subu`.
- After `if (x == 0xFF)`, `D = 0xFF;` stores the register that was compared.

Bits:
- `!w->bit` gives `srl`/`andi`; `S.bit == 0` a narrow `lhu` with a mask.
- `b0 == 1 && b12 == 0` becomes one masked compare. `(b13 ? 1 : !b14)` stops gcc from merging two neighbouring bit tests.

Basic blocks and register choice (later in the round):
- **Vanished `if`:** `if (m) e = 1;`, with `e` dead afterwards, leaves no code but splits the basic block while registers are
  chosen. A `%hi` register used on both sides keeps "crosses a call" and gets an s register (800318BC, stuck for many rounds).
  `e` must be read somewhere, or gcc drops the `if` too early. Mark it FAKE.
- **Priority of a variable** is about `log2(refs) * refs / length`, ties go to the lower number. References stay counted
  when combine merges a temporary away, so using a variable again where it is dead (a call argument, a masked load) raises its
  priority without changing the code (8003D070 `b`, 800C540C `x`, `z`, `d2`).
- One function-wide scratch variable used for `&local`, then a flag word, then a later scan, makes cse use it as the
  call argument: `addiu a0,sp,56; move s5,a0` (800342B0).
- `{ T **pp = &D; { s32 fk; __asm__ ("" : : "g"(fk)); } *pp = p; }` keeps a `lui` early and adds an unused spill slot
  (800A7018, 800A4ADC, 800A5C90).
- The same call written in both arms is merged by cross-jumping, and cse forgets earlier values there (801EE460).

Loops:
- A constant held in a variable (`w = 0x400;` inside the loop) changes what is moved out of it (800A7018).
- A pointer set several times in a loop is not reduced: give each use its own block-scope pointer (800A4ADC).
- `for (...; j++, k++)` keeps the order of the reduced pointers' increments.

Expressions:
- `p->tpage &= 0xFF9F; p->tpage |= abr;` still gives one store, but the other operand order than one expression.
- A 4-byte bitfield header written through `u16 *hp = (u16 *)&hd;` stays in memory (800342B0).
- `s16` fields avoid an extra `andi`; `s32 d = D_1F800010;` gives `lh`. A table function that returns `s32` and one
  variable for both pointer and result fixed 800D8484. `rtpt`/`rtps` can be split in two asm statements (80039C70).

Objects:
- `main` was a separate object built with `-G8`: small globals are not split into %hi/%lo, and `$gp` is only used
  for the variable the object owned (`src/game/main_entry.c`).
- gcc's `.align 3` for jump tables counts from the start of the object, so padding differs per object (`FIXALIGN` in the Makefile).

## Round 23

Ten functions that had been near misses for many rounds. Nearly all of them came down to one of three
things: how often gcc thinks a register is used, how often it thinks it is set, or where the scheduler may
move an instruction.

Weight of a register (who gets its register first):
- gcc counts a use once per loop level, and `do { ... } while (0)` is a loop level. The global order is
  `log2(uses) * uses / life`; read both numbers from the register dump and work out how many uses are missing.
  Nest only what mentions the register that has to win: wrapping `r = n` also lifts `n` (801F1DE8@result).
- A line that only reads the register and leaves no code lifts it alone: `if (r) c = 1;` with `c` dead there,
  as deep as needed. `if (V) vv = 1;` with a new variable does nothing, because gcc drops it before counting:
  the variable that is set must be used elsewhere in the function.
- Wrapping such a line in one more `do { } while (0)` solved 8002C460 after several rounds with one instruction left.

Scheduling:
- An empty `do {} while (0);` is a barrier for both scheduling passes. Put it before the statement that comes too early.
- An address is loaded before the barrier and used behind it with `q = &D; do {} while (0); ... *q = 0;`. The plain
  `D = 0;` behind the barrier loads the address again (8004B4B4).
- A barrier near the top of a function also holds back `sw ra`.
- A register that is set only once is placed directly before its first use (or before the next barrier). One that is
  set twice keeps its place in the source. `if (i & 0x10000) k = 1;` with a `u16 i` is never true and leaves no code,
  but it counts as the second set, because only the combine pass finds out (8004B4B4).
- When the wrong instruction fills a delay slot, gcc may think the register is still needed at the branch target:
  `p` set only inside the `if` and `if (p) i = 1;` behind it does that (800B82E0@field).

Expressions:
- `andi 7` followed by `andi 0xff` is folded unless the first value is needed later: `n = x & 7; c = (u8)n; ... if (n) n = 1;`,
  placed before the next call so that it needs no saved register (800CB3F0@battle, 801F1E5C@result).
- `s32 base = (s32)D; p = (u8 *)base;` keeps two loads of a volatile pointer apart (800CF764@field).
- An argument loaded into a local first (`w4 = o->w4; f(w4, ...)`) moves the other arguments forward (800413F8).

Loops and branches:
- The table address is hoisted only if it lives long enough: use a block-local pointer `T *q = &D[idx];` for all accesses (801F1E5C@result).
- Reduced loop pointers are set up in the reverse order of the instructions that represent them. A pointer copied
  in both arms of an `if`/`else` is not reduced, which changes that order (801F1E5C@result).
- The found block of a search loop goes out of line by itself with a plain `for` and `break` (800D1728@battle).
- Two identical `return 1` blocks stay apart if the second returns a copy in a register variable (800DB9A0@field).

## Round 24

Finished: 801C854C@ripple (the water of the ripple effect), 8003CD38 and 80038554, the last game function.
80043B30 is hand-edited compiler output.

- One index variable that is set again for each use (`col = j + 1; row = i; v[1].vz = D[idx][col][row];` for every
  corner) keeps cse from sharing the row offset, and the loop pass from hoisting `i + 1` (801C854C@ripple).
- `0x80 - ((z << 4) >> 8)` gives `lh; sra 4; subu`, `0x80 - (z >> 4)` gives `lhu; sll 16; sra 20`.
- A size held in a variable set before the loops (`w = 10; x = j * w;`) keeps `mult`, and the constant is loaded
  again with `li` where it is needed. Take the far corner from the shifted near one (`sx + w`, `sy + h`).
- Two registers swapped in one block: look where else the original uses the wanted register as scratch. A variable that
  also lives in another block is allocated globally, after the block's own locals, so reusing one (`g`, `w`, `x` in
  8003CD38) lets the locals choose first. This is a steering trick: mark it FAKE.
- Hand-edited compiler output shows in the delay slots. A signed `/ 256` from gcc is `bgez; nop; addiu 255; sra 8`.
  With the `addiu` in the `bgez` delay slot it is always added, which gcc never does (80043B30).
- An address load (`lui`) or a load that floats up between the `li` of the call arguments: the pointer variable is set
  more than once. gcc's first scheduling pass keeps a register with a single set right before its use, one with
  several sets goes by source order. So reuse the variable (80038554: `mv` for the first and third call).
- Which register it gets says who shares it. Shared by all three calls it was allocated last (`s6`). With its own
  variable in the middle call that one takes `s0` first, the other locals follow, and the shared one gets `s0` too.
- The same call sequence several times is probably an inline helper. Try it early, with `s16` parameters: a short
  parameter keeps its constant in a register of its own (`li a2,320; move s4,a2`), a literal argument does not.
- A `goto` to a few lines at the end of another branch: mostly the ending was written twice and the compiler
  merged the copies. Write it twice (trackLookAhead, timelineFrame, smithFrame).
