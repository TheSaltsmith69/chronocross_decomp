#include "common.h"

INCLUDE_ASM("asm/ov_eff_dorured/nonmatchings/dorured_801C5E04", func_801C5E04);

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b10(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_1C5FD0_b10() asm("func_801C5FD0");
void func_801C5F94(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b10(4, func_801C6610_b13_1C5FD0_b10) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_dorured/nonmatchings/dorured_801C5E04", func_801C5FD0);

INCLUDE_ASM("asm/ov_eff_dorured/nonmatchings/dorured_801C5E04", func_801C623C);

s32 func_80029C68_b111(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b111() asm("func_8002E5B8");
u8 **func_800309D0_b111(s32) asm("func_800309D0");
s32 func_80041F0C_b111(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b111(s32) asm("func_80041F6C");
extern s32 D_801C892C_b111 asm("D_801C892C");
extern s32 D_801C8930_b111 asm("D_801C8930");
extern s32 D_801C8934_b111 asm("D_801C8934");

void func_801C635C(void) {
    s32 temp_v0;
    s32 temp_v0_2;

    func_80029C68_b111(&D_801C8934_b111);
    func_8002E5B8_b111();
    temp_v0 = func_80041F0C_b111(0xA, 0x3065696B);
    if (temp_v0 != 0) {
        D_801C892C_b111 = func_80041F6C_b111(temp_v0);
    }
    temp_v0_2 = func_80041F0C_b111(0xA, 0x3165696B);
    if (temp_v0_2 != 0) {
        D_801C8930_b111 = func_80041F6C_b111(temp_v0_2);
    }
    *(s16 *)((u8 *)(*func_800309D0_b111(0)) + 0x146) = 8;
}

void func_801C63EC(void) {
}

s32 func_80029C94_b112(s32 *) asm("func_80029C94");
extern s32 D_801C8934_b112 asm("D_801C8934");

void func_801C63F4(void) {
    func_80029C94_b112(&D_801C8934_b112);
}

INCLUDE_ASM("asm/ov_eff_dorured/nonmatchings/dorured_801C5E04", func_801C6418);

INCLUDE_ASM("asm/ov_eff_dorured/nonmatchings/dorured_801C5E04", func_801C6964);
