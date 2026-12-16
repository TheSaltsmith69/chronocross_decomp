#include "common.h"

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D2804);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D28B0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D2DB4);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D2EE4);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D3174);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D38CC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D39C0);

s32 VSync_b15(s32) asm("VSync");
s32 func_8003F8C4_b15(s32 *) asm("func_8003F8C4");
extern s32 D_801F4078_b15 asm("D_801F4078");

void func_801D3A18(void) {
    VSync_b15(0);
    func_8003F8C4_b15(&D_801F4078_b15);
}

s32 VSync_b16(s32) asm("VSync");
extern s32 D_801F31B4_b16 asm("D_801F31B4");
extern s32 D_801F31B8_b16 asm("D_801F31B8");

void func_801D3A44(void) {
    D_801F31B4_b16 = VSync_b16(1) - D_801F31B8_b16;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D3A74);

void func_801D3F7C(void) {
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D3F84);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D4108);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D420C);

s32 func_801D4108_b17(s32, s32, s32) asm("func_801D4108");
s32 func_801D420C_b17(s32, s32) asm("func_801D420C");

void func_801D427C(s32 arg0) {
    func_801D4108_b17(0x13A, 0xC8, 8);
    func_801D4108_b17(0x23A, 0xC8, 9);
    func_801D420C_b17(arg0, 1);
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D42C8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D4330);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D4460);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D4BE4);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D4EC8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D4F1C);

/* near-twin of func_801D451C (0 immediates changed) */
typedef struct { s16 x, y, w, h; } Rect_c;
void LoadImage_c_b0_b703(Rect_c *, u16 *) asm("LoadImage");
s32 DrawSync_c_b0_b703(s32) asm("DrawSync");
void func_801D3C94_c_b0_1D54F8_b703(void) asm("func_801D54F8");
/* Upload a 4-colour CLUT to (0x310, 0xC8) and redraw. */
void func_801D51A4(void) {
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
    LoadImage_c_b0_b703(&r, clut);
    DrawSync_c_b0_b703(0);
    func_801D3C94_c_b0_1D54F8_b703();
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D5210);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D5440);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D54F8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D562C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D57C4);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F1B9C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D59AC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D5C04);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D5F58);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D6130);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D61CC);

s32 func_801D61CC_b9(s32, s32, s32, s32, s32) asm("func_801D61CC");
void func_801D6300(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_801D61CC_b9(arg0, arg1, arg2, arg3, 0x808080);
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D6328);

s32 func_801D6328_b2(s32, s32, s32, s32, s32) asm("func_801D6328");

void func_801D6490(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_801D6328_b2(arg0, arg1, arg2, 0x808080, arg3);
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D64B8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D6618);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D6740);

/* near-twin of func_801D5208 (0 immediates changed) */
extern u8 D_8005783C_b4_b704[] asm("D_8005783C");
extern u8 D_800719B0_b4_b704[] asm("D_800719B0");
/* Record B of table A: table 1 is 16-byte records at D_800719B0; the others are offset tables in
 * the D_8005783C archive (offset of table A at +4 + A*4, then u16 offsets of its records). */
u8 *func_801D6860(s32 a, s32 b) {
    u8 *base = D_8005783C_b4_b704;
    u8 *t;

    if (a == 1) {
        return D_800719B0_b4_b704 + b * 16;
    }
    t = base + ((s32 *)base)[a + 1];
    return t + ((u16 *)t)[b];
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D68A8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D68BC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D6974);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D6A70);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D6B6C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D6C98);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D6D60);

s32 func_801D8B14_b3(s32, s32, s32, s16, s32, s32, s32, s32, s32) asm("func_801D8B14");
extern s32 D_801F4084_b3 asm("D_801F4084");

void func_801D6F44(s32 arg0, s32 arg1, s16 arg2, s32 arg3) {
    func_801D8B14_b3(arg0, arg1, 0x1000, arg2, 0, 0, D_801F4084_b3, arg3, 0x707070);
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D6F90);

extern s32 D_801F31DC_b18 asm("D_801F31DC");

void func_801D79C4(s32 arg0) {
    D_801F31DC_b18 = arg0;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F1FD0);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F1FD4);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", jtbl_801F1FDC);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", jtbl_801F20DC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D79D0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D8044);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D836C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D85A8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D8600);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D8784);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D8930);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D8B14);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D8D48);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D8E10);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D8E54);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D8E98);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D8F28);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D9080);

s32 func_8004A18C_b10(s32, s32, s32, s32) asm("func_8004A18C");
void func_801D9220(s32 arg0) {
    func_8004A18C_b10(arg0, 0x40, 0x80, 0x7F);
}

s32 func_8004A18C_b11(s32, s32, s32, s32) asm("func_8004A18C");
void func_801D9248(s32 arg0, s32 arg1) {
    func_8004A18C_b11(arg0, arg1, 0x80, 0x7F);
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D926C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D937C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D9430);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D958C);

extern s32 D_801F3258_b19 asm("D_801F3258");

s32 func_801D9620(void) {
    return D_801F3258_b19;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D9630);

s32 func_800DC498_b20(s32, s32) asm("func_800DC498");
s32 func_800DC624_b20() asm("func_800DC624");
extern s32 D_801F4120_b20 asm("D_801F4120");

void func_801D96D0(void) {
    func_800DC498_b20(5, 0x11);
    func_800DC624_b20();
    D_801F4120_b20 = 0;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D9700);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D9A1C);

s32 SetRotMatrix_b21(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b21(s32) asm("SetTransMatrix");
s32 func_80094140_b21() asm("func_80094140");
s32 func_80094318_b21(s32) asm("func_80094318");
s32 func_80098BFC_b21(s32, s32 *) asm("func_80098BFC");
s32 func_8009950C_b21(s32, s32) asm("func_8009950C");
s32 func_8009CDDC_b21(s32, s32) asm("func_8009CDDC");
s32 func_801DB154_b21(s32, s32) asm("func_801DB154");
s32 func_801DB34C_b21(s32, s32) asm("func_801DB34C");
s32 func_801DB9B0_b21(s32, s32, s32) asm("func_801DB9B0");
extern s32 D_800A123C_b21 asm("D_800A123C");
extern s32 D_800A1274_b21 asm("D_800A1274");

void func_801DB088(s32 arg0, s32 arg1) {
    s32 sp10;
    s32 temp_s0;

    func_80094140_b21();
    func_80094318_b21(arg0);
    sp10 = D_800A123C_b21;
    func_80098BFC_b21(arg0, &sp10);
    SetRotMatrix_b21(D_800A1274_b21);
    temp_s0 = arg1 + 0x190;
    SetTransMatrix_b21(D_800A1274_b21);
    func_8009CDDC_b21(arg0, arg1);
    func_801DB154_b21(arg0, D_800A123C_b21);
    func_801DB34C_b21(arg0, temp_s0);
    func_8009950C_b21(arg0, arg1);
    func_801DB9B0_b21(arg0, 0, temp_s0);
    func_801DB9B0_b21(arg0, 1, temp_s0);
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DB154);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DB34C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DB470);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DB6C0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DB9B0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DBBD0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DBCB4);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DBEE4);

extern s32 D_801F42C8_b22 asm("D_801F42C8");

s32 *func_801DC170(void) {
    return &D_801F42C8_b22;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DC17C);

s32 func_8003B610_b23(s32) asm("func_8003B610");
s32 func_80041F0C_b23(s32, s32) asm("func_80041F0C");

void func_801DC270(void) {
    func_8003B610_b23(func_80041F0C_b23(0xA, 0x313064));
    func_8003B610_b23(func_80041F0C_b23(0xA, 0x323064));
    func_8003B610_b23(func_80041F0C_b23(0xA, 0x657A616B));
    func_8003B610_b23(func_80041F0C_b23(0xA, 0x656B6179));
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DC2E8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DCC20);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DD30C);

s32 func_8003D8F4_b24(s32, s32, s32) asm("func_8003D8F4");
s32 func_80044924_b24(s32) asm("func_80044924");
s32 func_8004582C_b24(s32) asm("func_8004582C");
s32 func_80046698_b24(s32 *, s32, s32) asm("func_80046698");
extern s32 D_801F4350_b24 asm("D_801F4350");
extern s32 D_801F4354_b24 asm("D_801F4354");
extern s32 D_801F4360_b24 asm("D_801F4360");

void func_801DDB6C(void) {
    s32 temp_v0;

    func_8004582C_b24(9);
    D_801F4350_b24 = func_8003D8F4_b24(func_80044924_b24(6), 0, 6);
    temp_v0 = func_8003D8F4_b24(func_80044924_b24(7), 0, 6);
    D_801F4354_b24 = temp_v0;
    *(s32 *)(u8 *)(&D_801F4360_b24) = 6;
    *(s32 *)((u8 *)(&D_801F4360_b24) + 8) = 7;
    *(s32 *)((u8 *)(&D_801F4360_b24) + 0xC) = temp_v0;
    *(s32 *)((u8 *)(&D_801F4360_b24) + 0x14) = 0;
    *(s32 *)((u8 *)(&D_801F4360_b24) + 4) = (s32) D_801F4350_b24;
    func_80046698_b24(&D_801F4360_b24, 0, D_801F4350_b24);
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DDC00);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DDC68);

s32 func_800DC498_b25(s32, s32) asm("func_800DC498");
s32 func_800DC624_b25() asm("func_800DC624");
extern s32 D_801F4138_b25 asm("D_801F4138");
extern s32 D_801F4380_b25 asm("D_801F4380");
extern s32 D_801F4384_b25 asm("D_801F4384");

void func_801DDDBC(void) {
    func_800DC498_b25(0xE0, 0xC);
    func_800DC624_b25();
    D_801F4384_b25 = 0;
    D_801F4138_b25 = 0;
    D_801F4380_b25 = 0;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F23AC);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F23B4);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DDDFC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DE0E8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DF710);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DF7DC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DF874);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DFB2C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DFBDC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DFC38);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DFD00);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DFD58);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DFD9C);

extern s32 D_801F4350_b26 asm("D_801F4350");

s32 func_801DFDDC(s32 arg0) {
    return *(u8 *)((u8 *)(((arg0 * 0x2C) + D_801F4350_b26)) + 0x12) & 0xF;
}

extern s32 D_801F4350_b27 asm("D_801F4350");

s32 func_801DFE08(s32 arg0) {
    return *(u8 *)((u8 *)(((arg0 * 0x2C) + D_801F4350_b27)) + 6) - 1;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F23C0);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F23C4);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F23C8);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F23CC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DFE34);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DFFE0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E02F4);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E03B0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E044C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E0518);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E057C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E0630);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E08D8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E0A54);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E0B28);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E0D34);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E0F34);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E1088);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E1254);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E12DC);

extern s32 D_801F32E0_b28 asm("D_801F32E0");
extern s32 D_801F32E4_b28 asm("D_801F32E4");

void func_801E134C(void) {
    D_801F32E4_b28 = 3;
    D_801F32E0_b28 = 1;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E1368);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E13B4);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E1470);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E150C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E1DC8);

s32 func_801D79D0_b29(s32, s32, s32, s32) asm("func_801D79D0");
extern s32 D_8007EE0C_b29 asm("D_8007EE0C");

void func_801E2F24(void) {
    func_801D79D0_b29(0, D_8007EE0C_b29 + 0x14, 1, 3);
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E2F58);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E5318);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E53E8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E554C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E559C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E55E8);

extern s32 D_801F4438_b30 asm("D_801F4438");
extern s32 D_801F443C_b30 asm("D_801F443C");

void func_801E5630(s32 arg0, s32 arg1) {
    D_801F4438_b30 = arg0;
    D_801F443C_b30 = arg1;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E5644);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E56C0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E5730);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E5794);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E5888);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E59BC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E7318);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E73F4);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E742C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E7534);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E75D8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E7D00);

s32 PadInfoAct_b31(s32, s32, s32) asm("PadInfoAct");

s32 func_801E7DD0(void) {
    return PadInfoAct_b31(0, -1, 1) != 0;
}

extern u8 D_8007E9FC_b32 asm("D_8007E9FC");

s32 func_801E7DF8(void) {
    return D_8007E9FC_b32 != 0;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E7E08);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E7E78);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E7EF0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E7F84);

extern s32 D_800641A4_b33 asm("D_800641A4");
extern s32 D_800641A8_b33 asm("D_800641A8");
extern s32 D_800641AC_b33 asm("D_800641AC");
extern s32 D_800641B0_b33 asm("D_800641B0");

void func_801E7FF8(s32 arg0) {
    switch (arg0) {                                 /* irregular */
    case 0:
        D_800641A4_b33 = 0x76543201;
        D_800641AC_b33 = 0x3210;
        return;
    case 1:
        D_800641A8_b33 = 0x76543201;
        D_800641B0_b33 = 0x3210;
        return;
    }
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E804C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E8110);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E8878);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E89A4);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E8AD0);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F246C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E8B50);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E8C84);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E904C);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F24A0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E91A8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E9390);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F24F0);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F24FC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E9544);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E9718);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E98CC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E99F4);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E9AE8);

void func_8003D504_b34(s32) asm("func_8003D504");
s32 func_80044EE0_b34(s32) asm("func_80044EE0");
s32 func_800DC7EC_b34(s32, s32, s32, s32, s32) asm("func_800DC7EC");
extern s32 D_801F36EC_b34 asm("D_801F36EC");
extern s32 D_801F36FC_b34 asm("D_801F36FC");
extern s32 D_801F4468_b34 asm("D_801F4468");

void func_801E9B80(void) {
    if ((func_80044EE0_b34(1) == 0) && (D_801F36EC_b34 != 0)) {
        D_801F36EC_b34 = 0;
        func_800DC7EC_b34(D_801F4468_b34, 0x100, 0x1FD, 0x380, 0);
        D_801F36FC_b34 = 1;
        func_8003D504_b34(D_801F4468_b34);
    }
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E9BEC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E9D38);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EA648);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EAA28);

extern s8 D_8006B458_b35 asm("D_8006B458");
extern s8 D_8007E9FD_b35 asm("D_8007E9FD");
extern s16 D_8007EE08_b35 asm("D_8007EE08");

void func_801EAA90(void) {
    D_8006B458_b35 = 1;
    D_8007E9FD_b35 = 0;
    D_8007EE08_b35 = 0;
}

extern s8 D_8006B458_b36 asm("D_8006B458");

void func_801EAAB0(void) {
    D_8006B458_b36 = 0;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EAABC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EB080);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EB1B8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EB224);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EB36C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EB530);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F2D04);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EB7C0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EBD44);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EBE98);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EBF68);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EC158);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EC2D0);

extern s32 D_801F44C0_b37 asm("D_801F44C0");
extern s32 D_801F44C4_b37 asm("D_801F44C4");
extern s32 D_801F44C8_b37 asm("D_801F44C8");

void func_801EE910(s32 arg0) {
    D_801F44C0_b37 = arg0;
    D_801F44C4_b37 = arg0 + 4;
    D_801F44C8_b37 = 0;
}

extern s32 *D_801F44C0_b38 asm("D_801F44C0");
extern s32 D_801F44C8_b38 asm("D_801F44C8");

void func_801EE930(void) {
    *D_801F44C0_b38 = D_801F44C8_b38;
    D_801F44C8_b38 = 0;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EE950);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EE9EC);

/* twin of func_800DC308 */
extern s32 D_801F44D0;
void func_801EEA68(void) {
    D_801F44D0 = 1;
}

/* twin of func_800DC308 */
extern s32 D_801F44D4;
void func_801EEA78(void) {
    D_801F44D4 = 1;
}

/* twin of func_800DC308 */
extern s32 D_801F44DC;
void func_801EEA88(void) {
    D_801F44DC = 1;
}

/* twin of func_800DC308 */
extern s32 D_801F44D8;
void func_801EEA98(void) {
    D_801F44D8 = 1;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EEAA8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EEAE8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EEB68);

s32 TestEvent_b39(s32) asm("TestEvent");
extern s32 D_801F4B80_b39 asm("D_801F4B80");
extern s32 D_801F4B84_b39 asm("D_801F4B84");
extern s32 D_801F4B88_b39 asm("D_801F4B88");
extern s32 D_801F4B8C_b39 asm("D_801F4B8C");

void func_801EEC00(void) {
    TestEvent_b39(D_801F4B80_b39);
    TestEvent_b39(D_801F4B84_b39);
    TestEvent_b39(D_801F4B88_b39);
    TestEvent_b39(D_801F4B8C_b39);
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EEC58);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EEE38);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EEE98);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EEEF8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EEFD4);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EF0CC);

s32 close_b40(s32) asm("close");
extern s32 D_801F4668_b40 asm("D_801F4668");

void func_801EF1C4(void) {
    if (D_801F4668_b40 != 0) {
        close_b40(D_801F4668_b40);
    }
    D_801F4668_b40 = 0;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EF1FC);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F3110);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F3114);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EF26C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EF820);

s32 CloseEvent_b41(s32) asm("CloseEvent");
s32 func_80022964_b41() asm("func_80022964");
s32 func_80022974_b41() asm("func_80022974");
extern s8 D_8006B43F_b41 asm("D_8006B43F");
extern s32 D_801F468C_b41 asm("D_801F468C");
extern s32 D_801F4690_b41 asm("D_801F4690");
extern s32 D_801F4694_b41 asm("D_801F4694");
extern s32 D_801F4698_b41 asm("D_801F4698");
extern s32 D_801F4B80_b41 asm("D_801F4B80");
extern s32 D_801F4B84_b41 asm("D_801F4B84");
extern s32 D_801F4B88_b41 asm("D_801F4B88");
extern s32 D_801F4B8C_b41 asm("D_801F4B8C");

void func_801EFA44(void) {
    func_80022964_b41();
    CloseEvent_b41(D_801F468C_b41);
    CloseEvent_b41(D_801F4690_b41);
    CloseEvent_b41(D_801F4694_b41);
    CloseEvent_b41(D_801F4698_b41);
    CloseEvent_b41(D_801F4B80_b41);
    CloseEvent_b41(D_801F4B84_b41);
    CloseEvent_b41(D_801F4B88_b41);
    CloseEvent_b41(D_801F4B8C_b41);
    func_80022974_b41();
    D_8006B43F_b41 = 1;
}

s32 func_801EEE38_b42(s32) asm("func_801EEE38");
extern s32 D_801F3CA4_b42 asm("D_801F3CA4");
extern s32 D_801F3CB0_b42 asm("D_801F3CB0");

void func_801EFAF4(void) {
    if ((D_801F3CA4_b42 == 0) && (func_801EEE38_b42(D_801F3CB0_b42 * 0x10) != 0)) {
        D_801F3CA4_b42 = 7;
    }
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EFB3C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EFBB0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EFE24);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EFF3C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801F0058);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801F057C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801F05AC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801F0608);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801F10D4);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801F1188);

/* twin of func_800AA1CC */
extern s32 D_801F3CD0;
void func_8003D504(s32);
void func_801F1B44(void) {
    if (D_801F3CD0) {
        func_8003D504(D_801F3CD0);
        D_801F3CD0 = 0;
    }
}
