#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_KAMEGESI = 0x100,
};

typedef struct {
    u16 time, duration;
    BattleChar *target;
} Tk;
typedef struct {
    s16 time, duration;
    BattleChar *target;
} Tk2;

extern u8 gEffectCommands[];

void programStart(void);
void programFrame(void);
void soulRiseTask(Tk2 *t);
void soulFadeTask(Tk *t);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *a) {
    s32 ret;
    BattleChar *ac;
    Tk *t;

    switch (mode) {
    case EFC_KAMEGESI:
        ac = lookupTarget(0);
        t = taskAllocMust(8, soulFadeTask);
        t->time = 0;
        t->duration = a->u[2];
        t->target = ac;
        break;
    case 0x59:
        lookupTarget(0)->actor->loop = 0;
        ret = effectCommand(0x59, a);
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

void programStart(void) {
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    lookupTarget(0)->actor->signal = 8;
}

void programFrame(void) {
}

/* The ghost rises. Never happens: see soulFadeTask. */
void soulRiseTask(Tk2 *t) {
    Actor *k = t->target->actor;
    u16 sv, c, n;

    t->time += gFrames;
    if (t->duration < t->time) {
        taskSetFunc(t, soulRiseTask);
        taskFree(t);
        k->pos.vy = 0;
    } else {
        sv = k->clut;
        k->pos.vy -= 0x4000;
        actorUpdateMotion(k);
        actorBoneMatrices(k);
        actorWorldMatrices(k);
        k->flags &= ~1;
        actorSetFlags(k, ACTOR_TRANSLUCENT);
        n = k->tpage;
        actorSetTexture(k, 1, 1, (n & 0xF) << 6, (n << 4) & 0x100);
        actorDraw(k, gOt);
        c = 0x3D40;
        if (!((t->target->flags >> 10) & 1)) {
            c = 0x3CC0;
        }
        k->whiteClut = c;
        k->clut = c;
        actorSetFlags(k, ACTOR_TRANSLUCENT);
        n = k->tpage;
        actorSetTexture(k, 1, 2, (n & 0xF) << 6, (n << 4) & 0x100);
        actorDraw(k, gOt);
        actorClearFlags(k, ACTOR_TRANSLUCENT);
        k->clut = sv;
        k->flags |= 1;
    }
}

/* Draw the target as a see-through ghost that gets darker. Then soulRiseTask was to follow, but the task is ended,
 * too, so that never happens. */
void soulFadeTask(Tk *t) {
    Actor *k = t->target->actor;
    s32 q;
    u16 sv, c, n;

    t->time += gFrames;
    if ((s16)t->duration < (s16)t->time) {
        taskSetFunc(t, soulRiseTask);
        taskFree(t);
    } else {
        sv = k->clut;
        q = (s16)t->time * 128 / (s16)t->duration;
        q = -q;
        q += 0x80;
        k->color.r = q;
        k->color.g = q;
        k->color.b = q;
        actorUpdateMotion(k);
        actorBoneMatrices(k);
        actorWorldMatrices(k);
        k->flags &= ~1;
        actorSetFlags(k, ACTOR_TRANSLUCENT);
        n = k->tpage;
        actorSetTexture(k, 1, 1, (n & 0xF) << 6, (n << 4) & 0x100);
        actorDraw(k, gOt);
        c = 0x3D40;
        if (!((t->target->flags >> 10) & 1)) {
            c = 0x3CC0;
        }
        k->whiteClut = c;
        k->clut = c;
        actorSetFlags(k, ACTOR_TRANSLUCENT);
        n = k->tpage;
        actorSetTexture(k, 1, 2, (n & 0xF) << 6, (n << 4) & 0x100);
        actorDraw(k, gOt);
        actorClearFlags(k, ACTOR_TRANSLUCENT);
        k->clut = sv;
        k->flags |= 1;
    }
}

void programEnd(void) {
    BattleChar *temp_v0;

    temp_v0 = lookupTarget(0);
    temp_v0->flags = (s32) (temp_v0->flags & ~2);
    toolsRemoveCommands(gEffectCommands);
}
