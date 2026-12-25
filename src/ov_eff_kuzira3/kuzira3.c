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
    EffectMsg *m = msg;
    s32 res;
    BattleChar *o;
    Actor *q;
    Whirl *t, *t2;
    s32 i, j, ang;
    BattleChar *o2;
    Actor *q2;

    switch (mode) {
    case EFC_TARGET_GURUGURU:
        i = 0;
        while (lookupTarget(i++) != 0) {
        }
        o = lookupTarget(gTimelineNow->target);
        if (o != 0) {
            t = taskAllocMust(0x30, whirlTask);
            ang = 0x1000 / i;
            t->time = 0;
            t->duration = m->u[2];
            t->target = o;
            q = o->actor;
            t->riseAccel = m->h[4] << 4;
            t->riseSpeed = m->h[5] << 6;
            t->speedZ = rsin(ang * gTimelineNow->target) << 4;
            t->speedX = rcos(ang * gTimelineNow->target) << 4;
            t->turn.vx = m->h[7];
            t->turn.vy = m->h[8];
            t->turn.vz = m->h[9];
            t->scaleTo = m->h[6];
            q->pos.vz = 0;
            q->pos.vy = 0;
            q->pos.vx = 0;
            actorStartMotion(q, 8, 0x20);
            t->frames = 0;
            whirlTask(t);
        }
        break;
    case EFC_TARGET_GURUGURU_RETURN:
        taskEndAllOf(whirlTask);
        j = 0;
        while ((o2 = lookupTarget(j++)) != 0) {
            t2 = taskAllocMust(0x30, returnTask);
            t2->time = 0;
            t2->duration = m->u[2];
            t2->target = o2;
            q2 = o2->actor;
            t2->x = q2->pos.vx >> 12;
            t2->y = q2->pos.vy >> 12;
            t2->z = q2->pos.vz >> 12;
            t2->turn.vx = q2->rot.vx;
            t2->turn.vy = q2->rot.vy;
            t2->turn.vz = q2->rot.vz;
            t2->scaleFrom = q2->scale.vx;
            returnTask(t2);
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
    MATRIX m4, m3;
    SVECTOR p, q;
    BattleChar *who;
    Actor *actor;
    s16 s;
    SVECTOR *a, *b;

    if (gFrames != 0) {
        who = whirl->target;
        actor = who->actor;
        charPlace(&m3, 3, 0);
        charPlace(&m4, 4, 0);
        p.vx = m3.t[0];
        p.vy = m3.t[1];
        p.vz = m3.t[2];
        q.vx = m4.t[0];
        q.vy = m4.t[1];
        q.vz = m4.t[2];
        u.vy = -ratan2(p.vz - (actor->pos.vz >> 12), p.vx - (actor->pos.vx >> 12)) - 0x400;
        u.vx = 0;
        u.vz = 0;
        if (whirl->duration != 0) {
            {
                b = &u;
                a = &whirl->turn;
                r.vx = a->vx + (b->vx - a->vx) * whirl->time / whirl->duration;
                r.vy = a->vy + (b->vy - a->vy) * whirl->time / whirl->duration;
                r.vz = a->vz + (b->vz - a->vz) * whirl->time / whirl->duration;
            }
            r.vx = actor->pos.vx >> 12;
            r.vy = actor->pos.vy >> 12;
            r.vz = actor->pos.vz >> 12;
            {
                b = &who->pos;
                a = &r;
                t.vx = a->vx + (b->vx - a->vx) * whirl->time / whirl->duration;
                t.vy = a->vy + (b->vy - a->vy) * whirl->time / whirl->duration;
                t.vz = a->vz + (b->vz - a->vz) * whirl->time / whirl->duration;
            }
            s = whirl->scaleFrom + (0x1000 - whirl->scaleFrom) * whirl->time / whirl->duration;
        }
        whirl->time += gFrames;
        if (whirl->duration < whirl->time) {
            s = 0x1000;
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
        actor->scale.vx = actor->scale.vy = actor->scale.vz = s;
    }
}

/* Whirl a character through the air: move and turn it each frame. */
void whirlTask(Whirl *whirl) {
    Actor *actor;
    s32 s, i;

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
            s = (whirl->scaleTo - 0x400) * whirl->time / whirl->duration + 0x400;
        }
        whirl->time += gFrames;
        if (whirl->duration < whirl->time) {
            s = 0x1000;
            taskFree(whirl);
        }
        actor->scale.vx = actor->scale.vy = actor->scale.vz = s;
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
