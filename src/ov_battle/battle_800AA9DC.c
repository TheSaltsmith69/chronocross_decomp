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
    p.vx = (q[0].vx * w[k] + q[1].vx * w[k + 1] + q[2].vx * w[k + 2]) >> 16; \
    p.vy = 0; \
    p.vz = (q[0].vz * w[k] + q[1].vz * w[k + 1] + q[2].vz * w[k + 2]) >> 16; \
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

void moveTask(MoveTask *t);
void ovalTask(OvalTask *n);
void hopTask(HopTask *task);
void rotTask(RotTask *t);

/* Where the shadow of b falls on the ground, with the light at a; not farther than 0xC00. */
void shadowOnGround(SVECTOR *a, SVECTOR *b, SVECTOR *o) {
    VECTOR d, e;
    s32 r;

    d.vx = b->vx - a->vx;
    d.vy = b->vy - a->vy;
    d.vz = b->vz - a->vz;
    if ((__builtin_abs(d.vx) > 0x4000) | (__builtin_abs(d.vy) > 0x4000) | (__builtin_abs(d.vz) > 0x4000)) {
        d.vx = 0;
        d.vy = 0x1000;
        d.vz = 0;
    }
    VectorNormal(&d, &e);
    d.vy = 0;
    Square0(&d, &d);
    r = SquareRoot0(d.vx + d.vz);
    if (e.vy > 0) {
        if (r > 0x20) {
            r = b->vy * r / (a->vy - b->vy);
            if (r > 0xC00) {
                r = 0xC00;
            }
        } else {
            r = 0;
        }
    } else {
        r = 0xC00;
    }
    o->vx = b->vx + (e.vx * r >> 12);
    o->vy = 0;
    o->vz = b->vz + (e.vz * r >> 12);
}

/* Draw one side of a small shadow: a curve from q[0] to q[2] that bends to q[1], with the middle
 * of the shadow as four triangles. Each has its own draw mode: subtract from what is there. */
void shadowDrawSideSmall(Actor *ob, u32 *ot, SVECTOR *middle, SVECTOR *q) {
    SVECTOR a, b;
    s32 w[16];
    s32 flg, z0, z1, z2;
    ShadowG3 *p = (ShadowG3 *)gPacket;
    s32 sh = gDepthShift;
    s32 lim = (1 << (0xE - sh)) - 1;
    s32 i, j, t, c, z, s, m;
    u32 *o;

    if ((u8 *)(p + 4) < gPacketEnd) {
        /* fainter when it jumps */
        i = (ob->pos.vy >> 12) + ob->bones->pos.vy;
        if (i < 0) {
            c = gShadowDark - -i * gShadowDark / 1024;
            if (c < 8) {
                c = 8;
            }
        } else {
            c = gShadowDark;
        }
        c |= (c << 16) | (c << 8);
        curveWeights(w);
        curvePoint(b, 0);
        for (j = 0; j < 4; j++) {
            a = b;
            curvePoint(b, (j + 1) * 3);
            gte_ldv3(middle, &a, &b);
            gte_rtpt();
            gte_stflg(&flg);
            if (flg < 0) {
                continue;
            }
            gte_stsxy3(&p->g.x0, &p->g.x1, &p->g.x2);
            gte_stsz3(&z0, &z1, &z2);
            m = z1;
            if (z0 < m) {
                m = z0;
            }
            z0 = m;
            z = z2;
            if (m < z) {
                z = m;
            }
            z >>= sh + 2;
            z += 0x19;
            if (z > lim) {
                z = lim;
            }
            o = &ot[z];
            *(u32 *)&p->g.r0 = c | 0x32000000;
            *(u32 *)&p->g.r1 = 0;
            *(u32 *)&p->g.r2 = 0;
            gte_AddPrim(o, p, 0x0600);
            p->mode.tag.len = 1;
            p->mode.code[0] = 0xE1000240;
            addPrim(o, &p->mode);
            p++;
        }
        gPacket = (u8 *)p;
    }
}

/* The same for a big shadow: each triangle is cut into a small one and three quads. */
void shadowDrawSideBig(Actor *ob, u32 *ot, SVECTOR *middle, SVECTOR *q) {
    s32 col[4];
    SVECTOR pt[7];
    SVECTOR a, b, da, db;
    s32 w[16];
    s32 flg, sxy, flg2, z;
    ShadowG3 *p = (ShadowG3 *)gPacket;
    s32 sh = gDepthShift;
    s32 lim = (1 << (0xE - sh)) - 1;
    s32 i, j, t, c, s, r, k, n;
    DR_TPAGE *d;
    ShadowG4 *g;

    if ((u8 *)p + 0x2A0 < gPacketEnd) {
        i = (ob->pos.vy >> 12) + ob->bones->pos.vy;
        if (i < 0) {
            c = gShadowDark - -i * gShadowDark / 1024;
            if (c < 8) {
                c = 8;
            }
        } else {
            c = gShadowDark;
        }
        r = c / 4;
        c |= (c << 16) | (c << 8);
        col[0] = (r * 3) | ((r * 3) << 8) | ((r * 3) << 16);
        col[1] = (r * 2) | ((r * 2) << 8) | ((r * 2) << 16);
        col[2] = r | (r << 8) | (r << 16);
        col[3] = 0;
        curveWeights(w);
        curvePoint(b, 0);
        for (j = 0; j < 4; j++) {
            i = j + 1;
            k = i * 3;
            a = b;
            curvePoint(b, k);
            da.vx = (a.vx - middle->vx) / 4;
            da.vz = (a.vz - middle->vz) / 4;
            db.vx = (b.vx - middle->vx) / 4;
            db.vz = (b.vz - middle->vz) / 4;
            for (i = 1, n = 1; i < 4; i++, n += 2) {
                pt[n].vx = middle->vx + da.vx * i;
                pt[n].vz = middle->vz + da.vz * i;
                pt[n].vy = 0;
                pt[n + 1].vx = middle->vx + db.vx * i;
                pt[n + 1].vz = middle->vz + db.vz * i;
                pt[n + 1].vy = 0;
            }
            g = (ShadowG4 *)p;
            for (i = 0; i < 3; i++) {
                /* for i = 2 the last two are pt[7] and pt[8]: a and b, which follow in memory */
                gte_ldv3(&pt[i * 2 + 1], &pt[i * 2 + 2], &pt[i * 2 + 3]);
                gte_rtpt();
                gte_stflg(&flg);
                gte_stsxy0(&sxy);
                gte_ldv0(&pt[i * 2 + 4]);
                gte_rtps();
                gte_stflg(&flg2);
                flg |= flg2;
                if (flg < 0) {
                    continue;
                }
                gte_stsxy3(&g->g.x1, &g->g.x2, &g->g.x3);
                gte_avsz4();
                gte_stotz(&z);
                z >>= sh;
                if (z > lim) {
                    z = lim;
                }
                *(u32 *)&g->g.r0 = col[i] | 0x3A000000;
                *(u32 *)&g->g.r1 = col[i];
                *(u32 *)&g->g.r2 = *(u32 *)&g->g.r3 = col[i + 1];
                *(s32 *)&g->g.x0 = sxy;
                gte_AddPrim(&ot[z], g, 0x0800);
                d = &g->mode;
                d->tag.len = 1;
                d->code[0] = 0xE1000240;
                addPrim(&ot[z], d);
                g++;
            }
            p = (ShadowG3 *)g;
            gte_ldv3(middle, &pt[1], &pt[2]);
            gte_rtpt();
            gte_stflg(&flg);
            if (flg < 0) {
                continue;
            }
            gte_stsxy3(&p->g.x0, &p->g.x1, &p->g.x2);
            gte_avsz4();
            gte_stotz(&z);
            z >>= sh;
            if (z > lim) {
                z = lim;
            }
            *(u32 *)&p->g.r0 = c | 0x32000000;
            *(u32 *)&p->g.r1 = col[0];
            *(u32 *)&p->g.r2 = col[0];
            gte_AddPrim(&ot[z], p, 0x0600);
            d = &p->mode;
            d->tag.len = 1;
            d->code[0] = 0xE1000240;
            addPrim(&ot[z], d);
            p++;
        }
        gPacket = (u8 *)p;
    }
}

/* Draw the shadow of a character: the corners of its box and the point where the shadow of its
 * middle ends, with curves between them. */
void shadowDraw(Actor *o, u32 *ot) {
    MATRIX m0, m1;
    SVECTOR s;
    SVECTOR v[5];
    SVECTOR c;
    SVECTOR d[3];
    SVECTOR lo, hi;
    s32 i, n, f, max, r, k;

    lo.vx = o->min.vx - 0x80;
    lo.vz = o->min.vz - 0x80;
    lo.vy = o->min.vy;
    hi.vx = o->max.vx + 0x80;
    hi.vz = o->max.vz + 0x80;
    hi.vy = o->max.vy;
    v[1].vx = lo.vx;
    v[1].vz = hi.vz;
    v[2].vx = lo.vx;
    v[2].vz = lo.vz;
    v[3].vx = hi.vx;
    v[3].vz = lo.vz;
    v[4].vx = hi.vx;
    v[4].vz = hi.vz;
    v[1].vy = v[2].vy = v[3].vy = v[4].vy = c.vy = c.vx = c.vz = 0;
    s.vx = o->bones->world.t[0];
    s.vz = o->bones->world.t[2];
    s.vy = lo.vy;
    shadowOnGround(&gShadowLight, &s, &v[0]);
    /* from the world to the box */
    v[0].vy = 0;
    v[0].vx -= o->pos.vx >> 12;
    v[0].vz -= o->pos.vz >> 12;
    s.vx = -o->rot.vx;
    s.vy = -o->rot.vy;
    s.vz = -o->rot.vz;
    RotMatrix(&s, &m0);
    m0.t[0] = -o->bones->local.t[0];
    m0.t[1] = 0;
    m0.t[2] = -o->bones->local.t[2];
    SetRotMatrix(&m0);
    SetTransMatrix(&m0);
    gte_ldv0(&v[0]);
    gte_rt();
    gte_stlvsv(&v[0]);
    /* which sides it sticks out of */
    f = v[0].vx < lo.vx;
    if (hi.vx < v[0].vx) {
        f |= 2;
    }
    if (v[0].vz < lo.vz) {
        f |= 4;
    }
    if (hi.vz < v[0].vz) {
        f |= 8;
    }
    f <<= 3;
    s.vx = s.vz = s.vy = 0;
    RotMatrix(&s, &m1);
    m1.t[0] = o->bones->local.t[0];
    m1.t[1] = 0;
    m1.t[2] = o->bones->local.t[2];
    RotMatrix(&o->rot, &m0);
    m0.t[0] = o->pos.vx >> 12;
    m0.t[1] = 0;
    m0.t[2] = o->pos.vz >> 12;
    CompMatrix(&m0, &m1, &m0);
    CompMatrix(gActorCamera, &m0, &m0);
    SetRotMatrix(&m0);
    SetTransMatrix(&m0);
    max = 0;
    n = gShadowCorners[f + 7];
    for (i = 0; i < n; i++) {
        d[0] = v[gShadowCorners[f + i]];
        d[0].vx -= c.vx;
        d[0].vz -= c.vz;
        r = SquareRoot0(d[0].vx * d[0].vx + d[0].vz * d[0].vz);
        if (max < r) {
            max = r;
        }
    }
    n = gShadowCorners[f + 7];
    for (i = 0; i < n; i++) {
        k = f + i;
        d[0] = v[gShadowCorners[k]];
        d[1] = v[gShadowCorners[k + 1]];
        d[2] = v[gShadowCorners[k + 2]];
        if (max < 0x400) {
            shadowDrawSideSmall(o, ot, &c, d);
        } else {
            shadowDrawSideBig(o, ot, &c, d);
        }
    }
}

/* Wait for one frame. */
s32 scriptWaitFrame(Actor *a) {
    a->args++;
    return 0;
}

/* Draw the character in another way, and set flags for it. */
s32 scriptMirror(Actor *a) {
    s16 *arg = a->args;

    actorSetDraw(a, actorDrawMirrored);
    actorSetFlags(a, arg[1]);
    return 2;
}

/* Script command: the actor is not mirrored any more. */
s32 scriptMirrorOff(Actor *a) {
    actorResetDraw(a);
    actorClearFlags(a, ACTOR_MIRROR_X | ACTOR_MIRROR_Y | ACTOR_MIRROR_Z);
    return 1;
}

/* For debugging: command `by` has stopped a movement. Prints nothing in the finished game. */
void debugStopped(char *what, char *by) {
}

INCLUDE_RODATA("asm/ov_battle/nonmatchings/battle_800AA9DC", gDebugStoppedText);

/* Stop the moves of an actor in a straight line. by: who stops them, for the debug message. */
void stopMove(Actor *a, char *by) {
    ActorTask *t = 0;

    while ((t = actorTaskNext(t, moveTask)) != 0) {
        ActorTask *prev = t->prev;

        if (t->actor == a) {
            debugStopped("Move", by);
            actorTaskEnd(t);
            t = prev;
        }
    }
}

/* Unlike the others, this one only says it: the hop goes on. */
void reportHop(Actor *a, char *by) {
    ActorTask *t = 0;

    while ((t = actorTaskNext(t, hopTask)) != 0) {
        if (t->actor == a) {
            debugStopped("Hop", by);
        }
    }
}

/* Stop its moves along an oval. */
void stopOvalMove(Actor *a, char *by) {
    ActorTask *t = 0;

    while ((t = actorTaskNext(t, ovalTask)) != 0) {
        ActorTask *prev = t->prev;

        if (t->actor == a) {
            debugStopped("OvalMove", by);
            actorTaskEnd(t);
            t = prev;
        }
    }
}

/* Stop its rotations. */
void stopRotation(Actor *a, char *by) {
    ActorTask *t = 0;

    while ((t = actorTaskNext(t, rotTask)) != 0) {
        ActorTask *prev = t->prev;

        if (t->actor == a) {
            debugStopped("Rotation", by);
            actorTaskEnd(t);
            t = prev;
        }
    }
}

/* Move to a place in so many frames. */
MoveTask *moveToStart(Actor *a, VECTOR *to, s32 time) {
    MoveTask *t = actorTaskStart(a, moveTask);

    t->actor = a;
    t->time = time;
    a->speed.vx = (to->vx - a->pos.vx) / time;
    a->speed.vz = (to->vz - a->pos.vz) / time;
    a->speed.vy = (to->vy - a->pos.vy) / time;
    return t;
}

/* Task: move an actor in a straight line; at the end it is exactly at the goal. */
void moveTask(MoveTask *t) {
    s32 n = t->time;
    s32 d = gFrames;
    Actor *a = t->actor;

    if (d < n) {
        n = d;
    }
    a->pos.vx += a->speed.vx * n;
    a->pos.vy += a->speed.vy * n;
    a->pos.vz += a->speed.vz * n;
    if ((t->time -= d) <= 0) {
        a->pos.vx = t->to.vx << 12;
        a->pos.vy = t->to.vy << 12;
        a->pos.vz = t->to.vz << 12;
        a->speed.vx = a->speed.vy = a->speed.vz = 0;
        actorTaskEnd(t);
    }
}

/* Start a movement whose speed is set. If the command comes late, catch up at once. */
void moveStart(Actor *a, s32 time, SVECTOR *to) {
    s32 n = time + a->late;

    a->moveTime = time;
    if (n > 0) {
        MoveTask *t = actorTaskStart(a, moveTask);

        t->actor = a;
        t->time = n;
        t->to = *to;
        if (a->late < 0) {
            n = -a->late;
            a->pos.vx += a->speed.vx * n;
            a->pos.vy += a->speed.vy * n;
            a->pos.vz += a->speed.vz * n;
        }
    } else {
        a->pos.vx = to->vx << 12;
        a->pos.vy = to->vy << 12;
        a->pos.vz = to->vz << 12;
        a->speed.vx = a->speed.vy = a->speed.vz = 0;
    }
}

/* Walk up to target arg[1] in arg[2] frames. */
s32 MoveT(Actor *a) {
    char *name = "MoveT";
    s16 *arg = a->args;
    s32 id = arg[1];
    s32 n = arg[2];
    BattleChar *c;
    Actor *other;
    s32 k;
    Short3 t;
    VECTOR v;
    s32 dist;

    stopMove(a, name);
    reportHop(a, name);
    stopOvalMove(a, name);
    c = lookupTarget(id);
    if (!c) {
        errorStop();
    }
    other = c->actor;
    dirAndDistToTouch(a, other, &v, &dist, 0xF);
    t.v[0] = (a->pos.vx + v.vx * dist) >> 12;
    t.v[1] = (a->pos.vy + v.vy * dist) >> 12;
    t.v[2] = (a->pos.vz + v.vz * dist) >> 12;
    k = dist / n;
    a->speed.vx = v.vx * k;
    a->speed.vy = v.vy * k;
    dist = k;
    a->speed.vz = v.vz * k;
    moveStart(a, n, (SVECTOR *)&t);
    return 3;
}

/* Walk up to target arg[1] with speed arg[2]. */
s32 MoveS(Actor *a) {
    char *name = "MoveS";
    s16 *arg = a->args;
    s32 id = arg[1];
    s32 n = arg[2];
    BattleChar *c;
    Actor *other;
    Short3 t;
    VECTOR v;
    s32 dist;

    stopMove(a, name);
    reportHop(a, name);
    stopOvalMove(a, name);
    c = lookupTarget(id);
    if (!c) {
        errorStop();
    }
    other = c->actor;
    dirAndDistToTouch(a, other, &v, &dist, 0xF);
    t.v[0] = (a->pos.vx + v.vx * dist) >> 12;
    t.v[1] = (a->pos.vy + v.vy * dist) >> 12;
    t.v[2] = (a->pos.vz + v.vz * dist) >> 12;
    a->speed.vx = v.vx * n;
    a->speed.vy = v.vy * n;
    a->speed.vz = v.vz * n;
    moveStart(a, dist / n, (SVECTOR *)&t);
    return 3;
}

/* Go to the place in variables arg[1] and up, in arg[2] frames. */
s32 PosMoveT(Actor *a) {
    Short3 v;
    s16 *arg = a->args;
    s16 *p = scriptVar(a, arg[1]);
    s16 n = arg[2];

    stopMove(a, "PosMoveT");
    reportHop(a, "PosMoveT");
    stopOvalMove(a, "PosMoveT");
    v.v[0] = p[0];
    v.v[2] = p[1];
    v.v[1] = p[2];
    a->speed.vx = ((v.v[0] << 12) - a->pos.vx) / n;
    a->speed.vy = ((v.v[1] << 12) - a->pos.vy) / n;
    a->speed.vz = ((v.v[2] << 12) - a->pos.vz) / n;
    moveStart(a, n, (SVECTOR *)&v);
    return 3;
}

/* Go in the direction in variables arg[1] and up, for arg[2] frames, with speed arg[3]. */
s32 VecMoveT(Actor *a) {
    char *name = "VecMoveT";
    s16 *arg = a->args;
    s16 *v;
    s16 m, n;
    Short3 t;

    stopMove(a, name);
    reportHop(a, name);
    stopOvalMove(a, name);
    v = scriptVar(a, arg[1]);
    m = arg[3];
    a->speed.vx = v[0] * m;
    a->speed.vy = v[2] * m;
    a->speed.vz = v[1] * m;
    n = arg[2];
    t.v[0] = (a->pos.vx + a->speed.vx * n) >> 12;
    t.v[1] = (a->pos.vy + a->speed.vy * n) >> 12;
    t.v[2] = (a->pos.vz + a->speed.vz * n) >> 12;
    moveStart(a, n, (SVECTOR *)&t);
    return 4;
}

/* Does nothing. */
s32 scriptNop0E(void) {
    return 5;
}

/* Get the direction it moves in. */
s32 scriptGetMoveDir(Actor *a) {
    VECTOR v;
    s16 *d = scriptVar(a, a->args[1]);

    v.vx = a->speed.vx >> 8;
    v.vy = a->speed.vy >> 8;
    v.vz = a->speed.vz >> 8;
    VectorNormal(&v, &v);
    d[0] = v.vx;
    d[2] = v.vy;
    d[1] = v.vz;
    return 2;
}

/* Does nothing. */
s32 scriptNop10(void) {
    return 2;
}

/* Move on an oval and look ahead. */
void ovalTask(OvalTask *n) {
    VECTOR v, w;
    Actor *a = n->actor;
    s16 t;
    s32 d;

    t = n->time;
    if (n->time > gFrames) {
        t = gFrames;
    }
    d = n->speed * t;
    n->angle += d;
    ovalPoint(n->rx, n->rz, n->turn, (s16)n->angle, &v);
    w.vx = v.vz + n->center.vx;
    w.vy = v.vy;
    w.vz = v.vx + n->center.vz;
    v.vx = (w.vx - a->pos.vx) >> 8;
    v.vy = 0;
    v.vz = (w.vz - a->pos.vz) >> 8;
    VectorNormal(&v, &v);
    a->speed = v;
    a->rot.vy = -ratan2(v.vx, -v.vz);
    a->pos = w;
    *n->out = n->angle;
    n->time -= gFrames;
    if (n->time <= 0) {
        actorTaskEnd(n);
        a->speed.vz = 0;
        a->speed.vy = 0;
        a->speed.vx = 0;
    }
}

/* Go to a character on an oval. arg[1], arg[2]: which one; [3]: which side of it;
 * [4]: how wide the oval is; [5]: speed; [6]: variable for the angle; [7]: variable with the
 * angle at the end. */
s32 kz_OvalMoveS(Actor *a) {
    VECTOR v;
    VECTOR d;
    VECTOR c;

    struct {
        MATRIX m;
    } m;
    u32 len;
    s16 *arg = a->args;
    BattleChar *o;
    Actor *other;
    OvalTask *t;
    s32 ang, s;
    u32 r;

    stopMove(a, "OvalMoveS");
    reportHop(a, "OvalMoveS");
    stopOvalMove(a, "OvalMoveS");
    stopRotation(a, "OvalMoveS");
    getCasterOrTarget(o, arg);
    if (o == 0) {
        errorPrint(NOT_FOUND, "kz_OvalMoveS()", gWhoNames[arg[1]]);
    }
    other = o->actor;
    switch (arg[3]) {
    case 5:
        actorPlaceToTouch(a, other, &v, 0xF);
        break;
    case 6:
        charPlace(&m.m, 4, 0);
        v.vx = m.m.t[0] << 12;
        v.vy = m.m.t[1] << 12;
        v.vz = m.m.t[2] << 12;
        break;
    default:
        actorGetSidePos(other, arg[3], &v);
        break;
    }
    v.vy = 0;
    dirAndDistGround(&a->pos, &v, &d, (s32 *)&len);
    ang = -ratan2(d.vx, -d.vz);
    r = len * arg[4] >> 12;
    c.vx = a->pos.vx + d.vx * (len >> 1);
    c.vy = a->pos.vy;
    c.vz = a->pos.vz + d.vz * (len >> 1);
    s = *scriptVar(a, arg[7]) / abs(arg[5]);
    t = actorTaskStart(a, ovalTask);
    t->actor = a;
    t->time = a->late + s;
    t->turn = ang;
    t->rz = (s32)r / 2;
    t->rx = len >> 1;
    t->speed = arg[5];
    t->angle = arg[5] * abs(a->late);
    t->out = (u16 *)scriptVar(a, arg[6]);
    t->center = c;
    a->moveTime = s;
    return 8;
}

/* The place in the battle where it belongs. */
s32 kz_GetStandPos(Actor *a) {
    s16 *d = scriptVar(a, a->args[1]);
    BattleChar *c = findBattleChar(a);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_GetStandPos()", gWhoNames[2]);
    }
    d[0] = c->pos.vx;
    d[1] = c->pos.vz;
    d[2] = c->pos.vy;
    return 2;
}

/* A place at another character; sides as in OvalMoveS. */
s32 kz_GetPos(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c;
    Actor *other;
    s16 *r;
    VECTOR v;
    MATRIX m;

    getCasterOrTarget(c, arg);
    if (!c) {
        errorPrint(NOT_FOUND, "kz_GetPos()", gWhoNames[arg[1]]);
    }
    other = c->actor;
    r = scriptVar(a, arg[4]);
    switch (arg[3]) {
    case 5:
        actorPlaceToTouch(a, other, &v, 0xF);
        break;
    case 6:
        charPlace(&m, 4, 0);
        v.vx = m.t[0] << 12;
        v.vy = m.t[1] << 12;
        v.vz = m.t[2] << 12;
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
s32 scriptSetPos(Actor *a) {
    s16 *r = scriptVar(a, a->args[1]);

    a->pos.vx = r[0] << 12;
    a->pos.vz = r[1] << 12;
    a->pos.vy = r[2] << 12;
    return 2;
}

/* The place next to another character. */
s32 kz_GetApproachPos(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c;
    Actor *other;
    s16 *r;
    VECTOR v;
    s32 dist;

    getCasterOrTarget(c, arg);
    if (!c) {
        errorPrint(NOT_FOUND, "kz_GetApproachPos()", gWhoNames[arg[1]]);
    }
    other = c->actor;
    r = scriptVar(a, arg[3]);
    dirAndDistToTouch(a, other, &v, &dist, 0xF);
    r[0] = (a->pos.vx + v.vx * dist) >> 12;
    r[1] = (a->pos.vz + v.vz * dist) >> 12;
    r[2] = (a->pos.vy + v.vy * dist) >> 12;
    return 4;
}

/* The same, for bone arg[4] of this one. */
s32 kz_GetApproachPos2(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c;
    Actor *other;
    s16 *r;
    VECTOR v;
    s32 dist;

    getCasterOrTarget(c, arg);
    if (!c) {
        errorPrint(NOT_FOUND, "kz_GetApproachPos2()", gWhoNames[arg[1]]);
    }
    other = c->actor;
    r = scriptVar(a, arg[3]);
    dirAndDistToTouch(a, other, &v, &dist, arg[4]);
    r[0] = (a->pos.vx + v.vx * dist) >> 12;
    r[1] = (a->pos.vz + v.vz * dist) >> 12;
    r[2] = (a->pos.vy + v.vy * dist) >> 12;
    return 5;
}

/* The place of bone arg[3] of a character. */
s32 kz_GetELPos(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c;
    s16 *r;
    VECTOR v;

    getCasterOrTarget(c, arg);
    if (!c) {
        errorPrint(NOT_FOUND, "kz_GetELPos()", gWhoNames[arg[1]]);
    }
    r = scriptVar(a, arg[4]);
    actorGetPointPos(c->actor, arg[3], &v);
    r[0] = v.vx;
    r[1] = v.vz;
    r[2] = v.vy;
    return 5;
}

/* Raito: ratio. A point on the way to another character, arg[5] / 4096 of the distance. */
s32 kz_GetRaitoPos(Actor *a) {
    VECTOR from, to, dir;
    MATRIX m;
    s32 d;
    s16 *arg = a->args;
    s16 *r;
    BattleChar *c;
    Actor *other;

    getCasterOrTarget(c, arg);
    if (!c) {
        errorPrint(NOT_FOUND, "kz_GetRaitoPos()", gWhoNames[arg[1]]);
    }
    other = c->actor;
    r = scriptVar(a, arg[4]);
    switch (arg[3]) {
    case 5:
        actorPlaceToTouch(a, other, &to, 0xF);
        break;
    case 6:
        charPlace(&m, 4, 0);
        to.vx = m.t[0] << 12;
        to.vy = m.t[1] << 12;
        to.vz = m.t[2] << 12;
        break;
    default:
        actorGetSidePos(other, arg[3], &to);
        break;
    }
    from = a->pos;
    dirAndDistGround(&from, &to, &dir, &d);
    d = d * arg[5] / 4096;
    r[0] = (from.vx + dir.vx * d) >> 12;
    r[1] = (from.vz + dir.vz * d) >> 12;
    r[2] = (from.vy + dir.vy * d) >> 12;
    return 6;
}

/* Arg[4] units in front of a character, for the angle in variable arg[3].
 * Original bug: the error text is chosen by arg[2], not arg[1]. */
s32 kz_GetLenPos(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c;
    Actor *other;
    s16 *angle;
    s16 *r;
    s32 len;
    VECTOR v;

    getCasterOrTarget(c, arg);
    if (!c) {
        errorPrint(NOT_FOUND, "kz_GetLenPos()", gWhoNames[arg[2]]);
    }
    other = c->actor;
    angle = scriptVar(a, arg[3]);
    r = scriptVar(a, arg[5]);
    len = arg[4];
    v = other->pos;
    r[0] = (v.vx + -rsin(angle[0]) * len) >> 12;
    r[1] = (v.vz + -rcos(angle[0]) * len) >> 12;
    r[2] = v.vy >> 12;
    return 6;
}

/* One unit from bone arg[3] of a character, 60 degrees up from this one. */
s32 kz_GetKabuShockPos(Actor *a) {
    VECTOR d, v;
    SVECTOR rot;
    MATRIX m, unused;
    s32 dist;
    s16 *arg = a->args;
    s16 *r;
    BattleChar *c = 0;
    s16 kind;

    kind = arg[1];
    switch (arg[1]) {
    case 0:
        c = lookupCaster(arg[2]);
        break;
    case 1:
        c = lookupTarget(arg[2]);
        break;
    case 2:
        c = lookupChar(arg[2]);
        break;
    }
    if (!c) {
        errorPrint(NOT_FOUND, "kz_GetKabuShockPos()", gWhoNames[kind]);
    }
    actorGetPointPos(c->actor, arg[3], &v);
    v.vx <<= 12;
    v.vy <<= 12;
    v.vz <<= 12;
    dirAndDistGround(&v, &a->pos, &d, &dist);
    rot.vy = ratan2(-d.vx, -d.vz);
    rot.vx = 0x2AA;
    rot.vz = 0;
    RotMatrixZYX(&rot, &m);
    d.vx = 0;
    d.vy = 0;
    d.vz = -0x1000;
    ApplyMatrixLV(&m, &d, &d);
    r = scriptVar(a, arg[4]);
    r[0] = d.vx + (v.vx >> 12);
    r[1] = d.vz + (v.vz >> 12);
    r[2] = d.vy + (v.vy >> 12);
    return 5;
}

/* Hop: move with gravity. */
void hopTask(HopTask *task) {
    s16 n = task->time;
    Actor *a = task->actor;
    HopTask *t = task;
    s32 i;

    if (gFrames < n) {
        n = gFrames;
    }
    if (n > 0) {
        a->pos.vx += a->speed.vx * n;
        a->pos.vz += a->speed.vz * n;
        if (task->started == 0) {
            task->started += 1;
            a->pos.vy -= a->speed.vy / 2;
        }
        i = n;
        do {
            a->pos.vy += a->speed.vy;
            a->speed.vy += t->gravity;
        } while (--i != 0);
    }
    if ((t->time -= gFrames) <= 0) {
        a->pos.vx = t->x << 12;
        a->pos.vy = t->y << 12;
        a->pos.vz = t->z << 12;
        a->speed.vx = a->speed.vy = a->speed.vz = 0;
        actorTaskEnd(task);
    }
}

/* Hop to a place in so many frames; top is where it will be after half the time. */
HopTask *hopStart(Actor *a, VECTOR *to, VECTOR *top, s32 time, s32 gravity) {
    s32 h;
    s32 vx, vy, vz, dy, hh;
    HopTask *t;

    stopMove(a, "HopT");
    reportHop(a, "HopT");
    stopOvalMove(a, "HopT");
    vx = (to->vx - a->pos.vx) / time;
    vy = (to->vy - a->pos.vy) / time;
    a->speed.vx = vx;
    vz = (to->vz - a->pos.vz) / time;
    h = time / 2;
    vy -= gravity * h;
    dy = vy * h;
    hh = h * h;
    a->speed.vy = vy;
    a->speed.vz = vz;
    top->vx = a->pos.vx + a->speed.vx * h;
    top->vz = a->pos.vz + a->speed.vz * h;
    top->vy = a->pos.vy + (dy + gravity / 2 * hh);
    t = actorTaskStart(a, hopTask);
    t->actor = a;
    t->time = time;
    t->started = 0;
    t->x = to->vx >> 12;
    t->y = to->vy >> 12;
    t->z = to->vz >> 12;
    t->gravity = gravity;
    return t;
}

/* Up: get there when the speed is just 0. */
HopTask *hopUpStart(Actor *a, VECTOR *to, s32 time) {
    s32 vx, g, vz;
    HopTask *t;

    stopMove(a, "HopT");
    reportHop(a, "HopT");
    stopOvalMove(a, "HopT");
    vx = (to->vx - a->pos.vx) / time;
    g = -((to->vy - a->pos.vy) * 2) / (time * time);
    a->speed.vx = vx;
    vz = (to->vz - a->pos.vz) / time;
    a->speed.vy = -(g * time);
    a->speed.vz = vz;
    t = actorTaskStart(a, hopTask);
    t->actor = a;
    t->time = time;
    t->started = 0;
    t->x = to->vx >> 12;
    t->y = to->vy >> 12;
    t->z = to->vz >> 12;
    t->gravity = g;
    /* original bug: no return, but t is still in the right register */
}

/* Down: start with speed 0. */
HopTask *hopDownStart(Actor *a, VECTOR *to, s32 time) {
    s32 g, vz;
    HopTask *t;

    stopMove(a, "HopT");
    reportHop(a, "HopT");
    stopOvalMove(a, "HopT");
    g = to->vy;
    a->speed.vx = (to->vx - a->pos.vx) / time;
    vz = (to->vz - a->pos.vz) / time;
    g = ((g - a->pos.vy) * 2) / (time * time);
    a->speed.vy = 0;
    a->speed.vz = vz;
    t = actorTaskStart(a, hopTask);
    t->actor = a;
    t->time = time;
    t->started = 0;
    t->x = to->vx >> 12;
    t->y = to->vy >> 12;
    t->z = to->vz >> 12;
    t->gravity = g;
    /* no return here either */
}

/* Catch up, if the command came late. */
void hopCatchUp(Actor *a, HopTask *t) {
    if (t->time > 0) {
        s32 h = a->late;

        if (h < 0) {
            s32 n = -h;

            a->pos.vx += a->speed.vx * n;
            a->pos.vz += a->speed.vz * n;
            t->started += 1;
            a->pos.vy -= a->speed.vy / 2;
            while (n != 0) {
                a->pos.vy += a->speed.vy;
                a->speed.vy += t->gravity;
                n--;
            }
        }
    } else {
        a->pos.vx = t->x << 12;
        a->pos.vy = t->y << 12;
        a->pos.vz = t->z << 12;
        a->speed.vx = a->speed.vy = a->speed.vz = 0;
        actorTaskEnd(t);
    }
}

/* Jump to the place in variables arg[1] and up, in arg[3] frames. Variables arg[2] and up
 * get the highest point. */
s32 HopT(Actor *a) {
    s16 *arg = a->args;
    s16 *s = scriptVar(a, arg[1]);
    s16 *d;
    HopTask *t;
    VECTOR to;
    VECTOR top;

    d = scriptVar(a, arg[2]);
    to.vx = s[0] << 12;
    to.vz = s[1] << 12;
    to.vy = s[2] << 12;
    t = hopStart(a, &to, &top, arg[3], 0x9CCC);
    t->time += a->late;
    d[0] = top.vx >> 12;
    d[1] = top.vz >> 12;
    d[2] = top.vy >> 12;
    hopCatchUp(a, t);
    a->moveTime = arg[3];
    return 4;
}

/* Jump up to a place. */
s32 scriptHopUp(Actor *a) {
    s16 *arg = a->args;
    s16 *r = scriptVar(a, arg[1]);
    VECTOR v;
    HopTask *t;

    v.vx = r[0] << 12;
    v.vz = r[1] << 12;
    v.vy = r[2] << 12;
    t = hopUpStart(a, &v, arg[2]);
    t->time += a->late;
    hopCatchUp(a, t);
    a->moveTime = arg[2];
    return 3;
}

/* Fall down to a place. */
s32 scriptHopDown(Actor *a) {
    s16 *arg = a->args;
    s16 *r = scriptVar(a, arg[1]);
    VECTOR v;
    HopTask *t;

    v.vx = r[0] << 12;
    v.vz = r[1] << 12;
    v.vy = r[2] << 12;
    t = hopDownStart(a, &v, arg[2]);
    t->time += a->late;
    hopCatchUp(a, t);
    a->moveTime = arg[2];
    return 3;
}

/* Get the rotation. */
s32 scriptGetRot(Actor *a) {
    s16 *d = scriptVar(a, a->args[1]);

    d[0] = a->rot.vx;
    d[1] = a->rot.vz;
    d[2] = a->rot.vy;
    return 2;
}

/* Set the rotation. */
s32 scriptSetRot(Actor *a) {
    s16 *d = scriptVar(a, a->args[1]);

    a->rot.vx = d[0];
    a->rot.vz = d[1];
    a->rot.vy = d[2];
    return 2;
}

/* Task: turn an actor at a steady speed. */
void rotTask(RotTask *t) {
    s32 n = t->time;
    s32 d = gFrames;
    Actor *a = t->actor;

    if (d < n) {
        n = d;
    }
    t->rot.vx += t->speed.vx * n;
    t->rot.vy += t->speed.vy * n;
    t->rot.vz += t->speed.vz * n;
    a->rot.vx = (t->rot.vx >> 12) & 0xFFF;
    a->rot.vy = (t->rot.vy >> 12) & 0xFFF;
    a->rot.vz = (t->rot.vz >> 12) & 0xFFF;
    if ((t->time -= n) <= 0) {
        actorTaskEnd(t);
    }
}

/* Turn to the angles in variables arg[1] and up, in arg[2] frames. */
s32 Rot(Actor *a) {
    s16 *arg = a->args;
    s32 n = arg[2];
    s16 *r;
    SVECTOR to;
    SVECTOR d;
    VECTOR v;
    RotTask *t;
    s32 h;

    stopRotation(a, "Rot");
    r = scriptVar(a, arg[1]);
    to.vx = r[0] & 0xFFF;
    to.vz = r[1] & 0xFFF;
    to.vy = r[2] & 0xFFF;
    rotDifference(&a->rot, &to, &d);
    v.vx = (d.vx << 12) / n;
    v.vz = (d.vz << 12) / n;
    v.vy = (d.vy << 12) / n;
    t = actorTaskStart(a, rotTask);
    t->actor = a;
    t->time = n + a->late;
    t->speed.vx = v.vx;
    t->speed.vy = v.vy;
    t->speed.vz = v.vz;
    t->rot.vx = a->rot.vx << 12;
    t->rot.vy = a->rot.vy << 12;
    t->rot.vz = a->rot.vz << 12;
    if (a->late < 0) {
        h = a->late;
        t->rot.vx += t->speed.vx * (h >= 0 ? h : -h);
        h = a->late;
        t->rot.vy += t->speed.vy * (h >= 0 ? h : -h);
        h = a->late;
        t->rot.vz += t->speed.vz * (h >= 0 ? h : -h);
        a->rot.vx = (t->rot.vx >> 12) & 0xFFF;
        a->rot.vy = (t->rot.vy >> 12) & 0xFFF;
        a->rot.vz = (t->rot.vz >> 12) & 0xFFF;
    }
    return 3;
}

/* Turn one bone; time 0: forever. */
void boneRotTask(BoneRotTask *task) {
    BoneRotTask *t = task;
    Actor *a = task->actor;
    s32 n;
    s32 bone;

    if (task->time == 0) {
        n = gFrames;
    } else {
        s16 m = task->time;

        if (gFrames < task->time) {
            m = gFrames;
        }
        n = m;
    }
    t->rot.vx += t->speed.vx * n;
    t->rot.vy += t->speed.vy * n;
    t->rot.vz += t->speed.vz * n;
    bone = t->bone;
    a->bones[bone].rot.vx = (t->rot.vx >> 12) & 0xFFF;
    a->bones[bone].rot.vy = (t->rot.vy >> 12) & 0xFFF;
    a->bones[bone].rot.vz = (t->rot.vz >> 12) & 0xFFF;
    if (t->time != 0) {
        t->time -= n;
        if (t->time <= 0) {
            actorTaskEnd(task);
        }
    }
}

/* Turn bone arg[1] to the angles in variables arg[2] and up, in arg[3] frames. */
s32 scriptBoneRot(Actor *a) {
    SVECTOR r;
    SVECTOR o;
    VECTOR v;
    s16 *arg;
    BoneRotTask *n, *prev, *t;
    s32 bone, time;
    s16 *w;

    n = 0;
    arg = a->args;
    bone = arg[1];
    time = arg[3];
    while ((n = actorTaskNext(n, boneRotTask)) != 0) {
        prev = (BoneRotTask *)n->prev;
        if (n->actor == a && n->bone == bone) {
            actorTaskEnd(n);
            n = prev;
        }
    }
    w = scriptVar(a, arg[2]);
    r.vx = w[0] & 0xFFF;
    r.vz = w[1] & 0xFFF;
    r.vy = w[2] & 0xFFF;
    if (time != 0) {
        rotDifference(&a->bones[bone].rot, &r, &o);
        v.vx = (o.vx << 12) / time;
        v.vz = (o.vz << 12) / time;
        v.vy = (o.vy << 12) / time;
        t = actorTaskStart(a, boneRotTask);
        t->actor = a;
        t->time = time;
        t->bone = bone;
        t->speed.vx = v.vx;
        t->speed.vy = v.vy;
        t->speed.vz = v.vz;
        t->rot.vx = a->bones[bone].rot.vx << 12;
        t->rot.vy = a->bones[bone].rot.vy << 12;
        t->rot.vz = a->bones[bone].rot.vz << 12;
    } else {
        a->bones[bone].rot = r;
    }
    return 4;
}

/* Let bone arg[1] turn, with the speeds in variables arg[2] and up. */
s32 scriptBoneSpin(Actor *a) {
    s16 *arg = a->args;
    s32 bone = arg[1];
    BoneRotTask *n = 0;
    s16 *r;
    BoneRotTask *t;

    while ((n = actorTaskNext(n, boneRotTask)) != 0) {
        BoneRotTask *prev = (BoneRotTask *)n->prev;

        if (n->actor == a && n->bone == bone) {
            actorTaskEnd(n);
            n = prev;
        }
    }
    r = scriptVar(a, arg[2]);
    t = actorTaskStart(a, boneRotTask);
    t->actor = a;
    t->time = 0;
    t->bone = bone;
    t->speed.vx = r[0] << 12;
    t->speed.vy = r[2] << 12;
    t->speed.vz = r[1] << 12;
    t->rot.vx = a->bones[bone].rot.vx << 12;
    t->rot.vy = a->bones[bone].rot.vy << 12;
    t->rot.vz = a->bones[bone].rot.vz << 12;
    return 3;
}

/* Tilt the whole character (its first bone) up or down. */
void pitchTask(PitchTask *n) {
    s32 d;
    Actor *a = n->actor;
    s16 t = n->time;

    if (gFrames < n->time) {
        t = gFrames;
    }
    d = n->speed * t;
    a->bones->rot.vz += d;
    n->time -= gFrames;
    if (n->time <= 0) {
        a->bones->rot.vz = n->to;
        if (n->unlock != 0) {
            a->bones->info->flags.b.own = 0;
        }
        actorTaskEnd(n);
    }
}

/* Tilt the first bone of an actor to an angle in so many frames; without time left, at once. unlock: the bone goes
 * back to the motion at the end. */
void pitchStart(Actor *a, s16 time, s16 to, s16 unlock) {
    s32 t = time + a->late;
    PitchTask *q;

    if (t > 0) {
        q = actorTaskStart(a, pitchTask);
        q->actor = a;
        q->time = t;
        q->unlock = unlock;
        q->to = to;
        q->speed = (to - a->bones->rot.vz) / time;
        if (a->late < 0) {
            t = -a->late;
            a->bones->rot.vz += q->speed * t;
        }
    } else {
        a->bones->rot.vz = to;
        if (unlock != 0) {
            a->bones->info->flags.b.own = 0;
        }
    }
}

/* Stop that. */
void pitchStop(Actor *a) {
    ActorTask *t = 0;

    while ((t = actorTaskNext(t, pitchTask)) != 0) {
        ActorTask *prev = t->prev;

        if (t->actor == a) {
            actorTaskEnd(t);
            t = prev;
        }
    }
}

/* Tilt towards bone arg[3] of a character, in arg[4] frames. */
s32 PitchDown(Actor *a) {
    MATRIX m;
    SVECTOR r;
    VECTOR d, from, to;
    s32 dist[2];
    BattleChar *c;
    s16 *arg;
    s32 t;

    pitchStop(a);
    arg = a->args;
    c = 0;
    switch (arg[1]) {
    case 0:
        c = lookupCaster(arg[2]);
        break;
    case 1:
        c = lookupTarget(arg[2]);
        break;
    case 2:
        c = lookupChar(arg[2]);
        break;
    }
    if (c == 0) {
        errorPrint(NOT_FOUND, "PitchDown()", gWhoNames[arg[1]]);
    }
    {
        Actor *other = c->actor;

        actorGetPointPos(a, 9, &from);
        actorGetPointPos(other, arg[3], &to);
    }
    from.vx <<= 12;
    from.vy <<= 12;
    from.vz <<= 12;
    to.vx <<= 12;
    to.vy <<= 12;
    to.vz <<= 12;
    dirAndDist(&from, &to, &d, dist);
    r.vy = -ratan2(-d.vx, -d.vz);
    r.vz = 0;
    r.vx = 0;
    RotMatrix(&r, &m);
    ApplyMatrixLV(&m, &d, &d);
    VectorNormal(&d, &d);
    t = ratan2(d.vz, -d.vy);
    a->bones->info->flags.b.own = 1;
    a->pitch = a->bones->rot.vz;
    pitchStart(a, arg[4], t, 0);
    return 5;
}

/* Tilt back. */
s32 scriptPitchBack(Actor *a) {
    s16 *arg = a->args;

    pitchStop(a);
    pitchStart(a, arg[1], a->pitch, 1);
    return 2;
}

/* Tilt towards the place in variables arg[1] and up, in arg[2] frames. */
s32 scriptPitchToPos(Actor *a) {
    MATRIX m;
    SVECTOR r;
    VECTOR d, from, to;
    s32 dist[2];
    s16 *arg;
    s16 *p;
    s16 t;

    pitchStop(a);
    arg = a->args;
    p = scriptVar(a, arg[1]);
    actorGetPointPos(a, 9, &from);
    from.vx <<= 12;
    from.vy <<= 12;
    from.vz <<= 12;
    to.vx = p[0] << 12;
    to.vz = p[1] << 12;
    to.vy = p[2] << 12;
    dirAndDist(&from, &to, &d, dist);
    r.vy = -ratan2(-d.vx, -d.vz);
    r.vz = 0;
    r.vx = 0;
    RotMatrix(&r, &m);
    ApplyMatrixLV(&m, &d, &d);
    VectorNormal(&d, &d);
    t = ratan2(d.vz, -d.vy);
    a->bones->info->flags.b.own = 1;
    a->pitch = a->bones->rot.vz;
    pitchStart(a, arg[2], t, 0);
    return 3;
}

/* Turn to a place in so many frames. */
RotTask *lookStart(Actor *a, VECTOR *to, s32 time) {
    VECTOR unused, dir;
    s32 d;
    s32 t;
    s32 e;
    RotTask *q;

    dirAndDistGround(&a->pos, to, &dir, &d);
    d = ((s16)(ratan2(dir.vx, dir.vz) - 0x800)) - (a->rot.vy & 0xFFF);
    if (__builtin_abs(d) >= 0x800) {
        if (d < 0) {
            d += 0x1000;
        } else {
            d -= 0x1000;
        }
    }
    a->speed.vx = dir.vx;
    e = d << 12;
    a->speed.vz = dir.vz;
    t = time + a->late;
    a->speed.vy = 0;
    time = e / time;
    if (t <= 0) {
        a->rot.vy += d;
        q = 0;
    } else {
        if (t) { /* FAKE: both ways are the same */
            q = actorTaskStart(a, rotTask);
            q->actor = a;
            q->time = t;
            q->speed.vy = time;
            t = (q->speed.vz = 0);
            q->speed.vx = t;
            q->rot.vy = a->rot.vy << 12;
            q->rot.vx = (q->rot.vz = 0);
        } else {
            q = actorTaskStart(a, rotTask);
            q->actor = a;
            q->time = t;
            q->speed.vy = time;
            t = (q->speed.vz = 0);
            q->speed.vx = t;
            q->rot.vy = a->rot.vy << 12;
            q->rot.vx = (q->rot.vz = 0);
        }
        if (a->late < 0) {
            t = -a->late;
            q->rot.vx += q->speed.vx * t;
            q->rot.vy += q->speed.vy * t;
            q->rot.vz += q->speed.vz * t;
            a->rot.vx = (q->rot.vx >> 12) & 0xFFF;
            a->rot.vy = (q->rot.vy >> 12) & 0xFFF;
            a->rot.vz = (q->rot.vz >> 12) & 0xFFF;
        }
    }
    return q;
}

/* Turn to target arg[1] in arg[2] frames. */
s32 Look(Actor *a) {
    s16 *arg = a->args;
    s32 id = arg[1];
    s32 time = arg[2];
    char *name = "Look";
    BattleChar *c;

    stopMove(a, name);
    reportHop(a, name);
    stopOvalMove(a, name);
    stopRotation(a, name);
    c = lookupTarget(id);
    if (!c) {
        errorStop();
    }
    lookStart(a, &c->actor->pos, time);
    return 3;
}

/* Turn to the place in variables arg[1] and up. */
s32 LookPos(Actor *a) {
    s16 *arg = a->args;
    char *name = "LookPos";
    s16 *r;
    VECTOR v;

    stopOvalMove(a, name);
    stopRotation(a, name);
    r = scriptVar(a, arg[1]);
    v.vx = r[0] << 12;
    v.vy = r[2] << 12;
    v.vz = r[1] << 12;
    lookStart(a, &v, arg[2]);
    return 3;
}

/* Go back to its place in the battle in arg[2] frames. */
s32 kz_RetMoveT(Actor *a) {
    SVECTOR s;
    VECTOR d, v;
    s32 r;
    s32 t = a->args[2];
    BattleChar *c;
    char *name;

    if (t == 0) {
        t = 1;
        /* "the frame parameter of RetMoveT is 0." */
        errorPrint("kz_RetMoveT()\n  RetMoveT\202\314Freme\203p\203\211\203\201\201[\203^\202\252\202O\202\360\216w\222\350\202\263\202\352\202\304\202\242\202\334\202\267\201B\n");
    }
    name = "RetMoveT";
    stopMove(a, name);
    reportHop(a, name);
    stopOvalMove(a, name);
    c = findBattleChar(a);
    if (!c) {
        errorPrint(NOT_FOUND, "kz_RetMoveT()", gWhoNames[2]);
    }
    s = c->pos;
    v.vx = s.vx << 12;
    v.vy = s.vy << 12;
    v.vz = s.vz << 12;
    dirAndDistGround(&a->pos, &v, &d, &r);
    r = r / t;
    a->speed.vx = d.vx * r;
    a->speed.vz = d.vz * r;
    a->speed.vy = d.vy * r;
    moveStart(a, t, &s);
    return 3;
}

/* Does nothing. */
s32 scriptNop14(void) {
    return 3;
}

/* Keep looking at a bone of another character. */
void faceLockOnTask(LookTask *t) {
    actorGetPointPos(t->target->actor, t->bone, &t->actor->look);
}

/* Look at bone arg[3] of a character. */
s32 kz_FaceLockOn(Actor *a) {
    s16 *arg = a->args;
    s16 kind = arg[1];
    u16 bone = arg[3];
    BattleChar *c = 0;
    ActorTask *p;
    LookTask *t;

    switch (kind) {
    case 0:
        c = lookupCaster(arg[2]);
        break;
    case 1:
        c = lookupTarget(arg[2]);
        break;
    case 2:
        c = lookupChar(arg[2]);
        break;
    }
    if (!c) {
        errorPrint(NOT_FOUND, "kz_FaceLockOn()", gWhoNames[arg[1]]);
    }
    actorGetPointPos(c->actor, (s16)bone, &a->look);
    p = 0;
    while ((p = actorTaskNext(p, faceLockOnTask)) != 0) {
        ActorTask *prev = p->prev;

        if (p->actor == a) {
            actorTaskEnd(p);
            p = prev;
        }
    }
    t = actorTaskStart(a, faceLockOnTask);
    t->actor = a;
    t->target = c;
    t->bone = (s16)bone;
    actorStartLook(a, 0, 0xE00);
    return 4;
}

/* End of FaceLockOn. */
s32 scriptFaceLockOff(Actor *a) {
    ActorTask *p = 0;

    while ((p = actorTaskNext(p, faceLockOnTask)) != 0) {
        ActorTask *prev = p->prev;

        if (p->actor == a) {
            actorTaskEnd(p);
            p = prev;
        }
    }
    actorStopLook(a, 0);
    return 1;
}

/* Which attack it is, and with which hand. */
s32 Kz_GeAttackData(Actor *a) {
    s16 *arg = a->args;
    BattleAction *p = getAction();
    s16 *kind, *hand;

    if (p == 0) {
        errorPrint(IS_NULL, "Kz_GeAttackData()", "GET_ACTION");
        return 3;
    }
    kind = scriptVar(a, arg[1]);
    hand = scriptVar(a, arg[2]);
    *kind = p->which;
    *hand = gAttackHand;
    return 3;
}

/* How many frames to blend from the attack before into this one. The table is in
 * the files of the model: [other hand + (attack before + 1) * 2][attack][hand]. */
s32 Kz_GetHokanFrame(Actor *a) {
    s16 *arg = a->args;
    u8 *h = actorGetFileHead(a);
    BattleAction *q = getAction();
    BattleAction *n;
    u8 *e;
    u8 b;

    n = q;
    if (n == 0) {
        errorPrint(IS_NULL, "Kz_GetHokanFrame()", "GET_ACTION");
        return 2;
    }
    e = &h[4 + (((gAttackHand ^ 1) + (gAttackBefore + 1) * 2) * 8 + q->which * 2 + gAttackHand) * 2];
    b = *e;
    *scriptVar(a, arg[1]) = b;
    gAttackBefore = n->which;
    return 2;
}

/* Does nothing. */
s32 scriptNop87(void) {
    return 1;
}

/* The next ones put something about the caster (arg[1] = 0) or the target (1) in variable arg[2]. */
s32 kz_GetCommon(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleCharFirst(a, arg[1]);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_GetCommon()", gWhoNames[arg[1]]);
    }
    *scriptVar(a, arg[2]) = c->common;
    return 3;
}

/* Script command: put a value of a character into a variable: hitKind. Arguments: which character, variable. */
s32 kz_GetHitType(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleCharFirst(a, arg[1]);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_GetHitType()", gWhoNames[arg[1]]);
    }
    *scriptVar(a, arg[2]) = c->hitKind;
    return 3;
}

/* Script command: put a value of a character into a variable: 1 if it is dead. Arguments: which character, variable. */
s32 kz_GetDeath(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleCharFirst(a, arg[1]);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_GetDeath()", gWhoNames[arg[1]]);
    }
    *scriptVar(a, arg[2]) = ((Dead *)&c->flags)->dead;
    return 3;
}

/* Script command: put a value of a character into a variable: the lower half of its flags. Arguments: which character,
 * variable. */
s32 kz_GetStatusL(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleCharFirst(a, arg[1]);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_GetStatusL()", gWhoNames[arg[1]]);
    }
    *scriptVar(a, arg[2]) = ((u16 *)&c->flags)[0];
    return 3;
}

/* Script command: put a value of a character into a variable: the upper half of its flags. Arguments: which character,
 * variable. */
s32 kz_GetStatusH(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleCharFirst(a, arg[1]);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_GetStatusH()", gWhoNames[arg[1]]);
    }
    *scriptVar(a, arg[2]) = ((u16 *)&c->flags)[1];
    return 3;
}

/* Script command: put a value of a character into a variable: its status bits, part 0. Arguments: which character,
 * variable. */
s32 kz_GetBtStatus0(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleCharFirst(a, arg[1]);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_GetBtStatus0()", gWhoNames[arg[1]]);
    }
    *scriptVar(a, arg[2]) = c->status0;
    return 3;
}

/* Script command: put a value of a character into a variable: its status bits, part 1. Arguments: which character,
 * variable. */
s32 kz_GetBtStatus1(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleCharFirst(a, arg[1]);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_GetBtStatus1()", gWhoNames[arg[1]]);
    }
    *scriptVar(a, arg[2]) = c->status1;
    return 3;
}

/* Script command: put a value of a character into a variable: its status bits, part 2. Arguments: which character,
 * variable. */
s32 kz_GetBtStatus2(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleCharFirst(a, arg[1]);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_GetBtStatus2()", gWhoNames[arg[1]]);
    }
    *scriptVar(a, arg[2]) = c->status2;
    return 3;
}

/* Script command: put a value of a character into a variable: its status bits, part 3. Arguments: which character,
 * variable. */
s32 kz_GetBtStatus3(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleCharFirst(a, arg[1]);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_GetBtStatus3()", gWhoNames[arg[1]]);
    }
    *scriptVar(a, arg[2]) = c->status3;
    return 3;
}

/* Its element */
s32 kz_GetAttrib(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleCharFirst(a, arg[1]);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_GetAttrib()", gWhoNames[arg[1]]);
    }
    *scriptVar(a, arg[2]) = c->element;
    return 3;
}

/* It is a monster */
s32 kz_GetMonBit(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleCharFirst(a, arg[1]);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_GetMonBit()", gWhoNames[arg[1]]);
    }
    *scriptVar(a, arg[2]) = c->model >> 15;
    return 3;
}

/* Script command: put a value of a character into a variable: its sex. Arguments: which character, variable. */
s32 kz_GetOption(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleCharFirst(a, arg[1]);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_GetOption()", gWhoNames[arg[1]]);
    }
    *scriptVar(a, arg[2]) = c->sex;
    return 3;
}

/* Take it out of the battle. */
s32 kz_Erase(Actor *a) {
    BattleChar *c = findBattleChar(a);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_Erase()", gWhoNames[2]);
    }
    c->flags &= ~2;
    return 2;
}

/* A number that scripts can leave for each other. */
s32 scriptGetSignal(Actor *a) {
    s16 *r = scriptVar(a, a->args[1]);

    *r = a->signal;
    return 2;
}

/* Script command: give its actor a signal, for others to see. */
s32 scriptSetSignal(Actor *a) {
    a->signal = a->args[1];
    return 2;
}

/* Script command: put the model number of its own character into a variable. */
s32 kz_GetModelNum(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleChar(a);

    if (!c) {
        errorPrint("%s\n  %s\x82\xC5\x8E\xA9\x95\xAA\x82\xCC\x8F\xEE\x95\xF1\x82\xAA\x8C\xA9\x82\xC2\x82\xA9\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x82\xC5\x82\xB5\x82\xBD\x81\x42\n%x\n", "kz_GetModelNum()", gWhoNames[2], a);
    }
    *scriptVar(a, arg[1]) = c->model & 0x7FFF;
    return 2;
}

/* Script command: put bits 4 to 6 of the flags of its own character into a variable. */
s32 kz_GetPnum(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleChar(a);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_GetPnum()", gWhoNames[2]);
    }
    *scriptVar(a, arg[1]) = (c->flags >> 4) & 7;
    return 2;
}

/* How many targets there are, and which one this is. */
s32 kz_GetNumberTarget(Actor *a) {
    s16 *arg = a->args;
    s16 *count, *index;
    BattleChar *p;
    s32 n, me;

    count = scriptVar(a, arg[1]);
    index = scriptVar(a, arg[2]);
    n = 0;
    me = -1;
    while (1) {
        p = lookupTarget(n);
        if (p == 0) {
            break;
        }
        if (p->actor == a) {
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
s32 kz_CheckEquipGrandorion(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleChar(a);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_CheckEquipGrandorion()", gWhoNames[2]);
    }
    *scriptVar(a, arg[1]) = (c->flags >> 13) & 1;
    return 2;
}

/* ... the Hero's Shield ... */
s32 kz_CheckEquipBraveShield(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleChar(a);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_CheckEquipBraveShield()", gWhoNames[2]);
    }
    *scriptVar(a, arg[1]) = (c->flags >> 14) & 1;
    return 2;
}

/* ... the Hero's Medal. */
s32 kz_CheckEquipBraveGoods(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleChar(a);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_CheckEquipBraveGoods()", gWhoNames[2]);
    }
    *scriptVar(a, arg[1]) = (c->flags >> 15) & 1;
    return 2;
}

/* Script command: put a value of a character into a variable: its damage. Arguments: which character, variable. */
s32 kz_GetBeta(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = findBattleCharFirst(a, arg[1]);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_GetBeta()", gWhoNames[arg[1]]);
    }
    *scriptVar(a, arg[2]) = c->damage;
    return 3;
}

/* Blink: show part a without part b, then b without a. */
void partBlinkStep(BlinkTask *task, s32 again) {
    s32 n = again;
    BlinkTask *t = task;
    Actor *a = t->actor;

    if (t->on == 0) {
        t->on = 1;
        t->time += t->timeOn;
        actorSetMeshFlags(a, t->a, 1);
        actorClearMeshFlags(a, t->b, 1);
    } else {
        t->on = 0;
        t->time += t->timeOff;
        actorSetMeshFlags(a, t->b, 1);
        actorClearMeshFlags(a, t->a, 1);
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
void partBlinkTask(BlinkTask *t) {
    s16 v = t->time - gFrames;

    t->time = v;
    if (v < 0) {
        partBlinkStep(t, 8);
    }
}

/* Start it: parts arg[1] and arg[2], times arg[3] and arg[4]. */
s32 scriptPartBlink(Actor *a) {
    s16 *arg = a->args;
    u16 x = arg[1];
    s16 xs = arg[1];
    s32 y = (u16)arg[2];
    s16 ys = arg[2];
    BlinkTask *t = 0;
    BlinkTask *p;

    while ((t = actorTaskNext(t, partBlinkTask))) {
        BlinkTask *prev = (BlinkTask *)t->prev;

        p = t;
        if (p->actor == a && p->a == xs && p->b == ys) {
            actorTaskEnd(t);
            t = prev;
        }
    }
    p = actorTaskStart(a, partBlinkTask);
    p->actor = a;
    p->on = 0;
    p->time = 0;
    p->a = x;
    p->b = y;
    p->timeOff = arg[3];
    p->timeOn = arg[4];
    return 5;
}

/* Stop it. */
s32 scriptPartBlinkOff(Actor *a) {
    s16 *arg = a->args;
    BlinkTask *t = 0;

    while ((t = actorTaskNext(t, partBlinkTask)) != 0) {
        BlinkTask *prev = (BlinkTask *)t->prev;

        if (t->actor == a && t->a == arg[1] && t->b == arg[2]) {
            actorTaskEnd(t);
            t = prev;
        }
    }
    return 3;
}

/* Show weapon arg[1], or both. */
s32 scriptShowWeapon(Actor *a) {
    s32 i = a->args[1];

    if (i < 2) {
        if (i >= 0) {
            a->held[i].hidden = 0;
            goto end;
        }
    }
    a->held[1].hidden = 0;
    a->held[0].hidden = 0;
end:
    return 2;
}

/* Hide it. */
s32 scriptHideWeapon(Actor *a) {
    s32 i = a->args[1];

    if (i < 2) {
        if (i >= 0) {
            a->held[i].hidden = 1;
            goto end;
        }
    }
    a->held[1].hidden = 1;
    a->held[0].hidden = 1;
end:
    return 2;
}

/* Color of the whole character. */
s32 scriptColor(Actor *a) {
    s16 *arg = a->args;

    actorSetColor(a, longArg(arg + 1));
    return 3;
}

/* Transparency: 0 none, else 1 + the kind. */
s32 scriptBlend(Actor *a) {
    s16 *arg = a->args;

    if (arg[1]) {
        actorSetFlags(a, ACTOR_TRANSLUCENT);
        actorSetBlend(a, arg[1] - 1);
    } else {
        actorClearFlags(a, ACTOR_TRANSLUCENT);
    }
    return 2;
}

/* Place of the texture. */
s32 scriptTexturePos(Actor *a) {
    s16 *arg = a->args;
    u16 y = arg[2];

    a->tpage = (a->tpage & 0xFFE0) | (((s16)(y & 0x100) >> 4) | (((u16)arg[1] & 0x3FF) >> 6) | ((y & 0x200) << 2));
    return 3;
}

/* Place of its colors (CLUT). */
s32 scriptClutPos(Actor *a) {
    s16 *arg = a->args;

    a->clut = ((u16)arg[2] << 6) | (((u16)arg[1] >> 4) & 0x3F);
    return 3;
}

/* Script command: the actor has a shadow. */
s32 scriptShadowOn(Actor *a) {
    actorSetFlags(a, ACTOR_SHADOW);
    return 1;
}

/* Script command: it has none. */
s32 scriptShadowOff(Actor *a) {
    actorClearFlags(a, ACTOR_SHADOW);
    return 1;
}

/* Show the damage of this one now. */
s32 kz_CallDamage(Actor *a) {
    BattleChar *c = findBattleCharFirst(a, 1);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_CallDamage()", gWhoNames[1]);
    }
    numberShowTarget(c);
    return 1;
}

/* CallDamageTarget. Original bug: arg is never set. What is left in the register is the address of
 * this function, so it looks for target 0x27BD, half of its own first instruction. */
s32 kz_CallDamageTarget(void) {
    s16 *arg;
    BattleChar *c;

    c = lookupTarget(arg[1]);
    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_CallDamageTarget()", gWhoNames[1]);
    }
    numberShowTarget(c);
    return 2;
}

/* Other eyes. */
s32 kz_ChgEye(Actor *a) {
    BattleChar *c = findBattleChar(a);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_ChgEye()", gWhoNames[2]);
    }
    if ((c->flags >> 12) & 1) {
        actorSetEyes(a, a->args[1]);
    }
    return 2;
}

/* Let the eyes blink. */
s32 kz_BlinkOn(Actor *a) {
    BattleChar *c = findBattleChar(a);

    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_BlinkOn()", gWhoNames[2]);
    }
    if ((c->flags >> 12) & 1) {
        actorSetFlags(a, ACTOR_BLINKS);
    }
    return 1;
}

/* Script command: the actor does not blink any more, its eyes are open. */
s32 scriptBlinkOff(Actor *a) {
    actorClearFlags(a, ACTOR_BLINKS);
    actorSetEyes(a, 0);
    return 1;
}

/* Start a camera script, unless it was the last one. */
s32 scriptCamera(Actor *a) {
    s16 *arg = a->args;
    s32 name = arg[1] | (arg[2] << 16);

    if ((gCameraStartedLast & 0xFFFFFF) != (name & 0xFFFFFF)) {
        Resource *r = 0;
        Resource *own = a->model->file;

        if (own) {
            r = fileFindResource(0xC, name, own->flags & 0x3F);
        }
        if (r) {
            cameraScriptStartRes(r);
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
s32 scriptGenerator(Actor *a) {
    s16 *arg = a->args;
    Resource *r = 0;
    s32 name = arg[1] | (arg[2] << 16);

    if ((gGenStartedLast & 0xFFFFFF) != (name & 0xFFFFFF)) {
        Resource *own = gAttackResources;

        if (own || (own = gEffectFile)) {
            r = fileFindResource(0x10, name, own->flags & 0x3F);
        }
        if (r) {
            timelineStartNow(resourceData(r), r->name);
        } else {
            timelineStartByName(name);
        }
        gGenStartedLast = name;
    }
    return 3;
}

/* The same, always. */
s32 scriptGeneratorAlways(Actor *a) {
    s16 *arg = a->args;
    Resource *r = 0;
    s32 name = arg[1] | (arg[2] << 16);
    Resource *own = gAttackResources;

    if (own || (own = gEffectFile)) {
        r = fileFindResource(0x10, name, own->flags & 0x3F);
    }
    if (r) {
        timelineStartNow(resourceData(r), r->name);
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
    CVECTOR c;
    s32 x, y, z;
    s32 t;
    POLY_F4 *p;
    DR_TPAGE *m;
    ColorTask *q;

    q = task;
    task->time = -FRAMES.n + task->time;
    t = FRAMES.n;
    if (task->time <= 0) {
        actorTaskEnd(task);
        return;
    }
    x = q->dr * t;
    y = q->dg * t;
    z = q->db * t;
    q->r += x;
    q->g += y;
    q->b += z;
    c.r = (u16)q->r >> 4;
    c.g = (u16)q->g >> 4;
    c.b = (u16)q->b >> 4;
    p = (POLY_F4 *)gPacket;
    if ((u32)p + 0x20 < (u32)gPacketEnd) {
        gPacket = (u8 *)(p + 1);
        p->x0 = 0;
        p->y0 = 0;
        p->x1 = 0x140;
        p->y1 = 0;
        p->x2 = 0;
        p->y2 = 0xE0;
        p->x3 = 0x140;
        p->y3 = 0xE0;
        *(u32 *)&p->r0 = *(u32 *)&c;
        p->tag.len = 5;
        p->code = 0x28;
        addPrim(gOt, p);
        if (q->n != 0) {
            p->code |= 2;
            m = (DR_TPAGE *)gPacket;
            gPacket = (u8 *)(m + 1);
            m->tag.len = 1;
            m->code[0] = (((q->n - 1) << 5) & 0x9FF) | 0xE1000200;
            addPrim(gOt, m);
        }
    }
}

/* Start it: arg[1] frames, transparency arg[2], from color arg[3] to arg[5]. */
s32 scriptScreenColor(Actor *a) {
    CVECTOR c, d;
    s16 *arg = a->args;
    s16 t = arg[1];
    ColorTask *q;

    if (t > 0) {
        q = actorTaskStart(a, screenColorTask);
        q->actor = a;
        q->time = t + a->late;
        q->n = arg[2];
        *(u32 *)&c = longArg(arg + 3);
        *(u32 *)&d = longArg(arg + 5);
        startColor(q, c, d, t);
        q->to = d;
        if (a->late < 0) {
            q->r += q->dr * -a->late;
            q->g += q->dg * -a->late;
            q->b += q->db * -a->late;
        }
    }
    return 7;
}

/* Change the color of the whole character. */
void actorColorTask(ColorTask *task) {
    CVECTOR c;
    ColorTask *q = task;
    Actor *a = task->actor;
    s32 x, y, z;
    s16 t = ((s32)task->time > (s32)gFrames) ? gFrames : (s32)task->time;

    stepColor(task, q, t);
    c.r = (u16)q->r >> 4;
    c.g = (u16)q->g >> 4;
    c.b = (u16)q->b >> 4;
    c.cd = 0;
    *(u32 *)&a->color = *(u32 *)&c;
    q->time -= gFrames;
    if (q->time <= 0) {
        *(u32 *)&a->color = *(u32 *)&q->to;
        actorTaskEnd(task);
    }
}

/* Start it: arguments as for scriptScreenColor. */
s32 scriptColorFade(Actor *a) {
    CVECTOR c, e;
    ColorTask *n, *prev, *r;
    s16 *arg;
    s32 h;
    s16 t;
    s16 x, y, z;

    r = 0;
    while ((r = actorTaskNext(r, actorColorTask)) != 0) {
        prev = (ColorTask *)r->prev;
        if (r->actor == a) {
            actorTaskEnd(r);
            r = prev;
        }
    }
    arg = a->args;
    h = arg[1];
    t = arg[1];
    if (h > 0) {
        n = actorTaskStart(a, actorColorTask);
        n->actor = a;
        n->time = t;
        n->n = arg[2];
        *(u32 *)&c = longArg(arg + 3);
        *(u32 *)&e = longArg(arg + 5);
        startColor(n, c, e, h);
        n->to = e;
        *(u32 *)&a->color = *(u32 *)&c;
        if (a->late < 0) {
            if ((s16)(t + a->late) > 0) {
                s16 m = -a->late;

                x = n->dr * m;
                y = n->dg * m;
                z = n->db * m;
                n->r += x;
                n->g += y;
                n->b += z;
                c.r = (u16)n->r >> 4;
                c.g = (u16)n->g >> 4;
                c.b = (u16)n->b >> 4;
                c.cd = 0;
                *(u32 *)&a->color = *(u32 *)&c;
                n->time -= m;
            } else {
                actorSetColor(a, longArg(arg + 5));
                actorTaskEnd(n);
            }
        }
    } else {
        actorSetColor(a, longArg(arg + 5));
    }
    if (arg[2] != 0) {
        actorSetFlags(a, ACTOR_TRANSLUCENT);
        actorSetBlend(a, arg[2] - 1);
    } else {
        actorClearFlags(a, ACTOR_TRANSLUCENT);
    }
    return 7;
}

/* Change the color of one part of the character. */
void meshColorTask(ColorTask *task) {
    s32 unused[2];
    ColorTask *q = task;
    Actor *a = task->actor;
    s32 x, y, z;
    s16 t = ((s32)task->time > (s32)gFrames) ? gFrames : (s32)task->time;

    stepColor(task, q, t);
    a->colors[q->n].r = (u16)q->r >> 4;
    a->colors[q->n].g = (u16)q->g >> 4;
    a->colors[q->n].b = (u16)q->b >> 4;
    q->time -= gFrames;
    if (q->time <= 0) {
        copyRGB(a->colors[q->n], q->to);
        actorTaskEnd(task);
    }
}

/* Start it: part arg[1], arg[2] frames, transparency arg[3], from color arg[4] to arg[6]. */
s32 scriptMeshColorFade(Actor *a) {
    CVECTOR c, e;
    ColorTask *n, *prev, *r;
    s16 *arg = a->args;
    s16 t = arg[2];
    s16 i = arg[1];
    s32 h = arg[1];
    s16 x, y, z;

    r = 0;
    while ((r = actorTaskNext(r, meshColorTask)) != 0) {
        prev = (ColorTask *)r->prev;
        n = r;
        if (r->actor == a && r->n == h) {
            actorTaskEnd(r);
            r = prev;
        }
    }
    *(u32 *)&c = (u16)arg[4] | ((u16)arg[5] << 16);
    *(u32 *)&e = (u16)arg[6] | ((u16)arg[7] << 16);
    if (t > 0) {
        n = actorTaskStart(a, meshColorTask);
        n->actor = a;
        n->time = t;
        n->n = i;
        startColor(n, c, e, t);
        n->to = e;
        copyRGB(a->colors[i], c);
        if (a->late < 0) {
            if ((s16)(t + a->late) > 0) {
                s16 m = -a->late;

                x = n->dr * m;
                y = n->dg * m;
                z = n->db * m;
                n->r += x;
                n->g += y;
                n->b += z;
                c.r = n->r >> 4;
                c.g = (u16)n->g >> 4;
                c.b = (u16)n->b >> 4;
                c.cd = 0;
                copyRGB(a->colors[i], c);
                n->time -= m;
            } else {
                copyRGB(a->colors[i], e);
                actorTaskEnd(n);
            }
        }
    } else {
        copyRGB(a->colors[i], e);
    }
    if (arg[3] != 0) {
        actorSetMeshFlags(a, i, 2);
        actorSetMeshFlags(a, i, (arg[3] - 1) << 2);
    } else {
        actorClearMeshFlags(a, i, 2);
    }
    return 8;
}

/* Fade the character in or out: as actorColorTask, but at the end draw it as usual again. */
void softFadeTask(ColorTask *task) {
    CVECTOR c;
    ColorTask *q = task;
    Actor *a = task->actor;
    s32 x, y, z;
    s16 t = ((s32)task->time > (s32)gFrames) ? gFrames : (s32)task->time;

    stepColor(task, q, t);
    c.r = (u16)q->r >> 4;
    c.g = (u16)q->g >> 4;
    c.b = (u16)q->b >> 4;
    c.cd = 0;
    *(u32 *)&a->color = *(u32 *)&c;
    q->time -= gFrames;
    if (q->time <= 0) {
        *(u32 *)&a->color = *(u32 *)&q->to;
        actorClearFlags(a, ACTOR_TRANSLUCENT);
        actorSetBlend(a, 0);
        actorResetDraw(a);
        actorTaskEnd(task);
    }
}

/* Arg[1] frames, from color arg[2] to arg[4].
 * Original bug: if the command comes too late, the color at the end is never read. */
s32 kz_SoftFadeRGB(Actor *a) {
    CVECTOR c, e;
    ColorTask *n, *prev, *r;
    BattleChar *o;
    s32 v;
    s16 *arg;
    s16 t;

    r = 0;
    while ((r = actorTaskNext(r, softFadeTask)) != 0) {
        prev = (ColorTask *)r->prev;
        if (r->actor == a) {
            actorTaskEnd(r);
            r = prev;
        }
    }
    arg = a->args;
    t = arg[1];
    if (t + a->late > 0) {
        n = actorTaskStart(a, softFadeTask);
        n->actor = a;
        n->time = t;
        *(u32 *)&c = longArg(arg + 2);
        *(u32 *)&e = longArg(arg + 4);
        startColor(n, c, e, t);
        n->to = e;
        if (a->late < 0) {
            s16 x, y, z;
            s16 m = -a->late;

            x = n->dr * m;
            y = n->dg * m;
            z = n->db * m;
            n->r += x;
            n->g += y;
            n->b += z;
            c.r = (u16)n->r >> 4;
            c.g = (u16)n->g >> 4;
            c.b = (u16)n->b >> 4;
            c.cd = 0;
        }
        *(u32 *)&a->color = *(u32 *)&c;
        actorSetFlags(a, ACTOR_TRANSLUCENT);
        actorSetDraw(a, actorDrawFading);
        o = findBattleChar(a);
        if (!o) {
            errorPrint(NOT_FOUND, "kz_SoftFadeRGB()", gWhoNames[arg[2]]);
        }
        v = 0x3D40;
        if (!((o->flags >> 10) & 1)) {
            v = 0x3CC0;
        }
        a->whiteClut = v;
    } else {
        *(u32 *)&a->color = *(u32 *)&e;
        actorClearFlags(a, ACTOR_TRANSLUCENT);
        actorSetBlend(a, 0);
        actorResetDraw(a);
    }
    return 6;
}

/* End it at once. */
void softFadeStop(Actor *a) {
    ColorTask *t = 0;

    while ((t = actorTaskNext(t, softFadeTask)) != 0) {
        ColorTask *prev = (ColorTask *)t->prev;

        if (t->actor == a) {
            *(s32 *)&a->color = *(s32 *)&t->to;
            actorClearFlags(a, ACTOR_TRANSLUCENT);
            actorSetBlend(a, 0);
            actorResetDraw(a);
            actorTaskEnd(t);
            t = prev;
        }
    }
}

/* Put a light at a bone of the caster or the target. arg[2]: light, bone << 8. */
s32 kz_LightPosEL(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c;

    if (arg[1] == 0) {
        c = findCaster(a);
    } else {
        c = findTarget(a);
    }
    if (!c) {
        errorPrint(NOT_FOUND, "kz_LightPosEL()", gWhoNames[arg[1]]);
    }
    {
        u16 k = arg[2];
        u16 i;

        i = k & 0xFF;
        k >>= 8;
        actorGetPointPos(c->actor, k, &gLights[i].pos);
    }
    return 3;
}

/* Put light arg[1] at a place. */
s32 scriptLightPos(Actor *a) {
    s16 *arg = a->args;

    gLights[arg[1]].pos.vx = arg[2];
    gLights[arg[1]].pos.vy = arg[3];
    gLights[arg[1]].pos.vz = arg[4];
    return 5;
}

/* Change how strong a light is. A newer task for the same light ends this one. */
void Kz_procLight(LightTask *t) {
    s32 i;
    BattleChar *p;

    if (gLightTasks[t->light] == 1) {
        gLights[t->light].brightness += t->speed * gFrames;
        if (gLights[t->light].brightness < 0) {
            gLights[t->light].brightness = 0;
        }
        t->time -= gFrames;
        if (t->time <= 0) {
            actorTaskEnd(t);
            gLightTasks[t->light]--;
            if (gLightTasks[t->light] < 0) {
                errorPrint(NO_NEW_LIGHT);
            }
            i = 0;
            while ((p = lookupCaster(i)) != 0) {
                actorClearFlags(p->actor, 0x100);
                i++;
            }
            i = 0;
            while ((p = lookupTarget(i)) != 0) {
                actorClearFlags(p->actor, 0x100);
                i++;
            }
        }
    } else {
        ((void (*)())actorTaskEnd)(); /* t is still in the right register */
        gLightTasks[t->light]--;
        if (gLightTasks[t->light] < 0) {
            errorPrint(NO_NEW_LIGHT);
        }
    }
}

/* Start it: light arg[1], color arg[2], arg[4]: falloff, strength from arg[5] to arg[6] in arg[7] frames. */
s32 scriptLight(Actor *a) {
    s16 *arg = a->args;
    u16 k = arg[1];
    LightTask *t;
    s32 i;
    BattleChar *p;

    *(s32 *)&gLights[k].color = longArg(arg + 2);
    gLights[k].falloff = arg[4];
    gLights[k].brightness = arg[5];
    t = actorTaskStart(a, Kz_procLight);
    t->actor = a;
    t->light = k;
    t->time = arg[7];
    t->speed = (arg[6] - gLights[k].brightness) / t->time;
    i = 0;
    while ((p = lookupCaster(i))) {
        actorSetFlags(p->actor, 0x100);
        i++;
    }
    i = 0;
    while ((p = lookupTarget(i))) {
        actorSetFlags(p->actor, 0x100);
        i++;
    }
    gLightTasks[k]++;
    return 8;
}

/* Keep the background color of the light, which only the GTE knows. */
s32 scriptKeepBackColor(void) {
    CVECTOR *p = &gBackColorKept;

    if (p->cd == 0) {
        gte_ReadBackColor(p);
        p->cd = 1;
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
    s32 d;
    ColorTask *t;
    u16 v;

    t = task; /* FAKE: only steers register allocation */
    v = FRAMES.n;
    task->time -= v;
    d = (s16)FRAMES.n;
    if (task->time <= 0) {
        SetBackColor(task->to.r, task->to.g, task->to.b);
        actorTaskEnd(task);
        return;
    }
    t = task;
    t->r += t->dr * d;
    t->g += t->dg * d;
    t->b += t->db * d;
    SetBackColor(t->r >> 4, t->g >> 4, t->b >> 4);
}

/* Start it: arg[1] frames, from color arg[2] to arg[4]. */
s32 scriptBackColor(Actor *a) {
    CVECTOR c, e;
    ColorTask *n, *prev, *r;
    s16 *arg;
    s32 h;
    s16 t;

    r = 0;
    while ((r = actorTaskNext(r, backColorTask)) != 0) {
        prev = (ColorTask *)r->prev;
        if (r->actor == a) {
            actorTaskEnd(r);
            r = prev;
        }
    }
    arg = a->args;
    *(u32 *)&e = longArg(arg + 4);
    h = arg[1];
    t = arg[1];
    if (h > 0) {
        n = actorTaskStart(a, backColorTask);
        n->actor = a;
        n->time = t;
        *(u32 *)&c = longArg(arg + 2);
        startColor(n, c, e, n->time);
        n->to = e;
    } else {
        SetBackColor(e.r, e.g, e.b);
    }
    return 6;
}

/* Animations leave bone arg[1] alone from now on. */
s32 kz_DisElemMotion(Actor *a) {
    s32 i = a->args[1];

    if (i >= a->nbones) {
        errorPrint(NO_BONE, "kz_DisElemMotion()");
    }
    a->bones[i].info->flags.b.own = 1;
    return 2;
}

/* Animations move it again. */
s32 kz_EnaElemMotion(Actor *a) {
    s32 i = a->args[1];

    if (i >= a->nbones) {
        errorPrint(NO_BONE, "kz_EnaElemMotion()");
    }
    a->bones[i].info->flags.b.own = 0;
    return 2;
}

/* Change the size of the character. */
void scaleTask(ScaleTask *t) {
    s32 n = t->time;
    s32 dt = gFrames;
    Actor *a = t->actor;

    if (dt < n) {
        n = dt;
    }
    a->scale.vx += t->speed[0] * n;
    a->scale.vy += t->speed[1] * n;
    a->scale.vz += t->speed[2] * n;
    t->time -= dt;
    if (t->time <= 0) {
        a->scale = t->to;
        actorTaskEnd(t);
    }
}

/* Start it: to arg[1], arg[2], arg[3] in arg[4] frames. */
s32 scriptScale(Actor *a) {
    s16 *arg = a->args;
    s32 n = arg[4];
    u16 x = arg[1];
    u16 y = arg[2];
    u16 z = arg[3];

    if (n > 0) {
        ScaleTask *t = actorTaskStart(a, scaleTask);
        s32 h;

        t->actor = a;
        t->time = n;
        t->speed[0] = ((s16)x - a->scale.vx) / n;
        t->speed[1] = ((s16)y - a->scale.vy) / n;
        t->speed[2] = ((s16)z - a->scale.vz) / n;
        t->to.vx = x;
        t->to.vy = y;
        t->to.vz = z;
        h = a->late;
        if (h < 0) {
            n += h;
            if (n > 0) {
                n = -h;
                a->scale.vx += t->speed[0] * n;
                a->scale.vy += t->speed[1] * n;
                a->scale.vz += t->speed[2] * n;
                t->time -= n;
            } else {
                a->scale.vx = x;
                a->scale.vy = y;
                a->scale.vz = z;
                actorTaskEnd(t);
            }
        }
    } else {
        a->scale.vx = x;
        a->scale.vy = y;
        a->scale.vz = z;
    }
    return 5;
}

/* Change the size of one bone. */
void boneScaleTask(ScaleTask *t) {
    s32 n = t->time;
    s32 d = gFrames;
    Actor *a = t->actor;
    s32 k = t->bone;

    if (d < n) {
        n = d;
    }
    a->bones[k].scale.vx += t->speed[0] * n;
    a->bones[k].scale.vy += t->speed[1] * n;
    a->bones[k].scale.vz += t->speed[2] * n;
    if ((t->time -= d) <= 0) {
        a->bones[k].scale = t->to;
        actorTaskEnd(t);
    }
}

/* Start it: bone arg[1], to arg[2], arg[3], arg[4] in arg[5] frames. */
s32 scriptBoneScale(Actor *a) {
    s16 *arg = a->args;
    s32 n = arg[5];
    s32 k = arg[1];
    u16 x = arg[2];
    u16 y = arg[3];
    u16 z = arg[4];

    if (n > 0) {
        ScaleTask *t = actorTaskStart(a, boneScaleTask);
        s32 h;

        t->actor = a;
        t->time = n;
        t->speed[0] = ((s16)x - a->bones[k].scale.vx) / n;
        t->speed[1] = ((s16)y - a->bones[k].scale.vy) / n;
        t->speed[2] = ((s16)z - a->bones[k].scale.vz) / n;
        t->bone = k;
        t->to.vx = x;
        t->to.vy = y;
        t->to.vz = z;
        h = a->late;
        if (h < 0) {
            n += h;
            if (n > 0) {
                n = -h;
                a->bones[k].scale.vx += t->speed[0] * n;
                a->bones[k].scale.vy += t->speed[1] * n;
                a->bones[k].scale.vz += t->speed[2] * n;
                t->time -= n;
            } else {
                a->bones[k].scale.vx = x;
                a->bones[k].scale.vy = y;
                a->bones[k].scale.vz = z;
                actorTaskEnd(t);
            }
        }
    } else {
        a->bones[k].scale.vx = x;
        a->bones[k].scale.vy = y;
        a->bones[k].scale.vz = z;
    }
    return 6;
}

/* Bone arg[1] gets its normal size. */
s32 scriptBoneScaleReset(Actor *a) {
    Bone *b = &a->bones[a->args[1]];

    b->scale.vx = b->scale.vy = b->scale.vz = 0x1000;
    return 2;
}

/* Play a sound where the character is on the screen: more to the left or right, quieter when it
 * is far away. arg[1], arg[2]: name. */
s32 scriptSoundAt(Actor *a) {
    SVECTOR v;
    SVECTOR *pv;
    MATRIX *m;
    s32 sx;
    s32 p;
    s32 fl;
    s32 name;
    s32 z;
    s32 x;
    s32 y;
    Resource *r;
    s16 *arg = a->args;

    name = arg[1] | (arg[2] << 16);
    actorGetPoint(a, 0x10, (s32 *)&pv, &m);
    ApplyMatrixSV(m, pv, &v);
    v.vx += m->t[0];
    v.vy += m->t[1];
    v.vz += m->t[2];
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    z = RotTransPers(&v, &sx, &p, &fl);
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
    r = 0;
    while ((r = resourceFindNext(r, 0x16, 0)) != 0) {
        if (r->name == name) {
            soundPlayData(resourceData(r), 0, x, y);
        }
    }
    return 4;
}

/* Does nothing. */
s32 scriptNop34(void) {
    return 3;
}

/* Play a sound in the middle, with volume arg[3]. */
s32 scriptSound(Actor *a) {
    s16 *arg = a->args;
    Resource *r = 0;
    s32 name = arg[1] | (arg[2] << 16);

    while ((r = resourceFindNext(r, 0x16, 0)) != 0) {
        if (r->name == name) {
            soundPlayData(resourceData(r), 0, 0x80, (u16)arg[3] & 0x7F);
        }
    }
    return 4;
}

/* Take over caster arg[1], ... */
s32 scriptTakeCaster(Actor *a) {
    BattleChar *c = lookupCaster(a->args[1]);

    if (c == 0) {
        errorPrint(NO_CASTER);
    }
    c->actor->takenBy = a;
    return 2;
}

/* ... target arg[1], ... */
s32 scriptTakeTarget(Actor *a) {
    BattleChar *c = lookupTarget(a->args[1]);

    if (c == 0) {
        errorPrint(NO_TARGET);
    }
    c->actor->takenBy = a;
    return 2;
}

/* ... all targets. */
s32 scriptTakeTargets(Actor *a) {
    s32 i = 0;
    BattleChar *c;

    while (1) {
        c = lookupTarget(i);
        i++;
        if (c == 0) {
            break;
        }
        c->actor->takenBy = a;
    }
    return 1;
}

/* Wait until another one takes this one over. */
s32 scriptWaitTaken(Actor *a) {
    if (a->takenBy == 0) {
        return 0;
    }
    a->takenBy = 0;
    return 1;
}

/* Copy variable arg[2] of a caster to variable arg[3], ... */
s32 scriptGetCasterVar(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = lookupCaster(arg[1]);
    s32 d, s;

    if (c == 0) {
        errorPrint(NO_CASTER2);
    }
    d = arg[3];
    s = arg[2];
    a->vars[d] = c->actor->vars[s];
    return 4;
}

/* ... of a target, ... */
s32 scriptGetTargetVar(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = lookupTarget(arg[1]);
    s32 d, s;

    if (c == 0) {
        errorPrint(NO_TARGET2);
    }
    d = arg[3];
    s = arg[2];
    a->vars[d] = c->actor->vars[s];
    return 4;
}

/* ... and variable arg[3] to variable arg[2] of a caster, ... */
s32 scriptSetCasterVar(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = lookupCaster(arg[1]);
    s32 d, s;

    if (c == 0) {
        errorPrint(NO_CASTER2);
    }
    d = arg[2];
    s = arg[3];
    c->actor->vars[d] = a->vars[s];
    return 4;
}

/* ... of a target. */
s32 scriptSetTargetVar(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = lookupTarget(arg[1]);
    s32 d, s;

    if (c == 0) {
        errorPrint(NO_TARGET2);
    }
    d = arg[2];
    s = arg[3];
    c->actor->vars[d] = a->vars[s];
    return 4;
}

/* Target arg[1] reacts to the hit. */
s32 kz_CallDamTarget(Actor *a) {
    BattleChar *caster;
    BattleChar *c;

    if (!gHitIsWorkedOut) {
        gHitIsWorkedOut = 1;
        hitTargetsNext();
    }
    caster = findCaster(a);
    if (!caster) {
        errorPrint(NOT_FOUND, "kz_CallDamTarget()", gWhoNames[0]);
    }
    c = lookupTarget(a->args[1]);
    if (!c) {
        errorPrint(NOT_FOUND, "kz_CallDamTarget()", gWhoNames[1]);
    }
    if (a != c->actor) {
        scriptStart(c->actor, caster->motion, 7);
    }
    return 2;
}

/* All targets do. */
s32 kz_CallDamTargetAll(Actor *a) {
    BattleChar *caster;
    s32 i;
    BattleChar *c;

    if (!gHitIsWorkedOut) {
        gHitIsWorkedOut = 1;
        hitTargetsNext();
    }
    caster = findCaster(a);
    if (!caster) {
        errorPrint(NOT_FOUND, "kz_CallDamTargetAll()", gWhoNames[0]);
    }
    for (i = 0; (c = lookupTarget(i)) != 0; i++) {
        if (a != c->actor) {
            scriptStart(c->actor, caster->motion, 7);
        }
    }
    return 1;
}

/* Let a controller rumble. */
void rumbleTask(RumbleTask *t) {
    s16 d;
    s32 m;

    controllerRumble(&gControllers[t->pad], 0, t->force);
    d = t->time;
    if (t->time > gFrames) {
        d = gFrames;
    }
    m = t->speed * d;
    t->force += m;
    t->time -= gFrames;
    if (t->time <= 0) {
        actorTaskEnd(t);
    }
}

/* Start it: controller arg[1], force arg[2], arg[3] frames.
 * The force grows to twice arg[2] and then stops; perhaps it was meant to fade away. */
s32 scriptRumble(Actor *a) {
    s16 *arg = a->args;
    RumbleTask *t = actorTaskStart(a, rumbleTask);
    s16 d;

    t->actor = a;
    t->pad = arg[1];
    t->force = arg[2];
    d = arg[3];
    t->time = d;
    t->speed = t->force / d;
    return 4;
}

/* Hold another character: keep one of its bones at a bone of this one. */
void linkTask(LinkTask *t) {
    VECTOR b;
    VECTOR a;

    actorGetPointPos(t->other, t->otherBone, &a);
    t->dx = a.vx - (t->other->pos.vx >> 12);
    t->dy = a.vy - (t->other->pos.vy >> 12);
    t->dz = a.vz - (t->other->pos.vz >> 12);
    actorGetPointPos(t->actor, t->bone, &b);
    t->other->pos.vx = (b.vx - t->dx) << 12;
    t->other->pos.vy = (b.vy - t->dy) << 12;
    t->other->pos.vz = (b.vz - t->dz) << 12;
    if (t->time != 0) {
        t->time -= gFrames;
        if (t->time <= 0) {
            actorTaskEnd(t);
        }
    }
}

/* Arg[1], arg[2]: which character; [3]: bone of this one; [4]: of the other; [5] to [7]:
 * not used later; [8]: frames, 0: no end. */
s32 kz_LinkEid(Actor *a) {
    VECTOR v;
    s32 unused[4];
    s16 *arg = a->args;
    LinkTask *t, *next;
    BattleChar *c;
    Actor *other;

    t = 0;
    while ((t = actorTaskNext(t, linkTask)) != 0) {
        if (t->actor == a) {
            next = (LinkTask *)t->prev;
            actorTaskEnd(t);
        } else {
            next = (LinkTask *)t->next;
        }
        t = next;
    }
    getCasterOrTarget(c, arg);
    if (c == 0) {
        errorPrint(NOT_FOUND, "kz_LinkEid()", gWhoNames[arg[1]]);
    }
    other = c->actor;
    actorGetPointPos(other, arg[4], &v);
    t = actorTaskStart(a, linkTask);
    t->actor = a;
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
s32 scriptSwapPicture1(Actor *a) {
    s16 *arg = a->args;

    gPictureFrom1.x = arg[1];
    gPictureFrom1.y = arg[2];
    gPictureFrom1.w = arg[3];
    gPictureFrom1.h = arg[4];
    return 5;
}

/* ... second ... */
s32 scriptSwapPicture2(Actor *a) {
    s16 *arg = a->args;

    gPictureFrom2.x = arg[1];
    gPictureFrom2.y = arg[2];
    gPictureFrom2.w = arg[3];
    gPictureFrom2.h = arg[4];
    return 5;
}

/* ... and where the result goes: arg[3] is the place in the texture of a character,
 * a byte each for x and y. */
s32 kz_TimRectTo(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c;
    s16 r[2];

    getCasterOrTarget(c, arg);
    if (!c) {
        errorPrint(NOT_FOUND, "kz_TimRectTo()", gWhoNames[arg[1]]);
    }
    actorGetTexturePos(c->actor, &r[0], &r[1]);
    gPictureTo.vx = ((u8 *)arg)[6] + r[0];
    gPictureTo.vy = ((u8 *)arg)[7] + r[1];
    return 4;
}
