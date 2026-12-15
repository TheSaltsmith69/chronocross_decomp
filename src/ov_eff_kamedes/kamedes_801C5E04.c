#include "common.h"

INCLUDE_ASM("asm/ov_eff_kamedes/nonmatchings/kamedes_801C5E04", func_801C5E04);

s32 func_80029C68_b148(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b148() asm("func_8002E5B8");
u8 **func_800309D0_b148(s32) asm("func_800309D0");
extern s32 D_801C62B4_b148 asm("D_801C62B4");

void func_801C5EFC(void) {
    func_80029C68_b148(&D_801C62B4_b148);
    func_8002E5B8_b148();
    *(s16 *)((u8 *)(*func_800309D0_b148(0)) + 0x146) = 8;
}

void func_801C5F3C(void) {
}

INCLUDE_ASM("asm/ov_eff_kamedes/nonmatchings/kamedes_801C5E04", func_801C5F44);

INCLUDE_ASM("asm/ov_eff_kamedes/nonmatchings/kamedes_801C5E04", func_801C60CC);

s32 func_80029C94_b149(s32 *, s32) asm("func_80029C94");
u8 *func_800309D0_b149(s32) asm("func_800309D0");
extern s32 D_801C62B4_b149 asm("D_801C62B4");

void func_801C6268(void) {
    u8 *temp_v0;

    temp_v0 = func_800309D0_b149(0);
    *(s32 *)(temp_v0 + 0x14) = (s32) (*(s32 *)(temp_v0 + 0x14) & ~2);
    func_80029C94_b149(&D_801C62B4_b149, -3);
}
