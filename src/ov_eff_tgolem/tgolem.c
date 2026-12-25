#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_SUSPEND = 0x100,   /* s takasa, s houbutu */
};

typedef struct {
    s16 t, dur;
    s32 far, near;
    Actor *obj;
    s16 amp, k;
} SuckIn;

extern SVECTOR gSuckInPoint; /* where the character is pulled to */
extern u8 gEffectCommands[];

void programStart(void);
void programFrame(void);
void suckIn(s32 mode, EffectMsg *msg);
void suckInTask(SuckIn *suck);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_SUSPEND runs the effect, others go to the default
 * handler. Modes 0, 1 and EFC_SUSPEND return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case EFC_SUSPEND:
        suckIn(mode, msg);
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

/* Start: add the commands and start the script. */
void programStart(void) {
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* Command SUSPEND: the actor of the effect is sucked in and its timeline "trap" starts. */
void suckIn(s32 mode, EffectMsg *msg) {
    Resource *res;
    SuckIn *task;
    res = fileFindResource(0x14, 0, (gEffectFile->flags) & 0x3F);
    task = taskAllocMust(0x14, suckInTask);
    task->t = 0;
    task->dur = (u16) (msg->u[2]);
    task->obj = resourceData(res);
    task->amp = (u16) (msg->u[4]);
    task->k = (u16) (msg->u[5]);
    timelineStartByName(0x70617274);
}

/* Suck a character into the point gSuckInPoint: a wave runs along the body and pulls the vertices it has passed. */
void suckInTask(SuckIn *suck) {
    VECTOR squares0, delta0, vec;
    SVECTOR place;
    VECTOR squares, delta;
    s32 nverts, nverts2, lim, k;
    Actor *actor = suck->obj;
    SVECTOR *v;
    s32 i, r, amp, part, w, ang, timeLeft;

    if (suck->t == 0) {
        s32 min = 0x7FFF;
        s32 max = 0;
        s32 i;
        SVECTOR *v;

        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        gVertsOut = gVertsDrawn = gVertBuffer;
        gDepthsOut = gDepthsDrawn = gDepthBuffer;
        actorCountVerts(actor, &nverts);
        v = gVertBuffer;
        for (i = 0; i != nverts; i++, v++) {
            delta0.vx = v->vx - gSuckInPoint.vx;
            delta0.vy = v->vy - gSuckInPoint.vy;
            delta0.vz = v->vz - gSuckInPoint.vz;
            Square0(&delta0, &squares0);
            r = SquareRoot0(squares0.vx + squares0.vy + squares0.vz);
            if (r < min) {
                min = r;
            }
            if (max < r) {
                max = r;
            }
        }
        suck->near = min;
        suck->far = max + (max - min) / 16;
    }
    suck->t += gFrames;
    if (suck->t > suck->dur) {
        actor->pos.vx = gSuckInPoint.vx << 12;
        actor->pos.vy = gSuckInPoint.vy << 12;
        actor->pos.vz = gSuckInPoint.vz << 12;
        taskFree(suck);
        return;
    }
    actorSetMotionSpeed(actor, gFrames << 6);
    actorUpdateMotion(actor);
    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    gVertsOut = gVertsDrawn = gVertBuffer;
    gDepthsOut = gDepthsDrawn = gDepthBuffer;
    actorGetPointPos(actor, 9, &vec);
    place.vx = vec.vx;
    place.vy = vec.vy;
    place.vz = vec.vz;
    lightsApply(&place, 0);
    if (actor->flags & 0x160) {
        actorSkin(actor, gVertsOut, gDepthsOut);
    } else {
        s16 codes;
        s32 cnt = actorFileCountMeshes(actor->model);

        codes = 0;

        for (part = 0; part < cnt; part++) {
            codes |= (&actor->colors[0].cd)[part * 4];
        }
        if (codes & 0x60) {
            actorSkin(actor, gVertsOut, gDepthsOut);
        } else {
            actorTransformVerts(actor, &gVertsOut);
        }
    }
    actorGetBox(actor, &actor->min, &actor->max);
    actorCountVerts(actor, &nverts2);
    amp = suck->amp;
    v = gVertBuffer;
    lim = (amp + amp / 2) * suck->t / suck->dur - (amp + amp / 2) + (actor->pos.vy >> 12) + amp / 2;
    k = suck->k;
    for (i = 0; i != nverts2; i++, v++) {
        delta.vx = v->vx - gSuckInPoint.vx;
        delta.vy = v->vy - gSuckInPoint.vy;
        delta.vz = v->vz - gSuckInPoint.vz;
        Square0(&delta, &squares);
        SquareRoot0(squares.vx + squares.vy + squares.vz);
        if (v->vy < lim) {
            part = (v->vy + amp + (actor->pos.vy >> 12)) * suck->dur / (amp + amp / 2);
            w = suck->t - part;
            timeLeft = suck->dur - part;
            w = (w << 10) / timeLeft;
            ang = w + 0x400;
            v->vx += delta.vx * rcos(ang) / 4096;
            v->vy += delta.vy * rcos(ang) / 4096 + rcos(w * 2 + 0x400) * k / 4096;
            v->vz += delta.vz * rcos(ang) / 4096;
        }
    }
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    actorDrawMeshes(actor, gOt);
    actor->flags |= 1;
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
