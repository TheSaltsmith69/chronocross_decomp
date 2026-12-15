#include "common.h"

INCLUDE_ASM("asm/ov_eff_soidash/nonmatchings/soidash_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_soidash/nonmatchings/soidash_801C5E04", func_801C5F14);

void func_801C5FA4(void) {
}

s32 func_80029C94_b202(s32 *) asm("func_80029C94");
s32 func_800B409C_b202() asm("func_800B409C");
extern s32 D_801C6004_b202 asm("D_801C6004");

void func_801C5FAC(void) {
    func_80029C94_b202(&D_801C6004_b202);
    func_800B409C_b202();
}
