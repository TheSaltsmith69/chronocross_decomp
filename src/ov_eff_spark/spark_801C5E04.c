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
} Node;
typedef struct {
    s32 point, time, duration, shotTime, gap, gravity, how;
    SVECTOR from;         /* 0x1C */
    VECTOR speed;         /* 0x24 */
    s32 active, accel;      /* 0x34 */
    Node trail[0x3C];
} El;
typedef struct {
    s16 x, y, z, w;
    u8 pad8[0x8];
} Pt;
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
extern El gChains[];
extern s32 gChainCounts[]; /* chains of each task */
extern SVECTOR gChainTarget; /* always 0 */
s32 RotTransPers(VECTOR *, s32 *, s32 *, s32 *);
void timelineStartNow(ParticleGen *, s32);

void chainStart(EffectMsg *eff);
void commandLineControl(EffectMsg *a);
void programStart(void);
void chainClear(u8 *parts);
s32 chainLengthPrev(Node *nodes, s32 n);
s32 chainLengthNext(Node *parts, s32 i);
s32 chainTooLong(Node *parts, s32 limit, s32 i);
s32 chainPullToPrev(Node *nodes, s32 len, s32 i);
s32 chainPullToNext(Node *nodes, s32 len, s32 i);
void chainStep(Node *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainStretch(Node *a, s32 b, s32 c, SVECTOR *src);
void chainFollow(SVECTOR *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainStepBack(Node *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainDrag(Pt *p, s32 b, s32 c, VECTOR *v);
void chainDraw(VECTOR *a, s32 *ot);
void chainPlace(s32 slot, MATRIX *place);
void chainLaunch(s32 i);
s32 chainAttack(s32 k);
void particlePointSet(Resource *gen, SVECTOR *point);
void genAttachToTarget(Resource *gen, s32 target);
void chainCurrentRun(s32 a);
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
    MATRIX m;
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
    actorGetPointPos(cam, gChains[slot].point, (VECTOR *)&m);
    for (i = 0; i < gChainCounts[slot]; i++) {
        El *pt = &gChains[slot * 6 + i];
        pt->time = 0;
        pt->duration = eff->h[2];
        pt->gap = 0;
        pt->gravity = 0;
        pt->how = 0;
        pt->point = eff->h[6];
        chainPlace(slot * 6 + i, &m);
    }
}

/* Command LINE_CONTROL: change the chains of one group: gap between the points, gravity, the point of the caster where
 * they hang and how they move. */
void commandLineControl(EffectMsg *a) {
    s32 i, t;
    EffectMsg *q;
    q = a;
    t = q->h[4];

    for (i = 0; i < gChainCounts[t]; i++) {
        s32 e;
        s32 n = t * 6 + i;
        El *p = &gChains[n];

        p->gap = q->h[6];
        p->gravity = q->h[5] - rand() % 20;
        p->point = q->h[8];
        e = q->h[7];
        p->shotTime = 0;
        p->how = e;
        if (e != 0) {
            gChainFrames = q->h[2];
            chainLaunch(n);
        }
    }
}

/* Start: remember the caster and the targets, no chains yet; add the commands and start the scripts. */
void programStart(void) {
    s32 i;
    BattleChar *p, *q;
    gEffectTime = 0;
    p = lookupCaster(0);
    gWho = p;
    gCasterActor = p->actor;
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
    q = lookupCaster(0);
    gWho = q;
    q->motion = 0x80;
    scriptStart(q->actor, 0x80, q->partner);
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
s32 chainLengthPrev(Node *nodes, s32 n) {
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
s32 chainLengthNext(Node *parts, s32 i) {
    s16 d[4];
    u8 *part;

    part = (u8 *)(i * 16 + (s32)parts);
    parts = (Node *)(part + 0x10);
    d[0] = (u16)parts->p.vx - *(u16 *)part;
    d[1] = (u16)parts->p.vy - *(u16 *)(part + 2);
    d[2] = (u16)parts->p.vz - *(u16 *)(part + 4);
    return d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
}

/* Is the link before point i at least limit long (squared)? */
s32 chainTooLong(Node *parts, s32 limit, s32 i) {
    if (i == 0) {
        return -1;
    }
    return chainLengthPrev(parts, i) >= limit;
}

/* Pulls node i to exactly `len` away from node i - 1, along the line between them; -1 for the
   first node (otherwise no return value, as in the original). */
s32 chainPullToPrev(Node *nodes, s32 len, s32 i) {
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
s32 chainPullToNext(Node *nodes, s32 len, s32 i) {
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
void chainStep(Node *parts, s32 gap, s32 gravity, SVECTOR *origin) {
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

/* Pull the chain out behind its head. */
void chainStretch(Node *a, s32 b, s32 c, SVECTOR *src) {
    SVECTOR v;
    s32 i;

    v.vx = (u16)gChainTarget.vx - (u16)src->vx;
    v.vy = (u16)gChainTarget.vy - (u16)src->vy;
    v.vz = (u16)gChainTarget.vz - (u16)src->vz;
    *(SVECTOR *)a = *src;
    for (i = 1; i < 0x3B; i++) {
        s32 dt = gFrames;
        s32 d5 = dt * 5;

        a[i].p.vy += c * dt;
        a[i].p.vx += gChainPull.vx * i * d5 >> 24;
        a[i].p.vy += gChainPull.vy * i * d5 >> 24;
        a[i].p.vz += gChainPull.vz * i * d5 >> 24;
        chainPullToPrev(a, b, i);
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
        chainPullToNext((Node *)parts, gap, i);
    }
    *parts = *origin;
}

/* Particle step, tail first: each particle moves by its velocity plus gravity, then the head
   snaps to ORIGIN. */
void chainStepBack(Node *parts, s32 gap, s32 gravity, SVECTOR *origin) {
    SVECTOR d;
    s32 i;

    d.vx = gChainTarget.vx - origin->vx;
    d.vy = gChainTarget.vy - origin->vy;
    d.vz = gChainTarget.vz - origin->vz;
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
void chainDrag(Pt *p, s32 b, s32 c, VECTOR *v) {
    s32 i, t, u;

    p[59].y += c * gFrames;
    p[59].x += v->vx * gFrames;
    p[59].z += v->vz * gFrames;
    for (i = 58; i >= 0; i--) {
        t = c * gFrames;
        p[i].y += t / 5;
        chainPullToNext((Node *)p, b, i);
    }
}

#define gPacket (sp->script)

/* Draw the chain as lines with a brightness that flickers. */
void chainDraw(VECTOR *a, s32 *ot) {
    s32 p, flag;
    s32 dir, cnt, i, mx;
    ParticleGen *sp;
    u32 v, old, z;
    Ln *l;
    Dm *d;

    cnt = 0;
    dir = 1;
    v = (rand() % 10) * 10 + 0x500;
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    mx = 12;
    i = 0;
    sp = (ParticleGen *)0x1F800000;
    for (; i < 0x3B; i++, cnt++) {
        old = v;
        if (dir) {
            v -= 0x40;
        } else {
            v += 0x40;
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
        SetSemiTrans(l, 1);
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
    s32 offset;
    s32 i;
    u8 *part;
    s32 *base;
    i = 0;
    base = (s32 *)gChains;
    offset = slot * 0x3FC;
    do {
        part = (void *) offset;
        part = (void *) ((part) + ((s32) base));
        *((u16 *) (part + 0x3C)) = (u16) ((u16)place->m[0][0]);
        *((u16 *) (part + 0x3E)) = (u16) ((u16)place->m[0][2]);
        *((u16 *) (part + 0x40)) = (u16) ((u16)place->m[1][1]);
        offset += 0x10;
        i += 1;
    } while (i < 0x3C);
}

/* Shoot chain i from point 7 of the caster to point 16 of its target: speed, gap and acceleration for gChainFrames
 * frames. */
void chainLaunch(s32 i) {
    SVECTOR a, b;
    s32 unused[6];
    VECTOR v;
    s32 r;

    actorBoneMatrices((Actor *)gTargetActors[i]);
    actorWorldMatrices((Actor *)gTargetActors[i]);
    actorGetPointPos((Actor *)gTargetActors[i], 0x10, &v);
    a.vx = v.vx;
    a.vy = v.vy;
    a.vz = v.vz;
    actorBoneMatrices(gCasterActor);
    actorWorldMatrices(gCasterActor);
    actorGetPointPos(gCasterActor, 7, &v);
    b.vx = v.vx;
    b.vy = v.vy;
    b.vz = v.vz;
    gChains[i].speed.vx = ((a.vx - b.vx) << 12) / gChainFrames;
    gChains[i].speed.vy = ((a.vy - b.vy) << 12) / gChainFrames;
    gChains[i].speed.vz = ((a.vz - b.vz) << 12) / gChainFrames;
    gChains[i].from = b;
    r = SquareRoot0((a.vx - b.vx) * (a.vx - b.vx) + (a.vy - b.vy) * (a.vy - b.vy) + (a.vz - b.vz) * (a.vz - b.vz));
    gChains[i].shotTime = 0;
    gChains[i].active = 1;
    gChains[i].gap = r / 120;
    gChains[i].accel = (r - gChainFrames) / (gChainFrames * gChainFrames);
}

/* A chain flies at its target and holds on to it; 1 when it is there. */
s32 chainAttack(s32 k) {
    SVECTOR s;
    s32 unused[4];
    VECTOR v;
    s32 m, t;

    if (gChains[k].shotTime < 16) {
        gChains[k].shotTime += gFrames;
        gChainPull = gChains[k].speed;
        m = gFrames * 200;
        gChains[k].speed.vx += gChains[k].speed.vx * m >> 12;
        gChains[k].speed.vy += gChains[k].speed.vy * m >> 12;
        gChains[k].speed.vz += gChains[k].speed.vz * m >> 12;
        t = gChains[k].shotTime;
        s.vx = gChains[k].from.vx + (gChains[k].speed.vx * t >> 12);
        s.vy = gChains[k].from.vy + (gChains[k].speed.vy * t >> 12);
        s.vz = gChains[k].from.vz + (gChains[k].speed.vz * t >> 12);
        gChains[k].gravity = 0;
        chainStretch(gChains[k].trail, gChains[k].gap, 0, &s);
        return 0;
    }
    if (gScriptSharedVars != 0) {
        chainCurrentRun(k);
    }
    gChains[k].shotTime += gFrames;
    actorBoneMatrices((Actor *)gTargetActors[k]);
    actorWorldMatrices((Actor *)gTargetActors[k]);
    actorGetPointPos((Actor *)gTargetActors[k], 0x10, &v);
    s.vx = v.vx;
    s.vy = v.vy;
    s.vz = v.vz;
    chainStretch(gChains[k].trail, gChains[k].gap, gChains[k].gravity, &s);
    chainFollow((SVECTOR *)gChains[k].trail, gChains[k].gap, gChains[k].gravity, &s);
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
void chainCurrentRun(s32 a) {
    SVECTOR p, t, o, d;
    Resource *h, *s;
    ParticleGen *q;
    s32 i;

    p.vx = gChains[a].trail[59].p.vx;
    p.vy = gChains[a].trail[59].p.vy;
    p.vz = gChains[a].trail[59].p.vz;
    t.vx = gChains[a].trail[0].p.vx;
    t.vy = gChains[a].trail[0].p.vy;
    t.vz = gChains[a].trail[0].p.vz;
    d.vx = ((t.vx - p.vx) << 5) / 40;
    d.vy = ((t.vy - p.vy) << 5) / 40;
    d.vz = ((t.vz - p.vz) << 5) / 40;
    o.vx = p.vx + ((d.vx * gCurrentTime[a]) >> 5);
    o.vy = p.vy + ((d.vy * gCurrentTime[a]) >> 5);
    o.vz = p.vz + ((d.vz * gCurrentTime[a]) >> 5);
    gCurrentTime[a] += gFrames;
    if (gCurrentTime[a] > 40 && gCurrentStep[a] < 2) {
        h = resourceFind(0x10, 0x31746968);
        if (a != 0) {
            s = timelineCopy(h, 1);
            timelineSetTargets(resourceData(s), 0, a);
            timelineStartNow(resourceData(s), h->name);
        } else {
            timelineStartNow(resourceData(h), h->name);
        }
        if (a == gTargetCount - 1) {
            gScriptSharedVars = 0;
        }
        gCurrentStep[a] = 2;
    }
    if (gCurrentStep[a] == 0) {
        h = resourceFind(0xA, 0x30303074);
        particlePointSet(h, &d);
        genSetPos(h, &p);
        if (h != 0) {
            q = resourceData(h);
            for (i = 0; i < q->more; i++) {
                genMakeParticle(q);
            }
        }
        gCurrentStep[a] = 1;
    }
}

/* Every frame: move and draw the chains that hang from the caster or shoot at the targets. */
void programFrame(void) {
    SVECTOR s;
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
            s.vx = v.vx;
            s.vy = v.vy;
            s.vz = v.vz;
            switch (gChains[k].how) {
            case 0:
                chainStepBack(gChains[k].trail, gChains[k].gap, gChains[k].gravity, &s);
                break;
            case 1:
                gChains[k].trail[59].p = s;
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
