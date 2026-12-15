#include "common.h"

INCLUDE_ASM("asm/ov_eff_tunico/nonmatchings/tunico_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_tunico/nonmatchings/tunico_801C5E04", func_801C5EB0);

INCLUDE_ASM("asm/ov_eff_tunico/nonmatchings/tunico_801C5E04", func_801C5F1C);

INCLUDE_ASM("asm/ov_eff_tunico/nonmatchings/tunico_801C5E04", func_801C5F88);

void func_801C61FC(void) {
}

INCLUDE_ASM("asm/ov_eff_tunico/nonmatchings/tunico_801C5E04", func_801C6204);

INCLUDE_ASM("asm/ov_eff_tunico/nonmatchings/tunico_801C5E04", func_801C629C);

s32 func_80029C94_b224(s32 *) asm("func_80029C94");
s32 func_800308F8_b224(s32) asm("func_800308F8");
s32 func_80030904_b224(s32) asm("func_80030904");
s32 func_8003D504_b224(s32) asm("func_8003D504");
s32 func_80041C0C_b224(s32) asm("func_80041C0C");
extern s32 D_801C68C4_b224 asm("D_801C68C4");
extern s32 D_801C68D0_b224 asm("D_801C68D0");
extern s32 D_801C6F10_b224 asm("D_801C6F10");
extern s32 D_801C6F14_b224 asm("D_801C6F14");

void func_801C6830(void) {
    func_80029C94_b224(&D_801C68D0_b224);
    if (D_801C68C4_b224 != 0) {
        func_80041C0C_b224(D_801C68C4_b224);
        func_8003D504_b224(D_801C68C4_b224);
        D_801C68C4_b224 = 0;
    }
    func_800308F8_b224(D_801C6F14_b224);
    func_80030904_b224(D_801C6F10_b224);
}
