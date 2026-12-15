#include "common.h"

INCLUDE_ASM("asm/ov_eff_3mix/nonmatchings/3mix_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_3mix/nonmatchings/3mix_801C5E04", func_801C60F8);

void func_801C6188(void) {
}

INCLUDE_ASM("asm/ov_eff_3mix/nonmatchings/3mix_801C5E04", func_801C6190);

INCLUDE_ASM("asm/ov_eff_3mix/nonmatchings/3mix_801C5E04", func_801C64C4);

s32 func_80029C94_b87(s32 *) asm("func_80029C94");
s32 func_800B409C_b87() asm("func_800B409C");
extern s32 D_801C6734_b87 asm("D_801C6734");

void func_801C6678(void) {
    func_80029C94_b87(&D_801C6734_b87);
    func_800B409C_b87();
}
