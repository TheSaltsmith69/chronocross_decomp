#include "common.h"

INCLUDE_ASM("asm/ov_eff_sfin/nonmatchings/sfin_801C5E04", func_801C5E04);

u16 *func_8003C630_b5(s32, s32 *) asm("func_8003C630");
void func_801C5F40_b5() asm("func_801C5F40");
void func_801C5F04(s32 arg0, u8 *arg1)
{
  *func_8003C630_b5(4, func_801C5F40_b5) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_sfin/nonmatchings/sfin_801C5E04", func_801C5F40);

INCLUDE_ASM("asm/ov_eff_sfin/nonmatchings/sfin_801C5E04", func_801C61AC);

s32 func_80029C68_b195(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b195() asm("func_8002E5B8");
u8 **func_800309D0_b195(s32) asm("func_800309D0");
s32 func_80041F0C_b195(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b195(s32) asm("func_80041F6C");
extern s32 D_801C7E84_b195 asm("D_801C7E84");
extern s32 D_801C7E88_b195 asm("D_801C7E88");

void func_801C6268(void) {
    s32 temp_v0;

    func_80029C68_b195(&D_801C7E88_b195);
    func_8002E5B8_b195();
    temp_v0 = func_80041F0C_b195(0xA, 0x3065696B);
    if (temp_v0 != 0) {
        D_801C7E84_b195 = func_80041F6C_b195(temp_v0);
    }
    *(s16 *)((u8 *)(*func_800309D0_b195(0)) + 0x146) = 8;
}

void func_801C62D0(void) {
}

s32 func_80029C94_b196(s32 *) asm("func_80029C94");
extern s32 D_801C7E88_b196 asm("D_801C7E88");

void func_801C62D8(void) {
    func_80029C94_b196(&D_801C7E88_b196);
}

INCLUDE_ASM("asm/ov_eff_sfin/nonmatchings/sfin_801C5E04", func_801C62FC);
