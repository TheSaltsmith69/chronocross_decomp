#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_CASTER_MOTION = 0x100,     /* s motion_num */
    EFC_TARGET_HAKIDASI = 0x101,   /* s target_speed */
};

typedef struct {
    u16 time, duration;
    BattleChar *target;
    u16 speed;            /* 0x08 */
} StepOut;
typedef struct {
    u8 pad0[0x1A];
    s16 target, parentTarget;      /* 0x1A */
} TimelineTargets;
typedef struct {
    s32 m[8];
} MatrixWords;

extern TimelineTargets *gTimelineNow;
extern u8 gEffectCommands[];

void stepOutTask(StepOut *step);
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;
    BattleChar *who;
    Actor *k, *actor;
    StepOut *t;

    switch (mode) {
    case EFC_TARGET_HAKIDASI:
        who = lookupCaster(0);
        k = who->actor;
        who = lookupTarget(gTimelineNow->target);
        if (who != 0) {
            actor = who->actor;
            t = taskAllocMust(0xC, stepOutTask);
            t->time = 0;
            t->duration = msg->u[2];
            t->target = who;
            t->speed = msg->u[4];
            actor->pos.vx = k->pos.vx;
            actor->pos.vy = k->pos.vy;
            actor->pos.vz = k->pos.vz;
            actor->rot.vx = k->rot.vx;
            actor->rot.vy = k->rot.vy;
            actor->rot.vz = k->rot.vz;
        }
        break;
    case EFC_CASTER_MOTION:
        {
        BattleChar *b = lookupCaster(msg->h[5]);

        if (b != 0) {
            actorStartMotion(b->actor, msg->h[4], 0x20);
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
        ret = effectCommand(2, msg);
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

/* A character steps forward out of the dark. */
void stepOutTask(StepOut *step) {
    SVECTOR v;
    MATRIX matrix;
    Actor *actor = step->target->actor;
    s32 k;
    u16 h;

    v.vx = 0;
    v.vy = 0;
    v.vz = step->speed;
    RotMatrix(&actor->rot, &matrix);
    ApplyMatrixSV(&matrix, &v, &v);
    actor->pos.vx += (v.vx << 8) * gFrames;
    actor->pos.vz += (v.vz << 8) * gFrames;
    step->time += gFrames;
    if ((s16)step->time > (s16)step->duration) {
        scriptStart(actor, 3, 0);
        actor->flags &= 0xFFFE;
        taskFree(step);
    } else {
        s32 t = ((s16)step->time << 7) / (s16)step->duration;
        h = actor->clut;
        actor->color.r = t;
        actor->color.g = t;
        actor->color.b = t;
        actorUpdateMotion(actor);
        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        actor->flags &= 0xFFFE;
        actorSetFlags(actor, ACTOR_TRANSLUCENT);
        actor->clut = h;
        {
            u16 g = actor->tpage;
            actorSetTexture(actor, 1, 1, (g & 0xF) << 6, (g << 4) & 0x100);
        }
        actorDraw(actor, gOt);
        k = 0x3D40;
        if (!((step->target->flags >> 10) & 1)) {
            k = 0x3CC0;
        }
        actor->whiteClut = k;
        actor->clut = k;
        actorSetFlags(actor, ACTOR_TRANSLUCENT);
        {
            u16 g = actor->tpage;
            actorSetTexture(actor, 1, 2, (g & 0xF) << 6, (g << 4) & 0x100);
        }
        actorDraw(actor, gOt);
        {
            u16 g = actor->tpage;
            actorSetTexture(actor, 1, 0, (g & 0xF) << 6, (g << 4) & 0x100);
        }
        actorClearFlags(actor, ACTOR_TRANSLUCENT);
        actor->clut = h;
        actor->flags |= 1;
    }
}

/* Start: add the commands and start the script. */
void programStart(void) {
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* End: put the targets back in their places. */
void programEnd(void) {
    MatrixWords b, placeWords;
    SVECTOR v, w;
    BattleChar *target;
    Actor *actor;
    s32 i;
    toolsRemoveCommands(gEffectCommands);
    charPlace((MATRIX *)&placeWords, 3, 0);
    charPlace((MATRIX *)&b, 4, 0);
    v.vx = 0;
    v.vy = 0;
    v.vz = 0;
    w.vx = b.m[5];
    w.vy = b.m[6];
    w.vz = b.m[7];
    i = 0;
    while ((target = lookupTarget(i++)) != 0) {
        actor = target->actor;
        actor->rot.vy = 0xC00;
        actor->pos.vx = target->pos.vx << 12;
        actor->pos.vy = target->pos.vy << 12;
        actor->pos.vz = target->pos.vz << 12;
    }
}
