#include "effect.h"

extern u8 D_801C61C0[];

void func_801C5F88(void);
void func_801C6010(void);
void func_801C6018(ColorFade *fade);
void func_801C615C(void);

/* Effect message handler. */
s32 func_801C5E04(s32 mode, EffectMsg *a) {
    s32 ret;
    ColorFade *t;
    BattleChar *ac;
    Actor *k;

    switch (mode) {
    case 0x101:
        if (func_8003099C(1) != 0) {
            t = func_8003C630(sizeof(ColorFade), func_801C6018);
            t->time = 0;
            t->duration = a->u[2];
            t->to.r = a->b[8];
            t->to.g = a->b[9];
            t->to.b = a->b[10];
            ac = func_8003099C(1);
            t->target = ac;
            k = ac->actor;
            t->from.r = k->color.r;
            t->from.g = k->color.g;
            t->from.b = k->color.b;
            func_801C6018(t);
        }
        break;
    case 0x100:
        t = func_8003C630(sizeof(ColorFade), func_801C6018);
        t->time = 0;
        t->duration = a->u[2];
        t->to.r = a->b[8];
        t->to.g = a->b[9];
        t->to.b = a->b[10];
        ac = func_8003099C(0);
        t->target = ac;
        k = ac->actor;
        t->from.r = k->color.r;
        t->from.g = k->color.g;
        t->from.b = k->color.b;
        func_801C6018(t);
        break;
    case 0:
        func_801C5F88();
        break;
    case 1:
        func_801C6010();
        break;
    case 2:
        func_801C615C();
        ret = func_8002CEB4(2, a);
        break;
    default:
        ret = func_8002CEB4(mode, a);
        break;
    }
    return ret;
}

void func_801C5F88(void) {
    BattleChar *c;
    s32 i;

    func_80029C68(D_801C61C0);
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

void func_801C6010(void) {
}

void func_801C6018(ColorFade *fade) {
    CVECTOR c;
    Actor *actor;

    if (D_1F800010 != 0) {
        actor = fade->target->actor;
        if (fade->duration != 0) {
            c.r = fade->from.r + (fade->to.r - fade->from.r) * fade->time / fade->duration;
            c.g = fade->from.g + (fade->to.g - fade->from.g) * fade->time / fade->duration;
            c.b = fade->from.b + (fade->to.b - fade->from.b) * fade->time / fade->duration;
        }
        fade->time += D_1F800010;
        if (fade->duration < fade->time) {
            c = fade->to;
            func_80033F20(fade);
        }
        actor->color.r = c.r;
        actor->color.g = c.g;
        actor->color.b = c.b;
    }
}

void func_801C615C(void) {
    func_80029C94(D_801C61C0);
    func_800B409C();
}
