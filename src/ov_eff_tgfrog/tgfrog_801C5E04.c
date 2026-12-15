#include "common.h"

INCLUDE_ASM("asm/ov_eff_tgfrog/nonmatchings/tgfrog_801C5E04", func_801C5E04);

s32 func_80029C68_b215(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b215() asm("func_8002E5B8");
s32 func_80033974_b215(s32, s32) asm("func_80033974");
s32 func_80041AEC_b215(s32) asm("func_80041AEC");
s32 func_80041F0C_b215(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b215(s32) asm("func_80041F6C");
s32 func_80041FD4_b215(s32) asm("func_80041FD4");
s32 func_80042004_b215(s32) asm("func_80042004");
s32 func_80042214_b215(s32) asm("func_80042214");
extern s32 D_801C66B4_b215 asm("D_801C66B4");
extern s32 D_801C66B8_b215 asm("D_801C66B8");

void func_801C5EB0(void) {
    s32 temp_v0;
    s32 temp_v0_2;

    func_80029C68_b215(&D_801C66B8_b215);
    temp_v0 = func_80041F0C_b215(0x25, 0x706D6F63);
    if (temp_v0 != 0) {
        temp_v0_2 = func_80033974_b215(func_80041F6C_b215(temp_v0), 0);
        D_801C66B4_b215 = temp_v0_2;
        func_80041AEC_b215(temp_v0_2);
        func_80042004_b215(D_801C66B4_b215);
        func_80041FD4_b215(D_801C66B4_b215);
        func_80042214_b215(D_801C66B4_b215);
    }
    func_8002E5B8_b215();
}

void func_801C5F40(void) {
}

INCLUDE_ASM("asm/ov_eff_tgfrog/nonmatchings/tgfrog_801C5E04", func_801C5F48);

INCLUDE_ASM("asm/ov_eff_tgfrog/nonmatchings/tgfrog_801C5E04", func_801C60B0);

s32 func_80029C94_b216(s32 *) asm("func_80029C94");
s32 func_8003D504_b216(s32) asm("func_8003D504");
s32 func_80041C0C_b216(s32) asm("func_80041C0C");
extern s32 D_801C66B4_b216 asm("D_801C66B4");
extern s32 D_801C66B8_b216 asm("D_801C66B8");

void func_801C6644(void) {
    if (D_801C66B4_b216 != 0) {
        func_80041C0C_b216(D_801C66B4_b216);
        func_8003D504_b216(D_801C66B4_b216);
        D_801C66B4_b216 = 0;
    }
    func_80029C94_b216(&D_801C66B8_b216);
}
