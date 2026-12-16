#include "common.h"

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D2804);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D2C1C);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D3034);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D344C);

s32 VSync_b58(s32) asm("VSync");
extern s32 D_801DFD14_b58 asm("D_801DFD14");
extern s32 D_801DFD18_b58 asm("D_801DFD18");

void func_801D3540(void) {
    D_801DFD14_b58 = VSync_b58(1) - D_801DFD18_b58;
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D3570);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D37F0);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D391C);

s32 func_800DCA30_b59(s32) asm("func_800DCA30");
s32 func_801D391C_b59(s32, s32, s32) asm("func_801D391C");

s32 func_801D3A78(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = 0;
    do {
        if (func_800DCA30_b59(var_s0) != 0) {
            var_s1 += func_801D391C_b59(var_s0, arg0, arg1);
        }
        var_s0 += 1;
    } while (var_s0 < 0x2C);
    return var_s1;
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D3AEC);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D3B2C);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D3B70);

s32 func_801D3B2C_b60() asm("func_801D3B2C");
extern s32 D_801DFFC0_b60 asm("D_801DFFC0");

s32 func_801D3B9C(s32 arg0) {
    return *(s16 *)((u8 *)(((func_801D3B2C_b60() * 0x10) + D_801DFFC0_b60)) + 8) * arg0;
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D3BE0);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D3C4C);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D3CC0);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D3E6C);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D3EFC);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D3F80);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D4200);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DF448);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D4408);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D4884);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D4BEC);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D4CF0);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DF458);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D53DC);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D6230);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D65C4);

s32 VSync_b61(s32) asm("VSync");
extern s32 D_801DFD50_b61 asm("D_801DFD50");
extern s32 D_801DFD54_b61 asm("D_801DFD54");

void func_801D66B8(void) {
    D_801DFD50_b61 = VSync_b61(1) - D_801DFD54_b61;
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D66E8);

s32 func_8003D8F4_b62(s32, s32, s32) asm("func_8003D8F4");
s32 func_80044924_b62(s32) asm("func_80044924");
s32 func_80044EE0_b62(s32) asm("func_80044EE0");
s32 func_8004582C_b62(s32) asm("func_8004582C");
s32 func_80045F14_b62(s32, s32, s32) asm("func_80045F14");
extern s32 D_800E21EC_b62 asm("D_800E21EC");
extern s32 D_801DFD70_b62 asm("D_801DFD70");
extern s32 D_801E00A0_b62 asm("D_801E00A0");
extern s32 D_801E00A4_b62 asm("D_801E00A4");
extern s32 D_801E00A8_b62 asm("D_801E00A8");
extern s32 D_801E00B0_b62 asm("D_801E00B0");
extern s32 D_801E01BC_b62 asm("D_801E01BC");
extern s32 D_801E01C0_b62 asm("D_801E01C0");
extern s32 D_801E01C4_b62 asm("D_801E01C4");
extern s32 D_801E01C8_b62 asm("D_801E01C8");
extern s32 D_801E01CC_b62 asm("D_801E01CC");

void func_801D69A8(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;

    D_801E01C4_b62 = func_8003D8F4_b62(0x180, 0, 6);
    D_801E01C0_b62 = func_8003D8F4_b62(0x180, 0, 6);
    D_801E01BC_b62 = func_8003D8F4_b62(0xC0, 0, 6);
    func_8004582C_b62(9);
    temp_v0 = func_8003D8F4_b62(func_80044924_b62(6), 0, 6);
    D_801E01C8_b62 = temp_v0;
    func_80045F14_b62(6, temp_v0, 0);
    temp_v0_2 = func_8003D8F4_b62(func_80044924_b62(7), 0, 6);
    D_801E01CC_b62 = temp_v0_2;
    func_80045F14_b62(7, temp_v0_2, 0);
    temp_v0_3 = func_8003D8F4_b62(func_80044924_b62(0xC2), 0, 6);
    D_801E00A0_b62 = temp_v0_3;
    func_80045F14_b62(0xC2, temp_v0_3, 0);
    func_80044EE0_b62(0);
    D_801DFD70_b62 = 0;
    D_801E00A8_b62 = 0;
    D_801E00B0_b62 = 0;
    D_801E00A4_b62 = D_801E00A0_b62 + (D_800E21EC_b62 << 6);
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D6AE0);

s32 func_800DCA30_b63(s32) asm("func_800DCA30");
s32 func_801D6AE0_b63(s32, s32, s32) asm("func_801D6AE0");

s32 func_801D6C3C(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = 0;
    do {
        if (func_800DCA30_b63(var_s0) != 0) {
            var_s1 += func_801D6AE0_b63(var_s0, arg0, arg1);
        }
        var_s0 += 1;
    } while (var_s0 < 0x2C);
    return var_s1;
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D6CB0);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D6CF0);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D6D30);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D6D74);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D6DA8);

s32 func_801D6D30_b64() asm("func_801D6D30");
extern s32 D_801E01CC_b64 asm("D_801E01CC");

s32 func_801D6DD4(s32 arg0) {
    return *(s16 *)((u8 *)(((func_801D6D30_b64() * 0x10) + D_801E01CC_b64)) + 8) * arg0;
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D6E18);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D6E84);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D6EBC);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D6F30);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D6FC8);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D7044);

void func_801D70FC(s32 arg0) {
    s32 var_v0;
    s8 *var_a0;

    var_v0 = 0xBF;
    var_a0 = arg0 + 0xBF;
    do {
        *var_a0 = 0;
        var_v0 -= 1;
        var_a0 -= 1;
    } while (var_v0 >= 0);
}

s32 func_801D6DA8_b66(s32) asm("func_801D6DA8");
extern s32 D_801E01C8_b66 asm("D_801E01C8");

s32 func_801D711C(s32 arg0) {
    s32 temp_v0;
    s32 var_s0;
    s32 var_s1;
    u8 *temp_a0;

    var_s1 = 0;
    var_s0 = 0;
    do {
        temp_v0 = func_801D6DA8_b66(var_s0);
        temp_a0 = arg0 + var_s0;
        if ((temp_v0 != 0) && (*temp_a0 != 0)) {
            var_s1 += *(u8 *)((u8 *)(((temp_v0 * 0x2C) + D_801E01C8_b66)) + 6) * *temp_a0;
        }
        var_s0 += 1;
    } while (var_s0 < 0xC0);
    return var_s1;
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D71C4);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D72C8);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D73CC);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D7678);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DF498);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DF49C);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D7A64);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D7CD8);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D82D8);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D84CC);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D8720);

s32 VSync_b67(s32) asm("VSync");
extern s32 D_801DFDA8_b67 asm("D_801DFDA8");
extern s32 D_801DFDAC_b67 asm("D_801DFDAC");

void func_801D8814(void) {
    D_801DFDA8_b67 = VSync_b67(1) - D_801DFDAC_b67;
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D8844);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D8B80);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D8F48);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D9088);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D9290);

s32 func_800DCA30_b68(s32) asm("func_800DCA30");
s32 func_801D9290_b68(s32, s32) asm("func_801D9290");

s32 func_801D9310(s32 arg0) {
    s32 var_s0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = 0;
    do {
        if (func_800DCA30_b68(var_s0) != 0) {
            var_s1 += func_801D9290_b68(var_s0, arg0);
        }
        var_s0 += 1;
    } while (var_s0 < 0x2C);
    return var_s1;
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D9374);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D93C0);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D9404);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D94F4);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D9520);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D95D4);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D9884);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D9988);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D9A8C);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D9BB0);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D9E18);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DA074);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DA0A0);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DA0CC);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DA100);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DA46C);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DA4B8);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DA570);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DF790);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DA640);

s32 func_801D9374_b69(s32) asm("func_801D9374");
s32 func_801D93C0_b69() asm("func_801D93C0");

s32 func_801DABB0(void) {
    return func_801D9374_b69(func_801D93C0_b69()) < 1;
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DABD8);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DAD08);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DB340);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DB394);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DB5B8);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DB768);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DBDE4);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DC3CC);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DC420);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DC6A8);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DC714);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DC7CC);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DC900);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DCA78);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DCC60);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DCEB8);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DD220);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DD450);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DD628);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DD7FC);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DD968);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DDA04);

s32 func_801DDA04_b12(s32, s32, s32, s32, s32) asm("func_801DDA04");
void func_801DDB38(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_801DDA04_b12(arg0, arg1, arg2, arg3, 0x808080);
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DDB60);

s32 func_801DDB60_b4(s32, s32, s32, s32, s32) asm("func_801DDB60");

void func_801DDCC8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_801DDB60_b4(arg0, arg1, arg2, 0x808080, arg3);
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DDCF0);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DDE48);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DDE90);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DDEA4);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DDF5C);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DE058);

s32 func_801DF0F8_b5(s32, s32, s32, s16, s32, s32, s32, s32, s32) asm("func_801DF0F8");
extern s32 D_801DFE8C_b5 asm("D_801DFE8C");

void func_801DE23C(s32 arg0, s32 arg1, s16 arg2, s32 arg3) {
    func_801DF0F8_b5(arg0, arg1, 0x1000, arg2, 0, 0, D_801DFE8C_b5, arg3, 0x707070);
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DE288);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DE804);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DED8C);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFC94);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCAC);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCB0);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCC0);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCC4);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCD0);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCD4);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DEF10);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DF0F8);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DF32C);

s32 func_8004A18C_b13(s32, s32, s32, s32) asm("func_8004A18C");
void func_801DF3C4(s32 arg0) {
    func_8004A18C_b13(arg0, 0x40, 0x80, 0x7F);
}

s32 func_8004A18C_b14(s32, s32, s32, s32) asm("func_8004A18C");
void func_801DF3EC(s32 arg0, s32 arg1) {
    func_8004A18C_b14(arg0, arg1, 0x80, 0x7F);
}
