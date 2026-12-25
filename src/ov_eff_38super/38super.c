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
} SuckInStart;
typedef struct {
    s16 x, y, z;
} Point3;
typedef struct {
    s16 time, duration;
    s32 amp, far, near;
    Actor *actor;         /* 0x10 */
} SuckIn;

extern s32 gLastFrameTime;
extern u8 gEffectCommands[];
extern Point3 gSuckInPoint; /* where the character is pulled to */
void fighterDrawParts(Actor *, s32);
void suckInTask(SuckIn *);

void vertsRipple(Actor *actor);
void actorDrawRippling(Actor *actor, u32 *ot);
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;
    EffectMsg *e = msg;
    BattleChar *who;
    SuckInStart *t;
    s32 i;

    switch (mode) {
    case EFC_TARGET_BAKYUMU:
        i = 0;
        while ((who = lookupTarget(i++)) != 0) {
            t = taskAllocMust(0x14, suckInTask);
            t->time = 0;
            t->duration = e->u[2];
            t->actor = who->actor;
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
        ret = effectCommand(2, msg);
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

/* A sideways ripple through the vertices; only actorDrawRippling uses it. */
void vertsRipple(Actor *actor) {
    s32 count;
    s32 x;
    s16 *y;
    SVECTOR *vert;
    s32 i;
    actorCountVerts(actor, (s32 *)(s32) (&count));
    vert = gVertBuffer;
    i = 0;
    if (count != 0) {
        do {
            i += 1;
            y = (void *) (2 + ((s32) vert));
            x = vert->vx;
            *y = ((u16) (*y)) + (rsin((x * 0x10) + (gLastFrameTime * 8)) >> 6);
            vert = (void *) (8 + ((s32) vert));
            y += 8;
        } while (i != count);
    }
}

/* Draw a character with rippling vertices. Never used. */
void actorDrawRippling(Actor *actor, u32 *ot) {
    VECTOR v;
    SVECTOR s;
    s32 i, n;
    u8 f;

    gVertsOut = gVertsDrawn = gVertBuffer;
    gDepthsOut = gDepthsDrawn = gDepthBuffer;
    if (!(actor->flags & 1)) {
        actorGetPointPos(actor, 9, &v);
        s.vx = v.vx;
        s.vy = v.vy;
        s.vz = v.vz;
        lightsApply(&s, 0);
        if (actor->flags & 0x160) {
            actorSkin(actor, gVertsOut, gDepthsOut);
        } else {
            n = actorFileCountMeshes(actor->model);
            for (i = 0, f = 0; i < n; i++) {
                f |= ((u8 *)actor)[i * 4 + 0x37];
            }
            if (f & 0x60) {
                actorSkin(actor, gVertsOut, gDepthsOut);
            } else {
                actorTransformVerts(actor, &gVertsOut);
            }
        }
        actorGetBox(actor, &actor->min, &actor->max);
        vertsRipple(actor);
        SetRotMatrix(gActorCamera);
        SetTransMatrix(gActorCamera);
        actorDrawMeshes(actor, ot);
        if (actor->flags & 0x200) {
            shadowDraw(actor, ot);
        }
    }
}

/* Suck a character into the point gSuckInPoint, the nearest vertices first. */
void suckInTask(SuckIn *suck) {
    VECTOR b, a, v;
    SVECTOR s;
    VECTOR b2, a2;
    s32 n, n2;
    s32 i, j, m, thr, d, e, lo, hi, cnt, ang;
    u8 f;
    SVECTOR *p, *p2;
    Actor *actor = suck->actor;

    if (suck->time == 0) {
        lo = 0x7FFF;
        hi = 0;
        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        gVertsOut = gVertsDrawn = gVertBuffer;
        gDepthsOut = gDepthsDrawn = gDepthBuffer;
        actorCountVerts(actor, &n);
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
        suck->near = lo;
        suck->far = hi + (hi - lo) / 16;
    }
    suck->time += gFrames;
    if (suck->duration < suck->time) {
        taskFree(suck);
        return;
    }
    actorUpdateMotion(actor);
    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    gVertsOut = gVertsDrawn = gVertBuffer;
    gDepthsOut = gDepthsDrawn = gDepthBuffer;
    actorGetPointPos(actor, 9, &v);
    s.vx = v.vx;
    s.vy = v.vy;
    s.vz = v.vz;
    lightsApply(&s, 0);
    if (actor->flags & 0x160) {
        actorSkin(actor, gVertsOut, gDepthsOut);
    } else {
        cnt = actorFileCountMeshes(actor->model);
        for (f = 0, m = 0; m < cnt; m++) {
            f |= ((u8 *)actor)[m * 4 + 0x37];
        }
        if (f & 0x60) {
            actorSkin(actor, gVertsOut, gDepthsOut);
        } else {
            actorTransformVerts(actor, &gVertsOut);
        }
    }
    actorGetBox(actor, &actor->min, &actor->max);
    thr = suck->near + (suck->far - suck->near) * suck->time / suck->duration;
    actorCountVerts(actor, &n2);
    p2 = gVertBuffer;
    for (j = 0; j != n2; j++, p2++) {
        a2.vx = p2->vx - gSuckInPoint.x;
        a2.vy = p2->vy - gSuckInPoint.y;
        a2.vz = p2->vz - gSuckInPoint.z;
        Square0(&a2, &b2);
        e = SquareRoot0(b2.vx + b2.vy + b2.vz);
        if (e < thr) {
            s32 w = suck->near, h = suck->duration, u, x0;

            u = e - w;
            u *= h;
            u /= suck->far - w;
            x0 = suck->time - u;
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
    fighterDrawParts(actor, (s32)gOt);
    actor->flags |= 1;
}

/* Start: add the commands and start the script; the targets are sucked in 1728 above the ground. */
void programStart(void) {
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    gSuckInPoint.x = 0;
    gSuckInPoint.y = -0x6C0;
    gSuckInPoint.z = 0;
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
