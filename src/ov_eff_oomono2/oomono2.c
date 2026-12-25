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
    s32 next, name, flags, data;
} ActorFileHead;
typedef struct {
    u32 a : 6;
    u32 b : 1;
    u32 c : 1;
    u32 d : 24;
} ResourceBits;
typedef struct {
    s32 file, step;
    ActorFileHead *data;             /* 0x08 */
} ActorLoad;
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
extern Chain gChains[];
extern s32 gChainCounts[]; /* chains of each task */
extern SVECTOR gChainTarget; /* always 0 */
extern VECTOR gShootSpeed;
s32 RotTransPers(ChainPoint *, s32 *, s32 *, s32 *);
void resourceUse(ActorFileHead *);
void resourceMake(ActorFileHead *);

void chainStart(EffectMsg *eff);
void commandCtrl(EffectMsg *msg);
void actorLoadTask(ActorLoad *load);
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
void chainDrop(ChainPoint *point, s32 gap, s32 gravity, SVECTOR *end);
void chainShoot(ChainPoint *point, s32 gap, s32 gravity, SVECTOR *end);
void chainDraw(ChainPoint *point, s32 *ot);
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
    VECTOR targetPos;
    VECTOR delta;
    SVECTOR b;
    VECTOR pointPos;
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
        actorGetPointPos(gWho->actor, 0x10, &targetPos);
        b = gChains[0].trail[0].p;
        gShootSpeed.vx = targetPos.vx - b.vx;
        gShootSpeed.vy = targetPos.vy - b.vy;
        gShootSpeed.vz = targetPos.vz - b.vz;
        gShootSpeed.vx /= gShootFrames;
        gShootSpeed.vy /= gShootFrames;
        gShootSpeed.vz /= gShootFrames;
        gWho = lookupCaster(0);
        actorGetPointPos(gWho->actor, msg->h[8], &pointPos);
        delta.vx = targetPos.vx - pointPos.vx;
        delta.vy = targetPos.vy - pointPos.vy;
        delta.vz = targetPos.vz - pointPos.vz;
    }
}

/* Task: load the actor of the effect in the background: first its pictures, then the actor itself. When it is there,
 * let it, the casters and the targets play their scripts and start the script of the effect. */
void actorLoadTask(ActorLoad *load) {
    ActorFileHead *head;
    Actor *actor;
    BattleChar *who;
    s32 n, i;

    if (filesLoading() == 0) {
        if (load->step == 0) {
            if (gWho->hitKind != 2) {
                imagesLoad(load->data, 1, 0x1C0, 0x100, 1, 0x100, 0xEE);
                DrawSync(0);
            }
            memFree(load->data);
            load->step++;
            fileSetDirectory(0xE);
            n = fileSize(load->file + 3);
            memNameNext(gActorMemName);
            load->data = memAlloc(n + 0x10, 1, 6);
            fileLoad(load->file + 3, load->data + 1, 0);
        } else {
            head = load->data;
            memClear(head, 0x10);
            resourceInit((Resource *)head);
            ((ResourceBits *)&head->flags)->a = 0xB;
            head->name = 0x30746361;
            ((ResourceBits *)&head->flags)->c = 1;
            resourceAdd((Resource *)head, gEffectFile);
            head->data = (s32)(head + 1);
            resourceUse(head);
            resourceMake(head);
            head = (ActorFileHead *)resourceFind(0x14, 0x30746361);
            if (head != 0) {
                actor = resourceData((Resource *)head);
                actor->flags |= 1;
                head = (ActorFileHead *)resourceFind(0x1A, 0x30746361);
                if (head != 0) {
                    scriptSetMore(actor, resourceData((Resource *)head));
                    scriptStart(actor, 0x80, 0);
                }
            }
            effectScriptStart();
            head = (ActorFileHead *)resourceFind(0x1A, 0x6E69616D);
            if (head != 0) {
                i = 0;
                while ((who = lookupCaster(i)) != 0) {
                    who->motion = 0x80;
                    scriptSetMore(who->actor, resourceData((Resource *)head));
                    scriptStart(who->actor, who->motion, who->partner);
                    i++;
                }
                i = 0;
                while ((who = lookupTarget(i)) != 0) {
                    who->motion = 0x80;
                    scriptSetMore(who->actor, resourceData((Resource *)head));
                    i++;
                }
            }
            timelineStartByName(0x656E696C);
            taskFree(load);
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
    ActorLoad *t;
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

/* Let a chain fall: gravity (ten times as much for the first point), and no point goes below the ground. */
void chainDrop(ChainPoint *point, s32 gap, s32 gravity, SVECTOR *end) {
    SVECTOR v;
    SVECTOR oldPos;
    s32 i;

    v.vx = gChainTarget.vx - end->vx;
    v.vy = gChainTarget.vy - end->vy;
    v.vz = gChainTarget.vz - end->vz;
    for (i = 0x3A; i >= 0; i--) {
        oldPos = point[i].p;
        if (i == 0) {
            point->p.vy += gravity * gFrames * 10;
        } else {
            point[i].p.vy += gravity * gFrames;
        }
        point[i].p.vx += point[i].v.vx * gFrames;
        point[i].p.vy += point[i].v.vy * gFrames;
        point[i].p.vz += point[i].v.vz * gFrames;
        if (point[i].p.vy >= 0) {
            point[i].p.vy = 0;
        }
        chainPullToNext(point, gap, i);
        if (gFrames != 0) {
            if (i != 0) {
                point[i].v.vx = (point[i].p.vx - oldPos.vx) / gFrames >> 1;
                point[i].v.vy = (point[i].p.vy - oldPos.vy) / gFrames >> 1;
                point[i].v.vz = (point[i].p.vz - oldPos.vz) / gFrames >> 1;
            } else {
                point->v.vx = (point->p.vx - oldPos.vx) / gFrames * 3 >> 2;
                point->v.vy = (point->p.vy - oldPos.vy) / gFrames * 3 >> 2;
                point->v.vz = (point->p.vz - oldPos.vz) / gFrames * 3 >> 2;
            }
        }
    }
    point[0x3B].p = *end;
    for (i = 1; i < 0x3A; i++) {
        chainPullToPrev(point, gap, i);
    }
}

/* Move a chain whose end flies to the target: until the time is up the first point moves on in a straight line, then
 * it sticks to the target. The points between follow, first from the front, then from the back. */
void chainShoot(ChainPoint *point, s32 gap, s32 gravity, SVECTOR *end) {
    VECTOR targetPos;
    SVECTOR oldPos;
    s32 i;

    point[0x3B].p = *end;
    if (gShootTime < gShootFrames) {
        point->p.vy += gShootSpeed.vy * gFrames;
        point->p.vx += gShootSpeed.vx * gFrames;
        point->p.vz += gShootSpeed.vz * gFrames;
    } else {
        gWho = lookupCaster(-1);
        actorGetPointPos(gWho->actor, 0x10, &targetPos);
        point->p.vx = targetPos.vx;
        point->p.vy = targetPos.vy;
        point->p.vz = targetPos.vz;
    }
    for (i = 1; i < 0x3A; i++) {
        oldPos = point[i].p;
        point[i].p.vy += gravity * gFrames;
        point[i].p.vx += point[i].v.vx * gFrames;
        point[i].p.vz += point[i].v.vz * gFrames;
        point[i].p.vy += point[i].v.vy * gFrames;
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
        point[i].p.vz += point[i].v.vz * gFrames;
        point[i].p.vy += point[i].v.vy * gFrames;
        chainPullToNext(point, gap, i);
    }
}

#define gPacket (scratch->script)

/* Draw the chain as lines with a brightness that flickers. */
void chainDraw(ChainPoint *point, s32 *ot) {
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
        z = (u32)(RotTransPers(&point[i], &line->xy0, &depthPart, &flag) + RotTransPers(&point[i + 1], &line->xy1, &depthPart, &flag)) >> 1;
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
    VECTOR pointPos;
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
            actorGetPointPos(gCasterActor, gChains[k].point, &pointPos);
            v.vx = pointPos.vx;
            v.vy = pointPos.vy;
            v.vz = pointPos.vz;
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
        gUnusedChainEnd = pointPos;
    }
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
