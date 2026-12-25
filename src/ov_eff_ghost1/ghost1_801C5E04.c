#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C62E8, see
 * docs/effect_commands.md). */
enum {
    EFC_NEGAPOSI = 0x100,
};

extern u8 D_801C62E8[];

void programStart(void);
void programFrame(void);
void screenNegative(s32 mode, EffectMsg *msg);
void screenNegativeTask(s16 *a0);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_NEGAPOSI runs the effect, others go to the default
 * handler. Modes 0, 1 and EFC_NEGAPOSI return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case EFC_NEGAPOSI:
        screenNegative(mode, msg);
        break;
    case 0:
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, msg);
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

void programStart(void) {
    Resource *e;
    s32 i;
    Actor *k;
    BattleChar *ac;

    toolsAddCommands(D_801C62E8);
    trailsAlloc(1);
    trailsClear();
    e = resourceFind(0x14, 0x30746361);
    if (e != 0) {
        k = resourceData(e);
        actorSetTexture(k, 1, 0, 0x1C0, 0x100);
        actorSetClut(k, 0x100, 0xE2);
        actorSetMotionSpeed(k, D_1F800010 * k->h2A);
        scriptStart(k, 0, 0);
    }
    if (resourceFind(0x1A, 0x6E69616D) != 0) {
        i = 0;
        while ((ac = lookupCaster(i)) != 0) {
            ac->hC = 0x80;
            scriptStart(ac->actor, 0x80, ac->b1A);
            i++;
        }
    }
}

void programFrame(void) {
}

void screenNegative(s32 mode, EffectMsg *msg) {
    *(s16 *)taskAllocMust(4, screenNegativeTask) = msg->u[2];
}

/* Show the screen as a photographic negative for a number of frames: copy it aside in five strips, then draw a
 * white rectangle and subtract the copy. */
void screenNegativeTask(s16 *a0) {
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
        taskFree(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (POLY_FT4 *)D_1F800014;
        D_1F800014 += sizeof(POLY_FT4);
        SetPolyFT4(p);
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
        SetPolyF4(f);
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
void programEnd(void) {
    S6270 *p = (S6270 *)D_8006B480;
    s32 i;
    trailsFree();
    for (i = 0; i < 8; i++) {
        p->e[i].a = &p->e[i];
        p->e[i].b = &p->e[i];
        p->e[i].c = 0;
    }
    toolsRemoveCommands(D_801C62E8);
}
