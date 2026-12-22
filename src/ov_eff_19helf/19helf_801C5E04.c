#include "common.h"

typedef struct { s16 x, y, z, w; } S4_h5E04;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h5E04;
typedef struct { u8 p[0x12]; s16 h12; u8 p0[0x18]; s32 w2C; u8 p1[0x54]; s32 w84, w88, w8C; u8 p2[0x14]; S4_h5E04 vA4; S4_h5E04 vAC; u8 p3[4]; s32 wB8; u8 p4[0x20]; s32 wDC; } Mo_h5E04;
typedef struct { Mo_h5E04 *w0; u16 h4, h6, h8; } Ac_h5E04;
typedef struct { u8 p[4]; u16 h4; } Ev_h5E04;
typedef struct { u16 h0, h2, h4, h6, h8, hA, hC, hE, h10, h12; Ac_h5E04 *w14; } Tk_h5E04;
extern void func_80031AC0_h5E04(Mt_h5E04 *, s32, s32) asm("func_80031AC0");
extern Ac_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern void func_801C6190_h5E04(Tk_h5E04 *) asm("func_801C6190");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_8009635C_h5E04(Mo_h5E04 *, s32, s32) asm("func_8009635C");
extern void func_801C6028_h5E04(Tk_h5E04 *) asm("func_801C6028");
extern void func_801C6310_h5E04(void) asm("func_801C6310");
extern void func_801C633C_h5E04(void) asm("func_801C633C");
extern void func_801C6344_h5E04(void) asm("func_801C6344");
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
s32 func_801C5E04(s32 m, Ev_h5E04 *e) {
    Ev_h5E04 *ev = e;
    s32 r;
    Mt_h5E04 a;
    S4_h5E04 v;
    s32 unused[8];

    switch (m) {
    case 0x100:
        func_80031AC0_h5E04(&a, 4, 0);
        v.x = a.t[0];
        v.y = a.t[1];
        v.z = a.t[2];
        {
        s32 i = 0;
        while (1) {
            Ac_h5E04 *c = func_800309D0_h5E04(i++);
            Tk_h5E04 *t;
            Mo_h5E04 *m;
            if (c == 0) {
                break;
            }
            t = func_8003C630_h5E04(0x18, func_801C6190_h5E04);
            t->h0 = 0;
            t->h2 = ev->h4;
            t->w14 = c;
            m = c->w0;
            t->hC = v.x;
            t->hE = v.y;
            t->h10 = v.z;
            t->h4 = m->w84 >> 12;
            t->h6 = m->w88 >> 12;
            t->h8 = m->w8C >> 12;
            func_8009635C_h5E04(m, 8, 0x20);
            func_801C6190_h5E04(t);
        }
        }
        break;
    case 0x101:
        {
        s32 i = 0;
        while (1) {
            Ac_h5E04 *c = func_800309D0_h5E04(i++);
            Tk_h5E04 *t;
            Mo_h5E04 *m;
            if (c == 0) {
                break;
            }
            t = func_8003C630_h5E04(0x18, func_801C6028_h5E04);
            t->h0 = 0;
            t->h2 = ev->h4;
            t->w14 = c;
            m = c->w0;
            t->hC = c->h4;
            t->hE = c->h6;
            t->h10 = c->h8;
            t->h4 = m->w84 >> 12;
            t->h6 = m->w88 >> 12;
            t->h8 = m->w8C >> 12;
            func_801C6028_h5E04(t);
        }
        }
        break;
    case 0:
        func_801C6310_h5E04();
        break;
    case 1:
        func_801C633C_h5E04();
        break;
    case 2:
        func_801C6344_h5E04();
        r = func_8002CEB4_h5E04(2, e);
        break;
    default:
        r = func_8002CEB4_h5E04(m, e);
        break;
    }
    return r;
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x46]; u16 h76; u8 p6[6]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; u8 p5[0x96]; u16 h146; } Kz_h6028;
typedef struct { Kz_h6028 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h6028;
typedef struct { s16 x, y, z, w; } Sv_h6028;
typedef struct { s16 h0, h2; Sv_h6028 a, b; Ac_h6028 *w14; } Tk_h6028;
extern s16 D_1F800010_h6028 asm("D_1F800010");
extern void func_80033F20_h6028(Tk_h6028 *) asm("func_80033F20");
void func_801C6028(Tk_h6028 *t) {
    Sv_h6028 r;
    Kz_h6028 *k = t->w14->m;
    s32 s;
    Sv_h6028 *a = &t->a;
    Sv_h6028 *b = &t->b;

    s = (t->h0 << 12) / t->h2;
    r.x = a->x + (b->x - a->x) * t->h0 / t->h2;
    r.y = a->y + (b->y - a->y) * t->h0 / t->h2;
    r.z = a->z + (b->z - a->z) * t->h0 / t->h2;
    t->h0 += D_1F800010_h6028;
    if (t->h2 < t->h0) {
        r.x = t->b.x;
        r.y = t->b.y;
        r.z = t->b.z;
        s = 0x1000;
        func_80033F20_h6028(t);
    }
    k->hAC = s;
    k->x84 = r.x << 12;
    k->y84 = r.y << 12;
    k->z84 = r.z << 12;
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x46]; u16 h76; u8 p6[6]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; u8 p5[0x96]; u16 h146; } Kz_h6190;
typedef struct { Kz_h6190 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h6190;
typedef struct { s16 x, y, z, w; } Sv_h6190;
typedef struct { s16 h0, h2; Sv_h6190 a, b; Ac_h6190 *w14; } Tk_h6190;
extern s16 D_1F800010_h6190 asm("D_1F800010");
extern void func_80033F20_h6190(Tk_h6190 *) asm("func_80033F20");
void func_801C6190(Tk_h6190 *t) {
    Sv_h6190 r;
    Kz_h6190 *k = t->w14->m;
    Sv_h6190 *a = &t->a;
    Sv_h6190 *b = &t->b;
    s32 s;

    r.x = a->x + (b->x - a->x) * t->h0 / t->h2;
    r.y = a->y + (b->y - a->y) * t->h0 / t->h2;
    r.z = a->z + (b->z - a->z) * t->h0 / t->h2;
    s = 0x1000 - (t->h0 << 12) / t->h2;
    t->h0 += D_1F800010_h6190;
    if (t->h2 < t->h0) {
        r.x = t->b.x;
        r.y = t->b.y;
        r.z = t->b.z;
        s = 0;
        func_80033F20_h6190(t);
    }
    k->hAC = s;
    k->x84 = r.x << 12;
    k->y84 = r.y << 12;
    k->z84 = r.z << 12;
}

s32 func_80029C68_b76(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b76() asm("func_8002E5B8");
extern s32 D_801C637C_b76 asm("D_801C637C");

void func_801C6310(void) {
    func_80029C68_b76(&D_801C637C_b76);
    func_8002E5B8_b76();
}

void func_801C633C(void) {
}

s32 func_80029C94_b77(s32 *) asm("func_80029C94");
extern s32 D_801C637C_b77 asm("D_801C637C");

void func_801C6344(void) {
    func_80029C94_b77(&D_801C637C_b77);
}
