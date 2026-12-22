#include "common.h"

INCLUDE_ASM("asm/ov_eff_kuzira3/nonmatchings/kuzira3_801C5E04", func_801C5E04);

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
