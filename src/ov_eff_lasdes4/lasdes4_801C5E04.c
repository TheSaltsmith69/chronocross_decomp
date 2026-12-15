#include "common.h"

INCLUDE_ASM("asm/ov_eff_lasdes4/nonmatchings/lasdes4_801C5E04", func_801C5E04);

s32 func_80029C68_b167(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b167() asm("func_8002E5B8");
u8 **func_800309D0_b167(s32) asm("func_800309D0");
extern s32 D_801C5F40_b167 asm("D_801C5F40");

void func_801C5EAC(void) {
    func_80029C68_b167(&D_801C5F40_b167);
    func_8002E5B8_b167();
    *(s16 *)((u8 *)(*func_800309D0_b167(0)) + 0x146) = 0;
}

void func_801C5EEC(void) {
}

s32 func_80029C94_b168(s32 *) asm("func_80029C94");
extern s32 D_801C5F40_b168 asm("D_801C5F40");

void func_801C5EF4(void) {
    func_80029C94_b168(&D_801C5F40_b168);
}
