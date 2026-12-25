#include "effect.h"

typedef struct {
    s16 h0, h2;
    s32 w4, w8, wC, w10;
    SVECTOR s14;
    s16 h1C, h1E, h20, h22, h24, h26;
    BattleChar *w28;
    s16 h2C;
} Ob;
typedef struct {
    u8 pad0[0x1A];
    s16 h1A;
} Gs;

extern Gs *D_8006AEE8;
extern u8 D_801C6694[];
void func_801C60DC(Ob *);

void func_801C60A8(void);
void func_801C60D4(void);
void func_801C646C(Ob *t);
void func_801C660C(void);

s32 func_801C5E04(s32 msg, EffectMsg *a) {
    EffectMsg *m = a;
    s32 res;
    BattleChar *o;
    Actor *q;
    Ob *t, *t2;
    s32 i, j, ang;
    BattleChar *o2;
    Actor *q2;

    switch (msg) {
    case 0x100:
        i = 0;
        while (func_800309D0(i++) != 0) {
        }
        o = func_800309D0(D_8006AEE8->h1A);
        if (o != 0) {
            t = func_8003C630(0x30, func_801C646C);
            ang = 0x1000 / i;
            t->h0 = 0;
            t->h2 = m->u[2];
            t->w28 = o;
            q = o->actor;
            t->w4 = m->h[4] << 4;
            t->w8 = m->h[5] << 6;
            t->w10 = func_80025044(ang * D_8006AEE8->h1A) << 4;
            t->wC = func_80025114(ang * D_8006AEE8->h1A) << 4;
            t->s14.vx = m->h[7];
            t->s14.vy = m->h[8];
            t->s14.vz = m->h[9];
            t->h24 = m->h[6];
            q->pos.vz = 0;
            q->pos.vy = 0;
            q->pos.vx = 0;
            actorStartMotion(q, 8, 0x20);
            t->h2C = 0;
            func_801C646C(t);
        }
        break;
    case 0x101:
        func_8002C9C0(func_801C646C);
        j = 0;
        while ((o2 = func_800309D0(j++)) != 0) {
            t2 = func_8003C630(0x30, func_801C60DC);
            t2->h0 = 0;
            t2->h2 = m->u[2];
            t2->w28 = o2;
            q2 = o2->actor;
            t2->h1C = q2->pos.vx >> 12;
            t2->h1E = q2->pos.vy >> 12;
            t2->h20 = q2->pos.vz >> 12;
            t2->s14.vx = q2->rot.vx;
            t2->s14.vy = q2->rot.vy;
            t2->s14.vz = q2->rot.vz;
            t2->h26 = q2->scale.vx;
            func_801C60DC(t2);
        }
        break;
    case 0:
        func_801C60A8();
        break;
    case 1:
        func_801C60D4();
        break;
    case 2:
        func_801C660C();
        res = func_8002CEB4(2, a);
        break;
    default:
        res = func_8002CEB4(msg, a);
        break;
    }
    return res;
}

void func_801C60A8(void) {
    func_80029C68(D_801C6694);
    func_8002E5B8();
}

void func_801C60D4(void) {
}

void func_801C60DC(Ob *o) {
    SVECTOR r, t, u;
    MATRIX m4, m3;
    SVECTOR p, q;
    BattleChar *k;
    Actor *m;
    s16 s;
    SVECTOR *a, *b;

    if (D_1F800010 != 0) {
        k = o->w28;
        m = k->actor;
        func_80031AC0(&m3, 3, 0);
        func_80031AC0(&m4, 4, 0);
        p.vx = m3.t[0];
        p.vy = m3.t[1];
        p.vz = m3.t[2];
        q.vx = m4.t[0];
        q.vy = m4.t[1];
        q.vz = m4.t[2];
        u.vy = -func_80027684(p.vz - (m->pos.vz >> 12), p.vx - (m->pos.vx >> 12)) - 0x400;
        u.vx = 0;
        u.vz = 0;
        if (o->h2 != 0) {
            {
                b = &u;
                a = &o->s14;
                r.vx = a->vx + (b->vx - a->vx) * o->h0 / o->h2;
                r.vy = a->vy + (b->vy - a->vy) * o->h0 / o->h2;
                r.vz = a->vz + (b->vz - a->vz) * o->h0 / o->h2;
            }
            r.vx = m->pos.vx >> 12;
            r.vy = m->pos.vy >> 12;
            r.vz = m->pos.vz >> 12;
            {
                b = &k->pos;
                a = &r;
                t.vx = a->vx + (b->vx - a->vx) * o->h0 / o->h2;
                t.vy = a->vy + (b->vy - a->vy) * o->h0 / o->h2;
                t.vz = a->vz + (b->vz - a->vz) * o->h0 / o->h2;
            }
            s = o->h26 + (0x1000 - o->h26) * o->h0 / o->h2;
        }
        o->h0 += D_1F800010;
        if (o->h2 < o->h0) {
            s = 0x1000;
            r = u;
            t = k->pos;
            func_80033F20(o);
        }
        m->pos.vx = t.vx << 12;
        m->pos.vy = t.vy << 12;
        m->pos.vz = t.vz << 12;
        m->rot.vx = r.vx;
        m->rot.vy = r.vy;
        m->rot.vz = r.vz;
        m->scale.vx = m->scale.vy = m->scale.vz = s;
    }
}

void func_801C646C(Ob *t) {
    Actor *k;
    s32 s, i;

    if (D_1F800010 != 0) {
        k = t->w28->actor;
        if (t->h2C != 0) {
            actorUpdateMotion(k);
            actorBoneMatrices(k);
            actorWorldMatrices(k);
            actorClearFlags(k, ACTOR_HIDDEN);
        }
        t->h2C++;
        if (t->h2 != 0) {
            s = (t->h24 - 0x400) * t->h0 / t->h2 + 0x400;
        }
        t->h0 += D_1F800010;
        if (t->h2 < t->h0) {
            s = 0x1000;
            func_80033F20(t);
        }
        k->scale.vx = k->scale.vy = k->scale.vz = s;
        for (i = 0; i != D_1F800010; i++) {
            k->pos.vy -= t->w8;
            t->w8 += t->w4;
            k->pos.vx += t->wC;
            k->pos.vz += t->w10;
            k->rot.vx += t->s14.vx;
            k->rot.vy += t->s14.vy;
            k->rot.vz += t->s14.vz;
        }
    }
}

void func_801C660C(void) {
    func_80029C94(D_801C6694);
}
