#include "common.h"

INCLUDE_ASM("asm/ov_eff_k_monk/nonmatchings/k_monk_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_k_monk/nonmatchings/k_monk_801C5E04", func_801C602C);

void func_801C60A4(void) {
}

s32 func_80029C94_b147(s32 *) asm("func_80029C94");
extern s32 D_801C6104_b147 asm("D_801C6104");

void func_801C60AC(void) {
    func_80029C94_b147(&D_801C6104_b147);
}
