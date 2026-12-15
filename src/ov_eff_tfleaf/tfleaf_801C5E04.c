#include "common.h"

INCLUDE_ASM("asm/ov_eff_tfleaf/nonmatchings/tfleaf_801C5E04", func_801C5E04);

s32 func_80029C68_b213(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b213() asm("func_8002E5B8");
s32 func_80033974_b213(s32, s32) asm("func_80033974");
s32 func_80041AEC_b213(s32) asm("func_80041AEC");
s32 func_80041F0C_b213(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b213(s32) asm("func_80041F6C");
s32 func_80041FD4_b213(s32) asm("func_80041FD4");
s32 func_80042004_b213(s32) asm("func_80042004");
s32 func_80042214_b213(s32) asm("func_80042214");
extern s32 D_801C6644_b213 asm("D_801C6644");
extern s32 D_801C6648_b213 asm("D_801C6648");

void func_801C5EF4(void) {
    s32 temp_v0;
    s32 temp_v0_2;

    func_80029C68_b213(&D_801C6648_b213);
    func_8002E5B8_b213();
    temp_v0 = func_80041F0C_b213(0x25, 0x65726874);
    if (temp_v0 != 0) {
        temp_v0_2 = func_80033974_b213(func_80041F6C_b213(temp_v0), 0);
        D_801C6644_b213 = temp_v0_2;
        func_80041AEC_b213(temp_v0_2);
        func_80042004_b213(D_801C6644_b213);
        func_80041FD4_b213(D_801C6644_b213);
        func_80042214_b213(D_801C6644_b213);
    }
}

s32 func_80029C94_b214(s32 *) asm("func_80029C94");
s32 func_8003D504_b214(s32) asm("func_8003D504");
s32 func_80041C0C_b214(s32) asm("func_80041C0C");
extern s32 D_801C6644_b214 asm("D_801C6644");
extern s32 D_801C6648_b214 asm("D_801C6648");

void func_801C5F84(void) {
    func_80029C94_b214(&D_801C6648_b214);
    if (D_801C6644_b214 != 0) {
        func_80041C0C_b214(D_801C6644_b214);
        func_8003D504_b214(D_801C6644_b214);
        D_801C6644_b214 = 0;
    }
}

void func_801C5FD8(void) {
}

INCLUDE_ASM("asm/ov_eff_tfleaf/nonmatchings/tfleaf_801C5E04", func_801C5FE0);

INCLUDE_ASM("asm/ov_eff_tfleaf/nonmatchings/tfleaf_801C5E04", func_801C6090);
