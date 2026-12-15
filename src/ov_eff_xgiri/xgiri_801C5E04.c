#include "common.h"

INCLUDE_ASM("asm/ov_eff_xgiri/nonmatchings/xgiri_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_xgiri/nonmatchings/xgiri_801C5E04", func_801C5EFC);

INCLUDE_ASM("asm/ov_eff_xgiri/nonmatchings/xgiri_801C5E04", func_801C5FB0);

void func_801C6040(void) {
}

INCLUDE_ASM("asm/ov_eff_xgiri/nonmatchings/xgiri_801C5E04", func_801C6048);

INCLUDE_ASM("asm/ov_eff_xgiri/nonmatchings/xgiri_801C5E04", func_801C6084);

s32 func_80029C94_b228(s32 *) asm("func_80029C94");
s32 func_800B409C_b228() asm("func_800B409C");
extern s32 D_801C6334_b228 asm("D_801C6334");

void func_801C62F0(void) {
    func_80029C94_b228(&D_801C6334_b228);
    func_800B409C_b228();
}
