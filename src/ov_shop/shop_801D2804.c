#include "common.h"

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D2804);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D2C1C);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D3034);

/* near-twin of func_801D2C74 (0 immediates changed) */
s32 DrawOTag_801D2C74_b728(u8 *) asm("DrawOTag");
s32 DrawSync_801D2C74_b728(s32) asm("DrawSync");
s32 GetODE_801D2C74_b728(void) asm("GetODE");
s32 PutDispEnv_801D2C74_b728(u8 *) asm("PutDispEnv");
s32 PutDrawEnv_801D2C74_b728(u8 *) asm("PutDrawEnv");
s32 VSync_801D2C74_b728(s32) asm("VSync");
extern u8 D_8007EE88_801D2C74_b728[] asm("D_8007EE88");
extern s32 D_801D61B0_801D2C74_1DFD04_b728 asm("D_801DFD04");
extern volatile s32 D_801D6208_801D2C74_1DFD0C_b728 asm("D_801DFD0C");
extern s32 D_801D620C_801D2C74_1DFD10_b728 asm("D_801DFD10");
extern s32 D_801D6214_801D2C74_1DFD18_b728 asm("D_801DFD18");
extern u8 *D_801D63D4_801D2C74_1DFE98_b728 asm("D_801DFE98");
/* Frame flip: unless blocked or the GPU is busy, waits for the field to change, puts the current
 * buffer's display/draw environments and draws an ordering table, then records the VSync count. */
void func_801D344C(void) {
    s32 field;

    if (D_801D61B0_801D2C74_1DFD04_b728 != 0 || DrawSync_801D2C74_b728(1) != 0) {
        D_801D6208_801D2C74_1DFD0C_b728 = 0;
        return;
    }
    do {
        field = GetODE_801D2C74_b728();
    } while (D_801D620C_801D2C74_1DFD10_b728 == field);
    D_801D620C_801D2C74_1DFD10_b728 = field;
    PutDispEnv_801D2C74_b728(D_801D63D4_801D2C74_1DFE98_b728 + 0x5C);
    PutDrawEnv_801D2C74_b728(D_801D63D4_801D2C74_1DFE98_b728);
    if (D_801D6208_801D2C74_1DFD0C_b728 != 0) {
        DrawOTag_801D2C74_b728(D_801D63D4_801D2C74_1DFE98_b728 + 0x46C);
        D_801D6214_801D2C74_1DFD18_b728 = VSync_801D2C74_b728(1);
        D_801D6208_801D2C74_1DFD0C_b728 = 0;
        return;
    }
    if (D_801D63D4_801D2C74_1DFE98_b728 == D_8007EE88_801D2C74_b728) {
        DrawOTag_801D2C74_b728(D_8007EE88_801D2C74_b728 + 0x44FC);
    } else {
        DrawOTag_801D2C74_b728(D_8007EE88_801D2C74_b728 + 0x46C);
    }
    D_801D6214_801D2C74_1DFD18_b728 = VSync_801D2C74_b728(1);
}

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

/* near-twin of func_801D6E18 (0 immediates changed) */
extern s32 D_801E01E8_801D6E18_1DFFD8_b729[] asm("D_801DFFD8");
s32 func_801D6AE0_801D6E18_1D391C_b729(s32, s32, s32) asm("func_801D391C");
/* Fills the 44-entry table at D_801DFFD8 with func_801D391C(i, a, b). */
void func_801D3BE0(s32 a, s32 b) {
    s32 i;
    s32 *p;

    i = 0;
    p = D_801E01E8_801D6E18_1DFFD8_b729;
    do {
        *p++ = func_801D6AE0_801D6E18_1D391C_b729(i, a, b);
        i++;
    } while (i < 0x2C);
}

/* near-twin of func_801D6EBC (0 immediates changed) */
extern s32 D_801E01E8_801D6EBC_1DFFD8_b730[] asm("D_801DFFD8");
extern s32 D_801E01D8_801D6EBC_1DFFCC_b730 asm("D_801DFFCC");
s32 func_800DCA30_801D6EBC_b730(s32) asm("func_800DCA30");
/* Sums the D_801DFFD8 entries whose func_800DCA30 check passes; stores and returns the total. */
s32 func_801D3C4C(void) {
    s32 i;
    s32 sum;
    s32 *p;

    sum = 0;
    i = 0;
    p = D_801E01E8_801D6EBC_1DFFD8_b730;
    do {
        if (func_800DCA30_801D6EBC_b730(i) != 0) {
            sum += *p;
        }
        i++;
        p++;
    } while (i < 0x2C);
    D_801E01D8_801D6EBC_1DFFCC_b730 = sum;
    return sum;
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D3CC0);

extern s32 D_801DFFBC_hm3E6C asm("D_801DFFBC"); extern s32 D_801DFFD8_hm3E6C[] asm("D_801DFFD8");
s32 func_801D3B2C_hm3E6C(void) asm("func_801D3B2C"); s32 func_801D391C_hm3E6C(s32, s32, s32) asm("func_801D391C"); void func_801D3CC0_hm3E6C(s32, s32, s32, s32) asm("func_801D3CC0");
void func_801D3E6C(void) { s32 i; s32 d; for (i = 0; i < 0x2C; i++) { d = func_801D391C_hm3E6C(i, func_801D3B2C_hm3E6C(), D_801DFFBC_hm3E6C) - D_801DFFD8_hm3E6C[i]; func_801D3CC0_hm3E6C(i, func_801D3B2C_hm3E6C(), D_801DFFBC_hm3E6C, d); } }

extern s16 D_801DFFC4_hm3EFC asm("D_801DFFC4");
void func_801D3EFC(s16 *a0, s16 *a1) { s32 i; s32 m; D_801DFFC4_hm3EFC = 0; m = -1; for (i = 0xBF; i >= 0; i--) a1[i] = m; for (i = 0; i < 0x20; i++) { if (*a0 == 0) break; *a1++ = *a0; D_801DFFC4_hm3EFC++; a0++; } if (D_801DFFC4_hm3EFC < 0xB) D_801DFFC4_hm3EFC = 0xB; }

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D3F80);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D4200);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DF448);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D4408);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D4884);

/* near-twin of func_801D9884 (0 immediates changed) */
s32 func_801DDEA4_801D9884_b733(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 D_8007EE0C_801D9884_b733 asm("D_8007EE0C");
extern s32 D_801DFE90_801D9884_b733 asm("D_801DFE90");
/* Draws glyph 10 at (x, y), then a two-digit number n: the tens digit (when non-zero) at x + 8 and
 * the units digit at x + 16 (digit glyphs start at 11). */
void func_801D4BEC(s32 x, s32 y, s32 n, s32 arg3) {
    s32 tens;
    s32 ones;

    tens = n / 10;
    ones = n - tens * 10;
    func_801DDEA4_801D9884_b733(x, y, D_801DFE90_801D9884_b733, 10, D_8007EE0C_801D9884_b733 + 0x14, 0, arg3);
    if (tens != 0) {
        func_801DDEA4_801D9884_b733(x + 8, y, D_801DFE90_801D9884_b733, tens + 11, D_8007EE0C_801D9884_b733 + 0x14, 0, arg3);
    }
    func_801DDEA4_801D9884_b733(x + 0x10, y, D_801DFE90_801D9884_b733, ones + 11, D_8007EE0C_801D9884_b733 + 0x14, 0, arg3);
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D4CF0);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DF458);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D53DC);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D6230);

/* near-twin of func_801D2C74 (0 immediates changed) */
s32 DrawOTag_801D2C74_b737(u8 *) asm("DrawOTag");
s32 DrawSync_801D2C74_b737(s32) asm("DrawSync");
s32 GetODE_801D2C74_b737(void) asm("GetODE");
s32 PutDispEnv_801D2C74_b737(u8 *) asm("PutDispEnv");
s32 PutDrawEnv_801D2C74_b737(u8 *) asm("PutDrawEnv");
s32 VSync_801D2C74_b737(s32) asm("VSync");
extern u8 D_8007EE88_801D2C74_b737[] asm("D_8007EE88");
extern s32 D_801D61B0_801D2C74_1DFD04_b737 asm("D_801DFD04");
extern volatile s32 D_801D6208_801D2C74_1DFD48_b737 asm("D_801DFD48");
extern s32 D_801D620C_801D2C74_1DFD4C_b737 asm("D_801DFD4C");
extern s32 D_801D6214_801D2C74_1DFD54_b737 asm("D_801DFD54");
extern u8 *D_801D63D4_801D2C74_1E0098_b737 asm("D_801E0098");
/* Frame flip: unless blocked or the GPU is busy, waits for the field to change, puts the current
 * buffer's display/draw environments and draws an ordering table, then records the VSync count. */
void func_801D65C4(void) {
    s32 field;

    if (D_801D61B0_801D2C74_1DFD04_b737 != 0 || DrawSync_801D2C74_b737(1) != 0) {
        D_801D6208_801D2C74_1DFD48_b737 = 0;
        return;
    }
    do {
        field = GetODE_801D2C74_b737();
    } while (D_801D620C_801D2C74_1DFD4C_b737 == field);
    D_801D620C_801D2C74_1DFD4C_b737 = field;
    PutDispEnv_801D2C74_b737(D_801D63D4_801D2C74_1E0098_b737 + 0x5C);
    PutDrawEnv_801D2C74_b737(D_801D63D4_801D2C74_1E0098_b737);
    if (D_801D6208_801D2C74_1DFD48_b737 != 0) {
        DrawOTag_801D2C74_b737(D_801D63D4_801D2C74_1E0098_b737 + 0x46C);
        D_801D6214_801D2C74_1DFD54_b737 = VSync_801D2C74_b737(1);
        D_801D6208_801D2C74_1DFD48_b737 = 0;
        return;
    }
    if (D_801D63D4_801D2C74_1E0098_b737 == D_8007EE88_801D2C74_b737) {
        DrawOTag_801D2C74_b737(D_8007EE88_801D2C74_b737 + 0x44FC);
    } else {
        DrawOTag_801D2C74_b737(D_8007EE88_801D2C74_b737 + 0x46C);
    }
    D_801D6214_801D2C74_1DFD54_b737 = VSync_801D2C74_b737(1);
}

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

extern s32 D_801DFD7C_b5 asm("D_801DFD7C");
extern s32 D_801E01C4_b5 asm("D_801E01C4");
s16 func_801D6D74(void)
{
  s32 *new_var;
  short new_var2;
  unsigned int var_v1;
  new_var = (s32 *) ((D_801DFD7C_b5 * 2) + D_801E01C4_b5);
  new_var2 = *new_var;
  var_v1 = new_var2;
  if (var_v1 == (-1))
  {
    var_v1 = 0;
  }
  return var_v1;
}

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

extern s32 D_801E01E8_801D6E18[] asm("D_801E01E8");
s32 func_801D6AE0_801D6E18(s32, s32, s32) asm("func_801D6AE0");

/* Fills the 44-entry table at D_801E01E8 with func_801D6AE0(i, a, b). */
void func_801D6E18(s32 a, s32 b) {
    s32 i;
    s32 *p;

    i = 0;
    p = D_801E01E8_801D6E18;
    do {
        *p++ = func_801D6AE0_801D6E18(i, a, b);
        i++;
    } while (i < 0x2C);
}

s32 func_801D6E84(u8 a0) { s32 r = 0; s32 i; for (i = 2; i < 8; i++) { if ((a0 >> i) & 1) r = i - 1; } return r; }

extern s32 D_801E01E8_801D6EBC[] asm("D_801E01E8");
extern s32 D_801E01D8_801D6EBC asm("D_801E01D8");
s32 func_800DCA30_801D6EBC(s32) asm("func_800DCA30");

/* Sums the D_801E01E8 entries whose func_800DCA30 check passes; stores and returns the total. */
s32 func_801D6EBC(void) {
    s32 i;
    s32 sum;
    s32 *p;

    sum = 0;
    i = 0;
    p = D_801E01E8_801D6EBC;
    do {
        if (func_800DCA30_801D6EBC(i) != 0) {
            sum += *p;
        }
        i++;
        p++;
    } while (i < 0x2C);
    D_801E01D8_801D6EBC = sum;
    return sum;
}

s32 func_801D6DA8_hm6F30(s32) asm("func_801D6DA8"); void func_800DD68C_hm6F30(s32) asm("func_800DD68C");
void func_801D6F30(u8 *a0) { s32 i, j, h; for (i = 0; i < 0xC0; i++) { h = func_801D6DA8_hm6F30(i); if (h != 0) { for (j = 0; j < a0[i]; j++) func_800DD68C_hm6F30(h); } } }

typedef struct { u8 id; u8 p; u16 n; } E6FC8;
extern u16 D_801E01D0_hm6FC8 asm("D_801E01D0");
void func_801D6FC8(E6FC8 *a0, s16 *a1) { s32 i; s32 m; D_801E01D0_hm6FC8 = 0; m = -1; for (i = 0xBF; i >= 0; i--) a1[i] = m; for (i = 0; i < 0x10; i++) { if (a0->id == 0) return; if (a0->n != 0) { u16 n = D_801E01D0_hm6FC8; *a1 = a0->id; D_801E01D0_hm6FC8 = n + 1; } a1++; a0++; } }

typedef struct { u8 pad[0x2B98]; u16 a[0xC0]; } S7044;
typedef struct { u8 pad[0xA]; u8 b; u8 pad2[5]; } T7044;
extern S7044 D_8006EBC8_hm7044 asm("D_8006EBC8"); extern s16 D_801E01D0_hm7044 asm("D_801E01D0"); extern T7044 *D_801E01CC_hm7044 asm("D_801E01CC");
void func_801D7044(s16 *a0) { s32 i; s32 m; D_801E01D0_hm7044 = 0; m = -1; for (i = 0xBF; i >= 0; i--) a0[i] = m; for (i = 0; i < 0xC0; i++) { if (D_8006EBC8_hm7044.a[i] != 0) { s32 v = D_8006EBC8_hm7044.a[i]; if (!(D_801E01CC_hm7044[v].b & 0x20)) { a0[D_801E01D0_hm7044] = v; D_801E01D0_hm7044++; } } } if (D_801E01D0_hm7044 < 0xB) D_801E01D0_hm7044 = 0xB; }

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

/* near-twin of func_801D9884 (0 immediates changed) */
s32 func_801DDEA4_801D9884_b738(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 D_8007EE0C_801D9884_b738 asm("D_8007EE0C");
extern s32 D_801DFE90_801D9884_b738 asm("D_801DFE90");
/* Draws glyph 10 at (x, y), then a two-digit number n: the tens digit (when non-zero) at x + 8 and
 * the units digit at x + 16 (digit glyphs start at 11). */
void func_801D71C4(s32 x, s32 y, s32 n, s32 arg3) {
    s32 tens;
    s32 ones;

    tens = n / 10;
    ones = n - tens * 10;
    func_801DDEA4_801D9884_b738(x, y, D_801DFE90_801D9884_b738, 10, D_8007EE0C_801D9884_b738 + 0x14, 0, arg3);
    if (tens != 0) {
        func_801DDEA4_801D9884_b738(x + 8, y, D_801DFE90_801D9884_b738, tens + 11, D_8007EE0C_801D9884_b738 + 0x14, 0, arg3);
    }
    func_801DDEA4_801D9884_b738(x + 0x10, y, D_801DFE90_801D9884_b738, ones + 11, D_8007EE0C_801D9884_b738 + 0x14, 0, arg3);
}

/* near-twin of func_801D9988 (0 immediates changed) */
s32 func_801DDEA4_801D9988_b739(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 D_8007EE0C_801D9988_b739 asm("D_8007EE0C");
extern s32 D_801DFE90_801D9988_b739 asm("D_801DFE90");
/* Draws glyph 2 at (x, y), then a two-digit number n: the tens digit (when non-zero) at x + 8 and
 * the units digit at x + 16 (digit glyphs start at 11). */
void func_801D72C8(s32 x, s32 y, s32 n, s32 arg3) {
    s32 tens;
    s32 ones;

    tens = n / 10;
    ones = n - tens * 10;
    func_801DDEA4_801D9988_b739(x, y, D_801DFE90_801D9988_b739, 2, D_8007EE0C_801D9988_b739 + 0x14, 0, arg3);
    if (tens != 0) {
        func_801DDEA4_801D9988_b739(x + 8, y, D_801DFE90_801D9988_b739, tens + 11, D_8007EE0C_801D9988_b739 + 0x14, 0, arg3);
    }
    func_801DDEA4_801D9988_b739(x + 0x10, y, D_801DFE90_801D9988_b739, ones + 11, D_8007EE0C_801D9988_b739 + 0x14, 0, arg3);
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D73CC);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D7678);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DF498);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DF49C);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D7A64);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D7CD8);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D82D8);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D84CC);

/* near-twin of func_801D2C74 (0 immediates changed) */
s32 DrawOTag_801D2C74_b740(u8 *) asm("DrawOTag");
s32 DrawSync_801D2C74_b740(s32) asm("DrawSync");
s32 GetODE_801D2C74_b740(void) asm("GetODE");
s32 PutDispEnv_801D2C74_b740(u8 *) asm("PutDispEnv");
s32 PutDrawEnv_801D2C74_b740(u8 *) asm("PutDrawEnv");
s32 VSync_801D2C74_b740(s32) asm("VSync");
extern u8 D_8007EE88_801D2C74_b740[] asm("D_8007EE88");
extern s32 D_801D61B0_801D2C74_1DFD04_b740 asm("D_801DFD04");
extern volatile s32 D_801D6208_801D2C74_1DFDA0_b740 asm("D_801DFDA0");
extern s32 D_801D620C_801D2C74_1DFDA4_b740 asm("D_801DFDA4");
extern s32 D_801D6214_801D2C74_1DFDAC_b740 asm("D_801DFDAC");
extern u8 *D_801D63D4_801D2C74_1E0298_b740 asm("D_801E0298");
/* Frame flip: unless blocked or the GPU is busy, waits for the field to change, puts the current
 * buffer's display/draw environments and draws an ordering table, then records the VSync count. */
void func_801D8720(void) {
    s32 field;

    if (D_801D61B0_801D2C74_1DFD04_b740 != 0 || DrawSync_801D2C74_b740(1) != 0) {
        D_801D6208_801D2C74_1DFDA0_b740 = 0;
        return;
    }
    do {
        field = GetODE_801D2C74_b740();
    } while (D_801D620C_801D2C74_1DFDA4_b740 == field);
    D_801D620C_801D2C74_1DFDA4_b740 = field;
    PutDispEnv_801D2C74_b740(D_801D63D4_801D2C74_1E0298_b740 + 0x5C);
    PutDrawEnv_801D2C74_b740(D_801D63D4_801D2C74_1E0298_b740);
    if (D_801D6208_801D2C74_1DFDA0_b740 != 0) {
        DrawOTag_801D2C74_b740(D_801D63D4_801D2C74_1E0298_b740 + 0x46C);
        D_801D6214_801D2C74_1DFDAC_b740 = VSync_801D2C74_b740(1);
        D_801D6208_801D2C74_1DFDA0_b740 = 0;
        return;
    }
    if (D_801D63D4_801D2C74_1E0298_b740 == D_8007EE88_801D2C74_b740) {
        DrawOTag_801D2C74_b740(D_8007EE88_801D2C74_b740 + 0x44FC);
    } else {
        DrawOTag_801D2C74_b740(D_8007EE88_801D2C74_b740 + 0x46C);
    }
    D_801D6214_801D2C74_1DFDAC_b740 = VSync_801D2C74_b740(1);
}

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

typedef struct { u8 pad[0x2718]; u16 a[0x180]; u8 b[0x180]; } S9374;
extern S9374 D_8006EBC8_hm9374 asm("D_8006EBC8");
s32 func_801D9374(s32 a0) { s32 r = 0; s32 i; for (i = 0; i < 0x180; i++) { if (D_8006EBC8_hm9374.a[i] == a0) { r = D_8006EBC8_hm9374.b[i]; break; } } return r; }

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

typedef struct { u8 pad[8]; s16 v; s16 pad2; } S9404;
extern u8 *D_801E02B4_hm9404 asm("D_801E02B4"); extern S9404 *D_801E02B8_hm9404 asm("D_801E02B8"); s32 func_801D93C0_hm9404(void) asm("func_801D93C0");
s32 func_801D9404(void) { s32 tot = 0, last = 0, i, x; for (i = 0; i < 0x20; i++) { u8 *p = D_801E02B4_hm9404; s32 k = func_801D93C0_hm9404() << 5; s32 v = p[i + k]; if (v != 0) { if (i < 7) last = i; tot += v; } } if (last == 0) { x = 1000; } else { x = D_801E02B8_hm9404[last].v * 10; } x /= 5; return x * tot; }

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

typedef struct { u8 pad[0xA]; u8 b; u8 pad2; } S9520;
extern s16 D_801E0460_hm9520 asm("D_801E0460"); extern S9520 *D_801E02B8_hm9520 asm("D_801E02B8");
void func_801D9520(s16 *a0, s16 *a1, s32 a2) { s32 i; s32 m; D_801E0460_hm9520 = 0; m = -1; for (i = 0x17F; i >= 0; i--) a1[i] = m; for (i = 0; i < 0x40; i++, a0++) { s32 v = *a0; if (v == 0) break; if ((D_801E02B8_hm9520[v].b & 0xF) == a2) { a1[D_801E0460_hm9520] = *a0; D_801E0460_hm9520++; } } if (D_801E0460_hm9520 < 0xB) D_801E0460_hm9520 = 0xB; }

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D95D4);

s32 func_801DDEA4_801D9884(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 D_8007EE0C_801D9884 asm("D_8007EE0C");
extern s32 D_801DFE90_801D9884 asm("D_801DFE90");

/* Draws glyph 10 at (x, y), then a two-digit number n: the tens digit (when non-zero) at x + 8 and
 * the units digit at x + 16 (digit glyphs start at 11). */
void func_801D9884(s32 x, s32 y, s32 n, s32 arg3) {
    s32 tens;
    s32 ones;

    tens = n / 10;
    ones = n - tens * 10;
    func_801DDEA4_801D9884(x, y, D_801DFE90_801D9884, 10, D_8007EE0C_801D9884 + 0x14, 0, arg3);
    if (tens != 0) {
        func_801DDEA4_801D9884(x + 8, y, D_801DFE90_801D9884, tens + 11, D_8007EE0C_801D9884 + 0x14, 0, arg3);
    }
    func_801DDEA4_801D9884(x + 0x10, y, D_801DFE90_801D9884, ones + 11, D_8007EE0C_801D9884 + 0x14, 0, arg3);
}

s32 func_801DDEA4_801D9988(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 D_8007EE0C_801D9988 asm("D_8007EE0C");
extern s32 D_801DFE90_801D9988 asm("D_801DFE90");

/* Draws glyph 2 at (x, y), then a two-digit number n: the tens digit (when non-zero) at x + 8 and
 * the units digit at x + 16 (digit glyphs start at 11). */
void func_801D9988(s32 x, s32 y, s32 n, s32 arg3) {
    s32 tens;
    s32 ones;

    tens = n / 10;
    ones = n - tens * 10;
    func_801DDEA4_801D9988(x, y, D_801DFE90_801D9988, 2, D_8007EE0C_801D9988 + 0x14, 0, arg3);
    if (tens != 0) {
        func_801DDEA4_801D9988(x + 8, y, D_801DFE90_801D9988, tens + 11, D_8007EE0C_801D9988 + 0x14, 0, arg3);
    }
    func_801DDEA4_801D9988(x + 0x10, y, D_801DFE90_801D9988, ones + 11, D_8007EE0C_801D9988 + 0x14, 0, arg3);
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D9A8C);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D9BB0);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801D9E18);

extern s32 D_8006EBC8_b6 asm("D_8006EBC8");
u16 func_801DA074(s32 arg0)
{
  u8 *new_var;
  return *((u16 *) (new_var = ((u8 *) ((arg0 * 0xCC) + (new_var = &D_8006EBC8_b6))) + 0x20));
}

typedef struct { u8 pad0[0x22]; u16 val22; u8 pad24[0xCC - 0x24]; } Ent_801DA0A0;
extern Ent_801DA0A0 D_8006EBC8_801DA0A0[] asm("D_8006EBC8");

/* Field 0x22 of entry `i` of the 0xCC-byte table at D_8006EBC8. */
u16 func_801DA0A0(s32 i) {
    return D_8006EBC8_801DA0A0[i].val22;
}

extern s32 D_8006EBC8_b7 asm("D_8006EBC8");
u16 func_801DA0CC(s32 arg0, s32 arg1)
{
  u8 *new_var;
  return *((u16 *) (new_var = ((u8 *) (((arg1 * 2) + (arg0 * 0xCC)) + (new_var = &D_8006EBC8_b7))) + 0x24));
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DA100);

extern s32 D_801E02C8_hmA46C[] asm("D_801E02C8"); s32 func_801D9374_hmA46C(s32) asm("func_801D9374");
void func_801DA46C(void) { s32 i; for (i = 0; i < 0x20; i++) D_801E02C8_hmA46C[i] = func_801D9374_hmA46C(i); }

typedef struct { u8 pad[0x2DE0]; s32 v; } SA4B8;
extern SA4B8 D_8006EBC8_hmA4B8 asm("D_8006EBC8"); extern u8 *D_801E02B4_hmA4B8 asm("D_801E02B4");
s32 func_801D93C0_hmA4B8(void) asm("func_801D93C0"); s32 func_801D9374_hmA4B8(s32) asm("func_801D9374"); s32 func_801D9404_hmA4B8(void) asm("func_801D9404");
s32 func_801DA4B8(void) { s32 ok = 1; s32 i; for (i = 0; i < 0x20; i++) { u8 *p = D_801E02B4_hmA4B8; s32 k = func_801D93C0_hmA4B8() << 5; s32 v = p[i + k]; if (v != 0 && func_801D9374_hmA4B8(i) < v) ok = 0; } if (ok) return (D_8006EBC8_hmA4B8.v < func_801D9404_hmA4B8()) * 2; return 1; }

typedef struct { u8 pad[0x2DE0]; s32 v; } SA570;
extern SA570 D_8006EBC8_hmA570 asm("D_8006EBC8"); extern u8 *D_801E02B4_hmA570 asm("D_801E02B4");
s32 func_801D93C0_hmA570(void) asm("func_801D93C0"); void func_800DDD44_hmA570(s32) asm("func_800DDD44"); void func_800DDDA8_hmA570(s32) asm("func_800DDDA8"); void func_801DA46C_hmA570(void) asm("func_801DA46C"); s32 func_801D9404_hmA570(void) asm("func_801D9404");
s32 func_801DA570(void) { s32 i, j, n; for (i = 0; i < 0x20; i++) { u8 *p = D_801E02B4_hmA570; s32 k = func_801D93C0_hmA570() << 5; n = p[i + k]; if (n != 0) { for (j = 0; j < n; j++) func_800DDD44_hmA570(i); } } func_800DDDA8_hmA570(func_801D93C0_hmA570()); func_801DA46C_hmA570(); D_8006EBC8_hmA570.v -= func_801D9404_hmA570(); return 1; }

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

extern s32 *D_801DFE80_801DC3CC asm("D_801DFE80");

/* Copies 15 rows of 8 bytes from block `blk` of the buffer at D_801DFE80 (+0x40) into a 64-byte
 * stride destination, starting at column `col`. */
void func_801DC3CC(s32 col, u8 *dst, s32 blk) {
    s32 i;
    s32 *d;
    s32 *s;

    s = D_801DFE80_801DC3CC;
    d = (s32 *)(dst + col * 8);
    i = 0;
    s += 0x10;
    s = (s32 *)((u8 *)s + (blk << 7));
    do {
        *d++ = *s++;
        i++;
        *d = *s++;
        d += 15;
    } while (i < 15);
}

/* near-twin of func_801D4F1C (0 immediates changed) */
/* Expand a 16 x 15 1-bit glyph (big-endian rows in `src`) into a 4-bit texture with 64-byte
 * rows at column `col`: first a colour-2 shadow one pixel right and one row down, then the glyph
 * itself in colour 1. */
void func_801DC420(s32 col, u16 *buf, u16 *src) {
    u16 *d;
    u16 *s;
    s32 i;
    s32 j;
    s32 k;

    s = src;
    d = buf + col * 4;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            *d++ = 0;
        }
        d += 28;
    }
    d = buf + col * 4;
    d += 32;
    for (i = 0; i < 15; i++) {
        for (j = 7; j >= 4; j--) {
            k = j + 1;
            *d |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 3; j >= 0; j--) {
            k = j + 1;
            *d |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 15; j >= 12; j--) {
            k = j + 1;
            if (j == 15) {
                k = 0;
            }
            *d |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 11; j >= 8; j--) {
            k = j + 1;
            *d |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        d += 29;
        src++;
    }
    src = s;
    d = buf + col * 4;
    for (i = 0; i < 15; i++) {
        for (j = 7; j >= 4; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 3; j >= 0; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 15; j >= 12; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 11; j >= 8; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d += 29;
        src++;
    }
}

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

typedef struct { u16 ofs; u8 pad2[2]; s16 w; u8 pad6[6]; u8 adv; } Glyph_801DC714;
typedef struct { u8 pad0[0xC]; u16 tbl[1]; } Font_801DC714;
extern Font_801DC714 *D_800E6908_801DC714 asm("D_800E6908");

/* Pixel width of a text string: printable characters (0x21..0xBD) and 0xDB use their glyph's
 * widths plus one; anything else (or a glyph with no data) counts 4. */
s32 func_801DC714(u8 *s) {
    s32 w;
    u8 c;
    Glyph_801DC714 *g;

    w = 0;
    c = *s;
    if (c != 0) {
        do {
            if ((u8)(c - 0x21) < 0x9D || c == 0xDB) {
                if (c == 0xDB) {
                    g = (Glyph_801DC714 *)(D_800E6908_801DC714->tbl[3] + (s32)D_800E6908_801DC714);
                } else {
                    g = (Glyph_801DC714 *)(D_800E6908_801DC714->tbl[*s - 0x21] + (s32)D_800E6908_801DC714);
                }
                if (g->ofs != 0) {
                    w += g->w + g->adv + 1;
                } else {
                    w += 4;
                }
            } else {
                w += 4;
            }
            s++;
            c = *s;
        } while (c != 0);
    }
    return w;
}

/* near-twin of func_801D54F8 (0 immediates changed) */
typedef struct { s16 x, y, w, h; } Rect_i;
extern s32 D_800E6908_i_b742 asm("D_800E6908");
u16 *func_8003D8F4_i_b742(s32, s32, s32) asm("func_8003D8F4");
void func_8003D504_i_b742(void *) asm("func_8003D504");
s32 StoreImage_i_b742(Rect_i *, u16 *) asm("StoreImage");
s32 LoadImage_i_b742(Rect_i *, u16 *) asm("LoadImage");
s32 DrawSync_i_b742(s32) asm("DrawSync");
/* Read the current model's 16-entry CLUT back from VRAM and write a copy one line below it in
 * which every entry past the first two is flattened to grey (10, 10, 10). */
void func_801DC7CC(void) {
    Rect_i rect;
    u16 clut;
    u16 *src;
    u16 *dst;
    u16 *s;
    u16 *d;
    s32 i;
    s32 r;
    s32 g;
    s32 b;

    clut = *(u16 *)(*(u16 *)(D_800E6908_i_b742 + 0xC) + D_800E6908_i_b742 + 0xA);
    rect.x = (clut & 0x3F) * 16;
    rect.y = clut >> 6;
    src = func_8003D8F4_i_b742(0x20, 1, 6);
    dst = func_8003D8F4_i_b742(0x20, 1, 6);
    rect.w = 16;
    rect.h = 1;
    StoreImage_i_b742(&rect, src);
    DrawSync_i_b742(0);
    i = 0;
    d = dst;
    s = src;
    for (; i < 16; i++) {
        b = (*s >> 10) & 0x1F;
        g = (*s >> 5) & 0x1F;
        r = *s & 0x1F;
        if (i >= 2) {
            b = 10;
            g = 10;
            r = 10;
        }
        *d = (b << 10) | (g << 5) | r;
        d++;
        s++;
    }
    rect.y++;
    LoadImage_i_b742(&rect, dst);
    DrawSync_i_b742(0);
    func_8003D504_i_b742(src);
    func_8003D504_i_b742(dst);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } PFT4_C900;
typedef struct { u8 pad[4]; s16 x, y; u8 u, v; u16 clut; u8 w, h; u16 tpage; } ENT_C900;
extern PFT4_C900 *D_1F800014_hmC900 asm("D_1F800014"); void AddPrim_hmC900(void *, void *) asm("AddPrim");
void func_801DC900(s32 x, s32 y, ENT_C900 *e, void *ot, s32 cy, s32 col) { u32 cl = e->clut; PFT4_C900 *p = D_1F800014_hmC900; D_1F800014_hmC900 = p + 1; p->x0 = e->x + x; p->y0 = e->y + y; p->x1 = e->w + (e->x + x); p->y1 = e->y + y; p->x2 = e->x + x; p->y2 = e->h + (e->y + y); p->x3 = e->w + (e->x + x); p->y3 = e->h + (e->y + y); p->u0 = e->u; p->v0 = e->v; p->u1 = e->u + e->w; p->v1 = e->v; p->u2 = e->u; p->v2 = e->v + e->h; p->u3 = e->u + e->w; p->v3 = e->v + e->h; *(s32 *)&p->r0 = col; p->clut = (((cl >> 6) + cy) << 6) | (cl & 0x3F); p->tpage = e->tpage; ((u8 *)p)[3] = 9; p->code = 0x2C; AddPrim_hmC900(ot, p); }

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DCA78);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DCC60);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DCEB8);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DD220);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DD450);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DD628);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DD7FC);

/* near-twin of func_801D6130 (0 immediates changed) */
extern u8 D_801F3D34_k_1DFE24_b743[] asm("D_801DFE24");
/* Convert a game-encoded string to Shift-JIS: control bytes become a full-width space, bytes
 * from 0xF8 start a two-byte code, and every code is looked up in the 2-byte glyph table. */
void func_801DD968(u8 *dst, u8 *src) {
    s32 c;

    while (*src != 0) {
        c = *src++;
        if (c >= 0x20) {
            if (c >= 0xF8) {
                c = *src++ + ((c - 0xF7) << 8);
            }
            c -= 0x20;
            *dst++ = D_801F3D34_k_1DFE24_b743[c * 2];
            *dst = D_801F3D34_k_1DFE24_b743[c * 2 + 1];
        } else {
            *dst++ = 0x81;
            *dst = 0x40;
        }
        dst++;
    }
    *dst = 0;
}

/* near-twin of func_801D61CC (0 immediates changed) */
extern s32 D_801F40D4_o3_1DFDFC_b744 asm("D_801DFDFC");
extern s32 D_801F4000_o3_1DFE30_b744 asm("D_801DFE30");
void func_8004257C_o3_b744(s16, s16, s32, s32, s32, s32, s32) asm("func_8004257C");
/* Draw the digits of `str` 12 pixels apart (other characters leave a gap), in `col` dimmed by
 * the menu fade level. */
void func_801DDA04(s32 x, s32 y, u8 *str, s32 a3, s32 col) {
    u8 *c;
    s32 d;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4_o3_1DFDFC_b744 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4_o3_1DFDFC_b744 / 128;
    c[2] = c[2] * D_801F40D4_o3_1DFDFC_b744 / 128;
    for (; *str != 0; str++, x += 12) {
        if (*str >= '0' && *str <= '9') {
            d = 0;
            if (*str != '0') {
                d = *str - '0';
            }
            func_8004257C_o3_b744(x, y, D_801F4000_o3_1DFE30_b744, d + 9, a3, 0, col);
        }
    }
}

s32 func_801DDA04_b12(s32, s32, s32, s32, s32) asm("func_801DDA04");
void func_801DDB38(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_801DDA04_b12(arg0, arg1, arg2, arg3, 0x808080);
}

void func_8004257C_hDB60(s16, s16, s32, s32, s32, s32, s32) asm("func_8004257C");
extern s32 D_801DFDFC_hDB60 asm("D_801DFDFC");
extern s32 D_801DFE30_hDB60 asm("D_801DFE30");
void func_801DDB60(s32 x, s32 y, u8 *s, s32 col, s32 arg4) {
    u8 *p;
    s32 c;
    s32 glyph;

    *(u8 *)&col = *(u8 *)&col * D_801DFDFC_hDB60 / 128;
    p = (u8 *)&col;
    p[1] = p[1] * D_801DFDFC_hDB60 / 128;
    p[2] = p[2] * D_801DFDFC_hDB60 / 128;
    c = *s;
    if (c != 0) {
        do {
            if ((u32)(c - '0') < 11 || c == ',') {
                if ((u8)c == '0') {
                    glyph = 0;
                } else if ((u8)c == ':') {
                    glyph = 14;
                } else if ((u8)c == ',') {
                    glyph = 11;
                } else {
                    glyph = *s - '0';
                }
                func_8004257C_hDB60(x, y, D_801DFE30_hDB60, glyph + 0x15, arg4, 0, col);
            }
            s++;
            c = *s;
            x += 8;
        } while (c != 0);
    }
}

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

s32 func_801DDE90(s32 arg0, s32 arg1)
{
  unsigned short new_var;
  new_var = *((s32 *) ((arg1 * 2) + arg0));
  return arg0 + new_var;
}

/* near-twin of func_801D68BC (0 immediates changed) */
extern s32 D_801F40D4_h_1DFDFC_b745 asm("D_801DFDFC");
void func_8004257C_h_b745(s16, s16, s32, s32, s32, s32, s32) asm("func_8004257C");
/* Draw with the colour (packed r, g, b bytes) dimmed by the menu fade level (D_801DFDFC / 128). */
void func_801DDEA4(s16 x, s16 y, s32 a2, s32 a3, s32 a4, s32 a5, s32 col) {
    u8 *c;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4_h_1DFDFC_b745 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4_h_1DFDFC_b745 / 128;
    c[2] = c[2] * D_801F40D4_h_1DFDFC_b745 / 128;
    func_8004257C_h_b745(x, y, a2, a3, a4, a5, col);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2; } PF3_DF5C;
extern PF3_DF5C *D_1F800014_hmDF5C asm("D_1F800014");
extern s16 D_801DFE00_hmDF5C asm("D_801DFE00"); extern s16 D_801DFE02_hmDF5C asm("D_801DFE02"); void AddPrim_hmDF5C(void *, void *) asm("AddPrim");
void func_801DDF5C(s32 x, s32 y, s32 flag, void *ot) { PF3_DF5C *p = D_1F800014_hmDF5C; D_1F800014_hmDF5C = p + 1; ((u8 *)p)[3] = 4; p->code = 0x20; p->x0 = x; p->y0 = y; p->x1 = x; p->y1 = y + 0xC; p->x2 = x + 0x17; p->y2 = y + 6; if (flag != 0) { p->r0 = D_801DFE00_hmDF5C; p->g0 = D_801DFE00_hmDF5C - 0x80; p->b0 = D_801DFE00_hmDF5C - 0x80; if (D_801DFE00_hmDF5C > 0xF0) { D_801DFE02_hmDF5C = -1; } else if (D_801DFE00_hmDF5C < 0x90) { D_801DFE02_hmDF5C = 1; } D_801DFE00_hmDF5C += D_801DFE02_hmDF5C * 2; } else { p->r0 = 0x80; p->g0 = 0; p->b0 = 0; } AddPrim_hmDF5C(ot, p); }

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DE058);

s32 func_801DF0F8_b5(s32, s32, s32, s16, s32, s32, s32, s32, s32) asm("func_801DF0F8");
extern s32 D_801DFE8C_b5 asm("D_801DFE8C");

void func_801DE23C(s32 arg0, s32 arg1, s16 arg2, s32 arg3) {
    func_801DF0F8_b5(arg0, arg1, 0x1000, arg2, 0, 0, D_801DFE8C_b5, arg3, 0x707070);
}

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DE288);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DE804);

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } SP_ED8C;
typedef struct { u32 tag; u32 code; } DT_ED8C;
extern u8 *D_1F800014_hmED8C asm("D_1F800014"); extern s32 D_801DFDFC_hmED8C asm("D_801DFDFC"); void AddPrim_hmED8C(void *, void *) asm("AddPrim"); u16 GetClut_hmED8C(s32, s32) asm("GetClut");
void func_801DED8C(void *ot) { u32 col; s32 i, j; SP_ED8C *p; DT_ED8C *t; col = 0x808080; ((u8 *)&col)[0] = ((u8 *)&col)[0] * D_801DFDFC_hmED8C / 128; ((u8 *)&col)[1] = ((u8 *)&col)[1] * D_801DFDFC_hmED8C / 128; ((u8 *)&col)[2] = ((u8 *)&col)[2] * D_801DFDFC_hmED8C / 128; for (j = 0; j < 7; j++) { for (i = 0; i < 8; i++) { p = (SP_ED8C *)D_1F800014_hmED8C; D_1F800014_hmED8C = (u8 *)(p + 1); p->y0 = j << 6; p->x0 = i << 6; p->u0 = 0; p->v0 = 0x80; p->w = 0x40; p->h = 0x40; p->clut = GetClut_hmED8C(0x380, 0xC0); *(u32 *)&p->r0 = col; ((u8 *)p)[3] = 4; p->code = 0x64; AddPrim_hmED8C(ot, p); } } t = (DT_ED8C *)D_1F800014_hmED8C; D_1F800014_hmED8C = (u8 *)(t + 1); ((u8 *)t)[3] = 1; t->code = 0xE100020E; AddPrim_hmED8C(ot, t); }

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFC94);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCAC);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCB0);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCC0);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCC4);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCD0);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCD4);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DEF10);

INCLUDE_ASM("asm/ov_shop/nonmatchings/shop_801D2804", func_801DF0F8);

/* near-twin of func_801D5D98 (0 immediates changed) */
extern volatile s32 D_801D61B0_801D5D98_1DFD04_b746 asm("D_801DFD04");
s32 DrawSync_801D5D98_b746(s32) asm("DrawSync");
void func_8003D504_801D5D98_b746(s32) asm("func_8003D504");
s32 func_8003D8F4_801D5D98_b746(s32, s32, s32) asm("func_8003D8F4");
void func_80044EE0_801D5D98_b746(s32) asm("func_80044EE0");
void func_8004582C_801D5D98_b746(s32) asm("func_8004582C");
void func_80045F14_801D5D98_b746(s32, s32, s32) asm("func_80045F14");
void func_800DC7EC_801D5D98_b746(s32, s32, s32, s32, s32) asm("func_800DC7EC");
/* Allocates a 0x7220-byte buffer, fills it from `arg0 + 0xD`, uploads it (with D_801DFD04 set
 * while the transfer runs), then frees it. */
void func_801DF32C(s32 arg0) {
    s32 buf;

    func_8004582C_801D5D98_b746(9);
    buf = func_8003D8F4_801D5D98_b746(0x7220, 0, 6);
    func_80045F14_801D5D98_b746(arg0 + 0xD, buf, 0);
    func_80044EE0_801D5D98_b746(0);
    D_801D61B0_801D5D98_1DFD04_b746 = 1;
    func_800DC7EC_801D5D98_b746(buf, 0, 0x1C2, 0x2C0, 0);
    DrawSync_801D5D98_b746(0);
    D_801D61B0_801D5D98_1DFD04_b746 = 0;
    func_8003D504_801D5D98_b746(buf);
}

s32 func_8004A18C_b13(s32, s32, s32, s32) asm("func_8004A18C");
void func_801DF3C4(s32 arg0) {
    func_8004A18C_b13(arg0, 0x40, 0x80, 0x7F);
}

s32 func_8004A18C_b14(s32, s32, s32, s32) asm("func_8004A18C");
void func_801DF3EC(s32 arg0, s32 arg1) {
    func_8004A18C_b14(arg0, arg1, 0x80, 0x7F);
}
