#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_TUBUSHI = 0x100,
    EFC_MODOSHI = 0x101,
};

typedef struct {
    u16 time, duration;
    SVECTOR from;
    SVECTOR to;
    BattleChar *target;   /* 0x14 */
} Tk;

extern u8 gEffectCommands[];

void squeezeOutTask(Tk *t);
void squeezeInTask(Tk *t);
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: start, every frame, end and the commands of the effect's script. */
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
            t->time = 0;
            t->duration = ev->u[2];
            t->target = c;
            m = c->actor;
            t->to.vx = v.vx;
            t->to.vy = v.vy;
            t->to.vz = v.vz;
            t->from.vx = m->pos.vx >> 12;
            t->from.vy = m->pos.vy >> 12;
            t->from.vz = m->pos.vz >> 12;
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
            t->time = 0;
            t->duration = ev->u[2];
            t->target = c;
            m = c->actor;
            t->to.vx = c->pos.vx;
            t->to.vy = c->pos.vy;
            t->to.vz = c->pos.vz;
            t->from.vx = m->pos.vx >> 12;
            t->from.vy = m->pos.vy >> 12;
            t->from.vz = m->pos.vz >> 12;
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
    Actor *actor = t->target->actor;
    s32 s;
    SVECTOR *a = &t->from;
    SVECTOR *b = &t->to;

    s = ((s16)t->time << 12) / (s16)t->duration;
    r.vx = a->vx + (b->vx - a->vx) * (s16)t->time / (s16)t->duration;
    r.vy = a->vy + (b->vy - a->vy) * (s16)t->time / (s16)t->duration;
    r.vz = a->vz + (b->vz - a->vz) * (s16)t->time / (s16)t->duration;
    t->time += gFrames;
    if ((s16)t->duration < (s16)t->time) {
        r.vx = t->to.vx;
        r.vy = t->to.vy;
        r.vz = t->to.vz;
        s = 0x1000;
        taskFree(t);
    }
    actor->scale.vx = s;
    actor->pos.vx = r.vx << 12;
    actor->pos.vy = r.vy << 12;
    actor->pos.vz = r.vz << 12;
}

/* Pull a character to the middle while it gets thinner, down to nothing. */
void squeezeInTask(Tk *t) {
    SVECTOR r;
    Actor *actor = t->target->actor;
    SVECTOR *a = &t->from;
    SVECTOR *b = &t->to;
    s32 s;

    r.vx = a->vx + (b->vx - a->vx) * (s16)t->time / (s16)t->duration;
    r.vy = a->vy + (b->vy - a->vy) * (s16)t->time / (s16)t->duration;
    r.vz = a->vz + (b->vz - a->vz) * (s16)t->time / (s16)t->duration;
    s = 0x1000 - ((s16)t->time << 12) / (s16)t->duration;
    t->time += gFrames;
    if ((s16)t->duration < (s16)t->time) {
        r.vx = t->to.vx;
        r.vy = t->to.vy;
        r.vz = t->to.vz;
        s = 0;
        taskFree(t);
    }
    actor->scale.vx = s;
    actor->pos.vx = r.vx << 12;
    actor->pos.vy = r.vy << 12;
    actor->pos.vz = r.vz << 12;
}

/* Start: add the commands and start the script. */
void programStart(void) {
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
