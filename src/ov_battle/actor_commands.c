#include "battle.h"

/* Shadows, and the commands for characters in battle scripts. scriptRun runs a script: it
 * finds the command in the table gActorCommands. a->args[0] is the code, arguments follow. A command
 * returns how many halfwords to go on, or 0: that is all for this frame. Places and angles are in
 * three script variables, in the order x, z, y.
 * The names with kz_ are those of the developers, from the error messages (kz: probably Kazumi
 * Kobayashi, who programmed the battle polygon models and sequences), and so are MoveT, MoveS,
 * PosMoveT, VecMoveT, HopT, Rot, PitchDown, Look and LookPos. The others are ours. */

s32 RotTransPers(SVECTOR *, s32 *, s32 *, s32 *);
s32 abs(s32);

typedef struct { ACTOR_TASK; s32 time; SVECTOR to; } MoveTask;
typedef struct { ACTOR_TASK; s16 time, started; s32 gravity; s16 x, y, z; } HopTask;
typedef struct { ACTOR_TASK; s16 time, turn, rx, rz; u16 angle; s16 speed; u16 *out; VECTOR center; } OvalTask;
typedef struct { ACTOR_TASK; s32 time; VECTOR speed, rot; } RotTask; /* << 12 */
typedef struct { ACTOR_TASK; s16 time, bone; VECTOR speed, rot; } BoneRotTask;
typedef struct { ACTOR_TASK; s16 time, unlock, to, speed; } PitchTask;
typedef struct { ACTOR_TASK; BattleChar *target; s32 bone; } LookTask;
typedef struct { ACTOR_TASK; s16 on, time, a, b, timeOff, timeOn; } BlinkTask;
typedef struct { ACTOR_TASK; s16 time, n, r, g, b, pad1A, dr, dg, db, pad22; CVECTOR to; } ColorTask; /* << 4 */
typedef struct { ACTOR_TASK; s16 light, time; s32 speed; } LightTask;
typedef struct { ACTOR_TASK; s32 time; s16 speed[3], bone; SVECTOR to; } ScaleTask;
typedef struct { ACTOR_TASK; s16 pad, force, time, speed; } RumbleTask;
typedef struct { ACTOR_TASK; Actor *other; s16 bone, otherBone, time, unused1A, unused1C, unused1E, dx, dy, dz; } LinkTask;

typedef struct { u32 dead : 1; } Dead; /* of BattleChar.flags */
typedef struct { POLY_G3 g; DR_TPAGE mode; } ShadowG3;
typedef struct { POLY_G4 g; DR_TPAGE mode; } ShadowG4;
extern struct { s16 n; } FRAMES asm("gFrames"); /* FAKE: as a struct the loads stay in another order */

/* Weights of the three points of a curve, for t = 0, 1/4 ... 1 */
#define curveWeights(w) { \
    t = 0; \
    for (i = 0; i < 5; i++) { \
        s = 0x1000 - t; \
        w[i * 3] = (s * s * 8) >> 12; \
        w[i * 3 + 1] = ((s * t) >> 8) + 0x8000; \
        w[i * 3 + 2] = (t * t * 8) >> 12; \
        t += 0x400; \
    } \
}
#define curvePoint(p, k) { \
    p.vx = (curve[0].vx * w[k] + curve[1].vx * w[k + 1] + curve[2].vx * w[k + 2]) >> 16; \
    p.vy = 0; \
    p.vz = (curve[0].vz * w[k] + curve[1].vz * w[k + 1] + curve[2].vz * w[k + 2]) >> 16; \
}

#define getCasterOrTarget(c, arg) { if (arg[1] == 0) c = lookupCaster(arg[2]); else c = lookupTarget(arg[2]); }

/* Set up a ColorTask for so many frames, ... */
#define startColor(q, from, to, time) { \
    q->r = from.r << 4; \
    q->g = from.g << 4; \
    q->b = from.b << 4; \
    q->dr = ((to.r - from.r) << 4) / time; \
    q->dg = ((to.g - from.g) << 4) / time; \
    q->db = ((to.b - from.b) << 4) / time; \
}
/* ... and go on for t frames. p and q are the same task. */
#define stepColor(p, q, t) { \
    x = p->dr * t; \
    y = p->dg * t; \
    z = p->db * t; \
    p->r += x; \
    p->g += y; \
    p->b += z; \
    if (p->r < 0) p->r = 0; else if (p->r >= 0x1000) p->r = 0xFF0; \
    if (q->g < 0) q->g = 0; else if (q->g >= 0x1000) q->g = 0xFF0; \
    if (q->b < 0) q->b = 0; else if (q->b >= 0x1000) q->b = 0xFF0; \
}
#define copyRGB(d, s) { (d).r = (s).r; (d).g = (s).g; (d).b = (s).b; }

/* cfc2 13 to 15, 4 bits of fraction */
#define gte_ReadBackColor(p) __asm__("cfc2 $12, $13\ncfc2 $13, $14\ncfc2 $14, $15\nsrl $12, $12, 4\nsll $13, $13, 4\nsll $14, $14, 12\nor $12, $12, $13\nor $12, $12, $14\nsw $12, 0(%0)" : : "r"(p) : "$12", "$13", "$14")

/* Error messages (Shift-JIS) */
/* "%s\n  %s: could not find its own data." */
#define NOT_FOUND "%s\n  %s\x82\xC5\x8E\xA9\x95\xAA\x82\xCC\x8F\xEE\x95\xF1\x82\xAA\x8C\xA9\x82\xC2\x82\xA9\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x82\xC5\x82\xB5\x82\xBD\x81\x42\n"
/* "%s\n  %s returned NULL." */
#define IS_NULL "%s\n  %s\x82\xC5NULL\x82\xAA\x95\xD4\x82\xB3\x82\xEA\x82\xDC\x82\xB5\x82\xBD\x81\x42\n"
/* "%s\n  There is no element with this number." Element: a part of a model */
#define NO_BONE "%s\n  \x8Ew\x92\xE8\x82\xB3\x82\xEA\x82\xBD\x83G\x83\x8C\x83\x81\x83\x93\x83g\x94\xD4\x8D\x86\x82\xCD\x81\x41\x91\xB6\x8D\xDD\x82\xB5\x82\xDC\x82\xB9\x82\xF1\x81\x42\n"
/* "Kz_procLight()\n  The new kz_procLight process was removed although there is none." */
#define NO_NEW_LIGHT "Kz_procLight()\012  \220V\202\265\202\242kz_procLight\203v\203\215\203Z\203X\202\252\202\310\202\242\202\314\202\311\215\355\217\234\202\263\202\352\202\334\202\265\202\275\201B\012"
/* "No caster / target is given.", in two wordings */
#define NO_CASTER "\x83\x4C\x83\x83\x83\x58\x83\x5E\x81\x5B\x8E\x77\x92\xE8\x82\xB3\x82\xEA\x82\xC4\x82\xDC\x82\xB9\x82\xF1\x81\x42\n"
#define NO_TARGET "\x83\x5E\x81\x5B\x83\x51\x83\x62\x83\x67\x8E\x77\x92\xE8\x82\xB3\x82\xEA\x82\xC4\x82\xDC\x82\xB9\x82\xF1\x81\x42\n"
#define NO_CASTER2 "\x83\x4C\x83\x83\x83\x58\x83\x5E\x81\x5B\x8E\x77\x92\xE8\x82\xB3\x82\xEA\x82\xC4\x82\xC8\x82\xA2\x82\xC5\x82\xB7\x81\x42\n"
#define NO_TARGET2 "\x83\x5E\x81\x5B\x83\x51\x83\x62\x83\x67\x8E\x77\x92\xE8\x82\xB3\x82\xEA\x82\xC4\x82\xC8\x82\xA2\x82\xC5\x82\xB7\x81\x42\n"

void moveTask(MoveTask *task);
void ovalTask(OvalTask *task);
void hopTask(HopTask *task);
void rotTask(RotTask *task);

/* Where the shadow of a point falls on the ground, with this light; not farther than 0xC00. */
void shadowOnGround(SVECTOR *light, SVECTOR *point, SVECTOR *out) {
    VECTOR squares, unit;
    s32 r;

    squares.vx = point->vx - light->vx;
    squares.vy = point->vy - light->vy;
    squares.vz = point->vz - light->vz;
    if ((__builtin_abs(squares.vx) > 0x4000) | (__builtin_abs(squares.vy) > 0x4000) | (__builtin_abs(squares.vz) > 0x4000)) {
        squares.vx = 0;
        squares.vy = 0x1000;
        squares.vz = 0;
    }
    VectorNormal(&squares, &unit);
    squares.vy = 0;
    Square0(&squares, &squares);
    r = SquareRoot0(squares.vx + squares.vz);
    if (unit.vy > 0) {
        if (r > 0x20) {
            r = point->vy * r / (light->vy - point->vy);
            if (r > 0xC00) {
                r = 0xC00;
            }
        } else {
            r = 0;
        }
    } else {
        r = 0xC00;
    }
    out->vx = point->vx + (unit.vx * r >> 12);
    out->vy = 0;
    out->vz = point->vz + (unit.vz * r >> 12);
}

/* Draw one side of a small shadow: a curve from curve[0] to curve[2] that bends to curve[1], with the middle
 * of the shadow as four triangles. Each has its own draw mode: subtract from what is there. */
void shadowDrawSideSmall(Actor *actor, u32 *ot, SVECTOR *middle, SVECTOR *curve) {
    SVECTOR corner, nextCorner;
    s32 w[16];
    s32 flg, depth0, depth1, depth2;
    ShadowG3 *shadow = (ShadowG3 *)gPacket;
    s32 depthShift = gDepthShift;
    s32 lim = (1 << (0xE - depthShift)) - 1;
    s32 i, j, t, shade, z, s, nearest;
    u32 *otEntry;

    if ((u8 *)(shadow + 4) < gPacketEnd) {
        /* fainter when it jumps */
        i = (actor->pos.vy >> 12) + actor->bones->pos.vy;
        if (i < 0) {
            shade = gShadowDark - -i * gShadowDark / 1024;
            if (shade < 8) {
                shade = 8;
            }
        } else {
            shade = gShadowDark;
        }
        shade |= (shade << 16) | (shade << 8);
        curveWeights(w);
        curvePoint(nextCorner, 0);
        for (j = 0; j < 4; j++) {
            corner = nextCorner;
            curvePoint(nextCorner, (j + 1) * 3);
            gte_ldv3(middle, &corner, &nextCorner);
            gte_rtpt();
            gte_stflg(&flg);
            if (flg < 0) {
                continue;
            }
            gte_stsxy3(&shadow->g.x0, &shadow->g.x1, &shadow->g.x2);
            gte_stsz3(&depth0, &depth1, &depth2);
            nearest = depth1;
            if (depth0 < nearest) {
                nearest = depth0;
            }
            depth0 = nearest;
            z = depth2;
            if (nearest < z) {
                z = nearest;
            }
            z >>= depthShift + 2;
            z += 0x19;
            if (z > lim) {
                z = lim;
            }
            otEntry = &ot[z];
            *(u32 *)&shadow->g.r0 = shade | 0x32000000;
            *(u32 *)&shadow->g.r1 = 0;
            *(u32 *)&shadow->g.r2 = 0;
            gte_AddPrim(otEntry, shadow, 0x0600);
            shadow->mode.tag.len = 1;
            shadow->mode.code[0] = 0xE1000240;
            addPrim(otEntry, &shadow->mode);
            shadow++;
        }
        gPacket = (u8 *)shadow;
    }
}

/* The same for a big shadow: each triangle is cut into a small one and three quads. */
void shadowDrawSideBig(Actor *actor, u32 *ot, SVECTOR *middle, SVECTOR *curve) {
    s32 col[4];
    SVECTOR points[7];
    SVECTOR corner, nextCorner, stepA, stepB;
    s32 w[16];
    s32 flg, sxy, flg2, z;
    ShadowG3 *shadow = (ShadowG3 *)gPacket;
    s32 depthShift = gDepthShift;
    s32 lim = (1 << (0xE - depthShift)) - 1;
    s32 i, j, t, shade, s, r, k, n;
    DR_TPAGE *tpage;
    ShadowG4 *g;

    if ((u8 *)shadow + 0x2A0 < gPacketEnd) {
        i = (actor->pos.vy >> 12) + actor->bones->pos.vy;
        if (i < 0) {
            shade = gShadowDark - -i * gShadowDark / 1024;
            if (shade < 8) {
                shade = 8;
            }
        } else {
            shade = gShadowDark;
        }
        r = shade / 4;
        shade |= (shade << 16) | (shade << 8);
        col[0] = (r * 3) | ((r * 3) << 8) | ((r * 3) << 16);
        col[1] = (r * 2) | ((r * 2) << 8) | ((r * 2) << 16);
        col[2] = r | (r << 8) | (r << 16);
        col[3] = 0;
        curveWeights(w);
        curvePoint(nextCorner, 0);
        for (j = 0; j < 4; j++) {
            i = j + 1;
            k = i * 3;
            corner = nextCorner;
            curvePoint(nextCorner, k);
            stepA.vx = (corner.vx - middle->vx) / 4;
            stepA.vz = (corner.vz - middle->vz) / 4;
            stepB.vx = (nextCorner.vx - middle->vx) / 4;
            stepB.vz = (nextCorner.vz - middle->vz) / 4;
            for (i = 1, n = 1; i < 4; i++, n += 2) {
                points[n].vx = middle->vx + stepA.vx * i;
                points[n].vz = middle->vz + stepA.vz * i;
                points[n].vy = 0;
                points[n + 1].vx = middle->vx + stepB.vx * i;
                points[n + 1].vz = middle->vz + stepB.vz * i;
                points[n + 1].vy = 0;
            }
            g = (ShadowG4 *)shadow;
            for (i = 0; i < 3; i++) {
                /* for i = 2 the last two are points[7] and points[8]: corner and nextCorner, which follow in memory */
                gte_ldv3(&points[i * 2 + 1], &points[i * 2 + 2], &points[i * 2 + 3]);
                gte_rtpt();
                gte_stflg(&flg);
                gte_stsxy0(&sxy);
                gte_ldv0(&points[i * 2 + 4]);
                gte_rtps();
                gte_stflg(&flg2);
                flg |= flg2;
                if (flg < 0) {
                    continue;
                }
                gte_stsxy3(&g->g.x1, &g->g.x2, &g->g.x3);
                gte_avsz4();
                gte_stotz(&z);
                z >>= depthShift;
                if (z > lim) {
                    z = lim;
                }
                *(u32 *)&g->g.r0 = col[i] | 0x3A000000;
                *(u32 *)&g->g.r1 = col[i];
                *(u32 *)&g->g.r2 = *(u32 *)&g->g.r3 = col[i + 1];
                *(s32 *)&g->g.x0 = sxy;
                gte_AddPrim(&ot[z], g, 0x0800);
                tpage = &g->mode;
                tpage->tag.len = 1;
                tpage->code[0] = 0xE1000240;
                addPrim(&ot[z], tpage);
                g++;
            }
            shadow = (ShadowG3 *)g;
            gte_ldv3(middle, &points[1], &points[2]);
            gte_rtpt();
            gte_stflg(&flg);
            if (flg < 0) {
                continue;
            }
            gte_stsxy3(&shadow->g.x0, &shadow->g.x1, &shadow->g.x2);
            gte_avsz4();
            gte_stotz(&z);
            z >>= depthShift;
            if (z > lim) {
                z = lim;
            }
            *(u32 *)&shadow->g.r0 = shade | 0x32000000;
            *(u32 *)&shadow->g.r1 = col[0];
            *(u32 *)&shadow->g.r2 = col[0];
            gte_AddPrim(&ot[z], shadow, 0x0600);
            tpage = &shadow->mode;
            tpage->tag.len = 1;
            tpage->code[0] = 0xE1000240;
            addPrim(&ot[z], tpage);
            shadow++;
        }
        gPacket = (u8 *)shadow;
    }
}

/* Draw the shadow of a character: the corners of its box and the point where the shadow of its
 * middle ends, with curves between them. */
void shadowDraw(Actor *actor, u32 *ot) {
    MATRIX matrixBack, matrixFront;
    SVECTOR angle;
    SVECTOR v[5];
    SVECTOR middle;
    SVECTOR corners[3];
    SVECTOR lowest, highest;
    s32 i, n, side, max, r, k;

    lowest.vx = actor->min.vx - 0x80;
    lowest.vz = actor->min.vz - 0x80;
    lowest.vy = actor->min.vy;
    highest.vx = actor->max.vx + 0x80;
    highest.vz = actor->max.vz + 0x80;
    highest.vy = actor->max.vy;
    v[1].vx = lowest.vx;
    v[1].vz = highest.vz;
    v[2].vx = lowest.vx;
    v[2].vz = lowest.vz;
    v[3].vx = highest.vx;
    v[3].vz = lowest.vz;
    v[4].vx = highest.vx;
    v[4].vz = highest.vz;
    v[1].vy = v[2].vy = v[3].vy = v[4].vy = middle.vy = middle.vx = middle.vz = 0;
    angle.vx = actor->bones->world.t[0];
    angle.vz = actor->bones->world.t[2];
    angle.vy = lowest.vy;
    shadowOnGround(&gShadowLight, &angle, &v[0]);
    /* from the world to the box */
    v[0].vy = 0;
    v[0].vx -= actor->pos.vx >> 12;
    v[0].vz -= actor->pos.vz >> 12;
    angle.vx = -actor->rot.vx;
    angle.vy = -actor->rot.vy;
    angle.vz = -actor->rot.vz;
    RotMatrix(&angle, &matrixBack);
    matrixBack.t[0] = -actor->bones->local.t[0];
    matrixBack.t[1] = 0;
    matrixBack.t[2] = -actor->bones->local.t[2];
    SetRotMatrix(&matrixBack);
    SetTransMatrix(&matrixBack);
    gte_ldv0(&v[0]);
    gte_rt();
    gte_stlvsv(&v[0]);
    /* which sides it sticks out of */
    side = v[0].vx < lowest.vx;
    if (highest.vx < v[0].vx) {
        side |= 2;
    }
    if (v[0].vz < lowest.vz) {
        side |= 4;
    }
    if (highest.vz < v[0].vz) {
        side |= 8;
    }
    side <<= 3;
    angle.vx = angle.vz = angle.vy = 0;
    RotMatrix(&angle, &matrixFront);
    matrixFront.t[0] = actor->bones->local.t[0];
    matrixFront.t[1] = 0;
    matrixFront.t[2] = actor->bones->local.t[2];
    RotMatrix(&actor->rot, &matrixBack);
    matrixBack.t[0] = actor->pos.vx >> 12;
    matrixBack.t[1] = 0;
    matrixBack.t[2] = actor->pos.vz >> 12;
    CompMatrix(&matrixBack, &matrixFront, &matrixBack);
    CompMatrix(gActorCamera, &matrixBack, &matrixBack);
    SetRotMatrix(&matrixBack);
    SetTransMatrix(&matrixBack);
    max = 0;
    n = gShadowCorners[side + 7];
    for (i = 0; i < n; i++) {
        corners[0] = v[gShadowCorners[side + i]];
        corners[0].vx -= middle.vx;
        corners[0].vz -= middle.vz;
        r = SquareRoot0(corners[0].vx * corners[0].vx + corners[0].vz * corners[0].vz);
        if (max < r) {
            max = r;
        }
    }
    n = gShadowCorners[side + 7];
    for (i = 0; i < n; i++) {
        k = side + i;
        corners[0] = v[gShadowCorners[k]];
        corners[1] = v[gShadowCorners[k + 1]];
        corners[2] = v[gShadowCorners[k + 2]];
        if (max < 0x400) {
            shadowDrawSideSmall(actor, ot, &middle, corners);
        } else {
            shadowDrawSideBig(actor, ot, &middle, corners);
        }
    }
}

/* Wait for one frame. */
s32 scriptWaitFrame(Actor *actor) {
    actor->args++;
    return 0;
}

/* Draw the character in another way, and set flags for it. */
s32 scriptMirror(Actor *actor) {
    s16 *arg = actor->args;

    actorSetDraw(actor, actorDrawMirrored);
    actorSetFlags(actor, arg[1]);
    return 2;
}

/* Script command: the actor is not mirrored any more. */
s32 scriptMirrorOff(Actor *actor) {
    actorResetDraw(actor);
    actorClearFlags(actor, ACTOR_MIRROR_X | ACTOR_MIRROR_Y | ACTOR_MIRROR_Z);
    return 1;
}

/* For debugging: the command stopper has stopped a movement. Prints nothing in the finished game. */
void debugStopped(char *what, char *stopper) {
}

INCLUDE_RODATA("asm/ov_battle/nonmatchings/actor_commands", gDebugStoppedText);

/* Stop the moves of an actor in a straight line. stopper: who stops them, for the debug message. */
void stopMove(Actor *actor, char *stopper) {
    ActorTask *task = 0;

    while ((task = actorTaskNext(task, moveTask)) != 0) {
        ActorTask *prev = task->prev;

        if (task->actor == actor) {
            debugStopped("Move", stopper);
            actorTaskEnd(task);
            task = prev;
        }
    }
}

/* Unlike the others, this one only says it: the hop goes on. */
void reportHop(Actor *actor, char *stopper) {
    ActorTask *task = 0;

    while ((task = actorTaskNext(task, hopTask)) != 0) {
        if (task->actor == actor) {
            debugStopped("Hop", stopper);
        }
    }
}

/* Stop its moves along an oval. */
void stopOvalMove(Actor *actor, char *stopper) {
    ActorTask *task = 0;

    while ((task = actorTaskNext(task, ovalTask)) != 0) {
        ActorTask *prev = task->prev;

        if (task->actor == actor) {
            debugStopped("OvalMove", stopper);
            actorTaskEnd(task);
            task = prev;
        }
    }
}

/* Stop its rotations. */
void stopRotation(Actor *actor, char *stopper) {
    ActorTask *task = 0;

    while ((task = actorTaskNext(task, rotTask)) != 0) {
        ActorTask *prev = task->prev;

        if (task->actor == actor) {
            debugStopped("Rotation", stopper);
            actorTaskEnd(task);
            task = prev;
        }
    }
}

/* Move to a place in so many frames. */
MoveTask *moveToStart(Actor *actor, VECTOR *to, s32 time) {
    MoveTask *t = actorTaskStart(actor, moveTask);

    t->actor = actor;
    t->time = time;
    actor->speed.vx = (to->vx - actor->pos.vx) / time;
    actor->speed.vz = (to->vz - actor->pos.vz) / time;
    actor->speed.vy = (to->vy - actor->pos.vy) / time;
    return t;
}

/* Task: move an actor in a straight line; at the end it is exactly at the goal. */
void moveTask(MoveTask *task) {
    s32 n = task->time;
    s32 frames = gFrames;
    Actor *actor = task->actor;

    if (frames < n) {
        n = frames;
    }
    actor->pos.vx += actor->speed.vx * n;
    actor->pos.vy += actor->speed.vy * n;
    actor->pos.vz += actor->speed.vz * n;
    if ((task->time -= frames) <= 0) {
        actor->pos.vx = task->to.vx << 12;
        actor->pos.vy = task->to.vy << 12;
        actor->pos.vz = task->to.vz << 12;
        actor->speed.vx = actor->speed.vy = actor->speed.vz = 0;
        actorTaskEnd(task);
    }
}

/* Start a movement whose speed is set. If the command comes late, catch up at once. */
void moveStart(Actor *actor, s32 time, SVECTOR *to) {
    s32 n = time + actor->late;

    actor->moveTime = time;
    if (n > 0) {
        MoveTask *task = actorTaskStart(actor, moveTask);

        task->actor = actor;
        task->time = n;
        task->to = *to;
        if (actor->late < 0) {
            n = -actor->late;
            actor->pos.vx += actor->speed.vx * n;
            actor->pos.vy += actor->speed.vy * n;
            actor->pos.vz += actor->speed.vz * n;
        }
    } else {
        actor->pos.vx = to->vx << 12;
        actor->pos.vy = to->vy << 12;
        actor->pos.vz = to->vz << 12;
        actor->speed.vx = actor->speed.vy = actor->speed.vz = 0;
    }
}

/* Walk up to target arg[1] in arg[2] frames. */
s32 MoveT(Actor *actor) {
    char *name = "MoveT";
    s16 *arg = actor->args;
    s32 id = arg[1];
    s32 n = arg[2];
    BattleChar *who;
    Actor *other;
    s32 k;
    Short3 t;
    VECTOR v;
    s32 dist;

    stopMove(actor, name);
    reportHop(actor, name);
    stopOvalMove(actor, name);
    who = lookupTarget(id);
    if (!who) {
        errorStop();
    }
    other = who->actor;
    dirAndDistToTouch(actor, other, &v, &dist, 0xF);
    t.v[0] = (actor->pos.vx + v.vx * dist) >> 12;
    t.v[1] = (actor->pos.vy + v.vy * dist) >> 12;
    t.v[2] = (actor->pos.vz + v.vz * dist) >> 12;
    k = dist / n;
    actor->speed.vx = v.vx * k;
    actor->speed.vy = v.vy * k;
    dist = k;
    actor->speed.vz = v.vz * k;
    moveStart(actor, n, (SVECTOR *)&t);
    return 3;
}

/* Walk up to target arg[1] with speed arg[2]. */
s32 MoveS(Actor *actor) {
    char *name = "MoveS";
    s16 *arg = actor->args;
    s32 id = arg[1];
    s32 n = arg[2];
    BattleChar *who;
    Actor *other;
    Short3 t;
    VECTOR v;
    s32 dist;

    stopMove(actor, name);
    reportHop(actor, name);
    stopOvalMove(actor, name);
    who = lookupTarget(id);
    if (!who) {
        errorStop();
    }
    other = who->actor;
    dirAndDistToTouch(actor, other, &v, &dist, 0xF);
    t.v[0] = (actor->pos.vx + v.vx * dist) >> 12;
    t.v[1] = (actor->pos.vy + v.vy * dist) >> 12;
    t.v[2] = (actor->pos.vz + v.vz * dist) >> 12;
    actor->speed.vx = v.vx * n;
    actor->speed.vy = v.vy * n;
    actor->speed.vz = v.vz * n;
    moveStart(actor, dist / n, (SVECTOR *)&t);
    return 3;
}

/* Go to the place in variables arg[1] and up, in arg[2] frames. */
s32 PosMoveT(Actor *actor) {
    Short3 v;
    s16 *arg = actor->args;
    s16 *value = scriptVar(actor, arg[1]);
    s16 n = arg[2];

    stopMove(actor, "PosMoveT");
    reportHop(actor, "PosMoveT");
    stopOvalMove(actor, "PosMoveT");
    v.v[0] = value[0];
    v.v[2] = value[1];
    v.v[1] = value[2];
    actor->speed.vx = ((v.v[0] << 12) - actor->pos.vx) / n;
    actor->speed.vy = ((v.v[1] << 12) - actor->pos.vy) / n;
    actor->speed.vz = ((v.v[2] << 12) - actor->pos.vz) / n;
    moveStart(actor, n, (SVECTOR *)&v);
    return 3;
}

/* Go in the direction in variables arg[1] and up, for arg[2] frames, with speed arg[3]. */
s32 VecMoveT(Actor *actor) {
    char *name = "VecMoveT";
    s16 *arg = actor->args;
    s16 *v;
    s16 speed, n;
    Short3 t;

    stopMove(actor, name);
    reportHop(actor, name);
    stopOvalMove(actor, name);
    v = scriptVar(actor, arg[1]);
    speed = arg[3];
    actor->speed.vx = v[0] * speed;
    actor->speed.vy = v[2] * speed;
    actor->speed.vz = v[1] * speed;
    n = arg[2];
    t.v[0] = (actor->pos.vx + actor->speed.vx * n) >> 12;
    t.v[1] = (actor->pos.vy + actor->speed.vy * n) >> 12;
    t.v[2] = (actor->pos.vz + actor->speed.vz * n) >> 12;
    moveStart(actor, n, (SVECTOR *)&t);
    return 4;
}

/* Does nothing. */
s32 scriptNop0E(void) {
    return 5;
}

/* Get the direction it moves in. */
s32 scriptGetMoveDir(Actor *actor) {
    VECTOR v;
    s16 *value = scriptVar(actor, actor->args[1]);

    v.vx = actor->speed.vx >> 8;
    v.vy = actor->speed.vy >> 8;
    v.vz = actor->speed.vz >> 8;
    VectorNormal(&v, &v);
    value[0] = v.vx;
    value[2] = v.vy;
    value[1] = v.vz;
    return 2;
}

/* Does nothing. */
s32 scriptNop10(void) {
    return 2;
}

/* Move on an oval and look ahead. */
void ovalTask(OvalTask *task) {
    VECTOR v, w;
    Actor *actor = task->actor;
    s16 t;
    s32 turnBy;

    t = task->time;
    if (task->time > gFrames) {
        t = gFrames;
    }
    turnBy = task->speed * t;
    task->angle += turnBy;
    ovalPoint(task->rx, task->rz, task->turn, (s16)task->angle, &v);
    w.vx = v.vz + task->center.vx;
    w.vy = v.vy;
    w.vz = v.vx + task->center.vz;
    v.vx = (w.vx - actor->pos.vx) >> 8;
    v.vy = 0;
    v.vz = (w.vz - actor->pos.vz) >> 8;
    VectorNormal(&v, &v);
    actor->speed = v;
    actor->rot.vy = -ratan2(v.vx, -v.vz);
    actor->pos = w;
    *task->out = task->angle;
    task->time -= gFrames;
    if (task->time <= 0) {
        actorTaskEnd(task);
        actor->speed.vz = 0;
        actor->speed.vy = 0;
        actor->speed.vx = 0;
    }
}

/* Go to a character on an oval. arg[1], arg[2]: which one; [3]: which side of it;
 * [4]: how wide the oval is; [5]: speed; [6]: variable for the angle; [7]: variable with the
 * angle at the end. */
s32 kz_OvalMoveS(Actor *actor) {
    VECTOR v;
    VECTOR dir;
    VECTOR center;

    struct {
        MATRIX m;
    } place;
    u32 len;
    s16 *arg = actor->args;
    BattleChar *who;
    Actor *other;
    OvalTask *task;
    s32 ang, time;
    u32 r;

    stopMove(actor, "OvalMoveS");
    reportHop(actor, "OvalMoveS");
    stopOvalMove(actor, "OvalMoveS");
    stopRotation(actor, "OvalMoveS");
    getCasterOrTarget(who, arg);
    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_OvalMoveS()", gWhoNames[arg[1]]);
    }
    other = who->actor;
    switch (arg[3]) {
    case 5:
        actorPlaceToTouch(actor, other, &v, 0xF);
        break;
    case 6:
        charPlace(&place.m, 4, 0);
        v.vx = place.m.t[0] << 12;
        v.vy = place.m.t[1] << 12;
        v.vz = place.m.t[2] << 12;
        break;
    default:
        actorGetSidePos(other, arg[3], &v);
        break;
    }
    v.vy = 0;
    dirAndDistGround(&actor->pos, &v, &dir, (s32 *)&len);
    ang = -ratan2(dir.vx, -dir.vz);
    r = len * arg[4] >> 12;
    center.vx = actor->pos.vx + dir.vx * (len >> 1);
    center.vy = actor->pos.vy;
    center.vz = actor->pos.vz + dir.vz * (len >> 1);
    time = *scriptVar(actor, arg[7]) / abs(arg[5]);
    task = actorTaskStart(actor, ovalTask);
    task->actor = actor;
    task->time = actor->late + time;
    task->turn = ang;
    task->rz = (s32)r / 2;
    task->rx = len >> 1;
    task->speed = arg[5];
    task->angle = arg[5] * abs(actor->late);
    task->out = (u16 *)scriptVar(actor, arg[6]);
    task->center = center;
    actor->moveTime = time;
    return 8;
}

/* The place in the battle where it belongs. */
s32 kz_GetStandPos(Actor *actor) {
    s16 *value = scriptVar(actor, actor->args[1]);
    BattleChar *who = findBattleChar(actor);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_GetStandPos()", gWhoNames[2]);
    }
    value[0] = who->pos.vx;
    value[1] = who->pos.vz;
    value[2] = who->pos.vy;
    return 2;
}

/* A place at another character; sides as in OvalMoveS. */
s32 kz_GetPos(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who;
    Actor *other;
    s16 *r;
    VECTOR v;
    MATRIX matrix;

    getCasterOrTarget(who, arg);
    if (!who) {
        errorPrint(NOT_FOUND, "kz_GetPos()", gWhoNames[arg[1]]);
    }
    other = who->actor;
    r = scriptVar(actor, arg[4]);
    switch (arg[3]) {
    case 5:
        actorPlaceToTouch(actor, other, &v, 0xF);
        break;
    case 6:
        charPlace(&matrix, 4, 0);
        v.vx = matrix.t[0] << 12;
        v.vy = matrix.t[1] << 12;
        v.vz = matrix.t[2] << 12;
        break;
    default:
        actorGetSidePos(other, arg[3], &v);
        break;
    }
    r[0] = v.vx >> 12;
    r[1] = v.vz >> 12;
    r[2] = v.vy >> 12;
    return 5;
}

/* Set the position. */
s32 scriptSetPos(Actor *actor) {
    s16 *r = scriptVar(actor, actor->args[1]);

    actor->pos.vx = r[0] << 12;
    actor->pos.vz = r[1] << 12;
    actor->pos.vy = r[2] << 12;
    return 2;
}

/* The place next to another character. */
s32 kz_GetApproachPos(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who;
    Actor *other;
    s16 *r;
    VECTOR v;
    s32 dist;

    getCasterOrTarget(who, arg);
    if (!who) {
        errorPrint(NOT_FOUND, "kz_GetApproachPos()", gWhoNames[arg[1]]);
    }
    other = who->actor;
    r = scriptVar(actor, arg[3]);
    dirAndDistToTouch(actor, other, &v, &dist, 0xF);
    r[0] = (actor->pos.vx + v.vx * dist) >> 12;
    r[1] = (actor->pos.vz + v.vz * dist) >> 12;
    r[2] = (actor->pos.vy + v.vy * dist) >> 12;
    return 4;
}

/* The same, for bone arg[4] of this one. */
s32 kz_GetApproachPos2(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who;
    Actor *other;
    s16 *r;
    VECTOR v;
    s32 dist;

    getCasterOrTarget(who, arg);
    if (!who) {
        errorPrint(NOT_FOUND, "kz_GetApproachPos2()", gWhoNames[arg[1]]);
    }
    other = who->actor;
    r = scriptVar(actor, arg[3]);
    dirAndDistToTouch(actor, other, &v, &dist, arg[4]);
    r[0] = (actor->pos.vx + v.vx * dist) >> 12;
    r[1] = (actor->pos.vz + v.vz * dist) >> 12;
    r[2] = (actor->pos.vy + v.vy * dist) >> 12;
    return 5;
}

/* The place of bone arg[3] of a character. */
s32 kz_GetELPos(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who;
    s16 *r;
    VECTOR v;

    getCasterOrTarget(who, arg);
    if (!who) {
        errorPrint(NOT_FOUND, "kz_GetELPos()", gWhoNames[arg[1]]);
    }
    r = scriptVar(actor, arg[4]);
    actorGetPointPos(who->actor, arg[3], &v);
    r[0] = v.vx;
    r[1] = v.vz;
    r[2] = v.vy;
    return 5;
}

/* Raito: ratio. A point on the way to another character, arg[5] / 4096 of the distance. */
s32 kz_GetRaitoPos(Actor *actor) {
    VECTOR from, to, dir;
    MATRIX matrix;
    s32 distance;
    s16 *arg = actor->args;
    s16 *r;
    BattleChar *who;
    Actor *other;

    getCasterOrTarget(who, arg);
    if (!who) {
        errorPrint(NOT_FOUND, "kz_GetRaitoPos()", gWhoNames[arg[1]]);
    }
    other = who->actor;
    r = scriptVar(actor, arg[4]);
    switch (arg[3]) {
    case 5:
        actorPlaceToTouch(actor, other, &to, 0xF);
        break;
    case 6:
        charPlace(&matrix, 4, 0);
        to.vx = matrix.t[0] << 12;
        to.vy = matrix.t[1] << 12;
        to.vz = matrix.t[2] << 12;
        break;
    default:
        actorGetSidePos(other, arg[3], &to);
        break;
    }
    from = actor->pos;
    dirAndDistGround(&from, &to, &dir, &distance);
    distance = distance * arg[5] / 4096;
    r[0] = (from.vx + dir.vx * distance) >> 12;
    r[1] = (from.vz + dir.vz * distance) >> 12;
    r[2] = (from.vy + dir.vy * distance) >> 12;
    return 6;
}

/* Arg[4] units in front of a character, for the angle in variable arg[3].
 * Original bug: the error text is chosen by arg[2], not arg[1]. */
s32 kz_GetLenPos(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who;
    Actor *other;
    s16 *angle;
    s16 *r;
    s32 len;
    VECTOR v;

    getCasterOrTarget(who, arg);
    if (!who) {
        errorPrint(NOT_FOUND, "kz_GetLenPos()", gWhoNames[arg[2]]);
    }
    other = who->actor;
    angle = scriptVar(actor, arg[3]);
    r = scriptVar(actor, arg[5]);
    len = arg[4];
    v = other->pos;
    r[0] = (v.vx + -rsin(angle[0]) * len) >> 12;
    r[1] = (v.vz + -rcos(angle[0]) * len) >> 12;
    r[2] = v.vy >> 12;
    return 6;
}

/* One unit from bone arg[3] of a character, 60 degrees up from this one. */
s32 kz_GetKabuShockPos(Actor *actor) {
    VECTOR dir, v;
    SVECTOR rot;
    MATRIX matrix, unused;
    s32 dist;
    s16 *arg = actor->args;
    s16 *r;
    BattleChar *who = 0;
    s16 kind;

    kind = arg[1];
    switch (arg[1]) {
    case 0:
        who = lookupCaster(arg[2]);
        break;
    case 1:
        who = lookupTarget(arg[2]);
        break;
    case 2:
        who = lookupChar(arg[2]);
        break;
    }
    if (!who) {
        errorPrint(NOT_FOUND, "kz_GetKabuShockPos()", gWhoNames[kind]);
    }
    actorGetPointPos(who->actor, arg[3], &v);
    v.vx <<= 12;
    v.vy <<= 12;
    v.vz <<= 12;
    dirAndDistGround(&v, &actor->pos, &dir, &dist);
    rot.vy = ratan2(-dir.vx, -dir.vz);
    rot.vx = 0x2AA;
    rot.vz = 0;
    RotMatrixZYX(&rot, &matrix);
    dir.vx = 0;
    dir.vy = 0;
    dir.vz = -0x1000;
    ApplyMatrixLV(&matrix, &dir, &dir);
    r = scriptVar(actor, arg[4]);
    r[0] = dir.vx + (v.vx >> 12);
    r[1] = dir.vz + (v.vz >> 12);
    r[2] = dir.vy + (v.vy >> 12);
    return 5;
}

/* Hop: move with gravity. */
void hopTask(HopTask *task) {
    s16 n = task->time;
    Actor *actor = task->actor;
    HopTask *hop = task;
    s32 i;

    if (gFrames < n) {
        n = gFrames;
    }
    if (n > 0) {
        actor->pos.vx += actor->speed.vx * n;
        actor->pos.vz += actor->speed.vz * n;
        if (task->started == 0) {
            task->started += 1;
            actor->pos.vy -= actor->speed.vy / 2;
        }
        i = n;
        do {
            actor->pos.vy += actor->speed.vy;
            actor->speed.vy += hop->gravity;
        } while (--i != 0);
    }
    if ((hop->time -= gFrames) <= 0) {
        actor->pos.vx = hop->x << 12;
        actor->pos.vy = hop->y << 12;
        actor->pos.vz = hop->z << 12;
        actor->speed.vx = actor->speed.vy = actor->speed.vz = 0;
        actorTaskEnd(task);
    }
}

/* Hop to a place in so many frames; top is where it will be after half the time. */
HopTask *hopStart(Actor *actor, VECTOR *to, VECTOR *top, s32 time, s32 gravity) {
    s32 h;
    s32 speedX, speedY, speedZ, dy, square;
    HopTask *t;

    stopMove(actor, "HopT");
    reportHop(actor, "HopT");
    stopOvalMove(actor, "HopT");
    speedX = (to->vx - actor->pos.vx) / time;
    speedY = (to->vy - actor->pos.vy) / time;
    actor->speed.vx = speedX;
    speedZ = (to->vz - actor->pos.vz) / time;
    h = time / 2;
    speedY -= gravity * h;
    dy = speedY * h;
    square = h * h;
    actor->speed.vy = speedY;
    actor->speed.vz = speedZ;
    top->vx = actor->pos.vx + actor->speed.vx * h;
    top->vz = actor->pos.vz + actor->speed.vz * h;
    top->vy = actor->pos.vy + (dy + gravity / 2 * square);
    t = actorTaskStart(actor, hopTask);
    t->actor = actor;
    t->time = time;
    t->started = 0;
    t->x = to->vx >> 12;
    t->y = to->vy >> 12;
    t->z = to->vz >> 12;
    t->gravity = gravity;
    return t;
}

/* Up: get there when the speed is just 0. */
HopTask *hopUpStart(Actor *actor, VECTOR *to, s32 time) {
    s32 speedX, g, speedZ;
    HopTask *hop;

    stopMove(actor, "HopT");
    reportHop(actor, "HopT");
    stopOvalMove(actor, "HopT");
    speedX = (to->vx - actor->pos.vx) / time;
    g = -((to->vy - actor->pos.vy) * 2) / (time * time);
    actor->speed.vx = speedX;
    speedZ = (to->vz - actor->pos.vz) / time;
    actor->speed.vy = -(g * time);
    actor->speed.vz = speedZ;
    hop = actorTaskStart(actor, hopTask);
    hop->actor = actor;
    hop->time = time;
    hop->started = 0;
    hop->x = to->vx >> 12;
    hop->y = to->vy >> 12;
    hop->z = to->vz >> 12;
    hop->gravity = g;
    /* original bug: no return, but hop is still in the right register */
}

/* Down: start with speed 0. */
HopTask *hopDownStart(Actor *actor, VECTOR *to, s32 time) {
    s32 g, speedZ;
    HopTask *hop;

    stopMove(actor, "HopT");
    reportHop(actor, "HopT");
    stopOvalMove(actor, "HopT");
    g = to->vy;
    actor->speed.vx = (to->vx - actor->pos.vx) / time;
    speedZ = (to->vz - actor->pos.vz) / time;
    g = ((g - actor->pos.vy) * 2) / (time * time);
    actor->speed.vy = 0;
    actor->speed.vz = speedZ;
    hop = actorTaskStart(actor, hopTask);
    hop->actor = actor;
    hop->time = time;
    hop->started = 0;
    hop->x = to->vx >> 12;
    hop->y = to->vy >> 12;
    hop->z = to->vz >> 12;
    hop->gravity = g;
    /* no return here either */
}

/* Catch up, if the command came late. */
void hopCatchUp(Actor *actor, HopTask *hop) {
    if (hop->time > 0) {
        s32 h = actor->late;

        if (h < 0) {
            s32 n = -h;

            actor->pos.vx += actor->speed.vx * n;
            actor->pos.vz += actor->speed.vz * n;
            hop->started += 1;
            actor->pos.vy -= actor->speed.vy / 2;
            while (n != 0) {
                actor->pos.vy += actor->speed.vy;
                actor->speed.vy += hop->gravity;
                n--;
            }
        }
    } else {
        actor->pos.vx = hop->x << 12;
        actor->pos.vy = hop->y << 12;
        actor->pos.vz = hop->z << 12;
        actor->speed.vx = actor->speed.vy = actor->speed.vz = 0;
        actorTaskEnd(hop);
    }
}

/* Jump to the place in variables arg[1] and up, in arg[3] frames. Variables arg[2] and up
 * get the highest point. */
s32 HopT(Actor *actor) {
    s16 *arg = actor->args;
    s16 *goal = scriptVar(actor, arg[1]);
    s16 *topVar;
    HopTask *hop;
    VECTOR to;
    VECTOR top;

    topVar = scriptVar(actor, arg[2]);
    to.vx = goal[0] << 12;
    to.vz = goal[1] << 12;
    to.vy = goal[2] << 12;
    hop = hopStart(actor, &to, &top, arg[3], 0x9CCC);
    hop->time += actor->late;
    topVar[0] = top.vx >> 12;
    topVar[1] = top.vz >> 12;
    topVar[2] = top.vy >> 12;
    hopCatchUp(actor, hop);
    actor->moveTime = arg[3];
    return 4;
}

/* Jump up to a place. */
s32 scriptHopUp(Actor *actor) {
    s16 *arg = actor->args;
    s16 *r = scriptVar(actor, arg[1]);
    VECTOR v;
    HopTask *hop;

    v.vx = r[0] << 12;
    v.vz = r[1] << 12;
    v.vy = r[2] << 12;
    hop = hopUpStart(actor, &v, arg[2]);
    hop->time += actor->late;
    hopCatchUp(actor, hop);
    actor->moveTime = arg[2];
    return 3;
}

/* Fall down to a place. */
s32 scriptHopDown(Actor *actor) {
    s16 *arg = actor->args;
    s16 *r = scriptVar(actor, arg[1]);
    VECTOR v;
    HopTask *hop;

    v.vx = r[0] << 12;
    v.vz = r[1] << 12;
    v.vy = r[2] << 12;
    hop = hopDownStart(actor, &v, arg[2]);
    hop->time += actor->late;
    hopCatchUp(actor, hop);
    actor->moveTime = arg[2];
    return 3;
}

/* Get the rotation. */
s32 scriptGetRot(Actor *actor) {
    s16 *value = scriptVar(actor, actor->args[1]);

    value[0] = actor->rot.vx;
    value[1] = actor->rot.vz;
    value[2] = actor->rot.vy;
    return 2;
}

/* Set the rotation. */
s32 scriptSetRot(Actor *actor) {
    s16 *value = scriptVar(actor, actor->args[1]);

    actor->rot.vx = value[0];
    actor->rot.vz = value[1];
    actor->rot.vy = value[2];
    return 2;
}

/* Task: turn an actor at a steady speed. */
void rotTask(RotTask *task) {
    s32 n = task->time;
    s32 frames = gFrames;
    Actor *actor = task->actor;

    if (frames < n) {
        n = frames;
    }
    task->rot.vx += task->speed.vx * n;
    task->rot.vy += task->speed.vy * n;
    task->rot.vz += task->speed.vz * n;
    actor->rot.vx = (task->rot.vx >> 12) & 0xFFF;
    actor->rot.vy = (task->rot.vy >> 12) & 0xFFF;
    actor->rot.vz = (task->rot.vz >> 12) & 0xFFF;
    if ((task->time -= n) <= 0) {
        actorTaskEnd(task);
    }
}

/* Turn to the angles in variables arg[1] and up, in arg[2] frames. */
s32 Rot(Actor *actor) {
    s16 *arg = actor->args;
    s32 n = arg[2];
    s16 *r;
    SVECTOR to;
    SVECTOR way;
    VECTOR v;
    RotTask *task;
    s32 h;

    stopRotation(actor, "Rot");
    r = scriptVar(actor, arg[1]);
    to.vx = r[0] & 0xFFF;
    to.vz = r[1] & 0xFFF;
    to.vy = r[2] & 0xFFF;
    rotDifference(&actor->rot, &to, &way);
    v.vx = (way.vx << 12) / n;
    v.vz = (way.vz << 12) / n;
    v.vy = (way.vy << 12) / n;
    task = actorTaskStart(actor, rotTask);
    task->actor = actor;
    task->time = n + actor->late;
    task->speed.vx = v.vx;
    task->speed.vy = v.vy;
    task->speed.vz = v.vz;
    task->rot.vx = actor->rot.vx << 12;
    task->rot.vy = actor->rot.vy << 12;
    task->rot.vz = actor->rot.vz << 12;
    if (actor->late < 0) {
        h = actor->late;
        task->rot.vx += task->speed.vx * (h >= 0 ? h : -h);
        h = actor->late;
        task->rot.vy += task->speed.vy * (h >= 0 ? h : -h);
        h = actor->late;
        task->rot.vz += task->speed.vz * (h >= 0 ? h : -h);
        actor->rot.vx = (task->rot.vx >> 12) & 0xFFF;
        actor->rot.vy = (task->rot.vy >> 12) & 0xFFF;
        actor->rot.vz = (task->rot.vz >> 12) & 0xFFF;
    }
    return 3;
}

/* Turn one bone; time 0: forever. */
void boneRotTask(BoneRotTask *task) {
    BoneRotTask *t = task;
    Actor *actor = task->actor;
    s32 n;
    s32 bone;

    if (task->time == 0) {
        n = gFrames;
    } else {
        s16 frames = task->time;

        if (gFrames < task->time) {
            frames = gFrames;
        }
        n = frames;
    }
    t->rot.vx += t->speed.vx * n;
    t->rot.vy += t->speed.vy * n;
    t->rot.vz += t->speed.vz * n;
    bone = t->bone;
    actor->bones[bone].rot.vx = (t->rot.vx >> 12) & 0xFFF;
    actor->bones[bone].rot.vy = (t->rot.vy >> 12) & 0xFFF;
    actor->bones[bone].rot.vz = (t->rot.vz >> 12) & 0xFFF;
    if (t->time != 0) {
        t->time -= n;
        if (t->time <= 0) {
            actorTaskEnd(task);
        }
    }
}

/* Turn bone arg[1] to the angles in variables arg[2] and up, in arg[3] frames. */
s32 scriptBoneRot(Actor *actor) {
    SVECTOR r;
    SVECTOR way;
    VECTOR v;
    s16 *arg;
    BoneRotTask *n, *prev, *t;
    s32 bone, time;
    s16 *w;

    n = 0;
    arg = actor->args;
    bone = arg[1];
    time = arg[3];
    while ((n = actorTaskNext(n, boneRotTask)) != 0) {
        prev = (BoneRotTask *)n->prev;
        if (n->actor == actor && n->bone == bone) {
            actorTaskEnd(n);
            n = prev;
        }
    }
    w = scriptVar(actor, arg[2]);
    r.vx = w[0] & 0xFFF;
    r.vz = w[1] & 0xFFF;
    r.vy = w[2] & 0xFFF;
    if (time != 0) {
        rotDifference(&actor->bones[bone].rot, &r, &way);
        v.vx = (way.vx << 12) / time;
        v.vz = (way.vz << 12) / time;
        v.vy = (way.vy << 12) / time;
        t = actorTaskStart(actor, boneRotTask);
        t->actor = actor;
        t->time = time;
        t->bone = bone;
        t->speed.vx = v.vx;
        t->speed.vy = v.vy;
        t->speed.vz = v.vz;
        t->rot.vx = actor->bones[bone].rot.vx << 12;
        t->rot.vy = actor->bones[bone].rot.vy << 12;
        t->rot.vz = actor->bones[bone].rot.vz << 12;
    } else {
        actor->bones[bone].rot = r;
    }
    return 4;
}

/* Let bone arg[1] turn, with the speeds in variables arg[2] and up. */
s32 scriptBoneSpin(Actor *actor) {
    s16 *arg = actor->args;
    s32 bone = arg[1];
    BoneRotTask *n = 0;
    s16 *r;
    BoneRotTask *t;

    while ((n = actorTaskNext(n, boneRotTask)) != 0) {
        BoneRotTask *prev = (BoneRotTask *)n->prev;

        if (n->actor == actor && n->bone == bone) {
            actorTaskEnd(n);
            n = prev;
        }
    }
    r = scriptVar(actor, arg[2]);
    t = actorTaskStart(actor, boneRotTask);
    t->actor = actor;
    t->time = 0;
    t->bone = bone;
    t->speed.vx = r[0] << 12;
    t->speed.vy = r[2] << 12;
    t->speed.vz = r[1] << 12;
    t->rot.vx = actor->bones[bone].rot.vx << 12;
    t->rot.vy = actor->bones[bone].rot.vy << 12;
    t->rot.vz = actor->bones[bone].rot.vz << 12;
    return 3;
}

/* Tilt the whole character (its first bone) up or down. */
void pitchTask(PitchTask *task) {
    s32 turnBy;
    Actor *actor = task->actor;
    s16 t = task->time;

    if (gFrames < task->time) {
        t = gFrames;
    }
    turnBy = task->speed * t;
    actor->bones->rot.vz += turnBy;
    task->time -= gFrames;
    if (task->time <= 0) {
        actor->bones->rot.vz = task->to;
        if (task->unlock != 0) {
            actor->bones->info->flags.b.own = 0;
        }
        actorTaskEnd(task);
    }
}

/* Tilt the first bone of an actor to an angle in so many frames; without time left, at once. unlock: the bone goes
 * back to the motion at the end. */
void pitchStart(Actor *actor, s16 time, s16 to, s16 unlock) {
    s32 t = time + actor->late;
    PitchTask *task;

    if (t > 0) {
        task = actorTaskStart(actor, pitchTask);
        task->actor = actor;
        task->time = t;
        task->unlock = unlock;
        task->to = to;
        task->speed = (to - actor->bones->rot.vz) / time;
        if (actor->late < 0) {
            t = -actor->late;
            actor->bones->rot.vz += task->speed * t;
        }
    } else {
        actor->bones->rot.vz = to;
        if (unlock != 0) {
            actor->bones->info->flags.b.own = 0;
        }
    }
}

/* Stop that. */
void pitchStop(Actor *actor) {
    ActorTask *task = 0;

    while ((task = actorTaskNext(task, pitchTask)) != 0) {
        ActorTask *prev = task->prev;

        if (task->actor == actor) {
            actorTaskEnd(task);
            task = prev;
        }
    }
}

/* Tilt towards bone arg[3] of a character, in arg[4] frames. */
s32 PitchDown(Actor *actor) {
    MATRIX matrix;
    SVECTOR r;
    VECTOR unit, from, to;
    s32 dist[2];
    BattleChar *who;
    s16 *arg;
    s32 t;

    pitchStop(actor);
    arg = actor->args;
    who = 0;
    switch (arg[1]) {
    case 0:
        who = lookupCaster(arg[2]);
        break;
    case 1:
        who = lookupTarget(arg[2]);
        break;
    case 2:
        who = lookupChar(arg[2]);
        break;
    }
    if (who == 0) {
        errorPrint(NOT_FOUND, "PitchDown()", gWhoNames[arg[1]]);
    }
    {
        Actor *other = who->actor;

        actorGetPointPos(actor, 9, &from);
        actorGetPointPos(other, arg[3], &to);
    }
    from.vx <<= 12;
    from.vy <<= 12;
    from.vz <<= 12;
    to.vx <<= 12;
    to.vy <<= 12;
    to.vz <<= 12;
    dirAndDist(&from, &to, &unit, dist);
    r.vy = -ratan2(-unit.vx, -unit.vz);
    r.vz = 0;
    r.vx = 0;
    RotMatrix(&r, &matrix);
    ApplyMatrixLV(&matrix, &unit, &unit);
    VectorNormal(&unit, &unit);
    t = ratan2(unit.vz, -unit.vy);
    actor->bones->info->flags.b.own = 1;
    actor->pitch = actor->bones->rot.vz;
    pitchStart(actor, arg[4], t, 0);
    return 5;
}

/* Tilt back. */
s32 scriptPitchBack(Actor *actor) {
    s16 *arg = actor->args;

    pitchStop(actor);
    pitchStart(actor, arg[1], actor->pitch, 1);
    return 2;
}

/* Tilt towards the place in variables arg[1] and up, in arg[2] frames. */
s32 scriptPitchToPos(Actor *actor) {
    MATRIX matrix;
    SVECTOR r;
    VECTOR unit, from, to;
    s32 dist[2];
    s16 *arg;
    s16 *value;
    s16 t;

    pitchStop(actor);
    arg = actor->args;
    value = scriptVar(actor, arg[1]);
    actorGetPointPos(actor, 9, &from);
    from.vx <<= 12;
    from.vy <<= 12;
    from.vz <<= 12;
    to.vx = value[0] << 12;
    to.vz = value[1] << 12;
    to.vy = value[2] << 12;
    dirAndDist(&from, &to, &unit, dist);
    r.vy = -ratan2(-unit.vx, -unit.vz);
    r.vz = 0;
    r.vx = 0;
    RotMatrix(&r, &matrix);
    ApplyMatrixLV(&matrix, &unit, &unit);
    VectorNormal(&unit, &unit);
    t = ratan2(unit.vz, -unit.vy);
    actor->bones->info->flags.b.own = 1;
    actor->pitch = actor->bones->rot.vz;
    pitchStart(actor, arg[2], t, 0);
    return 3;
}

/* Turn to a place in so many frames. */
RotTask *lookStart(Actor *actor, VECTOR *to, s32 time) {
    VECTOR unused, dir;
    s32 turnBy;
    s32 t;
    s32 turnFixed;
    RotTask *task;

    dirAndDistGround(&actor->pos, to, &dir, &turnBy);
    turnBy = ((s16)(ratan2(dir.vx, dir.vz) - 0x800)) - (actor->rot.vy & 0xFFF);
    if (__builtin_abs(turnBy) >= 0x800) {
        if (turnBy < 0) {
            turnBy += 0x1000;
        } else {
            turnBy -= 0x1000;
        }
    }
    actor->speed.vx = dir.vx;
    turnFixed = turnBy << 12;
    actor->speed.vz = dir.vz;
    t = time + actor->late;
    actor->speed.vy = 0;
    time = turnFixed / time;
    if (t <= 0) {
        actor->rot.vy += turnBy;
        task = 0;
    } else {
        if (t) { /* FAKE: both ways are the same */
            task = actorTaskStart(actor, rotTask);
            task->actor = actor;
            task->time = t;
            task->speed.vy = time;
            t = (task->speed.vz = 0);
            task->speed.vx = t;
            task->rot.vy = actor->rot.vy << 12;
            task->rot.vx = (task->rot.vz = 0);
        } else {
            task = actorTaskStart(actor, rotTask);
            task->actor = actor;
            task->time = t;
            task->speed.vy = time;
            t = (task->speed.vz = 0);
            task->speed.vx = t;
            task->rot.vy = actor->rot.vy << 12;
            task->rot.vx = (task->rot.vz = 0);
        }
        if (actor->late < 0) {
            t = -actor->late;
            task->rot.vx += task->speed.vx * t;
            task->rot.vy += task->speed.vy * t;
            task->rot.vz += task->speed.vz * t;
            actor->rot.vx = (task->rot.vx >> 12) & 0xFFF;
            actor->rot.vy = (task->rot.vy >> 12) & 0xFFF;
            actor->rot.vz = (task->rot.vz >> 12) & 0xFFF;
        }
    }
    return task;
}

/* Turn to target arg[1] in arg[2] frames. */
s32 Look(Actor *actor) {
    s16 *arg = actor->args;
    s32 id = arg[1];
    s32 time = arg[2];
    char *name = "Look";
    BattleChar *who;

    stopMove(actor, name);
    reportHop(actor, name);
    stopOvalMove(actor, name);
    stopRotation(actor, name);
    who = lookupTarget(id);
    if (!who) {
        errorStop();
    }
    lookStart(actor, &who->actor->pos, time);
    return 3;
}

/* Turn to the place in variables arg[1] and up. */
s32 LookPos(Actor *actor) {
    s16 *arg = actor->args;
    char *name = "LookPos";
    s16 *r;
    VECTOR v;

    stopOvalMove(actor, name);
    stopRotation(actor, name);
    r = scriptVar(actor, arg[1]);
    v.vx = r[0] << 12;
    v.vy = r[2] << 12;
    v.vz = r[1] << 12;
    lookStart(actor, &v, arg[2]);
    return 3;
}

/* Go back to its place in the battle in arg[2] frames. */
s32 kz_RetMoveT(Actor *actor) {
    SVECTOR home;
    VECTOR dir, v;
    s32 r;
    s32 t = actor->args[2];
    BattleChar *who;
    char *name;

    if (t == 0) {
        t = 1;
        /* "the frame parameter of RetMoveT is 0." */
        errorPrint("kz_RetMoveT()\n  RetMoveT\202\314Freme\203p\203\211\203\201\201[\203^\202\252\202O\202\360\216w\222\350\202\263\202\352\202\304\202\242\202\334\202\267\201B\n");
    }
    name = "RetMoveT";
    stopMove(actor, name);
    reportHop(actor, name);
    stopOvalMove(actor, name);
    who = findBattleChar(actor);
    if (!who) {
        errorPrint(NOT_FOUND, "kz_RetMoveT()", gWhoNames[2]);
    }
    home = who->pos;
    v.vx = home.vx << 12;
    v.vy = home.vy << 12;
    v.vz = home.vz << 12;
    dirAndDistGround(&actor->pos, &v, &dir, &r);
    r = r / t;
    actor->speed.vx = dir.vx * r;
    actor->speed.vz = dir.vz * r;
    actor->speed.vy = dir.vy * r;
    moveStart(actor, t, &home);
    return 3;
}

/* Does nothing. */
s32 scriptNop14(void) {
    return 3;
}

/* Keep looking at a bone of another character. */
void faceLockOnTask(LookTask *task) {
    actorGetPointPos(task->target->actor, task->bone, &task->actor->look);
}

/* Look at bone arg[3] of a character. */
s32 kz_FaceLockOn(Actor *actor) {
    s16 *arg = actor->args;
    s16 kind = arg[1];
    u16 bone = arg[3];
    BattleChar *who = 0;
    ActorTask *task;
    LookTask *t;

    switch (kind) {
    case 0:
        who = lookupCaster(arg[2]);
        break;
    case 1:
        who = lookupTarget(arg[2]);
        break;
    case 2:
        who = lookupChar(arg[2]);
        break;
    }
    if (!who) {
        errorPrint(NOT_FOUND, "kz_FaceLockOn()", gWhoNames[arg[1]]);
    }
    actorGetPointPos(who->actor, (s16)bone, &actor->look);
    task = 0;
    while ((task = actorTaskNext(task, faceLockOnTask)) != 0) {
        ActorTask *prev = task->prev;

        if (task->actor == actor) {
            actorTaskEnd(task);
            task = prev;
        }
    }
    t = actorTaskStart(actor, faceLockOnTask);
    t->actor = actor;
    t->target = who;
    t->bone = (s16)bone;
    actorStartLook(actor, 0, 0xE00);
    return 4;
}

/* End of FaceLockOn. */
s32 scriptFaceLockOff(Actor *actor) {
    ActorTask *task = 0;

    while ((task = actorTaskNext(task, faceLockOnTask)) != 0) {
        ActorTask *prev = task->prev;

        if (task->actor == actor) {
            actorTaskEnd(task);
            task = prev;
        }
    }
    actorStopLook(actor, 0);
    return 1;
}

/* Which attack it is, and with which hand. */
s32 Kz_GeAttackData(Actor *actor) {
    s16 *arg = actor->args;
    BattleAction *action = getAction();
    s16 *kind, *hand;

    if (action == 0) {
        errorPrint(IS_NULL, "Kz_GeAttackData()", "GET_ACTION");
        return 3;
    }
    kind = scriptVar(actor, arg[1]);
    hand = scriptVar(actor, arg[2]);
    *kind = action->which;
    *hand = gAttackHand;
    return 3;
}

/* How many frames to blend from the attack before into this one. The table is in
 * the files of the model: [other hand + (attack before + 1) * 2][attack][hand]. */
s32 Kz_GetHokanFrame(Actor *actor) {
    s16 *arg = actor->args;
    u8 *h = actorGetFileHead(actor);
    BattleAction *action = getAction();
    BattleAction *n;
    u8 *entry;
    u8 b;

    n = action;
    if (n == 0) {
        errorPrint(IS_NULL, "Kz_GetHokanFrame()", "GET_ACTION");
        return 2;
    }
    entry = &h[4 + (((gAttackHand ^ 1) + (gAttackBefore + 1) * 2) * 8 + action->which * 2 + gAttackHand) * 2];
    b = *entry;
    *scriptVar(actor, arg[1]) = b;
    gAttackBefore = n->which;
    return 2;
}

/* Does nothing. */
s32 scriptNop87(void) {
    return 1;
}

/* The next ones put something about the caster (arg[1] = 0) or the target (1) in variable arg[2]. */
s32 kz_GetCommon(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleCharFirst(actor, arg[1]);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_GetCommon()", gWhoNames[arg[1]]);
    }
    *scriptVar(actor, arg[2]) = who->common;
    return 3;
}

/* Script command: put a value of a character into a variable: hitKind. Arguments: which character, variable. */
s32 kz_GetHitType(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleCharFirst(actor, arg[1]);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_GetHitType()", gWhoNames[arg[1]]);
    }
    *scriptVar(actor, arg[2]) = who->hitKind;
    return 3;
}

/* Script command: put a value of a character into a variable: 1 if it is dead. Arguments: which character, variable. */
s32 kz_GetDeath(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleCharFirst(actor, arg[1]);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_GetDeath()", gWhoNames[arg[1]]);
    }
    *scriptVar(actor, arg[2]) = ((Dead *)&who->flags)->dead;
    return 3;
}

/* Script command: put a value of a character into a variable: the lower half of its flags. Arguments: which character,
 * variable. */
s32 kz_GetStatusL(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleCharFirst(actor, arg[1]);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_GetStatusL()", gWhoNames[arg[1]]);
    }
    *scriptVar(actor, arg[2]) = ((u16 *)&who->flags)[0];
    return 3;
}

/* Script command: put a value of a character into a variable: the upper half of its flags. Arguments: which character,
 * variable. */
s32 kz_GetStatusH(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleCharFirst(actor, arg[1]);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_GetStatusH()", gWhoNames[arg[1]]);
    }
    *scriptVar(actor, arg[2]) = ((u16 *)&who->flags)[1];
    return 3;
}

/* Script command: put a value of a character into a variable: its status bits, part 0. Arguments: which character,
 * variable. */
s32 kz_GetBtStatus0(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleCharFirst(actor, arg[1]);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_GetBtStatus0()", gWhoNames[arg[1]]);
    }
    *scriptVar(actor, arg[2]) = who->status0;
    return 3;
}

/* Script command: put a value of a character into a variable: its status bits, part 1. Arguments: which character,
 * variable. */
s32 kz_GetBtStatus1(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleCharFirst(actor, arg[1]);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_GetBtStatus1()", gWhoNames[arg[1]]);
    }
    *scriptVar(actor, arg[2]) = who->status1;
    return 3;
}

/* Script command: put a value of a character into a variable: its status bits, part 2. Arguments: which character,
 * variable. */
s32 kz_GetBtStatus2(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleCharFirst(actor, arg[1]);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_GetBtStatus2()", gWhoNames[arg[1]]);
    }
    *scriptVar(actor, arg[2]) = who->status2;
    return 3;
}

/* Script command: put a value of a character into a variable: its status bits, part 3. Arguments: which character,
 * variable. */
s32 kz_GetBtStatus3(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleCharFirst(actor, arg[1]);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_GetBtStatus3()", gWhoNames[arg[1]]);
    }
    *scriptVar(actor, arg[2]) = who->status3;
    return 3;
}

/* Its element */
s32 kz_GetAttrib(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleCharFirst(actor, arg[1]);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_GetAttrib()", gWhoNames[arg[1]]);
    }
    *scriptVar(actor, arg[2]) = who->element;
    return 3;
}

/* It is a monster */
s32 kz_GetMonBit(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleCharFirst(actor, arg[1]);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_GetMonBit()", gWhoNames[arg[1]]);
    }
    *scriptVar(actor, arg[2]) = who->model >> 15;
    return 3;
}

/* Script command: put a value of a character into a variable: its sex. Arguments: which character, variable. */
s32 kz_GetOption(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleCharFirst(actor, arg[1]);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_GetOption()", gWhoNames[arg[1]]);
    }
    *scriptVar(actor, arg[2]) = who->sex;
    return 3;
}

/* Take it out of the battle. */
s32 kz_Erase(Actor *actor) {
    BattleChar *who = findBattleChar(actor);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_Erase()", gWhoNames[2]);
    }
    who->flags &= ~2;
    return 2;
}

/* A number that scripts can leave for each other. */
s32 scriptGetSignal(Actor *actor) {
    s16 *r = scriptVar(actor, actor->args[1]);

    *r = actor->signal;
    return 2;
}

/* Script command: give its actor a signal, for others to see. */
s32 scriptSetSignal(Actor *actor) {
    actor->signal = actor->args[1];
    return 2;
}

/* Script command: put the model number of its own character into a variable. */
s32 kz_GetModelNum(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleChar(actor);

    if (!who) {
        errorPrint("%s\n  %s\x82\xC5\x8E\xA9\x95\xAA\x82\xCC\x8F\xEE\x95\xF1\x82\xAA\x8C\xA9\x82\xC2\x82\xA9\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x82\xC5\x82\xB5\x82\xBD\x81\x42\n%x\n", "kz_GetModelNum()", gWhoNames[2], actor);
    }
    *scriptVar(actor, arg[1]) = who->model & 0x7FFF;
    return 2;
}

/* Script command: put bits 4 to 6 of the flags of its own character into a variable. */
s32 kz_GetPnum(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleChar(actor);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_GetPnum()", gWhoNames[2]);
    }
    *scriptVar(actor, arg[1]) = (who->flags >> 4) & 7;
    return 2;
}

/* How many targets there are, and which one this is. */
s32 kz_GetNumberTarget(Actor *actor) {
    s16 *arg = actor->args;
    s16 *count, *index;
    BattleChar *who;
    s32 n, me;

    count = scriptVar(actor, arg[1]);
    index = scriptVar(actor, arg[2]);
    n = 0;
    me = -1;
    while (1) {
        who = lookupTarget(n);
        if (who == 0) {
            break;
        }
        if (who->actor == actor) {
            me = n;
        }
        n++;
    }
    *count = n;
    *index = me;
    if (me == -1) {
        errorPrint(NOT_FOUND, "kz_GetNumberTarget()", gWhoNames[1]);
    }
    return 3;
}

/* It has the Masamune (Grandleon in Japan) ... */
s32 kz_CheckEquipGrandorion(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleChar(actor);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_CheckEquipGrandorion()", gWhoNames[2]);
    }
    *scriptVar(actor, arg[1]) = (who->flags >> 13) & 1;
    return 2;
}

/* ... the Hero's Shield ... */
s32 kz_CheckEquipBraveShield(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleChar(actor);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_CheckEquipBraveShield()", gWhoNames[2]);
    }
    *scriptVar(actor, arg[1]) = (who->flags >> 14) & 1;
    return 2;
}

/* ... the Hero's Medal. */
s32 kz_CheckEquipBraveGoods(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleChar(actor);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_CheckEquipBraveGoods()", gWhoNames[2]);
    }
    *scriptVar(actor, arg[1]) = (who->flags >> 15) & 1;
    return 2;
}

/* Script command: put a value of a character into a variable: its damage. Arguments: which character, variable. */
s32 kz_GetBeta(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = findBattleCharFirst(actor, arg[1]);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_GetBeta()", gWhoNames[arg[1]]);
    }
    *scriptVar(actor, arg[2]) = who->damage;
    return 3;
}

/* Blink: show part a without part b, then b without a. */
void partBlinkStep(BlinkTask *task, s32 again) {
    s32 n = again;
    BlinkTask *t = task;
    Actor *actor = t->actor;

    if (t->on == 0) {
        t->on = 1;
        t->time += t->timeOn;
        actorSetMeshFlags(actor, t->a, 1);
        actorClearMeshFlags(actor, t->b, 1);
    } else {
        t->on = 0;
        t->time += t->timeOff;
        actorSetMeshFlags(actor, t->b, 1);
        actorClearMeshFlags(actor, t->a, 1);
    }
    if (t->time < 0) {
        if (n > 0) {
            partBlinkStep(task, n - 1);
        } else if (t->on == 0) {
            t->time = t->timeOn;
        } else {
            t->time = t->timeOff;
        }
    }
}

/* Task: blink, the next step whenever its time is over. */
void partBlinkTask(BlinkTask *task) {
    s16 v = task->time - gFrames;

    task->time = v;
    if (v < 0) {
        partBlinkStep(task, 8);
    }
}

/* Start it: parts arg[1] and arg[2], times arg[3] and arg[4]. */
s32 scriptPartBlink(Actor *actor) {
    s16 *arg = actor->args;
    u16 x = arg[1];
    s16 first = arg[1];
    s32 y = (u16)arg[2];
    s16 second = arg[2];
    BlinkTask *t = 0;
    BlinkTask *task;

    while ((t = actorTaskNext(t, partBlinkTask))) {
        BlinkTask *prev = (BlinkTask *)t->prev;

        task = t;
        if (task->actor == actor && task->a == first && task->b == second) {
            actorTaskEnd(t);
            t = prev;
        }
    }
    task = actorTaskStart(actor, partBlinkTask);
    task->actor = actor;
    task->on = 0;
    task->time = 0;
    task->a = x;
    task->b = y;
    task->timeOff = arg[3];
    task->timeOn = arg[4];
    return 5;
}

/* Stop it. */
s32 scriptPartBlinkOff(Actor *actor) {
    s16 *arg = actor->args;
    BlinkTask *task = 0;

    while ((task = actorTaskNext(task, partBlinkTask)) != 0) {
        BlinkTask *prev = (BlinkTask *)task->prev;

        if (task->actor == actor && task->a == arg[1] && task->b == arg[2]) {
            actorTaskEnd(task);
            task = prev;
        }
    }
    return 3;
}

/* Show weapon arg[1], or both. */
s32 scriptShowWeapon(Actor *actor) {
    s32 i = actor->args[1];

    switch (i) {
    case 0:
    case 1:
        actor->held[i].hidden = 0;
        break;
    default:
        actor->held[1].hidden = 0;
        actor->held[0].hidden = 0;
        break;
    }
    return 2;
}

/* Hide it. */
s32 scriptHideWeapon(Actor *actor) {
    s32 i = actor->args[1];

    switch (i) {
    case 0:
    case 1:
        actor->held[i].hidden = 1;
        break;
    default:
        actor->held[1].hidden = 1;
        actor->held[0].hidden = 1;
        break;
    }
    return 2;
}

/* Color of the whole character. */
s32 scriptColor(Actor *actor) {
    s16 *arg = actor->args;

    actorSetColor(actor, longArg(arg + 1));
    return 3;
}

/* Transparency: 0 none, else 1 + the kind. */
s32 scriptBlend(Actor *actor) {
    s16 *arg = actor->args;

    if (arg[1]) {
        actorSetFlags(actor, ACTOR_TRANSLUCENT);
        actorSetBlend(actor, arg[1] - 1);
    } else {
        actorClearFlags(actor, ACTOR_TRANSLUCENT);
    }
    return 2;
}

/* Place of the texture. */
s32 scriptTexturePos(Actor *actor) {
    s16 *arg = actor->args;
    u16 y = arg[2];

    actor->tpage = (actor->tpage & 0xFFE0) | (((s16)(y & 0x100) >> 4) | (((u16)arg[1] & 0x3FF) >> 6) | ((y & 0x200) << 2));
    return 3;
}

/* Place of its colors (CLUT). */
s32 scriptClutPos(Actor *actor) {
    s16 *arg = actor->args;

    actor->clut = ((u16)arg[2] << 6) | (((u16)arg[1] >> 4) & 0x3F);
    return 3;
}

/* Script command: the actor has a shadow. */
s32 scriptShadowOn(Actor *actor) {
    actorSetFlags(actor, ACTOR_SHADOW);
    return 1;
}

/* Script command: it has none. */
s32 scriptShadowOff(Actor *actor) {
    actorClearFlags(actor, ACTOR_SHADOW);
    return 1;
}

/* Show the damage of this one now. */
s32 kz_CallDamage(Actor *actor) {
    BattleChar *who = findBattleCharFirst(actor, 1);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_CallDamage()", gWhoNames[1]);
    }
    numberShowTarget(who);
    return 1;
}

/* CallDamageTarget. Original bug: arg is never set. What is left in the register is the address of
 * this function, so it looks for target 0x27BD, half of its own first instruction. */
s32 kz_CallDamageTarget(void) {
    s16 *arg;
    BattleChar *who;

    who = lookupTarget(arg[1]);
    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_CallDamageTarget()", gWhoNames[1]);
    }
    numberShowTarget(who);
    return 2;
}

/* Other eyes. */
s32 kz_ChgEye(Actor *actor) {
    BattleChar *who = findBattleChar(actor);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_ChgEye()", gWhoNames[2]);
    }
    if ((who->flags >> 12) & 1) {
        actorSetEyes(actor, actor->args[1]);
    }
    return 2;
}

/* Let the eyes blink. */
s32 kz_BlinkOn(Actor *actor) {
    BattleChar *who = findBattleChar(actor);

    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_BlinkOn()", gWhoNames[2]);
    }
    if ((who->flags >> 12) & 1) {
        actorSetFlags(actor, ACTOR_BLINKS);
    }
    return 1;
}

/* Script command: the actor does not blink any more, its eyes are open. */
s32 scriptBlinkOff(Actor *actor) {
    actorClearFlags(actor, ACTOR_BLINKS);
    actorSetEyes(actor, 0);
    return 1;
}

/* Start a camera script, unless it was the last one. */
s32 scriptCamera(Actor *actor) {
    s16 *arg = actor->args;
    s32 name = arg[1] | (arg[2] << 16);

    if ((gCameraStartedLast & 0xFFFFFF) != (name & 0xFFFFFF)) {
        Resource *res = 0;
        Resource *own = actor->model->file;

        if (own) {
            res = fileFindResource(0xC, name, own->flags & 0x3F);
        }
        if (res) {
            cameraScriptStartRes(res);
        } else {
            cameraScriptStartByName(name);
        }
        gCameraStartedLast = name;
    }
    return 3;
}

/* Stop all of them. */
s32 scriptCameraStop(void) {
    cameraScriptEndByName(0);
    return 1;
}

/* Start a particle generator, unless it was the last one. */
s32 scriptGenerator(Actor *actor) {
    s16 *arg = actor->args;
    Resource *res = 0;
    s32 name = arg[1] | (arg[2] << 16);

    if ((gGenStartedLast & 0xFFFFFF) != (name & 0xFFFFFF)) {
        Resource *own = gAttackResources;

        if (own || (own = gEffectFile)) {
            res = fileFindResource(0x10, name, own->flags & 0x3F);
        }
        if (res) {
            timelineStartNow(resourceData(res), res->name);
        } else {
            timelineStartByName(name);
        }
        gGenStartedLast = name;
    }
    return 3;
}

/* The same, always. */
s32 scriptGeneratorAlways(Actor *actor) {
    s16 *arg = actor->args;
    Resource *res = 0;
    s32 name = arg[1] | (arg[2] << 16);
    Resource *own = gAttackResources;

    if (own || (own = gEffectFile)) {
        res = fileFindResource(0x10, name, own->flags & 0x3F);
    }
    if (res) {
        timelineStartNow(resourceData(res), res->name);
    } else {
        timelineStartByName(name);
    }
    return 3;
}

/* Script command: forget the particle generator that was started last. */
s32 scriptGeneratorForget(void) {
    gGenStartedLast = 0;
    return 1;
}

/* Cover the screen with a color that changes. */
void screenColorTask(ColorTask *task) {
    CVECTOR color;
    s32 x, y, z;
    s32 t;
    POLY_F4 *poly;
    DR_TPAGE *tpage;
    ColorTask *fade;

    fade = task;
    task->time = -FRAMES.n + task->time;
    t = FRAMES.n;
    if (task->time <= 0) {
        actorTaskEnd(task);
        return;
    }
    x = fade->dr * t;
    y = fade->dg * t;
    z = fade->db * t;
    fade->r += x;
    fade->g += y;
    fade->b += z;
    color.r = (u16)fade->r >> 4;
    color.g = (u16)fade->g >> 4;
    color.b = (u16)fade->b >> 4;
    poly = (POLY_F4 *)gPacket;
    if ((u32)poly + 0x20 < (u32)gPacketEnd) {
        gPacket = (u8 *)(poly + 1);
        poly->x0 = 0;
        poly->y0 = 0;
        poly->x1 = 0x140;
        poly->y1 = 0;
        poly->x2 = 0;
        poly->y2 = 0xE0;
        poly->x3 = 0x140;
        poly->y3 = 0xE0;
        *(u32 *)&poly->r0 = *(u32 *)&color;
        poly->tag.len = 5;
        poly->code = 0x28;
        addPrim(gOt, poly);
        if (fade->n != 0) {
            poly->code |= 2;
            tpage = (DR_TPAGE *)gPacket;
            gPacket = (u8 *)(tpage + 1);
            tpage->tag.len = 1;
            tpage->code[0] = (((fade->n - 1) << 5) & 0x9FF) | 0xE1000200;
            addPrim(gOt, tpage);
        }
    }
}

/* Start it: arg[1] frames, transparency arg[2], from color arg[3] to arg[5]. */
s32 scriptScreenColor(Actor *actor) {
    CVECTOR from, to;
    s16 *arg = actor->args;
    s16 t = arg[1];
    ColorTask *task;

    if (t > 0) {
        task = actorTaskStart(actor, screenColorTask);
        task->actor = actor;
        task->time = t + actor->late;
        task->n = arg[2];
        *(u32 *)&from = longArg(arg + 3);
        *(u32 *)&to = longArg(arg + 5);
        startColor(task, from, to, t);
        task->to = to;
        if (actor->late < 0) {
            task->r += task->dr * -actor->late;
            task->g += task->dg * -actor->late;
            task->b += task->db * -actor->late;
        }
    }
    return 7;
}

/* Change the color of the whole character. */
void actorColorTask(ColorTask *task) {
    CVECTOR color;
    ColorTask *fade = task;
    Actor *actor = task->actor;
    s32 x, y, z;
    s16 t = ((s32)task->time > (s32)gFrames) ? gFrames : (s32)task->time;

    stepColor(task, fade, t);
    color.r = (u16)fade->r >> 4;
    color.g = (u16)fade->g >> 4;
    color.b = (u16)fade->b >> 4;
    color.cd = 0;
    *(u32 *)&actor->color = *(u32 *)&color;
    fade->time -= gFrames;
    if (fade->time <= 0) {
        *(u32 *)&actor->color = *(u32 *)&fade->to;
        actorTaskEnd(task);
    }
}

/* Start it: arguments as for scriptScreenColor. */
s32 scriptColorFade(Actor *actor) {
    CVECTOR from, to;
    ColorTask *n, *prev, *r;
    s16 *arg;
    s32 h;
    s16 t;
    s16 x, y, z;

    r = 0;
    while ((r = actorTaskNext(r, actorColorTask)) != 0) {
        prev = (ColorTask *)r->prev;
        if (r->actor == actor) {
            actorTaskEnd(r);
            r = prev;
        }
    }
    arg = actor->args;
    h = arg[1];
    t = arg[1];
    if (h > 0) {
        n = actorTaskStart(actor, actorColorTask);
        n->actor = actor;
        n->time = t;
        n->n = arg[2];
        *(u32 *)&from = longArg(arg + 3);
        *(u32 *)&to = longArg(arg + 5);
        startColor(n, from, to, h);
        n->to = to;
        *(u32 *)&actor->color = *(u32 *)&from;
        if (actor->late < 0) {
            if ((s16)(t + actor->late) > 0) {
                s16 late = -actor->late;

                x = n->dr * late;
                y = n->dg * late;
                z = n->db * late;
                n->r += x;
                n->g += y;
                n->b += z;
                from.r = (u16)n->r >> 4;
                from.g = (u16)n->g >> 4;
                from.b = (u16)n->b >> 4;
                from.cd = 0;
                *(u32 *)&actor->color = *(u32 *)&from;
                n->time -= late;
            } else {
                actorSetColor(actor, longArg(arg + 5));
                actorTaskEnd(n);
            }
        }
    } else {
        actorSetColor(actor, longArg(arg + 5));
    }
    if (arg[2] != 0) {
        actorSetFlags(actor, ACTOR_TRANSLUCENT);
        actorSetBlend(actor, arg[2] - 1);
    } else {
        actorClearFlags(actor, ACTOR_TRANSLUCENT);
    }
    return 7;
}

/* Change the color of one part of the character. */
void meshColorTask(ColorTask *task) {
    s32 unused[2];
    ColorTask *fade = task;
    Actor *actor = task->actor;
    s32 x, y, z;
    s16 t = ((s32)task->time > (s32)gFrames) ? gFrames : (s32)task->time;

    stepColor(task, fade, t);
    actor->colors[fade->n].r = (u16)fade->r >> 4;
    actor->colors[fade->n].g = (u16)fade->g >> 4;
    actor->colors[fade->n].b = (u16)fade->b >> 4;
    fade->time -= gFrames;
    if (fade->time <= 0) {
        copyRGB(actor->colors[fade->n], fade->to);
        actorTaskEnd(task);
    }
}

/* Start it: part arg[1], arg[2] frames, transparency arg[3], from color arg[4] to arg[6]. */
s32 scriptMeshColorFade(Actor *actor) {
    CVECTOR from, to;
    ColorTask *n, *prev, *r;
    s16 *arg = actor->args;
    s16 t = arg[2];
    s16 i = arg[1];
    s32 h = arg[1];
    s16 x, y, z;

    r = 0;
    while ((r = actorTaskNext(r, meshColorTask)) != 0) {
        prev = (ColorTask *)r->prev;
        n = r;
        if (r->actor == actor && r->n == h) {
            actorTaskEnd(r);
            r = prev;
        }
    }
    *(u32 *)&from = (u16)arg[4] | ((u16)arg[5] << 16);
    *(u32 *)&to = (u16)arg[6] | ((u16)arg[7] << 16);
    if (t > 0) {
        n = actorTaskStart(actor, meshColorTask);
        n->actor = actor;
        n->time = t;
        n->n = i;
        startColor(n, from, to, t);
        n->to = to;
        copyRGB(actor->colors[i], from);
        if (actor->late < 0) {
            if ((s16)(t + actor->late) > 0) {
                s16 late = -actor->late;

                x = n->dr * late;
                y = n->dg * late;
                z = n->db * late;
                n->r += x;
                n->g += y;
                n->b += z;
                from.r = n->r >> 4;
                from.g = (u16)n->g >> 4;
                from.b = (u16)n->b >> 4;
                from.cd = 0;
                copyRGB(actor->colors[i], from);
                n->time -= late;
            } else {
                copyRGB(actor->colors[i], to);
                actorTaskEnd(n);
            }
        }
    } else {
        copyRGB(actor->colors[i], to);
    }
    if (arg[3] != 0) {
        actorSetMeshFlags(actor, i, 2);
        actorSetMeshFlags(actor, i, (arg[3] - 1) << 2);
    } else {
        actorClearMeshFlags(actor, i, 2);
    }
    return 8;
}

/* Fade the character in or out: as actorColorTask, but at the end draw it as usual again. */
void softFadeTask(ColorTask *task) {
    CVECTOR color;
    ColorTask *fade = task;
    Actor *actor = task->actor;
    s32 x, y, z;
    s16 t = ((s32)task->time > (s32)gFrames) ? gFrames : (s32)task->time;

    stepColor(task, fade, t);
    color.r = (u16)fade->r >> 4;
    color.g = (u16)fade->g >> 4;
    color.b = (u16)fade->b >> 4;
    color.cd = 0;
    *(u32 *)&actor->color = *(u32 *)&color;
    fade->time -= gFrames;
    if (fade->time <= 0) {
        *(u32 *)&actor->color = *(u32 *)&fade->to;
        actorClearFlags(actor, ACTOR_TRANSLUCENT);
        actorSetBlend(actor, 0);
        actorResetDraw(actor);
        actorTaskEnd(task);
    }
}

/* Arg[1] frames, from color arg[2] to arg[4].
 * Original bug: if the command comes too late, the color at the end is never read. */
s32 kz_SoftFadeRGB(Actor *actor) {
    CVECTOR from, to;
    ColorTask *n, *prev, *r;
    BattleChar *who;
    s32 v;
    s16 *arg;
    s16 t;

    r = 0;
    while ((r = actorTaskNext(r, softFadeTask)) != 0) {
        prev = (ColorTask *)r->prev;
        if (r->actor == actor) {
            actorTaskEnd(r);
            r = prev;
        }
    }
    arg = actor->args;
    t = arg[1];
    if (t + actor->late > 0) {
        n = actorTaskStart(actor, softFadeTask);
        n->actor = actor;
        n->time = t;
        *(u32 *)&from = longArg(arg + 2);
        *(u32 *)&to = longArg(arg + 4);
        startColor(n, from, to, t);
        n->to = to;
        if (actor->late < 0) {
            s16 x, y, z;
            s16 late = -actor->late;

            x = n->dr * late;
            y = n->dg * late;
            z = n->db * late;
            n->r += x;
            n->g += y;
            n->b += z;
            from.r = (u16)n->r >> 4;
            from.g = (u16)n->g >> 4;
            from.b = (u16)n->b >> 4;
            from.cd = 0;
        }
        *(u32 *)&actor->color = *(u32 *)&from;
        actorSetFlags(actor, ACTOR_TRANSLUCENT);
        actorSetDraw(actor, actorDrawFading);
        who = findBattleChar(actor);
        if (!who) {
            errorPrint(NOT_FOUND, "kz_SoftFadeRGB()", gWhoNames[arg[2]]);
        }
        v = 0x3D40;
        if (!((who->flags >> 10) & 1)) {
            v = 0x3CC0;
        }
        actor->whiteClut = v;
    } else {
        *(u32 *)&actor->color = *(u32 *)&to;
        actorClearFlags(actor, ACTOR_TRANSLUCENT);
        actorSetBlend(actor, 0);
        actorResetDraw(actor);
    }
    return 6;
}

/* End it at once. */
void softFadeStop(Actor *actor) {
    ColorTask *task = 0;

    while ((task = actorTaskNext(task, softFadeTask)) != 0) {
        ColorTask *prev = (ColorTask *)task->prev;

        if (task->actor == actor) {
            *(s32 *)&actor->color = *(s32 *)&task->to;
            actorClearFlags(actor, ACTOR_TRANSLUCENT);
            actorSetBlend(actor, 0);
            actorResetDraw(actor);
            actorTaskEnd(task);
            task = prev;
        }
    }
}

/* Put a light at a bone of the caster or the target. arg[2]: light, bone << 8. */
s32 kz_LightPosEL(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who;

    if (arg[1] == 0) {
        who = findCaster(actor);
    } else {
        who = findTarget(actor);
    }
    if (!who) {
        errorPrint(NOT_FOUND, "kz_LightPosEL()", gWhoNames[arg[1]]);
    }
    {
        u16 k = arg[2];
        u16 i;

        i = k & 0xFF;
        k >>= 8;
        actorGetPointPos(who->actor, k, &gLights[i].pos);
    }
    return 3;
}

/* Put light arg[1] at a place. */
s32 scriptLightPos(Actor *actor) {
    s16 *arg = actor->args;

    gLights[arg[1]].pos.vx = arg[2];
    gLights[arg[1]].pos.vy = arg[3];
    gLights[arg[1]].pos.vz = arg[4];
    return 5;
}

/* Change how strong a light is. A newer task for the same light ends this one. */
void Kz_procLight(LightTask *task) {
    s32 i;
    BattleChar *who;

    if (gLightTasks[task->light] == 1) {
        gLights[task->light].brightness += task->speed * gFrames;
        if (gLights[task->light].brightness < 0) {
            gLights[task->light].brightness = 0;
        }
        task->time -= gFrames;
        if (task->time <= 0) {
            actorTaskEnd(task);
            gLightTasks[task->light]--;
            if (gLightTasks[task->light] < 0) {
                errorPrint(NO_NEW_LIGHT);
            }
            i = 0;
            while ((who = lookupCaster(i)) != 0) {
                actorClearFlags(who->actor, 0x100);
                i++;
            }
            i = 0;
            while ((who = lookupTarget(i)) != 0) {
                actorClearFlags(who->actor, 0x100);
                i++;
            }
        }
    } else {
        ((void (*)())actorTaskEnd)(); /* task is still in the right register */
        gLightTasks[task->light]--;
        if (gLightTasks[task->light] < 0) {
            errorPrint(NO_NEW_LIGHT);
        }
    }
}

/* Start it: light arg[1], color arg[2], arg[4]: falloff, strength from arg[5] to arg[6] in arg[7] frames. */
s32 scriptLight(Actor *actor) {
    s16 *arg = actor->args;
    u16 k = arg[1];
    LightTask *task;
    s32 i;
    BattleChar *who;

    *(s32 *)&gLights[k].color = longArg(arg + 2);
    gLights[k].falloff = arg[4];
    gLights[k].brightness = arg[5];
    task = actorTaskStart(actor, Kz_procLight);
    task->actor = actor;
    task->light = k;
    task->time = arg[7];
    task->speed = (arg[6] - gLights[k].brightness) / task->time;
    i = 0;
    while ((who = lookupCaster(i))) {
        actorSetFlags(who->actor, 0x100);
        i++;
    }
    i = 0;
    while ((who = lookupTarget(i))) {
        actorSetFlags(who->actor, 0x100);
        i++;
    }
    gLightTasks[k]++;
    return 8;
}

/* Keep the background color of the light, which only the GTE knows. */
s32 scriptKeepBackColor(void) {
    CVECTOR *backColorKept = &gBackColorKept;

    if (backColorKept->cd == 0) {
        gte_ReadBackColor(backColorKept);
        backColorKept->cd = 1;
    }
    return 1;
}

/* Set it again. */
s32 scriptRestoreBackColor(void) {
    if (gBackColorKept.cd == 1) {
        volatile union {
            u32 w;
            CVECTOR c;
        } u;
        u.w = *(u32 *)&gBackColorKept;
        gte_SetBackColor(u.c.r, u.c.g, u.c.b);
        gBackColorKept.cd = 0;
    }
    return 1;
}

/* Change it. */
void backColorTask(ColorTask *task) {
    s32 frames;
    ColorTask *t;
    u16 v;

    t = task; /* FAKE: only steers register allocation */
    v = FRAMES.n;
    task->time -= v;
    frames = (s16)FRAMES.n;
    if (task->time <= 0) {
        SetBackColor(task->to.r, task->to.g, task->to.b);
        actorTaskEnd(task);
        return;
    }
    t = task;
    t->r += t->dr * frames;
    t->g += t->dg * frames;
    t->b += t->db * frames;
    SetBackColor(t->r >> 4, t->g >> 4, t->b >> 4);
}

/* Start it: arg[1] frames, from color arg[2] to arg[4]. */
s32 scriptBackColor(Actor *actor) {
    CVECTOR from, to;
    ColorTask *n, *prev, *r;
    s16 *arg;
    s32 h;
    s16 t;

    r = 0;
    while ((r = actorTaskNext(r, backColorTask)) != 0) {
        prev = (ColorTask *)r->prev;
        if (r->actor == actor) {
            actorTaskEnd(r);
            r = prev;
        }
    }
    arg = actor->args;
    *(u32 *)&to = longArg(arg + 4);
    h = arg[1];
    t = arg[1];
    if (h > 0) {
        n = actorTaskStart(actor, backColorTask);
        n->actor = actor;
        n->time = t;
        *(u32 *)&from = longArg(arg + 2);
        startColor(n, from, to, n->time);
        n->to = to;
    } else {
        SetBackColor(to.r, to.g, to.b);
    }
    return 6;
}

/* Animations leave bone arg[1] alone from now on. */
s32 kz_DisElemMotion(Actor *actor) {
    s32 i = actor->args[1];

    if (i >= actor->nbones) {
        errorPrint(NO_BONE, "kz_DisElemMotion()");
    }
    actor->bones[i].info->flags.b.own = 1;
    return 2;
}

/* Animations move it again. */
s32 kz_EnaElemMotion(Actor *actor) {
    s32 i = actor->args[1];

    if (i >= actor->nbones) {
        errorPrint(NO_BONE, "kz_EnaElemMotion()");
    }
    actor->bones[i].info->flags.b.own = 0;
    return 2;
}

/* Change the size of the character. */
void scaleTask(ScaleTask *task) {
    s32 n = task->time;
    s32 frames = gFrames;
    Actor *actor = task->actor;

    if (frames < n) {
        n = frames;
    }
    actor->scale.vx += task->speed[0] * n;
    actor->scale.vy += task->speed[1] * n;
    actor->scale.vz += task->speed[2] * n;
    task->time -= frames;
    if (task->time <= 0) {
        actor->scale = task->to;
        actorTaskEnd(task);
    }
}

/* Start it: to arg[1], arg[2], arg[3] in arg[4] frames. */
s32 scriptScale(Actor *actor) {
    s16 *arg = actor->args;
    s32 n = arg[4];
    u16 x = arg[1];
    u16 y = arg[2];
    u16 z = arg[3];

    if (n > 0) {
        ScaleTask *task = actorTaskStart(actor, scaleTask);
        s32 h;

        task->actor = actor;
        task->time = n;
        task->speed[0] = ((s16)x - actor->scale.vx) / n;
        task->speed[1] = ((s16)y - actor->scale.vy) / n;
        task->speed[2] = ((s16)z - actor->scale.vz) / n;
        task->to.vx = x;
        task->to.vy = y;
        task->to.vz = z;
        h = actor->late;
        if (h < 0) {
            n += h;
            if (n > 0) {
                n = -h;
                actor->scale.vx += task->speed[0] * n;
                actor->scale.vy += task->speed[1] * n;
                actor->scale.vz += task->speed[2] * n;
                task->time -= n;
            } else {
                actor->scale.vx = x;
                actor->scale.vy = y;
                actor->scale.vz = z;
                actorTaskEnd(task);
            }
        }
    } else {
        actor->scale.vx = x;
        actor->scale.vy = y;
        actor->scale.vz = z;
    }
    return 5;
}

/* Change the size of one bone. */
void boneScaleTask(ScaleTask *task) {
    s32 n = task->time;
    s32 frames = gFrames;
    Actor *actor = task->actor;
    s32 k = task->bone;

    if (frames < n) {
        n = frames;
    }
    actor->bones[k].scale.vx += task->speed[0] * n;
    actor->bones[k].scale.vy += task->speed[1] * n;
    actor->bones[k].scale.vz += task->speed[2] * n;
    if ((task->time -= frames) <= 0) {
        actor->bones[k].scale = task->to;
        actorTaskEnd(task);
    }
}

/* Start it: bone arg[1], to arg[2], arg[3], arg[4] in arg[5] frames. */
s32 scriptBoneScale(Actor *actor) {
    s16 *arg = actor->args;
    s32 n = arg[5];
    s32 k = arg[1];
    u16 x = arg[2];
    u16 y = arg[3];
    u16 z = arg[4];

    if (n > 0) {
        ScaleTask *task = actorTaskStart(actor, boneScaleTask);
        s32 h;

        task->actor = actor;
        task->time = n;
        task->speed[0] = ((s16)x - actor->bones[k].scale.vx) / n;
        task->speed[1] = ((s16)y - actor->bones[k].scale.vy) / n;
        task->speed[2] = ((s16)z - actor->bones[k].scale.vz) / n;
        task->bone = k;
        task->to.vx = x;
        task->to.vy = y;
        task->to.vz = z;
        h = actor->late;
        if (h < 0) {
            n += h;
            if (n > 0) {
                n = -h;
                actor->bones[k].scale.vx += task->speed[0] * n;
                actor->bones[k].scale.vy += task->speed[1] * n;
                actor->bones[k].scale.vz += task->speed[2] * n;
                task->time -= n;
            } else {
                actor->bones[k].scale.vx = x;
                actor->bones[k].scale.vy = y;
                actor->bones[k].scale.vz = z;
                actorTaskEnd(task);
            }
        }
    } else {
        actor->bones[k].scale.vx = x;
        actor->bones[k].scale.vy = y;
        actor->bones[k].scale.vz = z;
    }
    return 6;
}

/* Bone arg[1] gets its normal size. */
s32 scriptBoneScaleReset(Actor *actor) {
    Bone *bone = &actor->bones[actor->args[1]];

    bone->scale.vx = bone->scale.vy = bone->scale.vz = 0x1000;
    return 2;
}

/* Play a sound where the character is on the screen: more to the left or right, quieter when it
 * is far away. arg[1], arg[2]: name. */
s32 scriptSoundAt(Actor *actor) {
    SVECTOR v;
    SVECTOR *point;
    MATRIX *matrix;
    s32 sx;
    s32 depthPart;
    s32 gteFlag;
    s32 name;
    s32 z;
    s32 x;
    s32 y;
    Resource *res;
    s16 *arg = actor->args;

    name = arg[1] | (arg[2] << 16);
    actorGetPoint(actor, 0x10, (s32 *)&point, &matrix);
    ApplyMatrixSV(matrix, point, &v);
    v.vx += matrix->t[0];
    v.vy += matrix->t[1];
    v.vz += matrix->t[2];
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    z = RotTransPers(&v, &sx, &depthPart, &gteFlag);
    sx = (s16)sx - 0xA0;
    if (sx < -0xA0) {
        sx = -0xA0;
    } else if (sx > 0xA0) {
        sx = 0xA0;
    }
    x = sx * 48 / 160 + 0x80;
    if (z >= 0x2000) {
        z = 0x1FFF;
    }
    z = 0x1FFF - z;
    y = (z * 96 >> 13) + 0x20;
    res = 0;
    while ((res = resourceFindNext(res, 0x16, 0)) != 0) {
        if (res->name == name) {
            soundPlayData(resourceData(res), 0, x, y);
        }
    }
    return 4;
}

/* Does nothing. */
s32 scriptNop34(void) {
    return 3;
}

/* Play a sound in the middle, with volume arg[3]. */
s32 scriptSound(Actor *actor) {
    s16 *arg = actor->args;
    Resource *res = 0;
    s32 name = arg[1] | (arg[2] << 16);

    while ((res = resourceFindNext(res, 0x16, 0)) != 0) {
        if (res->name == name) {
            soundPlayData(resourceData(res), 0, 0x80, (u16)arg[3] & 0x7F);
        }
    }
    return 4;
}

/* Take over caster arg[1], ... */
s32 scriptTakeCaster(Actor *actor) {
    BattleChar *who = lookupCaster(actor->args[1]);

    if (who == 0) {
        errorPrint(NO_CASTER);
    }
    who->actor->takenBy = actor;
    return 2;
}

/* ... target arg[1], ... */
s32 scriptTakeTarget(Actor *actor) {
    BattleChar *who = lookupTarget(actor->args[1]);

    if (who == 0) {
        errorPrint(NO_TARGET);
    }
    who->actor->takenBy = actor;
    return 2;
}

/* ... all targets. */
s32 scriptTakeTargets(Actor *actor) {
    s32 i = 0;
    BattleChar *who;

    while (1) {
        who = lookupTarget(i);
        i++;
        if (who == 0) {
            break;
        }
        who->actor->takenBy = actor;
    }
    return 1;
}

/* Wait until another one takes this one over. */
s32 scriptWaitTaken(Actor *actor) {
    if (actor->takenBy == 0) {
        return 0;
    }
    actor->takenBy = 0;
    return 1;
}

/* Copy variable arg[2] of a caster to variable arg[3], ... */
s32 scriptGetCasterVar(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = lookupCaster(arg[1]);
    s32 dst, src;

    if (who == 0) {
        errorPrint(NO_CASTER2);
    }
    dst = arg[3];
    src = arg[2];
    actor->vars[dst] = who->actor->vars[src];
    return 4;
}

/* ... of a target, ... */
s32 scriptGetTargetVar(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = lookupTarget(arg[1]);
    s32 dst, src;

    if (who == 0) {
        errorPrint(NO_TARGET2);
    }
    dst = arg[3];
    src = arg[2];
    actor->vars[dst] = who->actor->vars[src];
    return 4;
}

/* ... and variable arg[3] to variable arg[2] of a caster, ... */
s32 scriptSetCasterVar(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = lookupCaster(arg[1]);
    s32 dst, src;

    if (who == 0) {
        errorPrint(NO_CASTER2);
    }
    dst = arg[2];
    src = arg[3];
    who->actor->vars[dst] = actor->vars[src];
    return 4;
}

/* ... of a target. */
s32 scriptSetTargetVar(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who = lookupTarget(arg[1]);
    s32 dst, src;

    if (who == 0) {
        errorPrint(NO_TARGET2);
    }
    dst = arg[2];
    src = arg[3];
    who->actor->vars[dst] = actor->vars[src];
    return 4;
}

/* Target arg[1] reacts to the hit. */
s32 kz_CallDamTarget(Actor *actor) {
    BattleChar *caster;
    BattleChar *who;

    if (!gHitIsWorkedOut) {
        gHitIsWorkedOut = 1;
        hitTargetsNext();
    }
    caster = findCaster(actor);
    if (!caster) {
        errorPrint(NOT_FOUND, "kz_CallDamTarget()", gWhoNames[0]);
    }
    who = lookupTarget(actor->args[1]);
    if (!who) {
        errorPrint(NOT_FOUND, "kz_CallDamTarget()", gWhoNames[1]);
    }
    if (actor != who->actor) {
        scriptStart(who->actor, caster->motion, 7);
    }
    return 2;
}

/* All targets do. */
s32 kz_CallDamTargetAll(Actor *actor) {
    BattleChar *caster;
    s32 i;
    BattleChar *who;

    if (!gHitIsWorkedOut) {
        gHitIsWorkedOut = 1;
        hitTargetsNext();
    }
    caster = findCaster(actor);
    if (!caster) {
        errorPrint(NOT_FOUND, "kz_CallDamTargetAll()", gWhoNames[0]);
    }
    for (i = 0; (who = lookupTarget(i)) != 0; i++) {
        if (actor != who->actor) {
            scriptStart(who->actor, caster->motion, 7);
        }
    }
    return 1;
}

/* Let a controller rumble. */
void rumbleTask(RumbleTask *task) {
    s16 frames;
    s32 change;

    controllerRumble(&gControllers[task->pad], 0, task->force);
    frames = task->time;
    if (task->time > gFrames) {
        frames = gFrames;
    }
    change = task->speed * frames;
    task->force += change;
    task->time -= gFrames;
    if (task->time <= 0) {
        actorTaskEnd(task);
    }
}

/* Start it: controller arg[1], force arg[2], arg[3] frames.
 * The force grows to twice arg[2] and then stops; perhaps it was meant to fade away. */
s32 scriptRumble(Actor *actor) {
    s16 *arg = actor->args;
    RumbleTask *task = actorTaskStart(actor, rumbleTask);
    s16 frames;

    task->actor = actor;
    task->pad = arg[1];
    task->force = arg[2];
    frames = arg[3];
    task->time = frames;
    task->speed = task->force / frames;
    return 4;
}

/* Hold another character: keep one of its bones at a bone of this one. */
void linkTask(LinkTask *task) {
    VECTOR b;
    VECTOR otherPos;

    actorGetPointPos(task->other, task->otherBone, &otherPos);
    task->dx = otherPos.vx - (task->other->pos.vx >> 12);
    task->dy = otherPos.vy - (task->other->pos.vy >> 12);
    task->dz = otherPos.vz - (task->other->pos.vz >> 12);
    actorGetPointPos(task->actor, task->bone, &b);
    task->other->pos.vx = (b.vx - task->dx) << 12;
    task->other->pos.vy = (b.vy - task->dy) << 12;
    task->other->pos.vz = (b.vz - task->dz) << 12;
    if (task->time != 0) {
        task->time -= gFrames;
        if (task->time <= 0) {
            actorTaskEnd(task);
        }
    }
}

/* Arg[1], arg[2]: which character; [3]: bone of this one; [4]: of the other; [5] to [7]:
 * not used later; [8]: frames, 0: no end. */
s32 kz_LinkEid(Actor *actor) {
    VECTOR v;
    s32 unused[4];
    s16 *arg = actor->args;
    LinkTask *t, *next;
    BattleChar *who;
    Actor *other;

    t = 0;
    while ((t = actorTaskNext(t, linkTask)) != 0) {
        if (t->actor == actor) {
            next = (LinkTask *)t->prev;
            actorTaskEnd(t);
        } else {
            next = (LinkTask *)t->next;
        }
        t = next;
    }
    getCasterOrTarget(who, arg);
    if (who == 0) {
        errorPrint(NOT_FOUND, "kz_LinkEid()", gWhoNames[arg[1]]);
    }
    other = who->actor;
    actorGetPointPos(other, arg[4], &v);
    t = actorTaskStart(actor, linkTask);
    t->actor = actor;
    t->other = other;
    t->bone = arg[3];
    t->otherBone = arg[4];
    t->unused1A = arg[5];
    t->unused1C = arg[6];
    t->unused1E = arg[7];
    t->dx = v.vx - (other->pos.vx >> 12);
    t->dy = v.vy - (other->pos.vy >> 12);
    t->dz = v.vz - (other->pos.vz >> 12);
    t->time = arg[8];
    return 9;
}

/* The first of the two pictures that scriptSwapPictures shows in turn, ... */
s32 scriptSwapPicture1(Actor *actor) {
    s16 *arg = actor->args;

    gPictureFrom1.x = arg[1];
    gPictureFrom1.y = arg[2];
    gPictureFrom1.w = arg[3];
    gPictureFrom1.h = arg[4];
    return 5;
}

/* ... second ... */
s32 scriptSwapPicture2(Actor *actor) {
    s16 *arg = actor->args;

    gPictureFrom2.x = arg[1];
    gPictureFrom2.y = arg[2];
    gPictureFrom2.w = arg[3];
    gPictureFrom2.h = arg[4];
    return 5;
}

/* ... and where the result goes: arg[3] is the place in the texture of a character,
 * a byte each for x and y. */
s32 kz_TimRectTo(Actor *actor) {
    s16 *arg = actor->args;
    BattleChar *who;
    s16 r[2];

    getCasterOrTarget(who, arg);
    if (!who) {
        errorPrint(NOT_FOUND, "kz_TimRectTo()", gWhoNames[arg[1]]);
    }
    actorGetTexturePos(who->actor, &r[0], &r[1]);
    gPictureTo.vx = ((u8 *)arg)[6] + r[0];
    gPictureTo.vy = ((u8 *)arg)[7] + r[1];
    return 4;
}
