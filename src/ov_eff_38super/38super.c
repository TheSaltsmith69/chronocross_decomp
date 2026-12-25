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
    EffectMsg *placeMatrix = msg;
    BattleChar *who;
    SuckInStart *t;
    s32 i;

    switch (mode) {
    case EFC_TARGET_BAKYUMU:
        i = 0;
        while ((who = lookupTarget(i++)) != 0) {
            t = taskAllocMust(0x14, suckInTask);
            t->time = 0;
            t->duration = placeMatrix->u[2];
            t->actor = who->actor;
            t->amp = placeMatrix->h[4];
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
    SVECTOR rot;
    s32 i, n;
    u8 codes;

    gVertsOut = gVertsDrawn = gVertBuffer;
    gDepthsOut = gDepthsDrawn = gDepthBuffer;
    if (!(actor->flags & 1)) {
        actorGetPointPos(actor, 9, &v);
        rot.vx = v.vx;
        rot.vy = v.vy;
        rot.vz = v.vz;
        lightsApply(&rot, 0);
        if (actor->flags & 0x160) {
            actorSkin(actor, gVertsOut, gDepthsOut);
        } else {
            n = actorFileCountMeshes(actor->model);
            for (i = 0, codes = 0; i < n; i++) {
                codes |= ((u8 *)actor)[i * 4 + 0x37];
            }
            if (codes & 0x60) {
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
    VECTOR squares, delta, moved;
    SVECTOR place;
    VECTOR squares2, delta2;
    s32 nverts, nverts2;
    s32 i, j, count, thr, distance, distance2, nearest, farthest, cnt, ang;
    u8 codes;
    SVECTOR *vert, *vert2;
    Actor *actor = suck->actor;

    if (suck->time == 0) {
        nearest = 0x7FFF;
        farthest = 0;
        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        gVertsOut = gVertsDrawn = gVertBuffer;
        gDepthsOut = gDepthsDrawn = gDepthBuffer;
        actorCountVerts(actor, &nverts);
        vert = gVertBuffer;
        for (i = 0; i != nverts; i++, vert++) {
            delta.vx = vert->vx - gSuckInPoint.x;
            delta.vy = vert->vy - gSuckInPoint.y;
            delta.vz = vert->vz - gSuckInPoint.z;
            Square0(&delta, &squares);
            distance = SquareRoot0(squares.vx + squares.vy + squares.vz);
            if (distance < nearest) {
                nearest = distance;
            }
            if (farthest < distance) {
                farthest = distance;
            }
        }
        suck->near = nearest;
        suck->far = farthest + (farthest - nearest) / 16;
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
    actorGetPointPos(actor, 9, &moved);
    place.vx = moved.vx;
    place.vy = moved.vy;
    place.vz = moved.vz;
    lightsApply(&place, 0);
    if (actor->flags & 0x160) {
        actorSkin(actor, gVertsOut, gDepthsOut);
    } else {
        cnt = actorFileCountMeshes(actor->model);
        for (codes = 0, count = 0; count < cnt; count++) {
            codes |= ((u8 *)actor)[count * 4 + 0x37];
        }
        if (codes & 0x60) {
            actorSkin(actor, gVertsOut, gDepthsOut);
        } else {
            actorTransformVerts(actor, &gVertsOut);
        }
    }
    actorGetBox(actor, &actor->min, &actor->max);
    thr = suck->near + (suck->far - suck->near) * suck->time / suck->duration;
    actorCountVerts(actor, &nverts2);
    vert2 = gVertBuffer;
    for (j = 0; j != nverts2; j++, vert2++) {
        delta2.vx = vert2->vx - gSuckInPoint.x;
        delta2.vy = vert2->vy - gSuckInPoint.y;
        delta2.vz = vert2->vz - gSuckInPoint.z;
        Square0(&delta2, &squares2);
        distance2 = SquareRoot0(squares2.vx + squares2.vy + squares2.vz);
        if (distance2 < thr) {
            s32 w = suck->near, h = suck->duration, u, phase;

            u = distance2 - w;
            u *= h;
            u /= suck->far - w;
            phase = suck->time - u;
            h -= u;
            phase <<= 10;
            ang = phase / h + 0x400;
            vert2->vx += delta2.vx * rcos(ang) / 4096;
            vert2->vy += delta2.vy * rcos(ang) / 4096;
            vert2->vz += delta2.vz * rcos(ang) / 4096;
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
