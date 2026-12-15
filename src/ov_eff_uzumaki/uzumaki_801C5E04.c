#include "common.h"

INCLUDE_ASM("asm/ov_eff_uzumaki/nonmatchings/uzumaki_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_uzumaki/nonmatchings/uzumaki_801C5E04", func_801C6120);

void func_801C61B0(void) {
}

INCLUDE_ASM("asm/ov_eff_uzumaki/nonmatchings/uzumaki_801C5E04", func_801C61B8);

INCLUDE_ASM("asm/ov_eff_uzumaki/nonmatchings/uzumaki_801C5E04", func_801C6500);

s32 func_80029C94_b226(s32 *) asm("func_80029C94");
s32 func_800B409C_b226() asm("func_800B409C");
extern s32 D_801C673C_b226 asm("D_801C673C");

void func_801C6680(void) {
    func_80029C94_b226(&D_801C673C_b226);
    func_800B409C_b226();
}
