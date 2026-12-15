#include "common.h"

INCLUDE_ASM("asm/ov_eff_bgchng/nonmatchings/bgchng_801C5E04", func_801C5E04);

s32 func_80029C68_b101(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b101() asm("func_8002E5B8");
extern s8 D_8006B43E_b101 asm("D_8006B43E");
extern s32 D_801C6158_b101 asm("D_801C6158");

void func_801C60B4(void) {
    D_8006B43E_b101 = 0;
    func_80029C68_b101(&D_801C6158_b101);
    func_8002E5B8_b101();
}

void func_801C60E8(void) {
}

s32 func_80029C94_b102(s32 *) asm("func_80029C94");
extern s8 D_8006B43E_b102 asm("D_8006B43E");
extern s32 D_801C6158_b102 asm("D_801C6158");

void func_801C60F0(void) {
    func_80029C94_b102(&D_801C6158_b102);
    D_8006B43E_b102 = 1;
}
