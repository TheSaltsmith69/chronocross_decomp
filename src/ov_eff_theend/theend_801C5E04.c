#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_ripple_b701(s32, s32) asm("func_8002CEB4");
void func_801C7580_ripple_1C7910_b701(void) asm("func_801C7910");
void func_801C7268_ripple_1C780C_b701(s32) asm("func_801C780C");
void func_801C7818_ripple_1C7680_b701(s32) asm("func_801C7680");
void func_801C791C_ripple_1C76A4_b701(s32) asm("func_801C76A4");
void func_801C7984_ripple_1C7ADC_b701(void) asm("func_801C7ADC");
void func_801C82DC_ripple_1C7D64_b701(void) asm("func_801C7D64");
/* Effect entry: modes 0/1 and 0x180-0x182 run hooks, 2 runs a hook then the default handler,
 * anything else goes to the default handler. The hook modes return `ret` unset (the original
 * returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C7580_ripple_1C7910_b701();
        break;
    case 0x182:
        func_801C7268_ripple_1C780C_b701(arg1);
        break;
    case 0x180:
        func_801C7818_ripple_1C7680_b701(arg1);
        break;
    case 0x181:
        func_801C791C_ripple_1C76A4_b701(arg1);
        break;
    case 1:
        func_801C7984_ripple_1C7ADC_b701();
        break;
    case 2:
        func_801C82DC_ripple_1C7D64_b701();
        ret = func_8002CEB4_ripple_b701(2, arg1);
        break;
    default:
        ret = func_8002CEB4_ripple_b701(mode, arg1);
        break;
    }
    return ret;
}

s32 func_8003D504_b219(u8 *) asm("func_8003D504");

void func_801C5EF8(u8 *arg0) {
    func_8003D504_b219(*(u8 **)(arg0 + 4));
    func_8003D504_b219(arg0);
}

/* near-twin of func_801C7458 (0 immediates changed) */
typedef struct { s16 vx, vy, vz; } SVec3_d6;
s32 rcos_d6_b701(s32) asm("func_80025114");
s32 rsin_d6_b701(s32) asm("func_80025044");
/* Rotate point p about center c by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void func_801C5F2C(SVec3_d6 *p, SVec3_d6 *c, s16 angle, s16 axis) {
    SVec3_d6 d;

    d.vx = p->vx - c->vx;
    d.vy = p->vy - c->vy;
    d.vz = p->vz - c->vz;
    switch (axis) {
    case 0:
        p->vy = (d.vy * rcos_d6_b701(angle) - d.vz * rsin_d6_b701(angle)) >> 12;
        p->vz = (d.vy * rsin_d6_b701(angle) + d.vz * rcos_d6_b701(angle)) >> 12;
        p->vx = d.vx;
        break;
    case 1:
        p->vx = (d.vz * rsin_d6_b701(angle) + d.vx * rcos_d6_b701(angle)) >> 12;
        p->vz = (d.vz * rcos_d6_b701(angle) - d.vx * rsin_d6_b701(angle)) >> 12;
        p->vy = d.vy;
        break;
    case 2:
        p->vx = (d.vx * rcos_d6_b701(angle) - d.vy * rsin_d6_b701(angle)) >> 12;
        p->vy = (d.vx * rsin_d6_b701(angle) + d.vy * rcos_d6_b701(angle)) >> 12;
        p->vz = d.vz;
        break;
    }
    p->vx += c->vx;
    p->vy += c->vy;
    p->vz += c->vz;
}

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C61C8);

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C66AC);

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C6800);

extern s32 D_801C7E70_h6980 asm("D_801C7E70");
extern s32 D_801C7E68_h6980 asm("D_801C7E68");
s32 func_801C6980(void) {
    s32 r = D_801C7E70_h6980;
    D_801C7E68_h6980++;
    D_801C7E70_h6980 = r + 0x50;
    return r;
}

void *func_8003D8F4_b0(s32, s32, s32) asm("func_8003D8F4");
void func_801C6A24_b0(s32) asm("func_801C6A24");
extern s32 D_801C7E68_b0 asm("D_801C7E68");
extern void *D_801C7E6C_b0 asm("D_801C7E6C");
extern void *D_801C7E70_b0 asm("D_801C7E70");
typedef struct { s32 n; void *buf; } H_l; H_l *func_801C69A4(s32 arg0, s32 arg1) { H_l *p = func_8003D8F4_b0(0x10, arg1, 6); p->buf = func_8003D8F4_b0(0xBB80, arg1, 6); D_801C7E68_b0 = 0; D_801C7E6C_b0 = p; D_801C7E70_b0 = p->buf; func_801C6A24_b0(arg0); p->n = D_801C7E68_b0; return p; }

void memset_t(void *, s32, s32) asm("memset");
void func_801C6ADC_t(s32, s32, s32) asm("func_801C6ADC");
void func_801C6E54_t(s32, s32, s32) asm("func_801C6E54");
void func_801C71F8_t(s32, void *) asm("func_801C71F8");
typedef struct { u8 a, b, c, d; } C4_t;
extern s16 D_801C7E84_t asm("D_801C7E84");
extern s16 D_801C7E86_t asm("D_801C7E86");
extern s16 D_801C7E88_t asm("D_801C7E88");
extern C4_t D_801C7E8C_t asm("D_801C7E8C");
void func_801C6A24(u8 *p) { u8 buf[8]; u8 c[4]; u16 f; memset_t(buf, 0, 8); f = *(u16 *)(p + 0x12); if (!(f & 1)) { D_801C7E86_t = f & 2; D_801C7E88_t = 0; c[0] = p[0x14]; c[1] = p[0x15]; c[2] = p[0x16]; D_801C7E84_t = 100; { s32 x = *(s32 *)p; s32 y = *(u16 *)(p + 0x10); s32 z = *(s32 *)(p + 4); *(s32 *)&D_801C7E8C_t = *(s32 *)c; func_801C6ADC_t(x, y, z); } func_801C6E54_t(*(s32 *)p, *(u16 *)(p + 0x1E), *(s32 *)(p + 0x20)); func_801C71F8_t(*(s32 *)(p + 8), buf); } }

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C6ADC);

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C6E54);

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C71F8);

extern s32 D_801C7E5C_b220 asm("D_801C7E5C");

void func_801C7680(u8 *arg0) {
    *(u16 *)(u8 *)(&D_801C7E5C_b220) = (u16) *(u16 *)(arg0 + 8);
    *(u16 *)((u8 *)(&D_801C7E5C_b220) + 2) = (u16) *(u16 *)(arg0 + 0xA);
    *(u16 *)((u8 *)(&D_801C7E5C_b220) + 4) = (u16) *(u16 *)(arg0 + 0xC);
}

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C76A4);

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h780C;
typedef struct { s16 x, y, z, w; } Sv_h780C;
typedef struct { s32 x, y, z, w; } Vc_h780C;
typedef struct { u8 p[0x84]; Vc_h780C v84; u8 p1[0x10]; Sv_h780C vA4; } Kz_h780C;
typedef struct { Kz_h780C *m; } Ac_h780C;
typedef struct { u8 p[0x12]; s16 h12; } Q_h780C;
extern Ac_h780C *D_801C7FC4_h780C asm("D_801C7FC4");
extern Ac_h780C *func_800309D0_h780C(s32) asm("func_800309D0");
extern Kz_h780C *D_801C7E9C_h780C[] asm("D_801C7E9C");
extern Vc_h780C D_801C7EBC_h780C[] asm("D_801C7EBC");
extern Sv_h780C D_801C7F1C_h780C[] asm("D_801C7F1C");
extern s32 D_801C7E58_h780C asm("D_801C7E58");
extern Q_h780C *D_801C7FD8_h780C asm("D_801C7FD8");
extern s32 D_801C7FD0_h780C asm("D_801C7FD0");
extern s32 D_801C7FCC_h780C asm("D_801C7FCC");
/* Start: put every model at its place on the end screen. */
void func_801C780C(Ev_h780C *e) {
    s32 i = 0;

    while ((D_801C7FC4_h780C = func_800309D0_h780C(i)) != 0) {
        D_801C7E9C_h780C[i] = D_801C7FC4_h780C->m;
        D_801C7E9C_h780C[i]->v84 = D_801C7EBC_h780C[i];
        D_801C7E9C_h780C[i]->vA4 = D_801C7F1C_h780C[i];
        i++;
    }
    D_801C7E58_h780C = 0x182;
    D_801C7FD0_h780C = 0;
    D_801C7FD8_h780C->h12 = 0;
    D_801C7FCC_h780C = e->h[2];
}

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C7910);

INCLUDE_ASM("asm/ov_eff_theend/nonmatchings/theend_801C5E04", func_801C7ADC);

s32 func_80029C94_b221(s32 *) asm("func_80029C94");
s32 func_801C5EF8_b221(s32) asm("func_801C5EF8");
extern s32 D_801C7DF4_b221 asm("D_801C7DF4");
extern s32 D_801C7FD4_b221 asm("D_801C7FD4");
extern u8 *D_801C7FD8_b221 asm("D_801C7FD8");

void func_801C7D64(void) {
    func_801C5EF8_b221(D_801C7FD4_b221);
    *(s16 *)(D_801C7FD8_b221 + 0x12) = 0;
    func_80029C94_b221(&D_801C7DF4_b221);
}
