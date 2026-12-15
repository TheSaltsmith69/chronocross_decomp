#include "common.h"

INCLUDE_ASM("asm/ov_eff_shock/nonmatchings/shock_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_shock/nonmatchings/shock_801C5E04", func_801C5FB0);

void func_801C6038(void) {
}

INCLUDE_ASM("asm/ov_eff_shock/nonmatchings/shock_801C5E04", func_801C6040);

INCLUDE_ASM("asm/ov_eff_shock/nonmatchings/shock_801C5E04", func_801C6108);

s32 func_80029C94_b198(s32 *) asm("func_80029C94");
s32 func_800B409C_b198() asm("func_800B409C");
extern s32 D_801C6234_b198 asm("D_801C6234");

void func_801C61D0(void) {
    func_80029C94_b198(&D_801C6234_b198);
    func_800B409C_b198();
}
