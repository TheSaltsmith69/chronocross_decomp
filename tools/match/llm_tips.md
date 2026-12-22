# Extra matching tips for the local LLM loop (tools/match/llm_iterate.py appends them to its
# system prompt). One tip per line; lines starting with # are ignored. Add a line whenever a
# new trick matches a function.
- A global accessed as lui+addiu into a register and then fixed offsets (lh 0x106(a3)) is a struct: declare a small typedef with named fields and an alias of the global, `extern SFoo D_800DAF20_q asm("D_800DAF20");`, then use D_800DAF20_q.h106. A u8[] array or a cast folds the offset into %lo instead.
- An existing extern with the wrong type: declare your own alias under a new C name with asm("D_xxx") rather than changing the shared one; the same works for functions (`void f_q(u8 *) asm("func_X");`).
- Scratchpad addresses: `lui v1,0x1f80` followed by loads at offset 0x10 come from a struct at 0x1F800000 (`((S *)0x1F800000)->h10`); writing `*(s16 *)0x1F800010` instead gives lui+ori or a different base.
- s16 struct fields read into s32 locals keep `lh`; reading them into u16/s16 locals can turn into lhu plus sll/sra pairs.
- A product stored into a u16 field gets narrowed (lhu instead of lh before the mult): compute it into an s32 local first (`d = p->vx * n; p->x += d;`).
- When loads of two base addresses (lui/addiu pairs) come in the other order, try writing the index expression inline in the subscript (`A[b][k = h * 10 + i]`) or moving where the pointer is first used.
- A function-local variable reused for a second, unrelated purpose (same s register in both places) is one C variable in the original: reuse it.
- `x = i;` where i is known to be 0 at that point gives `move sN,sM` instead of `move sN,zero`.
- Each case of a switch repeating its own tail (`n++; break;`) reproduces cross-jumped tails; a switch with cases 0 and 1-2 gives a beqz/bltz/slti compare tree.
- A jump table followed by a zero word in the original's rodata needs `const s32 X_pad = 0;` after the function.
- A 2-arm clamp where both arms store to the same place may come from `if (v < -A) v = -A; else if (v > A) v = A;` on an s32 local, then a separate use.
- Struct copies (`*(T *)(p + 0x94) = v;`) of 16-byte vectors give the lw/lw/lw/lw then sw x4 pattern; an 8-byte copy of a struct of s16s gives lwl/lwr pairs.
- Reassign a variable instead of nesting the expression when the original keeps an intermediate in the same register (`z = 0x1FFF - z; y = (z * 96 >> 13) + 0x20;`).
# From decompdecomp's matching log (KMC gcc 2.7.2 on N64, a close relative of our gcc 2.8.1; worth trying, not proven here):
- A call to a function whose target leaves the caller's a0/a1 untouched before the jal often passes the caller's own arguments on: f(arg0, arg1, x) instead of f(x). Fix the callee's prototype with an asm alias (the blob handlers func_8009B228, func_8009B768 and others matched this way).
- The opposite: a draft passing a leftover a0/a1 that the target never sets for the call (only stored or compared earlier) is a call with fewer arguments; drop it from the call and the prototype.
- A pointer that steps through s32 or struct elements should step by elements (p += 1, p += 3), not bytes; m2c's byte steps with casts change register choice and scheduling.
- Operand order of + and & survives to the addu/and: base[i] gives (i*size)+base, base + i*size gives the reverse. An addu with the index register first means a subscript.
- A result reuses the register of an operand that dies there; if the target uses another register, that operand was still live in the original (read it again later).
- A constant added to a global then masked, (a + G + K) & 0xFFFF, gets reassociated onto a; put the constant sum in its own statement: t = G + K; return (a + t) & 0xFFFF;
- Two return 1; paths that each load 1 where the target jumps to one shared return: write a single return path (goto or a flag).
- m2c's for(;;) pointer walks with goto exits often match as indexed loops: for (i = 0; i < N; i++) if (T[i] == x) return i;
- Min/max computed into fresh locals takes fresh registers; subtracting into the existing variables (x0 -= n0; if (x1 < x0) D = x0; else D = x1;) reuses theirs.
- A stack frame slot off by a few bytes: reorder or resize the local arrays (pad[2] before ang[3] instead of pad[3] before ang[2]) so the slack lands where the target's is.
- A constant that the target loads late inside a guarded block can come from a local declared in that block (s32 one = 1;) rather than the literal.
# From the December 2026 rounds (proven on this project; longer list with examples in docs/matching_tips.md):
- Wrong registers but the right instructions: delete local pointer variables and index the global directly, or give each section of the function its own loop and pointer variables.
- A lui whose result is never used is a local pointer to a global that got no register: `s32 *ot = D_x;` at the top of the function.
- Try plain field stores in the other order (`w274 |= 0x100; w228 += 2;` or the reverse); each branch may need its own order.
- `if (c) k = a; else k = b; x |= k;` gives one shared read-modify-write after the join; `x |=` in each arm does not.
- `do { ... } while (0);` around a statement starts a new block and raises the register priority of the variables in it.
- Repeated loads of a global that nothing seems to change: declare it volatile.
