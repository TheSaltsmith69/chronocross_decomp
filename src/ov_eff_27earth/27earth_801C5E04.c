#include "common.h"

INCLUDE_ASM("asm/ov_eff_27earth/nonmatchings/27earth_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_27earth/nonmatchings/27earth_801C5E04", func_801C5E9C);

INCLUDE_ASM("asm/ov_eff_27earth/nonmatchings/27earth_801C5E04", func_801C5EF4);

INCLUDE_ASM("asm/ov_eff_27earth/nonmatchings/27earth_801C5E04", func_801C6000);

INCLUDE_ASM("asm/ov_eff_27earth/nonmatchings/27earth_801C5E04", func_801C60D4);

u8 *func_80030814_b83(s32, s32) asm("func_80030814");
u8 *func_80041F6C_b83() asm("func_80041F6C");

void func_801C6128(void) {
    *(s8 *)((u8 *)(func_80030814_b83(*(s32 *)((u8 *)(func_80041F6C_b83()) + 0x14), 0x39)) + 2) = 0;
}

INCLUDE_ASM("asm/ov_eff_27earth/nonmatchings/27earth_801C5E04", func_801C6158);

INCLUDE_ASM("asm/ov_eff_27earth/nonmatchings/27earth_801C5E04", func_801C6260);

void func_801C6274(void) {
}
