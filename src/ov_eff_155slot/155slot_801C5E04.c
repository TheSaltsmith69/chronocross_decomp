#include "common.h"

INCLUDE_ASM("asm/ov_eff_155slot/nonmatchings/155slot_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_155slot/nonmatchings/155slot_801C5E04", func_801C5F04);

INCLUDE_ASM("asm/ov_eff_155slot/nonmatchings/155slot_801C5E04", func_801C60E8);

INCLUDE_ASM("asm/ov_eff_155slot/nonmatchings/155slot_801C5E04", func_801C6178);

INCLUDE_ASM("asm/ov_eff_155slot/nonmatchings/155slot_801C5E04", func_801C62A0);

INCLUDE_ASM("asm/ov_eff_155slot/nonmatchings/155slot_801C5E04", func_801C6368);

s32 func_80029C94_b75(s32 *) asm("func_80029C94");
s32 func_8002C9C0_b75(s32 *) asm("func_8002C9C0");
u8 *func_8003099C_b75(s32, s32 *) asm("func_8003099C");
extern s32 D_801C6578_b75 asm("D_801C6578");
extern s32 D_801C65C0_b75 asm("D_801C65C0");
void func_801C60E8_b75() asm("func_801C60E8");
void func_801C6178_b75() asm("func_801C6178");

void func_801C6448(void) {
    s16 temp_s0;

    func_80029C94_b75(&D_801C6578_b75);
    func_8002C9C0_b75(func_801C60E8_b75);
    func_8002C9C0_b75(func_801C6178_b75);
    temp_s0 = *(u8 *)(u8 *)(&D_801C65C0_b75) | (*(u8 *)((u8 *)(&D_801C65C0_b75) + 1) * 8) | (*(u8 *)((u8 *)(&D_801C65C0_b75) + 2) << 6);
    *(s16 *)((u8 *)(func_8003099C_b75(0, &D_801C65C0_b75)) + 0x2A) = temp_s0;
}
