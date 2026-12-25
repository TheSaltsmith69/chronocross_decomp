#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_CASTER_MOTION = 0x100,     /* s motion_num */
    EFC_TARGET_HAKIDASI = 0x101,   /* s target_speed */
};

typedef struct {
    u16 h0, h2;
    BattleChar *w4;
    u16 h8;
} Ev;
typedef struct {
    u8 pad0[0x1A];
    s16 h1A, h1C;
} Gl;
typedef struct {
    s32 m[8];
} M6200;

extern Gl *gTimelineNow;
extern u8 gEffectCommands[];

void stepOutTask(Ev *e);
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *a) {
    s32 ret;
    BattleChar *ac;
    Actor *k, *m;
    Ev *t;

    switch (mode) {
    case EFC_TARGET_HAKIDASI:
        ac = lookupCaster(0);
        k = ac->actor;
        ac = lookupTarget(gTimelineNow->h1A);
        if (ac != 0) {
            m = ac->actor;
            t = taskAllocMust(0xC, stepOutTask);
            t->h0 = 0;
            t->h2 = a->u[2];
            t->w4 = ac;
            t->h8 = a->u[4];
            m->pos.vx = k->pos.vx;
            m->pos.vy = k->pos.vy;
            m->pos.vz = k->pos.vz;
            m->rot.vx = k->rot.vx;
            m->rot.vy = k->rot.vy;
            m->rot.vz = k->rot.vz;
        }
        break;
    case EFC_CASTER_MOTION:
        {
        BattleChar *b = lookupCaster(a->h[5]);

        if (b != 0) {
            actorStartMotion(b->actor, a->h[4], 0x20);
        }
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

/* A character steps forward out of the dark. */
void stepOutTask(Ev *e) {
    SVECTOR v;
    MATRIX m;
    Actor *o = e->w4->actor;
    s32 k;
    u16 h;

    v.vx = 0;
    v.vy = 0;
    v.vz = e->h8;
    RotMatrix(&o->rot, &m);
    ApplyMatrixSV(&m, &v, &v);
    o->pos.vx += (v.vx << 8) * gFrames;
    o->pos.vz += (v.vz << 8) * gFrames;
    e->h0 += gFrames;
    if ((s16)e->h0 > (s16)e->h2) {
        scriptStart(o, 3, 0);
        o->flags &= 0xFFFE;
        taskFree(e);
    } else {
        s32 t = ((s16)e->h0 << 7) / (s16)e->h2;
        h = o->clut;
        o->color.r = t;
        o->color.g = t;
        o->color.b = t;
        actorUpdateMotion(o);
        actorBoneMatrices(o);
        actorWorldMatrices(o);
        o->flags &= 0xFFFE;
        actorSetFlags(o, ACTOR_TRANSLUCENT);
        o->clut = h;
        {
            u16 g = o->tpage;
            actorSetTexture(o, 1, 1, (g & 0xF) << 6, (g << 4) & 0x100);
        }
        actorDraw(o, gOt);
        k = 0x3D40;
        if (!((e->w4->flags >> 10) & 1)) {
            k = 0x3CC0;
        }
        o->whiteClut = k;
        o->clut = k;
        actorSetFlags(o, ACTOR_TRANSLUCENT);
        {
            u16 g = o->tpage;
            actorSetTexture(o, 1, 2, (g & 0xF) << 6, (g << 4) & 0x100);
        }
        actorDraw(o, gOt);
        {
            u16 g = o->tpage;
            actorSetTexture(o, 1, 0, (g & 0xF) << 6, (g << 4) & 0x100);
        }
        actorClearFlags(o, ACTOR_TRANSLUCENT);
        o->clut = h;
        o->flags |= 1;
    }
}

void programStart(void) {
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

void programFrame(void) {
}

void programEnd(void) {
    M6200 b, a;
    SVECTOR v, w;
    BattleChar *p;
    Actor *q;
    s32 i;
    toolsRemoveCommands(gEffectCommands);
    charPlace((MATRIX *)&a, 3, 0);
    charPlace((MATRIX *)&b, 4, 0);
    v.vx = 0;
    v.vy = 0;
    v.vz = 0;
    w.vx = b.m[5];
    w.vy = b.m[6];
    w.vz = b.m[7];
    i = 0;
    while ((p = lookupTarget(i++)) != 0) {
        q = p->actor;
        q->rot.vy = 0xC00;
        q->pos.vx = p->pos.vx << 12;
        q->pos.vy = p->pos.vy << 12;
        q->pos.vz = p->pos.vz << 12;
    }
}
