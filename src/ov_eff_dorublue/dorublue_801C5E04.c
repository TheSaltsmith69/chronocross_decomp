#include "common.h"

INCLUDE_ASM("asm/ov_eff_dorublue/nonmatchings/dorublue_801C5E04", func_801C5E04);

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b12(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_1C5FD8_b12() asm("func_801C5FD8");
void func_801C5F9C(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b12(4, func_801C6610_b13_1C5FD8_b12) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_dorublue/nonmatchings/dorublue_801C5E04", func_801C5FD8);

INCLUDE_ASM("asm/ov_eff_dorublue/nonmatchings/dorublue_801C5E04", func_801C6244);

s32 func_80029C68_b109(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b109() asm("func_8002E5B8");
u8 **func_800309D0_b109(s32) asm("func_800309D0");
s32 func_80041F0C_b109(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b109(s32) asm("func_80041F6C");
extern s32 D_801C7FAC_b109 asm("D_801C7FAC");
extern s32 D_801C7FB0_b109 asm("D_801C7FB0");
extern s32 D_801C7FB4_b109 asm("D_801C7FB4");

void func_801C6314(void) {
    s32 temp_v0;
    s32 temp_v0_2;

    func_80029C68_b109(&D_801C7FB4_b109);
    func_8002E5B8_b109();
    temp_v0 = func_80041F0C_b109(0xA, 0x3065696B);
    if (temp_v0 != 0) {
        D_801C7FAC_b109 = func_80041F6C_b109(temp_v0);
    }
    temp_v0_2 = func_80041F0C_b109(0xA, 0x3165696B);
    if (temp_v0_2 != 0) {
        D_801C7FB0_b109 = func_80041F6C_b109(temp_v0_2);
    }
    *(s16 *)((u8 *)(*func_800309D0_b109(0)) + 0x146) = 8;
}

void func_801C63A4(void) {
}

s32 func_80029C94_b110(s32 *) asm("func_80029C94");
extern s32 D_801C7FB4_b110 asm("D_801C7FB4");

void func_801C63AC(void) {
    func_80029C94_b110(&D_801C7FB4_b110);
}

INCLUDE_ASM("asm/ov_eff_dorublue/nonmatchings/dorublue_801C5E04", func_801C63D0);
