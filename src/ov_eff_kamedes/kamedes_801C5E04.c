#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C62B4, see
 * docs/effect_commands.md). */
enum {
    EFC_KAMEGESI = 0x100,
};

typedef struct {
    u16 h0, h2;
    BattleChar *w4;
} Tk;
typedef struct {
    Actor *m;
    s16 h4, h6, h8, hA, hC, hE, h10, h12;
    u32 w14;
    u16 h18;
    u8 b1A, b1B;
} Ac;
typedef struct {
    s16 h0, h2;
    Ac *w4;
} Tk2;

extern u8 D_801C62B4[];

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
        t->h0 = 0;
        t->h2 = a->u[2];
        t->w4 = ac;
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
    toolsAddCommands(D_801C62B4);
    effectScriptStart();
    lookupTarget(0)->actor->h146 = 8;
}

void programFrame(void) {
}

/* The ghost rises. Never happens: see soulFadeTask. */
void soulRiseTask(Tk2 *t) {
    Actor *k = t->w4->m;
    u16 sv, c, n;

    t->h0 += D_1F800010;
    if (t->h2 < t->h0) {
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
        actorDraw(k, D_8007EE0C);
        c = 0x3D40;
        if (!((t->w4->w14 >> 10) & 1)) {
            c = 0x3CC0;
        }
        k->whiteClut = c;
        k->clut = c;
        actorSetFlags(k, ACTOR_TRANSLUCENT);
        n = k->tpage;
        actorSetTexture(k, 1, 2, (n & 0xF) << 6, (n << 4) & 0x100);
        actorDraw(k, D_8007EE0C);
        actorClearFlags(k, ACTOR_TRANSLUCENT);
        k->clut = sv;
        k->flags |= 1;
    }
}

/* Draw the target as a see-through ghost that gets darker. Then soulRiseTask was to follow, but the task is ended,
 * too, so that never happens. */
void soulFadeTask(Tk *t) {
    Actor *k = t->w4->actor;
    s32 q;
    u16 sv, c, n;

    t->h0 += D_1F800010;
    if ((s16)t->h2 < (s16)t->h0) {
        taskSetFunc(t, soulRiseTask);
        taskFree(t);
    } else {
        sv = k->clut;
        q = (s16)t->h0 * 128 / (s16)t->h2;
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
        actorDraw(k, D_8007EE0C);
        c = 0x3D40;
        if (!((t->w4->w14 >> 10) & 1)) {
            c = 0x3CC0;
        }
        k->whiteClut = c;
        k->clut = c;
        actorSetFlags(k, ACTOR_TRANSLUCENT);
        n = k->tpage;
        actorSetTexture(k, 1, 2, (n & 0xF) << 6, (n << 4) & 0x100);
        actorDraw(k, D_8007EE0C);
        actorClearFlags(k, ACTOR_TRANSLUCENT);
        k->clut = sv;
        k->flags |= 1;
    }
}

void programEnd(void) {
    BattleChar *temp_v0;

    temp_v0 = lookupTarget(0);
    temp_v0->w14 = (s32) (temp_v0->w14 & ~2);
    toolsRemoveCommands(D_801C62B4);
}
