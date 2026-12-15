#include "common.h"

INCLUDE_ASM("asm/ov_eff_opthedo/nonmatchings/opthedo_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_opthedo/nonmatchings/opthedo_801C5E04", func_801C5F8C);

s32 func_80029C68_b189(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b189() asm("func_8002E5B8");
extern s32 D_801C631C_b189 asm("D_801C631C");

void func_801C61CC(void) {
    func_80029C68_b189(&D_801C631C_b189);
    func_8002E5B8_b189();
}

void func_801C61F8(void) {
}

INCLUDE_ASM("asm/ov_eff_opthedo/nonmatchings/opthedo_801C5E04", func_801C6200);
