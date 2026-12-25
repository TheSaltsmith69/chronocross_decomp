#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_TARGET_GURUGURU = 0x100,          /* s gravirty, s velocity, s end_scale, s rot_x, s rot_y, s rot_z */
    EFC_TARGET_GURUGURU_RETURN = 0x101,
};

typedef struct {
    s16 time, duration;
    s32 riseAccel, riseSpeed, speedX, speedZ;
    SVECTOR turn;         /* 0x14 */
    s16 x, y, z, pad22, scaleTo, scaleFrom; /* 0x1C */
    BattleChar *target;   /* 0x28 */
    s16 frames;           /* 0x2C */
} Whirl;
typedef struct {
    u8 pad0[0x1A];
    s16 target;           /* 0x1A */
} TimelineTargets;

extern TimelineTargets *gTimelineNow;
extern u8 gEffectCommands[];
void returnTask(Whirl *);

void programStart(void);
void programFrame(void);
void whirlTask(Whirl *whirl);
void programEnd(void);

/* Effect entry: start, every frame, end and the commands of the effect's script. */
s32 programMain(s32 mode, EffectMsg *msg) {
    EffectMsg *message = msg;
    s32 res;
    BattleChar *targetWho;
    Actor *targetActor;
    Whirl *t, *whirl;
    s32 i, j, ang;
    BattleChar *targetWho2;
    Actor *targetActor2;

    switch (mode) {
    case EFC_TARGET_GURUGURU:
        i = 0;
        while (lookupTarget(i++) != 0) {
        }
        targetWho = lookupTarget(gTimelineNow->target);
        if (targetWho != 0) {
            t = taskAllocMust(0x30, whirlTask);
            ang = 0x1000 / i;
            t->time = 0;
            t->duration = message->u[2];
            t->target = targetWho;
            targetActor = targetWho->actor;
            t->riseAccel = message->h[4] << 4;
            t->riseSpeed = message->h[5] << 6;
            t->speedZ = rsin(ang * gTimelineNow->target) << 4;
            t->speedX = rcos(ang * gTimelineNow->target) << 4;
            t->turn.vx = message->h[7];
            t->turn.vy = message->h[8];
            t->turn.vz = message->h[9];
            t->scaleTo = message->h[6];
            targetActor->pos.vz = 0;
            targetActor->pos.vy = 0;
            targetActor->pos.vx = 0;
            actorStartMotion(targetActor, 8, 0x20);
            t->frames = 0;
            whirlTask(t);
        }
        break;
    case EFC_TARGET_GURUGURU_RETURN:
        taskEndAllOf(whirlTask);
        j = 0;
        while ((targetWho2 = lookupTarget(j++)) != 0) {
            whirl = taskAllocMust(0x30, returnTask);
            whirl->time = 0;
            whirl->duration = message->u[2];
            whirl->target = targetWho2;
            targetActor2 = targetWho2->actor;
            whirl->x = targetActor2->pos.vx >> 12;
            whirl->y = targetActor2->pos.vy >> 12;
            whirl->z = targetActor2->pos.vz >> 12;
            whirl->turn.vx = targetActor2->rot.vx;
            whirl->turn.vy = targetActor2->rot.vy;
            whirl->turn.vz = targetActor2->rot.vz;
            whirl->scaleFrom = targetActor2->scale.vx;
            returnTask(whirl);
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
        res = effectCommand(2, msg);
        break;
    default:
        res = effectCommand(mode, msg);
        break;
    }
    return res;
}

/* Start: add the commands and start the script. */
void programStart(void) {
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* Bring a character back to its place in the battle, turning it to where it looked from. */
void returnTask(Whirl *whirl) {
    SVECTOR r, t, u;
    MATRIX toMatrix, fromMatrix;
    SVECTOR fromPos, toPos;
    BattleChar *who;
    Actor *actor;
    s16 scale;
    SVECTOR *turn, *turnTo;

    if (gFrames != 0) {
        who = whirl->target;
        actor = who->actor;
        charPlace(&fromMatrix, 3, 0);
        charPlace(&toMatrix, 4, 0);
        fromPos.vx = fromMatrix.t[0];
        fromPos.vy = fromMatrix.t[1];
        fromPos.vz = fromMatrix.t[2];
        toPos.vx = toMatrix.t[0];
        toPos.vy = toMatrix.t[1];
        toPos.vz = toMatrix.t[2];
        u.vy = -ratan2(fromPos.vz - (actor->pos.vz >> 12), fromPos.vx - (actor->pos.vx >> 12)) - 0x400;
        u.vx = 0;
        u.vz = 0;
        if (whirl->duration != 0) {
            {
                turnTo = &u;
                turn = &whirl->turn;
                r.vx = turn->vx + (turnTo->vx - turn->vx) * whirl->time / whirl->duration;
                r.vy = turn->vy + (turnTo->vy - turn->vy) * whirl->time / whirl->duration;
                r.vz = turn->vz + (turnTo->vz - turn->vz) * whirl->time / whirl->duration;
            }
            r.vx = actor->pos.vx >> 12;
            r.vy = actor->pos.vy >> 12;
            r.vz = actor->pos.vz >> 12;
            {
                turnTo = &who->pos;
                turn = &r;
                t.vx = turn->vx + (turnTo->vx - turn->vx) * whirl->time / whirl->duration;
                t.vy = turn->vy + (turnTo->vy - turn->vy) * whirl->time / whirl->duration;
                t.vz = turn->vz + (turnTo->vz - turn->vz) * whirl->time / whirl->duration;
            }
            scale = whirl->scaleFrom + (0x1000 - whirl->scaleFrom) * whirl->time / whirl->duration;
        }
        whirl->time += gFrames;
        if (whirl->duration < whirl->time) {
            scale = 0x1000;
            r = u;
            t = who->pos;
            taskFree(whirl);
        }
        actor->pos.vx = t.vx << 12;
        actor->pos.vy = t.vy << 12;
        actor->pos.vz = t.vz << 12;
        actor->rot.vx = r.vx;
        actor->rot.vy = r.vy;
        actor->rot.vz = r.vz;
        actor->scale.vx = actor->scale.vy = actor->scale.vz = scale;
    }
}

/* Whirl a character through the air: move and turn it each frame. */
void whirlTask(Whirl *whirl) {
    Actor *actor;
    s32 scale, i;

    if (gFrames != 0) {
        actor = whirl->target->actor;
        if (whirl->frames != 0) {
            actorUpdateMotion(actor);
            actorBoneMatrices(actor);
            actorWorldMatrices(actor);
            actorClearFlags(actor, ACTOR_HIDDEN);
        }
        whirl->frames++;
        if (whirl->duration != 0) {
            scale = (whirl->scaleTo - 0x400) * whirl->time / whirl->duration + 0x400;
        }
        whirl->time += gFrames;
        if (whirl->duration < whirl->time) {
            scale = 0x1000;
            taskFree(whirl);
        }
        actor->scale.vx = actor->scale.vy = actor->scale.vz = scale;
        for (i = 0; i != gFrames; i++) {
            actor->pos.vy -= whirl->riseSpeed;
            whirl->riseSpeed += whirl->riseAccel;
            actor->pos.vx += whirl->speedX;
            actor->pos.vz += whirl->speedZ;
            actor->rot.vx += whirl->turn.vx;
            actor->rot.vy += whirl->turn.vy;
            actor->rot.vz += whirl->turn.vz;
        }
    }
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
