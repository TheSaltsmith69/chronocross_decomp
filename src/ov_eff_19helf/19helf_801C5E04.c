#include "effect.h"

typedef struct {
    u16 h0, h2;
    SVECTOR a;
    SVECTOR b;
    BattleChar *w14;
} Tk;

extern u8 D_801C637C[];

void func_801C6028(Tk *t);
void func_801C6190(Tk *t);
void func_801C6310(void);
void func_801C633C(void);
void func_801C6344(void);

s32 func_801C5E04(s32 m, EffectMsg *e) {
    EffectMsg *ev = e;
    s32 r;
    MATRIX a;
    SVECTOR v;
    s32 unused[8];

    switch (m) {
    case 0x100:
        func_80031AC0(&a, 4, 0);
        v.vx = a.t[0];
        v.vy = a.t[1];
        v.vz = a.t[2];
        {
        s32 i = 0;
        while (1) {
            BattleChar *c = func_800309D0(i++);
            Tk *t;
            Actor *m;
            if (c == 0) {
                break;
            }
            t = func_8003C630(0x18, func_801C6190);
            t->h0 = 0;
            t->h2 = ev->u[2];
            t->w14 = c;
            m = c->actor;
            t->b.vx = v.vx;
            t->b.vy = v.vy;
            t->b.vz = v.vz;
            t->a.vx = m->pos.vx >> 12;
            t->a.vy = m->pos.vy >> 12;
            t->a.vz = m->pos.vz >> 12;
            actorStartMotion(m, 8, 0x20);
            func_801C6190(t);
        }
        }
        break;
    case 0x101:
        {
        s32 i = 0;
        while (1) {
            BattleChar *c = func_800309D0(i++);
            Tk *t;
            Actor *m;
            if (c == 0) {
                break;
            }
            t = func_8003C630(0x18, func_801C6028);
            t->h0 = 0;
            t->h2 = ev->u[2];
            t->w14 = c;
            m = c->actor;
            t->b.vx = c->pos.vx;
            t->b.vy = c->pos.vy;
            t->b.vz = c->pos.vz;
            t->a.vx = m->pos.vx >> 12;
            t->a.vy = m->pos.vy >> 12;
            t->a.vz = m->pos.vz >> 12;
            func_801C6028(t);
        }
        }
        break;
    case 0:
        func_801C6310();
        break;
    case 1:
        func_801C633C();
        break;
    case 2:
        func_801C6344();
        r = func_8002CEB4(2, e);
        break;
    default:
        r = func_8002CEB4(m, e);
        break;
    }
    return r;
}

void func_801C6028(Tk *t) {
    SVECTOR r;
    Actor *k = t->w14->actor;
    s32 s;
    SVECTOR *a = &t->a;
    SVECTOR *b = &t->b;

    s = ((s16)t->h0 << 12) / (s16)t->h2;
    r.vx = a->vx + (b->vx - a->vx) * (s16)t->h0 / (s16)t->h2;
    r.vy = a->vy + (b->vy - a->vy) * (s16)t->h0 / (s16)t->h2;
    r.vz = a->vz + (b->vz - a->vz) * (s16)t->h0 / (s16)t->h2;
    t->h0 += D_1F800010;
    if ((s16)t->h2 < (s16)t->h0) {
        r.vx = t->b.vx;
        r.vy = t->b.vy;
        r.vz = t->b.vz;
        s = 0x1000;
        func_80033F20(t);
    }
    k->scale.vx = s;
    k->pos.vx = r.vx << 12;
    k->pos.vy = r.vy << 12;
    k->pos.vz = r.vz << 12;
}

void func_801C6190(Tk *t) {
    SVECTOR r;
    Actor *k = t->w14->actor;
    SVECTOR *a = &t->a;
    SVECTOR *b = &t->b;
    s32 s;

    r.vx = a->vx + (b->vx - a->vx) * (s16)t->h0 / (s16)t->h2;
    r.vy = a->vy + (b->vy - a->vy) * (s16)t->h0 / (s16)t->h2;
    r.vz = a->vz + (b->vz - a->vz) * (s16)t->h0 / (s16)t->h2;
    s = 0x1000 - ((s16)t->h0 << 12) / (s16)t->h2;
    t->h0 += D_1F800010;
    if ((s16)t->h2 < (s16)t->h0) {
        r.vx = t->b.vx;
        r.vy = t->b.vy;
        r.vz = t->b.vz;
        s = 0;
        func_80033F20(t);
    }
    k->scale.vx = s;
    k->pos.vx = r.vx << 12;
    k->pos.vy = r.vy << 12;
    k->pos.vz = r.vz << 12;
}

void func_801C6310(void) {
    func_80029C68(D_801C637C);
    func_8002E5B8();
}

void func_801C633C(void) {
}

void func_801C6344(void) {
    func_80029C94(D_801C637C);
}
