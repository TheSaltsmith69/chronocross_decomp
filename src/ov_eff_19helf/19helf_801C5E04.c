#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_TUBUSHI = 0x100,
    EFC_MODOSHI = 0x101,
};

typedef struct {
    u16 h0, h2;
    SVECTOR a;
    SVECTOR b;
    BattleChar *w14;
} Tk;

extern u8 gEffectCommands[];

void squeezeOutTask(Tk *t);
void squeezeInTask(Tk *t);
void programStart(void);
void programFrame(void);
void programEnd(void);

s32 programMain(s32 m, EffectMsg *e) {
    EffectMsg *ev = e;
    s32 r;
    MATRIX a;
    SVECTOR v;
    s32 unused[8];

    switch (m) {
    case EFC_TUBUSHI:
        charPlace(&a, 4, 0);
        v.vx = a.t[0];
        v.vy = a.t[1];
        v.vz = a.t[2];
        {
        s32 i = 0;
        while (1) {
            BattleChar *c = lookupTarget(i++);
            Tk *t;
            Actor *m;
            if (c == 0) {
                break;
            }
            t = taskAllocMust(0x18, squeezeInTask);
            t->h0 = 0;
            t->h2 = ev->u[2];
            t->w14 = c;
            m = c->actor;
            t->b.vx = v.vx;
            t->b.vy = v.vy;
            t->b.vz = v.vz;
            t->a.vx = m->pos.vx >> 12;
            t->a.vy = m->pos.vy >> 12;
            t->a.vz = m->pos.vz >> 12;
            actorStartMotion(m, 8, 0x20);
            squeezeInTask(t);
        }
        }
        break;
    case EFC_MODOSHI:
        {
        s32 i = 0;
        while (1) {
            BattleChar *c = lookupTarget(i++);
            Tk *t;
            Actor *m;
            if (c == 0) {
                break;
            }
            t = taskAllocMust(0x18, squeezeOutTask);
            t->h0 = 0;
            t->h2 = ev->u[2];
            t->w14 = c;
            m = c->actor;
            t->b.vx = c->pos.vx;
            t->b.vy = c->pos.vy;
            t->b.vz = c->pos.vz;
            t->a.vx = m->pos.vx >> 12;
            t->a.vy = m->pos.vy >> 12;
            t->a.vz = m->pos.vz >> 12;
            squeezeOutTask(t);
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
        r = effectCommand(2, e);
        break;
    default:
        r = effectCommand(m, e);
        break;
    }
    return r;
}

/* The way back: from the middle to its place, back to its width. */
void squeezeOutTask(Tk *t) {
    SVECTOR r;
    Actor *k = t->w14->actor;
    s32 s;
    SVECTOR *a = &t->a;
    SVECTOR *b = &t->b;

    s = ((s16)t->h0 << 12) / (s16)t->h2;
    r.vx = a->vx + (b->vx - a->vx) * (s16)t->h0 / (s16)t->h2;
    r.vy = a->vy + (b->vy - a->vy) * (s16)t->h0 / (s16)t->h2;
    r.vz = a->vz + (b->vz - a->vz) * (s16)t->h0 / (s16)t->h2;
    t->h0 += gFrames;
    if ((s16)t->h2 < (s16)t->h0) {
        r.vx = t->b.vx;
        r.vy = t->b.vy;
        r.vz = t->b.vz;
        s = 0x1000;
        taskFree(t);
    }
    k->scale.vx = s;
    k->pos.vx = r.vx << 12;
    k->pos.vy = r.vy << 12;
    k->pos.vz = r.vz << 12;
}

/* Pull a character to the middle while it gets thinner, down to nothing. */
void squeezeInTask(Tk *t) {
    SVECTOR r;
    Actor *k = t->w14->actor;
    SVECTOR *a = &t->a;
    SVECTOR *b = &t->b;
    s32 s;

    r.vx = a->vx + (b->vx - a->vx) * (s16)t->h0 / (s16)t->h2;
    r.vy = a->vy + (b->vy - a->vy) * (s16)t->h0 / (s16)t->h2;
    r.vz = a->vz + (b->vz - a->vz) * (s16)t->h0 / (s16)t->h2;
    s = 0x1000 - ((s16)t->h0 << 12) / (s16)t->h2;
    t->h0 += gFrames;
    if ((s16)t->h2 < (s16)t->h0) {
        r.vx = t->b.vx;
        r.vy = t->b.vy;
        r.vz = t->b.vz;
        s = 0;
        taskFree(t);
    }
    k->scale.vx = s;
    k->pos.vx = r.vx << 12;
    k->pos.vy = r.vy << 12;
    k->pos.vz = r.vz << 12;
}

void programStart(void) {
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

void programFrame(void) {
}

void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
