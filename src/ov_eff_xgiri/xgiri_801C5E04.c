#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C6334, see
 * docs/effect_commands.md). */
enum {
    EFC_XLINE = 0x100,
    EFC_NEGAPOSI = 0x101,
};

typedef struct {
    u8 pad0[0x84];
    VECTOR v;
} S5EFC;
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

extern u8 D_801C6334[];

void particleAimAtCaster(Particle *a0);
void programStart(void);
void programFrame(void);
void screenNegative(s32 arg0, EffectMsg *arg1);
void screenNegativeTask(s16 *a0);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *a) {
    s32 ret;
    Resource *e;

    switch (mode) {
    case EFC_NEGAPOSI:
        screenNegative(mode, a);
        break;
    case EFC_XLINE:
        e = resourceFind(0xA, 0x306E6573);
        if (e != 0) {
            genMakeParticle(resourceData(e));
            genMakeParticle(resourceData(e));
        }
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

/* Point the particle at a caster and stretch it to reach. Never used. */
void particleAimAtCaster(Particle *a0) {
    VECTOR v, w;
    S5EFC *q;
    s32 d;
    if (lookupCaster(a0->h7A) != 0) {
        v.vx = (q->v.vx >> 12) - (a0->x >> 16);
        v.vy = (q->v.vy >> 12) - (a0->y >> 16);
        v.vz = (q->v.vz >> 12) - (a0->z >> 16);
        Square0(&v, &w);
        d = SquareRoot0(w.vx + w.vz);
        a0->h5E = -ratan2(v.vz, v.vx);
        a0->h54 = d;
    }
    particleTask(a0);
}

void programStart(void) {
    BattleChar *c;
    s32 i;

    toolsAddCommands(D_801C6334);
    effectScriptStart();
    trailsAlloc(1);
    trailsClear();
    if (resourceFind(0x1A, 0x6E69616D) != 0) { /* "main" */
        i = 0;
        while ((c = lookupCaster(i)) != 0) {
            c->hC = 0x80;
            scriptStart(c->actor, 0x80, c->b1A);
            i++;
        }
    }
}

void programFrame(void) {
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
    toolsRemoveCommands(D_801C6334);
    trailsFree();
}
