#include "common.h"

INCLUDE_ASM("asm/ov_eff_stdtech0/nonmatchings/stdtech0_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_stdtech0/nonmatchings/stdtech0_801C5E04", func_801C5EAC);

void func_801C5F3C(void) {
}

s32 func_80029C94_b206(s32 *) asm("func_80029C94");
s32 func_800B409C_b206() asm("func_800B409C");
extern s32 D_801C5F98_b206 asm("D_801C5F98");

void func_801C5F44(void) {
    func_80029C94_b206(&D_801C5F98_b206);
    func_800B409C_b206();
}
