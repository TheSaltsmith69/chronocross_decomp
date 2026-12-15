#include "common.h"

INCLUDE_ASM("asm/ov_eff_canon/nonmatchings/canon_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_canon/nonmatchings/canon_801C5E04", func_801C5EB0);

void func_801C5F98(void) {
}

INCLUDE_ASM("asm/ov_eff_canon/nonmatchings/canon_801C5E04", func_801C5FA0);

INCLUDE_ASM("asm/ov_eff_canon/nonmatchings/canon_801C5E04", func_801C5FDC);

s32 func_80029C94_b105(s32 *) asm("func_80029C94");
s32 func_800B409C_b105() asm("func_800B409C");
extern s32 D_801C6284_b105 asm("D_801C6284");

void func_801C6248(void) {
    func_80029C94_b105(&D_801C6284_b105);
    func_800B409C_b105();
}
