#include "battle.h"

/* Shadows, and the commands for characters in battle scripts. func_8009B1A0 runs a script: it
 * finds the command in the table D_800A0F0C. a->args[0] is the code, arguments follow. A command
 * returns how many halfwords to go on, or 0: that is all for this frame. Names in the comments are
 * those in the error messages. Places and angles are in three script variables, in the order
 * x, z, y. */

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
typedef struct { ACTOR_TASK; s16 time, n, r, g, b, h1A, dr, dg, db, h22; CVECTOR to; } ColorTask; /* << 4 */
typedef struct { ACTOR_TASK; s16 light, time; s32 speed; } LightTask;
typedef struct { ACTOR_TASK; s32 time; s16 speed[3], bone; SVECTOR to; } ScaleTask;
typedef struct { ACTOR_TASK; s16 pad, force, time, speed; } RumbleTask;
typedef struct { ACTOR_TASK; Actor *other; s16 bone, otherBone, time, h1A, h1C, h1E, dx, dy, dz; } LinkTask;

typedef struct { u32 dead : 1; } Dead; /* of BattleChar.w14 */
typedef struct { POLY_G3 g; DR_TPAGE mode; } ShadowG3;
typedef struct { POLY_G4 g; DR_TPAGE mode; } ShadowG4;
extern struct { s16 n; } FRAMES asm("D_1F800010"); /* FAKE: as a struct the loads stay in another order */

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

#define getCasterOrTarget(c, arg) { if (arg[1] == 0) c = func_8003099C(arg[2]); else c = func_800309D0(arg[2]); }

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

void func_800AC0F8(MoveTask *t);
void func_800AC944(OvalTask *n);
void func_800AD880(HopTask *task);
void func_800AE31C(RotTask *t);

/* Where the shadow of b falls on the ground, with the light at a; not farther than 0xC00. */
void func_800AA9DC(SVECTOR *a, SVECTOR *b, SVECTOR *o) {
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
void func_800AAB98(Actor *ob, u32 *ot, SVECTOR *middle, SVECTOR *q) {
    SVECTOR a, b;
    s32 w[16];
    s32 flg, z0, z1, z2;
    ShadowG3 *p = (ShadowG3 *)D_1F800014;
    s32 sh = D_800A1204;
    s32 lim = (1 << (0xE - sh)) - 1;
    s32 i, j, t, c, z, s, m;
    u32 *o;

    if ((u8 *)(p + 4) < D_1F80000C) {
        /* fainter when it jumps */
        i = (ob->pos.vy >> 12) + ob->bones->pos.vy;
        if (i < 0) {
            c = D_800A32F0 - -i * D_800A32F0 / 1024;
            if (c < 8) {
                c = 8;
            }
        } else {
            c = D_800A32F0;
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
        D_1F800014 = (u8 *)p;
    }
}

/* The same for a big shadow: each triangle is cut into a small one and three quads. */
void func_800AB030(Actor *ob, u32 *ot, SVECTOR *middle, SVECTOR *q) {
    s32 col[4];
    SVECTOR pt[7];
    SVECTOR a, b, da, db;
    s32 w[16];
    s32 flg, sxy, flg2, z;
    ShadowG3 *p = (ShadowG3 *)D_1F800014;
    s32 sh = D_800A1204;
    s32 lim = (1 << (0xE - sh)) - 1;
    s32 i, j, t, c, s, r, k, n;
    DR_TPAGE *d;
    ShadowG4 *g;

    if ((u8 *)p + 0x2A0 < D_1F80000C) {
        i = (ob->pos.vy >> 12) + ob->bones->pos.vy;
        if (i < 0) {
            c = D_800A32F0 - -i * D_800A32F0 / 1024;
            if (c < 8) {
                c = 8;
            }
        } else {
            c = D_800A32F0;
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
                __asm__(""); /* FAKE: scheduling barrier */
                *(s32 *)&g->g.x0 = sxy;
                __asm__(""); /* FAKE: scheduling barrier */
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
            __asm__(""); /* FAKE: scheduling barrier */
            gte_AddPrim(&ot[z], p, 0x0600);
            d = &p->mode;
            d->tag.len = 1;
            d->code[0] = 0xE1000240;
            addPrim(&ot[z], d);
            p++;
        }
        D_1F800014 = (u8 *)p;
    }
}

/* Draw the shadow of a character: the corners of its box and the point where the shadow of its
 * middle ends, with curves between them. */
void func_800AB82C(Actor *o, u32 *ot) {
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
    func_800AA9DC(&D_800A32E8, &s, &v[0]);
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
    CompMatrix(D_800A1274, &m0, &m0);
    SetRotMatrix(&m0);
    SetTransMatrix(&m0);
    max = 0;
    n = D_800D869C[f + 7];
    for (i = 0; i < n; i++) {
        d[0] = v[D_800D869C[f + i]];
        d[0].vx -= c.vx;
        d[0].vz -= c.vz;
        r = SquareRoot0(d[0].vx * d[0].vx + d[0].vz * d[0].vz);
        if (max < r) {
            max = r;
        }
    }
    n = D_800D869C[f + 7];
    for (i = 0; i < n; i++) {
        k = f + i;
        d[0] = v[D_800D869C[k]];
        d[1] = v[D_800D869C[k + 1]];
        d[2] = v[D_800D869C[k + 2]];
        if (max < 0x400) {
            func_800AAB98(o, ot, &c, d);
        } else {
            func_800AB030(o, ot, &c, d);
        }
    }
}

/* Wait for one frame. */
s32 func_800ABCEC(Actor *a) {
    a->args++;
    return 0;
}

/* Draw the character in another way, and set flags for it. */
s32 func_800ABD04(Actor *a) {
    s16 *arg = a->args;

    func_80096178(a, D_8009DC00);
    func_80096190(a, arg[1]);
    return 2;
}

s32 func_800ABD4C(Actor *a) {
    func_80096180(a);
    func_800961A4(a, ACTOR_MIRROR_X | ACTOR_MIRROR_Y | ACTOR_MIRROR_Z);
    return 1;
}

/* For debugging: command `by` has stopped a movement. Prints nothing in the finished game. */
void func_800ABD80(char *what, char *by) {
}

INCLUDE_RODATA("asm/ov_battle/nonmatchings/battle_800AA9DC", D_800A3308);

void func_800ABD88(Actor *a, char *by) {
    ActorTask *t = 0;

    while ((t = func_8009CB34(t, func_800AC0F8)) != 0) {
        ActorTask *prev = t->prev;

        if (t->actor == a) {
            func_800ABD80("Move", by);
            func_8009CA60(t);
            t = prev;
        }
    }
}

/* Unlike the others, this one only says it: the hop goes on. */
void func_800ABE24(Actor *a, char *by) {
    ActorTask *t = 0;

    while ((t = func_8009CB34(t, func_800AD880)) != 0) {
        if (t->actor == a) {
            func_800ABD80("Hop", by);
        }
    }
}

void func_800ABEB0(Actor *a, char *by) {
    ActorTask *t = 0;

    while ((t = func_8009CB34(t, func_800AC944)) != 0) {
        ActorTask *prev = t->prev;

        if (t->actor == a) {
            func_800ABD80("OvalMove", by);
            func_8009CA60(t);
            t = prev;
        }
    }
}

void func_800ABF4C(Actor *a, char *by) {
    ActorTask *t = 0;

    while ((t = func_8009CB34(t, func_800AE31C)) != 0) {
        ActorTask *prev = t->prev;

        if (t->actor == a) {
            func_800ABD80("Rotation", by);
            func_8009CA60(t);
            t = prev;
        }
    }
}

/* Move to a place in so many frames. */
MoveTask *func_800ABFE8(Actor *a, VECTOR *to, s32 time) {
    MoveTask *t = func_8009C9F4(a, func_800AC0F8);

    t->actor = a;
    t->time = time;
    a->speed.vx = (to->vx - a->pos.vx) / time;
    a->speed.vz = (to->vz - a->pos.vz) / time;
    a->speed.vy = (to->vy - a->pos.vy) / time;
    return t;
}

void func_800AC0F8(MoveTask *t) {
    s32 n = t->time;
    s32 d = D_1F800010;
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
        func_8009CA60(t);
    }
}

/* Start a movement whose speed is set. If the command comes late, catch up at once. */
void func_800AC1D8(Actor *a, s32 time, SVECTOR *to) {
    s32 n = time + a->late;

    a->moveTime = time;
    if (n > 0) {
        MoveTask *t = func_8009C9F4(a, func_800AC0F8);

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

/* MoveT: walk up to target arg[1] in arg[2] frames. */
s32 func_800AC2F4(Actor *a) {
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

    func_800ABD88(a, name);
    func_800ABE24(a, name);
    func_800ABEB0(a, name);
    c = func_800309D0(id);
    if (!c) {
        func_80029D9C();
    }
    other = c->actor;
    func_8009AC54(a, other, &v, &dist, 0xF);
    t.v[0] = (a->pos.vx + v.vx * dist) >> 12;
    t.v[1] = (a->pos.vy + v.vy * dist) >> 12;
    t.v[2] = (a->pos.vz + v.vz * dist) >> 12;
    k = dist / n;
    a->speed.vx = v.vx * k;
    a->speed.vy = v.vy * k;
    dist = k;
    a->speed.vz = v.vz * k;
    func_800AC1D8(a, n, (SVECTOR *)&t);
    return 3;
}

/* MoveS: walk up to target arg[1] with speed arg[2]. */
s32 func_800AC484(Actor *a) {
    char *name = "MoveS";
    s16 *arg = a->args;
    s32 id = arg[1];
    s32 n = arg[2];
    BattleChar *c;
    Actor *other;
    Short3 t;
    VECTOR v;
    s32 dist;

    func_800ABD88(a, name);
    func_800ABE24(a, name);
    func_800ABEB0(a, name);
    c = func_800309D0(id);
    if (!c) {
        func_80029D9C();
    }
    other = c->actor;
    func_8009AC54(a, other, &v, &dist, 0xF);
    t.v[0] = (a->pos.vx + v.vx * dist) >> 12;
    t.v[1] = (a->pos.vy + v.vy * dist) >> 12;
    t.v[2] = (a->pos.vz + v.vz * dist) >> 12;
    a->speed.vx = v.vx * n;
    a->speed.vy = v.vy * n;
    a->speed.vz = v.vz * n;
    func_800AC1D8(a, dist / n, (SVECTOR *)&t);
    return 3;
}

/* PosMoveT: go to the place in variables arg[1] and up, in arg[2] frames. */
s32 func_800AC60C(Actor *a) {
    Short3 v;
    s16 *arg = a->args;
    s16 *p = func_8009AAE0(a, arg[1]);
    s16 n = arg[2];

    func_800ABD88(a, "PosMoveT");
    func_800ABE24(a, "PosMoveT");
    func_800ABEB0(a, "PosMoveT");
    v.v[0] = p[0];
    v.v[2] = p[1];
    v.v[1] = p[2];
    a->speed.vx = ((v.v[0] << 12) - a->pos.vx) / n;
    a->speed.vy = ((v.v[1] << 12) - a->pos.vy) / n;
    a->speed.vz = ((v.v[2] << 12) - a->pos.vz) / n;
    func_800AC1D8(a, n, (SVECTOR *)&v);
    return 3;
}

/* VecMoveT: go in the direction in variables arg[1] and up, for arg[2] frames, with speed arg[3]. */
s32 func_800AC788(Actor *a) {
    char *name = "VecMoveT";
    s16 *arg = a->args;
    s16 *v;
    s16 m, n;
    Short3 t;

    func_800ABD88(a, name);
    func_800ABE24(a, name);
    func_800ABEB0(a, name);
    v = func_8009AAE0(a, arg[1]);
    m = arg[3];
    a->speed.vx = v[0] * m;
    a->speed.vy = v[2] * m;
    a->speed.vz = v[1] * m;
    n = arg[2];
    t.v[0] = (a->pos.vx + a->speed.vx * n) >> 12;
    t.v[1] = (a->pos.vy + a->speed.vy * n) >> 12;
    t.v[2] = (a->pos.vz + a->speed.vz * n) >> 12;
    func_800AC1D8(a, n, (SVECTOR *)&t);
    return 4;
}

/* Does nothing. */
s32 func_800AC8A4(void) {
    return 5;
}

/* Get the direction it moves in. */
s32 func_800AC8AC(Actor *a) {
    VECTOR v;
    s16 *d = func_8009AAE0(a, a->args[1]);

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
s32 func_800AC93C(void) {
    return 2;
}

/* Move on an oval and look ahead. */
void func_800AC944(OvalTask *n) {
    VECTOR v, w;
    Actor *a = n->actor;
    s16 t;
    s32 d;

    t = n->time;
    if (n->time > D_1F800010) {
        t = D_1F800010;
    }
    d = n->speed * t;
    n->angle += d;
    func_8009AF54(n->rx, n->rz, n->turn, (s16)n->angle, &v);
    w.vx = v.vz + n->center.vx;
    w.vy = v.vy;
    w.vz = v.vx + n->center.vz;
    v.vx = (w.vx - a->pos.vx) >> 8;
    v.vy = 0;
    v.vz = (w.vz - a->pos.vz) >> 8;
    VectorNormal(&v, &v);
    a->speed = v;
    a->rot.vy = -func_80027684(v.vx, -v.vz);
    a->pos = w;
    *n->out = n->angle;
    n->time -= D_1F800010;
    if (n->time <= 0) {
        func_8009CA60(n);
        a->speed.vz = 0;
        a->speed.vy = 0;
        a->speed.vx = 0;
    }
}

/* OvalMoveS: go to a character on an oval. arg[1], arg[2]: which one; [3]: which side of it;
 * [4]: how wide the oval is; [5]: speed; [6]: variable for the angle; [7]: variable with the
 * angle at the end. */
s32 func_800ACADC(Actor *a) {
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

    func_800ABD88(a, "OvalMoveS");
    func_800ABE24(a, "OvalMoveS");
    func_800ABEB0(a, "OvalMoveS");
    func_800ABF4C(a, "OvalMoveS");
    getCasterOrTarget(o, arg);
    if (o == 0) {
        func_80029DD8(NOT_FOUND, "kz_OvalMoveS()", D_800A0F00[arg[1]]);
    }
    other = o->actor;
    switch (arg[3]) {
    case 5:
        func_8009AD74(a, other, &v, 0xF);
        break;
    case 6:
        func_80031AC0(&m.m, 4, 0);
        v.vx = m.m.t[0] << 12;
        v.vy = m.m.t[1] << 12;
        v.vz = m.m.t[2] << 12;
        break;
    default:
        func_8009AE10(other, arg[3], &v);
        break;
    }
    v.vy = 0;
    func_8009AB28(&a->pos, &v, &d, (s32 *)&len);
    ang = -func_80027684(d.vx, -d.vz);
    r = len * arg[4] >> 12;
    c.vx = a->pos.vx + d.vx * (len >> 1);
    c.vy = a->pos.vy;
    c.vz = a->pos.vz + d.vz * (len >> 1);
    s = *func_8009AAE0(a, arg[7]) / abs(arg[5]);
    t = func_8009C9F4(a, func_800AC944);
    t->actor = a;
    t->time = a->late + s;
    t->turn = ang;
    t->rz = (s32)r / 2;
    t->rx = len >> 1;
    t->speed = arg[5];
    t->angle = arg[5] * abs(a->late);
    t->out = (u16 *)func_8009AAE0(a, arg[6]);
    t->center = c;
    a->moveTime = s;
    return 8;
}

/* GetStandPos: the place in the battle where it belongs. */
s32 func_800ACDB0(Actor *a) {
    s16 *d = func_8009AAE0(a, a->args[1]);
    BattleChar *c = func_800B54D0(a);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_GetStandPos()", D_800A0F00[2]);
    }
    d[0] = c->pos.vx;
    d[1] = c->pos.vz;
    d[2] = c->pos.vy;
    return 2;
}

/* GetPos: a place at another character; sides as in OvalMoveS. */
s32 func_800ACE44(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c;
    Actor *other;
    s16 *r;
    VECTOR v;
    MATRIX m;

    getCasterOrTarget(c, arg);
    if (!c) {
        func_80029DD8(NOT_FOUND, "kz_GetPos()", D_800A0F00[arg[1]]);
    }
    other = c->actor;
    r = func_8009AAE0(a, arg[4]);
    switch (arg[3]) {
    case 5:
        func_8009AD74(a, other, &v, 0xF);
        break;
    case 6:
        func_80031AC0(&m, 4, 0);
        v.vx = m.t[0] << 12;
        v.vy = m.t[1] << 12;
        v.vz = m.t[2] << 12;
        break;
    default:
        func_8009AE10(other, arg[3], &v);
        break;
    }
    r[0] = v.vx >> 12;
    r[1] = v.vz >> 12;
    r[2] = v.vy >> 12;
    return 5;
}

/* Set the position. */
s32 func_800ACFB0(Actor *a) {
    s16 *r = func_8009AAE0(a, a->args[1]);

    a->pos.vx = r[0] << 12;
    a->pos.vz = r[1] << 12;
    a->pos.vy = r[2] << 12;
    return 2;
}

/* GetApproachPos: the place next to another character. */
s32 func_800AD018(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c;
    Actor *other;
    s16 *r;
    VECTOR v;
    s32 dist;

    getCasterOrTarget(c, arg);
    if (!c) {
        func_80029DD8(NOT_FOUND, "kz_GetApproachPos()", D_800A0F00[arg[1]]);
    }
    other = c->actor;
    r = func_8009AAE0(a, arg[3]);
    func_8009AC54(a, other, &v, &dist, 0xF);
    r[0] = (a->pos.vx + v.vx * dist) >> 12;
    r[1] = (a->pos.vz + v.vz * dist) >> 12;
    r[2] = (a->pos.vy + v.vy * dist) >> 12;
    return 4;
}

/* GetApproachPos2: the same, for bone arg[4] of this one. */
s32 func_800AD150(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c;
    Actor *other;
    s16 *r;
    VECTOR v;
    s32 dist;

    getCasterOrTarget(c, arg);
    if (!c) {
        func_80029DD8(NOT_FOUND, "kz_GetApproachPos2()", D_800A0F00[arg[1]]);
    }
    other = c->actor;
    r = func_8009AAE0(a, arg[3]);
    func_8009AC54(a, other, &v, &dist, arg[4]);
    r[0] = (a->pos.vx + v.vx * dist) >> 12;
    r[1] = (a->pos.vz + v.vz * dist) >> 12;
    r[2] = (a->pos.vy + v.vy * dist) >> 12;
    return 5;
}

/* GetELPos: the place of bone arg[3] of a character. */
s32 func_800AD288(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c;
    s16 *r;
    VECTOR v;

    getCasterOrTarget(c, arg);
    if (!c) {
        func_80029DD8(NOT_FOUND, "kz_GetELPos()", D_800A0F00[arg[1]]);
    }
    r = func_8009AAE0(a, arg[4]);
    func_8009789C(c->actor, arg[3], &v);
    r[0] = v.vx;
    r[1] = v.vz;
    r[2] = v.vy;
    return 5;
}

/* GetRaitoPos (ratio): a point on the way to another character, arg[5] / 4096 of the distance. */
s32 func_800AD36C(Actor *a) {
    VECTOR from, to, dir;
    MATRIX m;
    s32 d;
    s16 *arg = a->args;
    s16 *r;
    BattleChar *c;
    Actor *other;

    getCasterOrTarget(c, arg);
    if (!c) {
        func_80029DD8(NOT_FOUND, "kz_GetRaitoPos()", D_800A0F00[arg[1]]);
    }
    other = c->actor;
    r = func_8009AAE0(a, arg[4]);
    switch (arg[3]) {
    case 5:
        func_8009AD74(a, other, &to, 0xF);
        break;
    case 6:
        func_80031AC0(&m, 4, 0);
        to.vx = m.t[0] << 12;
        to.vy = m.t[1] << 12;
        to.vz = m.t[2] << 12;
        break;
    default:
        func_8009AE10(other, arg[3], &to);
        break;
    }
    from = a->pos;
    func_8009AB28(&from, &to, &dir, &d);
    d = d * arg[5] / 4096;
    r[0] = (from.vx + dir.vx * d) >> 12;
    r[1] = (from.vz + dir.vz * d) >> 12;
    r[2] = (from.vy + dir.vy * d) >> 12;
    return 6;
}

/* GetLenPos: arg[4] units in front of a character, for the angle in variable arg[3].
 * Original bug: the error text is chosen by arg[2], not arg[1]. */
s32 func_800AD564(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c;
    Actor *other;
    s16 *angle;
    s16 *r;
    s32 len;
    VECTOR v;

    getCasterOrTarget(c, arg);
    if (!c) {
        func_80029DD8(NOT_FOUND, "kz_GetLenPos()", D_800A0F00[arg[2]]);
    }
    other = c->actor;
    angle = func_8009AAE0(a, arg[3]);
    r = func_8009AAE0(a, arg[5]);
    len = arg[4];
    v = other->pos;
    r[0] = (v.vx + -func_80025044(angle[0]) * len) >> 12;
    r[1] = (v.vz + -func_80025114(angle[0]) * len) >> 12;
    r[2] = v.vy >> 12;
    return 6;
}

/* GetKabuShockPos: one unit from bone arg[3] of a character, 60 degrees up from this one. */
s32 func_800AD6A8(Actor *a) {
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
        c = func_8003099C(arg[2]);
        break;
    case 1:
        c = func_800309D0(arg[2]);
        break;
    case 2:
        c = func_80030934(arg[2]);
        break;
    }
    if (!c) {
        func_80029DD8(NOT_FOUND, "kz_GetKabuShockPos()", D_800A0F00[kind]);
    }
    func_8009789C(c->actor, arg[3], &v);
    v.vx <<= 12;
    v.vy <<= 12;
    v.vz <<= 12;
    func_8009AB28(&v, &a->pos, &d, &dist);
    rot.vy = func_80027684(-d.vx, -d.vz);
    rot.vx = 0x2AA;
    rot.vz = 0;
    RotMatrixZYX(&rot, &m);
    d.vx = 0;
    d.vy = 0;
    d.vz = -0x1000;
    ApplyMatrixLV(&m, &d, &d);
    r = func_8009AAE0(a, arg[4]);
    r[0] = d.vx + (v.vx >> 12);
    r[1] = d.vz + (v.vz >> 12);
    r[2] = d.vy + (v.vy >> 12);
    return 5;
}

/* Hop: move with gravity. */
void func_800AD880(HopTask *task) {
    s16 n = task->time;
    Actor *a = task->actor;
    HopTask *t = task;
    s32 i;

    if (D_1F800010 < n) {
        n = D_1F800010;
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
    if ((t->time -= D_1F800010) <= 0) {
        a->pos.vx = t->x << 12;
        a->pos.vy = t->y << 12;
        a->pos.vz = t->z << 12;
        a->speed.vx = a->speed.vy = a->speed.vz = 0;
        func_8009CA60(task);
    }
}

/* Hop to a place in so many frames; top is where it will be after half the time. */
HopTask *func_800AD9D0(Actor *a, VECTOR *to, VECTOR *top, s32 time, s32 gravity) {
    s32 h;
    s32 vx, vy, vz, dy, hh;
    HopTask *t;

    func_800ABD88(a, "HopT");
    func_800ABE24(a, "HopT");
    func_800ABEB0(a, "HopT");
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
    t = func_8009C9F4(a, func_800AD880);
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
HopTask *func_800ADBEC(Actor *a, VECTOR *to, s32 time) {
    s32 vx, g, vz;
    HopTask *t;

    func_800ABD88(a, "HopT");
    func_800ABE24(a, "HopT");
    func_800ABEB0(a, "HopT");
    vx = (to->vx - a->pos.vx) / time;
    g = -((to->vy - a->pos.vy) * 2) / (time * time);
    a->speed.vx = vx;
    vz = (to->vz - a->pos.vz) / time;
    a->speed.vy = -(g * time);
    a->speed.vz = vz;
    t = func_8009C9F4(a, func_800AD880);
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
HopTask *func_800ADD8C(Actor *a, VECTOR *to, s32 time) {
    s32 g, vz;
    HopTask *t;

    func_800ABD88(a, "HopT");
    func_800ABE24(a, "HopT");
    func_800ABEB0(a, "HopT");
    g = to->vy;
    a->speed.vx = (to->vx - a->pos.vx) / time;
    vz = (to->vz - a->pos.vz) / time;
    g = ((g - a->pos.vy) * 2) / (time * time);
    a->speed.vy = 0;
    a->speed.vz = vz;
    t = func_8009C9F4(a, func_800AD880);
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
void func_800ADF14(Actor *a, HopTask *t) {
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
        func_8009CA60(t);
    }
}

/* HopT: jump to the place in variables arg[1] and up, in arg[3] frames. Variables arg[2] and up
 * get the highest point. */
s32 func_800AE02C(Actor *a) {
    s16 *arg = a->args;
    s16 *s = func_8009AAE0(a, arg[1]);
    s16 *d;
    HopTask *t;
    VECTOR to;
    VECTOR top;

    d = func_8009AAE0(a, arg[2]);
    to.vx = s[0] << 12;
    to.vz = s[1] << 12;
    to.vy = s[2] << 12;
    t = func_800AD9D0(a, &to, &top, arg[3], 0x9CCC);
    t->time += a->late;
    d[0] = top.vx >> 12;
    d[1] = top.vz >> 12;
    d[2] = top.vy >> 12;
    func_800ADF14(a, t);
    a->moveTime = arg[3];
    return 4;
}

/* Jump up to a place. */
s32 func_800AE11C(Actor *a) {
    s16 *arg = a->args;
    s16 *r = func_8009AAE0(a, arg[1]);
    VECTOR v;
    HopTask *t;

    v.vx = r[0] << 12;
    v.vz = r[1] << 12;
    v.vy = r[2] << 12;
    t = func_800ADBEC(a, &v, arg[2]);
    t->time += a->late;
    func_800ADF14(a, t);
    a->moveTime = arg[2];
    return 3;
}

/* Fall down to a place. */
s32 func_800AE1C0(Actor *a) {
    s16 *arg = a->args;
    s16 *r = func_8009AAE0(a, arg[1]);
    VECTOR v;
    HopTask *t;

    v.vx = r[0] << 12;
    v.vz = r[1] << 12;
    v.vy = r[2] << 12;
    t = func_800ADD8C(a, &v, arg[2]);
    t->time += a->late;
    func_800ADF14(a, t);
    a->moveTime = arg[2];
    return 3;
}

/* Get the rotation. */
s32 func_800AE264(Actor *a) {
    s16 *d = func_8009AAE0(a, a->args[1]);

    d[0] = a->rot.vx;
    d[1] = a->rot.vz;
    d[2] = a->rot.vy;
    return 2;
}

/* Set the rotation. */
s32 func_800AE2C0(Actor *a) {
    s16 *d = func_8009AAE0(a, a->args[1]);

    a->rot.vx = d[0];
    a->rot.vz = d[1];
    a->rot.vy = d[2];
    return 2;
}

void func_800AE31C(RotTask *t) {
    s32 n = t->time;
    s32 d = D_1F800010;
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
        func_8009CA60(t);
    }
}

/* Rot: turn to the angles in variables arg[1] and up, in arg[2] frames. */
s32 func_800AE3FC(Actor *a) {
    s16 *arg = a->args;
    s32 n = arg[2];
    s16 *r;
    SVECTOR to;
    SVECTOR d;
    VECTOR v;
    RotTask *t;
    s32 h;

    func_800ABF4C(a, "Rot");
    r = func_8009AAE0(a, arg[1]);
    to.vx = r[0] & 0xFFF;
    to.vz = r[1] & 0xFFF;
    to.vy = r[2] & 0xFFF;
    func_8009A9C0(&a->rot, &to, &d);
    v.vx = (d.vx << 12) / n;
    v.vz = (d.vz << 12) / n;
    v.vy = (d.vy << 12) / n;
    t = func_8009C9F4(a, func_800AE31C);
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
void func_800AE674(BoneRotTask *task) {
    BoneRotTask *t = task;
    Actor *a = task->actor;
    s32 n;
    s32 bone;

    if (task->time == 0) {
        n = D_1F800010;
    } else {
        s16 m = task->time;

        if (D_1F800010 < task->time) {
            m = D_1F800010;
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
            func_8009CA60(task);
        }
    }
}

/* Turn bone arg[1] to the angles in variables arg[2] and up, in arg[3] frames. */
s32 func_800AE7B0(Actor *a) {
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
    while ((n = func_8009CB34(n, func_800AE674)) != 0) {
        prev = (BoneRotTask *)n->prev;
        if (n->actor == a && n->bone == bone) {
            func_8009CA60(n);
            n = prev;
        }
    }
    w = func_8009AAE0(a, arg[2]);
    r.vx = w[0] & 0xFFF;
    r.vz = w[1] & 0xFFF;
    r.vy = w[2] & 0xFFF;
    if (time != 0) {
        func_8009A9C0(&a->bones[bone].rot, &r, &o);
        v.vx = (o.vx << 12) / time;
        v.vz = (o.vz << 12) / time;
        v.vy = (o.vy << 12) / time;
        t = func_8009C9F4(a, func_800AE674);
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
s32 func_800AEA48(Actor *a) {
    s16 *arg = a->args;
    s32 bone = arg[1];
    BoneRotTask *n = 0;
    s16 *r;
    BoneRotTask *t;

    while ((n = func_8009CB34(n, func_800AE674)) != 0) {
        BoneRotTask *prev = (BoneRotTask *)n->prev;

        if (n->actor == a && n->bone == bone) {
            func_8009CA60(n);
            n = prev;
        }
    }
    r = func_8009AAE0(a, arg[2]);
    t = func_8009C9F4(a, func_800AE674);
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
void func_800AEB98(PitchTask *n) {
    s32 d;
    Actor *a = n->actor;
    s16 t = n->time;

    if (D_1F800010 < n->time) {
        t = D_1F800010;
    }
    d = n->speed * t;
    a->bones->rot.vz += d;
    n->time -= D_1F800010;
    if (n->time <= 0) {
        a->bones->rot.vz = n->to;
        if (n->unlock != 0) {
            a->bones->info->flags.b.own = 0;
        }
        func_8009CA60(n);
    }
}

void func_800AEC64(Actor *a, s16 time, s16 to, s16 unlock) {
    s32 t = time + a->late;
    PitchTask *q;

    if (t > 0) {
        q = func_8009C9F4(a, func_800AEB98);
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

void func_800AED98(Actor *a) {
    ActorTask *t = 0;

    while ((t = func_8009CB34(t, func_800AEB98)) != 0) {
        ActorTask *prev = t->prev;

        if (t->actor == a) {
            func_8009CA60(t);
            t = prev;
        }
    }
}

/* PitchDown: tilt towards bone arg[3] of a character, in arg[4] frames. */
s32 func_800AEE04(Actor *a) {
    MATRIX m;
    SVECTOR r;
    VECTOR d, from, to;
    s32 dist[2];
    BattleChar *c;
    s16 *arg;
    s32 t;

    func_800AED98(a);
    arg = a->args;
    c = 0;
    switch (arg[1]) {
    case 0:
        c = func_8003099C(arg[2]);
        break;
    case 1:
        c = func_800309D0(arg[2]);
        break;
    case 2:
        c = func_80030934(arg[2]);
        break;
    }
    if (c == 0) {
        func_80029DD8(NOT_FOUND, "PitchDown()", D_800A0F00[arg[1]]);
    }
    {
        Actor *other = c->actor;

        func_8009789C(a, 9, &from);
        func_8009789C(other, arg[3], &to);
    }
    from.vx <<= 12;
    from.vy <<= 12;
    from.vz <<= 12;
    to.vx <<= 12;
    to.vy <<= 12;
    to.vz <<= 12;
    func_8009ABAC(&from, &to, &d, dist);
    r.vy = -func_80027684(-d.vx, -d.vz);
    r.vz = 0;
    r.vx = 0;
    RotMatrix(&r, &m);
    ApplyMatrixLV(&m, &d, &d);
    VectorNormal(&d, &d);
    t = func_80027684(d.vz, -d.vy);
    a->bones->info->flags.b.own = 1;
    a->pitch = a->bones->rot.vz;
    func_800AEC64(a, arg[4], t, 0);
    return 5;
}

/* Tilt back. */
s32 func_800AF024(Actor *a) {
    s16 *arg = a->args;

    func_800AED98(a);
    func_800AEC64(a, arg[1], a->pitch, 1);
    return 2;
}

/* Tilt towards the place in variables arg[1] and up, in arg[2] frames. */
s32 func_800AF070(Actor *a) {
    MATRIX m;
    SVECTOR r;
    VECTOR d, from, to;
    s32 dist[2];
    s16 *arg;
    s16 *p;
    s16 t;

    func_800AED98(a);
    arg = a->args;
    p = func_8009AAE0(a, arg[1]);
    func_8009789C(a, 9, &from);
    from.vx <<= 12;
    from.vy <<= 12;
    from.vz <<= 12;
    to.vx = p[0] << 12;
    to.vz = p[1] << 12;
    to.vy = p[2] << 12;
    func_8009ABAC(&from, &to, &d, dist);
    r.vy = -func_80027684(-d.vx, -d.vz);
    r.vz = 0;
    r.vx = 0;
    RotMatrix(&r, &m);
    ApplyMatrixLV(&m, &d, &d);
    VectorNormal(&d, &d);
    t = func_80027684(d.vz, -d.vy);
    a->bones->info->flags.b.own = 1;
    a->pitch = a->bones->rot.vz;
    func_800AEC64(a, arg[2], t, 0);
    return 3;
}

/* Turn to a place in so many frames. */
RotTask *func_800AF1D8(Actor *a, VECTOR *to, s32 time) {
    VECTOR unused, dir;
    s32 d;
    s32 t;
    s32 e;
    RotTask *q;

    func_8009AB28(&a->pos, to, &dir, &d);
    d = ((s16)(func_80027684(dir.vx, dir.vz) - 0x800)) - (a->rot.vy & 0xFFF);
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
            q = func_8009C9F4(a, func_800AE31C);
            q->actor = a;
            q->time = t;
            q->speed.vy = time;
            t = (q->speed.vz = 0);
            q->speed.vx = t;
            q->rot.vy = a->rot.vy << 12;
            q->rot.vx = (q->rot.vz = 0);
        } else {
            q = func_8009C9F4(a, func_800AE31C);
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

/* Look: turn to target arg[1] in arg[2] frames. */
s32 func_800AF3A8(Actor *a) {
    s16 *arg = a->args;
    s32 id = arg[1];
    s32 time = arg[2];
    char *name = "Look";
    BattleChar *c;

    func_800ABD88(a, name);
    func_800ABE24(a, name);
    func_800ABEB0(a, name);
    func_800ABF4C(a, name);
    c = func_800309D0(id);
    if (!c) {
        func_80029D9C();
    }
    func_800AF1D8(a, &c->actor->pos, time);
    return 3;
}

/* LookPos: turn to the place in variables arg[1] and up. */
s32 func_800AF458(Actor *a) {
    s16 *arg = a->args;
    char *name = "LookPos";
    s16 *r;
    VECTOR v;

    func_800ABEB0(a, name);
    func_800ABF4C(a, name);
    r = func_8009AAE0(a, arg[1]);
    v.vx = r[0] << 12;
    v.vy = r[2] << 12;
    v.vz = r[1] << 12;
    func_800AF1D8(a, &v, arg[2]);
    return 3;
}

/* RetMoveT: go back to its place in the battle in arg[2] frames. */
s32 func_800AF4F4(Actor *a) {
    SVECTOR s;
    VECTOR d, v;
    s32 r;
    s32 t = a->args[2];
    BattleChar *c;
    char *name;

    if (t == 0) {
        t = 1;
        /* "the frame parameter of RetMoveT is 0." */
        func_80029DD8("kz_RetMoveT()\n  RetMoveT\202\314Freme\203p\203\211\203\201\201[\203^\202\252\202O\202\360\216w\222\350\202\263\202\352\202\304\202\242\202\334\202\267\201B\n");
    }
    name = "RetMoveT";
    func_800ABD88(a, name);
    func_800ABE24(a, name);
    func_800ABEB0(a, name);
    c = func_800B54D0(a);
    if (!c) {
        func_80029DD8(NOT_FOUND, "kz_RetMoveT()", D_800A0F00[2]);
    }
    s = c->pos;
    v.vx = s.vx << 12;
    v.vy = s.vy << 12;
    v.vz = s.vz << 12;
    func_8009AB28(&a->pos, &v, &d, &r);
    r = r / t;
    a->speed.vx = d.vx * r;
    a->speed.vz = d.vz * r;
    a->speed.vy = d.vy * r;
    func_800AC1D8(a, t, &s);
    return 3;
}

/* Does nothing. */
s32 func_800AF688(void) {
    return 3;
}

/* Keep looking at a bone of another character. */
void func_800AF690(LookTask *t) {
    func_8009789C(t->target->actor, t->bone, &t->actor->look);
}

/* FaceLockOn: look at bone arg[3] of a character. */
s32 func_800AF6C4(Actor *a) {
    s16 *arg = a->args;
    s16 kind = arg[1];
    u16 bone = arg[3];
    BattleChar *c = 0;
    ActorTask *p;
    LookTask *t;

    switch (kind) {
    case 0:
        c = func_8003099C(arg[2]);
        break;
    case 1:
        c = func_800309D0(arg[2]);
        break;
    case 2:
        c = func_80030934(arg[2]);
        break;
    }
    if (!c) {
        func_80029DD8(NOT_FOUND, "kz_FaceLockOn()", D_800A0F00[arg[1]]);
    }
    func_8009789C(c->actor, (s16)bone, &a->look);
    p = 0;
    while ((p = func_8009CB34(p, func_800AF690)) != 0) {
        ActorTask *prev = p->prev;

        if (p->actor == a) {
            func_8009CA60(p);
            p = prev;
        }
    }
    t = func_8009C9F4(a, func_800AF690);
    t->actor = a;
    t->target = c;
    t->bone = (s16)bone;
    func_80097D28(a, 0, 0xE00);
    return 4;
}

/* End of FaceLockOn. */
s32 func_800AF83C(Actor *a) {
    ActorTask *p = 0;

    while ((p = func_8009CB34(p, func_800AF690)) != 0) {
        ActorTask *prev = p->prev;

        if (p->actor == a) {
            func_8009CA60(p);
            p = prev;
        }
    }
    func_80097F80(a, 0);
    return 1;
}

/* GetAttackData: which attack it is, and with which hand. */
s32 func_800AF8B8(Actor *a) {
    s16 *arg = a->args;
    BattleAction *p = getAction();
    s16 *kind, *hand;

    if (p == 0) {
        func_80029DD8(IS_NULL, "Kz_GeAttackData()", "GET_ACTION");
        return 3;
    }
    kind = func_8009AAE0(a, arg[1]);
    hand = func_8009AAE0(a, arg[2]);
    *kind = p->which;
    *hand = D_800A32CC;
    return 3;
}

/* GetHokanFrame: how many frames to blend from the attack before into this one. The table is in
 * the files of the model: [other hand + (attack before + 1) * 2][attack][hand]. */
s32 func_800AF954(Actor *a) {
    s16 *arg = a->args;
    u8 *h = func_8009AB14(a);
    BattleAction *q = getAction();
    BattleAction *n;
    u8 *e;
    u8 b;

    n = q;
    if (n == 0) {
        func_80029DD8(IS_NULL, "Kz_GetHokanFrame()", "GET_ACTION");
        return 2;
    }
    e = &h[4 + (((D_800A32CC ^ 1) + (D_800A32D8 + 1) * 2) * 8 + q->which * 2 + D_800A32CC) * 2];
    b = *e;
    *func_8009AAE0(a, arg[1]) = b;
    D_800A32D8 = n->which;
    return 2;
}

/* Does nothing. */
s32 func_800AFA2C(void) {
    return 1;
}

/* GetCommon: the next ones put something about the caster (arg[1] = 0) or the target (1) in variable arg[2]. */
s32 func_800AFA34(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B5624(a, arg[1]);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_GetCommon()", D_800A0F00[arg[1]]);
    }
    *func_8009AAE0(a, arg[2]) = c->h12;
    return 3;
}

/* GetHitType */
s32 func_800AFAC8(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B5624(a, arg[1]);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_GetHitType()", D_800A0F00[arg[1]]);
    }
    *func_8009AAE0(a, arg[2]) = c->h10;
    return 3;
}

/* GetDeath */
s32 func_800AFB5C(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B5624(a, arg[1]);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_GetDeath()", D_800A0F00[arg[1]]);
    }
    *func_8009AAE0(a, arg[2]) = ((Dead *)&c->w14)->dead;
    return 3;
}

/* GetStatusL */
s32 func_800AFBF4(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B5624(a, arg[1]);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_GetStatusL()", D_800A0F00[arg[1]]);
    }
    *func_8009AAE0(a, arg[2]) = ((u16 *)&c->w14)[0];
    return 3;
}

/* GetStatusH */
s32 func_800AFC88(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B5624(a, arg[1]);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_GetStatusH()", D_800A0F00[arg[1]]);
    }
    *func_8009AAE0(a, arg[2]) = ((u16 *)&c->w14)[1];
    return 3;
}

/* GetBtStatus0 */
s32 func_800AFD1C(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B5624(a, arg[1]);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_GetBtStatus0()", D_800A0F00[arg[1]]);
    }
    *func_8009AAE0(a, arg[2]) = c->h20;
    return 3;
}

/* GetBtStatus1 */
s32 func_800AFDB0(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B5624(a, arg[1]);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_GetBtStatus1()", D_800A0F00[arg[1]]);
    }
    *func_8009AAE0(a, arg[2]) = c->h22;
    return 3;
}

/* GetBtStatus2 */
s32 func_800AFE44(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B5624(a, arg[1]);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_GetBtStatus2()", D_800A0F00[arg[1]]);
    }
    *func_8009AAE0(a, arg[2]) = c->h24;
    return 3;
}

/* GetBtStatus3 */
s32 func_800AFED8(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B5624(a, arg[1]);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_GetBtStatus3()", D_800A0F00[arg[1]]);
    }
    *func_8009AAE0(a, arg[2]) = c->h26;
    return 3;
}

/* GetAttrib: its element */
s32 func_800AFF6C(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B5624(a, arg[1]);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_GetAttrib()", D_800A0F00[arg[1]]);
    }
    *func_8009AAE0(a, arg[2]) = c->b1B;
    return 3;
}

/* GetMonBit: it is a monster */
s32 func_800B0000(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B5624(a, arg[1]);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_GetMonBit()", D_800A0F00[arg[1]]);
    }
    *func_8009AAE0(a, arg[2]) = c->h18 >> 15;
    return 3;
}

/* GetOption */
s32 func_800B0098(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B5624(a, arg[1]);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_GetOption()", D_800A0F00[arg[1]]);
    }
    *func_8009AAE0(a, arg[2]) = c->h28;
    return 3;
}

/* Erase: take it out of the battle. */
s32 func_800B012C(Actor *a) {
    BattleChar *c = func_800B54D0(a);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_Erase()", D_800A0F00[2]);
    }
    c->w14 &= ~2;
    return 2;
}

/* A number that scripts can leave for each other. */
s32 func_800B0184(Actor *a) {
    s16 *r = func_8009AAE0(a, a->args[1]);

    *r = a->h146;
    return 2;
}

s32 func_800B01C8(Actor *a) {
    a->h146 = a->args[1];
    return 2;
}

/* GetModelNum */
s32 func_800B01E4(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B54D0(a);

    if (!c) {
        func_80029DD8("%s\n  %s\x82\xC5\x8E\xA9\x95\xAA\x82\xCC\x8F\xEE\x95\xF1\x82\xAA\x8C\xA9\x82\xC2\x82\xA9\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x82\xC5\x82\xB5\x82\xBD\x81\x42\n%x\n", "kz_GetModelNum()", D_800A0F00[2], a);
    }
    *func_8009AAE0(a, arg[1]) = c->h18 & 0x7FFF;
    return 2;
}

/* GetPnum */
s32 func_800B0268(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B54D0(a);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_GetPnum()", D_800A0F00[2]);
    }
    *func_8009AAE0(a, arg[1]) = (c->w14 >> 4) & 7;
    return 2;
}

/* GetNumberTarget: how many targets there are, and which one this is. */
s32 func_800B02EC(Actor *a) {
    s16 *arg = a->args;
    s16 *count, *index;
    BattleChar *p;
    s32 n, me;

    count = func_8009AAE0(a, arg[1]);
    index = func_8009AAE0(a, arg[2]);
    n = 0;
    me = -1;
    while (1) {
        p = func_800309D0(n);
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
        func_80029DD8(NOT_FOUND, "kz_GetNumberTarget()", D_800A0F00[1]);
    }
    return 3;
}

/* CheckEquipGrandorion: it has the Masamune (Grandleon in Japan) ... */
s32 func_800B03B0(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B54D0(a);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_CheckEquipGrandorion()", D_800A0F00[2]);
    }
    *func_8009AAE0(a, arg[1]) = (c->w14 >> 13) & 1;
    return 2;
}

/* CheckEquipBraveShield: ... the Hero's Shield ... */
s32 func_800B0434(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B54D0(a);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_CheckEquipBraveShield()", D_800A0F00[2]);
    }
    *func_8009AAE0(a, arg[1]) = (c->w14 >> 14) & 1;
    return 2;
}

/* CheckEquipBraveGoods: ... the Hero's Medal. */
s32 func_800B04B8(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B54D0(a);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_CheckEquipBraveGoods()", D_800A0F00[2]);
    }
    *func_8009AAE0(a, arg[1]) = (c->w14 >> 15) & 1;
    return 2;
}

/* GetBeta */
s32 func_800B053C(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800B5624(a, arg[1]);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_GetBeta()", D_800A0F00[arg[1]]);
    }
    *func_8009AAE0(a, arg[2]) = c->h2A;
    return 3;
}

/* Blink: show part a without part b, then b without a. */
void func_800B05D0(BlinkTask *task, s32 again) {
    s32 n = again;
    BlinkTask *t = task;
    Actor *a = t->actor;

    if (t->on == 0) {
        t->on = 1;
        t->time += t->timeOn;
        func_800962C4(a, t->a, 1);
        func_800962E0(a, t->b, 1);
    } else {
        t->on = 0;
        t->time += t->timeOff;
        func_800962C4(a, t->b, 1);
        func_800962E0(a, t->a, 1);
    }
    if (t->time < 0) {
        if (n > 0) {
            func_800B05D0(task, n - 1);
        } else if (t->on == 0) {
            t->time = t->timeOn;
        } else {
            t->time = t->timeOff;
        }
    }
}

void func_800B06D4(BlinkTask *t) {
    s16 v = t->time - D_1F800010;

    t->time = v;
    if (v < 0) {
        func_800B05D0(t, 8);
    }
}

/* Start it: parts arg[1] and arg[2], times arg[3] and arg[4]. */
s32 func_800B0718(Actor *a) {
    s16 *arg = a->args;
    u16 x = arg[1];
    s16 xs = arg[1];
    s32 y = (u16)arg[2];
    s16 ys = arg[2];
    BlinkTask *t = 0;
    BlinkTask *p;

    while ((t = func_8009CB34(t, func_800B06D4))) {
        BlinkTask *prev = (BlinkTask *)t->prev;

        p = t;
        if (p->actor == a && p->a == xs && p->b == ys) {
            func_8009CA60(t);
            t = prev;
        }
    }
    p = func_8009C9F4(a, func_800B06D4);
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
s32 func_800B0828(Actor *a) {
    s16 *arg = a->args;
    BlinkTask *t = 0;

    while ((t = func_8009CB34(t, func_800B06D4)) != 0) {
        BlinkTask *prev = (BlinkTask *)t->prev;

        if (t->actor == a && t->a == arg[1] && t->b == arg[2]) {
            func_8009CA60(t);
            t = prev;
        }
    }
    return 3;
}

/* Show weapon arg[1], or both. */
s32 func_800B08C8(Actor *a) {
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
s32 func_800B0910(Actor *a) {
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
s32 func_800B0964(Actor *a) {
    s16 *arg = a->args;

    func_800961B8(a, longArg(arg + 1));
    return 3;
}

/* Transparency: 0 none, else 1 + the kind. */
s32 func_800B0998(Actor *a) {
    s16 *arg = a->args;

    if (arg[1]) {
        func_80096190(a, ACTOR_TRANSLUCENT);
        func_800961C8(a, arg[1] - 1);
    } else {
        func_800961A4(a, ACTOR_TRANSLUCENT);
    }
    return 2;
}

/* Place of the texture. */
s32 func_800B0A08(Actor *a) {
    s16 *arg = a->args;
    u16 y = arg[2];

    a->tpage = (a->tpage & 0xFFE0) | (((s16)(y & 0x100) >> 4) | (((u16)arg[1] & 0x3FF) >> 6) | ((y & 0x200) << 2));
    return 3;
}

/* Place of its colors (CLUT). */
s32 func_800B0A50(Actor *a) {
    s16 *arg = a->args;

    a->clut = ((u16)arg[2] << 6) | (((u16)arg[1] >> 4) & 0x3F);
    return 3;
}

s32 func_800B0A7C(Actor *a) {
    func_80096190(a, ACTOR_SHADOW);
    return 1;
}

s32 func_800B0A9C(Actor *a) {
    func_800961A4(a, ACTOR_SHADOW);
    return 1;
}

/* CallDamage: show the damage of this one now. */
s32 func_800B0ABC(Actor *a) {
    BattleChar *c = func_800B5624(a, 1);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_CallDamage()", D_800A0F00[1]);
    }
    func_800A9A98(c);
    return 1;
}

/* CallDamageTarget. Original bug: arg is never set. What is left in the register is the address of
 * this function, so it looks for target 0x27BD, half of its own first instruction. */
s32 func_800B0B10(void) {
    s16 *arg;
    BattleChar *c;

    c = func_800309D0(arg[1]);
    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_CallDamageTarget()", D_800A0F00[1]);
    }
    func_800A9A98(c);
    return 2;
}

/* ChgEye: other eyes. */
s32 func_800B0B68(Actor *a) {
    BattleChar *c = func_800B54D0(a);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_ChgEye()", D_800A0F00[2]);
    }
    if ((c->w14 >> 12) & 1) {
        func_800989A4(a, a->args[1]);
    }
    return 2;
}

/* BlinkOn: let the eyes blink. */
s32 func_800B0BE8(Actor *a) {
    BattleChar *c = func_800B54D0(a);

    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_BlinkOn()", D_800A0F00[2]);
    }
    if ((c->w14 >> 12) & 1) {
        func_80096190(a, ACTOR_BLINKS);
    }
    return 1;
}

s32 func_800B0C5C(Actor *a) {
    func_800961A4(a, ACTOR_BLINKS);
    func_800989A4(a, 0);
    return 1;
}

/* Start a camera script, unless it was the last one. */
s32 func_800B0C94(Actor *a) {
    s16 *arg = a->args;
    s32 name = arg[1] | (arg[2] << 16);

    if ((D_800A32F4 & 0xFFFFFF) != (name & 0xFFFFFF)) {
        Resource *r = 0;
        Resource *own = a->model->file;

        if (own) {
            r = func_8004227C(0xC, name, own->flags & 0x3F);
        }
        if (r) {
            func_80032D40(r);
        } else {
            func_800329B8(name);
        }
        D_800A32F4 = name;
    }
    return 3;
}

/* Stop all of them. */
s32 func_800B0D40(void) {
    func_80032D78(0);
    return 1;
}

/* Start a particle generator, unless it was the last one. */
s32 func_800B0D60(Actor *a) {
    s16 *arg = a->args;
    Resource *r = 0;
    s32 name = arg[1] | (arg[2] << 16);

    if ((D_800A32DC & 0xFFFFFF) != (name & 0xFFFFFF)) {
        Resource *own = D_800A32D4;

        if (own || (own = D_8006AF4C)) {
            r = func_8004227C(0x10, name, own->flags & 0x3F);
        }
        if (r) {
            func_8002A200(func_80041F6C(r), r->name);
        } else {
            func_8002A228(name);
        }
        D_800A32DC = name;
    }
    return 3;
}

/* The same, always. */
s32 func_800B0E2C(Actor *a) {
    s16 *arg = a->args;
    Resource *r = 0;
    s32 name = arg[1] | (arg[2] << 16);
    Resource *own = D_800A32D4;

    if (own || (own = D_8006AF4C)) {
        r = func_8004227C(0x10, name, own->flags & 0x3F);
    }
    if (r) {
        func_8002A200(func_80041F6C(r), r->name);
    } else {
        func_8002A228(name);
    }
    return 3;
}

s32 func_800B0ED0(void) {
    D_800A32DC = 0;
    return 1;
}

/* Cover the screen with a color that changes. */
void func_800B0EE0(ColorTask *task) {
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
        func_8009CA60(task);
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
    p = (POLY_F4 *)D_1F800014;
    if ((u32)p + 0x20 < (u32)D_1F80000C) {
        D_1F800014 = (u8 *)(p + 1);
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
        addPrim(D_8007EE0C, p);
        if (q->n != 0) {
            p->code |= 2;
            m = (DR_TPAGE *)D_1F800014;
            D_1F800014 = (u8 *)(m + 1);
            m->tag.len = 1;
            m->code[0] = (((q->n - 1) << 5) & 0x9FF) | 0xE1000200;
            addPrim(D_8007EE0C, m);
        }
    }
}

/* Start it: arg[1] frames, transparency arg[2], from color arg[3] to arg[5]. */
s32 func_800B10D0(Actor *a) {
    CVECTOR c, d;
    s16 *arg = a->args;
    s16 t = arg[1];
    ColorTask *q;

    if (t > 0) {
        q = func_8009C9F4(a, func_800B0EE0);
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
void func_800B12F4(ColorTask *task) {
    CVECTOR c;
    ColorTask *q = task;
    Actor *a = task->actor;
    s32 x, y, z;
    s16 t = ((s32)task->time > (s32)D_1F800010) ? D_1F800010 : (s32)task->time;

    stepColor(task, q, t);
    c.r = (u16)q->r >> 4;
    c.g = (u16)q->g >> 4;
    c.b = (u16)q->b >> 4;
    c.cd = 0;
    *(u32 *)&a->color = *(u32 *)&c;
    q->time -= D_1F800010;
    if (q->time <= 0) {
        *(u32 *)&a->color = *(u32 *)&q->to;
        func_8009CA60(task);
    }
}

/* Start it: arguments as for func_800B10D0. */
s32 func_800B1460(Actor *a) {
    CVECTOR c, e;
    ColorTask *n, *prev, *r;
    s16 *arg;
    s32 h;
    s16 t;
    s16 x, y, z;

    r = 0;
    while ((r = func_8009CB34(r, func_800B12F4)) != 0) {
        prev = (ColorTask *)r->prev;
        if (r->actor == a) {
            func_8009CA60(r);
            r = prev;
        }
    }
    arg = a->args;
    h = arg[1];
    t = arg[1];
    if (h > 0) {
        n = func_8009C9F4(a, func_800B12F4);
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
                func_800961B8(a, longArg(arg + 5));
                func_8009CA60(n);
            }
        }
    } else {
        func_800961B8(a, longArg(arg + 5));
    }
    if (arg[2] != 0) {
        func_80096190(a, ACTOR_TRANSLUCENT);
        func_800961C8(a, arg[2] - 1);
    } else {
        func_800961A4(a, ACTOR_TRANSLUCENT);
    }
    return 7;
}

/* Change the color of one part of the character. */
void func_800B1790(ColorTask *task) {
    s32 unused[2];
    ColorTask *q = task;
    Actor *a = task->actor;
    s32 x, y, z;
    s16 t = ((s32)task->time > (s32)D_1F800010) ? D_1F800010 : (s32)task->time;

    stepColor(task, q, t);
    a->colors[q->n].r = (u16)q->r >> 4;
    a->colors[q->n].g = (u16)q->g >> 4;
    a->colors[q->n].b = (u16)q->b >> 4;
    q->time -= D_1F800010;
    if (q->time <= 0) {
        copyRGB(a->colors[q->n], q->to);
        func_8009CA60(task);
    }
}

/* Start it: part arg[1], arg[2] frames, transparency arg[3], from color arg[4] to arg[6]. */
s32 func_800B1940(Actor *a) {
    CVECTOR c, e;
    ColorTask *n, *prev, *r;
    s16 *arg = a->args;
    s16 t = arg[2];
    s16 i = arg[1];
    s32 h = arg[1];
    s16 x, y, z;

    r = 0;
    while ((r = func_8009CB34(r, func_800B1790)) != 0) {
        prev = (ColorTask *)r->prev;
        n = r;
        if (r->actor == a && r->n == h) {
            func_8009CA60(r);
            r = prev;
        }
    }
    *(u32 *)&c = (u16)arg[4] | ((u16)arg[5] << 16);
    *(u32 *)&e = (u16)arg[6] | ((u16)arg[7] << 16);
    if (t > 0) {
        n = func_8009C9F4(a, func_800B1790);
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
                func_8009CA60(n);
            }
        }
    } else {
        copyRGB(a->colors[i], e);
    }
    if (arg[3] != 0) {
        func_800962C4(a, i, 2);
        func_800962C4(a, i, (arg[3] - 1) << 2);
    } else {
        func_800962E0(a, i, 2);
    }
    return 8;
}

/* Fade the character in or out: as func_800B12F4, but at the end draw it as usual again. */
void func_800B1D0C(ColorTask *task) {
    CVECTOR c;
    ColorTask *q = task;
    Actor *a = task->actor;
    s32 x, y, z;
    s16 t = ((s32)task->time > (s32)D_1F800010) ? D_1F800010 : (s32)task->time;

    stepColor(task, q, t);
    c.r = (u16)q->r >> 4;
    c.g = (u16)q->g >> 4;
    c.b = (u16)q->b >> 4;
    c.cd = 0;
    *(u32 *)&a->color = *(u32 *)&c;
    q->time -= D_1F800010;
    if (q->time <= 0) {
        *(u32 *)&a->color = *(u32 *)&q->to;
        func_800961A4(a, ACTOR_TRANSLUCENT);
        func_800961C8(a, 0);
        func_80096180(a);
        func_8009CA60(task);
    }
}

/* SoftFadeRGB: arg[1] frames, from color arg[2] to arg[4].
 * Original bug: if the command comes too late, the color at the end is never read. */
s32 func_800B1EA4(Actor *a) {
    CVECTOR c, e;
    ColorTask *n, *prev, *r;
    BattleChar *o;
    s32 v;
    s16 *arg;
    s16 t;

    r = 0;
    while ((r = func_8009CB34(r, func_800B1D0C)) != 0) {
        prev = (ColorTask *)r->prev;
        if (r->actor == a) {
            func_8009CA60(r);
            r = prev;
        }
    }
    arg = a->args;
    t = arg[1];
    if (t + a->late > 0) {
        n = func_8009C9F4(a, func_800B1D0C);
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
        func_80096190(a, ACTOR_TRANSLUCENT);
        func_80096178(a, D_8009EAA8);
        o = func_800B54D0(a);
        if (!o) {
            func_80029DD8(NOT_FOUND, "kz_SoftFadeRGB()", D_800A0F00[arg[2]]);
        }
        v = 0x3D40;
        if (!((o->w14 >> 10) & 1)) {
            v = 0x3CC0;
        }
        a->whiteClut = v;
    } else {
        *(u32 *)&a->color = *(u32 *)&e;
        func_800961A4(a, ACTOR_TRANSLUCENT);
        func_800961C8(a, 0);
        func_80096180(a);
    }
    return 6;
}

/* End it at once. */
void func_800B21C8(Actor *a) {
    ColorTask *t = 0;

    while ((t = func_8009CB34(t, func_800B1D0C)) != 0) {
        ColorTask *prev = (ColorTask *)t->prev;

        if (t->actor == a) {
            *(s32 *)&a->color = *(s32 *)&t->to;
            func_800961A4(a, ACTOR_TRANSLUCENT);
            func_800961C8(a, 0);
            func_80096180(a);
            func_8009CA60(t);
            t = prev;
        }
    }
}

/* LightPosEL: put a light at a bone of the caster or the target. arg[2]: light, bone << 8. */
s32 func_800B2268(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c;

    if (arg[1] == 0) {
        c = func_800B5550(a);
    } else {
        c = func_800B55D0(a);
    }
    if (!c) {
        func_80029DD8(NOT_FOUND, "kz_LightPosEL()", D_800A0F00[arg[1]]);
    }
    {
        u16 k = arg[2];
        u16 i;

        i = k & 0xFF;
        k >>= 8;
        func_8009789C(c->actor, k, &D_8007E8A8[i].pos);
    }
    return 3;
}

/* Put light arg[1] at a place. */
s32 func_800B2320(Actor *a) {
    s16 *arg = a->args;

    D_8007E8A8[arg[1]].pos.vx = arg[2];
    D_8007E8A8[arg[1]].pos.vy = arg[3];
    D_8007E8A8[arg[1]].pos.vz = arg[4];
    return 5;
}

/* Change how strong a light is. A newer task for the same light ends this one. */
void func_800B2390(LightTask *t) {
    s32 i;
    BattleChar *p;

    if (D_800A32D0[t->light] == 1) {
        D_8007E8A8[t->light].w14 += t->speed * D_1F800010;
        if (D_8007E8A8[t->light].w14 < 0) {
            D_8007E8A8[t->light].w14 = 0;
        }
        t->time -= D_1F800010;
        if (t->time <= 0) {
            func_8009CA60(t);
            D_800A32D0[t->light]--;
            if (D_800A32D0[t->light] < 0) {
                func_80029DD8(NO_NEW_LIGHT);
            }
            i = 0;
            while ((p = func_8003099C(i)) != 0) {
                func_800961A4(p->actor, 0x100);
                i++;
            }
            i = 0;
            while ((p = func_800309D0(i)) != 0) {
                func_800961A4(p->actor, 0x100);
                i++;
            }
        }
    } else {
        ((void (*)())func_8009CA60)(); /* t is still in the right register */
        D_800A32D0[t->light]--;
        if (D_800A32D0[t->light] < 0) {
            func_80029DD8(NO_NEW_LIGHT);
        }
    }
}

/* Start it: light arg[1], color arg[2], arg[4]: w18, strength from arg[5] to arg[6] in arg[7] frames. */
s32 func_800B2548(Actor *a) {
    s16 *arg = a->args;
    u16 k = arg[1];
    LightTask *t;
    s32 i;
    BattleChar *p;

    *(s32 *)&D_8007E8A8[k].color = longArg(arg + 2);
    D_8007E8A8[k].w18 = arg[4];
    D_8007E8A8[k].w14 = arg[5];
    t = func_8009C9F4(a, func_800B2390);
    t->actor = a;
    t->light = k;
    t->time = arg[7];
    t->speed = (arg[6] - D_8007E8A8[k].w14) / t->time;
    i = 0;
    while ((p = func_8003099C(i))) {
        func_80096190(p->actor, 0x100);
        i++;
    }
    i = 0;
    while ((p = func_800309D0(i))) {
        func_80096190(p->actor, 0x100);
        i++;
    }
    D_800A32D0[k]++;
    return 8;
}

/* Keep the background color of the light, which only the GTE knows. */
s32 func_800B26A4(void) {
    CVECTOR *p = &D_800A32FC;

    if (p->cd == 0) {
        gte_ReadBackColor(p);
        p->cd = 1;
    }
    return 1;
}

/* Set it again. */
s32 func_800B26F0(void) {
    if (D_800A32FC.cd == 1) {
        volatile union {
            u32 w;
            CVECTOR c;
        } u;
        u.w = *(u32 *)&D_800A32FC;
        gte_SetBackColor(u.c.r, u.c.g, u.c.b);
        D_800A32FC.cd = 0;
    }
    return 1;
}

/* Change it. */
void func_800B2748(ColorTask *task) {
    s32 d;
    ColorTask *t;
    u16 v;

    t = task; /* FAKE: only steers register allocation */
    v = FRAMES.n;
    task->time -= v;
    d = (s16)FRAMES.n;
    if (task->time <= 0) {
        SetBackColor(task->to.r, task->to.g, task->to.b);
        func_8009CA60(task);
        return;
    }
    do { /* FAKE: only steers register allocation */
        t = task;
        t->r += t->dr * d;
        t->g += t->dg * d;
        t->b += t->db * d;
        SetBackColor(t->r >> 4, t->g >> 4, t->b >> 4);
    } while (0);
}

/* Start it: arg[1] frames, from color arg[2] to arg[4]. */
s32 func_800B282C(Actor *a) {
    CVECTOR c, e;
    ColorTask *n, *prev, *r;
    s16 *arg;
    s32 h;
    s16 t;

    r = 0;
    while ((r = func_8009CB34(r, func_800B2748)) != 0) {
        prev = (ColorTask *)r->prev;
        if (r->actor == a) {
            func_8009CA60(r);
            r = prev;
        }
    }
    arg = a->args;
    *(u32 *)&e = longArg(arg + 4);
    h = arg[1];
    t = arg[1];
    if (h > 0) {
        n = func_8009C9F4(a, func_800B2748);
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

/* DisElemMotion: animations leave bone arg[1] alone from now on. */
s32 func_800B2A3C(Actor *a) {
    s32 i = a->args[1];

    if (i >= a->nbones) {
        func_80029DD8(NO_BONE, "kz_DisElemMotion()");
    }
    a->bones[i].info->flags.b.own = 1;
    return 2;
}

/* EnaElemMotion: animations move it again. */
s32 func_800B2AD0(Actor *a) {
    s32 i = a->args[1];

    if (i >= a->nbones) {
        func_80029DD8(NO_BONE, "kz_EnaElemMotion()");
    }
    a->bones[i].info->flags.b.own = 0;
    return 2;
}

/* Change the size of the character. */
void func_800B2B64(ScaleTask *t) {
    s32 n = t->time;
    s32 dt = D_1F800010;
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
        func_8009CA60(t);
    }
}

/* Start it: to arg[1], arg[2], arg[3] in arg[4] frames. */
s32 func_800B2C2C(Actor *a) {
    s16 *arg = a->args;
    s32 n = arg[4];
    u16 x = arg[1];
    u16 y = arg[2];
    u16 z = arg[3];

    if (n > 0) {
        ScaleTask *t = func_8009C9F4(a, func_800B2B64);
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
                func_8009CA60(t);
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
void func_800B2E1C(ScaleTask *t) {
    s32 n = t->time;
    s32 d = D_1F800010;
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
        func_8009CA60(t);
    }
}

/* Start it: bone arg[1], to arg[2], arg[3], arg[4] in arg[5] frames. */
s32 func_800B2F28(Actor *a) {
    s16 *arg = a->args;
    s32 n = arg[5];
    s32 k = arg[1];
    u16 x = arg[2];
    u16 y = arg[3];
    u16 z = arg[4];

    if (n > 0) {
        ScaleTask *t = func_8009C9F4(a, func_800B2E1C);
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
                func_8009CA60(t);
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
s32 func_800B31D0(Actor *a) {
    Bone *b = &a->bones[a->args[1]];

    b->scale.vx = b->scale.vy = b->scale.vz = 0x1000;
    return 2;
}

/* Play a sound where the character is on the screen: more to the left or right, quieter when it
 * is far away. arg[1], arg[2]: name. */
s32 func_800B3214(Actor *a) {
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
    func_80097854(a, 0x10, (s32 *)&pv, &m);
    ApplyMatrixSV(m, pv, &v);
    v.vx += m->t[0];
    v.vy += m->t[1];
    v.vz += m->t[2];
    SetRotMatrix(D_800A1274);
    SetTransMatrix(D_800A1274);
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
    while ((r = func_8004208C(r, 0x16, 0)) != 0) {
        if (r->name == name) {
            func_8004A1DC(func_80041F6C(r), 0, x, y);
        }
    }
    return 4;
}

/* Does nothing. */
s32 func_800B33C0(void) {
    return 3;
}

/* Play a sound in the middle, with volume arg[3]. */
s32 func_800B33C8(Actor *a) {
    s16 *arg = a->args;
    Resource *r = 0;
    s32 name = arg[1] | (arg[2] << 16);

    while ((r = func_8004208C(r, 0x16, 0)) != 0) {
        if (r->name == name) {
            func_8004A1DC(func_80041F6C(r), 0, 0x80, (u16)arg[3] & 0x7F);
        }
    }
    return 4;
}

/* Take over caster arg[1], ... */
s32 func_800B3460(Actor *a) {
    BattleChar *c = func_8003099C(a->args[1]);

    if (c == 0) {
        func_80029DD8(NO_CASTER);
    }
    c->actor->w10C = a;
    return 2;
}

/* ... target arg[1], ... */
s32 func_800B34C4(Actor *a) {
    BattleChar *c = func_800309D0(a->args[1]);

    if (c == 0) {
        func_80029DD8(NO_TARGET);
    }
    c->actor->w10C = a;
    return 2;
}

/* ... all targets. */
s32 func_800B3528(Actor *a) {
    s32 i = 0;
    BattleChar *c;

    while (1) {
        c = func_800309D0(i);
        i++;
        if (c == 0) {
            break;
        }
        c->actor->w10C = a;
    }
    return 1;
}

/* Wait until another one takes this one over. */
s32 func_800B3574(Actor *a) {
    if (a->w10C == 0) {
        return 0;
    }
    a->w10C = 0;
    return 1;
}

/* Copy variable arg[2] of a caster to variable arg[3], ... */
s32 func_800B3594(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_8003099C(arg[1]);
    s32 d, s;

    if (c == 0) {
        func_80029DD8(NO_CASTER2);
    }
    d = arg[3];
    s = arg[2];
    a->vars[d] = c->actor->vars[s];
    return 4;
}

/* ... of a target, ... */
s32 func_800B3614(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800309D0(arg[1]);
    s32 d, s;

    if (c == 0) {
        func_80029DD8(NO_TARGET2);
    }
    d = arg[3];
    s = arg[2];
    a->vars[d] = c->actor->vars[s];
    return 4;
}

/* ... and variable arg[3] to variable arg[2] of a caster, ... */
s32 func_800B3694(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_8003099C(arg[1]);
    s32 d, s;

    if (c == 0) {
        func_80029DD8(NO_CASTER2);
    }
    d = arg[2];
    s = arg[3];
    c->actor->vars[d] = a->vars[s];
    return 4;
}

/* ... of a target. */
s32 func_800B3714(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c = func_800309D0(arg[1]);
    s32 d, s;

    if (c == 0) {
        func_80029DD8(NO_TARGET2);
    }
    d = arg[2];
    s = arg[3];
    c->actor->vars[d] = a->vars[s];
    return 4;
}

/* CallDamTarget: target arg[1] reacts to the hit. */
s32 func_800B3794(Actor *a) {
    BattleChar *caster;
    BattleChar *c;

    if (!D_800D9C70) {
        D_800D9C70 = 1;
        func_800B5710();
    }
    caster = func_800B5550(a);
    if (!caster) {
        func_80029DD8(NOT_FOUND, "kz_CallDamTarget()", D_800A0F00[0]);
    }
    c = func_800309D0(a->args[1]);
    if (!c) {
        func_80029DD8(NOT_FOUND, "kz_CallDamTarget()", D_800A0F00[1]);
    }
    if (a != c->actor) {
        func_8009B0D8(c->actor, caster->hC, 7);
    }
    return 2;
}

/* CallDamTargetAll: all targets do. */
s32 func_800B3860(Actor *a) {
    BattleChar *caster;
    s32 i;
    BattleChar *c;

    if (!D_800D9C70) {
        D_800D9C70 = 1;
        func_800B5710();
    }
    caster = func_800B5550(a);
    if (!caster) {
        func_80029DD8(NOT_FOUND, "kz_CallDamTargetAll()", D_800A0F00[0]);
    }
    for (i = 0; (c = func_800309D0(i)) != 0; i++) {
        if (a != c->actor) {
            func_8009B0D8(c->actor, caster->hC, 7);
        }
    }
    return 1;
}

/* Let a controller rumble. */
void func_800B3914(RumbleTask *t) {
    s16 d;
    s32 m;

    func_8002BB1C(&D_8007E9E8[t->pad], 0, t->force);
    d = t->time;
    if (t->time > D_1F800010) {
        d = D_1F800010;
    }
    m = t->speed * d;
    t->force += m;
    t->time -= D_1F800010;
    if (t->time <= 0) {
        func_8009CA60(t);
    }
}

/* Start it: controller arg[1], force arg[2], arg[3] frames.
 * The force grows to twice arg[2] and then stops; perhaps it was meant to fade away. */
s32 func_800B39B4(Actor *a) {
    s16 *arg = a->args;
    RumbleTask *t = func_8009C9F4(a, func_800B3914);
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
void func_800B3A54(LinkTask *t) {
    VECTOR b;
    VECTOR a;

    func_8009789C(t->other, t->otherBone, &a);
    t->dx = a.vx - (t->other->pos.vx >> 12);
    t->dy = a.vy - (t->other->pos.vy >> 12);
    t->dz = a.vz - (t->other->pos.vz >> 12);
    func_8009789C(t->actor, t->bone, &b);
    t->other->pos.vx = (b.vx - t->dx) << 12;
    t->other->pos.vy = (b.vy - t->dy) << 12;
    t->other->pos.vz = (b.vz - t->dz) << 12;
    if (t->time != 0) {
        t->time -= D_1F800010;
        if (t->time <= 0) {
            func_8009CA60(t);
        }
    }
}

/* LinkEid: arg[1], arg[2]: which character; [3]: bone of this one; [4]: of the other; [5] to [7]:
 * not used later; [8]: frames, 0: no end. */
s32 func_800B3B64(Actor *a) {
    VECTOR v;
    s32 unused[4];
    s16 *arg = a->args;
    LinkTask *t, *next;
    BattleChar *c;
    Actor *other;

    t = 0;
    while ((t = func_8009CB34(t, func_800B3A54)) != 0) {
        if (t->actor == a) {
            next = (LinkTask *)t->prev;
            func_8009CA60(t);
        } else {
            next = (LinkTask *)t->next;
        }
        t = next;
    }
    getCasterOrTarget(c, arg);
    if (c == 0) {
        func_80029DD8(NOT_FOUND, "kz_LinkEid()", D_800A0F00[arg[1]]);
    }
    other = c->actor;
    func_8009789C(other, arg[4], &v);
    t = func_8009C9F4(a, func_800B3A54);
    t->actor = a;
    t->other = other;
    t->bone = arg[3];
    t->otherBone = arg[4];
    t->h1A = arg[5];
    t->h1C = arg[6];
    t->h1E = arg[7];
    t->dx = v.vx - (other->pos.vx >> 12);
    t->dy = v.vy - (other->pos.vy >> 12);
    t->dz = v.vz - (other->pos.vz >> 12);
    t->time = arg[8];
    return 9;
}

/* First picture for blending, ... */
s32 func_800B3D0C(Actor *a) {
    s16 *arg = a->args;

    D_800D9B20.x = arg[1];
    D_800D9B20.y = arg[2];
    D_800D9B20.w = arg[3];
    D_800D9B20.h = arg[4];
    return 5;
}

/* ... second ... */
s32 func_800B3D4C(Actor *a) {
    s16 *arg = a->args;

    D_800D9B28.x = arg[1];
    D_800D9B28.y = arg[2];
    D_800D9B28.w = arg[3];
    D_800D9B28.h = arg[4];
    return 5;
}

/* TimRectTo: ... and where the result goes: arg[3] is the place in the texture of a character,
 * a byte each for x and y. */
s32 func_800B3D8C(Actor *a) {
    s16 *arg = a->args;
    BattleChar *c;
    s16 r[2];

    getCasterOrTarget(c, arg);
    if (!c) {
        func_80029DD8(NOT_FOUND, "kz_TimRectTo()", D_800A0F00[arg[1]]);
    }
    func_80095A50(c->actor, &r[0], &r[1]);
    D_800D9B30.vx = ((u8 *)arg)[6] + r[0];
    D_800D9B30.vy = ((u8 *)arg)[7] + r[1];
    return 4;
}
