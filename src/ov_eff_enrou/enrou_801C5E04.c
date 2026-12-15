#include "common.h"

INCLUDE_ASM("asm/ov_eff_enrou/nonmatchings/enrou_801C5E04", func_801C5E04);

s32 func_80029C68_b114(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b114() asm("func_8002E5B8");
s32 func_80033974_b114(s32, s32) asm("func_80033974");
s32 func_80041AEC_b114(s32) asm("func_80041AEC");
s32 func_80041F0C_b114(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b114(s32) asm("func_80041F6C");
s32 func_80041FD4_b114(s32) asm("func_80041FD4");
s32 func_80042004_b114(s32) asm("func_80042004");
s32 func_80042214_b114(s32) asm("func_80042214");
extern s32 D_801C61D4_b114 asm("D_801C61D4");
extern s32 D_801C61D8_b114 asm("D_801C61D8");

void func_801C5F30(void) {
    s32 temp_v0;
    s32 temp_v0_2;

    func_80029C68_b114(&D_801C61D8_b114);
    func_8002E5B8_b114();
    temp_v0 = func_80041F0C_b114(0x25, 0x65726874);
    if (temp_v0 != 0) {
        temp_v0_2 = func_80033974_b114(func_80041F6C_b114(temp_v0), 0);
        D_801C61D4_b114 = temp_v0_2;
        func_80041AEC_b114(temp_v0_2);
        func_80042004_b114(D_801C61D4_b114);
        func_80041FD4_b114(D_801C61D4_b114);
        func_80042214_b114(D_801C61D4_b114);
    }
}

s32 func_80029C94_b115(s32 *) asm("func_80029C94");
s32 func_8003D504_b115(s32) asm("func_8003D504");
s32 func_80041C0C_b115(s32) asm("func_80041C0C");
extern s32 D_801C61D4_b115 asm("D_801C61D4");
extern s32 D_801C61D8_b115 asm("D_801C61D8");

void func_801C5FC0(void) {
    func_80029C94_b115(&D_801C61D8_b115);
    if (D_801C61D4_b115 != 0) {
        func_80041C0C_b115(D_801C61D4_b115);
        func_8003D504_b115(D_801C61D4_b115);
        D_801C61D4_b115 = 0;
    }
}

void func_801C6014(void) {
}

INCLUDE_ASM("asm/ov_eff_enrou/nonmatchings/enrou_801C5E04", func_801C601C);

INCLUDE_ASM("asm/ov_eff_enrou/nonmatchings/enrou_801C5E04", func_801C60E4);
