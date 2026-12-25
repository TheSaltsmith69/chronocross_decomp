#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_TARGET_GURUGURU = 0x100,          /* s kaiten_vec, s kaiten_gra, s gravity, s velocity, s rot_x, s rot_y, s
                                             rot_z, s motion_speed, s kaiten_vec_zurasi */
    EFC_TARGET_GURUGURU_RETURN = 0x101,
};

typedef struct {
    s16 time, duration, scaleFrom, scaleTo, angle, angleSpeed, angleAccel, padE;
    s32 riseAccel, riseSpeed, radius; /* 0x10 */
    s16 x, y, z, pad22; /* 0x1C */
    SVECTOR rot;
    BattleChar *target;   /* 0x2C */
} Whirl;

extern u8 gEffectCommands[];

void programStart(void);
void programFrame(void);
void returnTask(Whirl *whirl);
void whirlTask(Whirl *whirl);
void programEnd(void);

/* Effect entry: start, every frame, end and the commands of the effect's script. */
s32 programMain(s32 mode, EffectMsg *msg) {
    EffectMsg *message = msg;
    s32 res;
    MATRIX placeMatrix;
    SVECTOR from;
    BattleChar *targetWho, *targetWho2;
    Actor *targetActor, *targetActor2;
    Whirl *t, *whirl;
    s32 i, j;

    switch (mode) {
    case EFC_TARGET_GURUGURU:
        charPlace(&placeMatrix, 0x1A, 0);
        from.vx = placeMatrix.t[0];
        from.vy = placeMatrix.t[1];
        from.vz = placeMatrix.t[2];
        i = 0;
        while ((targetWho = lookupTarget(i++)) != 0) {
            t = taskAllocMust(0x30, whirlTask);
            t->time = 0;
            t->duration = message->u[2];
            t->scaleFrom = 0x1000;
            t->target = targetWho;
            t->scaleTo = 0x200;
            targetActor = targetWho->actor;
            t->x = from.vx;
            t->y = from.vy;
            t->z = from.vz;
            t->angle = ratan2((targetActor->pos.vz >> 12) - from.vz, (targetActor->pos.vx >> 12) - from.vx);
            t->radius = SquareRoot0((targetActor->pos.vz >> 12) * (targetActor->pos.vz >> 12) + (targetActor->pos.vx >> 12) * (targetActor->pos.vx >> 12));
            t->angleSpeed = -message->h[4];
            t->angleSpeed = -message->h[12] * i;
            t->angleAccel = -message->h[5];
            t->riseAccel = message->h[6];
            t->riseSpeed = message->h[7];
            t->rot.vx = message->h[8];
            t->rot.vy = message->h[9];
            t->rot.vz = message->h[10];
            actorStartMotion(targetActor, 8, message->h[11]);
            whirlTask(t);
        }
        break;
    case EFC_TARGET_GURUGURU_RETURN:
        j = 0;
        while ((targetWho2 = lookupTarget(j++)) != 0) {
            whirl = taskAllocMust(0x30, returnTask);
            whirl->time = 0;
            whirl->duration = message->u[2];
            whirl->scaleFrom = 0x200;
            whirl->target = targetWho2;
            whirl->scaleTo = 0x1000;
            targetActor2 = targetWho2->actor;
            whirl->x = targetActor2->pos.vx >> 12;
            whirl->y = targetActor2->pos.vy >> 12;
            whirl->z = targetActor2->pos.vz >> 12;
            whirl->rot.vx = targetActor2->rot.vx;
            whirl->rot.vy = targetActor2->rot.vy;
            whirl->rot.vz = targetActor2->rot.vz;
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

/* Start: add the commands, get memory for the trails, start the script and let all casters play the script "main", if
 * there is one. */
void programStart(void) {
    BattleChar *caster;
    s32 i;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    trailsAlloc(1);
    trailsClear();
    if (resourceFind(0x1A, 0x6E69616D) != 0) { /* "main" */
        i = 0;
        while ((caster = lookupCaster(i)) != 0) {
            caster->motion = 0x80;
            scriptStart(caster->actor, 0x80, caster->partner);
            i++;
        }
    }
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* Bring a character back to its place in the battle, turning it to where it looked from. */
void returnTask(Whirl *whirl) {
    SVECTOR cur, pos, rot;
    MATRIX toMatrix, fromMatrix;
    SVECTOR fromPos, toPos;
    Actor *actor;
    BattleChar *who;
    SVECTOR *turnRot, *r;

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
        rot.vy = -ratan2(fromPos.vz - (actor->pos.vz >> 12), fromPos.vx - (actor->pos.vx >> 12)) - 0x400;
        rot.vx = 0;
        rot.vz = 0;
        if (whirl->duration != 0) {
        turnRot = &whirl->rot;
        r = &rot;
        cur.vx = turnRot->vx + (r->vx - turnRot->vx) * whirl->time / whirl->duration;
        cur.vy = turnRot->vy + (r->vy - turnRot->vy) * whirl->time / whirl->duration;
        cur.vz = turnRot->vz + (r->vz - turnRot->vz) * whirl->time / whirl->duration;
        cur.vx = actor->pos.vx >> 12;
        cur.vy = actor->pos.vy >> 12;
        cur.vz = actor->pos.vz >> 12;
        turnRot = &cur;
        r = &who->pos;
        pos.vx = turnRot->vx + (r->vx - turnRot->vx) * whirl->time / whirl->duration;
        pos.vy = turnRot->vy + (r->vy - turnRot->vy) * whirl->time / whirl->duration;
        pos.vz = turnRot->vz + (r->vz - turnRot->vz) * whirl->time / whirl->duration;
        }
        whirl->time += gFrames;
        if (whirl->time > whirl->duration) {
            cur = rot;
            pos = who->pos;
            taskFree(whirl);
        }
        actor->pos.vx = pos.vx << 12;
        actor->pos.vy = pos.vy << 12;
        actor->pos.vz = pos.vz << 12;
        actor->rot.vy = cur.vy;
        actor->rot.vx = actor->rot.vz = 0;
    }
}

/* Orbit task: shrink the radius over the task's lifetime, spin and sink the model for
 * each elapsed tick, then place it on the circle around (cx, cz).
 * Note: with dur == 0 and the task still alive, the original uses r unset (stale $s2). */
void whirlTask(Whirl *whirl) {
    Actor *actor;
    s32 r;
    s32 i;
    s16 n;

    if (gFrames != 0) {
        actor = whirl->target->actor;
        if (whirl->duration != 0) {
            r = whirl->radius - whirl->radius * whirl->time / whirl->duration;
        }
        whirl->time += gFrames;
        if (whirl->duration < whirl->time) {
            r = 0;
            taskFree(whirl);
        }
        n = gFrames;
        for (i = 0; i != n; i++) {
            whirl->angle += whirl->angleSpeed >> 4;
            whirl->angleSpeed += whirl->angleAccel;
            actor->pos.vy -= whirl->riseSpeed << 6;
            whirl->riseSpeed += whirl->riseAccel;
            actor->rot.vx += whirl->rot.vx;
            actor->rot.vy += whirl->rot.vy;
            actor->rot.vz += whirl->rot.vz;
        }
        actor->pos.vx = r * rcos(whirl->angle);
        actor->pos.vx += whirl->x << 12;
        actor->pos.vz = r * rsin(whirl->angle);
        actor->pos.vz += whirl->z << 12;
    }
}

/* End: take the commands away and give back the memory of the trails. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    trailsFree();
}
