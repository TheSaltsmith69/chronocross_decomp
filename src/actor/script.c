#include "battle.h"
#include "game.h"
#include "actor/actor_parts.h"

/* The scripts of characters. */

extern s16 gScriptSharedVars[];                /* variables that all scripts share */

/* A point of a smooth curve near three points (a B-spline): t = 0: halfway from p[0] to p[1], 0x1000: halfway from p[1] to p[2]. */
void curveMiddlePoint(s32 t, SVECTOR *p, SVECTOR *out) {
    s32 rest = 0x1000 - t;
    s32 a = (rest * rest * 8) >> 12;
    s32 b = ((rest * t) >> 8) + 0x8000;
    s32 c = (t * t * 8) >> 12;

    out->vx = (p[0].vx * a + p[1].vx * b + p[2].vx * c) >> 16;
    out->vy = (p[0].vy * a + p[1].vy * b + p[2].vy * c) >> 16;
    out->vz = (p[0].vz * a + p[1].vz * b + p[2].vz * c) >> 16;
}

#define SHORT_ANGLE(d)                  \
    if (__builtin_abs(d) >= 0x800) {    \
        if (d < 0) {                    \
            d += 0x1000;                \
        } else if (d > 0) {             \
            d -= 0x1000;                \
        }                               \
    }

/* How far to turn from a to b, the short way round. */
void rotDifference(SVECTOR *a, SVECTOR *b, SVECTOR *d) {
    d->vx = b->vx - a->vx;
    d->vy = b->vy - a->vy;
    d->vz = b->vz - a->vz;
    SHORT_ANGLE(d->vx)
    SHORT_ANGLE(d->vy)
    SHORT_ANGLE(d->vz)
}

/* A variable of the character's script, 0x80: one that all share: its value, ... */
s16 scriptGetVar(Actor *a, s32 n) {
    if (!(n & 0x80)) {
        return a->vars[n & 0x7F];
    }
    return gScriptSharedVars[n & 0x7F];
}

/* ... where it is. */
s16 *scriptVar(Actor *a, s32 n) {
    if (!(n & 0x80)) {
        return &a->vars[n & 0x7F];
    }
    return &gScriptSharedVars[n & 0x7F];
}

/* What its file has before the scripts. */
u8 *actorGetFileHead(Actor *a) {
    return ((u8 **)a->scripts)[1];
}

/* Direction and distance from a to b: on the ground, ... */
void dirAndDistGround(VECTOR *a, VECTOR *b, VECTOR *dir, s32 *dist) {
    VECTOR d;

    d.vx = (b->vx - a->vx) >> 12;
    d.vz = (b->vz - a->vz) >> 12;
    d.vy = 0;
    *dist = SquareRoot0(d.vx * d.vx + d.vz * d.vz);
    VectorNormal(&d, dir);
}

/* ... with the height, ... */
void dirAndDist(VECTOR *a, VECTOR *b, VECTOR *dir, s32 *dist) {
    VECTOR d;

    d.vx = (b->vx - a->vx) >> 12;
    d.vz = (b->vz - a->vz) >> 12;
    d.vy = (b->vy - a->vy) >> 12;
    *dist = SquareRoot0(d.vx * d.vx + d.vy * d.vy + d.vz * d.vz);
    VectorNormal(&d, dir);
}

/* ... until this point of a touches b. */
void dirAndDistToTouch(Actor *a, Actor *b, VECTOR *dir, s32 *dist, s16 point) {
    VECTOR p, q;
    s32 r, t;

    dirAndDistGround(&a->pos, &b->pos, dir, dist);
    actorGetPointPos(a, point, &p);
    actorGetPointPos(b, POINT_HIT, &q);
    p.vx -= a->pos.vx >> 12;
    p.vz -= a->pos.vz >> 12;
    p.vy = 0;
    t = p.vx * p.vx + p.vz * p.vz;
    q.vx -= b->pos.vx >> 12;
    q.vz -= b->pos.vz >> 12;
    q.vy = 0;
    r = SquareRoot0(t);
    r += SquareRoot0(q.vx * q.vx + q.vz * q.vz);
    *dist -= r;
}

/* Where a has to go for that. */
void actorPlaceToTouch(Actor *a, Actor *b, VECTOR *pos, s16 point) {
    VECTOR dir;
    s32 dist;

    dirAndDistToTouch(a, b, &dir, &dist, point);
    pos->vx = a->pos.vx + dir.vx * dist;
    pos->vy = a->pos.vy + dir.vy * dist;
    pos->vz = a->pos.vz + dir.vz * dist;
}

/* The middle of a character, or that of a side of the box around it. */
void actorGetSidePos(Actor *a, u32 side, VECTOR *pos) {
    SVECTOR v;
    MATRIX m;
    VECTOR r;

    switch (side) {
    case 0:
        v.vx = 0;
        v.vy = 0;
        v.vz = 0;
        break;
    case 1:
        v.vx = a->max.vx;
        v.vy = 0;
        v.vz = 0;
        break;
    case 2:
        v.vx = a->min.vx;
        v.vy = 0;
        v.vz = 0;
        break;
    case 3:
        v.vx = 0;
        v.vy = 0;
        v.vz = a->min.vz;
        break;
    case 4:
        v.vx = 0;
        v.vy = 0;
        v.vz = a->max.vz;
        break;
    }
    RotMatrix(&a->rot, &m);
    m.t[0] = m.t[1] = m.t[2] = 0;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    gte_ldv0(&v);
    gte_rt();
    gte_stlvnl(&r);
    pos->vx = a->pos.vx + (r.vx << 12);
    pos->vy = a->pos.vy + (r.vy << 12);
    pos->vz = a->pos.vz + (r.vz << 12);
}

/* A point of an oval on the ground that is turned. */
void ovalPoint(s32 rx, s32 rz, s32 turn, s32 angle, VECTOR *pos) {
    pos->vx = rx * (rcos(turn) * rcos(angle) >> 12) - rz * (rsin(turn) * rsin(angle) >> 12);
    pos->vz = rx * (rsin(turn) * rcos(angle) >> 12) + rz * (rcos(turn) * rsin(angle) >> 12);
    pos->vy = 0;
}

/* More scripts for a character, ... */
void scriptSetMore(Actor *a, void *scripts) {
    offsetsToPointers(scripts);
    a->moreScripts = scripts;
}

/* ... only its own. */
void scriptClearMore(Actor *a) {
    a->moreScripts = NULL;
}

typedef s32 (*ScriptCommand)(Actor *);

extern ScriptCommand gActorCommands[];      /* the commands: from 0x32 on those of ov_battle/actor_commands.c */
extern s16 *gUnusedSwitch[];               /* the last SWITCH command; nothing reads it */

#define FRAMES (*(s16 *)0x1F800010)     /* gFrames */

/* Generators of particles that a script starts at a point of the character. */
#define GEN_FOLLOWS 0x80                /* it goes with the character */
typedef struct {
    ACTOR_TASK;
    u8 how;                             /* 0x10: the angles: 0: as they are, 1: added to those of the character, 2: of the bone; GEN_FOLLOWS */
    u8 point;
    s16 time;                           /* 0x12: frames left, 0: no end */
    s16 rx, ry, rz;
    s16 x, y, z;                        /* 0x1A: added to the place */
    MATRIX m;                           /* 0x20 */
} GenTask;

/* The arguments of SET EFFECT. */
typedef struct {
    s16 code;
    u8 how, pad3;
    union {
        s16 h;
        u8 b;
    } point;
    s16 name[2];                        /* of the generators, four letters */
    s16 x, y, z;
    s16 rx, ry, rz;
} SetEffectArgs;

/* Start a script of a character. file: from 0x80 on one of those from scriptSetMore. For the developers it was
 * Kz_anmseqSetNubmer (or Number: the message may have a typo). */
void scriptStart(Actor *a, s32 file, s32 number) {
    s32 n = file;
    s32 *p;
    s32 base, off;

    if (file < 0x80) {
        p = a->scripts;
    } else {
        p = a->moreScripts;
        file &= 0x7F;
    }
    if (p == NULL) {
        dbgPrintf("Kz_anmseqSetNubmer(): err000\n");
        return;
    }
    if ((u32)file >= *p) {
        dbgPrintf("Kz_anmseqSetNubmer(): err001 %x\n", n);
        return;
    }
    file++;
    base = p[file];
    off = ((s16 *)base)[number];
    if (off == 0) {
        dbgPrintf("Kz_anmseqSetNubmer(): err002 %x %x\n", file, number);
        return;
    }
    a->args = (s16 *)(base + off);
    a->late = 0;
    a->takenBy = NULL;
    a->depth = 0;
}

/* Run it for this frame. A command returns how many halfwords to go on, 0: that is all for now. */
void scriptRun(Actor *a) {
    ActorState *s = stateOf(a);
    s32 n = 0;

    if (s->args != NULL) {
        do {
            s->args += n;
            n = gActorCommands[s->args[0]](a);
        } while (n != 0);
    }
}

/* The commands. Their arguments follow the code. The names are ours, not those of the developers. */

/* 0x26: a variable: a number, ... */
s32 scriptSet(Actor *a) {
    s16 *arg = a->args;

    *scriptVar(a, arg[1]) = arg[2];
    return 3;
}

/* 0x29: ... another variable */
s32 scriptCopy(Actor *a) {
    s16 *arg = a->args;
    s16 *v = scriptVar(a, arg[1]);

    *v = *scriptVar(a, arg[2]);
    return 3;
}

#define END_SCRIPT(a) \
    (a)->args = NULL; \
    (a)->late = 0;

/* 0: the end, and one thing less that the battle waits for */
s32 scriptEndCounted(Actor *a) {
    END_SCRIPT(a)
    semaphoreDown();
    return 0;
}

/* 0x24: the end, the files of the attack are no longer needed */
s32 scriptEndAttack(Actor *a) {
    gAttackScripts = 0;
    END_SCRIPT(a)
    return 0;
}

/* 0x2A: just the end */
s32 scriptEnd(Actor *a) {
    END_SCRIPT(a)
    return 0;
}

/* 1: go to */
s32 scriptGoto(Actor *a) {
    ActorState *s = stateOf(a);

    s->args += s->args[1];
    return 1;
}

/* 2: call, ... */
s32 scriptCall(Actor *a) {
    ActorState *s = stateOf(a);
    s16 *arg;

    arg = s->calls[s->depth++] = s->args;
    s->args += arg[1];
    return 1;
}

/* 3: ... and return */
s32 scriptReturn(Actor *a) {
    ActorState *s = stateOf(a);

    s->args = s->calls[--s->depth];
    return 2;
}

#define COMPARE(r, how, x, y) \
    switch (how) { \
    case 0: \
        r = x == y; \
        break; \
    case 1: \
        r = x < y; \
        break; \
    case 2: \
        r = x > y; \
        break; \
    case 3: \
        r = x <= y; \
        break; \
    case 4: \
        r = x >= y; \
        break; \
    case 5: \
        r = x != y; \
        break; \
    case 6: \
        r = (x & y) != 0; \
        break; \
    }

/* 4: if: compare two variables, go on elsewhere when it is not so */
s32 scriptGotoUnless(Actor *a) {
    s16 *arg = a->args;
    s16 x = scriptGetVar(a, arg[1]);
    s16 y = scriptGetVar(a, arg[2]);
    s32 r;

    COMPARE(r, arg[3], x, y)
    if (r == 0) {
        return arg[4];
    }
    return 5;
}

/* Pads the jump table above to 8 words. */

/* 5: like scriptElse, but remembers where it was */
s32 scriptSkipRemember(Actor *a) {
    ActorState *s = stateOf(a);
    s16 *arg = s->args;

    gUnusedSwitch[0] = arg;
    s->args = arg + arg[1];
    return 2;
}

/* 6: if: compare two variables; when it is not so go to what is behind the scriptElse or scriptEndIf there */
s32 scriptIf(Actor *a) {
    s16 *arg = a->args;
    s16 x = scriptGetVar(a, arg[1]);
    s16 y = scriptGetVar(a, arg[2]);
    s32 r, n;

    COMPARE(r, arg[3], x, y)
    if (r == 0) {
        n = arg[4] + 2;
    } else {
        n = 5;
    }
    return n;
}

/* 7: else: here the first part is done, go to what is behind the scriptEndIf */
s32 scriptElse(Actor *a) {
    ActorState *s = stateOf(a);

    s->args += s->args[1];
    return 2;
}

/* 8: the end of an if */
s32 scriptEndIf(Actor *a) {
    return 2;
}

/* Wait. They return 1 when it is over; late then says how much too late. */

/* So many frames. 0: for ever. */
s32 waitScriptFrames(Actor *a, s32 frames) {
    ActorState *s = stateOf(a);
    s32 done = 0;

    if (s->late <= 0) {
        s->late += frames;
        if (frames > 0) {
            done = s->late <= 0;
        }
    } else {
        s->late -= FRAMES;
        if (s->late <= 0) {
            done = 1;
        }
    }
    return done;
}

/* Until so many frames before the end of the motion: a key frame takes 4. */
s32 waitScriptMotion(Actor *a, s32 frames) {
    ActorState *s = stateOf(a);
    s32 done = 0;

    if (s->late <= 0) {
        s16 n = ((a->length >> 8) - 1) * 4 - frames;

        if (n > 0) {
            s->late += n;
            done = s->late <= 0;
        } else {
            done = 1;
        }
    } else {
        s->late -= FRAMES;
        if (s->late <= 0) {
            done = 1;
        }
    }
    return done;
}

/* Until so many frames before the end of the movement. */
s32 waitScriptMove(Actor *a, s32 frames) {
    ActorState *s = stateOf(a);
    s32 done = 0;

    if (s->late <= 0) {
        s16 n = a->moveTime - frames;

        if (n > 0) {
            s->late += n;
            if (s->late <= 0) {
                done = 1;
            }
        } else {
            done = 1;
        }
    } else {
        s->late -= FRAMES;
        if (s->late <= 0) {
            done = 1;
        }
    }
    return done;
}

/* 9: wait */
s32 scriptWait(Actor *a) {
    return (waitScriptFrames(a, a->args[1]) != 0) * 2;
}

/* 0x30: as many frames as a variable says */
s32 scriptWaitVar(Actor *a) {
    return (waitScriptFrames(a, *scriptVar(a, a->args[1]) & 0x1FFF) != 0) * 2;
}

/* If the same character attacks next, the script ends here: the attacks follow each other at once. */
#define END_IF_NEXT(a) { \
    BattleAction *next = ((BattleAction *(*)(void))lookupNextAction)(); \
 \
    if (next != NULL && next->kind == 1) { \
        BattleChar *c = lookupCaster2(0); \
 \
        if (c != NULL && c->actor == a) { \
            END_SCRIPT(a) \
            semaphoreDown(); \
            return 0; \
        } \
    } \
}

/* 0x28: wait, but not if the same character attacks next */
s32 scriptWaitOrCombo(Actor *a) {
    s32 n;

    END_IF_NEXT(a)
    n = scriptWait(a);
    if (n == 2) {
        gAttackBefore = -1;
    }
    return n;
}

/* 0xA: wait for the end of the motion, ... */
s32 scriptWaitMotion(Actor *a) {
    return waitScriptMotion(a, 0) != 0;
}

/* 0x27: ... or some frames before, ... */
s32 scriptWaitMotionBefore(Actor *a) {
    return (waitScriptMotion(a, a->args[1]) != 0) * 2;
}

/* 0x2C: ... but not if the same character attacks next */
s32 scriptWaitMotionOrCombo(Actor *a) {
    s32 n;

    END_IF_NEXT(a)
    n = scriptWaitMotionBefore(a);
    if (n == 2) {
        gAttackBefore = -1;
    }
    return n;
}

/* 0x2B: wait for the end of the movement, or some frames before */
s32 scriptWaitMove(Actor *a) {
    return (waitScriptMove(a, a->args[1]) != 0) * 2;
}

/* 0x2F: how many vertical blanks a frame takes at least */
s32 scriptFrameRate(Actor *a) {
    gFrameVblanks = a->args[1];
    return 2;
}

/* 0xB: start a motion: number, how, ... */
s32 scriptMotion(Actor *a) {
    s16 *arg = a->args;

    actorStartMotion(a, arg[1], arg[2]);
    return 3;
}

/* 0x25: ... both from variables */
s32 scriptMotionVar(Actor *a) {
    s16 *arg = a->args;
    s16 number = scriptGetVar(a, arg[1]);
    s16 how = scriptGetVar(a, arg[2]);

    actorStartMotion(a, number, how);
    return 3;
}

/* 0xC: how fast it is */
s32 scriptMotionSpeed(Actor *a) {
    a->scriptSpeed = a->args[1];
    return 2;
}

/* 0xD: it repeats, ... */
s32 scriptLoopOn(Actor *a) {
    a->loop = 1;
    return 1;
}

/* 0xE: ... not */
s32 scriptLoopOff(Actor *a) {
    a->loop = 0;
    return 1;
}

/* 0xF: show the character, ... */
s32 scriptShow(Actor *a) {
    actorClearFlags(a, ACTOR_HIDDEN);
    return 1;
}

/* 0x10: ... hide it */
s32 scriptHide(Actor *a) {
    actorSetFlags(a, ACTOR_HIDDEN);
    return 1;
}

/* 0x11: show a mesh, ... */
s32 scriptShowMesh(Actor *a) {
    actorClearMeshFlags(a, a->args[1], 1);
    return 2;
}

/* 0x12: ... hide it */
s32 scriptHideMesh(Actor *a) {
    actorSetMeshFlags(a, a->args[1], 1);
    return 2;
}

/* 0x31: flag 0x10 of a mesh: each face is sorted by its farthest corner, not by the average */
s32 scriptSortFarthest(Actor *a) {
    s16 *arg = a->args;

    if (arg[2] == 0) {
        a->colors[arg[1]].cd &= ~0x10;
    } else {
        a->colors[arg[1]].cd |= 0x10;
    }
    return 3;
}

/* The matrix of a generator: v: the point, m: its bone. */
void particleTaskPlace(GenTask *task, SVECTOR *v, MATRIX *m) {
    GenTask *t = task; /* FAKE: only decides the order of the first instructions */
    SVECTOR r;
    VECTOR s;

    switch (t->how & 0x7F) {
    case 0:
        RotMatrixZYX((SVECTOR *)&t->rx, &t->m);
        break;
    case 1:
        r.vx = t->rx + t->actor->rot.vx;
        r.vy = t->ry + t->actor->rot.vy;
        r.vz = t->rz + t->actor->rot.vz;
        RotMatrixZYX(&r, &t->m);
        break;
    case 2:
        RotMatrixZYX((SVECTOR *)&t->rx, &t->m);
        MulMatrix(&t->m, m);
        break;
    }
    s.vx = t->actor->scale.vx;
    s.vy = t->actor->scale.vy;
    s.vz = t->actor->scale.vz;
    ScaleMatrix(&t->m, &s);
    ApplyMatrix(m, v, &s);
    t->m.t[0] = m->t[0] + s.vx + t->x;
    t->m.t[1] = m->t[1] + s.vy + t->y;
    t->m.t[2] = m->t[2] + s.vz + t->z;
}

/* Task: a generator goes with the character. */
void particleTaskRun(GenTask *t) {
    s32 v;
    MATRIX *m;

    if (t->how & GEN_FOLLOWS) {
        actorGetPoint(t->actor, t->point, &v, &m);
        particleTaskPlace(t, (SVECTOR *)v, m);
    }
    if (t->time != 0) {
        t->time -= gFrames;
        if (t->time <= 0) {
            actorTaskEnd(t);
        }
    }
}

/* End these tasks of a character. */
void particleTasksEnd(Actor *a) {
    ActorTask *t = NULL;

    while ((t = actorTaskNext(t, particleTaskRun)) != NULL) {
        ActorTask *prev = t->prev;

        if (t->actor == a) {
            actorTaskEnd(t);
            t = prev;
        }
    }
}

/* 0x13: start all generators with a name at a point of the character. If the command comes too late,
 * the point is where it was then. */
s32 scriptStartParticles(Actor *a) {
    s32 v;
    MATRIX *m;
    s16 n;
    SetEffectArgs *arg = (SetEffectArgs *)a->args;
    s32 name = arg->name[0] | (arg->name[1] << 16);
    s16 *bones;
    Resource *r;
    GenTask *t;

    bones = NULL;
    if (a->late >= 0) {
        actorGetPoint(a, arg->point.h, &v, &m);
    } else {
        SVECTOR *points = a->model->places->points;
        s16 time = a->time + a->late * a->scriptSpeed;
        s16 bone = points[arg->point.h].pad;

        if (time < 0) {
            time = a->length + time;
        }
        bones = boneListParents(a, bone, &n);
        boneListPose(a, n, bones, time);
        boneListMatrices(a, n, bones);
        boneListWorldMatrices(a, n, bones, -gFrames);
        m = &a->bones[bones[0]].world;
        v = (s32)&points[arg->point.h];
    }
    r = NULL;
    while ((r = resourceFindNext(r, RES_GENERATOR, name)) != NULL) {
        t = actorTaskStart(a, particleTaskRun);
        t->actor = a;
        t->how = arg->how;
        t->point = arg->point.b;
        t->time = genLength(r);
        t->x = arg->x;
        t->y = arg->y;
        t->z = arg->z;
        t->rx = arg->rx;
        t->ry = arg->ry;
        t->rz = arg->rz;
        particleTaskPlace(t, (SVECTOR *)v, m);
        genSetMatrix(r, &t->m);
        genStart(r);
    }
    if (bones != NULL) {
        memFree(bones);
    }
    return 11;
}

/* 0x14: nothing */
s32 scriptNop8(Actor *a) {
    return 8;
}

/* Calculate with variables: 0x15: ++, ... */
s32 scriptIncrement(Actor *a) {
    ++*scriptVar(a, a->args[1]);
    return 2;
}

/* 0x16 */
s32 scriptDecrement(Actor *a) {
    --*scriptVar(a, a->args[1]);
    return 2;
}

#define CALCULATE(op) \
    s16 *arg = a->args; \
    s16 *v = scriptVar(a, arg[1]); \
 \
    *v op *scriptVar(a, arg[2]); \
    return 3;

/* 0x17 */
s32 scriptAdd(Actor *a) {
    CALCULATE(+=)
}

/* 0x18 */
s32 scriptSubtract(Actor *a) {
    CALCULATE(-=)
}

/* 0x19 */
s32 scriptDivide(Actor *a) {
    CALCULATE(/=)
}

/* 0x1A */
s32 scriptMultiply(Actor *a) {
    CALCULATE(*=)
}

/* 0x1B */
s32 scriptModulo(Actor *a) {
    CALCULATE(%=)
}

/* 0x2D */
s32 scriptAnd(Actor *a) {
    CALCULATE(&=)
}

/* 0x2E */
s32 scriptOr(Actor *a) {
    CALCULATE(|=)
}

/* 0x1C: sine of an angle (a number, not a variable), ... */
s32 scriptSine(Actor *a) {
    s16 *arg = a->args;
    s16 *v = scriptVar(a, arg[2]);

    *v = rsin(arg[1] & 0xFFF);
    return 3;
}

/* 0x1D: ... cosine, ... */
s32 scriptCosine(Actor *a) {
    s16 *arg = a->args;
    s16 *v = scriptVar(a, arg[2]);

    *v = rcos(arg[1] & 0xFFF);
    return 3;
}

/* 0x1E: ... the angle of x, y */
s32 scriptAngle(Actor *a) {
    s16 *arg = a->args;
    s16 *v = scriptVar(a, arg[3]);

    *v = ratan2(arg[2], arg[1]);
    return 4;
}

/* 0x1F: a random number below ... */
s32 scriptRandom(Actor *a) {
    s16 *arg = a->args;
    s16 *v = scriptVar(a, arg[2]);

    *v = rand() % arg[1];
    return 3;
}

/* 0x20: distance of two places, each in two variables: x, z */
s32 scriptDistance(Actor *a) {
    VECTOR p, q, dir;
    s32 dist;
    s16 *arg = a->args;
    s16 *from = scriptVar(a, arg[1]);
    s16 *to = scriptVar(a, arg[2]);
    s16 *v = scriptVar(a, arg[3]);

    p.vx = from[0];
    p.vz = from[1];
    p.vy = 0;
    q.vx = to[0];
    q.vz = to[1];
    q.vy = 0;
    dirAndDistGround(&p, &q, &dir, &dist);
    *v = dist;
    return 4;
}

/* 0x21: nothing */
s32 scriptNop4(Actor *a) {
    return 4;
}

/* 0x22: nothing */
s32 scriptNop2(Actor *a) {
    return 2;
}

/* 0x23: print a variable */
s32 scriptPrint(Actor *a) {
    /* FAKE: s32 */
    dbgPrintf("%3x\n", ((s32 (*)(Actor *, s32))scriptGetVar)(a, a->args[1]));
    return 2;
}
