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

typedef struct { u8 p[0x16]; u8 dtd, dfe, isbg, r, g, b; u8 p1[0x40]; } De_hE178;
typedef struct { s16 dx, dy, dw, dh, sx, sy, sw, sh; u8 p[4]; } Di_hE178;
typedef struct { De_hE178 draw; Di_hE178 disp; u32 ot[0x1008]; } Db_hE178;
typedef struct { s16 h0, h2, h4, h6; s32 w8, wC, w10, w14; s32 w18; } Cb_hE178;
extern u8 D_1F800000_hE178 asm("D_1F800000");
extern Di_hE178 D_8007EEE4_hE178 asm("D_8007EEE4");
extern Cb_hE178 D_8006EB60_hE178 asm("D_8006EB60");
extern void InitGeom_hE178() asm("InitGeom");
extern void func_80026784_hE178(s32, s32) asm("func_80026784");
extern void func_800267A4_hE178(s32) asm("func_800267A4");
extern void SetDefDispEnv_hE178(Di_hE178 *, s32, s32, s32, s32) asm("SetDefDispEnv");
extern void SetDefDrawEnv_hE178(De_hE178 *, s32, s32, s32, s32) asm("SetDefDrawEnv");
extern void func_801EE140_hE178(Db_hE178 *) asm("func_801EE140");
extern void func_8004582C_hE178(s32) asm("func_8004582C");
extern void func_8009C60C_hE178() asm("func_8009C60C");
extern s32 D_800A1204_hE178 asm("D_800A1204");
extern u8 D_8006B3EE_hE178 asm("D_8006B3EE");
extern s32 *D_800A1274_hE178 asm("D_800A1274");
extern s32 D_800A1258_hE178 asm("D_800A1258");
extern void func_800C3D98_hE178() asm("func_800C3D98");
extern void func_800C3E60_hE178() asm("func_800C3E60");
extern void SetDispMask_hE178(s32) asm("SetDispMask");
extern u8 D_800DA618_hE178 asm("D_800DA618");
extern u8 D_800DA6F1_hE178 asm("D_800DA6F1");
void func_801EE178(void) {
    Db_hE178 *p, *q;
    Di_hE178 *d;

    D_1F800000_hE178 = 5;
    InitGeom_hE178();
    func_80026784_hE178(0xA0, 0x70);
    func_800267A4_hE178(0x200);
    d = &D_8007EEE4_hE178;
    SetDefDispEnv_hE178(d, 0x140, 0, 0x140, 0xE0);
    SetDefDispEnv_hE178((Di_hE178 *)((u8 *)d + 0x4090), 0, 0, 0x140, 0xE0);
    p = (Db_hE178 *)((u8 *)d - 0x5C);
    SetDefDrawEnv_hE178(&p->draw, 0, 0, 0x140, 0xE0);
    q = (Db_hE178 *)((u8 *)d + 0x4034);
    SetDefDrawEnv_hE178(&q->draw, 0x140, 0, 0x140, 0xE0);
    func_801EE140_hE178(p);
    func_801EE140_hE178(q);
    D_8006EB60_hE178.h4 = 0;
    D_8006EB60_hE178.h2 = 0;
    D_8006EB60_hE178.h0 = 0;
    D_8006EB60_hE178.wC = 0x258;
    D_8006EB60_hE178.w8 = 0;
    D_8006EB60_hE178.w10 = 0x1400;
    func_8004582C_hE178(6);
    func_8009C60C_hE178();
    D_800A1204_hE178 = 2;
    D_8006B3EE_hE178 = 2;
    D_800A1274_hE178 = &D_8006EB60_hE178.w18;
    D_800A1258_hE178 = 0;
    D_1F800000_hE178 = 5;
    func_800C3D98_hE178();
    func_800C3E60_hE178();
    func_800C3D98_hE178();
    func_800C3E60_hE178();
    SetDispMask_hE178(1);
    D_800DA618_hE178 = 0;
    D_800DA6F1_hE178 = 1;
}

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

extern s32 D_800DDF38_hE364 asm("D_800DDF38");
extern s32 D_800DAE08_hE364[] asm("D_800DAE08");
extern s32 D_800DAB08_hE364[] asm("D_800DAB08");
extern u8 D_801F4D9C_hE364[] asm("D_801F4D9C");
extern s32 D_800DA620_hE364 asm("D_800DA620");
extern u8 D_800DA611_hE364 asm("D_800DA611");
extern u8 D_80355D08_hE364[] asm("D_80355D08");
extern void func_8004582C_hE364(s32) asm("func_8004582C");
extern void func_8003DB78_hE364(void *) asm("func_8003DB78");
extern s32 func_80044924_hE364(s32) asm("func_80044924");
extern s32 func_8003D8F4_hE364(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_hE364(s32, s32, s32) asm("func_80045F14");
extern void func_801EE040_hE364(void) asm("func_801EE040");
extern void func_80029CEC_hE364(s32, s32, s32) asm("func_80029CEC");
extern void func_80041AEC_hE364(s32) asm("func_80041AEC");
extern void func_80042004_hE364(s32) asm("func_80042004");
extern void func_80041FD4_hE364(s32) asm("func_80041FD4");
extern void func_80042214_hE364(s32) asm("func_80042214");
extern s32 func_801EE2F4_hE364(s32) asm("func_801EE2F4");
extern s32 func_80041F0C_hE364(s32, s32) asm("func_80041F0C");
void func_801EE364(void) {
    s32 i;

    func_8004582C_hE364(6);
    func_8003DB78_hE364(D_80355D08_hE364);
    D_800DDF38_hE364 = func_8003D8F4_hE364(func_80044924_hE364(0xF), 0, 3);
    func_80045F14_hE364(0xF, D_800DDF38_hE364, 0);
    func_801EE040_hE364();
    func_80029CEC_hE364(D_800DDF38_hE364, 6, 0xF);
    func_80041AEC_hE364(D_800DDF38_hE364);
    func_80042004_hE364(D_800DDF38_hE364);
    func_80041FD4_hE364(D_800DDF38_hE364);
    func_80042214_hE364(D_800DDF38_hE364);
    D_800DAE08_hE364[0] = 0;
    D_800DAE08_hE364[1] = func_801EE2F4_hE364(0x18);
    D_800DAE08_hE364[2] = func_801EE2F4_hE364(0x1C);
    D_800DAE08_hE364[3] = func_801EE2F4_hE364(0x20);
    D_800DAE08_hE364[4] = func_801EE2F4_hE364(0x24);
    D_800DAE08_hE364[5] = func_801EE2F4_hE364(0x28);
    D_800DAE08_hE364[6] = func_801EE2F4_hE364(0x2C);
    D_800DAE08_hE364[7] = func_801EE2F4_hE364(0x30);
    D_800DAE08_hE364[8] = func_801EE2F4_hE364(0x88);
    D_800DAE08_hE364[9] = func_801EE2F4_hE364(0x8C);
    D_800DAE08_hE364[10] = func_801EE2F4_hE364(0x90);
    D_800DAE08_hE364[11] = func_801EE2F4_hE364(0x94);
    D_800DAE08_hE364[12] = func_801EE2F4_hE364(0x98);
    D_800DAE08_hE364[13] = func_801EE2F4_hE364(0x9C);
    D_800DAE08_hE364[14] = func_801EE2F4_hE364(0xA0);
    D_800DAE08_hE364[16] = func_801EE2F4_hE364(4);
    D_800DAE08_hE364[17] = func_801EE2F4_hE364(0xC);
    D_800DAE08_hE364[18] = func_801EE2F4_hE364(0xA8);
    for (i = 0; i < 0x2F; i++) {
        D_800DA620_hE364 = D_800DAB08_hE364[i] = func_80041F0C_hE364(3, D_801F4D9C_hE364[i * 4] + (D_801F4D9C_hE364[i * 4 + 1] << 8) + (D_801F4D9C_hE364[i * 4 + 2] << 16) + (D_801F4D9C_hE364[i * 4 + 3] << 24));
    }
    D_800DA611_hE364 = 1;
}

typedef struct { s16 x, y, w, h; } Rc_hE5A8;
extern void func_801EE5A8_hE5A8(void) asm("func_801EE5A8");
extern u8 D_8006EAC8_hE5A8[] asm("D_8006EAC8");
extern void StoreImage_hE5A8(Rc_hE5A8 *, void *) asm("StoreImage");
extern void DrawSync_hE5A8(s32) asm("DrawSync");
extern void func_8004582C_hE5A8(s32) asm("func_8004582C");
extern u8 D_80355D18_hE5A8[] asm("D_80355D18");
extern void func_8003DB78_hE5A8(void *) asm("func_8003DB78");
extern u8 D_80072404_hE5A8 asm("D_80072404");
extern s32 func_80044924_hE5A8(s32) asm("func_80044924");
extern s32 func_8003D8F4_hE5A8(s32, s32, s32) asm("func_8003D8F4");
extern s32 D_800DDEE8_hE5A8 asm("D_800DDEE8");
extern void func_80045F14_hE5A8(s32, s32, s32) asm("func_80045F14");
extern void func_801EE040_hE5A8(void) asm("func_801EE040");
extern void func_80029CEC_hE5A8(s32, s32, s32) asm("func_80029CEC");
extern void func_80041AEC_hE5A8(s32) asm("func_80041AEC");
extern void func_80042004_hE5A8(s32) asm("func_80042004");
extern void func_80041FD4_hE5A8(s32) asm("func_80041FD4");
extern void func_80042214_hE5A8(s32) asm("func_80042214");
extern u8 D_8006B43E_hE5A8 asm("D_8006B43E");
extern u8 D_8006EBC0_hE5A8 asm("D_8006EBC0");
extern u16 D_8006EBBE_hE5A8 asm("D_8006EBBE");
extern s32 func_80041F0C_hE5A8(s32, s32) asm("func_80041F0C");
extern void func_8002A228_hE5A8(s32) asm("func_8002A228");
extern u8 D_800DAEDC_hE5A8 asm("D_800DAEDC");
extern s32 rand_hE5A8(void) asm("rand");
void func_801EE5A8_hE5A8(void) {
    Rc_hE5A8 r;
    s32 t[8];
    s32 b, j, n, k;

    r.x = 0x110;
    r.y = 0xF3;
    r.w = 0x10;
    r.h = 1;
    StoreImage_hE5A8(&r, D_8006EAC8_hE5A8);
    DrawSync_hE5A8(0);
    r.x = 0x120;
    r.y = 0xF3;
    r.w = 0x10;
    r.h = 1;
    StoreImage_hE5A8(&r, D_8006EAC8_hE5A8 + 0x20);
    DrawSync_hE5A8(0);
    func_8004582C_hE5A8(6);
    func_8003DB78_hE5A8(D_80355D18_hE5A8);
    D_800DDEE8_hE5A8 = func_8003D8F4_hE5A8(func_80044924_hE5A8(D_80072404_hE5A8 + 0x12), 0, 3);
    func_80045F14_hE5A8(D_80072404_hE5A8 + 0x12, D_800DDEE8_hE5A8, 0);
    func_801EE040_hE5A8();
    func_80029CEC_hE5A8(D_800DDEE8_hE5A8, 6, D_80072404_hE5A8 + 0x12);
    func_80041AEC_hE5A8(D_800DDEE8_hE5A8);
    func_80042004_hE5A8(D_800DDEE8_hE5A8);
    func_80041FD4_hE5A8(D_800DDEE8_hE5A8);
    func_80042214_hE5A8(D_800DDEE8_hE5A8);
    b = 0;
    D_8006B43E_hE5A8 = 1;
    if (D_8006EBC0_hE5A8 != 0) {
        b = D_8006EBBE_hE5A8 >= 0x200;
    } else if (D_8006EBBE_hE5A8 >= 0x200) {
        b = 1;
    }
    if (b != 0) {
        if (func_80041F0C_hE5A8(0x10, 0x73736F62) != 0) {
            func_8002A228_hE5A8(0x73736F62);
        } else {
            b = 0;
        }
    }
    if (b == 0) {
        k = 0x30697462;
        for (j = 0, n = 0; j != 8; j++) {
            if (func_80041F0C_hE5A8(0x10, k) != 0) {
                t[n] = k;
                n++;
            }
            k += 0x1000000;
        }
        if (D_800DAEDC_hE5A8 == 0) {
            func_8002A228_hE5A8(t[rand_hE5A8() % n]);
        }
    }
    if (D_8006EBC0_hE5A8 != 0 && D_800DAEDC_hE5A8 == 0) {
        func_8002A228_hE5A8(0x65646166);
    }
    if (func_80041F0C_hE5A8(0x10, 0x706F6F6C) != 0 && D_800DAEDC_hE5A8 == 0) {
        func_8002A228_hE5A8(0x706F6F6C);
    }
}

typedef struct { u8 b0, b1, b2, b3, b4, b5, b6, b7; u16 h8, hA; s32 wC, w10, w14, w18; } It_hE850;
typedef struct { u8 b0, b1, b2, b3; s16 h4, h6, h8, hA, hC; u8 bE, bF; s32 w10, w14, w18; s16 h1C[6]; } St_hE850;
typedef struct { u8 p[0xC]; s32 wC, w10; u8 p1[6]; u8 b1A, b1B; u8 p2[0x88]; u8 bA4, bA5, bA6, bA7; s32 wA8, wAC; u8 p3[8]; s16 hB8; } Ba_hE850;
typedef struct { Ba_hE850 a; u8 p[0x298]; It_hE850 it[5]; u8 p1[0x28]; St_hE850 st; u8 p2[8]; } Db_hE850;
typedef struct { u16 h0, h2, h4, h6; } Dq_hE850;
typedef struct { u8 p[0x2E]; u8 b2E, b2F; } Dc_hE850;
extern void func_801EE850_hE850(u8) asm("func_801EE850");
extern Db_hE850 D_800DB078_hE850[] asm("D_800DB078");
extern Dq_hE850 D_800DDBD0_hE850[] asm("D_800DDBD0");
extern u8 D_800DDCCC_hE850 asm("D_800DDCCC");
static __inline__ s32 DV_hE850(s32 a) {
    return a / 3;
}
void func_801EE850_hE850(u8 n) {
    s16 s4 = 0;
    s16 s5 = 0;
    s16 s6 = 0;
    s16 t4 = 0;
    s16 t5 = 0;
    s16 t6 = 0;
    s32 fa = 0;
    s32 fb = 0;
    Db_hE850 *p = &D_800DB078_hE850[n];
    Ba_hE850 *a = &p->a;
    St_hE850 *st = &D_800DB078_hE850[n].st;
    s32 i = 0;
    s32 m;
    s16 v;

    for (; i < 3; i++) {
        D_800DDCCC_hE850 |= p->it[i + 2].h8 & 2;
        if (p->it[i + 2].h8 & 0x20) {
            s4 += p->it[i + 2].b4;
            s5 += p->it[i + 2].b5;
            s6 += p->it[i + 2].b6;
        }
        if (p->it[i + 2].h8 & 0x40) {
            t4 += p->it[i + 2].b4;
            t5 += p->it[i + 2].b5;
            t6 += p->it[i + 2].b6;
            fa |= p->it[i + 2].wC;
            fb |= p->it[i + 2].w10;
        }
        st->bE |= p->it[i + 2].h8 & 4;
        st->bF |= p->it[i + 2].h8 & 8;
        if (p->it[i + 2].h8 & 0x80) {
            if (p->it[i + 2].b4 >= 0x50) {
                D_800DDBD0_hE850[n].h0 -= p->it[i + 2].b4 & 0x7F;
            } else {
                D_800DDBD0_hE850[n].h0 += p->it[i + 2].b4;
            }
            D_800DDBD0_hE850[n].h2 += p->it[i + 2].b5;
        }
        D_800DDBD0_hE850[n].h4 |= p->it[i + 2].h8 & 0xD;
        if (p->it[i + 2].h8 & 1) {
            s16 o = a->hB8;
            a->hB8 = o * (p->it[i + 2].b4 + 100) / 100;
            if (o == a->hB8) {
                a->hB8++;
            }
            if (a->hB8 >= 1000) {
                a->hB8 = 999;
            }
        }
    }
    st->h4 = p->it[0].b4 + s4;
    st->h6 = p->it[1].b4 + t4;
    v = p->it[0].b6 + s6;
    if (v >= 0x64) {
        v = 0x63;
    }
    m = v * 200 / 300;
    st->b0 = DV_hE850(a->b1A) + m;
    st->b1 = DV_hE850(a->bA4) + m;
    st->b2 = DV_hE850(a->bA5) + m;
    st->h8 = t6 + (a->b1B + p->it[1].b6);
    st->hA = p->it[0].b5 + s5 + 1;
    st->hC = p->it[1].b5 + t5 + 1;
    st->w10 = a->wC | p->it[1].wC | fa;
    st->w14 = a->w10 | p->it[1].w10 | fb;
    a->wA8 |= p->it[0].w14 | p->it[1].w14 | p->it[2].w14 | p->it[3].w14 | p->it[4].w14;
    a->wAC |= p->it[0].w18 | p->it[1].w18 | p->it[2].w18 | p->it[3].w18 | p->it[4].w18;
    st->w18 = p->it[1].w10 | fb;
    st->b3 = p->it[0].b1 & 0x1F;
    st->h1C[0] = st->h1C[1] = st->h1C[2] = st->h1C[3] = st->h1C[4] = st->h1C[5] = 0x64;
}

typedef struct { u8 p[0x84]; s32 x, y, z; } Kq_hEC54;
typedef struct { u8 p[0x24]; Kq_hEC54 *w24; } Sb_hEC54;
typedef struct { u8 b0, b1; u8 p[0x12]; u16 h14; u8 p1[0xA]; u16 h20; u8 p2[0xB]; u8 b2D; u8 p3[0x13E]; Sb_hEC54 s[1]; u8 p4[0x1C]; s32 w1B0; u8 p5[4]; u8 b1B8; u8 p6[0x1B]; u16 h1D4[8][10]; u8 p7[0xE0]; u8 b354; u8 p8[0xDF]; u8 b434, b435, b436, b437; } S8_hEC54;
typedef struct { Kq_hEC54 *w0; s16 h4, h6, h8, hA, hC, hE, h10, h12; u32 f0 : 1, f1 : 1, f2 : 2, f4 : 3, f7 : 25; u16 h18; u8 b1A, b1B; u8 p[0xC]; u16 h28, h2A, h2C; u8 b2E, b2F; } Dd_hEC54;
extern S8_hEC54 D_800DB078_hEC54[] asm("D_800DB078");
extern Dd_hEC54 D_800DDD38_hEC54[] asm("D_800DDD38");
extern u8 D_801F4E78_hEC54 asm("D_801F4E78");
extern u8 D_800DA6F0_hEC54 asm("D_800DA6F0");
extern u8 D_800DA718_hEC54[] asm("D_800DA718");
void func_801EEC54(u8 a)
{
  S8_hEC54 *s = &D_800DB078_hEC54[a];
  Sb_hEC54 *q = &D_800DB078_hEC54[a].s[0];
  u8 t;
  Dd_hEC54 *d;
  (&D_800DDD38_hEC54[a])->w0 = q->w24;
  (&D_800DDD38_hEC54[a])->h4 = q->w24->x >> 12;
  (&D_800DDD38_hEC54[a])->h6 = q->w24->y >> 12;
  (&D_800DDD38_hEC54[a])->h8 = q->w24->z >> 12;
  (&D_800DDD38_hEC54[a])->h18 = s->b2D;
  (&D_800DDD38_hEC54[a])->b1B = s->b1;
  (&D_800DDD38_hEC54[a])->h28 = s->h14;
  (&D_800DDD38_hEC54[a])->h2C = s->h20;
  (&D_800DDD38_hEC54[a])->f4 = D_801F4E78_hEC54;
  (&D_800DDD38_hEC54[a])->f1 = 1;
  D_800DA718_hEC54[D_800DA6F0_hEC54] = a;
  D_800DA6F0_hEC54++;
  t = s->b354;
  s->b435 = 3;
  s->b434 = 3;
  s->b437 = 0;
  (&D_800DDD38_hEC54[a])->b2E = t;
}

typedef struct { u8 p[0x1C]; } El_hED70;
typedef struct { u8 p[0x20]; u8 k[5][2]; u8 p2A[0x32A]; El_hED70 e[5]; u8 p2[0x58]; } Cb_hED70;
extern Cb_hED70 D_800DB078_hED70[] asm("D_800DB078");
extern El_hED70 *D_801F4EA4_hED70 asm("D_801F4EA4");
extern void func_801EE0E4_hED70() asm("func_801EE0E4");
extern void func_801EE120_hED70() asm("func_801EE120");
extern void func_801EE850_hED70(u8) asm("func_801EE850");
extern void *memmove_hED70(void *, void *, u32) asm("memmove");
/* Copy fighter a's five equipped element records into its block. */
void func_801EED70(u8 a)
{
  u8 *new_var2;
  u8 k[5];
  El_hED70 *s;
  s32 i;
  s32 z;
  Cb_hED70 *o;
  u8 new_var;
  u8 *new_var3;
  El_hED70 *d;
  i = 0;
  func_801EE0E4_hED70();
  s = D_801F4EA4_hED70;
  z = a * (sizeof(Cb_hED70));
  o = (Cb_hED70 *) (z + ((s32) D_800DB078_hED70));
  new_var2 = o->k[2];
  k[i] = o->k[i][i];
  k[1] = o->k[1][i];
  new_var = new_var2[i];
  k[2] = new_var;
  new_var3 = k;
  k[3] = o->k[3][i];
  k[4] = o->k[4][i];
  for (i = i, d = (El_hED70 *) (z + ((s32) (&D_800DB078_hED70[i].e[i]))); i < 5; i++)
  {
    memmove_hED70(d++, &s[new_var3[i]], 0x1C);
  }

  func_801EE850_hED70(a);
  func_801EE120_hED70();
}

INCLUDE_ASM("asm/ov_enct/nonmatchings/enct_801EE000", func_801EEE64);

typedef struct { u8 p[0x20]; u16 h20; u8 p1[0xB]; u8 b2D, b2E, b2F; u8 p2[0x80]; } En_hF858;
typedef struct { s32 w0, w4; } Pr_hF858;
extern void func_801EF858_hF858(void) asm("func_801EF858");
extern u16 D_8006EBBE_hF858 asm("D_8006EBBE");
extern s32 D_800DAE00_hF858 asm("D_800DAE00");
extern void func_8004582C_hF858(s32) asm("func_8004582C");
extern u8 D_800DA78C_hF858[] asm("D_800DA78C");
extern u8 D_800DAAEE_hF858[] asm("D_800DAAEE");
extern En_hF858 *D_801F4EA0_hF858 asm("D_801F4EA0");
extern s32 func_80044924_hF858(s32) asm("func_80044924");
extern s32 func_8003D8F4_hF858(s32, s32, s32) asm("func_8003D8F4");
extern Pr_hF858 D_800DDCD0_hF858[] asm("D_800DDCD0");
extern void func_80046698_hF858(Pr_hF858 *, s32) asm("func_80046698");
extern void func_801EE040_hF858(void) asm("func_801EE040");
extern s32 D_801F4EC0_hF858[] asm("D_801F4EC0");
extern void func_8008EFA4_hF858(s32, s32 *) asm("func_8008EFA4");
extern void func_8003D504_hF858(s32) asm("func_8003D504");
extern u8 D_80355D50_hF858[] asm("D_80355D50");
extern void func_8003DB78_hF858(void *) asm("func_8003DB78");
extern s32 D_800DAC30_hF858[] asm("D_800DAC30");
extern s32 D_8006EBAC_hF858 asm("D_8006EBAC");
void func_801EF858_hF858(void) {
    u8 b[8];
    s32 t[4];
    u8 f = 0;
    s32 i, j, n, k, v;
    En_hF858 *e;

    if (D_8006EBBE_hF858 != 0x1DD) {
        D_800DAE00_hF858 = 0;
        func_8004582C_hF858(0xE);
        for (i = 0; i < 3; i++) {
            b[i] = 0;
            if (D_800DA78C_hF858[i] != 0xFF) {
                e = D_801F4EA0_hF858;
                e += D_800DA78C_hF858[i];
                D_800DAE00_hF858 = (D_800DAE00_hF858 + func_80044924_hF858(e->b2D * 3 + 3) + 3) & ~3;
                if (e->h20 != 0) {
                    if (e->b2F) {
                        b[i] = e->b2F;
                        D_800DAE00_hF858 += func_80044924_hF858(e->b2F + 0x31A);
                        f = 1;
                        for (j = 0; j < D_800DAAEE_hF858[i]; j++) D_800DAE00_hF858 += 0xB8;
                    }
                }
            }
        }
        if (f) {
            for (i = 0, j = 0; i < 3; i++) {
                if (b[i]) {
                    t[j] = func_8003D8F4_hF858(func_80044924_hF858(b[i] + 0x31A), 1, 3);
                    D_800DDCD0_hF858[j].w0 = b[i] + 0x31A;
                    D_800DDCD0_hF858[j].w4 = t[j];
                    j++;
                }
            }
            D_800DDCD0_hF858[j].w0 = 0;
            D_800DDCD0_hF858[j].w4 = 0;
            func_80046698_hF858(D_800DDCD0_hF858, 0x80);
            func_801EE040_hF858();
            n = 0;
            for (i = 0; i < 3; i++) {
                if (b[i]) {
                    func_8008EFA4_hF858(t[n], &D_801F4EC0_hF858[i]);
                    for (k = 0; k < D_800DAAEE_hF858[i]; k++) D_800DAE00_hF858 += D_801F4EC0_hF858[i];
                    func_8003D504_hF858(t[n]);
                    n++;
                }
            }
        }
    } else {
        D_800DAE00_hF858 = 0x2D000;
    }
    func_8003DB78_hF858(D_80355D50_hF858);
    D_8006EBAC_hF858 = D_800DAC30_hF858[0] = D_800DAC30_hF858[1] = D_800DAC30_hF858[2] = func_8003D8F4_hF858(D_800DAE00_hF858, 0, 3);
}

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

typedef struct { u8 p[0x126]; s16 h126; } Bt_h0914;
extern void func_801EF858_h0914() asm("func_801EF858");
extern Bt_h0914 D_800DAF20_h0914 asm("D_800DAF20");
extern u8 D_800DA78C_h0914[] asm("D_800DA78C");
extern u8 D_800DAAEE_h0914[] asm("D_800DAAEE");
extern s16 D_800DAA52_h0914 asm("D_800DAA52");
extern u8 D_800DAA51_h0914 asm("D_800DAA51");
extern u8 func_801EFC00_h0914(u8, u8, u8, s32, s32 *) asm("func_801EFC00");
extern void func_800BC940_h0914(u8, u8, s32, u8) asm("func_800BC940");
void func_801F0914(void) {
    s32 cnt[3];
    u8 ids[8];
    s32 tmp = 0;
    s32 i, n, k, f;
    s16 j;

    func_801EF858_h0914();
    i = 0;
    n = 0;
    D_800DAA52_h0914 = 0;
    D_800DAA51_h0914 = 0;
    cnt[0] = cnt[1] = cnt[2] = 0;
    D_800DAF20_h0914.h126 = 3;
    for (; i < 3; i++) {
        cnt[i] = 0;
        if (D_800DA78C_h0914[i] != 0xFF) {
            ids[n] = D_800DA78C_h0914[i];
            f = 1;
            j = D_800DAAEE_h0914[i];
            while (--j != -1) {
                if (func_801EFC00_h0914(D_800DAF20_h0914.h126, D_800DA78C_h0914[i], i, f, &tmp) == 0) {
                    i = 3;
                    break;
                }
                D_800DAF20_h0914.h126++;
                cnt[i]++;
                f = 0;
                if (D_800DAF20_h0914.h126 >= 9) {
                    i = 3;
                    break;
                }
            }
            n++;
        }
    }
    for (i = 0, k = 3; i < 3; i++) {
        n = 0;
        for (j = cnt[i]; j != 0; j--) {
            if (cnt[i] >= 2) {
                n++;
            }
            func_800BC940_h0914(k, ids[i], 1, n);
            k++;
        }
    }
}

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

typedef struct { u8 p[0x180]; s32 w180; u8 p1[0x4C]; u16 h1D0, h1D2; u8 p2[0x264]; } Ch_h0CEC;
typedef struct { u8 p[0xC]; s32 wC[3]; } Dm_h0CEC;
typedef struct { u8 p[0x84]; u8 b84, b85[3]; } Es_h0CEC;
typedef struct { u8 p[0x124]; s16 h124; } Bt_h0CEC;
extern void func_801F0CEC_h0CEC(void) asm("func_801F0CEC");
extern u8 D_800DAD08_h0CEC[] asm("D_800DAD08");
extern u16 D_8006EBBE_h0CEC asm("D_8006EBBE");
extern u8 D_80355D94_h0CEC[] asm("D_80355D94");
extern u8 D_80355D44_h0CEC[] asm("D_80355D44");
extern void func_8003DB78_h0CEC(void *) asm("func_8003DB78");
extern s32 func_8003D8F4_h0CEC(s32, s32, s32) asm("func_8003D8F4");
extern s32 D_800DA6D8_h0CEC[] asm("D_800DA6D8");
extern Dm_h0CEC D_800DA980_h0CEC asm("D_800DA980");
extern Ch_h0CEC D_800DB078_h0CEC[] asm("D_800DB078");
extern u8 D_800DA612_h0CEC[] asm("D_800DA612");
extern s32 D_8006EBA0_h0CEC asm("D_8006EBA0");
extern s32 D_8006EBA4_h0CEC asm("D_8006EBA4");
extern s32 D_8006EBA8_h0CEC asm("D_8006EBA8");
extern u8 D_8006B456_h0CEC asm("D_8006B456");
extern Es_h0CEC D_800DAE58_h0CEC asm("D_800DAE58");
extern s16 D_800DB044_h0CEC asm("D_800DB044");
extern u8 D_8006EBC0_h0CEC asm("D_8006EBC0");
extern u8 D_8006B455_h0CEC asm("D_8006B455");
extern u8 func_80032A08_h0CEC(s32) asm("func_80032A08");
extern u8 func_8002A040_h0CEC(s32) asm("func_8002A040");
extern void func_801EE0A0_h0CEC(void) asm("func_801EE0A0");
extern void func_800C85DC_h0CEC(void) asm("func_800C85DC");
extern s32 func_80041F0C_h0CEC(s32, s32) asm("func_80041F0C");
extern void func_8002A228_h0CEC(s32) asm("func_8002A228");
extern s32 rand_h0CEC(void) asm("rand");
extern void func_801EEE64_h0CEC(s32, s32) asm("func_801EEE64");
extern Bt_h0CEC D_800DAF20_h0CEC asm("D_800DAF20");
extern u16 D_800D8AF8_h0CEC[] asm("D_800D8AF8");
extern u16 D_800D8B0A_h0CEC asm("D_800D8B0A");
void func_801F0CEC_h0CEC(void) {
    u8 a[8], b[8], c[8];
    s32 t[8];
    s32 i, j, n, k, v, m;
    u8 f;

    f = 1;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 0x50; j++) {
            D_800DAD08_h0CEC[i * 0x50 + j] = 0xFF;
        }
        if (D_8006EBBE_h0CEC == 0x1DD && i != 0) {
            f = 0;
        }
        if (f) {
            func_8003DB78_h0CEC(D_80355D94_h0CEC);
            D_800DA6D8_h0CEC[i] = func_8003D8F4_h0CEC(0x10, 0, 3);
        }
    }
    f = 1;
    for (i = 0; i < 3; i++) {
        func_8003DB78_h0CEC(D_80355D44_h0CEC);
        if (D_8006EBBE_h0CEC == 0x1DD && i != 0) {
            f = 0;
        }
        if (f) {
            D_800DA980_h0CEC.wC[i] = D_800DB078_h0CEC[i].w180 = func_8003D8F4_h0CEC(0x12000, 0, 3);
            switch (i) {
            case 0:
                D_8006EBA0_h0CEC = D_800DA980_h0CEC.wC[i];
                break;
            case 1:
                D_8006EBA4_h0CEC = D_800DA980_h0CEC.wC[i];
                break;
            case 2:
                D_8006EBA8_h0CEC = D_800DA980_h0CEC.wC[i];
                break;
            }
        }
        v = D_800DA612_h0CEC[i];
        if (D_8006B456_h0CEC == 0 && D_800DAE58_h0CEC.b85[i] != 0xFF) {
            v = D_800DAE58_h0CEC.b85[i];
        }
        a[i] = v;
        b[i] = i;
        c[i] = D_800DA612_h0CEC[i];
    }
    for (i = 0; i < 2; i++) {
        for (j = i + 1; j < 3; j++) {
            if (a[j] < a[i]) {
                s32 q;
                q = a[i];
                a[i] = a[j];
                a[j] = q;
                q = b[i];
                b[i] = b[j];
                b[j] = q;
                q = c[i];
                c[i] = c[j];
                c[j] = q;
            }
        }
    }
    D_800DB044_h0CEC = -1;
    for (i = 0; i < 3; i++) {
        if (i == 1 && D_800DAE58_h0CEC.b84 == 0) {
            if (D_8006EBC0_h0CEC == 0 || D_8006B455_h0CEC != 0) {
                while (func_80032A08_h0CEC(0) || func_8002A040_h0CEC(0)) {
                    func_801EE0A0_h0CEC();
                }
            }
            func_800C85DC_h0CEC();
            k = 0x30696C70;
            for (m = 0, n = 0; m != 8; m++) {
                if (func_80041F0C_h0CEC(0x10, k) != 0) {
                    t[n] = k;
                    n++;
                }
                k += 0x1000000;
            }
            func_8002A228_h0CEC(t[rand_h0CEC() % n]);
        }
        if (c[i] != 0xFF) {
            func_801EEE64_h0CEC(b[i], c[i]);
            D_800DAF20_h0CEC.h124++;
        }
    }
    for (i = 0; i < 3; i++) {
        D_800DB078_h0CEC[i].h1D0 = D_800D8AF8_h0CEC[D_800DAF20_h0CEC.h124 * 3 + i];
        D_800DB078_h0CEC[i].h1D2 = D_800D8B0A_h0CEC;
    }
}

typedef struct { u8 p[0x2D]; u8 b2D; u8 p0[2]; u16 h30[8]; u16 h40[70]; u16 hCC[80]; u8 p1[0x50]; s16 h1BC; u8 p2[0x16]; u16 h1D4[80]; u16 h274[80]; u8 p3[0x124]; } Bt_h117C;
typedef struct { u16 h0; u8 p[3]; u8 b5, b6; u8 p1[0x25]; } It_h117C;
extern void func_801F117C_h117C(u8) asm("func_801F117C");
extern Bt_h117C D_800DB078_h117C[] asm("D_800DB078");
extern It_h117C *D_800DDEF0_h117C asm("D_800DDEF0");
extern u16 func_800BC594_h117C(u16, u8) asm("func_800BC594");
extern u8 D_8006EB5D_h117C asm("D_8006EB5D");
extern u8 D_800DAD08_h117C[] asm("D_800DAD08");
extern u16 D_801F4E7C_h117C[] asm("D_801F4E7C");
extern u8 D_801F4EB4_h117C asm("D_801F4EB4");
extern u8 D_800DA612_h117C[] asm("D_800DA612");
void func_801F117C_h117C(u8 n) {
    s32 i, j, cnt;
    u16 k;
    Bt_h117C *bt = &D_800DB078_h117C[n];
    It_h117C *it = D_800DDEF0_h117C;

    bt->h1BC = -1;
    it->b5 = 0;
    for (i = 0; i < 0x50; i++) {
        bt->hCC[i] = 0;
        D_800DB078_h117C[n].h274[i] = 0xFFFF;
    }
    for (i = 0, cnt = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            if (func_800BC594_h117C(bt->h30[i], j) != 0) {
                do {
 if ((D_8006EB5D_h117C & 1) && i != 0 && j != 8) {
                    bt->h40[cnt] &= 0x3FFF;
                }

 } while (0);
                D_800DB078_h117C[n].h1D4[i * 10 + j] = (bt->h40[cnt] & 0x4000) >> 8;
                do {
 if (n < 3) {
                    D_800DAD08_h117C[n * 80 + i * 10 + j] = cnt;
                }

 } while (0);
                if (D_800DB078_h117C[n].h1D4[i * 10 + j] & 0x40) {
                    bt->hCC[i * 10 + j] = 0;
                    D_800DB078_h117C[n].h274[i * 10 + j] = 0xFFFF;
                } else {
                    bt->hCC[i * 10 + j] = bt->h40[cnt] & 0x7FFF;
                    if (bt->hCC[i * 10 + j] != 0) {
                        D_800DB078_h117C[n].h1BC = i;
                    }
                    if (bt->hCC[i * 10 + j] >= 0x11F && bt->hCC[i * 10 + j] <= 0x124) {
                        if (bt->hCC[i * 10 + j] == 0x11F || bt->hCC[i * 10 + j] == 0x121 || bt->hCC[i * 10 + j] == 0x123) {
                            bt->hCC[i * 10 + j] = D_801F4E7C_h117C[(bt->b2D - 0x2B) * 3];
                        } else if (bt->hCC[i * 10 + j] == 0x120 || bt->hCC[i * 10 + j] == 0x122 || bt->hCC[i * 10 + j] == 0x124) {
                            bt->hCC[i * 10 + j] = D_801F4E7C_h117C[(bt->b2D - 0x2B) * 3 + 1];
                        }
                    }
                    if (bt->hCC[i * 10 + j] == 0x7E) {
                        D_801F4EB4_h117C = 1;
                    }
                    D_800DB078_h117C[n].h274[i * 10 + j] = D_800DA612_h117C[n] * 48 + cnt;
                    if (it[bt->hCC[i * 10 + j]].b6 - 1 != i) {
                        if (i < it[bt->hCC[i * 10 + j]].b6 - 1) {
                            k = (it[bt->hCC[i * 10 + j]].b6 - 1 - i) << 8;
                        } else {
                            k = ((i - (it[bt->hCC[i * 10 + j]].b6 - 1)) << 8) | 0x8000;
                        }
                        do {
 D_800DB078_h117C[n].h1D4[i * 10 + j] |= k;
 } while (0);

                    }
                    if (it[bt->hCC[i * 10 + j]].b6 == 0) {
                        D_800DB078_h117C[n].h1D4[i * 10 + j] &= 0xFF;
                    }
                }
                cnt++;
                D_800DB078_h117C[n].h1D4[i * 10 + j] |= it[bt->hCC[i * 10 + j]].h0 & 0x30;
            }
        }
    }
}

typedef struct { u8 pad[0x16E]; s16 h; u8 pad2[0x438 - 0x170]; } S15A8_h15A8;
extern S15A8_h15A8 D_800DB078_h15A8[] asm("D_800DB078");
extern void func_801F117C_h15A8() asm("func_801F117C");
void func_801F15A8(u8 a0) {
    D_800DB078_h15A8[a0].h = -1;
    func_801F117C_h15A8(a0);
}

typedef struct { u8 p[0x16]; s16 h16; u8 p1[0x16]; u8 b2E; u8 p2[0x79]; s32 wA8; u8 p3[0xC]; s16 hB8; u8 p4[0xB2]; s16 h16C; s16 h16E; u8 p5[0x29]; u8 b199; u8 p6[0x3A]; u16 h1D4[0x50]; u8 p7[0x1C4]; } Bt_h15F0;
typedef struct { u8 p[0x8E]; u8 b8E[3]; } Gb_h15F0;
typedef struct { u8 p[0xB0]; } Ec_h15F0;
extern Bt_h15F0 D_800DB078_h15F0[] asm("D_800DB078");
extern Ec_h15F0 *D_801F4EA0_h15F0 asm("D_801F4EA0");
extern Ec_h15F0 *D_801F4ED0_h15F0 asm("D_801F4ED0");
extern void func_801EE0E4_h15F0(void) asm("func_801EE0E4");
extern void func_801EE120_h15F0(void) asm("func_801EE120");
extern void bzero_h15F0(void *, s32) asm("bzero");
extern void memmove_h15F0(void *, void *, s32) asm("memmove");
extern u16 D_80070F56_h15F0 asm("D_80070F56");
extern u16 D_8006EBBE_h15F0 asm("D_8006EBBE");
extern void func_801F15A8_h15F0(s32) asm("func_801F15A8");
extern u8 D_8006EB5D_h15F0 asm("D_8006EB5D");
extern void func_800BC940_h15F0(s32, s32, s32, s32) asm("func_800BC940");
extern u8 D_8006B3F4_h15F0 asm("D_8006B3F4");
extern Gb_h15F0 D_800DAE58_h15F0 asm("D_800DAE58");
extern void func_80342CA4_h15F0(s32, s32, s32) asm("func_80342CA4");
extern u16 func_80019690_h15F0(s32, s32) asm("func_80019690");
void func_801F15F0(u8 a, u8 b) {
    Bt_h15F0 *p;
    Ec_h15F0 *q;

    func_801EE0E4_h15F0();
    p = &D_800DB078_h15F0[a];
    q = D_801F4EA0_h15F0;
    q += b;
    D_801F4ED0_h15F0 = q;
    bzero_h15F0(p, 0x16C);
    func_801EE120_h15F0();
    func_801EE0E4_h15F0();
    memmove_h15F0(p, q, 0xB0);
    if (D_80070F56_h15F0 == 0) {
        p->hB8 = p->h16;
    } else if (D_8006EBBE_h15F0 != 0x1DD) {
        s32 t = p->h16 * 2;
        p->h16 = t;
        p->hB8 = t;
        if ((s16)t > 30000) {
            p->h16 = 30000;
            p->hB8 = 30000;
        }
    }
    func_801F15A8_h15F0(a);
    if ((D_8006EB5D_h15F0 & 1) && a < 3) {
        func_800BC940_h15F0(a, b, 1, 0);
        D_800DB078_h15F0[a].wA8 |= 0x400400;
        D_800DB078_h15F0[a].b199 = 1;
        p->b2E = 8;
        D_800DB078_h15F0[a].h16C = 8;
        if (D_8006B3F4_h15F0 != 0) {
            if (D_800DAE58_h15F0.b8E[a] != 0xFF) {
                if (D_800DAE58_h15F0.b8E[a] == 0xFE) {
                    func_80342CA4_h15F0(a, 0, 1);
                } else {
                    func_80342CA4_h15F0(a, D_800DAE58_h15F0.b8E[a], 0);
                }
            }
        }
    } else {
        p->b2E += func_80019690_h15F0(0, p->b2E >> 2);
        D_800DB078_h15F0[a].h16C = func_80019690_h15F0(D_8006EBBE_h15F0 >= 0x180, p->b2E);
        p->wA8 |= 0x400;
    }
    func_801EE120_h15F0();
}

typedef struct { u8 p[0x20]; u16 h20; u8 p2[0xB]; u8 b2D, b2E; u8 p3[0x79]; s32 wA8; u8 p4[0xC0]; u16 h16C; u8 p5[0x2B]; u8 b199; u8 p6[0x2A]; s32 w1C4; u8 p7[0x270]; } S8_h1864;
typedef struct { u8 b[0xCC]; } Cs_h1864;
typedef struct { u8 p[0x85]; u8 b85[9]; u8 b8E[9]; } Es_h1864;
extern void func_801EE0E4_h1864() asm("func_801EE0E4");
extern void func_801EE120_h1864() asm("func_801EE120");
extern S8_h1864 D_800DB078_h1864[] asm("D_800DB078");
extern void bzero_h1864(void *, s32) asm("bzero");
extern void memmove_h1864(void *, void *, s32) asm("memmove");
extern Cs_h1864 D_8006EBC8_h1864[] asm("D_8006EBC8");
extern u8 D_8006B456_h1864 asm("D_8006B456");
extern Es_h1864 D_800DAE58_h1864 asm("D_800DAE58");
extern void func_800BC940_h1864(u8, u8, s32, s32) asm("func_800BC940");
extern u8 D_8006B3F4_h1864 asm("D_8006B3F4");
extern void func_80342CA4_h1864(s32, s32, s32) asm("func_80342CA4");
extern void func_801F15A8_h1864(u8) asm("func_801F15A8");
void func_801F1864(u8 a, u8 b) {
    S8_h1864 *s;

    func_801EE0E4_h1864();
    s = &D_800DB078_h1864[a];
    bzero_h1864(s, 0x16C);
    func_801EE120_h1864();
    func_801EE0E4_h1864();
    memmove_h1864(s, &D_8006EBC8_h1864[b], 0xCC);
    if (D_8006B456_h1864 == 0) {
        if (D_800DAE58_h1864.b85[a] != 0xFF) {
            s->b2D = D_800DAE58_h1864.b85[a];
            if (D_800DAE58_h1864.b85[a] == 0x31) {
                s->h20 = 0x80;
                b = 0x31;
            }
        }
    }
    func_800BC940_h1864(a, b, 0, 0);
    D_800DB078_h1864[a].b199 = 1;
    D_800DB078_h1864[a].w1C4 = D_800DB078_h1864[a].wA8 |= 0x400400;
    s->b2E = 8;
    D_800DB078_h1864[a].h16C = 8;
    if (D_8006B3F4_h1864 != 0) {
        if (D_800DAE58_h1864.b8E[a] != 0xFF) {
            if (D_800DAE58_h1864.b8E[a] == 0xFE) {
                func_80342CA4_h1864(a, 0, 1);
            } else {
                func_80342CA4_h1864(a, D_800DAE58_h1864.b8E[a], 0);
            }
        }
    }
    func_801F15A8_h1864(a);
    func_801EE120_h1864();
}

typedef struct { s16 x, y, w, h; } Rc_h1A28;
typedef struct { u8 b[0x24]; } B24_h1A28;
typedef struct { u8 p[0xC]; void *wC, *w10; u8 p1[0x10]; u8 b24; u8 p2[0x2B]; void *w50, *w54; u8 p3[0x10]; u8 b68; u8 p4[0x11]; u8 b7A; } Wa_h1A28;
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE; } Wb_h1A28;
extern void func_801EE0E4_h1A28() asm("func_801EE0E4");
extern void func_801EE120_h1A28() asm("func_801EE120");
extern void *D_800723E0_h1A28 asm("D_800723E0");
extern void D_800567D0_h1A28() asm("D_800567D0");
extern B24_h1A28 D_800DAC50_h1A28[] asm("D_800DAC50");
extern void bzero_h1A28(void *, s32) asm("bzero");
extern u8 D_801F4B9C_h1A28[] asm("D_801F4B9C");
extern void LoadImage_h1A28(Rc_h1A28 *, void *) asm("LoadImage");
extern Wa_h1A28 D_800DAA58_h1A28 asm("D_800DAA58");
extern void *func_8003D8F4_h1A28(s32, s32, s32) asm("func_8003D8F4");
extern u8 D_800DDF4D_h1A28 asm("D_800DDF4D");
extern u8 D_800DDF4C_h1A28 asm("D_800DDF4C");
extern u8 D_800DDD32_h1A28 asm("D_800DDD32");
extern Rc_h1A28 D_800DABE8_h1A28[6] asm("D_800DABE8");
extern Wb_h1A28 D_800DDBB0_h1A28 asm("D_800DDBB0");
void func_801F1A28(void) {
    Rc_h1A28 r;
    s32 i;

    func_801EE0E4_h1A28();
    D_800723E0_h1A28 = D_800567D0_h1A28;
    for (i = 0; i < 5; i++) {
        bzero_h1A28(&D_800DAC50_h1A28[i], 0x24);
    }
    r.x = 0x100;
    r.y = 0xFF;
    r.w = 0x100;
    r.h = 1;
    LoadImage_h1A28(&r, D_801F4B9C_h1A28);
    D_800DAA58_h1A28.b7A = 0;
    D_800DAA58_h1A28.b68 = 0;
    D_800DAA58_h1A28.b24 = 0;
    D_800DAA58_h1A28.wC = func_8003D8F4_h1A28(0x100, 0, 3);
    D_800DAA58_h1A28.w10 = func_8003D8F4_h1A28(0x100, 0, 3);
    D_800DAA58_h1A28.w50 = func_8003D8F4_h1A28(0x100, 0, 3);
    D_800DAA58_h1A28.w54 = func_8003D8F4_h1A28(0x100, 0, 3);
    D_800DDF4D_h1A28 = 0;
    D_800DDF4C_h1A28 = 0;
    D_800DDD32_h1A28 = 0;
    D_800DABE8_h1A28[0].x = D_800DABE8_h1A28[0].y = 0;
    D_800DABE8_h1A28[0].w = D_800DABE8_h1A28[0].h = 0xFF;
    D_800DABE8_h1A28[1].w = D_800DABE8_h1A28[2].w = D_800DABE8_h1A28[3].w = D_800DABE8_h1A28[4].w = 0x10;
    D_800DABE8_h1A28[1].h = D_800DABE8_h1A28[2].h = D_800DABE8_h1A28[3].h = D_800DABE8_h1A28[4].h = 0x10;
    D_800DABE8_h1A28[5].w = D_800DABE8_h1A28[5].h = 0x20;
    D_800DABE8_h1A28[1].x = 0;
    D_800DABE8_h1A28[1].y = 0;
    D_800DABE8_h1A28[2].x = 0;
    D_800DABE8_h1A28[2].y = 0x10;
    D_800DABE8_h1A28[3].x = 0x10;
    D_800DABE8_h1A28[3].y = 0;
    D_800DABE8_h1A28[4].x = 0x10;
    D_800DABE8_h1A28[4].y = 0x10;
    D_800DABE8_h1A28[5].x = 0;
    D_800DABE8_h1A28[5].y = 0x20;
    D_800DDBB0_h1A28.h8 = 0x1C0;
    D_800DDBB0_h1A28.hA = 0x100;
    D_800DDBB0_h1A28.h4 = 0x140;
    D_800DDBB0_h1A28.h6 = 0xE0;
    D_800DDBB0_h1A28.hC = 0x140;
    D_800DDBB0_h1A28.hE = 0xE0;
    func_801EE120_h1A28();
}

typedef struct { u16 h0[0x20]; u8 b40[0x20]; u8 b60[0x23]; u8 b83; u8 p[0x100]; u8 b184, b185; u16 h186; u8 b188, b189, b18A, b18B; u8 p1[0x14]; u8 b1A0; u8 p2[2]; u8 b1A3; u8 p3[3]; u8 b1A7; u8 p4[4]; } En_h1BD8;
typedef struct { u8 b; u8 p[7]; } R8_h1BD8;
typedef struct { En_h1BD8 *e[0x20]; s32 w80; u16 h84[0x300]; u8 b684[0x20]; u8 p[0x16]; R8_h1BD8 r[8][5]; u8 p1[0x22]; s16 h81C[9]; u8 b82E, b82F, b830, b831; u8 p2[7]; u8 b839; } Dd_h1BD8;
typedef struct { u16 h; u8 p[0x3E]; } R4_h1BD8;
typedef struct { u8 p[0x80]; u32 w80; R4_h1BD8 r[1]; } Dq_h1BD8;
typedef struct { s32 w0; Dq_h1BD8 *w4; s32 w8; } Dt_h1BD8;
typedef struct { u8 p[0x1B8]; u8 b1B8; u8 p1[0x27F]; } Un_h1BD8;
typedef struct { u8 p[0x2310]; u16 h2310[0x300]; } Sa_h1BD8;
extern void func_8004582C_h1BD8(s32) asm("func_8004582C");
extern void func_8003DB78_h1BD8(void *) asm("func_8003DB78");
extern u8 D_80355D64_h1BD8[] asm("D_80355D64");
extern u16 D_8006EBBE_h1BD8 asm("D_8006EBBE");
extern s32 func_80044924_h1BD8(s32) asm("func_80044924");
extern void *func_8003D8F4_h1BD8(s32, s32, s32) asm("func_8003D8F4");
extern Dt_h1BD8 *D_800DDF44_h1BD8 asm("D_800DDF44");
extern void func_80045F14_h1BD8(s32, void *, s32) asm("func_80045F14");
extern u8 D_80355D70_h1BD8[] asm("D_80355D70");
extern Dd_h1BD8 *D_800DDB30_h1BD8 asm("D_800DDB30");
extern void bzero_h1BD8(void *, s32) asm("bzero");
extern void func_801EE040_h1BD8(void) asm("func_801EE040");
extern void func_800BC744_h1BD8(void *) asm("func_800BC744");
extern Dq_h1BD8 *D_800DDB5C_h1BD8 asm("D_800DDB5C");
extern s32 D_800DAAE0_h1BD8 asm("D_800DAAE0");
extern void func_801EE0E4_h1BD8(void) asm("func_801EE0E4");
extern u8 D_80355D7C_h1BD8[] asm("D_80355D7C");
extern void func_801EE120_h1BD8(void) asm("func_801EE120");
extern u8 D_800DA612_h1BD8[] asm("D_800DA612");
extern Un_h1BD8 D_800DB078_h1BD8[] asm("D_800DB078");
extern u8 D_800DB03A_h1BD8 asm("D_800DB03A");
extern Sa_h1BD8 D_8006EBC8_h1BD8 asm("D_8006EBC8");
extern u8 D_800DDF4B_h1BD8 asm("D_800DDF4B");
extern u8 D_800DDD30_h1BD8 asm("D_800DDD30");
void func_801F1BD8(void) {
    s32 i, j;
    En_h1BD8 *e;

    func_8004582C_h1BD8(6);
    func_8003DB78_h1BD8(D_80355D64_h1BD8);
    D_800DDF44_h1BD8 = func_8003D8F4_h1BD8(func_80044924_h1BD8(D_8006EBBE_h1BD8 + 0x98), 0, 3);
    func_80045F14_h1BD8(D_8006EBBE_h1BD8 + 0x98, D_800DDF44_h1BD8, 0);
    func_8003DB78_h1BD8(D_80355D70_h1BD8);
    D_800DDB30_h1BD8 = func_8003D8F4_h1BD8(0x83C, 0, 3);
    bzero_h1BD8(D_800DDB30_h1BD8, 0x83C);
    func_801EE040_h1BD8();
    func_800BC744_h1BD8(D_800DDF44_h1BD8);
    D_800DDB5C_h1BD8 = D_800DDF44_h1BD8->w4;
    D_800DAAE0_h1BD8 = D_800DDF44_h1BD8->w8;
    D_800DDB30_h1BD8->w80 = (s32)&D_800DDB5C_h1BD8->r[D_800DDB5C_h1BD8->w80];
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            D_800DDB30_h1BD8->r[i][j].b = 0;
        }
        D_800DDB30_h1BD8->h81C[i] = -1;
    }
    for (i = 0; i < D_800DDB5C_h1BD8->w80; i++) {
        func_801EE0E4_h1BD8();
        func_8003DB78_h1BD8(D_80355D7C_h1BD8);
        D_800DDB30_h1BD8->e[i] = func_8003D8F4_h1BD8(0x1AC, 0, 3);
        bzero_h1BD8(D_800DDB30_h1BD8->e[i], 0x1AC);
        for (j = 0; j < 0x20; j++) {
            D_800DDB30_h1BD8->e[i]->h0[j] = 0xFFFF;
            D_800DDB30_h1BD8->e[i]->b40[j] = 0xFF;
            D_800DDB30_h1BD8->e[i]->b60[j] = 0xFF;
        }
        D_800DDB30_h1BD8->e[i]->h186 = 0;
        D_800DDB30_h1BD8->e[i]->b188 = 0;
        D_800DDB30_h1BD8->e[i]->b184 = 0;
        D_800DDB30_h1BD8->b684[i] = i;
        D_800DDB30_h1BD8->e[i]->h0[0] = D_800DDB5C_h1BD8->r[i].h;
        D_800DDB30_h1BD8->e[i]->b40[0] = 0;
        D_800DDB30_h1BD8->e[i]->b60[0] = 0;
        D_800DDB30_h1BD8->e[i]->b83 = 0xFF;
        D_800DDB30_h1BD8->e[i]->b18B = 0;
        D_800DDB30_h1BD8->e[i]->b1A0 = 8;
        e = D_800DDB30_h1BD8->e[i];
        e->b18A = 0;
        e->b189 = 0;
        e->b185 = 0;
        e->b1A3 = 0;
        D_800DDB30_h1BD8->e[i]->b1A7 = 0xFF;
        func_801EE120_h1BD8();
    }
    for (; i < 0x20; i++) {
        D_800DDB30_h1BD8->b684[i] = 0xFF;
    }
    D_800DDB30_h1BD8->b82E = 0;
    for (i = 0; i < 3; i++) {
        D_800DDB30_h1BD8->h84[i + 0x1F] = D_800DB078_h1BD8[i].b1B8 = D_800DA612_h1BD8[i];
    }
    for (i = 3; i < 9; i++) {
        D_800DDB30_h1BD8->h84[i + 0x1F] = D_800DB078_h1BD8[i].b1B8;
    }
    for (i = 0; i < 4; i++) {
        D_800DDB30_h1BD8->h84[i * 3 + 0x10] = 0xFF;
        D_800DDB30_h1BD8->h84[i * 3 + 0x11] = 0xFFFF;
        D_800DDB30_h1BD8->h84[i * 3 + 0x12] = 0;
    }
    D_800DB03A_h1BD8 = 0xFF;
    for (i = 0; i < 8; i++) {
        D_800DDB30_h1BD8->h84[i] = D_8006EBC8_h1BD8.h2310[i + 0x1E8];
    }
    for (i = 0; i < 0x10; i++) {
        D_800DDB30_h1BD8->h84[i + 0x30] = D_8006EBC8_h1BD8.h2310[i + 0x1F0];
    }
    D_800DDB30_h1BD8->b831 = 1;
    D_800DDB30_h1BD8->h84[0x2E] = 1;
    D_800DDB30_h1BD8->b839 = 0;
    D_800DDF4B_h1BD8 = 0;
    D_800DDD30_h1BD8 = 0;
}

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

typedef struct { u8 a[3]; u8 b[3]; u8 p[9]; u8 cF, c10; u8 p1[9]; u8 c1A, c1B; } En_h213C;
typedef struct { u8 p[0x88]; u8 a[3]; u8 b[3]; } Bb_h213C;
extern void func_801F213C_h213C(void) asm("func_801F213C");
extern u8 D_8006EBC0_h213C asm("D_8006EBC0");
extern u16 D_8006EBBE_h213C asm("D_8006EBBE");
extern s32 func_80019690_h213C(s32, s32) asm("func_80019690");
extern u16 D_801F4E58_h213C[] asm("D_801F4E58");
extern u8 D_801F4ECC_h213C asm("D_801F4ECC");
extern u16 *D_801F4EA8_h213C asm("D_801F4EA8");
extern En_h213C *D_801F4EAC_h213C asm("D_801F4EAC");
extern u8 D_800DA6F8_h213C[] asm("D_800DA6F8");
extern void memmove_h213C(void *, void *, s32) asm("memmove");
extern u8 D_800DA78C_h213C[] asm("D_800DA78C");
extern u8 D_800DAAEE_h213C[] asm("D_800DAAEE");
extern Bb_h213C D_800DAE58_h213C asm("D_800DAE58");
extern u8 D_8006EAC0_h213C asm("D_8006EAC0");
extern s16 D_800DA616_h213C asm("D_800DA616");
extern s16 D_800DA600_h213C asm("D_800DA600");
extern u8 D_8006EB5D_h213C asm("D_8006EB5D");
extern u8 D_800DA970_h213C[] asm("D_800DA970");
extern u8 D_80072404_h213C asm("D_80072404");
extern u8 *D_801F4EB0_h213C asm("D_801F4EB0");
extern void func_8003D504_h213C(void *) asm("func_8003D504");
extern u8 D_800DA612_h213C[] asm("D_800DA612");
void func_801F213C_h213C(void) {
    s32 i, j;
    s32 pad[4];
    En_h213C *old;
    s32 n;
    u8 x;

    if (D_8006EBC0_h213C != 0) {
        if (D_8006EBBE_h213C < 0x200) {
            s32 r = func_80019690_h213C(0, 0x9F5);
            for (i = 0; i < 8; i++) {
                if ((u16)r >= D_801F4E58_h213C[i * 2] && (u16)r < D_801F4E58_h213C[i * 2 + 1]) {
                    r = i;
                    break;
                }
            }
            D_801F4ECC_h213C = 7 - r;
            D_8006EBBE_h213C = D_801F4EA8_h213C[D_8006EBBE_h213C * 8 + D_801F4ECC_h213C];
        } else {
            D_8006EBBE_h213C -= 0x200;
        }
    } else {
        if (D_8006EBBE_h213C < 0x200) {
            D_8006EBBE_h213C = D_801F4EA8_h213C[D_8006EBBE_h213C * 8 + D_801F4ECC_h213C];
        } else {
            D_8006EBBE_h213C -= 0x200;
        }
    }
    old = D_801F4EAC_h213C;
    D_801F4EAC_h213C = old + D_8006EBBE_h213C;
    memmove_h213C(D_800DA6F8_h213C, D_801F4EAC_h213C, 0x1C);
    for (i = 0; i < 3; i++) {
        D_800DA78C_h213C[i] = 0xFF;
        D_800DAAEE_h213C[i] = 0;
    }
    n = 0;
    for (i = 0; i < 3; i++) {
        if (D_801F4EAC_h213C->b[i] != 0 && D_801F4EAC_h213C->a[i] != 0xFF) {
            x = D_800DAE58_h213C.a[i];
            if (x == 0xFF) {
                D_800DA78C_h213C[n] = D_801F4EAC_h213C->a[i];
                D_800DAAEE_h213C[n] = D_801F4EAC_h213C->b[i];
                n++;
            } else if (x != 0xFE) {
                D_800DA78C_h213C[n] = x;
                D_800DAAEE_h213C[n] = D_800DAE58_h213C.b[i];
                n++;
            }
        }
    }
    D_8006EAC0_h213C = D_801F4EAC_h213C->c1A;
    D_800DA616_h213C = D_801F4EAC_h213C->c1B * 8;
    D_800DA600_h213C = D_801F4EAC_h213C->c10 * 8;
    D_8006EB5D_h213C = D_801F4EAC_h213C->cF & 1;
    if (D_8006EBBE_h213C == 0x1D8) {
        D_8006EB5D_h213C |= 2;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            D_800DA970_h213C[i * 4 + j] = 1 << D_801F4EB0_h213C[D_80072404_h213C * 3 + i];
        }
    }
    func_8003D504_h213C(D_801F4EB0_h213C);
    func_8003D504_h213C(old);
    func_8003D504_h213C(D_801F4EA8_h213C);
    if (D_8006EBBE_h213C == 0x1DD) {
        D_800DA612_h213C[2] = 0xFF;
        D_800DA612_h213C[1] = 0xFF;
    }
}

typedef struct { u8 p[0x84]; s32 x, y, z; } Kq_h24A0;
typedef struct { u8 p[0x24]; Kq_h24A0 *w24; } Sb_h24A0;
typedef struct { u8 b0, b1; u8 p[0x12]; u16 h14; u8 p1[0xA]; u16 h20; u8 p2[0xB]; u8 b2D; u8 p3[0x13E]; Sb_h24A0 s; u8 p4[0x1C]; s32 w1B0; u8 p5[4]; u8 b1B8; u8 p6[0x1B]; u16 h1D4[8][10]; u8 p7[0xE0]; u8 b354; u8 p8[0xDF]; u8 b434, b435, b436, b437; } S8_h24A0;
typedef struct { u8 p[0x101]; u8 b101; u8 p1[0x42]; u8 b144; } Bt_h24A0;
typedef struct { u8 p[0x11]; u8 b11, b12, b13; } Ss_h24A0;
extern Bt_h24A0 D_800DAF20_h24A0 asm("D_800DAF20");
extern Ss_h24A0 D_800DA728_h24A0[] asm("D_800DA728");
extern s32 D_800DAEF0_h24A0 asm("D_800DAEF0");
extern S8_h24A0 D_800DB078_h24A0[] asm("D_800DB078");
extern u8 D_800DA718_h24A0[] asm("D_800DA718");
extern u8 D_800DA721_h24A0 asm("D_800DA721");
extern u8 D_800DDD31_h24A0 asm("D_800DDD31");
extern u8 D_800DDBC6_h24A0 asm("D_800DDBC6");
extern s16 D_8006EBB6_h24A0 asm("D_8006EBB6");
extern u8 D_800DDCCC_h24A0 asm("D_800DDCCC");
extern void bzero_h24A0(void *, s32) asm("bzero");
extern s32 rand_h24A0() asm("rand");
void func_801F24A0(void) {
    s32 i;
    Bt_h24A0 *p = &D_800DAF20_h24A0;

    bzero_h24A0(p, 0x158);
    p->b101 = 0xFF;
    p->b144 = 1;
    D_800DAEF0_h24A0 = 0;
    for (i = 0; i < 5; i++) {
        D_800DA728_h24A0[i].b11 = 0;
        D_800DA728_h24A0[i].b13 = 0;
    }
    for (i = 0; i < 9; i++) {
        bzero_h24A0(&D_800DB078_h24A0[i], 0x438);
        D_800DB078_h24A0[i].b1B8 = 0xFF;
        D_800DA718_h24A0[i] = 0xFF;
    }
    D_800DA721_h24A0 = 0xFF;
    D_800DDD31_h24A0 = 1;
    D_800DDBC6_h24A0 = 1;
    D_8006EBB6_h24A0 = rand_h24A0() % 256;
    D_800DDCCC_h24A0 = 0;
}

typedef struct { u8 p[4]; u8 b4, b5, b6, b7; u8 p1[0x20]; u8 b28, b29, b2A, b2B, b2C; } Pa_h25B4;
typedef struct { u8 p[6]; u8 b6, b7; } Pb_h25B4;
typedef struct { u8 p[0xE6]; u8 bE6, bE7, bE8, bE9, bEA; u8 p1[0x2A]; u8 b115; s16 h116; u8 p2[2]; u8 b11A; u8 p3[0x20]; u8 b13B; u8 p4[0x10]; s16 h14C[3]; u8 b152[3], b155; } Bs_h25B4;
typedef struct { u8 p[0x83]; u8 b83; u8 b84[0x14]; } Pc_h25B4;
typedef struct { u8 p[0x20]; u8 b20; u8 p1[0xC]; u8 b2D; u8 p2[0x9E]; u8 bCC[0x36C]; } Ch_h25B4;
typedef struct { u8 p[0x2DE8]; u8 name[8][16]; } Nm_h25B4;
typedef struct { u8 p[0x14]; s32 w14; } Fd_h25B4;
extern void func_800C8800_h25B4(s32) asm("func_800C8800");
extern void func_800D54A4_h25B4(s32) asm("func_800D54A4");
extern void bzero_h25B4(void *, s32) asm("bzero");
extern void *memmove_h25B4(void *, void *, s32) asm("memmove");
extern void func_800C80E8_h25B4(s32) asm("func_800C80E8");
extern Pa_h25B4 D_800DA980_h25B4 asm("D_800DA980");
extern Pb_h25B4 D_800DABD8_h25B4 asm("D_800DABD8");
extern Bs_h25B4 D_800DAF20_h25B4 asm("D_800DAF20");
extern u8 D_800DDBCE_h25B4 asm("D_800DDBCE");
extern u8 D_8006EBBC_h25B4 asm("D_8006EBBC");
extern Pc_h25B4 D_800DA9B8_h25B4 asm("D_800DA9B8");
extern u8 D_801F4EB4_h25B4 asm("D_801F4EB4");
extern u8 D_800DDB38_h25B4[] asm("D_800DDB38");
extern u8 D_800DA612_h25B4[] asm("D_800DA612");
extern u8 D_800DA790_h25B4[][0xA0] asm("D_800DA790");
extern Ch_h25B4 D_800DB078_h25B4[] asm("D_800DB078");
extern u8 D_8006EBB0_h25B4[] asm("D_8006EBB0");
extern Nm_h25B4 D_8006EBC8_h25B4 asm("D_8006EBC8");
extern Fd_h25B4 D_8005783C_h25B4 asm("D_8005783C");
extern u16 D_800DA616_h25B4 asm("D_800DA616");
extern u16 D_8006EBBE_h25B4 asm("D_8006EBBE");
extern u8 D_80072406_h25B4[] asm("D_80072406");
extern u8 D_800723A0_h25B4[] asm("D_800723A0");
extern u8 D_800DA6EC_h25B4 asm("D_800DA6EC");
extern u8 D_800DAE55_h25B4 asm("D_800DAE55");
extern u8 D_800DAE54_h25B4 asm("D_800DAE54");
extern s16 D_800DA6EE_h25B4 asm("D_800DA6EE");
extern s16 D_800DDF48_h25B4 asm("D_800DDF48");
extern u8 D_800DDFD1_h25B4 asm("D_800DDFD1");
extern u8 D_8006B457_h25B4 asm("D_8006B457");
extern u8 D_800DDEEE_h25B4 asm("D_800DDEEE");
extern s16 D_8006EBB4_h25B4 asm("D_8006EBB4");
extern s16 D_800723F8_h25B4[] asm("D_800723F8");
extern u8 D_800DAC48_h25B4 asm("D_800DAC48");
extern Ch_h25B4 *D_800723A4_h25B4 asm("D_800723A4");
extern Ch_h25B4 *D_800723A8_h25B4 asm("D_800723A8");
extern Ch_h25B4 *D_800723AC_h25B4 asm("D_800723AC");
extern Ch_h25B4 *D_800723B0_h25B4 asm("D_800723B0");
extern Ch_h25B4 *D_800723B8_h25B4 asm("D_800723B8");
extern Ch_h25B4 *D_800723C0_h25B4 asm("D_800723C0");
extern Ch_h25B4 *D_800723C8_h25B4 asm("D_800723C8");
extern Ch_h25B4 *D_800723D0_h25B4 asm("D_800723D0");
extern Ch_h25B4 *D_800723D8_h25B4 asm("D_800723D8");
extern Ch_h25B4 *D_800723E4_h25B4 asm("D_800723E4");
/* Set up the battle variables before an encounter starts. */
void func_801F25B4(void) {
    s32 i, j, k, n;
    u8 *p, *q;
    s32 a;
    u8 unused[8];

    D_800DA980_h25B4.b4 = 0xFF;
    D_800DABD8_h25B4.b7 = 1;
    D_800DABD8_h25B4.b6 = 1;
    D_800DAF20_h25B4.b13B = 1;
    D_800DA980_h25B4.b7 = 1;
    D_800DAF20_h25B4.bE6 = 5;
    D_800DDBCE_h25B4 = 0;
    D_800DAF20_h25B4.bEA = 0;
    D_800DAF20_h25B4.bE9 = 0;
    D_8006EBBC_h25B4 = 0;
    D_800DA980_h25B4.b2C = 0;
    D_800DA980_h25B4.b2B = 0;
    D_800DA980_h25B4.b28 = 0;
    D_800DA980_h25B4.b5 = 0;
    D_800DAF20_h25B4.bE8 = 0;
    D_800DAF20_h25B4.bE7 = 0;
    D_800DAF20_h25B4.h116 = -1;
    D_800DAF20_h25B4.b11A = 0xFF;
    D_800DAF20_h25B4.b115 = 0xFF;
    func_800C8800_h25B4(0);
    func_800D54A4_h25B4(0x40);
    bzero_h25B4(&D_800DA9B8_h25B4, sizeof(D_800DA9B8_h25B4));
    if (D_801F4EB4_h25B4) {
        D_800DA9B8_h25B4.b83 = 1;
        for (i = 0; i < 6; i++) {
            D_800DA9B8_h25B4.b84[i] = 0;
        }
    }
    for (j = 0; j < 0x24; j++) {
        D_800DDB38_h25B4[j] = 0;
    }
    D_800DAF20_h25B4.b155 = 0xFF;
    for (i = 0; i < 3; i++) {
        D_800DAF20_h25B4.h14C[i] = 0;
        D_800DAF20_h25B4.b152[i] = 0xFF;
        memmove_h25B4(D_800DA790_h25B4[i], D_800DB078_h25B4[i].bCC, 0xA0);
        D_8006EBB0_h25B4[i] = D_800DB078_h25B4[i].b2D;
        if (D_800DA612_h25B4[i] == 0xD) {
            D_800DDB38_h25B4[0] = 0x81;
            D_800DDB38_h25B4[0xC] = 0x81;
            D_800DDB38_h25B4[0x18] = 0x81;
            for (n = 0, j = 0, k = 1; n < 3;) {
                D_800DDB38_h25B4[k] = D_8006EBC8_h25B4.name[D_800DA612_h25B4[i]][j];
                D_800DDB38_h25B4[k + 0xC] = D_8006EBC8_h25B4.name[D_800DA612_h25B4[i]][j];
                D_800DDB38_h25B4[k + 0x18] = D_8006EBC8_h25B4.name[D_800DA612_h25B4[i]][j];
                j++;
                k++, n++;
                if (D_8006EBC8_h25B4.name[D_800DA612_h25B4[i]][j] < 0x20) break;
            }
            for (k = 0; D_800DDB38_h25B4[k]; k++);
            for (n = 0; n < 3; n++) {
                q = (u8 *)&D_8005783C_h25B4 + D_8005783C_h25B4.w14;
                p = q + *(u16 *)(q + n * 2 + 0x18E);
                for (j = 0; j < 7; j++, p++) {
                    D_800DDB38_h25B4[k + n * 12 + j] = *p;
                }
            }
        }
    }
    D_800DA616_h25B4 = ~D_800DA616_h25B4;
    if (D_8006EBBE_h25B4 == 0x1B1) {
        for (i = 0; i < 3; i++) {
            D_80072406_h25B4[i] = D_800DA612_h25B4[i];
            D_800723A0_h25B4[i] = D_800DB078_h25B4[i].b20;
        }
        for (i = 0; i < 2; i++) {
            for (j = i + 1; j < 3; j++) {
                if (D_80072406_h25B4[j] < D_80072406_h25B4[i]) {
                    a = D_80072406_h25B4[i];
                    D_80072406_h25B4[i] = D_80072406_h25B4[j];
                    D_80072406_h25B4[j] = a;
                    a = D_800723A0_h25B4[i];
                    D_800723A0_h25B4[i] = D_800723A0_h25B4[j];
                    D_800723A0_h25B4[j] = a;
                }
            }
        }
    }
    func_800C80E8_h25B4(0);
    D_800DA6EC_h25B4 = 0;
    D_800DAE55_h25B4 = 0;
    D_800DAE54_h25B4 = 0;
    D_800DA6EE_h25B4 = 0;
    D_800DDF48_h25B4 = 0;
    D_800DDFD1_h25B4 = 0;
    if (D_8006B457_h25B4) {
        D_800DDEEE_h25B4 = 1;
    } else {
        D_800DDEEE_h25B4 = 0;
    }
    D_8006EBB4_h25B4 = 0;
    for (i = 0; i < 6; i++) {
        D_800723F8_h25B4[i] = 0;
    }
    D_800DAC48_h25B4 = 0;
    D_800723A4_h25B4 = &D_800DB078_h25B4[0];
    D_800723A8_h25B4 = &D_800DB078_h25B4[1];
    D_800723AC_h25B4 = &D_800DB078_h25B4[2];
    D_800723B0_h25B4 = &D_800DB078_h25B4[3];
    D_800723B8_h25B4 = &D_800DB078_h25B4[4];
    D_800723C0_h25B4 = &D_800DB078_h25B4[5];
    D_800723C8_h25B4 = &D_800DB078_h25B4[6];
    D_800723D0_h25B4 = &D_800DB078_h25B4[7];
    D_800723D8_h25B4 = &D_800DB078_h25B4[8];
    D_800723E4_h25B4 = &D_800DB078_h25B4[9];
}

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

typedef struct { u8 p[0x85]; u8 b85, b86, b87, b88, b89, b8A, b8B, b8C, b8D, b8E, b8F, b90, b91, b92, b93; } Ds_h2B40;
typedef struct { s16 x, y, z, w; } S4_h2B40;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h2B40;
typedef struct { s32 x, y, z, w; } V4_h2B40;
typedef struct { S4_h2B40 r; V4_h2B40 v8; Mt_h2B40 m18; } Cm_h2B40;
typedef struct { u8 p[0x2DE4]; u8 b2DE4[3]; u8 b2DE7; } Gs_h2B40;
extern u8 D_800DA611_h2B40 asm("D_800DA611");
extern void func_801EE178_h2B40(void) asm("func_801EE178");
extern Ds_h2B40 D_800DAE58_h2B40 asm("D_800DAE58");
extern void bzero_h2B40(void *, s32) asm("bzero");
extern u8 D_8006EBC0_h2B40 asm("D_8006EBC0");
extern u8 D_8006B3F4_h2B40 asm("D_8006B3F4");
extern void func_80342A20_h2B40(void) asm("func_80342A20");
extern void func_800306AC_h2B40(s32, s32) asm("func_800306AC");
extern void func_8003073C_h2B40(s32, s32, s32, s32, s32, s32) asm("func_8003073C");
extern void func_800307CC_h2B40(s32) asm("func_800307CC");
extern u8 D_8006EB5D_h2B40 asm("D_8006EB5D");
extern u8 D_8006EBC1_h2B40 asm("D_8006EBC1");
extern u8 D_801F4EB4_h2B40 asm("D_801F4EB4");
extern u8 D_800DB021_h2B40 asm("D_800DB021");
extern Gs_h2B40 D_8006EBC8_h2B40 asm("D_8006EBC8");
extern u8 D_800DA612_h2B40[] asm("D_800DA612");
extern u16 D_8006EBBE_h2B40 asm("D_8006EBBE");
extern u8 D_800719AF_h2B40 asm("D_800719AF");
extern void func_803414B0_h2B40(void) asm("func_803414B0");
extern void func_801F20F4_h2B40(void) asm("func_801F20F4");
extern void func_801F24A0_h2B40(void) asm("func_801F24A0");
extern Cm_h2B40 D_8006EB60_h2B40 asm("D_8006EB60");
extern void RotMatrix_h2B40(S4_h2B40 *, Mt_h2B40 *) asm("RotMatrix");
extern void func_80026404_h2B40(Mt_h2B40 *, V4_h2B40 *) asm("func_80026404");
extern void func_80032FAC_h2B40(Mt_h2B40 *) asm("func_80032FAC");
extern s32 D_8007ED6C_h2B40 asm("D_8007ED6C");
extern void SetRotMatrix_h2B40(s32) asm("SetRotMatrix");
extern void SetTransMatrix_h2B40(s32) asm("SetTransMatrix");
void func_801F2B40(void) {
    u8 ok = 1;
    s32 i;

    D_800DA611_h2B40 = 0;
    func_801EE178_h2B40();
    bzero_h2B40(&D_800DAE58_h2B40, 0x94);
    D_800DAE58_h2B40.b85 = D_800DAE58_h2B40.b86 = D_800DAE58_h2B40.b87 = D_800DAE58_h2B40.b88 = D_800DAE58_h2B40.b89 = D_800DAE58_h2B40.b8A = D_800DAE58_h2B40.b8E = D_800DAE58_h2B40.b8F = D_800DAE58_h2B40.b90 = 0xFF;
    if (D_8006EBC0_h2B40 == 0) {
        if (D_8006B3F4_h2B40 != 0) {
            func_80342A20_h2B40();
        }
    } else {
        func_800306AC_h2B40(0x3C0, 0x1F6);
        func_8003073C_h2B40(8, 0x10, 0x140, 0xC8, 0, 0x200);
        func_800307CC_h2B40(1);
    }
    D_8006EB5D_h2B40 = 0;
    D_8006EBC1_h2B40 = 0;
    D_801F4EB4_h2B40 = 0;
    D_800DB021_h2B40 = 0xFF;
    for (i = 0; i < 3; i++) {
        if (D_8006EBC8_h2B40.b2DE4[i] > 0x40) {
            D_800DA612_h2B40[i] = 0xFF;
        } else {
            D_800DA612_h2B40[i] = D_8006EBC8_h2B40.b2DE4[i];
        }
    }
    if (D_8006EBBE_h2B40 != 0x3DD && D_800719AF_h2B40 != 0xFF) {
        for (i = 0; i < 3; i++) {
            if (D_800719AF_h2B40 == D_800DA612_h2B40[i]) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            for (i = 0; i < 3; i++) {
                if (D_800DA612_h2B40[i] == 0) {
                    D_800DA612_h2B40[i] = D_8006EBC8_h2B40.b2DE7;
                }
            }
        }
    }
    if (D_8006B3F4_h2B40 != 0) {
        func_803414B0_h2B40();
    }
    func_801F20F4_h2B40();
    func_801F24A0_h2B40();
    RotMatrix_h2B40(&D_8006EB60_h2B40.r, &D_8006EB60_h2B40.m18);
    func_80026404_h2B40(&D_8006EB60_h2B40.m18, &D_8006EB60_h2B40.v8);
    func_80032FAC_h2B40(&D_8006EB60_h2B40.m18);
    SetRotMatrix_h2B40(D_8007ED6C_h2B40);
    SetTransMatrix_h2B40(D_8007ED6C_h2B40);
}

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
