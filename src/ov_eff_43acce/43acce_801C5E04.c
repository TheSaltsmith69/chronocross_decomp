#include "effect.h"

extern u8 D_801C65E0[];
extern u8 D_801C65E4[];
extern u8 D_801C65F8[];
extern s32 D_801C6670;
extern s32 D_801C6678;
extern s32 D_801C667C;
extern BattleChar *D_801C6684;
extern s32 D_801C6688;

void func_801C5F10(EffectMsg *a0);
void func_801C5FB0(EffectMsg *a0);
void func_801C6010(EffectMsg *arg0);
void func_801C6030();
void func_801C60BC(void);
void func_801C60F4(Particle *a0);
void func_801C6158(void);
void func_801C6244(void);
void func_801C63C8(void);
void func_801C656C(void);

/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182/0x183 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 0x183, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C60BC();
        break;
    case 0x180:
        func_801C5F10(arg1);
        break;
    case 0x181:
        func_801C5FB0(arg1);
        break;
    case 0x182:
        func_801C6010(arg1);
        break;
    case 0x183:
        func_801C6030(arg1);
        break;
    case 1:
        func_801C63C8();
        break;
    case 2:
        func_801C656C();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

void func_801C5F10(EffectMsg *a0) {
    VECTOR a, b;
    BattleChar *p;
    Actor *q;
    s32 u;
    D_801C6688 = a0->h[4];
    p = func_800309D0(0);
    q = p->actor;
    D_801C6684 = p;
    actorStartMotion(q, 7, 0x1E);
    a.vx = q->pos.vx;
    a.vy = q->pos.vy;
    a.vz = q->pos.vz;
    b.vx = q->pos.vx;
    b.vy = q->pos.vy + (u << 12);
    b.vz = q->pos.vz;
    D_801C6678 = 0x180;
}

void func_801C5FB0(EffectMsg *a0) {
    BattleChar *p;
    Actor *q;
    D_801C6678 = 0x181;
    D_801C6688 = -a0->h[4];
    p = func_800309D0(0);
    q = p->actor;
    D_801C6684 = p;
    q->pos.vy = 0xFC471000;
    actorStartMotion(q, 8, 1);
}

void func_801C6010(EffectMsg *arg0) {
    D_801C6678 = 0x182;
    D_801C6688 = (s32) -arg0->h[4];
}

void func_801C6030() {
    Resource *i = 0;
    BattleChar *p = func_800309D0((s32)i);
    Actor *q = p->actor;
    void *r;
    D_801C6684 = p;
    while ((i = func_8004208C(i, 0x1A, 0x64616564)) != 0) {
        r = func_80041F6C(i);
    }
    scriptSetMore(q, r);
    scriptStart(q, 0x80, 7);
}

void func_801C60BC(void) {
    D_801C6670 = 0;
    func_801C6158();
    func_80029C68(D_801C65F8);
    func_8002E5B8();
}

void func_801C60F4(Particle *a0) {
    D_801C6684 = func_800309D0(0);
    a0->y -= (D_801C6688 * D_1F800010) << 16;
    func_80043B30(a0);
}

void func_801C6158(void) {
    SVECTOR v;
    BattleChar *p = func_800309D0(0);
    Actor *q = p->actor;
    D_801C6684 = p;
    v.vx = q->pos.vx >> 12;
    v.vy = q->pos.vy >> 12;
    v.vz = q->pos.vz >> 12;
    func_8003B490(func_80041F0C(0xA, 0x2D7A616B), &v);
    func_8003B490(func_80041F0C(0xA, 0x2D313061), &v);
    func_8003B490(func_80041F0C(0xA, 0x2D6D696A), &v);
    v.vy = -0x37F;
    func_8003B490(func_80041F0C(0xA, 0x2D316E72), &v);
    v.vy = -0x5BF;
    func_8003B490(func_80041F0C(0xA, 0x2D306E72), &v);
}

void func_801C6244(void) {
    Resource *e;
    Particle *t;

    e = 0;
    while ((e = func_8004208C(e, 0xA, 0x2D3333)) != 0) {
        t = 0;
        while ((t = func_8003BD34(t, e)) != 0) {
            if ((t->res->flags & 0x3F) == 0xE) {
                func_8003B134(t, func_801C60F4);
            }
        }
    }
    e = 0;
    while ((e = func_8004208C(e, 0xA, 0x2D3535)) != 0) {
        t = 0;
        while ((t = func_8003BD34(t, e)) != 0) {
            if ((t->res->flags & 0x3F) == 0xE) {
                func_8003B134(t, func_801C60F4);
            }
        }
    }
    e = 0;
    while ((e = func_8004208C(e, 0xA, 0x2D3939)) != 0) {
        t = 0;
        while ((t = func_8003BD34(t, e)) != 0) {
            if ((t->res->flags & 0x3F) == 0xE) {
                func_8003B134(t, func_801C60F4);
            }
        }
    }
}

void func_801C63C8(void) {
    Actor *k;

    D_801C6684 = func_800309D0(0);
    k = D_801C6684->actor;
    switch (D_801C6678) {
    case 0x180:
        D_801C667C += D_1F800010;
        k->pos.vy -= D_801C6688 * D_1F800010 << 12;
        if (k->pos.vy > 0) {
            k->pos.vy = 0;
            D_801C6688 = 0;
        } else {
            D_801C6688 -= D_1F800010 * 5;
        }
        break;
    case 0x181:
        k->pos.vy -= D_801C6688 * D_1F800010 << 12;
        break;
    case 0x182:
        k->pos.vy -= D_801C6688 * D_1F800010 << 12;
        if (k->pos.vy > 0) {
            k->pos.vy = 0;
            D_801C6688 = 0;
        } else {
            D_801C6688 -= D_1F800010 * 10;
        }
        break;
    }
    if (D_8006B3F4 != 0) {
        func_8002FE30(D_801C65E0, D_801C6688);
        func_8002FE30(D_801C65E0, k->pos.vy >> 12);
        func_8002FE30(D_801C65E4, k->pos.vx >> 12, k->pos.vy >> 12, k->pos.vz >> 12);
    }
}

void func_801C656C(void) {
    Actor *temp_a1;
    BattleChar *temp_v0;

    temp_v0 = func_800309D0(0);
    temp_a1 = temp_v0->actor;
    D_801C6684 = temp_v0;
    temp_a1->pos.vy = 0;
    func_80029C94(D_801C65F8);
}
