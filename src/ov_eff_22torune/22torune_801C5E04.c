#include "common.h"

INCLUDE_ASM("asm/ov_eff_22torune/nonmatchings/22torune_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_22torune/nonmatchings/22torune_801C5E04", func_801C5F54);

INCLUDE_ASM("asm/ov_eff_22torune/nonmatchings/22torune_801C5E04", func_801C6180);

INCLUDE_ASM("asm/ov_eff_22torune/nonmatchings/22torune_801C5E04", func_801C62C0);

INCLUDE_ASM("asm/ov_eff_22torune/nonmatchings/22torune_801C5E04", func_801C6578);

INCLUDE_ASM("asm/ov_eff_22torune/nonmatchings/22torune_801C5E04", func_801C682C);

INCLUDE_ASM("asm/ov_eff_22torune/nonmatchings/22torune_801C5E04", func_801C6B68);

INCLUDE_ASM("asm/ov_eff_22torune/nonmatchings/22torune_801C5E04", func_801C6E24);

s32 func_80041F0C_b78(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b78(s32) asm("func_80041F6C");
s32 func_801C6180_b78(s32, s32, s32, s32, s32) asm("func_801C6180");

void func_801C716C(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_v0;

    temp_s0 = func_80041F0C_b78(0x13, 0);
    temp_v0 = func_80041F0C_b78(0xE, arg0);
    if (temp_v0 != 0) {
        temp_s0_2 = func_80041F6C_b78(temp_v0);
        func_801C6180_b78(temp_s0_2, func_80041F6C_b78(temp_s0), 2, arg1, arg2);
    }
}

s32 func_80029C68_b79(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b79() asm("func_8002E5B8");
extern s32 D_801C72C0_b79 asm("D_801C72C0");

void func_801C71F4(void) {
    func_80029C68_b79(&D_801C72C0_b79);
    func_8002E5B8_b79();
}

INCLUDE_ASM("asm/ov_eff_22torune/nonmatchings/22torune_801C5E04", func_801C7220);

s32 func_80029C94_b80(s32 *) asm("func_80029C94");
extern s32 D_801C72C0_b80 asm("D_801C72C0");

void func_801C7230(void) {
    func_80029C94_b80(&D_801C72C0_b80);
}

INCLUDE_ASM("asm/ov_eff_22torune/nonmatchings/22torune_801C5E04", func_801C7254);
