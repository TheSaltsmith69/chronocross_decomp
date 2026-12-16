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

typedef struct { u8 pad[0x2B98]; u16 ids[0xC0]; u8 vals[0xC0]; } Tbl_f;
extern Tbl_f D_8006EBC8_b3 asm("D_8006EBC8");

/* The value of the last of the 192 ids equal to ID; 0 if none. */
s32 func_801D3AEC(s32 id) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8_b3.ids[i] == id) {
            r = D_8006EBC8_b3.vals[i];
        }
    }
    return r;
}

extern s32 D_801DFEAC_b2 asm("D_801DFEAC");
extern s32 D_801DFD28_b2 asm("D_801DFD28");
extern s16 *D_801DFFB8_b2 asm("D_801DFFB8");

/* Entry base+offset of the s16 table, with -1 (unused) read as 0. */
s32 func_801D3B2C(void) {
    s32 v = D_801DFFB8_b2[D_801DFEAC_b2 + D_801DFD28_b2];

    if (v == -1) {
        v = 0;
    }
    return v;
}

/* near-twin of func_801D6DA8 (0 immediates changed) */
extern s16 *D_801E01C0_b1_1DFFB8_b703 asm("D_801DFFB8");
/* Entry I of the s16 table, with -1 (unused) read as 0. */
s32 func_801D3B70(s32 i) {
    s32 v = D_801E01C0_b1_1DFFB8_b703[i];

    if (v == -1) {
        v = 0;
    }
    return v;
}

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

typedef struct { u8 pad[0x2B98]; u16 ids[0xC0]; u8 vals[0xC0]; } Tbl_801D6CB0;
extern Tbl_801D6CB0 D_8006EBC8_801D6CB0_b0 asm("D_8006EBC8");

/* The value of the last of the 192 ids equal to ID; 0 if none. */
s32 func_801D6CB0(s32 id) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8_801D6CB0_b0.ids[i] == id) {
            r = D_8006EBC8_801D6CB0_b0.vals[i];
        }
    }
    return r;
}

typedef struct { u8 pad[0x2718]; u16 ids[0x180]; u8 vals[0x180]; } Tbl_801D6CF0;
extern Tbl_801D6CF0 D_8006EBC8_801D6CF0_b1 asm("D_8006EBC8");

/* The value of the last of the 384 ids equal to ID; 0 if none. */
s32 func_801D6CF0(s32 id) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0x180; i++) {
        if (D_8006EBC8_801D6CF0_b1.ids[i] == id) {
            r = D_8006EBC8_801D6CF0_b1.vals[i];
        }
    }
    return r;
}

/* near-twin of func_801D3B2C (0 immediates changed) */
extern s32 D_801DFEAC_b2_1E00B0_b705 asm("D_801E00B0");
extern s32 D_801DFD28_b2_1DFD80_b705 asm("D_801DFD80");
extern s16 *D_801DFFB8_b2_1E01C0_b705 asm("D_801E01C0");
/* Entry base+offset of the s16 table, with -1 (unused) read as 0. */
s32 func_801D6D30(void) {
    s32 v = D_801DFFB8_b2_1E01C0_b705[D_801DFEAC_b2_1E00B0_b705 + D_801DFD28_b2_1DFD80_b705];

    if (v == -1) {
        v = 0;
    }
    return v;
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D6D74);

extern s16 *D_801E01C0_b1 asm("D_801E01C0");

/* Entry I of the s16 table, with -1 (unused) read as 0. */
s32 func_801D6DA8(s32 i) {
    s32 v = D_801E01C0_b1[i];

    if (v == -1) {
        v = 0;
    }
    return v;
}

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

/* near-twin of func_801D3B2C (0 immediates changed) */
extern s32 D_801DFEAC_b2_1E0350_b706 asm("D_801E0350");
extern s32 D_801DFD28_b2_1DFDD8_b706 asm("D_801DFDD8");
extern s16 *D_801DFFB8_b2_1E045C_b706 asm("D_801E045C");
/* Entry base+offset of the s16 table, with -1 (unused) read as 0. */
s32 func_801D93C0(void) {
    s32 v = D_801DFFB8_b2_1E045C_b706[D_801DFEAC_b2_1E0350_b706 + D_801DFD28_b2_1DFDD8_b706];

    if (v == -1) {
        v = 0;
    }
    return v;
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D9404);

/* near-twin of func_801D6DA8 (0 immediates changed) */
extern s16 *D_801E01C0_b1_1E045C_b707 asm("D_801E045C");
/* Entry I of the s16 table, with -1 (unused) read as 0. */
s32 func_801D94F4(s32 i) {
    s32 v = D_801E01C0_b1_1E045C_b707[i];

    if (v == -1) {
        v = 0;
    }
    return v;
}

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

/* near-twin of func_801D451C (0 immediates changed) */
typedef struct { s16 x, y, w, h; } Rect_c;
void LoadImage_c_b0_b704(Rect_c *, u16 *) asm("LoadImage");
s32 DrawSync_c_b0_b704(s32) asm("DrawSync");
void func_801D3C94_c_b0_1DC7CC_b704(void) asm("func_801DC7CC");
/* Upload a 4-colour CLUT to (0x310, 0xC8) and redraw. */
void func_801DC6A8(void) {
    u16 clut[64];
    Rect_c r;

    r.x = 0x310;
    r.y = 0xC8;
    r.w = 4;
    r.h = 1;
    clut[0] = 0;
    clut[1] = 0x5694;
    clut[2] = 0x2529;
    clut[3] = 0x5694;
    LoadImage_c_b0_b704(&r, clut);
    DrawSync_c_b0_b704(0);
    func_801D3C94_c_b0_1DC7CC_b704();
}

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

/* near-twin of func_801D5208 (0 immediates changed) */
extern u8 D_8005783C_b4_b708[] asm("D_8005783C");
extern u8 D_800719B0_b4_b708[] asm("D_800719B0");
/* Record B of table A: table 1 is 16-byte records at D_800719B0; the others are offset tables in
 * the D_8005783C archive (offset of table A at +4 + A*4, then u16 offsets of its records). */
u8 *func_801DDE48(s32 a, s32 b) {
    u8 *base = D_8005783C_b4_b708;
    u8 *t;

    if (a == 1) {
        return D_800719B0_b4_b708 + b * 16;
    }
    t = base + ((s32 *)base)[a + 1];
    return t + ((u16 *)t)[b];
}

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
