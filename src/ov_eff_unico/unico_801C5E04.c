#include "common.h"

INCLUDE_ASM("asm/ov_eff_unico/nonmatchings/unico_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_unico/nonmatchings/unico_801C5E04", func_801C5EAC);

INCLUDE_ASM("asm/ov_eff_unico/nonmatchings/unico_801C5E04", func_801C5F18);

INCLUDE_ASM("asm/ov_eff_unico/nonmatchings/unico_801C5E04", func_801C5F84);

void func_801C6198(void) {
}

s32 func_80029C94_b225(s32 *) asm("func_80029C94");
s32 func_800308F8_b225(s32) asm("func_800308F8");
s32 func_80030904_b225(s32) asm("func_80030904");
extern s32 D_801C6214_b225 asm("D_801C6214");
extern s32 D_801C685C_b225 asm("D_801C685C");
extern s32 D_801C6860_b225 asm("D_801C6860");

void func_801C61A0(void) {
    func_80029C94_b225(&D_801C6214_b225);
    func_800308F8_b225(D_801C6860_b225);
    func_80030904_b225(D_801C685C_b225);
}
