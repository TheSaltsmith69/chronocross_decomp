#include "common.h"

typedef struct { u8 p[4]; u16 h4; u8 p1[2]; s16 h8, hA, hC, hE, h10, h12, h14, h16, h18; } Ms_h5E04;
typedef struct { u8 p[0x84]; s32 w84, w88, w8C; u8 p1[0x14]; s16 hA4, hA6, hA8; } Mo_h5E04;
typedef struct { Mo_h5E04 *w0; } Ob_h5E04;
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE; s32 w10, w14, w18; s16 h1C, h1E, h20, h22, h24, h26, h28, h2A; Ob_h5E04 *w2C; } Tk_h5E04;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } Mx_h5E04;
typedef struct { s16 x, y, z, w; } Sv_h5E04;
extern Ob_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C6460_h5E04(Tk_h5E04 *) asm("func_801C6460");
extern void func_801C6118_h5E04(Tk_h5E04 *) asm("func_801C6118");
extern void func_80031AC0_h5E04(Mx_h5E04 *, s32, s32) asm("func_80031AC0");
extern s32 func_80027684_h5E04(s32, s32) asm("func_80027684");
extern s32 SquareRoot0_h5E04(s32) asm("SquareRoot0");
extern void func_8009635C_h5E04(Mo_h5E04 *, s32, s32) asm("func_8009635C");
extern void func_801C60E4_h5E04(void) asm("func_801C60E4");
extern void func_801C6110_h5E04(void) asm("func_801C6110");
extern void func_801C65E0_h5E04(void) asm("func_801C65E0");
extern s32 func_8002CEB4_h5E04(s32, Ms_h5E04 *) asm("func_8002CEB4");
#define SQ_h5E04(x) x * x
s32 func_801C5E04(s32 msg, Ms_h5E04 *a) {
    Ms_h5E04 *m = a;
    s32 res;
    Mx_h5E04 e;
    Sv_h5E04 p;
    Ob_h5E04 *o, *o2;
    Mo_h5E04 *q, *q2;
    Tk_h5E04 *t, *t2;
    s32 i, j;

    switch (msg) {
    case 0x100:
        func_80031AC0_h5E04(&e, 4, 0);
        p.x = e.t[0];
        p.y = e.t[1];
        p.z = e.t[2];
        i = 0;
        while ((o = func_800309D0_h5E04(i++)) != 0) {
            t = func_8003C630_h5E04(0x30, func_801C6460_h5E04);
            t->h0 = 0;
            t->h2 = m->h4;
            t->h4 = 0x1000;
            t->w2C = o;
            t->h6 = 0x200;
            q = o->w0;
            t->h1C = p.x;
            t->h1E = p.y;
            t->h20 = p.z;
            t->h8 = -func_80027684_h5E04(p.z - (q->w8C >> 12), p.x - (q->w84 >> 12));
            t->w18 = SquareRoot0_h5E04(SQ_h5E04(p.z - (q->w8C >> 12)) + SQ_h5E04(p.x - (q->w84 >> 12)));
            t->hA = m->h8;
            t->hC = m->hA;
            t->w10 = m->hC;
            t->w14 = m->hE;
            t->h24 = m->h10;
            t->h26 = m->h12;
            t->h28 = m->h14;
            func_8009635C_h5E04(q, 8, 0x20);
            func_801C6460_h5E04(t);
        }
        break;
    case 0x101:
        j = 0;
        while ((o2 = func_800309D0_h5E04(j++)) != 0) {
            t2 = func_8003C630_h5E04(0x30, func_801C6118_h5E04);
            t2->h0 = 0;
            t2->h2 = m->h4;
            t2->h4 = 0x200;
            t2->w2C = o2;
            t2->h6 = 0x1000;
            q2 = o2->w0;
            t2->h1C = q2->w84 >> 12;
            t2->h1E = q2->w88 >> 12;
            t2->h20 = q2->w8C >> 12;
            t2->h24 = q2->hA4;
            t2->h26 = q2->hA6;
            t2->h28 = q2->hA8;
            func_801C6118_h5E04(t2);
        }
        break;
    case 0:
        func_801C60E4_h5E04();
        break;
    case 1:
        func_801C6110_h5E04();
        break;
    case 2:
        func_801C65E0_h5E04();
        res = func_8002CEB4_h5E04(2, a);
        break;
    default:
        res = func_8002CEB4_h5E04(msg, a);
        break;
    }
    return res;
}

s32 func_80029C68_b170(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b170() asm("func_8002E5B8");
extern s32 D_801C6674_b170 asm("D_801C6674");

void func_801C60E4(void) {
    func_80029C68_b170(&D_801C6674_b170);
    func_8002E5B8_b170();
}

void func_801C6110(void) {
}

typedef struct { s16 vx, vy, vz, pad; } SV_h6118;
typedef struct { s32 vx, vy, vz, pad; } VV_h6118;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h6118;
typedef struct { u8 r, g, b, cd; } Co_h6118;
typedef struct { u32 addr : 24; u32 len : 8; } Tag_h6118;
typedef struct { u8 pad[0x84]; s32 x, y, z; u8 pad2[0xA4 - 0x90]; s16 rx, ry, rz; } Obj_h6118;
typedef struct { Obj_h6118 *obj; SV_h6118 dst; } Lk_h6118;
typedef struct { s16 t, dur; u8 pad[0x20]; SV_h6118 rot; Lk_h6118 *lk; } Wk_h6118;
extern s16 D_1F800010_h6118 asm("D_1F800010");
s32 func_80027684_h6118(s32, s32) asm("func_80027684");
void func_80031AC0_h6118() asm("func_80031AC0");
void func_80033F20_h6118() asm("func_80033F20");
void func_801C6118(Wk_h6118 *wk) {
    SV_h6118 cur, pos, rot;
    Mx_h6118 m1, m0;
    SV_h6118 a, b;
    Obj_h6118 *obj;
    Lk_h6118 *lk;
    SV_h6118 *q, *r;

    if (D_1F800010_h6118 != 0) {
        lk = wk->lk;
        obj = lk->obj;
        func_80031AC0_h6118(&m0, 3, 0);
        func_80031AC0_h6118(&m1, 4, 0);
        a.vx = m0.t[0];
        a.vy = m0.t[1];
        a.vz = m0.t[2];
        b.vx = m1.t[0];
        b.vy = m1.t[1];
        b.vz = m1.t[2];
        rot.vy = -func_80027684_h6118(a.vz - (obj->z >> 12), a.vx - (obj->x >> 12)) - 0x400;
        rot.vx = 0;
        rot.vz = 0;
        if (wk->dur != 0) {
        q = &wk->rot;
        r = &rot;
        cur.vx = q->vx + (r->vx - q->vx) * wk->t / wk->dur;
        cur.vy = q->vy + (r->vy - q->vy) * wk->t / wk->dur;
        cur.vz = q->vz + (r->vz - q->vz) * wk->t / wk->dur;
        cur.vx = obj->x >> 12;
        cur.vy = obj->y >> 12;
        cur.vz = obj->z >> 12;
        q = &cur;
        r = &lk->dst;
        pos.vx = q->vx + (r->vx - q->vx) * wk->t / wk->dur;
        pos.vy = q->vy + (r->vy - q->vy) * wk->t / wk->dur;
        pos.vz = q->vz + (r->vz - q->vz) * wk->t / wk->dur;
        }
        wk->t += D_1F800010_h6118;
        if (wk->t > wk->dur) {
            cur = rot;
            pos = lk->dst;
            func_80033F20_h6118(wk);
        }
        obj->x = pos.vx << 12;
        obj->y = pos.vy << 12;
        obj->z = pos.vz << 12;
        obj->rx = cur.vx;
        obj->ry = cur.vy;
        obj->rz = cur.vz;
    }
}

typedef struct { u8 pad[0x84]; s32 x84, x88, x8C; u8 pad2[0x14]; u16 xA4, xA6, xA8; } Obj_h6460;
typedef struct { s16 x0, x2, x4, x6, x8, xA, xC, xE; s32 x10, x14, x18; s16 x1C, x1E, x20, x22; u16 x24, x26, x28, x2A; Obj_h6460 **x2C; } Tmr_h6460;
extern s16 D_1F800010_h6460 asm("D_1F800010");
extern void func_80033F20_h6460(Tmr_h6460 *) asm("func_80033F20");
extern s32 func_80025114_h6460(s32) asm("func_80025114");
extern s32 func_80025044_h6460(s32) asm("func_80025044");
void func_801C6460(Tmr_h6460 *a0) {
    Obj_h6460 *o;
    s32 i;

    if (D_1F800010_h6460 != 0) {
        o = *a0->x2C;
        a0->x0 += D_1F800010_h6460;
        if (a0->x2 < a0->x0) {
            func_80033F20_h6460(a0);
        }
        for (i = 0; i != D_1F800010_h6460; i++) {
            a0->x8 += a0->xA >> 4;
            a0->xA += a0->xC;
            o->x88 -= a0->x14;
            a0->x14 += a0->x10;
            o->xA4 += a0->x24;
            o->xA6 += a0->x26;
            o->xA8 += a0->x28;
        }
        o->x84 = a0->x18 * func_80025114_h6460(a0->x8);
        o->x84 += a0->x1C << 12;
        o->x8C = a0->x18 * func_80025044_h6460(a0->x8);
        o->x8C += a0->x20 << 12;
    }
}

s32 func_80029C94_b171(s32 *) asm("func_80029C94");
extern s32 D_801C6674_b171 asm("D_801C6674");

void func_801C65E0(void) {
    func_80029C94_b171(&D_801C6674_b171);
}
