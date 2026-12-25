#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_KAMEGESI = 0x100,
};

typedef struct {
    u16 time, duration;
    BattleChar *target;
} SoulFade;
typedef struct {
    s16 time, duration;
    BattleChar *target;
} SoulRise;

extern u8 gEffectCommands[];

void programStart(void);
void programFrame(void);
void soulRiseTask(SoulRise *t);
void soulFadeTask(SoulFade *t);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;
    BattleChar *who;
    SoulFade *t;

    switch (mode) {
    case EFC_KAMEGESI:
        who = lookupTarget(0);
        t = taskAllocMust(8, soulFadeTask);
        t->time = 0;
        t->duration = msg->u[2];
        t->target = who;
        break;
    case 0x59:
        lookupTarget(0)->actor->loop = 0;
        ret = effectCommand(0x59, msg);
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

/* Start: add the commands, start the script and give the target the signal 8. */
void programStart(void) {
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    lookupTarget(0)->actor->signal = 8;
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* The ghost rises. Never happens: see soulFadeTask. */
void soulRiseTask(SoulRise *t) {
    Actor *actor = t->target->actor;
    u16 clut, palette, n;

    t->time += gFrames;
    if (t->duration < t->time) {
        taskSetFunc(t, soulRiseTask);
        taskFree(t);
        actor->pos.vy = 0;
    } else {
        clut = actor->clut;
        actor->pos.vy -= 0x4000;
        actorUpdateMotion(actor);
        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        actor->flags &= ~1;
        actorSetFlags(actor, ACTOR_TRANSLUCENT);
        n = actor->tpage;
        actorSetTexture(actor, 1, 1, (n & 0xF) << 6, (n << 4) & 0x100);
        actorDraw(actor, gOt);
        palette = 0x3D40;
        if (!((t->target->flags >> 10) & 1)) {
            palette = 0x3CC0;
        }
        actor->whiteClut = palette;
        actor->clut = palette;
        actorSetFlags(actor, ACTOR_TRANSLUCENT);
        n = actor->tpage;
        actorSetTexture(actor, 1, 2, (n & 0xF) << 6, (n << 4) & 0x100);
        actorDraw(actor, gOt);
        actorClearFlags(actor, ACTOR_TRANSLUCENT);
        actor->clut = clut;
        actor->flags |= 1;
    }
}

/* Draw the target as a see-through ghost that gets darker. Then soulRiseTask was to follow, but the task is ended,
 * too, so that never happens. */
void soulFadeTask(SoulFade *t) {
    Actor *actor = t->target->actor;
    s32 turnBy;
    u16 clut, palette, n;

    t->time += gFrames;
    if ((s16)t->duration < (s16)t->time) {
        taskSetFunc(t, soulRiseTask);
        taskFree(t);
    } else {
        clut = actor->clut;
        turnBy = (s16)t->time * 128 / (s16)t->duration;
        turnBy = -turnBy;
        turnBy += 0x80;
        actor->color.r = turnBy;
        actor->color.g = turnBy;
        actor->color.b = turnBy;
        actorUpdateMotion(actor);
        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        actor->flags &= ~1;
        actorSetFlags(actor, ACTOR_TRANSLUCENT);
        n = actor->tpage;
        actorSetTexture(actor, 1, 1, (n & 0xF) << 6, (n << 4) & 0x100);
        actorDraw(actor, gOt);
        palette = 0x3D40;
        if (!((t->target->flags >> 10) & 1)) {
            palette = 0x3CC0;
        }
        actor->whiteClut = palette;
        actor->clut = palette;
        actorSetFlags(actor, ACTOR_TRANSLUCENT);
        n = actor->tpage;
        actorSetTexture(actor, 1, 2, (n & 0xF) << 6, (n << 4) & 0x100);
        actorDraw(actor, gOt);
        actorClearFlags(actor, ACTOR_TRANSLUCENT);
        actor->clut = clut;
        actor->flags |= 1;
    }
}

/* End: clear flag 2 of the target. */
void programEnd(void) {
    BattleChar *target;

    target = lookupTarget(0);
    target->flags = (s32) (target->flags & ~2);
    toolsRemoveCommands(gEffectCommands);
}
