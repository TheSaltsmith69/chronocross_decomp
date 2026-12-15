#include "common.h"

INCLUDE_ASM("asm/ov_eff_hinsi/nonmatchings/hinsi_801C5E04", func_801C5E04);

s32 func_80029C68_b139(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b139() asm("func_8002E5B8");
u8 **func_800309D0_b139(s32) asm("func_800309D0");
extern s32 D_801C5F40_b139 asm("D_801C5F40");

void func_801C5EAC(void) {
    func_80029C68_b139(&D_801C5F40_b139);
    func_8002E5B8_b139();
    *(s16 *)((u8 *)(*func_800309D0_b139(0)) + 0x146) = 8;
}

void func_801C5EEC(void) {
}

s32 func_80029C94_b140(s32 *) asm("func_80029C94");
extern s32 D_801C5F40_b140 asm("D_801C5F40");

void func_801C5EF4(void) {
    func_80029C94_b140(&D_801C5F40_b140);
}
