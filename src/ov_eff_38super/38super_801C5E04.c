#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_TARGET_BAKYUMU = 0x100,   /* s lenge */
};

typedef struct {
    u16 time, duration;
    s32 amp, far, near;
    Actor *actor;         /* 0x10 */
} Tk;
typedef struct {
    s16 x, y, z;
} S3;
typedef struct {
    s16 time, duration;
    s32 amp, far, near;
    Actor *actor;         /* 0x10 */
} Tk2;

extern s32 gLastFrameTime;
extern u8 gEffectCommands[];
extern S3 gSuckInPoint; /* where the character is pulled to */
void fighterDrawParts(Actor *, s32);
void suckInTask(Tk2 *);

void vertsRipple(Actor *arg0);
void actorDrawRippling(Actor *k, u32 *ot);
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *a) {
    s32 ret;
    EffectMsg *e = a;
    BattleChar *ac;
    Tk *t;
    s32 i;

    switch (mode) {
    case EFC_TARGET_BAKYUMU:
        i = 0;
        while ((ac = lookupTarget(i++)) != 0) {
            t = taskAllocMust(0x14, suckInTask);
            t->time = 0;
            t->duration = e->u[2];
            t->actor = ac->actor;
            t->amp = e->h[4];
        }
        break;
    case 0:
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, a);
        break;
    default:
        ret = effectCommand(mode, a);
        break;
    }
    return ret;
}

/* A sideways ripple through the vertices; only actorDrawRippling uses it. */
void vertsRipple(Actor *arg0)
{
  s32 sp10;
  s32 temp_v0;
  s16 *var_s0;
  SVECTOR *var_s1;
  s32 var_s2;
  actorCountVerts(arg0, (s32 *)(s32) (&sp10));
  var_s1 = gVertBuffer;
  var_s2 = 0;
  if (sp10 != 0)
  {
    do
    {
      var_s2 += 1;
      var_s0 = (void *) (2 + ((s32) var_s1));
      temp_v0 = var_s1->vx;
      *var_s0 = ((u16) (*var_s0)) + (rsin((temp_v0 * 0x10) + (gLastFrameTime * 8)) >> 6);
      var_s1 = (void *) (8 + ((s32) var_s1));
      var_s0 += 8;
    }
    while (var_s2 != sp10);
  }
}

/* Draw a character with rippling vertices. Never used. */
void actorDrawRippling(Actor *k, u32 *ot) {
    VECTOR v;
    SVECTOR s;
    s32 i, n;
    u8 f;

    gVertsOut = gVertsDrawn = gVertBuffer;
    gDepthsOut = gDepthsDrawn = gDepthBuffer;
    if (!(k->flags & 1)) {
        actorGetPointPos(k, 9, &v);
        s.vx = v.vx;
        s.vy = v.vy;
        s.vz = v.vz;
        lightsApply(&s, 0);
        if (k->flags & 0x160) {
            actorSkin(k, gVertsOut, gDepthsOut);
        } else {
            n = actorFileCountMeshes(k->model);
            for (i = 0, f = 0; i < n; i++) {
                f |= ((u8 *)k)[i * 4 + 0x37];
            }
            if (f & 0x60) {
                actorSkin(k, gVertsOut, gDepthsOut);
            } else {
                actorTransformVerts(k, &gVertsOut);
            }
        }
        actorGetBox(k, (SVECTOR *)((u8 *)k + 0x1E4), (SVECTOR *)((u8 *)k + 0x1EC));
        vertsRipple(k);
        SetRotMatrix(gActorCamera);
        SetTransMatrix(gActorCamera);
        actorDrawMeshes(k, ot);
        if (k->flags & 0x200) {
            shadowDraw(k, ot);
        }
    }
}

/* Suck a character into the point gSuckInPoint, the nearest vertices first. */
void suckInTask(Tk2 *t) {
    VECTOR b, a, v;
    SVECTOR s;
    VECTOR b2, a2;
    s32 n, n2;
    s32 i, j, m, thr, d, e, lo, hi, cnt, ang;
    u8 f;
    SVECTOR *p, *p2;
    Actor *k = t->actor;

    if (t->time == 0) {
        lo = 0x7FFF;
        hi = 0;
        actorBoneMatrices(k);
        actorWorldMatrices(k);
        gVertsOut = gVertsDrawn = gVertBuffer;
        gDepthsOut = gDepthsDrawn = gDepthBuffer;
        actorCountVerts(k, &n);
        p = gVertBuffer;
        for (i = 0; i != n; i++, p++) {
            a.vx = p->vx - gSuckInPoint.x;
            a.vy = p->vy - gSuckInPoint.y;
            a.vz = p->vz - gSuckInPoint.z;
            Square0(&a, &b);
            d = SquareRoot0(b.vx + b.vy + b.vz);
            if (d < lo) {
                lo = d;
            }
            if (hi < d) {
                hi = d;
            }
        }
        t->near = lo;
        t->far = hi + (hi - lo) / 16;
    }
    t->time += gFrames;
    if (t->duration < t->time) {
        taskFree(t);
        return;
    }
    actorUpdateMotion(k);
    actorBoneMatrices(k);
    actorWorldMatrices(k);
    gVertsOut = gVertsDrawn = gVertBuffer;
    gDepthsOut = gDepthsDrawn = gDepthBuffer;
    actorGetPointPos(k, 9, &v);
    s.vx = v.vx;
    s.vy = v.vy;
    s.vz = v.vz;
    lightsApply(&s, 0);
    if (k->flags & 0x160) {
        actorSkin(k, gVertsOut, gDepthsOut);
    } else {
        cnt = actorFileCountMeshes(k->model);
        for (f = 0, m = 0; m < cnt; m++) {
            f |= ((u8 *)k)[m * 4 + 0x37];
        }
        if (f & 0x60) {
            actorSkin(k, gVertsOut, gDepthsOut);
        } else {
            actorTransformVerts(k, &gVertsOut);
        }
    }
    actorGetBox(k, &k->min, &k->max);
    thr = t->near + (t->far - t->near) * t->time / t->duration;
    actorCountVerts(k, &n2);
    p2 = gVertBuffer;
    for (j = 0; j != n2; j++, p2++) {
        a2.vx = p2->vx - gSuckInPoint.x;
        a2.vy = p2->vy - gSuckInPoint.y;
        a2.vz = p2->vz - gSuckInPoint.z;
        Square0(&a2, &b2);
        e = SquareRoot0(b2.vx + b2.vy + b2.vz);
        if (e < thr) {
            s32 w = t->near, h = t->duration, u, x0;

            u = e - w;
            u *= h;
            u /= t->far - w;
            x0 = t->time - u;
            h -= u;
            x0 <<= 10;
            ang = x0 / h + 0x400;
            p2->vx += a2.vx * rcos(ang) / 4096;
            p2->vy += a2.vy * rcos(ang) / 4096;
            p2->vz += a2.vz * rcos(ang) / 4096;
        }
    }
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    fighterDrawParts(k, (s32)gOt);
    k->flags |= 1;
}

void programStart(void) {
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    gSuckInPoint.x = 0;
    gSuckInPoint.y = -0x6C0;
    gSuckInPoint.z = 0;
}

void programFrame(void) {
}

void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
