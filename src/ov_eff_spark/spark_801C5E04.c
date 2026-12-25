#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C78CC, see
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
    s32 w0, w4, w8, wC, w10, w14, w18;
    SVECTOR v1C;
    VECTOR v24;
    s32 w34, w38;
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
typedef struct {
    u8 pad0[0x14];
    u8 *w14;
} Sp;
typedef struct {
    u8 pad0[0xE];
    s16 hE;
} Bn;

extern s32 D_800A1204;
extern s16 D_800A1288;
extern u8 D_801C78CC[];
extern s32 D_801C7914;
extern s32 D_801C7940[];
extern s32 D_801C7958[];
extern VECTOR D_801C7988;
extern Actor *D_801C7998;
extern s32 D_801C79A8[];
extern s32 D_801C79C0;
extern BattleChar *D_801C79C4;
extern VECTOR D_801C79E8;
extern s32 D_801C79F8;
extern El D_801C7A08[];
extern s32 D_801CC9B8[];
extern SVECTOR D_801CCA08;
s32 RotTransPers(VECTOR *, s32 *, s32 *, s32 *);
void timelineStartNow(Bn *, s32);

void chainStart(EffectMsg *eff);
void commandLineControl(EffectMsg *a);
void programStart(void);
void chainClear(u8 *arg0);
s32 chainLengthPrev(Node *nodes, s32 n);
s32 chainLengthNext(Node *arg0, s32 arg1);
s32 chainTooLong(Node *arg0, s32 arg1, s32 arg2);
s32 chainPullToPrev(Node *nodes, s32 len, s32 i);
s32 chainPullToNext(Node *nodes, s32 len, s32 i);
void chainStep(Node *parts, s32 arg1, s32 grav, SVECTOR *origin);
void chainStretch(Node *a, s32 b, s32 c, SVECTOR *src);
void chainFollow(SVECTOR *parts, s32 arg1, s32 arg2, SVECTOR *origin);
void chainStepBack(Node *parts, s32 arg1, s32 grav, SVECTOR *origin);
void chainDrag(Pt *p, s32 b, s32 c, VECTOR *v);
void chainDraw(VECTOR *a, s32 *ot);
void chainPlace(s32 arg0, MATRIX *arg1);
void chainLaunch(s32 i);
s32 chainAttack(s32 k);
void particlePointSet(Resource *arg0, SVECTOR *arg1);
void genAttachToTarget(Resource *arg0, s32 arg1);
void chainCurrentRun(s32 a);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_LINE_CREATE/EFC_LINE_CONTROL run the effects,
 * others go to the default handler. Modes 0, 1, EFC_LINE_CREATE and EFC_LINE_CONTROL return `ret` unset (the original
 * returns $s1). */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case EFC_LINE_CREATE:
        chainStart(arg1);
        break;
    case EFC_LINE_CONTROL:
        commandLineControl(arg1);
        break;
    case 0:
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, arg1);
        break;
    default:
        ret = effectCommand(mode, arg1);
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
    BattleChar *p;
    s32 i;

    slot = eff->h[4];
    D_801CC9B8[slot] = D_801C79C0;
    p = lookupCaster(0);
    cam = p->actor;
    D_801C79C4 = p;
    actorBoneMatrices(cam);
    actorWorldMatrices(cam);
    actorGetPointPos(cam, D_801C7A08[slot].w0, (VECTOR *)&m);
    for (i = 0; i < D_801CC9B8[slot]; i++) {
        El *pt = &D_801C7A08[slot * 6 + i];
        pt->w4 = 0;
        pt->w8 = eff->h[2];
        pt->w10 = 0;
        pt->w14 = 0;
        pt->w18 = 0;
        pt->w0 = eff->h[6];
        chainPlace(slot * 6 + i, &m);
    }
}

void commandLineControl(EffectMsg *a) {
    s32 i, t;
    EffectMsg *q;
    q = a;
    t = q->h[4];

    for (i = 0; i < D_801CC9B8[t]; i++) {
        s32 e;
        s32 n = t * 6 + i;
        El *p = &D_801C7A08[n];

        p->w10 = q->h[6];
        p->w14 = q->h[5] - rand() % 20;
        p->w0 = q->h[8];
        e = q->h[7];
        p->wC = 0;
        p->w18 = e;
        if (e != 0) {
            D_801C79F8 = q->h[2];
            chainLaunch(n);
        }
    }
}

void programStart(void) {
    s32 i;
    BattleChar *p, *q;
    D_801C7914 = 0;
    p = lookupCaster(0);
    D_801C79C4 = p;
    D_801C7998 = p->actor;
    i = 0;
    while ((D_801C79C4 = lookupTarget(i)) != 0) {
        D_801C79A8[i] = (s32)D_801C79C4->actor;
        i++;
    }
    D_801C79C0 = i;
    for (i = 0x13; i >= 0; i--) {
        D_801CC9B8[i] = 0;
    }
    toolsAddCommands(D_801C78CC);
    effectScriptStart();
    q = lookupCaster(0);
    D_801C79C4 = q;
    q->hC = 0x80;
    scriptStart(q->actor, 0x80, q->b1A);
}

/* Set all 60 points of the chain and their speeds to 0. */
void chainClear(u8 *arg0)
{
  s32 var_v1;
  u8 *var_a0;
  var_v1 = 0;
  do
  {
    *((s16 *) ((arg0) + var_v1 * 0x10)) = 0;
    *((s16 *) (((arg0) + var_v1 * 0x10) + 2)) = 0;
    *((s16 *) (((arg0) + var_v1 * 0x10) + 4)) = 0;
    *((s16 *) (((arg0) + var_v1 * 0x10) + 8)) = 0;
    *((s16 *) (((arg0) + var_v1 * 0x10) + 0xA)) = 0;
    *((s16 *) (((arg0) + var_v1 * 0x10) + 0xC)) = 0;
    var_v1 += 1;
  }
  while (var_v1 < 0x3C);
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
s32 chainLengthNext(Node *arg0, s32 arg1) {
    s16 v[4];
    u8 *a;

    a = (u8 *)(arg1 * 16 + (s32)arg0);
    arg0 = (Node *)(a + 0x10);
    v[0] = (u16)arg0->p.vx - *(u16 *)a;
    v[1] = (u16)arg0->p.vy - *(u16 *)(a + 2);
    v[2] = (u16)arg0->p.vz - *(u16 *)(a + 4);
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

/* Is the link before point arg2 at least arg1 long (squared)? */
s32 chainTooLong(Node *arg0, s32 arg1, s32 arg2) {
    if (arg2 == 0) {
        return -1;
    }
    return chainLengthPrev(arg0, arg2) >= arg1;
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
void chainStep(Node *parts, s32 arg1, s32 grav, SVECTOR *origin) {
    SVECTOR d;
    s32 i;

    d.vx = D_801CCA08.vx - origin->vx;
    d.vy = D_801CCA08.vy - origin->vy;
    d.vz = D_801CCA08.vz - origin->vz;
    parts->p = *origin;
    for (i = 1; i < 0x3C; i++) {
        parts[i].p.vy += grav * D_1F800010;
        parts[i].p.vx += parts[i].v.vx;
        parts[i].p.vy += parts[i].v.vy;
        parts[i].p.vz += parts[i].v.vz;
        chainPullToPrev(parts, arg1, i);
    }
}

/* Pull the chain out behind its head. */
void chainStretch(Node *a, s32 b, s32 c, SVECTOR *src) {
    SVECTOR v;
    s32 i;

    v.vx = (u16)D_801CCA08.vx - (u16)src->vx;
    v.vy = (u16)D_801CCA08.vy - (u16)src->vy;
    v.vz = (u16)D_801CCA08.vz - (u16)src->vz;
    *(SVECTOR *)a = *src;
    for (i = 1; i < 0x3B; i++) {
        s32 dt = D_1F800010;
        s32 d5 = dt * 5;

        a[i].p.vy += c * dt;
        a[i].p.vx += D_801C79E8.vx * i * d5 >> 24;
        a[i].p.vy += D_801C79E8.vy * i * d5 >> 24;
        a[i].p.vz += D_801C79E8.vz * i * d5 >> 24;
        chainPullToPrev(a, b, i);
    }
}

/* Particle trail: particles 58..1 follow the one before them, then the head moves to ORIGIN. */
void chainFollow(SVECTOR *parts, s32 arg1, s32 arg2, SVECTOR *origin) {
    SVECTOR d;
    s32 i;

    d.vx = D_801CCA08.vx - origin->vx;
    d.vy = D_801CCA08.vy - origin->vy;
    d.vz = D_801CCA08.vz - origin->vz;
    for (i = 0x3A; i > 0; i--) {
        chainPullToNext((Node *)parts, arg1, i);
    }
    *parts = *origin;
}

/* Particle step, tail first: each particle moves by its velocity plus gravity, then the head
   snaps to ORIGIN. */
void chainStepBack(Node *parts, s32 arg1, s32 grav, SVECTOR *origin) {
    SVECTOR d;
    s32 i;

    d.vx = D_801CCA08.vx - origin->vx;
    d.vy = D_801CCA08.vy - origin->vy;
    d.vz = D_801CCA08.vz - origin->vz;
    for (i = 0x3A; i >= 0; i--) {
        parts[i].p.vy += grav * D_1F800010;
        parts[i].p.vx += parts[i].v.vx;
        parts[i].p.vy += parts[i].v.vy;
        parts[i].p.vz += parts[i].v.vz;
        chainPullToNext(parts, arg1, i);
    }
    parts[0x3B].p = *origin;
}

/* Move the free end; the rest falls slower and is pulled along. */
void chainDrag(Pt *p, s32 b, s32 c, VECTOR *v) {
    s32 i, t, u;

    p[59].y += c * D_1F800010;
    p[59].x += v->vx * D_1F800010;
    p[59].z += v->vz * D_1F800010;
    for (i = 58; i >= 0; i--) {
        t = c * D_1F800010;
        p[i].y += t / 5;
        chainPullToNext((Node *)p, b, i);
    }
}

#define D_1F800014 (sp->w14)

/* Draw the chain as lines with a brightness that flickers. */
void chainDraw(VECTOR *a, s32 *ot) {
    s32 p, flag;
    s32 dir, cnt, i, mx;
    Sp *sp;
    u32 v, old, z;
    Ln *l;
    Dm *d;

    cnt = 0;
    dir = 1;
    v = (rand() % 10) * 10 + 0x500;
    SetRotMatrix(D_8007ED6C);
    SetTransMatrix(D_8007ED6C);
    mx = 12;
    i = 0;
    sp = (Sp *)0x1F800000;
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
        l = (Ln *)D_1F800014;
        D_1F800014 = (u8 *)(l + 1);
        z = (u32)(RotTransPers(&a[i], &l->xy0, &p, &flag) + RotTransPers(&a[i + 1], &l->xy1, &p, &flag)) >> 1;
        z >>= D_800A1204;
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
        d = (Dm *)D_1F800014;
        D_1F800014 = (u8 *)(d + 1);
        d->len = 1;
        d->c = 0xE1000220;
        AddPrim(&ot[z], d);
    }
}

/* Put all 60 points of a chain at one place. */
void chainPlace(s32 arg0, MATRIX *arg1)
{
  s32 var_a0;
  s32 var_a2;
  u8 *temp_v1;
  s32 *__base_D_801C7A08;
  var_a2 = 0;
  __base_D_801C7A08 = (s32 *)D_801C7A08;
  var_a0 = arg0 * 0x3FC;
  do
  {
    temp_v1 = (void *) var_a0;
    temp_v1 = (void *) ((temp_v1) + ((s32) __base_D_801C7A08));
    *((u16 *) (temp_v1 + 0x3C)) = (u16) ((u16)arg1->m[0][0]);
    *((u16 *) (temp_v1 + 0x3E)) = (u16) ((u16)arg1->m[0][2]);
    *((u16 *) (temp_v1 + 0x40)) = (u16) ((u16)arg1->m[1][1]);
    var_a0 += 0x10;
    var_a2 += 1;
  }
  while (var_a2 < 0x3C);
}

void chainLaunch(s32 i) {
    SVECTOR a, b;
    s32 unused[6];
    VECTOR v;
    s32 r;

    actorBoneMatrices((Actor *)D_801C79A8[i]);
    actorWorldMatrices((Actor *)D_801C79A8[i]);
    actorGetPointPos((Actor *)D_801C79A8[i], 0x10, &v);
    a.vx = v.vx;
    a.vy = v.vy;
    a.vz = v.vz;
    actorBoneMatrices(D_801C7998);
    actorWorldMatrices(D_801C7998);
    actorGetPointPos(D_801C7998, 7, &v);
    b.vx = v.vx;
    b.vy = v.vy;
    b.vz = v.vz;
    D_801C7A08[i].v24.vx = ((a.vx - b.vx) << 12) / D_801C79F8;
    D_801C7A08[i].v24.vy = ((a.vy - b.vy) << 12) / D_801C79F8;
    D_801C7A08[i].v24.vz = ((a.vz - b.vz) << 12) / D_801C79F8;
    D_801C7A08[i].v1C = b;
    r = SquareRoot0((a.vx - b.vx) * (a.vx - b.vx) + (a.vy - b.vy) * (a.vy - b.vy) + (a.vz - b.vz) * (a.vz - b.vz));
    D_801C7A08[i].wC = 0;
    D_801C7A08[i].w34 = 1;
    D_801C7A08[i].w10 = r / 120;
    D_801C7A08[i].w38 = (r - D_801C79F8) / (D_801C79F8 * D_801C79F8);
}

/* A chain flies at its target and holds on to it; 1 when it is there. */
s32 chainAttack(s32 k) {
    SVECTOR s;
    s32 unused[4];
    VECTOR v;
    s32 m, t;

    if (D_801C7A08[k].wC < 16) {
        D_801C7A08[k].wC += D_1F800010;
        D_801C79E8 = D_801C7A08[k].v24;
        m = D_1F800010 * 200;
        D_801C7A08[k].v24.vx += D_801C7A08[k].v24.vx * m >> 12;
        D_801C7A08[k].v24.vy += D_801C7A08[k].v24.vy * m >> 12;
        D_801C7A08[k].v24.vz += D_801C7A08[k].v24.vz * m >> 12;
        t = D_801C7A08[k].wC;
        s.vx = D_801C7A08[k].v1C.vx + (D_801C7A08[k].v24.vx * t >> 12);
        s.vy = D_801C7A08[k].v1C.vy + (D_801C7A08[k].v24.vy * t >> 12);
        s.vz = D_801C7A08[k].v1C.vz + (D_801C7A08[k].v24.vz * t >> 12);
        D_801C7A08[k].w14 = 0;
        chainStretch(D_801C7A08[k].trail, D_801C7A08[k].w10, 0, &s);
        return 0;
    }
    if (D_800A1288 != 0) {
        chainCurrentRun(k);
    }
    D_801C7A08[k].wC += D_1F800010;
    actorBoneMatrices((Actor *)D_801C79A8[k]);
    actorWorldMatrices((Actor *)D_801C79A8[k]);
    actorGetPointPos((Actor *)D_801C79A8[k], 0x10, &v);
    s.vx = v.vx;
    s.vy = v.vy;
    s.vz = v.vz;
    chainStretch(D_801C7A08[k].trail, D_801C7A08[k].w10, D_801C7A08[k].w14, &s);
    chainFollow((SVECTOR *)D_801C7A08[k].trail, D_801C7A08[k].w10, D_801C7A08[k].w14, &s);
    return 1;
}

void particlePointSet(Resource *arg0, SVECTOR *arg1)
{
  u8 *temp_v0;
  temp_v0 = particleFindCommand((u8 *)*((s32 *) ((resourceData(arg0)) + 0x14)), 0xA);
  *((u16 *) (temp_v0 + 2)) = (u16) ((u16)arg1->vx);
  *((u16 *) (temp_v0 + 4)) = (u16) ((u16)arg1->vy);
  *((u16 *) (temp_v0 + 6)) = (u16) ((u16)arg1->vz);
}

/* The particle generator arg0 moves with target arg1. Never used. */
void genAttachToTarget(Resource *arg0, s32 arg1)
{
  *((s8 *) ((particleFindCommand((u8 *)*((s32 *) ((resourceData(arg0)) + 0x14)), 0x39)) + 2)) = (s8) (arg1 + 0xD);
}

/* Send sparks along the chain to the target; when they are there, start its "hit1" script. */
void chainCurrentRun(s32 a) {
    SVECTOR p, t, o, d;
    Resource *h, *s;
    Bn *q;
    s32 i;

    p.vx = D_801C7A08[a].trail[59].p.vx;
    p.vy = D_801C7A08[a].trail[59].p.vy;
    p.vz = D_801C7A08[a].trail[59].p.vz;
    t.vx = D_801C7A08[a].trail[0].p.vx;
    t.vy = D_801C7A08[a].trail[0].p.vy;
    t.vz = D_801C7A08[a].trail[0].p.vz;
    d.vx = ((t.vx - p.vx) << 5) / 40;
    d.vy = ((t.vy - p.vy) << 5) / 40;
    d.vz = ((t.vz - p.vz) << 5) / 40;
    o.vx = p.vx + ((d.vx * D_801C7958[a]) >> 5);
    o.vy = p.vy + ((d.vy * D_801C7958[a]) >> 5);
    o.vz = p.vz + ((d.vz * D_801C7958[a]) >> 5);
    D_801C7958[a] += D_1F800010;
    if (D_801C7958[a] > 40 && D_801C7940[a] < 2) {
        h = resourceFind(0x10, 0x31746968);
        if (a != 0) {
            s = timelineCopy(h, 1);
            timelineSetTargets(resourceData(s), 0, a);
            timelineStartNow(resourceData(s), h->name);
        } else {
            timelineStartNow(resourceData(h), h->name);
        }
        if (a == D_801C79C0 - 1) {
            D_800A1288 = 0;
        }
        D_801C7940[a] = 2;
    }
    if (D_801C7940[a] == 0) {
        h = resourceFind(0xA, 0x30303074);
        particlePointSet(h, &d);
        genSetPos(h, &p);
        if (h != 0) {
            q = resourceData(h);
            for (i = 0; i < q->hE; i++) {
                genMakeParticle(q);
            }
        }
        D_801C7940[a] = 1;
    }
}

void programFrame(void) {
    SVECTOR s;
    s32 unused[4];
    VECTOR v;
    s32 i, j, k;

    D_801C7914 += D_1F800010;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < D_801CC9B8[i]; j++) {
            k = i * 6 + j;
            D_801C7A08[k].w4 += D_1F800010;
            if (D_801C7A08[k].w8 < D_801C7A08[k].w4) {
                D_801CC9B8[i] = 0;
            }
            actorBoneMatrices(D_801C7998);
            actorWorldMatrices(D_801C7998);
            actorGetPointPos(D_801C7998, D_801C7A08[k].w0, &v);
            s.vx = v.vx;
            s.vy = v.vy;
            s.vz = v.vz;
            switch (D_801C7A08[k].w18) {
            case 0:
                chainStepBack(D_801C7A08[k].trail, D_801C7A08[k].w10, D_801C7A08[k].w14, &s);
                break;
            case 1:
                D_801C7A08[k].trail[59].p = s;
                chainAttack(k);
                break;
            }
            chainDraw((VECTOR *)D_801C7A08[k].trail, (s32 *)D_8007EE0C);
        }
    }
    if (D_1F800010 != 0) {
        D_801C7988 = v;
    }
}

void programEnd(void) {
    toolsRemoveCommands(D_801C78CC);
}
