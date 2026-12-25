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
} Squeeze;

extern u8 gEffectCommands[];

void squeezeOutTask(Squeeze *t);
void squeezeInTask(Squeeze *t);
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: start, every frame, end and the commands of the effect's script. */
s32 programMain(s32 mode, EffectMsg *msg) {
    EffectMsg *message = msg;
    s32 r;
    MATRIX placeMatrix;
    SVECTOR v;
    s32 unused[8];

    switch (mode) {
    case EFC_TUBUSHI:
        charPlace(&placeMatrix, 4, 0);
        v.vx = placeMatrix.t[0];
        v.vy = placeMatrix.t[1];
        v.vz = placeMatrix.t[2];
        {
        s32 i = 0;
        while (1) {
            BattleChar *who = lookupTarget(i++);
            Squeeze *t;
            Actor *actor;
            if (who == 0) {
                break;
            }
            t = taskAllocMust(0x18, squeezeInTask);
            t->time = 0;
            t->duration = message->u[2];
            t->target = who;
            actor = who->actor;
            t->to.vx = v.vx;
            t->to.vy = v.vy;
            t->to.vz = v.vz;
            t->from.vx = actor->pos.vx >> 12;
            t->from.vy = actor->pos.vy >> 12;
            t->from.vz = actor->pos.vz >> 12;
            actorStartMotion(actor, 8, 0x20);
            squeezeInTask(t);
        }
        }
        break;
    case EFC_MODOSHI:
        {
        s32 i = 0;
        while (1) {
            BattleChar *who = lookupTarget(i++);
            Squeeze *t;
            Actor *actor;
            if (who == 0) {
                break;
            }
            t = taskAllocMust(0x18, squeezeOutTask);
            t->time = 0;
            t->duration = message->u[2];
            t->target = who;
            actor = who->actor;
            t->to.vx = who->pos.vx;
            t->to.vy = who->pos.vy;
            t->to.vz = who->pos.vz;
            t->from.vx = actor->pos.vx >> 12;
            t->from.vy = actor->pos.vy >> 12;
            t->from.vz = actor->pos.vz >> 12;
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
        r = effectCommand(2, msg);
        break;
    default:
        r = effectCommand(mode, msg);
        break;
    }
    return r;
}

/* The way back: from the middle to its place, back to its width. */
void squeezeOutTask(Squeeze *t) {
    SVECTOR r;
    Actor *actor = t->target->actor;
    s32 part;
    SVECTOR *from = &t->from;
    SVECTOR *b = &t->to;

    part = ((s16)t->time << 12) / (s16)t->duration;
    r.vx = from->vx + (b->vx - from->vx) * (s16)t->time / (s16)t->duration;
    r.vy = from->vy + (b->vy - from->vy) * (s16)t->time / (s16)t->duration;
    r.vz = from->vz + (b->vz - from->vz) * (s16)t->time / (s16)t->duration;
    t->time += gFrames;
    if ((s16)t->duration < (s16)t->time) {
        r.vx = t->to.vx;
        r.vy = t->to.vy;
        r.vz = t->to.vz;
        part = 0x1000;
        taskFree(t);
    }
    actor->scale.vx = part;
    actor->pos.vx = r.vx << 12;
    actor->pos.vy = r.vy << 12;
    actor->pos.vz = r.vz << 12;
}

/* Pull a character to the middle while it gets thinner, down to nothing. */
void squeezeInTask(Squeeze *t) {
    SVECTOR r;
    Actor *actor = t->target->actor;
    SVECTOR *from = &t->from;
    SVECTOR *b = &t->to;
    s32 part;

    r.vx = from->vx + (b->vx - from->vx) * (s16)t->time / (s16)t->duration;
    r.vy = from->vy + (b->vy - from->vy) * (s16)t->time / (s16)t->duration;
    r.vz = from->vz + (b->vz - from->vz) * (s16)t->time / (s16)t->duration;
    part = 0x1000 - ((s16)t->time << 12) / (s16)t->duration;
    t->time += gFrames;
    if ((s16)t->duration < (s16)t->time) {
        r.vx = t->to.vx;
        r.vy = t->to.vy;
        r.vz = t->to.vz;
        part = 0;
        taskFree(t);
    }
    actor->scale.vx = part;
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
