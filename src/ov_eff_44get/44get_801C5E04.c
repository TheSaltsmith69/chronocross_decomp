#include "common.h"

INCLUDE_ASM("asm/ov_eff_44get/nonmatchings/44get_801C5E04", func_801C5E04);

extern s32 D_801C6A84_b95 asm("D_801C6A84");
extern s32 D_801C6A88_b95 asm("D_801C6A88");
extern s32 D_801C6AA0_b95 asm("D_801C6AA0");

void func_801C5EF8(u8 *arg0) {
    D_801C6A88_b95 = 0x180;
    D_801C6AA0_b95 = (s32) *(s16 *)(arg0 + 8);
    D_801C6A84_b95 = (s32) *(s16 *)(arg0 + 4);
}

extern s32 D_801C6A78_b96 asm("D_801C6A78");
extern s32 D_801C6A7C_b96 asm("D_801C6A7C");
extern s32 D_801C6A80_b96 asm("D_801C6A80");
extern s32 D_801C6A84_b96 asm("D_801C6A84");
extern s32 D_801C6A88_b96 asm("D_801C6A88");

void func_801C5F20(u8 *arg0) {
    D_801C6A88_b96 = 0x181;
    D_801C6A80_b96 = (s32) *(s16 *)(arg0 + 0xE);
    D_801C6A78_b96 = (s32) *(s16 *)(arg0 + 0xC);
    D_801C6A7C_b96 = (s32) *(s16 *)(arg0 + 0x10);
    D_801C6A84_b96 = (s32) *(s16 *)(arg0 + 4);
}

extern s32 D_801C6A84_b97 asm("D_801C6A84");
extern s32 D_801C6A88_b97 asm("D_801C6A88");

void func_801C5F60(u8 *arg0) {
    D_801C6A88_b97 = 0x182;
    D_801C6A84_b97 = (s32) *(s16 *)(arg0 + 4);
}

s32 func_80029C68_b98(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b98() asm("func_8002E5B8");
extern s32 D_801C6A0C_b98 asm("D_801C6A0C");
extern s32 D_801C6A6C_b98 asm("D_801C6A6C");
extern s32 D_801C6A70_b98 asm("D_801C6A70");
extern s32 D_801C6A74_b98 asm("D_801C6A74");

void func_801C5F7C(void) {
    D_801C6A6C_b98 = 0;
    D_801C6A70_b98 = 0;
    D_801C6A74_b98 = 0;
    func_80029C68_b98(&D_801C6A0C_b98);
    func_8002E5B8_b98();
}

INCLUDE_ASM("asm/ov_eff_44get/nonmatchings/44get_801C5E04", func_801C5FC0);

INCLUDE_ASM("asm/ov_eff_44get/nonmatchings/44get_801C5E04", func_801C632C);

INCLUDE_ASM("asm/ov_eff_44get/nonmatchings/44get_801C5E04", func_801C6380);

INCLUDE_ASM("asm/ov_eff_44get/nonmatchings/44get_801C5E04", func_801C6410);

INCLUDE_ASM("asm/ov_eff_44get/nonmatchings/44get_801C5E04", func_801C6924);
