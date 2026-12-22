#include "common.h"

extern s32 func_80048B44_h5E04(s32, s32) asm("func_80048B44");
extern s32 D_801C68D8_h5E04 asm("D_801C68D8");
extern void func_8004582C_h5E04(s32) asm("func_8004582C");
extern void func_80048E6C_h5E04(s32, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_80048E6C");
extern s32 D_800DDEE8_h5E04 asm("D_800DDEE8");
extern void func_80041C0C_h5E04(s32) asm("func_80041C0C");
extern void func_8003D504_h5E04(s32) asm("func_8003D504");
extern s32 func_80044924_h5E04(s32) asm("func_80044924");
extern void func_8003D070_h5E04(s32, s32) asm("func_8003D070");
extern void func_80045F14_h5E04(s32, s32, s32) asm("func_80045F14");
extern void func_80041AEC_h5E04(s32) asm("func_80041AEC");
extern void func_80042004_h5E04(s32) asm("func_80042004");
extern void func_80041FD4_h5E04(s32) asm("func_80041FD4");
extern void func_80042214_h5E04(s32) asm("func_80042214");
extern void func_801C5FD0_h5E04(s32) asm("func_801C5FD0");
extern void func_801C6048_h5E04(s32) asm("func_801C6048");
extern void func_801C6174_h5E04() asm("func_801C6174");
extern void func_801C6328_h5E04() asm("func_801C6328");
extern void func_801C67E0_h5E04() asm("func_801C67E0");
extern s32 func_8002CEB4_h5E04(s32, s32) asm("func_8002CEB4");
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        D_801C68D8_h5E04 = func_80048B44_h5E04(0x20, 0);
        func_8004582C_h5E04(0xB);
        func_80048E6C_h5E04(0x53, D_801C68D8_h5E04, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 0x101:
        func_80041C0C_h5E04(D_800DDEE8_h5E04);
        func_8003D504_h5E04(D_800DDEE8_h5E04);
        func_8004582C_h5E04(0xB);
        func_8003D070_h5E04(func_80044924_h5E04(0x54), D_800DDEE8_h5E04);
        func_80045F14_h5E04(0x54, D_800DDEE8_h5E04, 0);
        break;
    case 0x102:
        func_80041AEC_h5E04(D_800DDEE8_h5E04);
        func_80042004_h5E04(D_800DDEE8_h5E04);
        func_80041FD4_h5E04(D_800DDEE8_h5E04);
        func_80042214_h5E04(D_800DDEE8_h5E04);
        break;
    case 0x103:
        func_801C5FD0_h5E04(0x5B);
        break;
    case 0x104:
        func_801C6048_h5E04(0x5B);
        break;
    case 0:
        func_801C6174_h5E04();
        break;
    case 1:
        func_801C6328_h5E04();
        break;
    case 2:
        func_801C67E0_h5E04();
        ret = func_8002CEB4_h5E04(2, arg1);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, arg1);
        break;
    }
    return ret;
}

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

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_h6174;
typedef struct { Kz_h6174 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h6174;
typedef struct { s32 w0, w4, w8; } El_h6174;
typedef struct { s16 x, y, w, h; } Rc_h6174;
extern El_h6174 *func_80041F0C_h6174(s32, s32) asm("func_80041F0C");
extern void *func_80041F6C_h6174(El_h6174 *) asm("func_80041F6C");
extern u8 D_8006B43E_h6174 asm("D_8006B43E");
extern Ac_h6174 *func_8003099C_h6174(s32) asm("func_8003099C");
extern Ac_h6174 *D_801C698C_h6174 asm("D_801C698C");
extern s32 D_801C696C_h6174 asm("D_801C696C");
extern void *D_801C697C_h6174 asm("D_801C697C");
extern void *D_801C6980_h6174 asm("D_801C6980");
extern void *D_801C6984_h6174 asm("D_801C6984");
extern void func_80097800_h6174(Kz_h6174 *) asm("func_80097800");
extern void func_8009635C_h6174(Kz_h6174 *, s32, s32) asm("func_8009635C");
extern void func_80096888_h6174(Kz_h6174 *) asm("func_80096888");
extern void func_800977C4_h6174(Kz_h6174 *, void *) asm("func_800977C4");
extern void func_800962E0_h6174(Kz_h6174 *, s32, s32) asm("func_800962E0");
extern void MoveImage_h6174(Rc_h6174 *, s32, s32) asm("MoveImage");
extern s32 DrawSync_h6174(s32) asm("DrawSync");
extern void func_80020494_h6174(s32, s32) asm("func_80020494");
extern s32 D_801C68DC_h6174[] asm("D_801C68DC");
extern void func_80029C68_h6174(void *) asm("func_80029C68");
extern void func_8002E5B8_h6174() asm("func_8002E5B8");
void func_801C6174(void) {
    Ac_h6174 *ac;
    Kz_h6174 *k;
    void *t;

    D_8006B43E_h6174 = 0;
    ac = func_8003099C_h6174(0);
    k = ac->m;
    D_801C698C_h6174 = ac;
    D_801C696C_h6174 = 0;
    D_801C697C_h6174 = func_80041F6C_h6174(func_80041F0C_h6174(0xE, 0x30646F62));
    D_801C6980_h6174 = func_80041F6C_h6174(func_80041F0C_h6174(0xE, 0x31646F62));
    D_801C6984_h6174 = func_80041F6C_h6174(func_80041F0C_h6174(0xE, 0x32646F62));
    t = func_80041F6C_h6174(func_80041F0C_h6174(0x19, 0x30307865));
    func_80097800_h6174(k);
    func_8009635C_h6174(k, 1, 1);
    func_80096888_h6174(k);
    func_80097800_h6174(k);
    func_800977C4_h6174(k, t);
    func_8009635C_h6174(k, 0x80, 1);
    func_800962E0_h6174(k, 3, 1);
    k->h22 = 0;
    {
        Rc_h6174 r = { 0x240, 0x180, 0x40, 0x80 };

        MoveImage_h6174(&r, 0x140, 0x180);
        DrawSync_h6174(0);
        r.x = 0x100;
        r.y = 0xED;
        r.w = 0x100;
        r.h = 1;
        MoveImage_h6174(&r, 0, 0xEF);
        DrawSync_h6174(0);
    }
    func_80020494_h6174(0x95, 0x3BC0);
    func_80029C68_h6174(D_801C68DC_h6174);
    func_8002E5B8_h6174();
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h6328;
typedef struct { s16 x, y, z, w; } Sv_h6328;
typedef struct { s16 x, y, w, h; } Rc_h6328;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_h6328;
typedef struct { Kz_h6328 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h6328;
typedef struct { s32 w0, w4, w8; } El_h6328;
typedef struct { s32 x, y, z, w; } V4_h6328;
extern s16 D_1F800010_h6328 asm("D_1F800010");
extern s32 D_801C696C_h6328 asm("D_801C696C");
extern Ac_h6328 *func_8003099C_h6328(s32) asm("func_8003099C");
extern Ac_h6328 *D_801C698C_h6328 asm("D_801C698C");
extern u32 D_801C6970_h6328 asm("D_801C6970");
extern s32 func_8009B658_h6328(Kz_h6328 *, s32) asm("func_8009B658");
extern void func_800962C4_h6328(Kz_h6328 *, s32, s32) asm("func_800962C4");
extern void RotMatrixXZY_h6328(Sv_h6328 *, Mt_h6328 *) asm("RotMatrixXZY");
extern Mt_h6328 *D_8007E86C_h6328 asm("D_8007E86C");
extern Mt_h6328 *D_8007ED6C_h6328 asm("D_8007ED6C");
extern void CompMatrix_h6328(Mt_h6328 *, Mt_h6328 *, Mt_h6328 *) asm("CompMatrix");
extern void SetRotMatrix_h6328(Mt_h6328 *) asm("SetRotMatrix");
extern void SetTransMatrix_h6328(Mt_h6328 *) asm("SetTransMatrix");
extern void func_80021E9C_h6328(Sv_h6328 *, Mt_h6328 *, s32) asm("func_80021E9C");
extern void *D_801C697C_h6328 asm("D_801C697C");
extern void *D_801C6980_h6328 asm("D_801C6980");
extern void *D_801C6984_h6328 asm("D_801C6984");
extern void func_8001C4A0_h6328(s32, void *, void *, s32, s32, s32, s32, void *, s32, s32) asm("func_8001C4A0");
extern s32 D_8007EE0C_h6328 asm("D_8007EE0C");
extern Ac_h6328 *func_80030934_h6328(s32) asm("func_80030934");
extern Kz_h6328 *D_801C6990_h6328 asm("D_801C6990");
extern El_h6328 *func_80041F0C_h6328(s32, s32) asm("func_80041F0C");
extern void *func_80041F6C_h6328(El_h6328 *) asm("func_80041F6C");
extern void func_80097800_h6328(Kz_h6328 *) asm("func_80097800");
extern void func_800977C4_h6328(Kz_h6328 *, void *) asm("func_800977C4");
extern void func_8009635C_h6328(Kz_h6328 *, s32, s32) asm("func_8009635C");
extern void func_80096888_h6328(Kz_h6328 *) asm("func_80096888");
extern void func_800204B4_h6328() asm("func_800204B4");
extern u8 D_8006B30C_h6328 asm("D_8006B30C");
extern void func_80096190_h6328(Kz_h6328 *, s32) asm("func_80096190");
extern void func_800961A4_h6328(Kz_h6328 *, s32) asm("func_800961A4");
extern s32 D_801C6978_h6328 asm("D_801C6978");
extern void MoveImage_h6328(Rc_h6328 *, s32, s32) asm("MoveImage");
extern s32 DrawSync_h6328(s32) asm("DrawSync");
void func_801C6328(void) {
    u8 buf[8];
    Sv_h6328 r;
    Mt_h6328 m2;
    Mt_h6328 m1;
    Sv_h6328 v;
    Rc_h6328 rc;
    Kz_h6328 *k;
    s32 s;
    void *t;

    D_801C696C_h6328 += D_1F800010_h6328;
    s = D_801C696C_h6328 << 5;
    D_801C698C_h6328 = func_8003099C_h6328(0);
    k = D_801C698C_h6328->m;
    v.x = k->x84 >> 12;
    v.y = k->y84 >> 12;
    v.z = k->z84 >> 12;
    switch (D_801C6970_h6328) {
    case 0:
        if (func_8009B658_h6328(k, 0) != 0) {
            D_801C6970_h6328 = 1;
            D_801C696C_h6328 = 0;
        }
        break;
    case 1:
        func_800962C4_h6328(k, 3, 1);
        r = *(Sv_h6328 *)&k->hA4;
        RotMatrixXZY_h6328(&r, &m1);
        m1.t[0] = k->x84 >> 12;
        m1.t[1] = k->y84 >> 12;
        m1.t[2] = k->z84 >> 12;
        D_8007E86C_h6328 = &m1;
        CompMatrix_h6328(D_8007ED6C_h6328, &m1, &m2);
        SetRotMatrix_h6328(&m2);
        SetTransMatrix_h6328(&m2);
        if (s > 0x1000) {
            s = 0x1000;
            D_801C696C_h6328 = 0;
            D_801C6970_h6328 = 2;
        }
        func_80021E9C_h6328(&v, D_8007E86C_h6328, 1);
        func_8001C4A0_h6328(0xE, D_801C697C_h6328, D_801C6980_h6328, (s16)s, D_8007EE0C_h6328, 0, 0, buf, 0, 0x808080);
        break;
    case 2:
        r = *(Sv_h6328 *)&k->hA4;
        RotMatrixXZY_h6328(&r, &m1);
        m1.t[0] = k->x84 >> 12;
        m1.t[1] = k->y84 >> 12;
        m1.t[2] = k->z84 >> 12;
        D_8007E86C_h6328 = &m1;
        CompMatrix_h6328(D_8007ED6C_h6328, &m1, &m2);
        SetRotMatrix_h6328(&m2);
        SetTransMatrix_h6328(&m2);
        if (s > 0x1000) {
            s = 0x1000;
            D_801C696C_h6328 = 0;
            D_801C6970_h6328 = 3;
            D_801C698C_h6328 = func_80030934_h6328(1);
            D_801C6990_h6328 = D_801C698C_h6328->m;
            t = func_80041F6C_h6328(func_80041F0C_h6328(0x19, 0x31307865));
            func_80097800_h6328(D_801C6990_h6328);
            func_800977C4_h6328(D_801C6990_h6328, t);
            func_8009635C_h6328(D_801C6990_h6328, 0x80, 1);
            func_80096888_h6328(D_801C6990_h6328);
        }
        func_80021E9C_h6328(&v, D_8007E86C_h6328, 1);
        func_8001C4A0_h6328(0xE, D_801C6980_h6328, D_801C6984_h6328, (s16)s, D_8007EE0C_h6328, 0, 0, buf, 0, 0x808080);
        break;
    case 3:
        func_800204B4_h6328();
        D_8006B30C_h6328 = 0;
        func_80096190_h6328(k, 1);
        func_800961A4_h6328(D_801C6990_h6328, 1);
        *(V4_h6328 *)&D_801C6990_h6328->x84 = *(V4_h6328 *)&k->x84;
        *(Sv_h6328 *)&D_801C6990_h6328->hA4 = *(Sv_h6328 *)&k->hA4;
        D_801C6990_h6328->h22 = 0;
        if (func_8009B658_h6328(D_801C6990_h6328, 0) != 0) {
            func_80097800_h6328(D_801C6990_h6328);
            func_8009635C_h6328(D_801C6990_h6328, 1, 0x1E);
            func_80096888_h6328(D_801C6990_h6328);
            D_801C6970_h6328 = 4;
            D_801C696C_h6328 = 0;
        }
        break;
    case 4:
        D_801C6990_h6328->h22 = 1;
        break;
    }
    if (D_1F800010_h6328 != 0) {
        D_801C6978_h6328 = (D_801C6978_h6328 + 1) & 0x3F;
        rc.x = D_801C6978_h6328 + 0x240;
        rc.y = 0x180;
        rc.w = 0x40 - D_801C6978_h6328;
        rc.h = 0x80;
        MoveImage_h6328(&rc, 0x140, 0x180);
        DrawSync_h6328(0);
        if (D_801C6978_h6328 != 0) {
            rc.x = 0x240;
            rc.y = 0x180;
            rc.w = D_801C6978_h6328;
            rc.h = 0x80;
            MoveImage_h6328(&rc, 0x180 - D_801C6978_h6328, 0x180);
            DrawSync_h6328(0);
        }
    }
}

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
