#include "common.h"

typedef struct { u8 p[4]; u16 h4; u8 p1[2]; s16 h8, hA, hC, hE, h10, h12; } Ms_h5E04;
typedef struct { u8 p[0x84]; s32 w84, w88, w8C; u8 p1[0x14]; s16 hA4, hA6, hA8; u8 p2[2]; s16 hAC; } Mo_h5E04;
typedef struct { Mo_h5E04 *w0; } Ob_h5E04;
typedef struct { s16 h0, h2; s32 w4, w8, wC, w10; s16 h14, h16, h18, h1A, h1C, h1E, h20, h22, h24, h26; Ob_h5E04 *w28; s16 h2C; } Tk_h5E04;
typedef struct { u8 p[0x1A]; s16 h1A; } Gs_h5E04;
extern Gs_h5E04 *D_8006AEE8_h5E04 asm("D_8006AEE8");
extern Ob_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C646C_h5E04(Tk_h5E04 *) asm("func_801C646C");
extern void func_801C60DC_h5E04(Tk_h5E04 *) asm("func_801C60DC");
extern void func_8002C9C0_h5E04(void *) asm("func_8002C9C0");
extern s32 func_80025044_h5E04(s32) asm("func_80025044");
extern s32 func_80025114_h5E04(s32) asm("func_80025114");
extern void func_8009635C_h5E04(Mo_h5E04 *, s32, s32) asm("func_8009635C");
extern void func_801C60A8_h5E04(void) asm("func_801C60A8");
extern void func_801C60D4_h5E04(void) asm("func_801C60D4");
extern void func_801C660C_h5E04(void) asm("func_801C660C");
extern s32 func_8002CEB4_h5E04(s32, Ms_h5E04 *) asm("func_8002CEB4");
s32 func_801C5E04(s32 msg, Ms_h5E04 *a) {
    Ms_h5E04 *m = a;
    s32 res;
    Ob_h5E04 *o;
    Mo_h5E04 *q;
    Tk_h5E04 *t, *t2;
    s32 i, j, ang;
    Ob_h5E04 *o2;
    Mo_h5E04 *q2;

    switch (msg) {
    case 0x100:
        i = 0;
        while (func_800309D0_h5E04(i++) != 0) {
        }
        o = func_800309D0_h5E04(D_8006AEE8_h5E04->h1A);
        if (o != 0) {
            t = func_8003C630_h5E04(0x30, func_801C646C_h5E04);
            ang = 0x1000 / i;
            t->h0 = 0;
            t->h2 = m->h4;
            t->w28 = o;
            q = o->w0;
            t->w4 = m->h8 << 4;
            t->w8 = m->hA << 6;
            t->w10 = func_80025044_h5E04(ang * D_8006AEE8_h5E04->h1A) << 4;
            t->wC = func_80025114_h5E04(ang * D_8006AEE8_h5E04->h1A) << 4;
            t->h14 = m->hE;
            t->h16 = m->h10;
            t->h18 = m->h12;
            t->h24 = m->hC;
            q->w8C = 0;
            q->w88 = 0;
            q->w84 = 0;
            func_8009635C_h5E04(q, 8, 0x20);
            t->h2C = 0;
            func_801C646C_h5E04(t);
        }
        break;
    case 0x101:
        func_8002C9C0_h5E04(func_801C646C_h5E04);
        j = 0;
        while ((o2 = func_800309D0_h5E04(j++)) != 0) {
            t2 = func_8003C630_h5E04(0x30, func_801C60DC_h5E04);
            t2->h0 = 0;
            t2->h2 = m->h4;
            t2->w28 = o2;
            q2 = o2->w0;
            t2->h1C = q2->w84 >> 12;
            t2->h1E = q2->w88 >> 12;
            t2->h20 = q2->w8C >> 12;
            t2->h14 = q2->hA4;
            t2->h16 = q2->hA6;
            t2->h18 = q2->hA8;
            t2->h26 = q2->hAC;
            func_801C60DC_h5E04(t2);
        }
        break;
    case 0:
        func_801C60A8_h5E04();
        break;
    case 1:
        func_801C60D4_h5E04();
        break;
    case 2:
        func_801C660C_h5E04();
        res = func_8002CEB4_h5E04(2, a);
        break;
    default:
        res = func_8002CEB4_h5E04(msg, a);
        break;
    }
    return res;
}

s32 func_80029C68_b157(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b157() asm("func_8002E5B8");
extern s32 D_801C6694_b157 asm("D_801C6694");

void func_801C60A8(void) {
    func_80029C68_b157(&D_801C6694_b157);
    func_8002E5B8_b157();
}

void func_801C60D4(void) {
}

typedef struct { s16 x, y, z, w; } S4_h60DC;
typedef struct { s32 x, y, z, w; } V4_h60DC;
typedef struct { u8 p[0x2A]; s16 h2A; u8 p1[0x58]; V4_h60DC t84; u8 p2[0x10]; S4_h60DC sA4; s16 hAC, hAE, hB0; } Mo_h60DC;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h60DC;
typedef struct { Mo_h60DC *w0; S4_h60DC s4; } Pr_h60DC;
typedef struct { s16 h0, h2; u8 p[0x10]; S4_h60DC s14; u8 p1[0xA]; s16 h26; Pr_h60DC *w28; } Ob_h60DC;
extern void func_801C60DC_h60DC(Ob_h60DC *) asm("func_801C60DC");
extern s16 D_1F800010_h60DC asm("D_1F800010");
extern void func_80031AC0_h60DC(Mt_h60DC *, s32, s32) asm("func_80031AC0");
extern s32 func_80027684_h60DC(s32, s32) asm("func_80027684");
extern void func_80033F20_h60DC(Ob_h60DC *) asm("func_80033F20");
void func_801C60DC_h60DC(Ob_h60DC *o) {
    S4_h60DC r, t, u;
    Mt_h60DC m4, m3;
    S4_h60DC p, q;
    Pr_h60DC *k;
    Mo_h60DC *m;
    s16 s;
    S4_h60DC *a, *b;

    if (D_1F800010_h60DC != 0) {
        k = o->w28;
        m = k->w0;
        func_80031AC0_h60DC(&m3, 3, 0);
        func_80031AC0_h60DC(&m4, 4, 0);
        p.x = m3.t[0];
        p.y = m3.t[1];
        p.z = m3.t[2];
        q.x = m4.t[0];
        q.y = m4.t[1];
        q.z = m4.t[2];
        u.y = -func_80027684_h60DC(p.z - (m->t84.z >> 12), p.x - (m->t84.x >> 12)) - 0x400;
        u.x = 0;
        u.z = 0;
        if (o->h2 != 0) {
            {
                b = &u;
                a = &o->s14;
                r.x = a->x + (b->x - a->x) * o->h0 / o->h2;
                r.y = a->y + (b->y - a->y) * o->h0 / o->h2;
                r.z = a->z + (b->z - a->z) * o->h0 / o->h2;
            }
            r.x = m->t84.x >> 12;
            r.y = m->t84.y >> 12;
            r.z = m->t84.z >> 12;
            {
                b = &k->s4;
                a = &r;
                t.x = a->x + (b->x - a->x) * o->h0 / o->h2;
                t.y = a->y + (b->y - a->y) * o->h0 / o->h2;
                t.z = a->z + (b->z - a->z) * o->h0 / o->h2;
            }
            s = o->h26 + (0x1000 - o->h26) * o->h0 / o->h2;
        }
        o->h0 += D_1F800010_h60DC;
        if (o->h2 < o->h0) {
            s = 0x1000;
            r = u;
            t = k->s4;
            func_80033F20_h60DC(o);
        }
        m->t84.x = t.x << 12;
        m->t84.y = t.y << 12;
        m->t84.z = t.z << 12;
        m->sA4.x = r.x;
        m->sA4.y = r.y;
        m->sA4.z = r.z;
        m->hAC = m->hAE = m->hB0 = s;
    }
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_h646C;
typedef struct { Kz_h646C *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h646C;
typedef struct { s16 h0, h2; s32 w4, w8, wC, w10; s16 h14, h16, h18, h1A; s32 w1C, w20; s16 h24, h26; Ac_h646C *w28; s16 h2C; } Tk_h646C;
extern s16 D_1F800010_h646C asm("D_1F800010");
extern void func_80096888_h646C(Kz_h646C *) asm("func_80096888");
extern void func_80094140_h646C(Kz_h646C *) asm("func_80094140");
extern void func_80094318_h646C(Kz_h646C *) asm("func_80094318");
extern void func_800961A4_h646C(Kz_h646C *, s32) asm("func_800961A4");
extern void func_80033F20_h646C(Tk_h646C *) asm("func_80033F20");
void func_801C646C(Tk_h646C *t) {
    Kz_h646C *k;
    s32 s, i;

    if (D_1F800010_h646C != 0) {
        k = t->w28->m;
        if (t->h2C != 0) {
            func_80096888_h646C(k);
            func_80094140_h646C(k);
            func_80094318_h646C(k);
            func_800961A4_h646C(k, 1);
        }
        t->h2C++;
        if (t->h2 != 0) {
            s = (t->h24 - 0x400) * t->h0 / t->h2 + 0x400;
        }
        t->h0 += D_1F800010_h646C;
        if (t->h2 < t->h0) {
            s = 0x1000;
            func_80033F20_h646C(t);
        }
        k->hAC = k->hAE = k->hB0 = s;
        for (i = 0; i != D_1F800010_h646C; i++) {
            k->y84 -= t->w8;
            t->w8 += t->w4;
            k->x84 += t->wC;
            k->z84 += t->w10;
            k->hA4 += t->h14;
            k->hA6 += t->h16;
            k->hA8 += t->h18;
        }
    }
}

s32 func_80029C94_b158(s32 *) asm("func_80029C94");
extern s32 D_801C6694_b158 asm("D_801C6694");

void func_801C660C(void) {
    func_80029C94_b158(&D_801C6694_b158);
}
