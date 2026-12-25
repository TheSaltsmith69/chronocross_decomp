#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_LINE_CREATE = 0x180,    /* s TASK_NO, s LINE_NUM, s PASTE_ELEM, s DUMMY */
    EFC_LINE_CONTROL = 0x181,   /* s TASK_NO, s GRAVITY, s LENGTH, s MODE, s PASTE_ELEM, s FLAG */
};

typedef struct {
    SVECTOR p;
    SVECTOR v;
} ChainPoint;
typedef struct {
    s32 point, time, duration, shotTime, gap, gravity, how;
    SVECTOR from;         /* 0x1C */
    VECTOR speed;         /* 0x24 */
    s32 active, accel;      /* 0x34 */
    ChainPoint trail[0x3C];
} Chain;
typedef struct {
    s16 x, y, z, w;
    u8 pad8[0x8];
} ChainPlace;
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
extern s16 gScriptSharedVars;
extern u8 gEffectCommands[];
extern s32 gEffectTime;
extern s32 gCurrentStep[];
extern s32 gCurrentTime[];
extern VECTOR gUnusedChainEnd; /* only set */
extern Actor *gCasterActor;
extern s32 gTargetActors[];
extern s32 gTargetCount;
extern BattleChar *gWho; /* the character being worked on */
extern VECTOR gChainPull;
extern s32 gChainFrames;
extern Chain gChains[];
extern s32 gChainCounts[]; /* chains of each task */
extern SVECTOR gChainTarget; /* always 0 */
s32 RotTransPers(VECTOR *, s32 *, s32 *, s32 *);
void timelineStartNow(ParticleGen *, s32);

void chainStart(EffectMsg *eff);
void commandLineControl(EffectMsg *msg);
void programStart(void);
void chainClear(u8 *parts);
s32 chainLengthPrev(ChainPoint *nodes, s32 n);
s32 chainLengthNext(ChainPoint *parts, s32 i);
s32 chainTooLong(ChainPoint *parts, s32 limit, s32 i);
s32 chainPullToPrev(ChainPoint *nodes, s32 len, s32 i);
s32 chainPullToNext(ChainPoint *nodes, s32 len, s32 i);
void chainStep(ChainPoint *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainStretch(ChainPoint *point, s32 gap, s32 gravity, SVECTOR *src);
void chainFollow(SVECTOR *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainStepBack(ChainPoint *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainDrag(ChainPlace *points, s32 gap, s32 gravity, VECTOR *v);
void chainDraw(VECTOR *points, s32 *ot);
void chainPlace(s32 slot, VECTOR *place);
void chainLaunch(s32 i);
s32 chainAttack(s32 chain);
void particlePointSet(Resource *gen, SVECTOR *point);
void genAttachToTarget(Resource *gen, s32 target);
void chainCurrentRun(s32 chain);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_LINE_CREATE/EFC_LINE_CONTROL run the effects,
 * others go to the default handler. Modes 0, 1, EFC_LINE_CREATE and EFC_LINE_CONTROL return `ret` unset (the original
 * returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case EFC_LINE_CREATE:
        chainStart(msg);
        break;
    case EFC_LINE_CONTROL:
        commandLineControl(msg);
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
    gChainCounts[slot] = gTargetCount;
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

/* Command LINE_CONTROL: change the chains of one group: gap between the points, gravity, the point of the caster where
 * they hang and how they move. */
void commandLineControl(EffectMsg *msg) {
    s32 i, t;
    EffectMsg *args;
    args = msg;
    t = args->h[4];

    for (i = 0; i < gChainCounts[t]; i++) {
        s32 chainHow;
        s32 n = t * 6 + i;
        Chain *chain = &gChains[n];

        chain->gap = args->h[6];
        chain->gravity = args->h[5] - rand() % 20;
        chain->point = args->h[8];
        chainHow = args->h[7];
        chain->shotTime = 0;
        chain->how = chainHow;
        if (chainHow != 0) {
            gChainFrames = args->h[2];
            chainLaunch(n);
        }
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
s32 chainPullToNext(ChainPoint *nodes, s32 len, s32 i) {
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

/* Pull the chain out behind its head. */
void chainStretch(ChainPoint *point, s32 gap, s32 gravity, SVECTOR *src) {
    SVECTOR v;
    s32 i;

    v.vx = (u16)gChainTarget.vx - (u16)src->vx;
    v.vy = (u16)gChainTarget.vy - (u16)src->vy;
    v.vz = (u16)gChainTarget.vz - (u16)src->vz;
    *(SVECTOR *)point = *src;
    for (i = 1; i < 0x3B; i++) {
        s32 frames = gFrames;
        s32 pullPart = frames * 5;

        point[i].p.vy += gravity * frames;
        point[i].p.vx += gChainPull.vx * i * pullPart >> 24;
        point[i].p.vy += gChainPull.vy * i * pullPart >> 24;
        point[i].p.vz += gChainPull.vz * i * pullPart >> 24;
        chainPullToPrev(point, gap, i);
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

/* Particle step, tail first: each particle moves by its velocity plus gravity, then the head
   snaps to ORIGIN. */
void chainStepBack(ChainPoint *parts, s32 gap, s32 gravity, SVECTOR *origin) {
    SVECTOR delta;
    s32 i;

    delta.vx = gChainTarget.vx - origin->vx;
    delta.vy = gChainTarget.vy - origin->vy;
    delta.vz = gChainTarget.vz - origin->vz;
    for (i = 0x3A; i >= 0; i--) {
        parts[i].p.vy += gravity * gFrames;
        parts[i].p.vx += parts[i].v.vx;
        parts[i].p.vy += parts[i].v.vy;
        parts[i].p.vz += parts[i].v.vz;
        chainPullToNext(parts, gap, i);
    }
    parts[0x3B].p = *origin;
}

/* Move the free end; the rest falls slower and is pulled along. */
void chainDrag(ChainPlace *points, s32 gap, s32 gravity, VECTOR *v) {
    s32 i, t;

    points[59].y += gravity * gFrames;
    points[59].x += v->vx * gFrames;
    points[59].z += v->vz * gFrames;
    for (i = 58; i >= 0; i--) {
        t = gravity * gFrames;
        points[i].y += t / 5;
        chainPullToNext((ChainPoint *)points, gap, i);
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
    v = (rand() % 10) * 10 + 0x500;
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    maxCount = 12;
    i = 0;
    scratch = (ParticleGen *)0x1F800000;
    for (; i < 0x3B; i++, cnt++) {
        old = v;
        if (dir) {
            v -= 0x40;
        } else {
            v += 0x40;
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
        SetSemiTrans(line, 1);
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
    }
}

/* Shoot chain i from point 7 of the caster to point 16 of its target: speed, gap and acceleration for gChainFrames
 * frames. */
void chainLaunch(s32 i) {
    SVECTOR startPos, b;
    s32 unused[6];
    VECTOR v;
    s32 r;

    actorBoneMatrices((Actor *)gTargetActors[i]);
    actorWorldMatrices((Actor *)gTargetActors[i]);
    actorGetPointPos((Actor *)gTargetActors[i], 0x10, &v);
    startPos.vx = v.vx;
    startPos.vy = v.vy;
    startPos.vz = v.vz;
    actorBoneMatrices(gCasterActor);
    actorWorldMatrices(gCasterActor);
    actorGetPointPos(gCasterActor, 7, &v);
    b.vx = v.vx;
    b.vy = v.vy;
    b.vz = v.vz;
    gChains[i].speed.vx = ((startPos.vx - b.vx) << 12) / gChainFrames;
    gChains[i].speed.vy = ((startPos.vy - b.vy) << 12) / gChainFrames;
    gChains[i].speed.vz = ((startPos.vz - b.vz) << 12) / gChainFrames;
    gChains[i].from = b;
    r = SquareRoot0((startPos.vx - b.vx) * (startPos.vx - b.vx) + (startPos.vy - b.vy) * (startPos.vy - b.vy) + (startPos.vz - b.vz) * (startPos.vz - b.vz));
    gChains[i].shotTime = 0;
    gChains[i].active = 1;
    gChains[i].gap = r / 120;
    gChains[i].accel = (r - gChainFrames) / (gChainFrames * gChainFrames);
}

/* A chain flies at its target and holds on to it; 1 when it is there. */
s32 chainAttack(s32 chain) {
    SVECTOR headPos;
    s32 unused[4];
    VECTOR v;
    s32 growth, t;

    if (gChains[chain].shotTime < 16) {
        gChains[chain].shotTime += gFrames;
        gChainPull = gChains[chain].speed;
        growth = gFrames * 200;
        gChains[chain].speed.vx += gChains[chain].speed.vx * growth >> 12;
        gChains[chain].speed.vy += gChains[chain].speed.vy * growth >> 12;
        gChains[chain].speed.vz += gChains[chain].speed.vz * growth >> 12;
        t = gChains[chain].shotTime;
        headPos.vx = gChains[chain].from.vx + (gChains[chain].speed.vx * t >> 12);
        headPos.vy = gChains[chain].from.vy + (gChains[chain].speed.vy * t >> 12);
        headPos.vz = gChains[chain].from.vz + (gChains[chain].speed.vz * t >> 12);
        gChains[chain].gravity = 0;
        chainStretch(gChains[chain].trail, gChains[chain].gap, 0, &headPos);
        return 0;
    }
    if (gScriptSharedVars != 0) {
        chainCurrentRun(chain);
    }
    gChains[chain].shotTime += gFrames;
    actorBoneMatrices((Actor *)gTargetActors[chain]);
    actorWorldMatrices((Actor *)gTargetActors[chain]);
    actorGetPointPos((Actor *)gTargetActors[chain], 0x10, &v);
    headPos.vx = v.vx;
    headPos.vy = v.vy;
    headPos.vz = v.vz;
    chainStretch(gChains[chain].trail, gChains[chain].gap, gChains[chain].gravity, &headPos);
    chainFollow((SVECTOR *)gChains[chain].trail, gChains[chain].gap, gChains[chain].gravity, &headPos);
    return 1;
}

/* Change the point in command 0xA of the script of a particle generator. */
void particlePointSet(Resource *gen, SVECTOR *point) {
    u8 *command;
    command = particleFindCommand((u8 *)*((s32 *) ((resourceData(gen)) + 0x14)), 0xA);
    *((u16 *) (command + 2)) = (u16) ((u16)point->vx);
    *((u16 *) (command + 4)) = (u16) ((u16)point->vy);
    *((u16 *) (command + 6)) = (u16) ((u16)point->vz);
}

/* The particle generator gen moves with target target. Never used. */
void genAttachToTarget(Resource *gen, s32 target) {
    *((s8 *) ((particleFindCommand((u8 *)*((s32 *) ((resourceData(gen)) + 0x14)), 0x39)) + 2)) = (s8) (target + 0xD);
}

/* Send sparks along the chain to the target; when they are there, start its "hit1" script. */
void chainCurrentRun(s32 chain) {
    SVECTOR start, end, pos, step;
    Resource *h, *res;
    ParticleGen *gen;
    s32 i;

    start.vx = gChains[chain].trail[59].p.vx;
    start.vy = gChains[chain].trail[59].p.vy;
    start.vz = gChains[chain].trail[59].p.vz;
    end.vx = gChains[chain].trail[0].p.vx;
    end.vy = gChains[chain].trail[0].p.vy;
    end.vz = gChains[chain].trail[0].p.vz;
    step.vx = ((end.vx - start.vx) << 5) / 40;
    step.vy = ((end.vy - start.vy) << 5) / 40;
    step.vz = ((end.vz - start.vz) << 5) / 40;
    pos.vx = start.vx + ((step.vx * gCurrentTime[chain]) >> 5);
    pos.vy = start.vy + ((step.vy * gCurrentTime[chain]) >> 5);
    pos.vz = start.vz + ((step.vz * gCurrentTime[chain]) >> 5);
    gCurrentTime[chain] += gFrames;
    if (gCurrentTime[chain] > 40 && gCurrentStep[chain] < 2) {
        h = resourceFind(0x10, 0x31746968);
        if (chain != 0) {
            res = timelineCopy(h, 1);
            timelineSetTargets(resourceData(res), 0, chain);
            timelineStartNow(resourceData(res), h->name);
        } else {
            timelineStartNow(resourceData(h), h->name);
        }
        if (chain == gTargetCount - 1) {
            gScriptSharedVars = 0;
        }
        gCurrentStep[chain] = 2;
    }
    if (gCurrentStep[chain] == 0) {
        h = resourceFind(0xA, 0x30303074);
        particlePointSet(h, &step);
        genSetPos(h, &start);
        if (h != 0) {
            gen = resourceData(h);
            for (i = 0; i < gen->more; i++) {
                genMakeParticle(gen);
            }
        }
        gCurrentStep[chain] = 1;
    }
}

/* Every frame: move and draw the chains that hang from the caster or shoot at the targets. */
void programFrame(void) {
    SVECTOR start;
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
            start.vx = v.vx;
            start.vy = v.vy;
            start.vz = v.vz;
            switch (gChains[k].how) {
            case 0:
                chainStepBack(gChains[k].trail, gChains[k].gap, gChains[k].gravity, &start);
                break;
            case 1:
                gChains[k].trail[59].p = start;
                chainAttack(k);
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
