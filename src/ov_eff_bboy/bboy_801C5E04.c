#include "common.h"

INCLUDE_ASM("asm/ov_eff_bboy/nonmatchings/bboy_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_bboy/nonmatchings/bboy_801C5E04", func_801C5F44);

INCLUDE_ASM("asm/ov_eff_bboy/nonmatchings/bboy_801C5E04", func_801C5FDC);

void func_801C604C(void) {
}

s32 func_80029C94_b100(s32 *) asm("func_80029C94");
extern s32 D_801C6090_b100 asm("D_801C6090");

void func_801C6054(void) {
    func_80029C94_b100(&D_801C6090_b100);
}
