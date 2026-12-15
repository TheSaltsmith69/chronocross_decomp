#include "common.h"

INCLUDE_ASM("asm/ov_eff_mido2/nonmatchings/mido2_801C5E04", func_801C5E04);

s32 func_80029C68_b170(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b170() asm("func_8002E5B8");
extern s32 D_801C6674_b170 asm("D_801C6674");

void func_801C60E4(void) {
    func_80029C68_b170(&D_801C6674_b170);
    func_8002E5B8_b170();
}

void func_801C6110(void) {
}

INCLUDE_ASM("asm/ov_eff_mido2/nonmatchings/mido2_801C5E04", func_801C6118);

INCLUDE_ASM("asm/ov_eff_mido2/nonmatchings/mido2_801C5E04", func_801C6460);

s32 func_80029C94_b171(s32 *) asm("func_80029C94");
extern s32 D_801C6674_b171 asm("D_801C6674");

void func_801C65E0(void) {
    func_80029C94_b171(&D_801C6674_b171);
}
