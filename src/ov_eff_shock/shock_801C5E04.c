#include "effect.h"

extern u8 D_801C6234[];

void func_801C5FB0(void);
void func_801C6038(void);
void func_801C6040(void *gen);
void func_801C6108(void *gen);
void func_801C61D0(void);

/* Effect message handler. */
s32 func_801C5E04(s32 mode, EffectMsg *a) {
    s32 ret;
    EffectMsg *e = a;
    BattleChar *ac;
    Actor *k;
    Resource *x;
    s32 i, n;
    s32 q;

    switch (mode) {
    case 0x101:
        i = 0;
        while ((ac = func_80030934(i++)) != 0) {
            k = ac->actor;
            if (ac->actor == func_8003099C(0)->actor) {
                continue;
            }
            if ((ac->w14 >> 8) & 1) {
                continue;
            }
            if (func_8003099C(0)->h18 & 0x8000) {
                if (ac->h18 & 0x8000) {
                    func_80096190(k, ACTOR_HIDDEN);
                }
            } else {
                if (!(ac->h18 & 0x8000)) {
                    func_80096190(k, ACTOR_HIDDEN);
                }
            }
        }
        break;
    case 0x100:
        q = e->w[2];
        if (q != 0) {
            n = q;
            x = 0;
            while ((x = func_8004208C(x, 0xA, n)) != 0) {
                func_801C6108(func_80041F6C(x));
            }
        }
        break;
    case 0:
        func_801C5FB0();
        break;
    case 1:
        func_801C6038();
        break;
    case 2:
        func_801C61D0();
        ret = func_8002CEB4(2, a);
        break;
    default:
        ret = func_8002CEB4(mode, a);
        break;
    }
    return ret;
}

void func_801C5FB0(void) {
    BattleChar *c;
    s32 i;

    func_80029C68(D_801C6234);
    func_800B4058(1);
    func_800B417C();
    if (func_80041F0C(0x1A, 0x6E69616D) != 0) { /* "main" */
        i = 0;
        while ((c = func_8003099C(i)) != 0) {
            c->hC = 0x80;
            func_8009B0D8(c->actor, 0x80, c->b1A);
            i++;
        }
    }
}

void func_801C6038(void) {
}

/* Remove the particles of the particle generator `gen` that have a life time. */
void func_801C6040(void *gen) {
    Task *t;
    Particle *p;

    func_8003BEC4(gen, 1);
retry:
    t = (Task *)(D_1F800008 + 1);
    while (t->next != 0) {
        if (t->used && t->func == func_80043B30) {
            p = (Particle *)t->data;
            if (p->gen == gen && p->life != 0) {
                p->life = 1;
                t->data[0] = 0;
                p->y = 0;
                p->z = 0;
                func_8003C22C(p);
                goto retry;
            }
        }
        t = (Task *)(t->next * 4 + (s32)D_1F800008);
    }
}

/* Set flag 0x40000 on the particles of the particle generator `gen` that have a life time. */
void func_801C6108(void *gen) {
    Task *t;
    Particle *p;
    u32 *base;

    func_8003BEC4(gen, 1);
    base = D_1F800008;
    t = (Task *)(base + 1);
    if (t->next != 0) {
        /* FAKE: values kept in variables, set in this order, to get the original registers */
        void *func = func_80043B30;
        s16 one = 1;
        s32 flag = 0x40000;
        u32 start = (u32)base;

        do {
            if (t->used) {
                p = (Particle *)t->data;
                if (t->func == func && p->gen == gen && p->life != 0) {
                    p->life = one;
                    p->flags |= flag;
                }
            }
            t = (Task *)(t->next * 4 + start);
        } while (t->next != 0);
    }
}

void func_801C61D0(void) {
    func_80029C94(D_801C6234);
    func_800B409C();
}
