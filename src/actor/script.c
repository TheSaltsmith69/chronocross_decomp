#include "battle.h"
#include "game.h"
#include "actor/actor_parts.h"

/* The scripts of characters. */

extern s16 gScriptSharedVars[];                /* variables that all scripts share */

/* A point of a smooth curve near three points (a B-spline): t = 0: halfway from points[0] to points[1], 0x1000: halfway from points[1] to points[2]. */
void curveMiddlePoint(s32 t, SVECTOR *points, SVECTOR *out) {
    s32 rest = 0x1000 - t;
    s32 part0 = (rest * rest * 8) >> 12;
    s32 part1 = ((rest * t) >> 8) + 0x8000;
    s32 part2 = (t * t * 8) >> 12;

    out->vx = (points[0].vx * part0 + points[1].vx * part1 + points[2].vx * part2) >> 16;
    out->vy = (points[0].vy * part0 + points[1].vy * part1 + points[2].vy * part2) >> 16;
    out->vz = (points[0].vz * part0 + points[1].vz * part1 + points[2].vz * part2) >> 16;
}

#define SHORT_ANGLE(d)                  \
    if (__builtin_abs(d) >= 0x800) {    \
        if (d < 0) {                    \
            d += 0x1000;                \
        } else if (d > 0) {             \
            d -= 0x1000;                \
        }                               \
    }

/* How far to turn from one rotation to another, the short way round. */
void rotDifference(SVECTOR *from, SVECTOR *to, SVECTOR *out) {
    out->vx = to->vx - from->vx;
    out->vy = to->vy - from->vy;
    out->vz = to->vz - from->vz;
    SHORT_ANGLE(out->vx)
    SHORT_ANGLE(out->vy)
    SHORT_ANGLE(out->vz)
}

/* A variable of the character's script, 0x80: one that all share: its value, ... */
s16 scriptGetVar(Actor *actor, s32 n) {
    if (!(n & 0x80)) {
        return actor->vars[n & 0x7F];
    }
    return gScriptSharedVars[n & 0x7F];
}

/* ... where it is. */
s16 *scriptVar(Actor *actor, s32 n) {
    if (!(n & 0x80)) {
        return &actor->vars[n & 0x7F];
    }
    return &gScriptSharedVars[n & 0x7F];
}

/* What its file has before the scripts. */
u8 *actorGetFileHead(Actor *actor) {
    return ((u8 **)actor->scripts)[1];
}

/* Direction and distance from one place to another: on the ground, ... */
void dirAndDistGround(VECTOR *from, VECTOR *to, VECTOR *dir, s32 *dist) {
    VECTOR way;

    way.vx = (to->vx - from->vx) >> 12;
    way.vz = (to->vz - from->vz) >> 12;
    way.vy = 0;
    *dist = SquareRoot0(way.vx * way.vx + way.vz * way.vz);
    VectorNormal(&way, dir);
}

/* ... with the height, ... */
void dirAndDist(VECTOR *from, VECTOR *to, VECTOR *dir, s32 *dist) {
    VECTOR way;

    way.vx = (to->vx - from->vx) >> 12;
    way.vz = (to->vz - from->vz) >> 12;
    way.vy = (to->vy - from->vy) >> 12;
    *dist = SquareRoot0(way.vx * way.vx + way.vy * way.vy + way.vz * way.vz);
    VectorNormal(&way, dir);
}

/* ... until this point of mover touches the other character. */
void dirAndDistToTouch(Actor *mover, Actor *touched, VECTOR *dir, s32 *dist, s16 point) {
    VECTOR from, to;
    s32 r, t;

    dirAndDistGround(&mover->pos, &touched->pos, dir, dist);
    actorGetPointPos(mover, point, &from);
    actorGetPointPos(touched, POINT_HIT, &to);
    from.vx -= mover->pos.vx >> 12;
    from.vz -= mover->pos.vz >> 12;
    from.vy = 0;
    t = from.vx * from.vx + from.vz * from.vz;
    to.vx -= touched->pos.vx >> 12;
    to.vz -= touched->pos.vz >> 12;
    to.vy = 0;
    r = SquareRoot0(t);
    r += SquareRoot0(to.vx * to.vx + to.vz * to.vz);
    *dist -= r;
}

/* Where mover has to go for that. */
void actorPlaceToTouch(Actor *mover, Actor *touched, VECTOR *pos, s16 point) {
    VECTOR dir;
    s32 dist;

    dirAndDistToTouch(mover, touched, &dir, &dist, point);
    pos->vx = mover->pos.vx + dir.vx * dist;
    pos->vy = mover->pos.vy + dir.vy * dist;
    pos->vz = mover->pos.vz + dir.vz * dist;
}

/* The middle of a character, or that of a side of the box around it. */
void actorGetSidePos(Actor *actor, u32 side, VECTOR *pos) {
    SVECTOR v;
    MATRIX matrix;
    VECTOR r;

    switch (side) {
    case 0:
        v.vx = 0;
        v.vy = 0;
        v.vz = 0;
        break;
    case 1:
        v.vx = actor->max.vx;
        v.vy = 0;
        v.vz = 0;
        break;
    case 2:
        v.vx = actor->min.vx;
        v.vy = 0;
        v.vz = 0;
        break;
    case 3:
        v.vx = 0;
        v.vy = 0;
        v.vz = actor->min.vz;
        break;
    case 4:
        v.vx = 0;
        v.vy = 0;
        v.vz = actor->max.vz;
        break;
    }
    RotMatrix(&actor->rot, &matrix);
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    gte_ldv0(&v);
    gte_rt();
    gte_stlvnl(&r);
    pos->vx = actor->pos.vx + (r.vx << 12);
    pos->vy = actor->pos.vy + (r.vy << 12);
    pos->vz = actor->pos.vz + (r.vz << 12);
}

/* A point of an oval on the ground that is turned. */
void ovalPoint(s32 radiusX, s32 radiusZ, s32 turn, s32 angle, VECTOR *pos) {
    pos->vx = radiusX * (rcos(turn) * rcos(angle) >> 12) - radiusZ * (rsin(turn) * rsin(angle) >> 12);
    pos->vz = radiusX * (rsin(turn) * rcos(angle) >> 12) + radiusZ * (rcos(turn) * rsin(angle) >> 12);
    pos->vy = 0;
}

/* More scripts for a character, ... */
void scriptSetMore(Actor *actor, void *scripts) {
    offsetsToPointers(scripts);
    actor->moreScripts = scripts;
}

/* ... only its own. */
void scriptClearMore(Actor *actor) {
    actor->moreScripts = NULL;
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
void scriptStart(Actor *actor, s32 file, s32 number) {
    s32 n = file;
    s32 *scripts;
    s32 base, off;

    if (file < 0x80) {
        scripts = actor->scripts;
    } else {
        scripts = actor->moreScripts;
        file &= 0x7F;
    }
    if (scripts == NULL) {
        dbgPrintf("Kz_anmseqSetNubmer(): err000\n");
        return;
    }
    if ((u32)file >= *scripts) {
        dbgPrintf("Kz_anmseqSetNubmer(): err001 %x\n", n);
        return;
    }
    file++;
    base = scripts[file];
    off = ((s16 *)base)[number];
    if (off == 0) {
        dbgPrintf("Kz_anmseqSetNubmer(): err002 %x %x\n", file, number);
        return;
    }
    actor->args = (s16 *)(base + off);
    actor->late = 0;
    actor->takenBy = NULL;
    actor->depth = 0;
}

/* Run it for this frame. A command returns how many halfwords to go on, 0: that is all for now. */
void scriptRun(Actor *actor) {
    ActorState *state = stateOf(actor);
    s32 n = 0;

    if (state->args != NULL) {
        do {
            state->args += n;
            n = gActorCommands[state->args[0]](actor);
        } while (n != 0);
    }
}

/* The commands. Their arguments follow the code. The names are ours, not those of the developers. */

/* 0x26: a variable: a number, ... */
s32 scriptSet(Actor *actor) {
    s16 *arg = actor->args;

    *scriptVar(actor, arg[1]) = arg[2];
    return 3;
}

/* 0x29: ... another variable */
s32 scriptCopy(Actor *actor) {
    s16 *arg = actor->args;
    s16 *v = scriptVar(actor, arg[1]);

    *v = *scriptVar(actor, arg[2]);
    return 3;
}

#define END_SCRIPT(a) \
    (a)->args = NULL; \
    (a)->late = 0;

/* 0: the end, and one thing less that the battle waits for */
s32 scriptEndCounted(Actor *actor) {
    END_SCRIPT(actor)
    semaphoreDown();
    return 0;
}

/* 0x24: the end, the files of the attack are no longer needed */
s32 scriptEndAttack(Actor *actor) {
    gAttackScripts = 0;
    END_SCRIPT(actor)
    return 0;
}

/* 0x2A: just the end */
s32 scriptEnd(Actor *actor) {
    END_SCRIPT(actor)
    return 0;
}

/* 1: go to */
s32 scriptGoto(Actor *actor) {
    ActorState *state = stateOf(actor);

    state->args += state->args[1];
    return 1;
}

/* 2: call, ... */
s32 scriptCall(Actor *actor) {
    ActorState *state = stateOf(actor);
    s16 *arg;

    arg = state->calls[state->depth++] = state->args;
    state->args += arg[1];
    return 1;
}

/* 3: ... and return */
s32 scriptReturn(Actor *actor) {
    ActorState *state = stateOf(actor);

    state->args = state->calls[--state->depth];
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
s32 scriptGotoUnless(Actor *actor) {
    s16 *arg = actor->args;
    s16 x = scriptGetVar(actor, arg[1]);
    s16 y = scriptGetVar(actor, arg[2]);
    s32 r;

    COMPARE(r, arg[3], x, y)
    if (r == 0) {
        return arg[4];
    }
    return 5;
}

/* Pads the jump table above to 8 words. */

/* 5: like scriptElse, but remembers where it was */
s32 scriptSkipRemember(Actor *actor) {
    ActorState *state = stateOf(actor);
    s16 *arg = state->args;

    gUnusedSwitch[0] = arg;
    state->args = arg + arg[1];
    return 2;
}

/* 6: if: compare two variables; when it is not so go to what is behind the scriptElse or scriptEndIf there */
s32 scriptIf(Actor *actor) {
    s16 *arg = actor->args;
    s16 x = scriptGetVar(actor, arg[1]);
    s16 y = scriptGetVar(actor, arg[2]);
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
s32 scriptElse(Actor *actor) {
    ActorState *state = stateOf(actor);

    state->args += state->args[1];
    return 2;
}

/* 8: the end of an if */
s32 scriptEndIf(Actor *actor) {
    return 2;
}

/* Wait. They return 1 when it is over; late then says how much too late. */

/* So many frames. 0: for ever. */
s32 waitScriptFrames(Actor *actor, s32 frames) {
    ActorState *state = stateOf(actor);
    s32 done = 0;

    if (state->late <= 0) {
        state->late += frames;
        if (frames > 0) {
            done = state->late <= 0;
        }
    } else {
        state->late -= FRAMES;
        if (state->late <= 0) {
            done = 1;
        }
    }
    return done;
}

/* Until so many frames before the end of the motion: a key frame takes 4. */
s32 waitScriptMotion(Actor *actor, s32 frames) {
    ActorState *state = stateOf(actor);
    s32 done = 0;

    if (state->late <= 0) {
        s16 n = ((actor->length >> 8) - 1) * 4 - frames;

        if (n > 0) {
            state->late += n;
            done = state->late <= 0;
        } else {
            done = 1;
        }
    } else {
        state->late -= FRAMES;
        if (state->late <= 0) {
            done = 1;
        }
    }
    return done;
}

/* Until so many frames before the end of the movement. */
s32 waitScriptMove(Actor *actor, s32 frames) {
    ActorState *state = stateOf(actor);
    s32 done = 0;

    if (state->late <= 0) {
        s16 n = actor->moveTime - frames;

        if (n > 0) {
            state->late += n;
            if (state->late <= 0) {
                done = 1;
            }
        } else {
            done = 1;
        }
    } else {
        state->late -= FRAMES;
        if (state->late <= 0) {
            done = 1;
        }
    }
    return done;
}

/* 9: wait */
s32 scriptWait(Actor *actor) {
    return (waitScriptFrames(actor, actor->args[1]) != 0) * 2;
}

/* 0x30: as many frames as a variable says */
s32 scriptWaitVar(Actor *actor) {
    return (waitScriptFrames(actor, *scriptVar(actor, actor->args[1]) & 0x1FFF) != 0) * 2;
}

/* If the same character attacks next, the script ends here: the attacks follow each other at once. */
#define END_IF_NEXT(actor) { \
    BattleAction *next = ((BattleAction *(*)(void))lookupNextAction)(); \
 \
    if (next != NULL && next->kind == 1) { \
        BattleChar *who = lookupCaster2(0); \
 \
        if (who != NULL && who->actor == actor) { \
            END_SCRIPT(actor) \
            semaphoreDown(); \
            return 0; \
        } \
    } \
}

/* 0x28: wait, but not if the same character attacks next */
s32 scriptWaitOrCombo(Actor *actor) {
    s32 n;

    END_IF_NEXT(actor)
    n = scriptWait(actor);
    if (n == 2) {
        gAttackBefore = -1;
    }
    return n;
}

/* 0xA: wait for the end of the motion, ... */
s32 scriptWaitMotion(Actor *actor) {
    return waitScriptMotion(actor, 0) != 0;
}

/* 0x27: ... or some frames before, ... */
s32 scriptWaitMotionBefore(Actor *actor) {
    return (waitScriptMotion(actor, actor->args[1]) != 0) * 2;
}

/* 0x2C: ... but not if the same character attacks next */
s32 scriptWaitMotionOrCombo(Actor *actor) {
    s32 n;

    END_IF_NEXT(actor)
    n = scriptWaitMotionBefore(actor);
    if (n == 2) {
        gAttackBefore = -1;
    }
    return n;
}

/* 0x2B: wait for the end of the movement, or some frames before */
s32 scriptWaitMove(Actor *actor) {
    return (waitScriptMove(actor, actor->args[1]) != 0) * 2;
}

/* 0x2F: how many vertical blanks a frame takes at least */
s32 scriptFrameRate(Actor *actor) {
    gFrameVblanks = actor->args[1];
    return 2;
}

/* 0xB: start a motion: number, how, ... */
s32 scriptMotion(Actor *actor) {
    s16 *arg = actor->args;

    actorStartMotion(actor, arg[1], arg[2]);
    return 3;
}

/* 0x25: ... both from variables */
s32 scriptMotionVar(Actor *actor) {
    s16 *arg = actor->args;
    s16 number = scriptGetVar(actor, arg[1]);
    s16 how = scriptGetVar(actor, arg[2]);

    actorStartMotion(actor, number, how);
    return 3;
}

/* 0xC: how fast it is */
s32 scriptMotionSpeed(Actor *actor) {
    actor->scriptSpeed = actor->args[1];
    return 2;
}

/* 0xD: it repeats, ... */
s32 scriptLoopOn(Actor *actor) {
    actor->loop = 1;
    return 1;
}

/* 0xE: ... not */
s32 scriptLoopOff(Actor *actor) {
    actor->loop = 0;
    return 1;
}

/* 0xF: show the character, ... */
s32 scriptShow(Actor *actor) {
    actorClearFlags(actor, ACTOR_HIDDEN);
    return 1;
}

/* 0x10: ... hide it */
s32 scriptHide(Actor *actor) {
    actorSetFlags(actor, ACTOR_HIDDEN);
    return 1;
}

/* 0x11: show a mesh, ... */
s32 scriptShowMesh(Actor *actor) {
    actorClearMeshFlags(actor, actor->args[1], 1);
    return 2;
}

/* 0x12: ... hide it */
s32 scriptHideMesh(Actor *actor) {
    actorSetMeshFlags(actor, actor->args[1], 1);
    return 2;
}

/* 0x31: flag 0x10 of a mesh: each face is sorted by its farthest corner, not by the average */
s32 scriptSortFarthest(Actor *actor) {
    s16 *arg = actor->args;

    if (arg[2] == 0) {
        actor->colors[arg[1]].cd &= ~0x10;
    } else {
        actor->colors[arg[1]].cd |= 0x10;
    }
    return 3;
}

/* The matrix of a generator: v: the point, matrix: its bone. */
void particleTaskPlace(GenTask *task, SVECTOR *v, MATRIX *matrix) {
    GenTask *t = task; /* FAKE: only decides the order of the first instructions */
    SVECTOR r;
    VECTOR scale;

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
        MulMatrix(&t->m, matrix);
        break;
    }
    scale.vx = t->actor->scale.vx;
    scale.vy = t->actor->scale.vy;
    scale.vz = t->actor->scale.vz;
    ScaleMatrix(&t->m, &scale);
    ApplyMatrix(matrix, v, &scale);
    t->m.t[0] = matrix->t[0] + scale.vx + t->x;
    t->m.t[1] = matrix->t[1] + scale.vy + t->y;
    t->m.t[2] = matrix->t[2] + scale.vz + t->z;
}

/* Task: a generator goes with the character. */
void particleTaskRun(GenTask *task) {
    s32 v;
    MATRIX *matrix;

    if (task->how & GEN_FOLLOWS) {
        actorGetPoint(task->actor, task->point, &v, &matrix);
        particleTaskPlace(task, (SVECTOR *)v, matrix);
    }
    if (task->time != 0) {
        task->time -= gFrames;
        if (task->time <= 0) {
            actorTaskEnd(task);
        }
    }
}

/* End these tasks of a character. */
void particleTasksEnd(Actor *actor) {
    ActorTask *task = NULL;

    while ((task = actorTaskNext(task, particleTaskRun)) != NULL) {
        ActorTask *prev = task->prev;

        if (task->actor == actor) {
            actorTaskEnd(task);
            task = prev;
        }
    }
}

/* 0x13: start all generators with a name at a point of the character. If the command comes too late,
 * the point is where it was then. */
s32 scriptStartParticles(Actor *actor) {
    s32 v;
    MATRIX *matrix;
    s16 n;
    SetEffectArgs *arg = (SetEffectArgs *)actor->args;
    s32 name = arg->name[0] | (arg->name[1] << 16);
    s16 *bones;
    Resource *res;
    GenTask *task;

    bones = NULL;
    if (actor->late >= 0) {
        actorGetPoint(actor, arg->point.h, &v, &matrix);
    } else {
        SVECTOR *points = actor->model->places->points;
        s16 time = actor->time + actor->late * actor->scriptSpeed;
        s16 bone = points[arg->point.h].pad;

        if (time < 0) {
            time = actor->length + time;
        }
        bones = boneListParents(actor, bone, &n);
        boneListPose(actor, n, bones, time);
        boneListMatrices(actor, n, bones);
        boneListWorldMatrices(actor, n, bones, -gFrames);
        matrix = &actor->bones[bones[0]].world;
        v = (s32)&points[arg->point.h];
    }
    res = NULL;
    while ((res = resourceFindNext(res, RES_GENERATOR, name)) != NULL) {
        task = actorTaskStart(actor, particleTaskRun);
        task->actor = actor;
        task->how = arg->how;
        task->point = arg->point.b;
        task->time = genLength(res);
        task->x = arg->x;
        task->y = arg->y;
        task->z = arg->z;
        task->rx = arg->rx;
        task->ry = arg->ry;
        task->rz = arg->rz;
        particleTaskPlace(task, (SVECTOR *)v, matrix);
        genSetMatrix(res, &task->m);
        genStart(res);
    }
    if (bones != NULL) {
        memFree(bones);
    }
    return 11;
}

/* 0x14: nothing */
s32 scriptNop8(Actor *actor) {
    return 8;
}

/* Calculate with variables: 0x15: ++, ... */
s32 scriptIncrement(Actor *actor) {
    ++*scriptVar(actor, actor->args[1]);
    return 2;
}

/* 0x16 */
s32 scriptDecrement(Actor *actor) {
    --*scriptVar(actor, actor->args[1]);
    return 2;
}

#define CALCULATE(op) \
    s16 *arg = actor->args; \
    s16 *v = scriptVar(actor, arg[1]); \
 \
    *v op *scriptVar(actor, arg[2]); \
    return 3;

/* 0x17 */
s32 scriptAdd(Actor *actor) {
    CALCULATE(+=)
}

/* 0x18 */
s32 scriptSubtract(Actor *actor) {
    CALCULATE(-=)
}

/* 0x19 */
s32 scriptDivide(Actor *actor) {
    CALCULATE(/=)
}

/* 0x1A */
s32 scriptMultiply(Actor *actor) {
    CALCULATE(*=)
}

/* 0x1B */
s32 scriptModulo(Actor *actor) {
    CALCULATE(%=)
}

/* 0x2D */
s32 scriptAnd(Actor *actor) {
    CALCULATE(&=)
}

/* 0x2E */
s32 scriptOr(Actor *actor) {
    CALCULATE(|=)
}

/* 0x1C: sine of an angle (a number, not a variable), ... */
s32 scriptSine(Actor *actor) {
    s16 *arg = actor->args;
    s16 *v = scriptVar(actor, arg[2]);

    *v = rsin(arg[1] & 0xFFF);
    return 3;
}

/* 0x1D: ... cosine, ... */
s32 scriptCosine(Actor *actor) {
    s16 *arg = actor->args;
    s16 *v = scriptVar(actor, arg[2]);

    *v = rcos(arg[1] & 0xFFF);
    return 3;
}

/* 0x1E: ... the angle of x, y */
s32 scriptAngle(Actor *actor) {
    s16 *arg = actor->args;
    s16 *v = scriptVar(actor, arg[3]);

    *v = ratan2(arg[2], arg[1]);
    return 4;
}

/* 0x1F: a random number below ... */
s32 scriptRandom(Actor *actor) {
    s16 *arg = actor->args;
    s16 *v = scriptVar(actor, arg[2]);

    *v = rand() % arg[1];
    return 3;
}

/* 0x20: distance of two places, each in two variables: x, z */
s32 scriptDistance(Actor *actor) {
    VECTOR fromPos, toPos, dir;
    s32 dist;
    s16 *arg = actor->args;
    s16 *from = scriptVar(actor, arg[1]);
    s16 *to = scriptVar(actor, arg[2]);
    s16 *v = scriptVar(actor, arg[3]);

    fromPos.vx = from[0];
    fromPos.vz = from[1];
    fromPos.vy = 0;
    toPos.vx = to[0];
    toPos.vz = to[1];
    toPos.vy = 0;
    dirAndDistGround(&fromPos, &toPos, &dir, &dist);
    *v = dist;
    return 4;
}

/* 0x21: nothing */
s32 scriptNop4(Actor *actor) {
    return 4;
}

/* 0x22: nothing */
s32 scriptNop2(Actor *actor) {
    return 2;
}

/* 0x23: print a variable */
s32 scriptPrint(Actor *actor) {
    /* FAKE: s32 */
    dbgPrintf("%3x\n", ((s32 (*)(Actor *, s32))scriptGetVar)(actor, actor->args[1]));
    return 2;
}
