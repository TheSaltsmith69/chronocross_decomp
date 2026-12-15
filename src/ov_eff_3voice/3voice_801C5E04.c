#include "common.h"

INCLUDE_ASM("asm/ov_eff_3voice/nonmatchings/3voice_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_3voice/nonmatchings/3voice_801C5E04", func_801C5F00);

void func_801C5F90(void) {
}

s32 func_80029C94_b88(s32 *) asm("func_80029C94");
s32 func_800B409C_b88() asm("func_800B409C");
extern s32 D_801C5FEC_b88 asm("D_801C5FEC");

void func_801C5F98(void) {
    func_80029C94_b88(&D_801C5FEC_b88);
    func_800B409C_b88();
}
