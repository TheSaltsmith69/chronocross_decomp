#include "common.h"

INCLUDE_ASM("asm/ov_eff_cook/nonmatchings/cook_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_cook/nonmatchings/cook_801C5E04", func_801C5ECC);

INCLUDE_ASM("asm/ov_eff_cook/nonmatchings/cook_801C5E04", func_801C5EF0);

void func_801C5FC0(void) {
}

INCLUDE_ASM("asm/ov_eff_cook/nonmatchings/cook_801C5E04", func_801C5FC8);

INCLUDE_ASM("asm/ov_eff_cook/nonmatchings/cook_801C5E04", func_801C6040);

INCLUDE_ASM("asm/ov_eff_cook/nonmatchings/cook_801C5E04", func_801C65D4);

INCLUDE_ASM("asm/ov_eff_cook/nonmatchings/cook_801C5E04", func_801C6610);

s32 func_80029C94_b106(s32 *) asm("func_80029C94");
s32 func_800B409C_b106() asm("func_800B409C");
extern s32 D_801C68CC_b106 asm("D_801C68CC");

void func_801C687C(void) {
    func_80029C94_b106(&D_801C68CC_b106);
    func_800B409C_b106();
}
