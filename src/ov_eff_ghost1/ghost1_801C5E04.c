#include "effect.h"

extern u8 D_801C62E8[];

void func_801C5EB0(void);
void func_801C5FC0(void);
void func_801C5FC8(s32 mode, EffectMsg *msg);
void func_801C6004(s16 *a0);
void func_801C6270(void);

/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C5FC8(mode, msg);
        break;
    case 0:
        func_801C5EB0();
        break;
    case 1:
        func_801C5FC0();
        break;
    case 2:
        func_801C6270();
        ret = func_8002CEB4(2, msg);
        break;
    default:
        ret = func_8002CEB4(mode, msg);
        break;
    }
    return ret;
}

void func_801C5EB0(void) {
    Resource *e;
    s32 i;
    Actor *k;
    BattleChar *ac;

    func_80029C68(D_801C62E8);
    func_800B4058(1);
    func_800B417C();
    e = func_80041F0C(0x14, 0x30746361);
    if (e != 0) {
        k = func_80041F6C(e);
        actorSetTexture(k, 1, 0, 0x1C0, 0x100);
        actorSetClut(k, 0x100, 0xE2);
        actorSetMotionSpeed(k, D_1F800010 * k->h2A);
        scriptStart(k, 0, 0);
    }
    if (func_80041F0C(0x1A, 0x6E69616D) != 0) {
        i = 0;
        while ((ac = func_8003099C(i)) != 0) {
            ac->hC = 0x80;
            scriptStart(ac->actor, 0x80, ac->b1A);
            i++;
        }
    }
}

void func_801C5FC0(void) {
}

void func_801C5FC8(s32 mode, EffectMsg *msg) {
    *(s16 *)func_8003C630(4, func_801C6004) = msg->u[2];
}

void func_801C6004(s16 *a0) {
    DISPENV env;
    RECT rc;
    POLY_FT4 *p;
    POLY_F4 *f;
    DR_MOVE *m;
    u32 *ot;
    s32 i;

    ot = D_8007EE0C;
    GetDispEnv(&env);
    a0[0] -= D_1F800010;
    if (a0[0] < 0) {
        func_80033F20(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (POLY_FT4 *)D_1F800014;
        D_1F800014 += sizeof(POLY_FT4);
        func_80011574(p);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->code |= 2;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 64;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = env.disp.h;
        p->u3 = 64;
        p->v3 = env.disp.h;
        p->x0 = i * 64;
        p->y0 = 0;
        p->x1 = i * 64 + 64;
        p->y1 = 0;
        p->x2 = i * 64;
        p->y2 = env.disp.h;
        p->x3 = i * 64 + 64;
        p->y3 = env.disp.h;
        p->tpage = GetTPage(2, 2, 0x1C0, 0x100);
        AddPrim(ot, p);
        f = (POLY_F4 *)D_1F800014;
        D_1F800014 += sizeof(POLY_F4);
        func_80011554(f);
        f->r0 = 0xFF;
        f->g0 = 0xFF;
        f->b0 = 0xFF;
        f->x0 = i * 64;
        f->y0 = 0;
        f->x1 = i * 64 + 64;
        f->y1 = 0;
        f->x2 = i * 64;
        f->y2 = env.disp.h;
        f->x3 = i * 64 + 64;
        f->y3 = env.disp.h;
        AddPrim(ot, f);
        {
            DR_STP *s = (DR_STP *)D_1F800014;
            D_1F800014 += sizeof(DR_STP);
            s->tag.len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = (DR_MOVE *)D_1F800014;
        D_1F800014 += sizeof(DR_MOVE);
        SetDrawMove(m, &rc, 0x1C0, 0x100);
        AddPrim(ot, m);
        {
            DR_STP *s = (DR_STP *)D_1F800014;
            D_1F800014 += sizeof(DR_STP);
            s->tag.len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim(ot, s);
        }
    }
}

typedef struct { void *a, *b; s32 c; } E6270;
typedef struct { u8 pad[0x148]; E6270 e[8]; } S6270;
void func_801C6270(void) {
    S6270 *p = (S6270 *)D_8006B480;
    s32 i;
    func_800B409C();
    for (i = 0; i < 8; i++) {
        p->e[i].a = &p->e[i];
        p->e[i].b = &p->e[i];
        p->e[i].c = 0;
    }
    func_80029C94(D_801C62E8);
}
