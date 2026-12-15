#include "common.h"

INCLUDE_ASM("asm/ov_eff_icerance/nonmatchings/icerance_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_icerance/nonmatchings/icerance_801C5E04", func_801C5E9C);

INCLUDE_ASM("asm/ov_eff_icerance/nonmatchings/icerance_801C5E04", func_801C5F28);

void func_801C5F94(void) {
}

s32 func_80029C94_b142(s32 *) asm("func_80029C94");
extern s32 D_801C5FD8_b142 asm("D_801C5FD8");

void func_801C5F9C(void) {
    func_80029C94_b142(&D_801C5FD8_b142);
}
