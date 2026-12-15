#include "common.h"

INCLUDE_ASM("asm/ov_eff_tekken/nonmatchings/tekken_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_tekken/nonmatchings/tekken_801C5E04", func_801C5EAC);

INCLUDE_ASM("asm/ov_eff_tekken/nonmatchings/tekken_801C5E04", func_801C5FEC);

INCLUDE_ASM("asm/ov_eff_tekken/nonmatchings/tekken_801C5E04", func_801C62A4);

INCLUDE_ASM("asm/ov_eff_tekken/nonmatchings/tekken_801C5E04", func_801C6558);

INCLUDE_ASM("asm/ov_eff_tekken/nonmatchings/tekken_801C5E04", func_801C6894);

INCLUDE_ASM("asm/ov_eff_tekken/nonmatchings/tekken_801C5E04", func_801C6B50);

INCLUDE_ASM("asm/ov_eff_tekken/nonmatchings/tekken_801C5E04", func_801C6E98);

INCLUDE_ASM("asm/ov_eff_tekken/nonmatchings/tekken_801C5E04", func_801C6FA4);

INCLUDE_ASM("asm/ov_eff_tekken/nonmatchings/tekken_801C5E04", func_801C7188);

INCLUDE_ASM("asm/ov_eff_tekken/nonmatchings/tekken_801C5E04", func_801C7388);

void func_801C747C(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3) {
    *arg2 = (s32) (arg0 + 0x1400) >> 9;
    *arg3 = (s32) (arg1 + 0x1400) >> 8;
}

void func_801C7498(s32 arg0, s32 arg1, u8 *arg2) {
    *(s32 *)arg2 = (s32) ((arg0 << 9) - 0x1200);
    *(s32 *)(arg2 + 8) = (s32) ((arg1 << 8) - 0x1500);
}

INCLUDE_ASM("asm/ov_eff_tekken/nonmatchings/tekken_801C5E04", func_801C74B4);

INCLUDE_ASM("asm/ov_eff_tekken/nonmatchings/tekken_801C5E04", func_801C76F0);

INCLUDE_ASM("asm/ov_eff_tekken/nonmatchings/tekken_801C5E04", func_801C79C8);

s32 func_80029C94_b212(s32 *) asm("func_80029C94");
extern s32 D_801C7AD0_b212 asm("D_801C7AD0");

void func_801C7A48(void) {
    func_80029C94_b212(&D_801C7AD0_b212);
}
