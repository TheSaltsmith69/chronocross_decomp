#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_CREATE = 0x180,   /* s TASKNO, s LINENUM, s PASTEELEM, s DUMMY */
    EFC_CTRL = 0x181,     /* s TASKNO, s GRAVITY, s LENGTH, s MODE, s PASTEELEM, s FLAG */
};

typedef struct {
    SVECTOR p;
    SVECTOR v;
} Pt;
typedef struct {
    s32 point, time, duration, gap, gravity, how;
    SVECTOR pos;
    s32 vx, vy, vz, pad2C, active, accel;
    Pt trail[0x3C];
} Part;
typedef struct {
    s32 next, name, flags, data;
} Ch;
typedef struct {
    u32 a : 6;
    u32 b : 1;
    u32 c : 1;
    u32 d : 24;
} Bf;
typedef struct {
    s32 file, step;
    Ch *data;             /* 0x08 */
} Hn;
typedef struct {
    u8 pad0[0x3];
    u8 len, r0, g0, b0, code;
    s32 xy0;
    u8 r1, g1, b1, p1;
    s32 xy1;
} Ln;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    u32 c;
} Dm;

extern s32 gDepthShift;
extern u8 gActorMemName[];
extern u8 gMotionMemName[];
extern u8 gEffectCommands[];
extern s32 gEffectTime;
extern s32 gChainGap; /* distance between two points of a chain */
extern VECTOR gUnusedChainEnd; /* only set */
extern Actor *gCasterActor;
extern Actor *gTargetActors[];
extern s32 gTargetCount;
extern BattleChar *gWho; /* the character being worked on */
extern s32 gShootTime;
extern s32 gShootFrames;
extern Part gChains[];
extern s32 gChainCounts[]; /* chains of each task */
extern SVECTOR gChainTarget; /* always 0 */
extern VECTOR gShootSpeed;
s32 RotTransPers(Pt *, s32 *, s32 *, s32 *);
void resourceUse(Ch *);
void resourceMake(Ch *);

void chainStart(EffectMsg *eff);
void commandCtrl(EffectMsg *msg);
void actorLoadTask(Hn *p);
void programStart(void);
void chainClear(u8 *parts);
s32 chainLengthPrev(Pt *nodes, s32 n);
s32 chainLengthNext(Pt *parts, s32 i);
s32 chainTooLong(Pt *parts, s32 limit, s32 i);
s32 chainPullToPrev(Pt *nodes, s32 len, s32 i);
void chainPullToNext(Pt *nodes, s32 len, s32 i);
void chainStep(Pt *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainStepShort(Pt *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainFollow(SVECTOR *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainSwing(Pt *pts, s32 gap, s32 gravity, SVECTOR *anchor);
void chainDrop(Pt *a, s32 b, s32 c, SVECTOR *d);
void chainShoot(Pt *a, s32 b, s32 c, SVECTOR *d);
void chainDraw(Pt *a, s32 *ot);
void chainPlace(s32 slot, MATRIX *place);
void chainLaunch(s32 slot);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_CREATE/EFC_CTRL run the effects, others go to the
 * default handler. Modes 0, 1, EFC_CREATE and EFC_CTRL return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case EFC_CREATE:
        chainStart(msg);
        break;
    case EFC_CTRL:
        commandCtrl(msg);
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

/* Set up the particle group named by the effect's slot: record its count, fetch the
 * camera, build the group matrix, then reset and place each of its particles. */
void chainStart(EffectMsg *eff) {
    MATRIX m;
    s32 slot;
    Actor *cam;
    BattleChar *caster;
    s32 i;

    slot = eff->h[4];
    gChainCounts[slot] = eff->h[5];
    caster = lookupCaster(0);
    cam = caster->actor;
    gWho = caster;
    actorBoneMatrices(cam);
    actorWorldMatrices(cam);
    actorGetPointPos(cam, gChains[slot].point, (VECTOR *)&m);
    for (i = 0; i < gChainCounts[slot]; i++) {
        Part *pt = &gChains[slot * 6 + i];
        pt->time = 0;
        pt->duration = eff->h[2];
        pt->gap = 0;
        pt->gravity = 0;
        pt->how = 0;
        pt->point = eff->h[6];
        chainPlace(slot * 6 + i, &m);
    }
}

/* Command CTRL: change the chains of one group (gap between the points, gravity, the point of the caster where they
 * hang and how they move). When they are to shoot, also work out the speed that brings the end to the target in time.
 * */
void commandCtrl(EffectMsg *msg) {
    VECTOR a;
    VECTOR d;
    SVECTOR b;
    VECTOR c;
    s32 k = msg->h[4];
    s32 i;
    for (i = 0; i < gChainCounts[k]; i++) {
        s32 n = (k * 6) + i;
        if (msg->h[6] > 0) {
            if (msg) {
                gChains[n].gap = msg->h[6];
            } else {
                gChains[n].gap = msg->h[6];
            }
        }
        gChains[n].gravity = msg->h[5] - (rand() % 20);
        gChains[n].point = msg->h[8];
        gChains[n].how = msg->h[7];
    }

    gShootTime = 0;
    gShootFrames = msg->h[2];
    if (msg->h[7] == 1) {
        gWho = lookupCaster(-1);
        actorGetPointPos(gWho->actor, 0x10, &a);
        b = gChains[0].trail[0].p;
        gShootSpeed.vx = a.vx - b.vx;
        gShootSpeed.vy = a.vy - b.vy;
        gShootSpeed.vz = a.vz - b.vz;
        gShootSpeed.vx /= gShootFrames;
        gShootSpeed.vy /= gShootFrames;
        gShootSpeed.vz /= gShootFrames;
        gWho = lookupCaster(0);
        actorGetPointPos(gWho->actor, msg->h[8], &c);
        d.vx = a.vx - c.vx;
        d.vy = a.vy - c.vy;
        d.vz = a.vz - c.vz;
    }
}

/* Task: load the actor of the effect in the background: first its pictures, then the actor itself. When it is there,
 * let it, the casters and the targets play their scripts and start the script of the effect. */
void actorLoadTask(Hn *p) {
    Ch *q;
    Actor *actor;
    BattleChar *who;
    s32 n, i, fl;

    if (filesLoading() == 0) {
        if (p->step == 0) {
            if (gWho->hitKind != 2) {
                imagesLoad(p->data, 1, 0x1C0, 0x100, 1, 0x100, 0xEE);
                DrawSync(0);
            }
            memFree(p->data);
            p->step++;
            fileSetDirectory(0xE);
            n = fileSize(p->file + 3);
            memNameNext(gActorMemName);
            p->data = memAlloc(n + 0x10, 1, 6);
            fileLoad(p->file + 3, p->data + 1, 0);
        } else {
            q = p->data;
            memClear(q, 0x10);
            resourceInit((Resource *)q);
            ((Bf *)&q->flags)->a = 0xB;
            q->name = 0x30746361;
            ((Bf *)&q->flags)->c = 1;
            resourceAdd((Resource *)q, gEffectFile);
            q->data = (s32)(q + 1);
            resourceUse(q);
            resourceMake(q);
            q = (Ch *)resourceFind(0x14, 0x30746361);
            if (q != 0) {
                actor = resourceData((Resource *)q);
                actor->flags |= 1;
                q = (Ch *)resourceFind(0x1A, 0x30746361);
                if (q != 0) {
                    scriptSetMore(actor, resourceData((Resource *)q));
                    scriptStart(actor, 0x80, 0);
                }
            }
            effectScriptStart();
            q = (Ch *)resourceFind(0x1A, 0x6E69616D);
            if (q != 0) {
                i = 0;
                while ((who = lookupCaster(i)) != 0) {
                    who->motion = 0x80;
                    scriptSetMore(who->actor, resourceData((Resource *)q));
                    scriptStart(who->actor, who->motion, who->partner);
                    i++;
                }
                i = 0;
                while ((who = lookupTarget(i)) != 0) {
                    who->motion = 0x80;
                    scriptSetMore(who->actor, resourceData((Resource *)q));
                    i++;
                }
            }
            timelineStartByName(0x656E696C);
            taskFree(p);
            semaphoreDown();
            gWho = lookupCaster(0);
            if (gWho->hitKind == 2) {
                timelineStartByName(0x3273696D);
            }
        }
    }
}

/* Start: begin to load the actor of the effect, remember the caster and the targets, no chains yet. */
void programStart(void) {
    Hn *t;
    s32 n, i;

    taskEndAllOf(actorLoadTask);
    t = taskAllocMust(0xC, actorLoadTask);
    t->step = 0;
    t->file = *(s16 *)((u8 *)((BattleChar *(*)())lookupAction)() + 0x2) * 3;
    fileSetDirectory(0xE);
    semaphoreUp();
    n = fileSize(t->file + 2);
    memNameNext(gMotionMemName);
    t->data = memAlloc(n, 1, 6);
    fileLoad(t->file + 2, t->data, 0);
    toolsAddCommands(gEffectCommands);
    i = 0;
    gEffectTime = 0;
    gWho = lookupCaster(0);
    gCasterActor = gWho->actor;
    while ((gWho = lookupTarget(i)) != 0) {
        gTargetActors[i] = gWho->actor;
        i++;
    }
    gTargetCount = i;
    for (i = 0x13; i >= 0; i--) {
        gChainCounts[i] = 0;
    }
}

/* Set all 60 points of the chain and their speeds to 0. */
void chainClear(u8 *parts) {
    s32 i;
    u8 *unused;
    i = 0;
    do {
        *((s16 *) ((parts) + i * 0x10)) = 0;
        *((s16 *) (((parts) + i * 0x10) + 2)) = 0;
        *((s16 *) (((parts) + i * 0x10) + 4)) = 0;
        *((s16 *) (((parts) + i * 0x10) + 8)) = 0;
        *((s16 *) (((parts) + i * 0x10) + 0xA)) = 0;
        *((s16 *) (((parts) + i * 0x10) + 0xC)) = 0;
        i += 1;
    } while (i < 0x3C);
}

/* Squared length of the segment from node N-1 to node N; -1 for the first node. */
s32 chainLengthPrev(Pt *nodes, s32 n) {
    SVECTOR d;

    if (n == 0) {
        return -1;
    }
    d.vx = nodes[n - 1].p.vx - nodes[n].p.vx;
    d.vy = nodes[n - 1].p.vy - nodes[n].p.vy;
    d.vz = nodes[n - 1].p.vz - nodes[n].p.vz;
    return d.vx * d.vx + d.vy * d.vy + d.vz * d.vz;
}

/* Squared length of the link between point n and point n + 1. */
s32 chainLengthNext(Pt *parts, s32 i) {
    s16 d[4];
    u8 *part;

    part = (u8 *)(i * 16 + (s32)parts);
    parts = (Pt *)(part + 0x10);
    d[0] = (u16)parts->p.vx - *(u16 *)part;
    d[1] = (u16)parts->p.vy - *(u16 *)(part + 2);
    d[2] = (u16)parts->p.vz - *(u16 *)(part + 4);
    return d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
}

/* Is the link before point i at least limit long (squared)? */
s32 chainTooLong(Pt *parts, s32 limit, s32 i) {
    if (i == 0) {
        return -1;
    }
    return chainLengthPrev(parts, i) >= limit;
}

/* Pulls node i to exactly `len` away from node i - 1, along the line between them; -1 for the
   first node (otherwise no return value, as in the original). */
s32 chainPullToPrev(Pt *nodes, s32 len, s32 i) {
    SVECTOR b;
    SVECTOR a;
    SVECTOR d;
    s32 scale;

    if (i == 0) {
        return -1;
    }
    a = nodes[i].p;
    b = nodes[i - 1].p;
    d.vx = a.vx - b.vx;
    d.vy = a.vy - b.vy;
    d.vz = a.vz - b.vz;
    scale = (len << 12) / SquareRoot0(chainLengthPrev(nodes, i));
    d.vx = (d.vx * scale) >> 12;
    d.vy = (d.vy * scale) >> 12;
    d.vz = (d.vz * scale) >> 12;
    nodes[i].p.vx = b.vx + d.vx;
    nodes[i].p.vy = b.vy + d.vy;
    nodes[i].p.vz = b.vz + d.vz;
}

/* Pulls node i to exactly `len` away from node i + 1, along the line between them. */
void chainPullToNext(Pt *nodes, s32 len, s32 i) {
    SVECTOR b;
    SVECTOR a;
    SVECTOR d;
    s32 scale;

    a = nodes[i].p;
    b = nodes[i + 1].p;
    d.vx = a.vx - b.vx;
    d.vy = a.vy - b.vy;
    d.vz = a.vz - b.vz;
    scale = (len << 12) / SquareRoot0(chainLengthNext(nodes, i));
    d.vx = (d.vx * scale) >> 12;
    d.vy = (d.vy * scale) >> 12;
    d.vz = (d.vz * scale) >> 12;
    nodes[i].p.vx = b.vx + d.vx;
    nodes[i].p.vy = b.vy + d.vy;
    nodes[i].p.vz = b.vz + d.vz;
}

/* Particle step: head snaps to ORIGIN, the rest move by their velocity plus gravity, then update. */
void chainStep(Pt *parts, s32 gap, s32 gravity, SVECTOR *origin) {
    SVECTOR d;
    s32 i;

    d.vx = gChainTarget.vx - origin->vx;
    d.vy = gChainTarget.vy - origin->vy;
    d.vz = gChainTarget.vz - origin->vz;
    parts->p = *origin;
    for (i = 1; i < 0x3C; i++) {
        parts[i].p.vy += gravity * gFrames;
        parts[i].p.vx += parts[i].v.vx;
        parts[i].p.vy += parts[i].v.vy;
        parts[i].p.vz += parts[i].v.vz;
        chainPullToPrev(parts, gap, i);
    }
}

/* Particle step: head snaps to ORIGIN, the rest move by their velocity plus gravity, then update. */
void chainStepShort(Pt *parts, s32 gap, s32 gravity, SVECTOR *origin) {
    SVECTOR d;
    s32 i;

    d.vx = gChainTarget.vx - origin->vx;
    d.vy = gChainTarget.vy - origin->vy;
    d.vz = gChainTarget.vz - origin->vz;
    parts->p = *origin;
    for (i = 1; i < 0x3B; i++) {
        parts[i].p.vy += gravity * gFrames;
        parts[i].p.vx += parts[i].v.vx;
        parts[i].p.vy += parts[i].v.vy;
        parts[i].p.vz += parts[i].v.vz;
        chainPullToPrev(parts, gap, i);
    }
}

/* Particle trail: particles 58..1 follow the one before them, then the head moves to ORIGIN. */
void chainFollow(SVECTOR *parts, s32 gap, s32 gravity, SVECTOR *origin) {
    SVECTOR d;
    s32 i;

    d.vx = gChainTarget.vx - origin->vx;
    d.vy = gChainTarget.vy - origin->vy;
    d.vz = gChainTarget.vz - origin->vz;
    for (i = 0x3A; i > 0; i--) {
        chainPullToNext((Pt *)parts, gap, i);
    }
    *parts = *origin;
}

/* Step the rope: integrate each point (gravity on Y), let chainPullToNext apply the
 * link constraints, recompute velocities from the move, then pin the end point. */
void chainSwing(Pt *pts, s32 gap, s32 gravity, SVECTOR *anchor) {
    SVECTOR d;
    SVECTOR old;
    Pt *p;
    s32 i;
    s16 dt;
    s32 dx, dy, vy, dz;
    u16 g;

    d.vx = gChainTarget.vx - anchor->vx;
    d.vy = gChainTarget.vy - anchor->vy;
    d.vz = gChainTarget.vz - anchor->vz;
    for (i = 58; i >= 0; i--) {
        p = &pts[i];
        old = p->p;
        dy = gravity * gFrames;
        g = gFrames;
        dx = (u16)p->v.vx * g;
        dz = (u16)p->v.vz * g;
        vy = (u16)p->v.vy * g;
        p->p.vy += dy;
        p->p.vx += dx;
        p->p.vz += dz;
        p->p.vy += vy;
        chainPullToNext(pts, gap, i);
        dt = gFrames;
        if (dt != 0) {
            p->v.vx = (p->p.vx - old.vx) / dt >> 1;
            p->v.vy = (p->p.vy - old.vy) / dt >> 1;
            p->v.vz = (p->p.vz - old.vz) / dt >> 1;
        }
    }
    pts[59].p = *anchor;
}

/* Let a chain fall: gravity (ten times as much for the first point), and no point goes below the ground. */
void chainDrop(Pt *a, s32 b, s32 c, SVECTOR *d) {
    SVECTOR v;
    SVECTOR o;
    s32 i;

    v.vx = gChainTarget.vx - d->vx;
    v.vy = gChainTarget.vy - d->vy;
    v.vz = gChainTarget.vz - d->vz;
    for (i = 0x3A; i >= 0; i--) {
        o = a[i].p;
        if (i == 0) {
            a->p.vy += c * gFrames * 10;
        } else {
            a[i].p.vy += c * gFrames;
        }
        a[i].p.vx += a[i].v.vx * gFrames;
        a[i].p.vy += a[i].v.vy * gFrames;
        a[i].p.vz += a[i].v.vz * gFrames;
        if (a[i].p.vy >= 0) {
            a[i].p.vy = 0;
        }
        chainPullToNext(a, b, i);
        if (gFrames != 0) {
            if (i != 0) {
                a[i].v.vx = (a[i].p.vx - o.vx) / gFrames >> 1;
                a[i].v.vy = (a[i].p.vy - o.vy) / gFrames >> 1;
                a[i].v.vz = (a[i].p.vz - o.vz) / gFrames >> 1;
            } else {
                a->v.vx = (a->p.vx - o.vx) / gFrames * 3 >> 2;
                a->v.vy = (a->p.vy - o.vy) / gFrames * 3 >> 2;
                a->v.vz = (a->p.vz - o.vz) / gFrames * 3 >> 2;
            }
        }
    }
    a[0x3B].p = *d;
    for (i = 1; i < 0x3A; i++) {
        chainPullToPrev(a, b, i);
    }
}

/* Move a chain whose end flies to the target: until the time is up the first point moves on in a straight line, then
 * it sticks to the target. The points between follow, first from the front, then from the back. */
void chainShoot(Pt *a, s32 b, s32 c, SVECTOR *d) {
    VECTOR q;
    SVECTOR o;
    s32 i;

    a[0x3B].p = *d;
    if (gShootTime < gShootFrames) {
        a->p.vy += gShootSpeed.vy * gFrames;
        a->p.vx += gShootSpeed.vx * gFrames;
        a->p.vz += gShootSpeed.vz * gFrames;
    } else {
        gWho = lookupCaster(-1);
        actorGetPointPos(gWho->actor, 0x10, &q);
        a->p.vx = q.vx;
        a->p.vy = q.vy;
        a->p.vz = q.vz;
    }
    for (i = 1; i < 0x3A; i++) {
        o = a[i].p;
        a[i].p.vy += c * gFrames;
        a[i].p.vx += a[i].v.vx * gFrames;
        a[i].p.vz += a[i].v.vz * gFrames;
        a[i].p.vy += a[i].v.vy * gFrames;
        chainPullToPrev(a, b, i);
        if (gFrames != 0) {
            a[i].v.vx = (a[i].p.vx - o.vx) / gFrames >> 1;
            a[i].v.vy = (a[i].p.vy - o.vy) / gFrames >> 1;
            a[i].v.vz = (a[i].p.vz - o.vz) / gFrames >> 1;
        }
    }
    for (i = 0x3A; i > 0; i--) {
        o = a[i].p;
        a[i].p.vy += c * gFrames;
        a[i].p.vx += a[i].v.vx * gFrames;
        a[i].p.vz += a[i].v.vz * gFrames;
        a[i].p.vy += a[i].v.vy * gFrames;
        chainPullToNext(a, b, i);
    }
}

#define gPacket (sp->script)

/* Draw the chain as lines with a brightness that flickers. */
void chainDraw(Pt *a, s32 *ot) {
    s32 p, flag;
    s32 dir, cnt, i, mx;
    ParticleGen *sp;
    u32 v, old, z;
    Ln *l;
    Dm *d;

    cnt = 0;
    dir = 1;
    v = (rand() % 10) * 10 + 0x300;
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    mx = 12;
    i = 0;
    sp = (ParticleGen *)0x1F800000;
    for (; i < 0x3B; i++, cnt++) {
        old = v;
        if (dir) {
            v -= 0x15;
        } else {
            v += 0x15;
        }
        if (cnt > mx) {
            if (dir == 0) {
                dir = 1;
            } else {
                dir = 0;
            }
            cnt = 0;
        }
        l = (Ln *)gPacket;
        gPacket = (u8 *)(l + 1);
        z = (u32)(RotTransPers(&a[i], &l->xy0, &p, &flag) + RotTransPers(&a[i + 1], &l->xy1, &p, &flag)) >> 1;
        z >>= gDepthShift;
        l->len = 4;
        l->code = 0x50;
        l->r0 = old >> 4;
        l->g0 = old >> 4;
        l->b0 = old >> 4;
        l->r1 = v >> 4;
        l->g1 = v >> 4;
        l->b1 = v >> 4;
        SetSemiTrans(l, 3);
        AddPrim(&ot[z], l);
        d = (Dm *)gPacket;
        gPacket = (u8 *)(d + 1);
        d->len = 1;
        d->c = 0xE1000220;
        AddPrim(&ot[z], d);
    }
}

/* Put all 60 points of a chain at one place. */
void chainPlace(s32 slot, MATRIX *place) {
    s32 i;
    Part *base;
    s32 offset;
    u8 *part;

    i = 0;
    base = gChains;
    offset = slot * 0x3F8;
    do {
        part = (u8 *)offset + (s32)base;
        *(u16 *)(part + 0x38) = place->m[0][0];
        *(u16 *)(part + 0x3A) = place->m[0][2];
        *(u16 *)(part + 0x3C) = place->m[1][1];
        *(s16 *)(part + 0x40) = 0;
        *(s16 *)(part + 0x42) = 0;
        *(s16 *)(part + 0x44) = 0;
        offset += 0x10;
        i++;
    } while (i < 0x3C);
}

/* Launch beam `slot`: start at joint 7 of model gCasterActor, aim at joint 16 of the
 * slot's model over 700 steps, fill its trail with the start point and set its life. */
void chainLaunch(s32 slot) {
    SVECTOR to;
    SVECTOR from;
    u8 unused[24];
    VECTOR v;
    s32 dx, dy, dz;
    s32 dist;
    s32 i;

    actorBoneMatrices(gTargetActors[slot]);
    actorWorldMatrices(gTargetActors[slot]);
    actorGetPointPos(gTargetActors[slot], 16, &v);
    to.vx = v.vx;
    to.vy = v.vy;
    to.vz = v.vz;
    actorBoneMatrices(gCasterActor);
    actorWorldMatrices(gCasterActor);
    actorGetPointPos(gCasterActor, 7, &v);
    from.vx = v.vx;
    from.vy = v.vy;
    from.vz = v.vz;
    gChains[slot].vx = ((to.vx - from.vx) << 12) / 700;
    gChains[slot].vy = ((to.vy - from.vy) << 12) / 700;
    gChains[slot].vz = ((to.vz - from.vz) << 12) / 700;
    gChains[slot].pos = from;
    dx = to.vx - from.vx;
    dy = to.vy - from.vy;
    dz = to.vz - from.vz;
    dist = SquareRoot0(dx * dx + dy * dy + dz * dz);
    gChainGap = dist / 120;
    for (i = 0; i < 60; i++) {
        gChains[slot].trail[i].p = from;
    }
    gChains[slot].time = 0;
    gChains[slot].active = 1;
    gChains[slot].accel = (dist - 100) / 10000;
}

/* Every frame: move and draw the chains that hang from the caster or shoot at the target. */
void programFrame(void) {
    SVECTOR v;
    u8 pad[16];
    VECTOR q;
    Actor *actor;
    BattleChar *caster;
    s32 i, j;

    gEffectTime += gFrames;
    caster = lookupCaster(-1);
    gWho = caster;
    if (caster != 0) {
        actor = caster->actor;
        if (actor->flags != 0) {
            actorUpdateMotion(actor);
            actorBoneMatrices(actor);
            actorWorldMatrices(actor);
            actorGetBox(actor, &actor->min, &actor->max);
        }
    }
    gWho = lookupCaster(0);
    if (gWho->hitKind == 2) {
        actor->flags = 1;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < gChainCounts[i]; j++) {
            s32 k = i * 6 + j;
            gChains[k].time += gFrames;
            if (gChains[k].time > gChains[k].duration) {
                gChainCounts[i] = 0;
            }
            actorBoneMatrices(gCasterActor);
            actorWorldMatrices(gCasterActor);
            actorGetPointPos(gCasterActor, gChains[k].point, &q);
            v.vx = q.vx;
            v.vy = q.vy;
            v.vz = q.vz;
            switch (gChains[k].how) {
            case 0:
                chainSwing(gChains[k].trail, gChains[k].gap, gChains[k].gravity, &v);
                break;
            case 1:
                gShootTime += gFrames;
                chainShoot(gChains[k].trail, gChains[k].gap, gChains[k].gravity, &v);
                break;
            }
            chainDraw(gChains[k].trail, (s32 *)gOt);
        }
    }
    if (gFrames != 0) {
        gUnusedChainEnd = q;
    }
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
