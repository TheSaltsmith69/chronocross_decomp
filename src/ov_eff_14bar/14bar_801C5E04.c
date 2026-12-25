#include "effect.h"

typedef struct {
    s32 w0;
    SVECTOR *w4;
    u8 pad8[0xC];
    u16 h14;
} Gs;

extern u8 D_80039038[];
extern s32 D_801C6300;
extern u8 D_801C6304[];
extern s32 D_801C634C;
extern s32 D_801C6354;
extern s32 D_801C6358;
extern s32 D_801C635C;
extern s32 D_801C6360;
extern s32 D_801C6394;

void func_801C5ECC(Gs *g, u32 *b);
void func_801C6004(Particle *arg0);
void func_801C60D4(void);
void func_801C6110(EffectMsg *a0);
void func_801C61F0();
void func_801C6290(void);
void func_801C62B0(void);

/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C60D4();
        break;
    case 0x180:
        func_801C6110(arg1);
        break;
    case 0x181:
        func_801C61F0(arg1);
        break;
    case 1:
        func_801C6290();
        break;
    case 2:
        func_801C62B0();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

/* Draw g with its vertices swaying. */
void func_801C5ECC(Gs *g, u32 *b) {
    SVECTOR *d = D_800A123C;
    SVECTOR *v = g->w4;
    SVECTOR *s = v;
    s32 n = g->h14;
    s32 unused[2];

    while (n != 0) {
        d->vx = s->vx;
        d->vy = s->vy + (func_80025114(s->vz + (D_801C6300 << 4)) * 100 >> 12);
        d->vz = s->vz + (func_80025114(s->vy + (D_801C6300 << 6)) * 200 >> 12);
        s++;
        d++;
        n--;
    }
    g->w4 = D_800A123C;
    modelDrawNormal((Model *)g, b);
    g->w4 = v;
}

/* Sync the object's sprite with it: depth, semi-transparency mode (low 3 bits of the flags at
 * +0x88, 0 = opaque) and position, then submit it. Skipped while func_80037E68 is busy. */
void func_801C6004(Particle *arg0) {
    Particle *obj;
    u8 busy;
    Gs *spr;

    busy = func_80037E68(arg0);
    obj = arg0;
    spr = func_80041F6C(obj->res);
    if (busy == 0) {
        *(u16 *)((u8 *)spr + 0x26) = obj->depth;
        if (obj->flags & 7) {
            *(u16 *)((u8 *)spr + 0x1A) |= 2;
            *(u16 *)((u8 *)spr + 0x20) |= 0x62;
            *(u16 *)((u8 *)spr + 0x20) |= ((*((u8 *)obj + 0x88) & 7) - 1) << 5;
        } else {
            *(u16 *)((u8 *)spr + 0x1A) &= ~2;
            *(u16 *)((u8 *)spr + 0x20) &= ~2;
        }
        *(s32 *)((u8 *)spr + 0x1C) = *(s32 *)((u8 *)obj + 0x74);
        func_801C5ECC(spr, D_8007EE0C);
    }
}

void func_801C60D4(void) {
    D_801C634C = 0;
    D_801C6394 = 0;
    func_80029C68(D_801C6304);
    func_8002E5B8();
}

void func_801C6110(EffectMsg *a0) {
    s32 pad[4];
    Resource *i;
    Particle *p;
    D_801C6394 = 1;
    D_801C6354 = a0->h[4];
    D_801C6358 = a0->h[5];
    D_801C635C = a0->h[6];
    D_801C6360 = a0->h[7];
    i = 0;
    while ((i = func_8004208C(i, 0xA, 0x7261656E)) != 0) {
        p = 0;
        while ((p = func_8003BD34(p, i)) != 0) {
            if ((p->res->flags & 0x3F) == 0xE) {
                func_8003B12C(p, func_801C6004);
            }
        }
    }
}

void func_801C61F0() {
    Resource *i = 0;
    Particle *p;
    D_801C6394 = 0;
    while ((i = func_8004208C(i, 0xA, 0x7261656E)) != 0) {
        p = func_8003BD34(0, i);
        if (p != 0 && (p->res->flags & 0x3F) == 0xE) {
            func_8003B12C(p, D_80039038);
        }
    }
}

void func_801C6290(void) { D_801C6300 += D_1F800010; }

void func_801C62B0(void) {
    func_80029C94(D_801C6304);
}
