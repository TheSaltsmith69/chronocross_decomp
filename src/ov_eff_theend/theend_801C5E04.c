#include "common.h"

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C5E04);

s32 func_8003D504_b219(u8 *) asm("func_8003D504");

void func_801C5EF8(u8 *arg0) {
    func_8003D504_b219(*(u8 **)(arg0 + 4));
    func_8003D504_b219(arg0);
}

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C5F2C);

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C61C8);

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C66AC);

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C6800);

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C6980);

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C69A4);

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C6A24);

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C6ADC);

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C6E54);

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C71F8);

extern s32 D_801C7E5C_b220 asm("D_801C7E5C");

void func_801C7680(u8 *arg0) {
    *(u16 *)(u8 *)(&D_801C7E5C_b220) = (u16) *(u16 *)(arg0 + 8);
    *(u16 *)((u8 *)(&D_801C7E5C_b220) + 2) = (u16) *(u16 *)(arg0 + 0xA);
    *(u16 *)((u8 *)(&D_801C7E5C_b220) + 4) = (u16) *(u16 *)(arg0 + 0xC);
}

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C76A4);

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C780C);

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C7910);

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C7ADC);

s32 func_80029C94_b221(s32 *) asm("func_80029C94");
s32 func_801C5EF8_b221(s32) asm("func_801C5EF8");
extern s32 D_801C7DF4_b221 asm("D_801C7DF4");
extern s32 D_801C7FD4_b221 asm("D_801C7FD4");
extern u8 *D_801C7FD8_b221 asm("D_801C7FD8");

void func_801C7D64(void) {
    func_801C5EF8_b221(D_801C7FD4_b221);
    *(s16 *)(D_801C7FD8_b221 + 0x12) = 0;
    func_80029C94_b221(&D_801C7DF4_b221);
}
