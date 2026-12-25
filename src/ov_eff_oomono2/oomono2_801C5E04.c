#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C7DA4, see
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
    s32 w0, f4, w8, wC, w10, w14;
    SVECTOR pos;
    s32 vx, vy, vz, pad2C, active, life;
    Pt trail[0x3C];
} Part;
typedef struct {
    s32 w0, w4, w8, wC;
} Ch;
typedef struct {
    u32 a : 6;
    u32 b : 1;
    u32 c : 1;
    u32 d : 24;
} Bf;
typedef struct {
    s32 w0, w4;
    Ch *w8;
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
typedef struct {
    u8 pad0[0x14];
    u8 *w14;
} Sp;
typedef struct {
    u8 pad0[0x7E];
    u16 h7E;
    u8 pad80[0x164];
    s32 w1E4[2];
    s32 w1EC;
} Mo;

extern s32 D_800A1204;
extern u8 D_801C7D8C[];
extern u8 D_801C7D98[];
extern u8 D_801C7DA4[];
extern s32 D_801C7DEC;
extern s32 D_801C7DF4;
extern VECTOR D_801C7E14;
extern Actor *D_801C7E24;
extern Actor *D_801C7E34[];
extern s32 D_801C7E4C;
extern BattleChar *D_801C7E50;
extern s32 D_801C7E74;
extern s32 D_801C7E78;
extern Part D_801C7E84[];
extern s32 D_801CCDE4[];
extern SVECTOR D_801CCE34;
extern VECTOR D_801CCE44;
s32 RotTransPers(Pt *, s32 *, s32 *, s32 *);
void resourceUse(Ch *);
void resourceMake(Ch *);

void chainStart(EffectMsg *eff);
void commandCtrl(EffectMsg *e);
void actorLoadTask(Hn *p);
void programStart(void);
void chainClear(u8 *arg0);
s32 chainLengthPrev(Pt *nodes, s32 n);
s32 chainLengthNext(Pt *arg0, s32 arg1);
s32 chainTooLong(Pt *arg0, s32 arg1, s32 arg2);
s32 chainPullToPrev(Pt *nodes, s32 len, s32 i);
void chainPullToNext(Pt *nodes, s32 len, s32 i);
void chainStep(Pt *parts, s32 arg1, s32 grav, SVECTOR *origin);
void chainStepShort(Pt *parts, s32 arg1, s32 grav, SVECTOR *origin);
void chainFollow(SVECTOR *parts, s32 arg1, s32 arg2, SVECTOR *origin);
void chainSwing(Pt *pts, s32 arg1, s32 gravity, SVECTOR *anchor);
void chainDrop(Pt *a, s32 b, s32 c, SVECTOR *d);
void chainShoot(Pt *a, s32 b, s32 c, SVECTOR *d);
void chainDraw(Pt *a, s32 *ot);
void chainPlace(s32 arg0, MATRIX *arg1);
void chainLaunch(s32 slot);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_CREATE/EFC_CTRL run the effects, others go to the
 * default handler. Modes 0, 1, EFC_CREATE and EFC_CTRL return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case EFC_CREATE:
        chainStart(arg1);
        break;
    case EFC_CTRL:
        commandCtrl(arg1);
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
    D_801CCDE4[slot] = eff->h[5];
    p = lookupCaster(0);
    cam = p->actor;
    D_801C7E50 = p;
    actorBoneMatrices(cam);
    actorWorldMatrices(cam);
    actorGetPointPos(cam, D_801C7E84[slot].w0, (VECTOR *)&m);
    for (i = 0; i < D_801CCDE4[slot]; i++) {
        Part *pt = &D_801C7E84[slot * 6 + i];
        pt->f4 = 0;
        pt->w8 = eff->h[2];
        pt->wC = 0;
        pt->w10 = 0;
        pt->w14 = 0;
        pt->w0 = eff->h[6];
        chainPlace(slot * 6 + i, &m);
    }
}

void commandCtrl(EffectMsg *e)
{
  VECTOR a;
  VECTOR d;
  SVECTOR b;
  VECTOR c;
  s32 k = e->h[4];
  s32 i;
  for (i = 0; i < D_801CCDE4[k]; i++)
  {
    s32 n = (k * 6) + i;
    if (e->h[6] > 0)
    {
      if (e)
      {
        D_801C7E84[n].wC = e->h[6];
      }
      else
      {
        D_801C7E84[n].wC = e->h[6];
      }
    }
    D_801C7E84[n].w10 = e->h[5] - (rand() % 20);
    D_801C7E84[n].w0 = e->h[8];
    D_801C7E84[n].w14 = e->h[7];
  }

  D_801C7E74 = 0;
  D_801C7E78 = e->h[2];
  if (e->h[7] == 1)
  {
    D_801C7E50 = lookupCaster(-1);
    actorGetPointPos(D_801C7E50->actor, 0x10, &a);
    b = D_801C7E84[0].trail[0].p;
    D_801CCE44.vx = a.vx - b.vx;
    D_801CCE44.vy = a.vy - b.vy;
    D_801CCE44.vz = a.vz - b.vz;
    D_801CCE44.vx /= D_801C7E78;
    D_801CCE44.vy /= D_801C7E78;
    D_801CCE44.vz /= D_801C7E78;
    D_801C7E50 = lookupCaster(0);
    actorGetPointPos(D_801C7E50->actor, e->h[8], &c);
    d.vx = a.vx - c.vx;
    d.vy = a.vy - c.vy;
    d.vz = a.vz - c.vz;
  }
}

void actorLoadTask(Hn *p) {
    Ch *q;
    Actor *m;
    BattleChar *o;
    s32 n, i, fl;

    if (filesLoading() == 0) {
        if (p->w4 == 0) {
            if (D_801C7E50->h10 != 2) {
                imagesLoad(p->w8, 1, 0x1C0, 0x100, 1, 0x100, 0xEE);
                DrawSync(0);
            }
            memFree(p->w8);
            p->w4++;
            fileSetDirectory(0xE);
            n = fileSize(p->w0 + 3);
            memNameNext(D_801C7D8C);
            p->w8 = memAlloc(n + 0x10, 1, 6);
            fileLoad(p->w0 + 3, p->w8 + 1, 0);
        } else {
            q = p->w8;
            memClear(q, 0x10);
            resourceInit((Resource *)q);
            ((Bf *)&q->w8)->a = 0xB;
            q->w4 = 0x30746361;
            ((Bf *)&q->w8)->c = 1;
            resourceAdd((Resource *)q, D_8006AF4C);
            q->wC = (s32)(q + 1);
            resourceUse(q);
            resourceMake(q);
            q = (Ch *)resourceFind(0x14, 0x30746361);
            if (q != 0) {
                m = resourceData((Resource *)q);
                m->flags |= 1;
                q = (Ch *)resourceFind(0x1A, 0x30746361);
                if (q != 0) {
                    scriptSetMore(m, resourceData((Resource *)q));
                    scriptStart(m, 0x80, 0);
                }
            }
            effectScriptStart();
            q = (Ch *)resourceFind(0x1A, 0x6E69616D);
            if (q != 0) {
                i = 0;
                while ((o = lookupCaster(i)) != 0) {
                    o->hC = 0x80;
                    scriptSetMore(o->actor, resourceData((Resource *)q));
                    scriptStart(o->actor, o->hC, o->b1A);
                    i++;
                }
                i = 0;
                while ((o = lookupTarget(i)) != 0) {
                    o->hC = 0x80;
                    scriptSetMore(o->actor, resourceData((Resource *)q));
                    i++;
                }
            }
            timelineStartByName(0x656E696C);
            taskFree(p);
            semaphoreDown();
            D_801C7E50 = lookupCaster(0);
            if (D_801C7E50->h10 == 2) {
                timelineStartByName(0x3273696D);
            }
        }
    }
}

void programStart(void) {
    Hn *t;
    s32 n, i;

    taskEndAllOf(actorLoadTask);
    t = taskAllocMust(0xC, actorLoadTask);
    t->w4 = 0;
    t->w0 = *(s16 *)((u8 *)((BattleChar *(*)())lookupAction)() + 0x2) * 3;
    fileSetDirectory(0xE);
    semaphoreUp();
    n = fileSize(t->w0 + 2);
    memNameNext(D_801C7D98);
    t->w8 = memAlloc(n, 1, 6);
    fileLoad(t->w0 + 2, t->w8, 0);
    toolsAddCommands(D_801C7DA4);
    i = 0;
    D_801C7DEC = 0;
    D_801C7E50 = lookupCaster(0);
    D_801C7E24 = D_801C7E50->actor;
    while ((D_801C7E50 = lookupTarget(i)) != 0) {
        D_801C7E34[i] = D_801C7E50->actor;
        i++;
    }
    D_801C7E4C = i;
    for (i = 0x13; i >= 0; i--) {
        D_801CCDE4[i] = 0;
    }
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
s32 chainLengthNext(Pt *arg0, s32 arg1) {
    s16 v[4];
    u8 *a;

    a = (u8 *)(arg1 * 16 + (s32)arg0);
    arg0 = (Pt *)(a + 0x10);
    v[0] = (u16)arg0->p.vx - *(u16 *)a;
    v[1] = (u16)arg0->p.vy - *(u16 *)(a + 2);
    v[2] = (u16)arg0->p.vz - *(u16 *)(a + 4);
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

/* Is the link before point arg2 at least arg1 long (squared)? */
s32 chainTooLong(Pt *arg0, s32 arg1, s32 arg2) {
    if (arg2 == 0) {
        return -1;
    }
    return chainLengthPrev(arg0, arg2) >= arg1;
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
void chainStep(Pt *parts, s32 arg1, s32 grav, SVECTOR *origin) {
    SVECTOR d;
    s32 i;

    d.vx = D_801CCE34.vx - origin->vx;
    d.vy = D_801CCE34.vy - origin->vy;
    d.vz = D_801CCE34.vz - origin->vz;
    parts->p = *origin;
    for (i = 1; i < 0x3C; i++) {
        parts[i].p.vy += grav * D_1F800010;
        parts[i].p.vx += parts[i].v.vx;
        parts[i].p.vy += parts[i].v.vy;
        parts[i].p.vz += parts[i].v.vz;
        chainPullToPrev(parts, arg1, i);
    }
}

/* Particle step: head snaps to ORIGIN, the rest move by their velocity plus gravity, then update. */
void chainStepShort(Pt *parts, s32 arg1, s32 grav, SVECTOR *origin) {
    SVECTOR d;
    s32 i;

    d.vx = D_801CCE34.vx - origin->vx;
    d.vy = D_801CCE34.vy - origin->vy;
    d.vz = D_801CCE34.vz - origin->vz;
    parts->p = *origin;
    for (i = 1; i < 0x3B; i++) {
        parts[i].p.vy += grav * D_1F800010;
        parts[i].p.vx += parts[i].v.vx;
        parts[i].p.vy += parts[i].v.vy;
        parts[i].p.vz += parts[i].v.vz;
        chainPullToPrev(parts, arg1, i);
    }
}

/* Particle trail: particles 58..1 follow the one before them, then the head moves to ORIGIN. */
void chainFollow(SVECTOR *parts, s32 arg1, s32 arg2, SVECTOR *origin) {
    SVECTOR d;
    s32 i;

    d.vx = D_801CCE34.vx - origin->vx;
    d.vy = D_801CCE34.vy - origin->vy;
    d.vz = D_801CCE34.vz - origin->vz;
    for (i = 0x3A; i > 0; i--) {
        chainPullToNext((Pt *)parts, arg1, i);
    }
    *parts = *origin;
}

/* Step the rope: integrate each point (gravity on Y), let chainPullToNext apply the
 * link constraints, recompute velocities from the move, then pin the end point. */
void chainSwing(Pt *pts, s32 arg1, s32 gravity, SVECTOR *anchor) {
    SVECTOR d;
    SVECTOR old;
    Pt *p;
    s32 i;
    s16 dt;
    s32 dx, dy, vy, dz;
    u16 g;

    d.vx = D_801CCE34.vx - anchor->vx;
    d.vy = D_801CCE34.vy - anchor->vy;
    d.vz = D_801CCE34.vz - anchor->vz;
    for (i = 58; i >= 0; i--) {
        p = &pts[i];
        old = p->p;
        dy = gravity * D_1F800010;
        g = D_1F800010;
        dx = (u16)p->v.vx * g;
        dz = (u16)p->v.vz * g;
        vy = (u16)p->v.vy * g;
        p->p.vy += dy;
        p->p.vx += dx;
        p->p.vz += dz;
        p->p.vy += vy;
        chainPullToNext(pts, arg1, i);
        dt = D_1F800010;
        if (dt != 0) {
            p->v.vx = (p->p.vx - old.vx) / dt >> 1;
            p->v.vy = (p->p.vy - old.vy) / dt >> 1;
            p->v.vz = (p->p.vz - old.vz) / dt >> 1;
        }
    }
    pts[59].p = *anchor;
}

void chainDrop(Pt *a, s32 b, s32 c, SVECTOR *d) {
    SVECTOR v;
    SVECTOR o;
    s32 i;

    v.vx = D_801CCE34.vx - d->vx;
    v.vy = D_801CCE34.vy - d->vy;
    v.vz = D_801CCE34.vz - d->vz;
    for (i = 0x3A; i >= 0; i--) {
        o = a[i].p;
        if (i == 0) {
            a->p.vy += c * D_1F800010 * 10;
        } else {
            a[i].p.vy += c * D_1F800010;
        }
        a[i].p.vx += a[i].v.vx * D_1F800010;
        a[i].p.vy += a[i].v.vy * D_1F800010;
        a[i].p.vz += a[i].v.vz * D_1F800010;
        if (a[i].p.vy >= 0) {
            a[i].p.vy = 0;
        }
        chainPullToNext(a, b, i);
        if (D_1F800010 != 0) {
            if (i != 0) {
                a[i].v.vx = (a[i].p.vx - o.vx) / D_1F800010 >> 1;
                a[i].v.vy = (a[i].p.vy - o.vy) / D_1F800010 >> 1;
                a[i].v.vz = (a[i].p.vz - o.vz) / D_1F800010 >> 1;
            } else {
                a->v.vx = (a->p.vx - o.vx) / D_1F800010 * 3 >> 2;
                a->v.vy = (a->p.vy - o.vy) / D_1F800010 * 3 >> 2;
                a->v.vz = (a->p.vz - o.vz) / D_1F800010 * 3 >> 2;
            }
        }
    }
    a[0x3B].p = *d;
    for (i = 1; i < 0x3A; i++) {
        chainPullToPrev(a, b, i);
    }
}

void chainShoot(Pt *a, s32 b, s32 c, SVECTOR *d) {
    VECTOR q;
    SVECTOR o;
    s32 i;

    a[0x3B].p = *d;
    if (D_801C7E74 < D_801C7E78) {
        a->p.vy += D_801CCE44.vy * D_1F800010;
        a->p.vx += D_801CCE44.vx * D_1F800010;
        a->p.vz += D_801CCE44.vz * D_1F800010;
    } else {
        D_801C7E50 = lookupCaster(-1);
        actorGetPointPos(D_801C7E50->actor, 0x10, &q);
        a->p.vx = q.vx;
        a->p.vy = q.vy;
        a->p.vz = q.vz;
    }
    for (i = 1; i < 0x3A; i++) {
        o = a[i].p;
        a[i].p.vy += c * D_1F800010;
        a[i].p.vx += a[i].v.vx * D_1F800010;
        a[i].p.vz += a[i].v.vz * D_1F800010;
        a[i].p.vy += a[i].v.vy * D_1F800010;
        chainPullToPrev(a, b, i);
        if (D_1F800010 != 0) {
            a[i].v.vx = (a[i].p.vx - o.vx) / D_1F800010 >> 1;
            a[i].v.vy = (a[i].p.vy - o.vy) / D_1F800010 >> 1;
            a[i].v.vz = (a[i].p.vz - o.vz) / D_1F800010 >> 1;
        }
    }
    for (i = 0x3A; i > 0; i--) {
        o = a[i].p;
        a[i].p.vy += c * D_1F800010;
        a[i].p.vx += a[i].v.vx * D_1F800010;
        a[i].p.vz += a[i].v.vz * D_1F800010;
        a[i].p.vy += a[i].v.vy * D_1F800010;
        chainPullToNext(a, b, i);
    }
}

#define D_1F800014 (sp->w14)

/* Draw the chain as lines with a brightness that flickers. */
void chainDraw(Pt *a, s32 *ot) {
    s32 p, flag;
    s32 dir, cnt, i, mx;
    Sp *sp;
    u32 v, old, z;
    Ln *l;
    Dm *d;

    cnt = 0;
    dir = 1;
    v = (rand() % 10) * 10 + 0x300;
    SetRotMatrix(D_8007ED6C);
    SetTransMatrix(D_8007ED6C);
    mx = 12;
    i = 0;
    sp = (Sp *)0x1F800000;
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
        SetSemiTrans(l, 3);
        AddPrim(&ot[z], l);
        d = (Dm *)D_1F800014;
        D_1F800014 = (u8 *)(d + 1);
        d->len = 1;
        d->c = 0xE1000220;
        AddPrim(&ot[z], d);
    }
}

/* Put all 60 points of a chain at one place. */
void chainPlace(s32 arg0, MATRIX *arg1) {
    s32 i;
    Part *base;
    s32 o;
    u8 *e;

    i = 0;
    base = D_801C7E84;
    o = arg0 * 0x3F8;
    do {
        e = (u8 *)o + (s32)base;
        *(u16 *)(e + 0x38) = arg1->m[0][0];
        *(u16 *)(e + 0x3A) = arg1->m[0][2];
        *(u16 *)(e + 0x3C) = arg1->m[1][1];
        *(s16 *)(e + 0x40) = 0;
        *(s16 *)(e + 0x42) = 0;
        *(s16 *)(e + 0x44) = 0;
        o += 0x10;
        i++;
    } while (i < 0x3C);
}

/* Launch beam `slot`: start at joint 7 of model D_801C7E24, aim at joint 16 of the
 * slot's model over 700 steps, fill its trail with the start point and set its life. */
void chainLaunch(s32 slot) {
    SVECTOR to;
    SVECTOR from;
    u8 unused[24];
    VECTOR v;
    s32 dx, dy, dz;
    s32 dist;
    s32 i;

    actorBoneMatrices(D_801C7E34[slot]);
    actorWorldMatrices(D_801C7E34[slot]);
    actorGetPointPos(D_801C7E34[slot], 16, &v);
    to.vx = v.vx;
    to.vy = v.vy;
    to.vz = v.vz;
    actorBoneMatrices(D_801C7E24);
    actorWorldMatrices(D_801C7E24);
    actorGetPointPos(D_801C7E24, 7, &v);
    from.vx = v.vx;
    from.vy = v.vy;
    from.vz = v.vz;
    D_801C7E84[slot].vx = ((to.vx - from.vx) << 12) / 700;
    D_801C7E84[slot].vy = ((to.vy - from.vy) << 12) / 700;
    D_801C7E84[slot].vz = ((to.vz - from.vz) << 12) / 700;
    D_801C7E84[slot].pos = from;
    dx = to.vx - from.vx;
    dy = to.vy - from.vy;
    dz = to.vz - from.vz;
    dist = SquareRoot0(dx * dx + dy * dy + dz * dz);
    D_801C7DF4 = dist / 120;
    for (i = 0; i < 60; i++) {
        D_801C7E84[slot].trail[i].p = from;
    }
    D_801C7E84[slot].f4 = 0;
    D_801C7E84[slot].active = 1;
    D_801C7E84[slot].life = (dist - 100) / 10000;
}

void programFrame(void) {
    SVECTOR v;
    u8 pad[16];
    VECTOR q;
    Mo *o;
    BattleChar *r;
    s32 i, j;

    D_801C7DEC += D_1F800010;
    r = lookupCaster(-1);
    D_801C7E50 = r;
    if (r != 0) {
        o = (Mo *)r->actor;
        if (o->h7E != 0) {
            actorUpdateMotion((Actor *)o);
            actorBoneMatrices((Actor *)o);
            actorWorldMatrices((Actor *)o);
            actorGetBox((Actor *)o, (SVECTOR *)o->w1E4, (SVECTOR *)&o->w1EC);
        }
    }
    D_801C7E50 = lookupCaster(0);
    if (D_801C7E50->h10 == 2) {
        o->h7E = 1;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < D_801CCDE4[i]; j++) {
            s32 k = i * 6 + j;
            D_801C7E84[k].f4 += D_1F800010;
            if (D_801C7E84[k].f4 > D_801C7E84[k].w8) {
                D_801CCDE4[i] = 0;
            }
            actorBoneMatrices(D_801C7E24);
            actorWorldMatrices(D_801C7E24);
            actorGetPointPos(D_801C7E24, D_801C7E84[k].w0, &q);
            v.vx = q.vx;
            v.vy = q.vy;
            v.vz = q.vz;
            switch (D_801C7E84[k].w14) {
            case 0:
                chainSwing(D_801C7E84[k].trail, D_801C7E84[k].wC, D_801C7E84[k].w10, &v);
                break;
            case 1:
                D_801C7E74 += D_1F800010;
                chainShoot(D_801C7E84[k].trail, D_801C7E84[k].wC, D_801C7E84[k].w10, &v);
                break;
            }
            chainDraw(D_801C7E84[k].trail, (s32 *)D_8007EE0C);
        }
    }
    if (D_1F800010 != 0) {
        D_801C7E14 = q;
    }
}

void programEnd(void) {
    toolsRemoveCommands(D_801C7DA4);
}
