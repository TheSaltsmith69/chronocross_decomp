#include "common.h"

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C64B4);

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C655C);

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C669C);

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C6954);

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C6C08);

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C6F44);

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C7200);

s32 func_8003B9A8_b159() asm("func_8003B9A8");
s32 func_80043B30_b159(u8 *) asm("func_80043B30");
extern u8 *D_801C7FF8_b159 asm("D_801C7FF8");

void func_801C7548(u8 *arg0) {
    if (!(func_8003B9A8_b159() & 0xFF)) {
        func_80043B30_b159(arg0);
        *(u16 *)(arg0 + 0x68) = (u16) *(u16 *)(D_801C7FF8_b159 + 0x68);
        *(u16 *)(arg0 + 0x6A) = (u16) *(u16 *)(D_801C7FF8_b159 + 0x6A);
        *(u16 *)(arg0 + 0x6C) = (u16) *(u16 *)(D_801C7FF8_b159 + 0x6C);
        *(s32 *)(arg0 + 0x74) = (s32) *(s32 *)(D_801C7FF8_b159 + 0x74);
        return;
    }
    func_80043B30_b159(arg0);
}

s32 func_80041F0C_b160(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b160(s32) asm("func_80041F6C");
s32 func_801C655C_b160(s32, s32, s32, s32, s32) asm("func_801C655C");

void func_801C75C4(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_v0;

    temp_s0 = func_80041F0C_b160(0x13, 0);
    temp_v0 = func_80041F0C_b160(0xE, arg0);
    if (temp_v0 != 0) {
        temp_s0_2 = func_80041F6C_b160(temp_v0);
        func_801C655C_b160(temp_s0_2, func_80041F6C_b160(temp_s0), 2, arg1, arg2);
    }
}

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C764C);

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C7848);

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C7B7C);

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C7D30);

s32 func_80029C94_b161(s32 *) asm("func_80029C94");
s32 func_8002C9C0_b161(s32 *) asm("func_8002C9C0");
extern s8 D_8006B43E_b161 asm("D_8006B43E");
extern u8 *D_801C7F10_b161 asm("D_801C7F10");
extern s32 D_801C7F18_b161 asm("D_801C7F18");
void func_801C7548_b161() asm("func_801C7548");

void func_801C7DB8(void) {
    func_80029C94_b161(&D_801C7F18_b161);
    if (D_801C7F10_b161 != NULL) {
        *(u16 *)(D_801C7F10_b161 + 0x12) = (u16) (*(u16 *)(D_801C7F10_b161 + 0x12) & 0xFFFE);
    }
    func_8002C9C0_b161(func_801C7548_b161);
    D_8006B43E_b161 = 1;
}
