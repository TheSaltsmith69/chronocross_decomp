#include "effect.h"

typedef struct {
    u16 h0, h2;
    BattleChar *w4;
} Tk;
typedef struct {
    Actor *m;
    s16 h4, h6, h8, hA, hC, hE, h10, h12;
    u32 w14;
    u16 h18;
    u8 b1A, b1B;
} Ac;
typedef struct {
    s16 h0, h2;
    Ac *w4;
} Tk2;

extern u8 D_801C62B4[];

void func_801C5EFC(void);
void func_801C5F3C(void);
void func_801C5F44(Tk2 *t);
void func_801C60CC(Tk *t);
void func_801C6268(void);

/* Effect message handler. */
s32 func_801C5E04(s32 mode, EffectMsg *a) {
    s32 ret;
    BattleChar *ac;
    Tk *t;

    switch (mode) {
    case 0x100:
        ac = func_800309D0(0);
        t = func_8003C630(8, func_801C60CC);
        t->h0 = 0;
        t->h2 = a->u[2];
        t->w4 = ac;
        break;
    case 0x59:
        func_800309D0(0)->actor->loop = 0;
        ret = func_8002CEB4(0x59, a);
        break;
    case 0:
        func_801C5EFC();
        break;
    case 1:
        func_801C5F3C();
        break;
    case 2:
        func_801C6268();
        ret = func_8002CEB4(2, a);
        break;
    default:
        ret = func_8002CEB4(mode, a);
        break;
    }
    return ret;
}

void func_801C5EFC(void) {
    func_80029C68(D_801C62B4);
    func_8002E5B8();
    func_800309D0(0)->actor->h146 = 8;
}

void func_801C5F3C(void) {
}

void func_801C5F44(Tk2 *t) {
    Actor *k = t->w4->m;
    u16 sv, c, n;

    t->h0 += D_1F800010;
    if (t->h2 < t->h0) {
        func_8003B134(t, func_801C5F44);
        func_80033F20(t);
        k->pos.vy = 0;
    } else {
        sv = k->clut;
        k->pos.vy -= 0x4000;
        actorUpdateMotion(k);
        actorBoneMatrices(k);
        actorWorldMatrices(k);
        k->flags &= ~1;
        actorSetFlags(k, ACTOR_TRANSLUCENT);
        n = k->tpage;
        actorSetTexture(k, 1, 1, (n & 0xF) << 6, (n << 4) & 0x100);
        actorDraw(k, D_8007EE0C);
        c = 0x3D40;
        if (!((t->w4->w14 >> 10) & 1)) {
            c = 0x3CC0;
        }
        k->whiteClut = c;
        k->clut = c;
        actorSetFlags(k, ACTOR_TRANSLUCENT);
        n = k->tpage;
        actorSetTexture(k, 1, 2, (n & 0xF) << 6, (n << 4) & 0x100);
        actorDraw(k, D_8007EE0C);
        actorClearFlags(k, ACTOR_TRANSLUCENT);
        k->clut = sv;
        k->flags |= 1;
    }
}

void func_801C60CC(Tk *t) {
    Actor *k = t->w4->actor;
    s32 q;
    u16 sv, c, n;

    t->h0 += D_1F800010;
    if ((s16)t->h2 < (s16)t->h0) {
        func_8003B134(t, func_801C5F44);
        func_80033F20(t);
    } else {
        sv = k->clut;
        q = (s16)t->h0 * 128 / (s16)t->h2;
        q = -q;
        q += 0x80;
        k->color.r = q;
        k->color.g = q;
        k->color.b = q;
        actorUpdateMotion(k);
        actorBoneMatrices(k);
        actorWorldMatrices(k);
        k->flags &= ~1;
        actorSetFlags(k, ACTOR_TRANSLUCENT);
        n = k->tpage;
        actorSetTexture(k, 1, 1, (n & 0xF) << 6, (n << 4) & 0x100);
        actorDraw(k, D_8007EE0C);
        c = 0x3D40;
        if (!((t->w4->w14 >> 10) & 1)) {
            c = 0x3CC0;
        }
        k->whiteClut = c;
        k->clut = c;
        actorSetFlags(k, ACTOR_TRANSLUCENT);
        n = k->tpage;
        actorSetTexture(k, 1, 2, (n & 0xF) << 6, (n << 4) & 0x100);
        actorDraw(k, D_8007EE0C);
        actorClearFlags(k, ACTOR_TRANSLUCENT);
        k->clut = sv;
        k->flags |= 1;
    }
}

void func_801C6268(void) {
    BattleChar *temp_v0;

    temp_v0 = func_800309D0(0);
    temp_v0->w14 = (s32) (temp_v0->w14 & ~2);
    func_80029C94(D_801C62B4);
}
