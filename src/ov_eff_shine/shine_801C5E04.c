#include "common.h"

INCLUDE_ASM("asm/ov_eff_shine/nonmatchings/shine_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_shine/nonmatchings/shine_801C5E04", func_801C5F88);

void func_801C6010(void) {
}

INCLUDE_ASM("asm/ov_eff_shine/nonmatchings/shine_801C5E04", func_801C6018);

s32 func_80029C94_b197(s32 *) asm("func_80029C94");
s32 func_800B409C_b197() asm("func_800B409C");
extern s32 D_801C61C0_b197 asm("D_801C61C0");

void func_801C615C(void) {
    func_80029C94_b197(&D_801C61C0_b197);
    func_800B409C_b197();
}
