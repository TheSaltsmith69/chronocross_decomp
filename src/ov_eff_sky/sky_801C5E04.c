#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C6508, see
 * docs/effect_commands.md). */
enum {
    EFC_NEGAPOSI = 0x100,
    EFC_ENBOS = 0x101,      /* ccc: rgb */
};

typedef struct {
    u16 h0, h2;
    CVECTOR from;
    CVECTOR to;
    BattleChar *wC;
} F2CD70;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} FT4;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
} F4;
typedef struct {
    u8 t[3];
    u8 len;
    u32 code[2];
} Stp;

extern u8 D_801C6508[];

void colorFadeTask(F2CD70 *arg0);
void programStart(void);
void programFrame(void);
void screenNegative(s32 arg0, EffectMsg *arg1);
void screenNegativeTask(s16 *a0);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *a) {
    s32 ret;
    F2CD70 *t;
    BattleChar *ac;
    Actor *k;

    switch (mode) {
    case EFC_ENBOS:
        t = taskAllocMust(0x10, colorFadeTask);
        t->h0 = 0;
        t->h2 = a->u[2];
        t->to.r = a->b[8];
        t->to.g = a->b[9];
        t->to.b = a->b[10];
        ac = lookupCaster(-1);
        t->wC = ac;
        k = ac->actor;
        t->from.r = k->color.r;
        t->from.g = k->color.g;
        t->from.b = k->color.b;
        colorFadeTask(t);
        break;
    case EFC_NEGAPOSI:
        screenNegative(mode, a);
        break;
    case 0:
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, a);
        break;
    default:
        ret = effectCommand(mode, a);
        break;
    }
    return ret;
}

void colorFadeTask(F2CD70 *arg0) {
    CVECTOR c;
    Actor *o;
    if (D_1F800010 != 0) {
        o = arg0->wC->actor;
        if ((s16)arg0->h2 != 0) {
            c.r = arg0->from.r + (arg0->to.r - arg0->from.r) * (s16)arg0->h0 / (s16)arg0->h2;
            c.g = arg0->from.g + (arg0->to.g - arg0->from.g) * (s16)arg0->h0 / (s16)arg0->h2;
            c.b = arg0->from.b + (arg0->to.b - arg0->from.b) * (s16)arg0->h0 / (s16)arg0->h2;
        }
        arg0->h0 += D_1F800010;
        if ((s16)arg0->h2 < (s16)arg0->h0) {
            c = arg0->to;
            taskFree(arg0);
        }
        o->color.r = c.r;
        o->color.g = c.g;
        o->color.b = c.b;
    }
}

void programStart(void) {
    Resource *e;
    Actor *k;
    BattleChar *ac;
    s32 i;

    toolsAddCommands(D_801C6508);
    effectScriptStart();
    trailsAlloc(1);
    trailsClear();
    resourceFind(0x1A, 0x627573);
    if (!((lookupCaster(0)->w14 >> 13) & 1)) {
        e = resourceFind(0x14, 0x30746361);
        if (e != 0) {
            k = resourceData(e);
            actorSetTexture(k, 1, 0, 0x1C0, 0x100);
            actorSetClut(k, 0x100, 0xE2);
            scriptStart(k, 0, 0);
            D_8006B480 = k;
            otherCasterSet(k, 0);
        }
    } else {
        e = resourceFind(0x14, 0x31746361);
        if (e != 0) {
            k = resourceData(e);
            actorSetTexture(k, 1, 0, 0x200, 0x100);
            actorSetClut(k, 0x100, 0xE3);
            scriptStart(k, 0, 0);
            D_8006B480 = k;
            otherCasterSet(k, 0);
        }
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

/* Empty except for an unused buffer; the dead test keeps the delay slot filled. */
void programFrame(void) {
    u8 unused[0x68];
    s32 a = 1;
    long long c = a;

    if (c) {
    }
}

void screenNegative(s32 arg0, EffectMsg *arg1)
{
  *(u16 *)taskAllocMust(4, screenNegativeTask) = arg1->u[2];
}

/* Show the screen as a photographic negative for a number of frames: copy it aside in five strips, then draw a
 * white rectangle and subtract the copy. */
void screenNegativeTask(s16 *a0) {
    DISPENV env;
    RECT rc;
    FT4 *p;
    F4 *f;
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
        p = (FT4 *)D_1F800014;
        D_1F800014 += sizeof(FT4);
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
        f = (F4 *)D_1F800014;
        D_1F800014 += sizeof(F4);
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
            Stp *s = (Stp *)D_1F800014;
            D_1F800014 += sizeof(Stp);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = (DR_MOVE *)D_1F800014;
        D_1F800014 += 0x18;
        SetDrawMove(m, &rc, 0x1C0, 0x100);
        AddPrim(ot, m);
        {
            Stp *s = (Stp *)D_1F800014;
            D_1F800014 += sizeof(Stp);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim(ot, s);
        }
    }
}

void programEnd(void) {
    toolsRemoveCommands(D_801C6508);
    trailsFree();
}
