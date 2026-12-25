#include "effect.h"

extern void *D_801C61C4;
extern u8 D_801C61C8[];

void func_801C5F0C(void);
void func_801C5F7C(void);
void func_801C5FDC(void *gen);
void func_801C60A4(void *gen);
void func_801C616C(void);

/* Effect message handler. */
s32 func_801C5E04(s32 mode, EffectMsg *a) {
    s32 ret;
    Resource *e;

    switch (mode) {
    case 0x101:
        func_8002C130();
        partyLoadAgain();
        break;
    case 0x100:
        if (a->w[2] != 0) {
            s32 k = a->w[2];

            e = 0;
            while ((e = func_8004208C(e, 0xA, k)) != 0) {
                func_801C60A4(func_80041F6C(e));
            }
        }
        break;
    case 0:
        func_801C5F0C();
        break;
    case 1:
        func_801C5F7C();
        break;
    case 2:
        func_801C616C();
        ret = func_8002CEB4(2, a);
        break;
    default:
        ret = func_8002CEB4(mode, a);
        break;
    }
    return ret;
}

void func_801C5F0C(void) {
    void *buf;

    partyTakeAway(1);
    func_8004582C(0xB);
    buf = func_8003D8F4(func_80044924(8), 1, 1);
    D_801C61C4 = buf;
    func_80045F14(8, buf, 0);
    func_80029C68(D_801C61C8);
    func_8002A228(0x74696E69);
}

void func_801C5F7C(void) {
    if ((D_801C61C4 != 0) && (func_80044DD4() == 0)) {
        func_8004AC00(D_801C61C4, 1);
        func_8002E5B8();
        func_8003D504(D_801C61C4);
        D_801C61C4 = 0;
    }
}

/* Remove the particles of the particle generator `gen` that have a life time. */
void func_801C5FDC(void *gen) {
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
void func_801C60A4(void *gen) {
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

void func_801C616C(void) {
    func_80029C94(D_801C61C8);
}
