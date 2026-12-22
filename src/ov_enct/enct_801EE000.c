#include "common.h"

extern s32 D_8007ED6C;
void func_800C3D98(void);
void func_800C3E60(void);
void SetRotMatrix(s32);
void SetTransMatrix(s32);

void func_801EE000(void) {
    while (1) {
        func_800C3D98();
        SetRotMatrix(D_8007ED6C);
        SetTransMatrix(D_8007ED6C);
        func_800C3E60();
    }
}

extern s32 D_8007ED6C_hmE040 asm("D_8007ED6C"); s32 func_80044DD4_hmE040(void) asm("func_80044DD4"); void func_800C3D98_hmE040(void) asm("func_800C3D98"); void func_800C3E60_hmE040(void) asm("func_800C3E60"); void SetRotMatrix_hmE040(s32) asm("SetRotMatrix"); void SetTransMatrix_hmE040(s32) asm("SetTransMatrix");
void func_801EE040(void) { while (func_80044DD4_hmE040()) { func_800C3D98_hmE040(); SetRotMatrix_hmE040(D_8007ED6C_hmE040); SetTransMatrix_hmE040(D_8007ED6C_hmE040); func_800C3E60_hmE040(); } }

void func_801EE0A0(void) {
    func_800C3D98();
    SetRotMatrix(D_8007ED6C);
    SetTransMatrix(D_8007ED6C);
    func_800C3E60();
}

void func_801EE0E4(void) {
    func_800C3D98();
    SetRotMatrix(D_8007ED6C);
    SetTransMatrix(D_8007ED6C);
}

/* twin of func_8003DD14 */
void f_3D504_t_0C3E60(void) asm("func_800C3E60");
void func_801EE120(void) {
    f_3D504_t_0C3E60();
}

void func_801EE140(u8 *arg0) {
    *(s8 *)(arg0 + 0x18) = 1;
    *(s8 *)(arg0 + 0x16) = 1;
    *(s16 *)(arg0 + 0x66) = 0xA;
    *(s16 *)(arg0 + 0x68) = 0x100;
    *(s8 *)(arg0 + 0x19) = 0;
    *(s8 *)(arg0 + 0x1A) = 0;
    *(s8 *)(arg0 + 0x1B) = 0;
    *(s16 *)(arg0 + 0x64) = 0;
    *(s16 *)(arg0 + 0x6A) = 0xD8;
}

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801EE178);

s32 func_80041F0C_n6(s32, s32) asm("func_80041F0C");
void func_80041F6C_n6(s32) asm("func_80041F6C");
extern s32 D_800DA620;
extern u8 D_801F4D9C_n6[] asm("D_801F4D9C");

/* Read a little-endian word from the table at byte offset `ofs`, open it with mode 3,
 * remember the handle and start it. */
void func_801EE2F4(u8 ofs) {
    s32 h;

    h = func_80041F0C_n6(3, D_801F4D9C_n6[ofs] + (D_801F4D9C_n6[ofs + 1] << 8)
                                + (D_801F4D9C_n6[ofs + 2] << 16) + (D_801F4D9C_n6[ofs + 3] << 24));
    D_800DA620 = h;
    func_80041F6C_n6(h);
}

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801EE364);

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801EE5A8);

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801EE850);

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801EEC54);

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801EED70);

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801EEE64);

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801EF858);

s32 func_801EFB78(u8 *a0, u8 a1) {
    u32 w;
    u32 h;
    w = (a0[11] << 24) + (a0[10] << 16) + (a0[9] << 8) + a0[8];
    a0 += w;
    w = (a0[13] << 8) + a0[12];
    h = (a0[15] << 8) + a0[14];
    if (a1 == 0) {
        if (w >> 6) {
            return (u16)w >> 6;
        }
        return 1;
    }
    if (h <= 0x80) {
        return 0x80;
    }
    return 0x100;
}

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801EFC00);

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801F0914);

s32 func_8003D8F4_b46(s32, s32, s32) asm("func_8003D8F4");
s32 func_8003DB78_b46(s32 *) asm("func_8003DB78");
s32 func_80044924_b46(s32) asm("func_80044924");
s32 func_8004582C_b46(s32) asm("func_8004582C");
s32 func_80046698_b46(s32 *, s32) asm("func_80046698");
s32 func_801EE040_b46() asm("func_801EE040");
extern s32 D_8006EBB8_b46 asm("D_8006EBB8");
extern s32 D_800DA6D0_b46 asm("D_800DA6D0");
extern s8 D_800DA6F0_b46 asm("D_800DA6F0");
extern s32 D_800DAE00_b46 asm("D_800DAE00");
extern s32 D_800DDCD0_b46 asm("D_800DDCD0");
extern s32 D_800DDEF0_b46 asm("D_800DDEF0");
extern s16 D_800DDF40_b46 asm("D_800DDF40");
extern s32 D_801F4EA0_b46 asm("D_801F4EA0");
extern s32 D_801F4EA4_b46 asm("D_801F4EA4");
extern s32 D_801F4EA8_b46 asm("D_801F4EA8");
extern s32 D_801F4EAC_b46 asm("D_801F4EAC");
extern s32 D_801F4EB0_b46 asm("D_801F4EB0");
extern s32 D_80355D3C_b46 asm("D_80355D3C");
extern s32 D_80355DA4_b46 asm("D_80355DA4");
extern s32 D_80355DB4_b46 asm("D_80355DB4");

void func_801F0B08(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;

    func_8004582C_b46(6);
    D_800DDF40_b46 = 0;
    D_800DA6F0_b46 = 0;
    temp_v0 = func_8003D8F4_b46(func_80044924_b46(0x8B), 1, 3);
    D_801F4EA4_b46 = temp_v0;
    *(s32 *)(u8 *)(&D_800DDCD0_b46) = 0x8B;
    *(s32 *)((u8 *)(&D_800DDCD0_b46) + 4) = temp_v0;
    temp_v0_2 = func_8003D8F4_b46(func_80044924_b46(0x88), 1, 3);
    D_801F4EA0_b46 = temp_v0_2;
    *(s32 *)((u8 *)(&D_800DDCD0_b46) + 8) = 0x88;
    *(s32 *)((u8 *)(&D_800DDCD0_b46) + 0xC) = temp_v0_2;
    temp_v0_3 = func_8003D8F4_b46(func_80044924_b46(0x87), 1, 3);
    D_801F4EAC_b46 = temp_v0_3;
    *(s32 *)((u8 *)(&D_800DDCD0_b46) + 0x10) = 0x87;
    *(s32 *)((u8 *)(&D_800DDCD0_b46) + 0x14) = temp_v0_3;
    temp_v0_4 = func_8003D8F4_b46(func_80044924_b46(0x89), 1, 3);
    D_801F4EA8_b46 = temp_v0_4;
    *(s32 *)((u8 *)(&D_800DDCD0_b46) + 0x18) = 0x89;
    *(s32 *)((u8 *)(&D_800DDCD0_b46) + 0x1C) = temp_v0_4;
    temp_v0_5 = func_8003D8F4_b46(func_80044924_b46(0x8A), 1, 3);
    D_801F4EB0_b46 = temp_v0_5;
    *(s32 *)((u8 *)(&D_800DDCD0_b46) + 0x20) = 0x8A;
    *(s32 *)((u8 *)(&D_800DDCD0_b46) + 0x24) = temp_v0_5;
    func_8003DB78_b46(&D_80355DA4_b46);
    temp_v0_6 = func_8003D8F4_b46(func_80044924_b46(0x8C), 0, 3);
    D_800DA6D0_b46 = temp_v0_6;
    *(s32 *)((u8 *)(&D_800DDCD0_b46) + 0x28) = 0x8C;
    *(s32 *)((u8 *)(&D_800DDCD0_b46) + 0x2C) = temp_v0_6;
    func_8003DB78_b46(&D_80355DB4_b46);
    temp_v0_7 = func_8003D8F4_b46(func_80044924_b46(0x8D), 0, 3);
    D_8006EBB8_b46 = temp_v0_7;
    *(s32 *)((u8 *)(&D_800DDCD0_b46) + 0x30) = 0x8D;
    *(s32 *)((u8 *)(&D_800DDCD0_b46) + 0x34) = temp_v0_7;
    func_8003DB78_b46(&D_80355D3C_b46);
    temp_v0_8 = func_8003D8F4_b46(func_80044924_b46(0x8E), 0, 3);
    D_800DDEF0_b46 = temp_v0_8;
    *(s32 *)((u8 *)(&D_800DDCD0_b46) + 0x38) = 0x8E;
    *(s32 *)((u8 *)(&D_800DDCD0_b46) + 0x3C) = temp_v0_8;
    *(s32 *)((u8 *)(&D_800DDCD0_b46) + 0x40) = 0;
    *(s32 *)((u8 *)(&D_800DDCD0_b46) + 0x44) = 0;
    func_80046698_b46(&D_800DDCD0_b46, 0x80);
    func_801EE040_b46();
    D_800DAE00_b46 = 0;
}

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801F0CEC);

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801F117C);

typedef struct { u8 pad[0x16E]; s16 h; u8 pad2[0x438 - 0x170]; } S15A8_h15A8;
extern S15A8_h15A8 D_800DB078_h15A8[] asm("D_800DB078");
extern void func_801F117C_h15A8() asm("func_801F117C");
void func_801F15A8(u8 a0) {
    D_800DB078_h15A8[a0].h = -1;
    func_801F117C_h15A8(a0);
}

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801F15F0);

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801F1864);

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801F1A28);

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801F1BD8);

extern u8 D_80355D8C_h20F4[] asm("D_80355D8C");
extern u8 *D_800DA6F4_h20F4 asm("D_800DA6F4");
extern u8 D_800DDF4A_h20F4 asm("D_800DDF4A");
extern void func_8003DB78_h20F4() asm("func_8003DB78");
extern s32 func_8003D8F4_h20F4() asm("func_8003D8F4");
void func_801F20F4(void) {
    func_8003DB78_h20F4(D_80355D8C_h20F4);
    D_800DA6F4_h20F4 = (u8 *)func_8003D8F4_h20F4(0x960, 0, 3);
    D_800DDF4A_h20F4 = 0;
}

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801F213C);

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801F24A0);

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801F25B4);

s32 func_8003D504_b47(s32) asm("func_8003D504");
extern u8 D_8006EB5D_b47 asm("D_8006EB5D");
extern s32 D_801F4EA0_b47 asm("D_801F4EA0");
extern s32 D_801F4EA4_b47 asm("D_801F4EA4");

void func_801F2AF8(void) {
    if (D_8006EB5D_b47 & 1) {
        func_8003D504_b47(D_801F4EA0_b47);
    }
    func_8003D504_b47(D_801F4EA4_b47);
}

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801F2B40);

s32 func_8003D504_b48(s32) asm("func_8003D504");
s32 func_800BA2C8_b48() asm("func_800BA2C8");
s32 func_801EE0A0_b48() asm("func_801EE0A0");
s32 func_801EE5A8_b48() asm("func_801EE5A8");
s32 func_801F0914_b48() asm("func_801F0914");
s32 func_801F0B08_b48() asm("func_801F0B08");
s32 func_801F0CEC_b48() asm("func_801F0CEC");
s32 func_801F1A28_b48() asm("func_801F1A28");
s32 func_801F1BD8_b48() asm("func_801F1BD8");
s32 func_801F213C_b48() asm("func_801F213C");
s32 func_801F25B4_b48() asm("func_801F25B4");
s32 func_801F2AF8_b48() asm("func_801F2AF8");
extern u8 D_8006EB5D_b48 asm("D_8006EB5D");
extern s32 D_801F4EA0_b48 asm("D_801F4EA0");

void func_801F2D90(void) {
    func_801EE5A8_b48();
    func_801F0B08_b48();
    func_801EE0A0_b48();
    func_801F213C_b48();
    func_800BA2C8_b48();
    func_801EE0A0_b48();
    func_801F0914_b48();
    if (!(D_8006EB5D_b48 & 1)) {
        func_8003D504_b48(D_801F4EA0_b48);
    }
    func_801F1BD8_b48();
    func_801EE0A0_b48();
    func_801F1A28_b48();
    func_801EE0A0_b48();
    func_801F0CEC_b48();
    func_801EE0A0_b48();
    func_801F25B4_b48();
    func_801F2AF8_b48();
}

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801F2E44);

typedef struct { u32 tag; u32 code[2]; } DS_2F34;
typedef struct { u32 tag; u32 code[5]; } DM_2F34;
typedef struct { s16 x, y, w, h; } R_2F34;
typedef struct { R_2F34 disp; R_2F34 screen; u8 a, b, c, d; } DE_2F34;
extern u8 D_8006B440_hm2F34 asm("D_8006B440");
void DrawPrim_hm2F34(void *) asm("DrawPrim"); s32 DrawSync_hm2F34(s32) asm("DrawSync"); void GetDispEnv_hm2F34(DE_2F34 *) asm("GetDispEnv"); void SetDrawMove_hm2F34(DM_2F34 *, R_2F34 *, s32, s32) asm("SetDrawMove"); s32 VSync_hm2F34(s32) asm("VSync"); void ClearImage_hm2F34(R_2F34 *, s32, s32, s32) asm("ClearImage");
void func_801F2F34(void) { DS_2F34 a; DM_2F34 mv; R_2F34 r; DE_2F34 env; DS_2F34 b; R_2F34 c; D_8006B440_hm2F34 = 0; ((u8 *)&a)[3] = 2; a.code[0] = 0xE6000001; a.code[1] = 0; DrawPrim_hm2F34(&a); DrawSync_hm2F34(0); GetDispEnv_hm2F34(&env); r = env.disp; SetDrawMove_hm2F34(&mv, &r, 0x1C0, 0x100); DrawPrim_hm2F34(&mv); DrawSync_hm2F34(0); ((u8 *)&b)[3] = 2; b.code[0] = 0xE6000000; b.code[1] = 0; DrawPrim_hm2F34(&b); DrawSync_hm2F34(0); VSync_hm2F34(0); c.x = 0; c.y = 0; c.w = 0x280; c.h = 0xE0; ClearImage_hm2F34(&c, 0xFF, 0xFF, 0xFF); DrawSync_hm2F34(0); }
