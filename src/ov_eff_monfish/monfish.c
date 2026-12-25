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
} ChainPoint;
typedef struct {
    s32 point, time, duration, gap, gravity, how;
    SVECTOR pos;
    s32 vx, vy, vz, pad2C, active, accel;
    ChainPoint trail[0x3C];
} Chain;
typedef struct {
    u8 pad0[0x3];
    u8 len, r0, g0, b0, code;
    s32 xy0;
    u8 r1, g1, b1, p1;
    s32 xy1;
} LineG2;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    u32 c;
} DrawModePacket;

extern s32 gDepthShift;
extern u8 gEffectCommands[];
extern s32 gEffectTime;
extern s32 gChainGap; /* distance between two points of a chain */
extern VECTOR gUnusedChainEnd; /* only set */
extern Actor *gCasterActor;
extern s32 gTargetActors[];
extern s32 gTargetCount;
extern BattleChar *gWho; /* the character being worked on */
extern s32 gShootTime;
extern s32 gShootFrames;
extern Chain gChains[];
extern s32 gChainCounts[]; /* chains of each task */
extern SVECTOR gChainTarget; /* always 0 */
extern VECTOR gShootSpeed;
s32 RotTransPers(VECTOR *, s32 *, s32 *, s32 *);
void chainShoot(ChainPoint *, s32, s32, SVECTOR *);

void chainStart(EffectMsg *eff);
void commandCtrl(EffectMsg *msg);
void programStart(void);
void chainClear(u8 *parts);
s32 chainLengthPrev(ChainPoint *nodes, s32 n);
s32 chainLengthNext(ChainPoint *parts, s32 i);
s32 chainTooLong(ChainPoint *parts, s32 limit, s32 i);
s32 chainPullToPrev(ChainPoint *nodes, s32 len, s32 i);
void chainPullToNext(ChainPoint *nodes, s32 len, s32 i);
void chainStep(ChainPoint *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainStepShort(ChainPoint *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainFollow(SVECTOR *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainSwing(ChainPoint *pts, s32 gap, s32 gravity, SVECTOR *anchor);
void chainSwing2(ChainPoint *pts, s32 gap, s32 gravity, SVECTOR *anchor);
void chainDraw(VECTOR *points, s32 *ot);
void chainPlace(s32 slot, VECTOR *place);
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
    MATRIX matrix;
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
    actorGetPointPos(cam, gChains[slot].point, (VECTOR *)&matrix);
    for (i = 0; i < gChainCounts[slot]; i++) {
        Chain *chain = &gChains[slot * 6 + i];
        chain->time = 0;
        chain->duration = eff->h[2];
        chain->gap = 0;
        chain->gravity = 0;
        chain->how = 0;
        chain->point = eff->h[6];
        chainPlace(slot * 6 + i, (VECTOR *)&matrix);
    }
}

/* Command CTRL: change the chains of one group (gap between the points, gravity, the point of the caster where they
 * hang and how they move). When they are to shoot, also work out the speed that brings the end to the target in time.
 * */
void commandCtrl(EffectMsg *msg) {
    VECTOR v;
    VECTOR delta;
    SVECTOR start;
    VECTOR w;
    s32 k, i, n;

    n = msg->h[4];
    for (i = 0; i < gChainCounts[n]; i++) {
        k = n * 6 + i;
        if (msg->h[6] > 0) {
            gChains[k].gap = msg->h[6];
        }
        gChains[k].gravity = msg->h[5] - rand() % 20;
        gChains[k].point = msg->h[8];
        do {
            do {
                do {
                    gChains[k].how = msg->h[7];
                } while (0);
            } while (0);
        } while (0);
    }
    gShootTime = 0;
    gShootFrames = *(s16 *)&msg->u[2];
    if (msg->h[7] == 1) {
        gWho = lookupTarget(0);
        actorGetPointPos(gWho->actor, 0x10, &v);
        start = gChains[0].trail[0].p;
        gShootSpeed.vx = v.vx - start.vx;
        gShootSpeed.vy = v.vy - start.vy;
        gShootSpeed.vz = v.vz - start.vz;
        gShootSpeed.vx /= gShootFrames;
        gShootSpeed.vy /= gShootFrames;
        gShootSpeed.vz /= gShootFrames;
        gWho = lookupCaster(0);
        actorGetPointPos(gWho->actor, msg->h[8], &w);
        delta.vx = v.vx - w.vx;
        delta.vy = v.vy - w.vy;
        delta.vz = v.vz - w.vz;
        gChains[0].gap = (SquareRoot0(delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz) + 400) / 60;
    }
}

/* Start: remember the caster and the targets, no chains yet; add the commands and start the scripts. */
void programStart(void) {
    s32 i;
    BattleChar *caster, *casterAgain;
    gEffectTime = 0;
    caster = lookupCaster(0);
    gWho = caster;
    gCasterActor = caster->actor;
    i = 0;
    while ((gWho = lookupTarget(i)) != 0) {
        gTargetActors[i] = (s32)gWho->actor;
        i++;
    }
    gTargetCount = i;
    for (i = 0x13; i >= 0; i--) {
        gChainCounts[i] = 0;
    }
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    casterAgain = lookupCaster(0);
    gWho = casterAgain;
    casterAgain->motion = 0x80;
    scriptStart(casterAgain->actor, 0x80, casterAgain->partner);
}

/* Set all 60 points of the chain and their speeds to 0. */
void chainClear(u8 *parts) {
    s32 i;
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
s32 chainLengthPrev(ChainPoint *nodes, s32 n) {
    SVECTOR way;

    if (n == 0) {
        return -1;
    }
    way.vx = nodes[n - 1].p.vx - nodes[n].p.vx;
    way.vy = nodes[n - 1].p.vy - nodes[n].p.vy;
    way.vz = nodes[n - 1].p.vz - nodes[n].p.vz;
    return way.vx * way.vx + way.vy * way.vy + way.vz * way.vz;
}

/* Squared length of the link between point n and point n + 1. */
s32 chainLengthNext(ChainPoint *parts, s32 i) {
    s16 way[4];

    way[0] = parts[i + 1].p.vx - parts[i].p.vx;
    way[1] = parts[i + 1].p.vy - parts[i].p.vy;
    way[2] = parts[i + 1].p.vz - parts[i].p.vz;
    return way[0] * way[0] + way[1] * way[1] + way[2] * way[2];
}

/* Is the link before point i at least limit long (squared)? */
s32 chainTooLong(ChainPoint *parts, s32 limit, s32 i) {
    if (i == 0) {
        return -1;
    }
    return chainLengthPrev(parts, i) >= limit;
}

/* Pulls node i to exactly `len` away from node i - 1, along the line between them; -1 for the
   first node (otherwise no return value, as in the original). */
s32 chainPullToPrev(ChainPoint *nodes, s32 len, s32 i) {
    SVECTOR b;
    SVECTOR ownPos;
    SVECTOR way;
    s32 scale;

    if (i == 0) {
        return -1;
    }
    ownPos = nodes[i].p;
    b = nodes[i - 1].p;
    way.vx = ownPos.vx - b.vx;
    way.vy = ownPos.vy - b.vy;
    way.vz = ownPos.vz - b.vz;
    scale = (len << 12) / SquareRoot0(chainLengthPrev(nodes, i));
    way.vx = (way.vx * scale) >> 12;
    way.vy = (way.vy * scale) >> 12;
    way.vz = (way.vz * scale) >> 12;
    nodes[i].p.vx = b.vx + way.vx;
    nodes[i].p.vy = b.vy + way.vy;
    nodes[i].p.vz = b.vz + way.vz;
}

/* Pulls node i to exactly `len` away from node i + 1, along the line between them. */
void chainPullToNext(ChainPoint *nodes, s32 len, s32 i) {
    SVECTOR b;
    SVECTOR ownPos;
    SVECTOR way;
    s32 scale;

    ownPos = nodes[i].p;
    b = nodes[i + 1].p;
    way.vx = ownPos.vx - b.vx;
    way.vy = ownPos.vy - b.vy;
    way.vz = ownPos.vz - b.vz;
    scale = (len << 12) / SquareRoot0(chainLengthNext(nodes, i));
    way.vx = (way.vx * scale) >> 12;
    way.vy = (way.vy * scale) >> 12;
    way.vz = (way.vz * scale) >> 12;
    nodes[i].p.vx = b.vx + way.vx;
    nodes[i].p.vy = b.vy + way.vy;
    nodes[i].p.vz = b.vz + way.vz;
}

/* Particle step: head snaps to ORIGIN, the rest move by their velocity plus gravity, then update. */
void chainStep(ChainPoint *parts, s32 gap, s32 gravity, SVECTOR *origin) {
    SVECTOR delta;
    s32 i;

    delta.vx = gChainTarget.vx - origin->vx;
    delta.vy = gChainTarget.vy - origin->vy;
    delta.vz = gChainTarget.vz - origin->vz;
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
void chainStepShort(ChainPoint *parts, s32 gap, s32 gravity, SVECTOR *origin) {
    SVECTOR delta;
    s32 i;

    delta.vx = gChainTarget.vx - origin->vx;
    delta.vy = gChainTarget.vy - origin->vy;
    delta.vz = gChainTarget.vz - origin->vz;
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
    SVECTOR delta;
    s32 i;

    delta.vx = gChainTarget.vx - origin->vx;
    delta.vy = gChainTarget.vy - origin->vy;
    delta.vz = gChainTarget.vz - origin->vz;
    for (i = 0x3A; i > 0; i--) {
        chainPullToNext((ChainPoint *)parts, gap, i);
    }
    *parts = *origin;
}

/* Step the rope: integrate each point (gravity on Y), let chainPullToNext apply the
 * link constraints, recompute velocities from the move, then pin the end point. */
void chainSwing(ChainPoint *pts, s32 gap, s32 gravity, SVECTOR *anchor) {
    SVECTOR delta;
    SVECTOR old;
    ChainPoint *point;
    s32 i;
    s16 frames;
    s32 dx, dy, speedY, dz;
    u16 g;

    delta.vx = gChainTarget.vx - anchor->vx;
    delta.vy = gChainTarget.vy - anchor->vy;
    delta.vz = gChainTarget.vz - anchor->vz;
    for (i = 58; i >= 0; i--) {
        point = &pts[i];
        old = point->p;
        dy = gravity * gFrames;
        g = gFrames;
        dx = (u16)point->v.vx * g;
        dz = (u16)point->v.vz * g;
        speedY = (u16)point->v.vy * g;
        point->p.vy += dy;
        point->p.vx += dx;
        point->p.vz += dz;
        point->p.vy += speedY;
        chainPullToNext(pts, gap, i);
        frames = gFrames;
        if (frames != 0) {
            point->v.vx = (point->p.vx - old.vx) / frames >> 1;
            point->v.vy = (point->p.vy - old.vy) / frames >> 1;
            point->v.vz = (point->p.vz - old.vz) / frames >> 1;
        }
    }
    pts[59].p = *anchor;
}

/* Step the rope: integrate each point (gravity on Y), let chainPullToNext apply the
 * link constraints, recompute velocities from the move, then pin the end point. */
void chainSwing2(ChainPoint *pts, s32 gap, s32 gravity, SVECTOR *anchor) {
    SVECTOR delta;
    SVECTOR old;
    ChainPoint *point;
    s32 i;
    s16 frames;
    s32 dx, dy, speedY, dz;
    u16 g;

    delta.vx = gChainTarget.vx - anchor->vx;
    delta.vy = gChainTarget.vy - anchor->vy;
    delta.vz = gChainTarget.vz - anchor->vz;
    for (i = 58; i >= 0; i--) {
        point = &pts[i];
        old = point->p;
        dy = gravity * gFrames;
        g = gFrames;
        dx = (u16)point->v.vx * g;
        dz = (u16)point->v.vz * g;
        speedY = (u16)point->v.vy * g;
        point->p.vy += dy;
        point->p.vx += dx;
        point->p.vz += dz;
        point->p.vy += speedY;
        chainPullToNext(pts, gap, i);
        frames = gFrames;
        if (frames != 0) {
            point->v.vx = (point->p.vx - old.vx) / frames >> 1;
            point->v.vy = (point->p.vy - old.vy) / frames >> 1;
            point->v.vz = (point->p.vz - old.vz) / frames >> 1;
        }
    }
    pts[59].p = *anchor;
}

/* Move a chain whose end flies to the target: until the time is up the first point moves on in a straight line, then
 * it sticks to the target. The points between follow, first from the front, then from the back. */
void chainShoot(ChainPoint *point, s32 gap, s32 gravity, SVECTOR *t) {
    VECTOR v;
    SVECTOR oldPos;
    s32 i;
    BattleChar *target;
    Actor *actor;

    point[0x3B].p = *t;
    if (gShootTime < gShootFrames) {
        point[0].p.vy += gShootSpeed.vy * gFrames;
        point[0].p.vx += gShootSpeed.vx * gFrames;
        point[0].p.vz += gShootSpeed.vz * gFrames;
    } else {
        target = lookupTarget(0);
        actor = target->actor;
        gWho = target;
        actorGetPointPos(actor, 0x10, &v);
        point[0].p.vx = v.vx;
        point[0].p.vy = v.vy;
        point[0].p.vz = v.vz;
    }
    for (i = 1; i < 0x3A; i++) {
        oldPos = point[i].p;
        point[i].p.vy += gravity * gFrames;
        point[i].p.vx += point[i].v.vx * gFrames;
        point[i].p.vy += point[i].v.vy * gFrames;
        point[i].p.vz += point[i].v.vz * gFrames;
        chainPullToPrev(point, gap, i);
        if (gFrames != 0) {
            point[i].v.vx = (point[i].p.vx - oldPos.vx) / gFrames >> 1;
            point[i].v.vy = (point[i].p.vy - oldPos.vy) / gFrames >> 1;
            point[i].v.vz = (point[i].p.vz - oldPos.vz) / gFrames >> 1;
        }
    }
    for (i = 0x3A; i > 0; i--) {
        oldPos = point[i].p;
        point[i].p.vy += gravity * gFrames;
        point[i].p.vx += point[i].v.vx * gFrames;
        point[i].p.vy += point[i].v.vy * gFrames;
        point[i].p.vz += point[i].v.vz * gFrames;
        chainPullToNext(point, gap, i);
    }
}

#define gPacket (scratch->script)

/* Draw the chain as lines with a brightness that flickers. */
void chainDraw(VECTOR *points, s32 *ot) {
    s32 depthPart, flag;
    s32 dir, cnt, i, maxCount;
    ParticleGen *scratch;
    u32 v, old, z;
    LineG2 *line;
    DrawModePacket *packet;

    cnt = 0;
    dir = 1;
    v = (rand() % 10) * 10 + 0x300;
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    maxCount = 12;
    i = 0;
    scratch = (ParticleGen *)0x1F800000;
    for (; i < 0x3B; i++, cnt++) {
        old = v;
        if (dir) {
            v -= 0x15;
        } else {
            v += 0x15;
        }
        if (cnt > maxCount) {
            if (dir == 0) {
                dir = 1;
            } else {
                dir = 0;
            }
            cnt = 0;
        }
        line = (LineG2 *)gPacket;
        gPacket = (u8 *)(line + 1);
        z = (u32)(RotTransPers(&points[i], &line->xy0, &depthPart, &flag) + RotTransPers(&points[i + 1], &line->xy1, &depthPart, &flag)) >> 1;
        z >>= gDepthShift;
        line->len = 4;
        line->code = 0x50;
        line->r0 = old >> 4;
        line->g0 = old >> 4;
        line->b0 = old >> 4;
        line->r1 = v >> 4;
        line->g1 = v >> 4;
        line->b1 = v >> 4;
        SetSemiTrans(line, 3);
        AddPrim(&ot[z], line);
        packet = (DrawModePacket *)gPacket;
        gPacket = (u8 *)(packet + 1);
        packet->len = 1;
        packet->c = 0xE1000220;
        AddPrim(&ot[z], packet);
    }
}

/* Put all 60 points of a chain at one place. */
void chainPlace(s32 slot, VECTOR *place) {
    s32 i;

    for (i = 0; i < 0x3C; i++) {
        gChains[slot].trail[i].p.vx = place->vx;
        gChains[slot].trail[i].p.vy = place->vy;
        gChains[slot].trail[i].p.vz = place->vz;
        gChains[slot].trail[i].v.vx = 0;
        gChains[slot].trail[i].v.vy = 0;
        gChains[slot].trail[i].v.vz = 0;
    }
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

    actorBoneMatrices((Actor *)gTargetActors[slot]);
    actorWorldMatrices((Actor *)gTargetActors[slot]);
    actorGetPointPos((Actor *)gTargetActors[slot], 16, &v);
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
    SVECTOR chainPos;
    s32 unused[4];
    VECTOR v;
    s32 i, j, k;

    gEffectTime += gFrames;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < gChainCounts[i]; j++) {
            k = i * 6 + j;
            gChains[k].time += gFrames;
            if (gChains[k].duration < gChains[k].time) {
                gChainCounts[i] = 0;
            }
            actorBoneMatrices(gCasterActor);
            actorWorldMatrices(gCasterActor);
            actorGetPointPos(gCasterActor, gChains[k].point, &v);
            chainPos.vx = v.vx;
            chainPos.vy = v.vy;
            chainPos.vz = v.vz;
            switch (gChains[k].how) {
            case 0:
                chainSwing(gChains[k].trail, gChains[k].gap, gChains[k].gravity, &chainPos);
                break;
            case 1:
                gShootTime += gFrames;
                chainShoot(gChains[k].trail, gChains[k].gap, gChains[k].gravity, &chainPos);
                break;
            }
            chainDraw((VECTOR *)gChains[k].trail, (s32 *)gOt);
        }
    }
    if (gFrames != 0) {
        gUnusedChainEnd = v;
    }
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
