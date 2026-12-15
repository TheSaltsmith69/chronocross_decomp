#include "common.h"

INCLUDE_ASM("asm/ov_eff_14bar/nonmatchings/14bar_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_14bar/nonmatchings/14bar_801C5E04", func_801C5ECC);

INCLUDE_ASM("asm/ov_eff_14bar/nonmatchings/14bar_801C5E04", func_801C6004);

s32 func_80029C68_b73(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b73() asm("func_8002E5B8");
extern s32 D_801C6304_b73 asm("D_801C6304");
extern s32 D_801C634C_b73 asm("D_801C634C");
extern s32 D_801C6394_b73 asm("D_801C6394");

void func_801C60D4(void) {
    D_801C634C_b73 = 0;
    D_801C6394_b73 = 0;
    func_80029C68_b73(&D_801C6304_b73);
    func_8002E5B8_b73();
}

INCLUDE_ASM("asm/ov_eff_14bar/nonmatchings/14bar_801C5E04", func_801C6110);

INCLUDE_ASM("asm/ov_eff_14bar/nonmatchings/14bar_801C5E04", func_801C61F0);

INCLUDE_ASM("asm/ov_eff_14bar/nonmatchings/14bar_801C5E04", func_801C6290);

s32 func_80029C94_b74(s32 *) asm("func_80029C94");
extern s32 D_801C6304_b74 asm("D_801C6304");

void func_801C62B0(void) {
    func_80029C94_b74(&D_801C6304_b74);
}
