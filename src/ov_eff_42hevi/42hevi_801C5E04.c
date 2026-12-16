#include "common.h"

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C610C);

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C624C);

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C6504);

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C67B8);

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C6AF4);

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C6DB0);

s32 func_80041F0C_b90(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b90(s32) asm("func_80041F6C");
s32 func_801C610C_b90(s32, s32, s32, s32, s32) asm("func_801C610C");

void func_801C70F8(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_v0;

    temp_s0 = func_80041F0C_b90(0x13, 0);
    temp_v0 = func_80041F0C_b90(0xE, arg0);
    if (temp_v0 != 0) {
        temp_s0_2 = func_80041F6C_b90(temp_v0);
        func_801C610C_b90(temp_s0_2, func_80041F6C_b90(temp_s0), 2, arg1, arg2);
    }
}

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C7180);

s32 func_80043B30_b91() asm("func_80043B30");
extern u8 *D_801C7DFC_b91 asm("D_801C7DFC");

void func_801C734C(u8 *arg0) {
    func_80043B30_b91();
    *(u16 *)(arg0 + 0x68) = (u16) *(u16 *)(D_801C7DFC_b91 + 0x68);
    *(u16 *)(arg0 + 0x6A) = (u16) *(u16 *)(D_801C7DFC_b91 + 0x6A);
    *(u16 *)(arg0 + 0x6C) = (u16) *(u16 *)(D_801C7DFC_b91 + 0x6C);
    *(s32 *)(arg0 + 0x74) = (s32) *(s32 *)(D_801C7DFC_b91 + 0x74);
}

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C73AC);

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C7500);

u8 *func_8003C630_b28(s32, s32 *) asm("func_8003C630");
void func_801C7780_b28() asm("func_801C7780");

void func_801C7738(s32 arg0, u8 *arg1) {
    u8 *temp_v0;

    temp_v0 = func_8003C630_b28(4, func_801C7780_b28);
    *(u16 *)temp_v0 = (u16) *(u16 *)(arg1 + 4);
    *(u16 *)(temp_v0 + 2) = (u16) *(u16 *)(arg1 + 4);
}

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C7780);

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C79FC);

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C7C38);
