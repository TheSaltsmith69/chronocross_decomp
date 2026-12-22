#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h5E04;
typedef struct { Kz_h5E04 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h5E04;
typedef struct { u16 h0, h2; void *w4; u16 h8; } Tk_h5E04;
typedef struct { u8 p[0x1A]; s16 h1A, h1C; } Gl_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C61CC_h5E04() asm("func_801C61CC");
extern void func_801C61F8_h5E04() asm("func_801C61F8");
extern void func_801C6200_h5E04() asm("func_801C6200");
extern Gl_h5E04 *D_8006AEE8_h5E04 asm("D_8006AEE8");
extern Ac_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern Ac_h5E04 *func_8003099C_h5E04(s32) asm("func_8003099C");
extern void func_8009635C_h5E04(Kz_h5E04 *, s32, s32) asm("func_8009635C");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C5F8C_h5E04() asm("func_801C5F8C");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    Ac_h5E04 *ac;
    Kz_h5E04 *k, *m;
    Tk_h5E04 *t;

    switch (mode) {
    case 0x101:
        ac = func_8003099C_h5E04(0);
        k = ac->m;
        ac = func_800309D0_h5E04(D_8006AEE8_h5E04->h1A);
        if (ac != 0) {
            m = ac->m;
            t = func_8003C630_h5E04(0xC, func_801C5F8C_h5E04);
            t->h0 = 0;
            t->h2 = a->u[2];
            t->w4 = ac;
            t->h8 = a->u[4];
            m->x84 = k->x84;
            m->y84 = k->y84;
            m->z84 = k->z84;
            m->hA4 = k->hA4;
            m->hA6 = k->hA6;
            m->hA8 = k->hA8;
        }
        break;
    case 0x100:
        {
        Ac_h5E04 *b = func_8003099C_h5E04(a->h[5]);

        if (b != 0) {
            func_8009635C_h5E04(b->m, a->h[4], 0x20);
        }
        }
        break;
    case 0:
        func_801C61CC_h5E04();
        break;
    case 1:
        func_801C61F8_h5E04();
        break;
    case 2:
        func_801C6200_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_opthedo/nonmatchings/opthedo_801C5E04", func_801C5F8C);

s32 func_80029C68_b189(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b189() asm("func_8002E5B8");
extern s32 D_801C631C_b189 asm("D_801C631C");

void func_801C61CC(void) {
    func_80029C68_b189(&D_801C631C_b189);
    func_8002E5B8_b189();
}

void func_801C61F8(void) {
}

typedef struct { s16 x, y, z, w; } H6200_h6200;
typedef struct { s32 m[8]; } M6200_h6200;
typedef struct { u8 pad[0x84]; s32 x, y, z; u8 pad2[0x16]; s16 xA6; } S6200_h6200;
typedef struct { S6200_h6200 *x0; s16 x4, x6, x8; } P6200_h6200;
extern P6200_h6200 *func_800309D0_h6200() asm("func_800309D0");
extern u8 D_801C631C_h6200[] asm("D_801C631C");
extern void func_80029C94_h6200() asm("func_80029C94");
extern void func_80031AC0_h6200() asm("func_80031AC0");
void func_801C6200(void) {
    M6200_h6200 b, a;
    H6200_h6200 v, w;
    P6200_h6200 *p;
    S6200_h6200 *q;
    s32 i;
    func_80029C94_h6200(D_801C631C_h6200);
    func_80031AC0_h6200(&a, 3, 0);
    func_80031AC0_h6200(&b, 4, 0);
    v.x = 0;
    v.y = 0;
    v.z = 0;
    w.x = b.m[5];
    w.y = b.m[6];
    w.z = b.m[7];
    i = 0;
    while ((p = func_800309D0_h6200(i++)) != 0) {
        q = p->x0;
        q->xA6 = 0xC00;
        q->x = p->x4 << 12;
        q->y = p->x6 << 12;
        q->z = p->x8 << 12;
    }
}
