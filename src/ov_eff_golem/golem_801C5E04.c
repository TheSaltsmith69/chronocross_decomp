#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h5E04;
typedef struct { Kz_h5E04 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h5E04;
typedef struct { u16 h0, h2, h4, h6; void *w8; } Tk_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C5FA8_h5E04() asm("func_801C5FA8");
extern void func_801C5FD4_h5E04() asm("func_801C5FD4");
extern void func_801C6144_h5E04() asm("func_801C6144");
extern Ac_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern void func_8009635C_h5E04(Kz_h5E04 *, s32, s32) asm("func_8009635C");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C6090_h5E04() asm("func_801C6090");
extern void func_801C5FDC_h5E04() asm("func_801C5FDC");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    Ev_h5E04 *e = a;

    switch (mode) {
    case 0x100: {
        Ac_h5E04 *ac;
        Tk_h5E04 *t;
        s32 i = 0;
        Kz_h5E04 *k;

        while ((ac = func_800309D0_h5E04(i++)) != 0) {
            t = func_8003C630_h5E04(0xC, func_801C6090_h5E04);
            t->h0 = 0;
            t->h2 = e->u[2];
            t->w8 = ac;
            t->h4 = 0x1000;
            t->h6 = 0x200;
            k = ac->m; k->h7E &= 0xFDFF;
            func_8009635C_h5E04(k, 8, 0x20);
            func_801C6090_h5E04(t);
        }
        break;
    }
    case 0x101: {
        Ac_h5E04 *ac;
        Tk_h5E04 *t;
        s32 i = 0;

        while ((ac = func_800309D0_h5E04(i++)) != 0) {
            t = func_8003C630_h5E04(0xC, func_801C6090_h5E04);
            t->h0 = 0;
            t->h2 = e->u[2];
            t->w8 = ac;
            t->h4 = 0x200;
            t->h6 = 0x1000;
            ac->m->h7E |= 0x200;
            func_801C5FDC_h5E04(t);
        }
        break;
    }
    case 0:
        func_801C5FA8_h5E04();
        break;
    case 1:
        func_801C5FD4_h5E04();
        break;
    case 2:
        func_801C6144_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

s32 func_80029C68_b130(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b130() asm("func_8002E5B8");
extern s32 D_801C6184_b130 asm("D_801C6184");

void func_801C5FA8(void) {
    func_80029C68_b130(&D_801C6184_b130);
    func_8002E5B8_b130();
}

void func_801C5FD4(void) {
}

typedef struct { u8 pad[0xAE]; s16 xAE; } T6090_h5FDC;
typedef struct { s16 x0, x2, x4, x6; T6090_h5FDC **x8; } S6090_h5FDC;
extern s16 D_1F800010_h5FDC asm("D_1F800010");
extern void func_80033F20_h5FDC() asm("func_80033F20");
void func_801C5FDC(S6090_h5FDC *a0) {
    s16 dt = D_1F800010_h5FDC;
    T6090_h5FDC *q;
    s16 s;
    if (dt != 0) {
        q = *a0->x8;
        if (a0->x2 != 0) {
            s = a0->x4 + (a0->x6 - a0->x4) * a0->x0 / a0->x2;
        }
        a0->x0 += dt;
        if (a0->x2 < a0->x0) {
            s = a0->x6;
            func_80033F20_h5FDC(a0);
        }
        q->xAE = s;
    }
}

typedef struct { u8 pad[0xAE]; s16 xAE; } T6090_h6090;
typedef struct { s16 x0, x2, x4, x6; T6090_h6090 **x8; } S6090_h6090;
extern s16 D_1F800010_h6090 asm("D_1F800010");
extern void func_80033F20_h6090() asm("func_80033F20");
void func_801C6090(S6090_h6090 *a0) {
    s16 dt = D_1F800010_h6090;
    T6090_h6090 *q;
    s16 s;
    if (dt != 0) {
        q = *a0->x8;
        if (a0->x2 != 0) {
            s = a0->x4 + (a0->x6 - a0->x4) * a0->x0 / a0->x2;
        }
        a0->x0 += dt;
        if (a0->x2 < a0->x0) {
            s = a0->x6;
            func_80033F20_h6090(a0);
        }
        q->xAE = s;
    }
}

s32 func_80029C94_b131(s32 *) asm("func_80029C94");
extern s32 D_801C6184_b131 asm("D_801C6184");

void func_801C6144(void) {
    func_80029C94_b131(&D_801C6184_b131);
}
