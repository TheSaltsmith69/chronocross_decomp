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
    s32 point, time, duration, gap, gravity, how;
    SVECTOR pos;
    s32 vx, vy, vz, pad2C, active, accel;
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
typedef struct {
    s32 t[13];
} GeneratorNames;
typedef struct {
    u8 pad0[0x1C];
    s32 color;            /* 0x1C */
    u8 pad20[0x6];
    u16 depth;            /* 0x26 */
} ModelLook;
typedef struct {
    u8 pad0[0x1C];
    Resource *res;        /* 0x1C */
    u8 pad20[0x10];
    MATRIX m;             /* 0x30 */
    u8 pad50[0x24];
    s32 color;            /* 0x74 */
    u8 pad78[0x6];
    u16 depth;            /* 0x7E */
    u8 pad80[0x8];
    u32 blend : 3;
    u32 c3 : 14;
    u32 fog : 1;
    u32 c18 : 5;
    u32 fixedDepth : 1;
    u32 c24 : 5;
    u32 draw : 1;
    u32 c30 : 2;
    u8 pad8C[0x8];
    u32 e0 : 9;
    u32 e9 : 4;
    u32 curve : 3;
    u32 upright : 1;
    u32 facing : 1;
    u32 e18 : 1;
    u32 e19 : 13;
    Resource *mixWith;    /* 0x98 */
    u16 mixTime, mixSpeed;     /* 0x9C */
    s32 window[2];        /* 0xA0 */
    s32 fa0 : 8;
    s32 fa8 : 16;
    s32 fa24 : 8;
    s32 fb0 : 8;
    s32 fb8 : 16;
    s32 fb24 : 8;
} OwnParticle;

extern MATRIX gParticleLightColor;
extern MATRIX gParticleLight;
extern u8 gFogOn;
extern MATRIX *gReflectMatrix;
void modelDrawFog();
extern s32 gDepthShift;
extern GeneratorNames gDrawOwnGens; /* names of 13 particle generators */
extern u8 gEffectCommands[];
extern s32 gEffectTime;
extern s32 gChainGap; /* distance between two points of a chain */
extern s32 gUnused7B10;
extern VECTOR gChainDrag;
extern VECTOR gUnusedChainEnd; /* only set */
extern Actor *gCasterActor;
extern s32 gTargetActors[];
extern s32 gTargetCount;
extern BattleChar *gWho; /* the character being worked on */
extern Chain gChains[];
extern s32 gChainCounts[]; /* chains of each task */
extern SVECTOR gChainTarget; /* always 0 */
void MulMatrix(MATRIX *, MATRIX *);
void MulMatrix0(MATRIX *, MATRIX *, MATRIX *);
void PopMatrix(void);
void PushMatrix(void);
s32 RotTransPers(ChainPoint *, s32 *, s32 *, s32 *);
void SetBackColor(s32, s32, s32);
void SetColorMatrix(MATRIX *);
void SetLightMatrix(MATRIX *);
void SetMulMatrix(MATRIX *, MATRIX *);
s32 curveTime(s16, s32);
void modelSetFlags(ModelLook *, s32);
void modelClearFlags(ModelLook *, s32);
void modelSetBlend(ModelLook *, s32);
void modelSetDraw(ModelLook *, void *);
void modelResetDraw(ModelLook *);
void particleDrawOwn(OwnParticle *);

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
void chainStepShort(ChainPoint *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainFollow(SVECTOR *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainStepBack(ChainPoint *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainDrag(ChainPlace *points, s32 gap, s32 gravity, VECTOR *v);
void chainDraw(ChainPoint *point, s32 *ot);
void chainPlace(s32 slot, VECTOR *place);
void chainLaunch(s32 slot);
s32 chainAttack(s32 chain);
void programFrame(void);
void programEnd(void);
void particlesSetDrawOwn(void);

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

/* Command LINE_CONTROL: change the chains of one group: gap between the points, gravity, the point of the caster where
 * they hang and how they move. */
void commandLineControl(EffectMsg *msg) {
    s32 t = msg->h[4];
    s32 i;

    for (i = 0; i < gChainCounts[t]; i++) {
        Chain *chain = &gChains[t * 6 + i];

        chain->gap = msg->h[6];
        chain->gravity = msg->h[5] - rand() % 20;
        chain->point = msg->h[8];
        chain->how = msg->h[7];
    }
}

/* Start: remember the caster and the targets, no chains yet; start the scripts and give the particles their own draw
 * function. */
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
    particlesSetDrawOwn();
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
void chainDraw(ChainPoint *point, s32 *ot) {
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

/* A chain flies at its target and holds on to it; 1 when it is there. Never used. */
s32 chainAttack(s32 chain) {
    SVECTOR v;
    u8 pad[16];
    VECTOR targetPos;
    s32 r;
    s32 growth, t;

    if (gChains[chain].time < 50) {
        gChains[chain].time += gFrames;
        growth = gFrames * 200;
        gChains[chain].vx += gChains[chain].vx * growth >> 12;
        gChains[chain].vy += gChains[chain].vy * growth >> 12;
        gChains[chain].vz += gChains[chain].vz * growth >> 12;
        t = gChains[chain].time;
        gUnused7B10 = 0;
        v.vx = gChains[chain].pos.vx + (gChains[chain].vx * t >> 12);
        v.vy = gChains[chain].pos.vy + (gChains[chain].vy * t >> 12);
        v.vz = gChains[chain].pos.vz + (gChains[chain].vz * t >> 12);
        if (t < 30) {
            s32 sin = rsin(t * 68);
            gUnused7B10 = 5;
            v.vy -= sin * 500 >> 12;
        }
        chainStepShort(gChains[chain].trail, 0x14, 0, &v);
        r = 0;
    } else {
        r = 1;
        actorBoneMatrices((Actor *)gTargetActors[chain]);
        actorWorldMatrices((Actor *)gTargetActors[chain]);
        actorGetPointPos((Actor *)gTargetActors[chain], 0x10, &targetPos);
        v.vx = targetPos.vx;
        v.vy = targetPos.vy;
        v.vz = targetPos.vz;
        chainStepShort(gChains[chain].trail, 0x14, 0, &v);
        chainFollow((SVECTOR *)gChains[chain].trail, 0x14, 0, &v);
    }
    chainDraw(gChains[chain].trail, (s32 *)gOt);
    return r;
}

/* Every frame: move and draw the chains that hang from the caster. */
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
                chainStepBack(gChains[k].trail, gChains[k].gap, gChains[k].gravity, &chainPos);
                break;
            case 1:
                gChainDrag.vx = 0;
                gChainDrag.vz = (rand() % 5 - 2) * 10;
                chainDrag((ChainPlace *)gChains[k].trail, gChains[k].gap, gChains[k].gravity, &gChainDrag);
                break;
            }
            chainDraw(gChains[k].trail, (s32 *)gOt);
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

/* Give 13 particle generators the draw function above. */
void particlesSetDrawOwn(void) {
    Resource *res = 0;
    GeneratorNames t = gDrawOwnGens;
    s32 i;
    u16 *command;
    u32 own;
    for (i = 0; i < 13; i++) {
        while ((res = resourceFindNext(res, 0xA, t.t[i])) != 0) {
            own = (u32)particleDrawOwn;
            command = particleFindCommand(((ParticleGen *)resourceData(res))->script, 0x48);
            command[2] = own;
            command[3] = own >> 16;
        }
    }
}

/* Draw function for a particle's model: this effect's own copy of the program's. */
void particleDrawOwn(OwnParticle *particle) {
    OwnParticle *source;
    MATRIX matrix;
    SVECTOR r;
    MATRIX reflectMatrix;
    MATRIX lightMatrix;
    s32 drawFlags[2];
    s32 genFlags;
    u8 visible;
    ModelLook *look, *tex;
    s32 mix;
    u16 old;

    visible = (u8)particleSetGte((Particle *)particle);
    source = particle;
    look = resourceData(source->res);
    look->depth = source->depth;
    look->color = source->color;
    if (source->fixedDepth) {
        old = gDepthShift;
        gDepthShift = 0xE;
    }
    if (source->draw) {
        OwnParticle *t;
        tex = 0;
        t = source;
        if (*(s32 *)((u8 *)source + 0x94) & 0x70000) {
            matrix = *gCameraMatrix;
            if (source->facing) {
                r.vx = 0;
                r.vy = ratan2(matrix.m[2][0], matrix.m[2][2]) & 0xFFF;
                r.vz = 0;
                RotMatrix(&r, &reflectMatrix);
                MulMatrix(&matrix, &reflectMatrix);
            }
            if (source->upright) {
                matrix.m[1][0] = 0;
                matrix.m[1][1] = 0x1000;
                matrix.m[1][2] = 0;
                matrix.m[0][1] = 0;
                matrix.m[2][1] = 0;
            }
            SetMulMatrix(&matrix, &source->m);
        }
        genFlags = *(s32 *)((u8 *)t + 0x94);
        drawFlags[0] = genFlags & 0x1FF;
        if (genFlags & 2) {
            tex = resourceData(t->mixWith);
            if (tex == 0) {
                drawFlags[0] ^= 2;
            }
            t->mixTime += t->mixSpeed * (u16)gFrames;
            mix = curveTime(t->mixTime, t->curve);
        }
        if (visible != 0) {
            return;
        }
        gReflectMatrix = &source->m;
        if (drawFlags[0] & 8) {
            PushMatrix();
            MulMatrix0(&gParticleLight, gReflectMatrix, &lightMatrix);
            SetLightMatrix(&lightMatrix);
            SetColorMatrix(&gParticleLightColor);
            SetBackColor(0x20, 0x20, 0x20);
            PopMatrix();
        }
        if (source->fog && gFogOn != 0) {
            drawFlags[0] |= 0x200;
        }
        modelDrawFlags(drawFlags[0] | 0x400, (Model *)look, (Model *)tex, mix, gOt, t->fa8, t->fb8, (s32)t->window, source->blend, source->color);
    } else {
        if (visible != 0) {
            return;
        }
        if (source->blend) {
            modelSetFlags(look, 2);
            modelSetBlend(look, source->blend - 1);
        } else {
            modelClearFlags(look, 2);
        }
        if (source->fog && gFogOn != 0) {
            modelSetDraw(resourceData(source->res), modelDrawFog);
        } else {
            modelResetDraw(resourceData(source->res));
        }
        modelDraw((Model *)look, gOt);
    }
    if (source->fixedDepth) {
        gDepthShift = (s16)old;
    }
}
