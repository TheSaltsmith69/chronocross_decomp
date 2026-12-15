#include "common.h"

INCLUDE_ASM("asm/ov_eff_muteki/nonmatchings/muteki_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_muteki/nonmatchings/muteki_801C5E04", func_801C5EB4);

u8 *func_80033D80_b180(s32, s32 *) asm("func_80033D80");
void func_801C5EB4_b180() asm("func_801C5EB4");

void func_801C5F88(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = func_80033D80_b180(0x14, func_801C5EB4_b180);
    if (temp_v0 != NULL) {
        *(s32 *)(temp_v0 + 8) = 0;
        *(u16 *)temp_v0 = (u16) *(u16 *)(arg0 + 8);
        *(u16 *)(temp_v0 + 2) = (u16) *(u16 *)(arg0 + 0xA);
        *(u16 *)(temp_v0 + 4) = (u16) *(u16 *)(arg0 + 0xC);
        *(u16 *)(temp_v0 + 6) = (u16) *(u16 *)(arg0 + 0xE);
        *(u8 *)(temp_v0 + 0x10) = (u8) *(u8 *)(arg0 + 0x10);
        *(u8 *)(temp_v0 + 0x11) = (u8) *(u8 *)(arg0 + 0x12);
        *(u8 *)(temp_v0 + 0x12) = (u8) *(u8 *)(arg0 + 0x14);
        *(s32 *)(temp_v0 + 0xC) = (s32) *(s16 *)(arg0 + 4);
    }
}

s32 func_80029C68_b181(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b181() asm("func_8002E5B8");
u8 *func_8003099C_b181(s32) asm("func_8003099C");
s32 func_8009B0D8_b181(s32, s32, u8) asm("func_8009B0D8");
s32 func_800B4058_b181(s32) asm("func_800B4058");
s32 func_800B417C_b181() asm("func_800B417C");
extern s32 D_801C6398_b181 asm("D_801C6398");
extern u8 *D_801C63D8_b181 asm("D_801C63D8");

void func_801C6028(void) {
    u8 *temp_v0;

    func_80029C68_b181(&D_801C6398_b181);
    func_8002E5B8_b181();
    func_800B4058_b181(1);
    func_800B417C_b181();
    temp_v0 = func_8003099C_b181(0);
    D_801C63D8_b181 = temp_v0;
    *(s16 *)(temp_v0 + 0xC) = 0x80;
    func_8009B0D8_b181(*(s32 *)temp_v0, 0x80, *(u8 *)(temp_v0 + 0x1A));
}

void func_801C608C(void) {
}

s32 func_80029C94_b182(s32 *) asm("func_80029C94");
s32 func_800B409C_b182() asm("func_800B409C");
extern s32 D_801C6398_b182 asm("D_801C6398");

void func_801C6094(void) {
    func_80029C94_b182(&D_801C6398_b182);
    func_800B409C_b182();
}

INCLUDE_ASM("asm/ov_eff_muteki/nonmatchings/muteki_801C5E04", func_801C60C0);
