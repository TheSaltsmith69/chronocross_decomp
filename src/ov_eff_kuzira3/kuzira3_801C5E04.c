#include "common.h"

INCLUDE_ASM("asm/ov_eff_kuzira3/nonmatchings/kuzira3_801C5E04", func_801C5E04);

s32 func_80029C68_b157(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b157() asm("func_8002E5B8");
extern s32 D_801C6694_b157 asm("D_801C6694");

void func_801C60A8(void) {
    func_80029C68_b157(&D_801C6694_b157);
    func_8002E5B8_b157();
}

void func_801C60D4(void) {
}

INCLUDE_ASM("asm/ov_eff_kuzira3/nonmatchings/kuzira3_801C5E04", func_801C60DC);

INCLUDE_ASM("asm/ov_eff_kuzira3/nonmatchings/kuzira3_801C5E04", func_801C646C);

s32 func_80029C94_b158(s32 *) asm("func_80029C94");
extern s32 D_801C6694_b158 asm("D_801C6694");

void func_801C660C(void) {
    func_80029C94_b158(&D_801C6694_b158);
}
