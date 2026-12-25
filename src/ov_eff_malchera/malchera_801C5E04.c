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
    s32 point, time, duration, gap, gravity, how;
    SVECTOR pos;
    s32 vx, vy, vz, pad2C, active, accel;
    Node trail[0x3C];
} Part;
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
typedef struct {
    s32 t[13];
} T750C;
typedef struct {
    u8 pad0[0x1C];
    s32 color;            /* 0x1C */
    u8 pad20[0x6];
    u16 depth;            /* 0x26 */
} Mo;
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
} Tk;

extern MATRIX gParticleLightColor;
extern MATRIX gParticleLight;
extern u8 gFogOn;
extern MATRIX *gReflectMatrix;
void modelDrawFog();
extern s32 gDepthShift;
extern T750C gDrawOwnGens; /* names of 13 particle generators */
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
extern Part gChains[];
extern s32 gChainCounts[]; /* chains of each task */
extern SVECTOR gChainTarget; /* always 0 */
void MulMatrix(MATRIX *, MATRIX *);
void MulMatrix0(MATRIX *, MATRIX *, MATRIX *);
void PopMatrix(void);
void PushMatrix(void);
s32 RotTransPers(Node *, s32 *, s32 *, s32 *);
void SetBackColor(s32, s32, s32);
void SetColorMatrix(MATRIX *);
void SetLightMatrix(MATRIX *);
void SetMulMatrix(MATRIX *, MATRIX *);
s32 curveTime(s16, s32);
void modelSetFlags(Mo *, s32);
void modelClearFlags(Mo *, s32);
void modelSetBlend(Mo *, s32);
void modelSetDraw(Mo *, void *);
void modelResetDraw(Mo *);
void particleDrawOwn(Tk *);

void chainStart(EffectMsg *eff);
void commandLineControl(EffectMsg *msg);
void programStart(void);
void chainClear(u8 *parts);
s32 chainLengthPrev(Node *nodes, s32 n);
s32 chainLengthNext(Node *parts, s32 i);
s32 chainTooLong(Node *parts, s32 limit, s32 i);
s32 chainPullToPrev(Node *nodes, s32 len, s32 i);
s32 chainPullToNext(Node *nodes, s32 len, s32 i);
void chainStep(Node *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainStepShort(Node *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainFollow(SVECTOR *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainStepBack(Node *parts, s32 gap, s32 gravity, SVECTOR *origin);
void chainDrag(Pt *p, s32 b, s32 c, VECTOR *v);
void chainDraw(Node *a, s32 *ot);
void chainPlace(s32 slot, MATRIX *place);
void chainLaunch(s32 slot);
s32 chainAttack(s32 a);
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

/* Command LINE_CONTROL: change the chains of one group: gap between the points, gravity, the point of the caster where
 * they hang and how they move. */
void commandLineControl(EffectMsg *msg) {
    s32 t = msg->h[4];
    s32 i;

    for (i = 0; i < gChainCounts[t]; i++) {
        Part *p = &gChains[t * 6 + i];

        p->gap = msg->h[6];
        p->gravity = msg->h[5] - rand() % 20;
        p->point = msg->h[8];
        p->how = msg->h[7];
    }
}

/* Start: remember the caster and the targets, no chains yet; start the scripts and give the particles their own draw
 * function. */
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
    particlesSetDrawOwn();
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

/* Particle step: head snaps to ORIGIN, the rest move by their velocity plus gravity, then update. */
void chainStepShort(Node *parts, s32 gap, s32 gravity, SVECTOR *origin) {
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
void chainDraw(Node *a, s32 *ot) {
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
s32 chainAttack(s32 a) {
    SVECTOR v;
    u8 pad[16];
    VECTOR q;
    s32 r;
    s32 m, t;

    if (gChains[a].time < 50) {
        gChains[a].time += gFrames;
        m = gFrames * 200;
        gChains[a].vx += gChains[a].vx * m >> 12;
        gChains[a].vy += gChains[a].vy * m >> 12;
        gChains[a].vz += gChains[a].vz * m >> 12;
        t = gChains[a].time;
        gUnused7B10 = 0;
        v.vx = gChains[a].pos.vx + (gChains[a].vx * t >> 12);
        v.vy = gChains[a].pos.vy + (gChains[a].vy * t >> 12);
        v.vz = gChains[a].pos.vz + (gChains[a].vz * t >> 12);
        if (t < 30) {
            s32 r2 = rsin(t * 68);
            gUnused7B10 = 5;
            v.vy -= r2 * 500 >> 12;
        }
        chainStepShort(gChains[a].trail, 0x14, 0, &v);
        r = 0;
    } else {
        r = 1;
        actorBoneMatrices((Actor *)gTargetActors[a]);
        actorWorldMatrices((Actor *)gTargetActors[a]);
        actorGetPointPos((Actor *)gTargetActors[a], 0x10, &q);
        v.vx = q.vx;
        v.vy = q.vy;
        v.vz = q.vz;
        chainStepShort(gChains[a].trail, 0x14, 0, &v);
        chainFollow((SVECTOR *)gChains[a].trail, 0x14, 0, &v);
    }
    chainDraw(gChains[a].trail, (s32 *)gOt);
    return r;
}

/* Every frame: move and draw the chains that hang from the caster. */
void programFrame(void) {
    SVECTOR p;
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
            p.vx = v.vx;
            p.vy = v.vy;
            p.vz = v.vz;
            switch (gChains[k].how) {
            case 0:
                chainStepBack(gChains[k].trail, gChains[k].gap, gChains[k].gravity, &p);
                break;
            case 1:
                gChainDrag.vx = 0;
                gChainDrag.vz = (rand() % 5 - 2) * 10;
                chainDrag((Pt *)gChains[k].trail, gChains[k].gap, gChains[k].gravity, &gChainDrag);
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
    T750C t = gDrawOwnGens;
    s32 i;
    u16 *p;
    u32 fp;
    for (i = 0; i < 13; i++) {
        while ((res = resourceFindNext(res, 0xA, t.t[i])) != 0) {
            fp = (u32)particleDrawOwn;
            p = particleFindCommand(((ParticleGen *)resourceData(res))->script, 0x48);
            p[2] = fp;
            p[3] = fp >> 16;
        }
    }
}

/* Draw function for a particle's model: this effect's own copy of the program's. */
void particleDrawOwn(Tk *a0) {
    Tk *s;
    MATRIX mt;
    SVECTOR r;
    MATRIX rm;
    MATRIX lm;
    s32 fl[2];
    s32 wd, f2;
    u8 c;
    Mo *m, *tex;
    s32 tm;
    u16 old;

    c = (u8)particleSetGte((Particle *)a0);
    s = a0;
    m = resourceData(s->res);
    m->depth = s->depth;
    m->color = s->color;
    if (s->fixedDepth) {
        old = gDepthShift;
        gDepthShift = 0xE;
    }
    if (s->draw) {
        Tk *t;
        tex = 0;
        t = s;
        if (*(s32 *)((u8 *)s + 0x94) & 0x70000) {
            mt = *gCameraMatrix;
            if (s->facing) {
                r.vx = 0;
                r.vy = ratan2(mt.m[2][0], mt.m[2][2]) & 0xFFF;
                r.vz = 0;
                RotMatrix(&r, &rm);
                MulMatrix(&mt, &rm);
            }
            if (s->upright) {
                mt.m[1][0] = 0;
                mt.m[1][1] = 0x1000;
                mt.m[1][2] = 0;
                mt.m[0][1] = 0;
                mt.m[2][1] = 0;
            }
            SetMulMatrix(&mt, &s->m);
        }
        wd = *(s32 *)((u8 *)t + 0x94);
        fl[0] = wd & 0x1FF;
        if (wd & 2) {
            tex = resourceData(t->mixWith);
            if (tex == 0) {
                fl[0] ^= 2;
            }
            t->mixTime += t->mixSpeed * (u16)gFrames;
            tm = curveTime(t->mixTime, t->curve);
        }
        if (c != 0) {
            return;
        }
        gReflectMatrix = &s->m;
        if (fl[0] & 8) {
            PushMatrix();
            MulMatrix0(&gParticleLight, gReflectMatrix, &lm);
            SetLightMatrix(&lm);
            SetColorMatrix(&gParticleLightColor);
            SetBackColor(0x20, 0x20, 0x20);
            PopMatrix();
        }
        if (s->fog && gFogOn != 0) {
            fl[0] |= 0x200;
        }
        modelDrawFlags(fl[0] | 0x400, (Model *)m, (Model *)tex, tm, gOt, t->fa8, t->fb8, (s32)t->window, s->blend, s->color);
    } else {
        if (c != 0) {
            return;
        }
        if (s->blend) {
            modelSetFlags(m, 2);
            modelSetBlend(m, s->blend - 1);
        } else {
            modelClearFlags(m, 2);
        }
        if (s->fog && gFogOn != 0) {
            modelSetDraw(resourceData(s->res), modelDrawFog);
        } else {
            modelResetDraw(resourceData(s->res));
        }
        modelDraw((Model *)m, gOt);
    }
    if (s->fixedDepth) {
        gDepthShift = (s16)old;
    }
}
