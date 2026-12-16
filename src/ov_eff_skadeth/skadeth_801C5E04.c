#include "common.h"

INCLUDE_ASM("asm/ov_eff_skadeth/nonmatchings/skadeth_801C5E04", func_801C5E04);

u16 *func_8003C630_b6(s32, s32 *) asm("func_8003C630");
void func_801C5F7C_b6() asm("func_801C5F7C");
void func_801C5F40(s32 arg0, u8 *arg1)
{
  *func_8003C630_b6(4, func_801C5F7C_b6) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_skadeth/nonmatchings/skadeth_801C5E04", func_801C5F7C);

INCLUDE_ASM("asm/ov_eff_skadeth/nonmatchings/skadeth_801C5E04", func_801C61E8);

s32 func_80029C68_b199(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b199() asm("func_8002E5B8");
s32 func_80041F0C_b199(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b199(s32) asm("func_80041F6C");
extern s32 D_801C8B38_b199 asm("D_801C8B38");
extern s32 D_801C8B3C_b199 asm("D_801C8B3C");

void func_801C62B0(void) {
    s32 temp_v0;

    func_80029C68_b199(&D_801C8B3C_b199);
    func_8002E5B8_b199();
    temp_v0 = func_80041F0C_b199(0xA, 0x3065696B);
    if (temp_v0 != 0) {
        D_801C8B38_b199 = func_80041F6C_b199(temp_v0);
    }
}

void func_801C6304(void) {
}

s32 func_80029C94_b200(s32 *) asm("func_80029C94");
extern s32 D_801C8B3C_b200 asm("D_801C8B3C");

void func_801C630C(void) {
    func_80029C94_b200(&D_801C8B3C_b200);
}

INCLUDE_ASM("asm/ov_eff_skadeth/nonmatchings/skadeth_801C5E04", func_801C6330);

INCLUDE_ASM("asm/ov_eff_skadeth/nonmatchings/skadeth_801C5E04", func_801C7BF4);
