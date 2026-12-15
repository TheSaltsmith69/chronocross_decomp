#include "common.h"

INCLUDE_ASM("asm/ov_eff_hebi/nonmatchings/hebi_801C5E04", func_801C5E04);

s32 func_80029C68_b132(s32 *) asm("func_80029C68");
s32 func_8002A228_b132(s32) asm("func_8002A228");
s32 func_8003D8F4_b132(s32, s32, s32) asm("func_8003D8F4");
s32 func_80044924_b132(s32) asm("func_80044924");
s32 func_8004582C_b132(s32) asm("func_8004582C");
s32 func_80045F14_b132(s32, s32, s32) asm("func_80045F14");
s32 func_800BA164_b132(s32) asm("func_800BA164");
extern s32 D_801C61C4_b132 asm("D_801C61C4");
extern s32 D_801C61C8_b132 asm("D_801C61C8");

void func_801C5F0C(void) {
    s32 temp_v0;

    func_800BA164_b132(1);
    func_8004582C_b132(0xB);
    temp_v0 = func_8003D8F4_b132(func_80044924_b132(8), 1, 1);
    D_801C61C4_b132 = temp_v0;
    func_80045F14_b132(8, temp_v0, 0);
    func_80029C68_b132(&D_801C61C8_b132);
    func_8002A228_b132(0x74696E69);
}

s32 func_8002E5B8_b133() asm("func_8002E5B8");
s32 func_8003D504_b133(s32) asm("func_8003D504");
s32 func_80044DD4_b133() asm("func_80044DD4");
s32 func_8004AC00_b133(s32, s32) asm("func_8004AC00");
extern s32 D_801C61C4_b133 asm("D_801C61C4");

void func_801C5F7C(void) {
    if ((D_801C61C4_b133 != 0) && (func_80044DD4_b133() == 0)) {
        func_8004AC00_b133(D_801C61C4_b133, 1);
        func_8002E5B8_b133();
        func_8003D504_b133(D_801C61C4_b133);
        D_801C61C4_b133 = 0;
    }
}

INCLUDE_ASM("asm/ov_eff_hebi/nonmatchings/hebi_801C5E04", func_801C5FDC);

INCLUDE_ASM("asm/ov_eff_hebi/nonmatchings/hebi_801C5E04", func_801C60A4);

s32 func_80029C94_b134(s32 *) asm("func_80029C94");
extern s32 D_801C61C8_b134 asm("D_801C61C8");

void func_801C616C(void) {
    func_80029C94_b134(&D_801C61C8_b134);
}
