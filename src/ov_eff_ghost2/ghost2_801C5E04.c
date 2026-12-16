#include "common.h"

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C5EB4);

/* twin of func_801C5F4C */
extern s32 D_801CB66C_b7_1CB2A0_b5 asm("D_801CB2A0");
void func_801C5F08(s32 arg0, s32 arg1)
{
  *(arg0 + (&D_801CB66C_b7_1CB2A0_b5)) = arg1;
  arg0 = (arg0 * 2) * 2;
}

extern s32 D_801CB1D0_b125 asm("D_801CB1D0");

void func_801C5F20(s32 arg0) {
    D_801CB1D0_b125 = arg0;
}

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C5F2C);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C6070);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C6330);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C6678);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C6B1C);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C6F14);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C74AC);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C76B4);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C8040);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C8CE8);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C8FB0);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C92F8);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C96F0);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C9DD0);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801CA6B8);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801CA954);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801CAD18);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801CAE84);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801CAEA8);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801CAFCC);

s32 func_80029C94_b126(s32 *) asm("func_80029C94");
s32 func_800B409C_b126() asm("func_800B409C");
extern s32 D_801CB1E8_b126 asm("D_801CB1E8");

void func_801CB138(void) {
    func_80029C94_b126(&D_801CB1E8_b126);
    func_800B409C_b126();
}
