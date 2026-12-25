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
    EffectMsg *m = msg;
    s32 res;
    MATRIX e;
    SVECTOR p;
    BattleChar *o, *o2;
    Actor *q, *q2;
    Whirl *t, *t2;
    s32 i, j;

    switch (mode) {
    case EFC_TARGET_GURUGURU:
        charPlace(&e, 0x1A, 0);
        p.vx = e.t[0];
        p.vy = e.t[1];
        p.vz = e.t[2];
        i = 0;
        while ((o = lookupTarget(i++)) != 0) {
            t = taskAllocMust(0x30, whirlTask);
            t->time = 0;
            t->duration = m->u[2];
            t->scaleFrom = 0x1000;
            t->target = o;
            t->scaleTo = 0x200;
            q = o->actor;
            t->x = p.vx;
            t->y = p.vy;
            t->z = p.vz;
            t->angle = ratan2((q->pos.vz >> 12) - p.vz, (q->pos.vx >> 12) - p.vx);
            t->radius = SquareRoot0((q->pos.vz >> 12) * (q->pos.vz >> 12) + (q->pos.vx >> 12) * (q->pos.vx >> 12));
            t->angleSpeed = -m->h[4];
            t->angleSpeed = -m->h[12] * i;
            t->angleAccel = -m->h[5];
            t->riseAccel = m->h[6];
            t->riseSpeed = m->h[7];
            t->rot.vx = m->h[8];
            t->rot.vy = m->h[9];
            t->rot.vz = m->h[10];
            actorStartMotion(q, 8, m->h[11]);
            whirlTask(t);
        }
        break;
    case EFC_TARGET_GURUGURU_RETURN:
        j = 0;
        while ((o2 = lookupTarget(j++)) != 0) {
            t2 = taskAllocMust(0x30, returnTask);
            t2->time = 0;
            t2->duration = m->u[2];
            t2->scaleFrom = 0x200;
            t2->target = o2;
            t2->scaleTo = 0x1000;
            q2 = o2->actor;
            t2->x = q2->pos.vx >> 12;
            t2->y = q2->pos.vy >> 12;
            t2->z = q2->pos.vz >> 12;
            t2->rot.vx = q2->rot.vx;
            t2->rot.vy = q2->rot.vy;
            t2->rot.vz = q2->rot.vz;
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
    MATRIX m1, m0;
    SVECTOR a, b;
    Actor *actor;
    BattleChar *who;
    SVECTOR *q, *r;

    if (gFrames != 0) {
        who = whirl->target;
        actor = who->actor;
        charPlace(&m0, 3, 0);
        charPlace(&m1, 4, 0);
        a.vx = m0.t[0];
        a.vy = m0.t[1];
        a.vz = m0.t[2];
        b.vx = m1.t[0];
        b.vy = m1.t[1];
        b.vz = m1.t[2];
        rot.vy = -ratan2(a.vz - (actor->pos.vz >> 12), a.vx - (actor->pos.vx >> 12)) - 0x400;
        rot.vx = 0;
        rot.vz = 0;
        if (whirl->duration != 0) {
        q = &whirl->rot;
        r = &rot;
        cur.vx = q->vx + (r->vx - q->vx) * whirl->time / whirl->duration;
        cur.vy = q->vy + (r->vy - q->vy) * whirl->time / whirl->duration;
        cur.vz = q->vz + (r->vz - q->vz) * whirl->time / whirl->duration;
        cur.vx = actor->pos.vx >> 12;
        cur.vy = actor->pos.vy >> 12;
        cur.vz = actor->pos.vz >> 12;
        q = &cur;
        r = &who->pos;
        pos.vx = q->vx + (r->vx - q->vx) * whirl->time / whirl->duration;
        pos.vy = q->vy + (r->vy - q->vy) * whirl->time / whirl->duration;
        pos.vz = q->vz + (r->vz - q->vz) * whirl->time / whirl->duration;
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
