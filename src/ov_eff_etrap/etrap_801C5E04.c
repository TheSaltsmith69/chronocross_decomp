#include "common.h"

INCLUDE_ASM("asm/ov_eff_etrap/nonmatchings/etrap_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_etrap/nonmatchings/etrap_801C5E04", func_801C5EAC);

INCLUDE_ASM("asm/ov_eff_etrap/nonmatchings/etrap_801C5E04", func_801C5F18);

INCLUDE_ASM("asm/ov_eff_etrap/nonmatchings/etrap_801C5E04", func_801C5F84);

void func_801C6110(void) {
}

s32 func_80029C94_b116(s32 *) asm("func_80029C94");
s32 func_800308F8_b116(s32) asm("func_800308F8");
s32 func_80030904_b116(s32) asm("func_80030904");
extern s32 D_801C618C_b116 asm("D_801C618C");
extern s32 D_801C67D4_b116 asm("D_801C67D4");
extern s32 D_801C67D8_b116 asm("D_801C67D8");

void func_801C6118(void) {
    func_80029C94_b116(&D_801C618C_b116);
    func_800308F8_b116(D_801C67D8_b116);
    func_80030904_b116(D_801C67D4_b116);
}
