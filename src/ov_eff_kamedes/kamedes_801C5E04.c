#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h5E04;
typedef struct { Kz_h5E04 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h5E04;
typedef struct { u16 h0, h2; void *w4; } Tk_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C5EFC_h5E04() asm("func_801C5EFC");
extern void func_801C5F3C_h5E04() asm("func_801C5F3C");
extern void func_801C6268_h5E04() asm("func_801C6268");
extern Ac_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C60CC_h5E04() asm("func_801C60CC");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    Ac_h5E04 *ac;
    Tk_h5E04 *t;

    switch (mode) {
    case 0x100:
        ac = func_800309D0_h5E04(0);
        t = func_8003C630_h5E04(8, func_801C60CC_h5E04);
        t->h0 = 0;
        t->h2 = a->u[2];
        t->w4 = ac;
        break;
    case 0x59:
        func_800309D0_h5E04(0)->m->h22 = 0;
        ret = func_8002CEB4_h5E04(0x59, a);
        break;
    case 0:
        func_801C5EFC_h5E04();
        break;
    case 1:
        func_801C5F3C_h5E04();
        break;
    case 2:
        func_801C6268_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

s32 func_80029C68_b148(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b148() asm("func_8002E5B8");
u8 **func_800309D0_b148(s32) asm("func_800309D0");
extern s32 D_801C62B4_b148 asm("D_801C62B4");

void func_801C5EFC(void) {
    func_80029C68_b148(&D_801C62B4_b148);
    func_8002E5B8_b148();
    *(s16 *)((u8 *)(*func_800309D0_b148(0)) + 0x146) = 8;
}

void func_801C5F3C(void) {
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_h5F44;
typedef struct { Kz_h5F44 *m; s16 h4, h6, h8, hA, hC, hE; s16 h10, h12; u32 w14; u16 h18; u8 b1A, b1B; } Ac_h5F44;
typedef struct { s16 h0, h2; Ac_h5F44 *w4; } Tk_h5F44;
extern u16 D_1F800010_h5F44 asm("D_1F800010");
extern void func_8003B134_h5F44(Tk_h5F44 *, void *) asm("func_8003B134");
extern void func_80033F20_h5F44(Tk_h5F44 *) asm("func_80033F20");
extern void func_80096888_h5F44(Kz_h5F44 *) asm("func_80096888");
extern void func_80094140_h5F44(Kz_h5F44 *) asm("func_80094140");
extern void func_80094318_h5F44(Kz_h5F44 *) asm("func_80094318");
extern void func_80096190_h5F44(Kz_h5F44 *, s32) asm("func_80096190");
extern void func_800961E4_h5F44(Kz_h5F44 *, s32, s32, s32, s32) asm("func_800961E4");
extern s32 D_8007EE0C_h5F44 asm("D_8007EE0C");
extern void func_80094118_h5F44(Kz_h5F44 *, s32) asm("func_80094118");
extern void func_800961A4_h5F44(Kz_h5F44 *, s32) asm("func_800961A4");
void func_801C5F44(Tk_h5F44 *t) {
    Kz_h5F44 *k = t->w4->m;
    u16 sv, c, n;

    t->h0 += D_1F800010_h5F44;
    if (t->h2 < t->h0) {
        func_8003B134_h5F44(t, func_801C5F44);
        func_80033F20_h5F44(t);
        k->y84 = 0;
    } else {
        sv = k->h76;
        k->y84 -= 0x4000;
        func_80096888_h5F44(k);
        func_80094140_h5F44(k);
        func_80094318_h5F44(k);
        k->h7E &= ~1;
        func_80096190_h5F44(k, 2);
        n = k->h74;
        func_800961E4_h5F44(k, 1, 1, (n & 0xF) << 6, (n << 4) & 0x100);
        func_80094118_h5F44(k, D_8007EE0C_h5F44);
        c = 0x3D40;
        if (!((t->w4->w14 >> 10) & 1)) {
            c = 0x3CC0;
        }
        k->h7A = c;
        k->h76 = c;
        func_80096190_h5F44(k, 2);
        n = k->h74;
        func_800961E4_h5F44(k, 1, 2, (n & 0xF) << 6, (n << 4) & 0x100);
        func_80094118_h5F44(k, D_8007EE0C_h5F44);
        func_800961A4_h5F44(k, 2);
        k->h76 = sv;
        k->h7E |= 1;
    }
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_h60CC;
typedef struct { Kz_h60CC *m; s16 h4, h6, h8, hA, hC, hE; s16 h10, h12; u32 w14; u16 h18; u8 b1A, b1B; } Ac_h60CC;
typedef struct { s16 h0, h2; Ac_h60CC *w4; } Tk_h60CC;
extern void func_801C5F44_h60CC() asm("func_801C5F44");
extern u16 D_1F800010_h60CC asm("D_1F800010");
extern void func_8003B134_h60CC(Tk_h60CC *, void *) asm("func_8003B134");
extern void func_80033F20_h60CC(Tk_h60CC *) asm("func_80033F20");
extern void func_80096888_h60CC(Kz_h60CC *) asm("func_80096888");
extern void func_80094140_h60CC(Kz_h60CC *) asm("func_80094140");
extern void func_80094318_h60CC(Kz_h60CC *) asm("func_80094318");
extern void func_80096190_h60CC(Kz_h60CC *, s32) asm("func_80096190");
extern void func_800961E4_h60CC(Kz_h60CC *, s32, s32, s32, s32) asm("func_800961E4");
extern s32 D_8007EE0C_h60CC asm("D_8007EE0C");
extern void func_80094118_h60CC(Kz_h60CC *, s32) asm("func_80094118");
extern void func_800961A4_h60CC(Kz_h60CC *, s32) asm("func_800961A4");
void func_801C60CC(Tk_h60CC *t) {
    Kz_h60CC *k = t->w4->m;
    s32 q;
    u16 sv, c, n;

    t->h0 += D_1F800010_h60CC;
    if (t->h2 < t->h0) {
        func_8003B134_h60CC(t, func_801C5F44_h60CC);
        func_80033F20_h60CC(t);
    } else {
        sv = k->h76;
        q = t->h0 * 128 / t->h2;
        q = -q;
        q += 0x80;
        k->b2C = q;
        k->b2D = q;
        k->b2E = q;
        func_80096888_h60CC(k);
        func_80094140_h60CC(k);
        func_80094318_h60CC(k);
        k->h7E &= ~1;
        func_80096190_h60CC(k, 2);
        n = k->h74;
        func_800961E4_h60CC(k, 1, 1, (n & 0xF) << 6, (n << 4) & 0x100);
        func_80094118_h60CC(k, D_8007EE0C_h60CC);
        c = 0x3D40;
        if (!((t->w4->w14 >> 10) & 1)) {
            c = 0x3CC0;
        }
        k->h7A = c;
        k->h76 = c;
        func_80096190_h60CC(k, 2);
        n = k->h74;
        func_800961E4_h60CC(k, 1, 2, (n & 0xF) << 6, (n << 4) & 0x100);
        func_80094118_h60CC(k, D_8007EE0C_h60CC);
        func_800961A4_h60CC(k, 2);
        k->h76 = sv;
        k->h7E |= 1;
    }
}

s32 func_80029C94_b149(s32 *, s32) asm("func_80029C94");
u8 *func_800309D0_b149(s32) asm("func_800309D0");
extern s32 D_801C62B4_b149 asm("D_801C62B4");

void func_801C6268(void) {
    u8 *temp_v0;

    temp_v0 = func_800309D0_b149(0);
    *(s32 *)(temp_v0 + 0x14) = (s32) (*(s32 *)(temp_v0 + 0x14) & ~2);
    func_80029C94_b149(&D_801C62B4_b149, -3);
}
