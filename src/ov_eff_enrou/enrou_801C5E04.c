#include "effect.h"

extern Resource *D_801C61D4;
extern u8 D_801C61D8[];

void func_801C5F30(void);
void func_801C5FC0(void);
void func_801C6014(void);
void func_801C601C(void *gen);
void func_801C60E4(void *gen);

/* Effect message handler. */
s32 func_801C5E04(s32 mode, EffectMsg *a) {
    s32 ret;
    Resource *e;

    switch (mode) {
    case 0x6A:
        if (D_801C61D4 != 0) {
            func_80041C0C(D_801C61D4);
            func_8003D504(D_801C61D4);
            D_801C61D4 = 0;
        }
        ret = func_8002CEB4(0x6A, a);
        break;
    case 0x100:
        if (a->w[2] != 0) {
            s32 k = a->w[2];

            e = 0;
            while ((e = func_8004208C(e, 0xA, k)) != 0) {
                func_801C60E4(func_80041F6C(e));
            }
        }
        break;
    case 0:
        func_801C5F30();
        break;
    case 1:
        func_801C6014();
        break;
    case 2:
        func_801C5FC0();
        ret = func_8002CEB4(2, a);
        break;
    default:
        ret = func_8002CEB4(mode, a);
        break;
    }
    return ret;
}

void func_801C5F30(void) {
    Resource *res;
    Resource *copy;

    func_80029C68(D_801C61D8);
    func_8002E5B8();
    res = func_80041F0C(0x25, 0x65726874);
    if (res != 0) {
        copy = func_80033974(func_80041F6C(res), 0);
        D_801C61D4 = copy;
        func_80041AEC(copy);
        func_80042004(D_801C61D4);
        func_80041FD4(D_801C61D4);
        func_80042214(D_801C61D4);
    }
}

void func_801C5FC0(void) {
    func_80029C94(D_801C61D8);
    if (D_801C61D4 != 0) {
        func_80041C0C(D_801C61D4);
        func_8003D504(D_801C61D4);
        D_801C61D4 = 0;
    }
}

void func_801C6014(void) {
}

/* Remove the particles of the particle generator `gen` that have a life time. */
void func_801C601C(void *gen) {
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
void func_801C60E4(void *gen) {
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
