#include "common.h"

INCLUDE_ASM("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", func_801C5E04);

s32 func_8003D8F4_b150(s32, s32, s32) asm("func_8003D8F4");
s32 func_80044924_b150(s32) asm("func_80044924");
s32 func_8004582C_b150(s32) asm("func_8004582C");
s32 func_80045F14_b150(s32, s32, s32) asm("func_80045F14");
extern s32 D_801C6974_b150 asm("D_801C6974");
extern s32 D_801C6994_b150 asm("D_801C6994");

void func_801C5FD0(s32 arg0) {
    s32 temp_s0;
    s32 temp_v0;

    func_8004582C_b150(0xE);
    temp_s0 = (arg0 * 3) + 0xC3;
    temp_v0 = func_8003D8F4_b150(func_80044924_b150(temp_s0), 1, 6);
    D_801C6994_b150 = temp_v0;
    func_80045F14_b150(temp_s0, temp_v0, 0);
    D_801C6974_b150 = 1;
}

s32 func_80094140_b151(u8 *) asm("func_80094140");
s32 func_80094318_b151(u8 *) asm("func_80094318");
s32 func_80094C38_b151(s32) asm("func_80094C38");
u8 *func_800954BC_b151(s32, s32) asm("func_800954BC");
s32 func_80096120_b151(u8 *) asm("func_80096120");
s32 func_800961A4_b151(u8 *, s32) asm("func_800961A4");
s32 func_800961E4_b151(u8 *, s32, s32, s32, s32) asm("func_800961E4");
s32 func_80096238_b151(u8 *, s32, s32) asm("func_80096238");
s32 func_80096354_b151(u8 *, s32) asm("func_80096354");
s32 func_8009635C_b151(u8 *, s32, s32) asm("func_8009635C");
s32 func_80096888_b151(u8 *) asm("func_80096888");
extern s32 D_801C6974_b151 asm("D_801C6974");
extern u8 *D_801C6990_b151 asm("D_801C6990");
extern s32 D_801C6994_b151 asm("D_801C6994");

void func_801C6048(void) {
    u8 *temp_v0;

    func_80094C38_b151(D_801C6994_b151);
    temp_v0 = func_800954BC_b151(D_801C6994_b151, 0);
    D_801C6990_b151 = temp_v0;
    func_800961E4_b151(temp_v0, 1, 0, 0x200, 0x100);
    func_80096238_b151(D_801C6990_b151, 0x100, 0xEC);
    func_80096354_b151(D_801C6990_b151, 0x40);
    func_80096120_b151(D_801C6990_b151);
    func_800961A4_b151(D_801C6990_b151, 0x200);
    func_8009635C_b151(D_801C6990_b151, 0xD, 0);
    func_80094140_b151(D_801C6990_b151);
    func_80094318_b151(D_801C6990_b151);
    func_80096888_b151(D_801C6990_b151);
    D_801C6974_b151 = 1;
    *(s16 *)(D_801C6990_b151 + 0x2A) = 0x40;
}

s32 func_8003D504_b152(s32) asm("func_8003D504");
s32 func_80095578_b152(s32) asm("func_80095578");
extern s32 D_801C6974_b152 asm("D_801C6974");
extern s32 D_801C6990_b152 asm("D_801C6990");
extern s32 D_801C6994_b152 asm("D_801C6994");

void func_801C6124(void) {
    if (D_801C6974_b152 != 0) {
        func_80095578_b152(D_801C6990_b152);
        func_8003D504_b152(D_801C6994_b152);
    }
    D_801C6974_b152 = 0;
}

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C687C);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6888);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6894);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C68A0);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C68AC);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C68B0);

INCLUDE_ASM("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", func_801C6174);

INCLUDE_ASM("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", func_801C6328);

s32 func_800204B4_b153() asm("func_800204B4");
s32 func_80029C94_b153(s32 *) asm("func_80029C94");
u8 **func_8003099C_b153(s32) asm("func_8003099C");
s32 func_8003D504_b153(s32) asm("func_8003D504");
s32 func_800962C4_b153(u8 *, s32, s32) asm("func_800962C4");
s32 func_8009635C_b153(u8 *, s32, s32) asm("func_8009635C");
s32 func_80096888_b153(u8 *) asm("func_80096888");
s32 func_80097800_b153(u8 *) asm("func_80097800");
extern s8 D_8006B43E_b153 asm("D_8006B43E");
extern s32 D_801C68D8_b153 asm("D_801C68D8");
extern s32 D_801C68DC_b153 asm("D_801C68DC");
extern u8 **D_801C698C_b153 asm("D_801C698C");

void func_801C67E0(void) {
    u8 *temp_s1;
    u8 **temp_v0;

    if (D_801C68D8_b153 != 0) {
        func_8003D504_b153(D_801C68D8_b153);
    }
    temp_v0 = func_8003099C_b153(0);
    temp_s1 = *temp_v0;
    D_801C698C_b153 = temp_v0;
    func_80097800_b153(temp_s1);
    func_8009635C_b153(temp_s1, 1, 0x14);
    func_80096888_b153(temp_s1);
    func_800962C4_b153(temp_s1, 3, 1);
    func_800204B4_b153();
    *(s16 *)(temp_s1 + 0x22) = 1;
    func_80029C94_b153(&D_801C68DC_b153);
    D_8006B43E_b153 = 1;
}

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C68D8);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C68DC);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C696C);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6970);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6974);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6978);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C697C);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6980);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6984);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C698C);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6990);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6994);
