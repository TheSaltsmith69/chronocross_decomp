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

extern Resource *gOpenFile;
extern u8 gEffectCommands[];
extern SVECTOR gSuckInPoint; /* where the character is pulled to */

void programStart(void);
void programEnd(void);
void programFrame(void);
void suckIn(s32 mode, EffectMsg *msg);
void suckInTask(SuckIn *suck);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0x6A:
        if (gOpenFile != 0) {
            fileClose(gOpenFile);
            memFree(gOpenFile);
            gOpenFile = 0;
        }
        ret = effectCommand(0x6A, msg);
        break;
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

/* Start: add the commands, unpack and open the file inside the effect's file and start the script. */
void programStart(void) {
    Resource *res;
    Resource *file;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    res = resourceFind(0x25, 0x65726874);
    if (res != 0) {
        file = unpackNew(resourceData(res), 0);
        gOpenFile = file;
        fileOpen(file);
        fileUseAll(gOpenFile);
        fileDropAfterDraw(gOpenFile);
        fileMakeAll(gOpenFile);
    }
}

/* End: take the commands away and close the unpacked file. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    if (gOpenFile != 0) {
        fileClose(gOpenFile);
        memFree(gOpenFile);
        gOpenFile = 0;
    }
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* Command SUSPEND: the actor of the effect is sucked in and its timeline "trap" starts. */
void suckIn(s32 mode, EffectMsg *msg) {
    Resource *res = fileFindResource(0x14, 0, gEffectFile->flags & 0x3F);
    SuckIn *suck = taskAllocMust(0x14, suckInTask);
    suck->t = 0;
    suck->dur = msg->h[2];
    suck->obj = resourceData(res);
    suck->amp = msg->h[4];
    suck->k = msg->h[5];
    res = resourceFind(0xA, 0x32666C77);
    genKill(res);
    timelineStartByName(0x70617274);
}

/* Suck a character into the point gSuckInPoint: a wave runs along the body and pulls the vertices it has passed. */
void suckInTask(SuckIn *suck) {
    VECTOR sq0, d0, vec;
    SVECTOR sv;
    VECTOR sq, d;
    s32 n0, n1, lim, k;
    Actor *actor = suck->obj;
    SVECTOR *v;
    s32 i, r, amp, a, w, ang, c;

    if (suck->t == 0) {
        s32 min = 0x7FFF;
        s32 max = 0;
        s32 i;
        SVECTOR *v;

        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        gVertsOut = gVertsDrawn = gVertBuffer;
        gDepthsOut = gDepthsDrawn = gDepthBuffer;
        actorCountVerts(actor, &n0);
        v = gVertBuffer;
        for (i = 0; i != n0; i++, v++) {
            d0.vx = v->vx - gSuckInPoint.vx;
            d0.vy = v->vy - gSuckInPoint.vy;
            d0.vz = v->vz - gSuckInPoint.vz;
            Square0(&d0, &sq0);
            r = SquareRoot0(sq0.vx + sq0.vy + sq0.vz);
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
    actorSetMotionSpeed(actor, gFrames << 2);
    actorUpdateMotion(actor);
    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    gVertsOut = gVertsDrawn = gVertBuffer;
    gDepthsOut = gDepthsDrawn = gDepthBuffer;
    actorGetPointPos(actor, 9, &vec);
    sv.vx = vec.vx;
    sv.vy = vec.vy;
    sv.vz = vec.vz;
    lightsApply(&sv, 0);
    if (actor->flags & 0x160) {
        actorSkin(actor, gVertsOut, gDepthsOut);
    } else {
        s16 f;
        s32 cnt = actorFileCountMeshes(actor->model);

        f = 0;

        for (a = 0; a < cnt; a++) {
            f |= (&actor->colors[0].cd)[a * 4];
        }
        if (f & 0x60) {
            actorSkin(actor, gVertsOut, gDepthsOut);
        } else {
            actorTransformVerts(actor, &gVertsOut);
        }
    }
    actorGetBox(actor, &actor->min, &actor->max);
    actorCountVerts(actor, &n1);
    amp = suck->amp;
    v = gVertBuffer;
    lim = (amp + amp / 2) * suck->t / suck->dur - (amp + amp / 2) + (actor->pos.vy >> 12) + amp / 2;
    k = suck->k;
    for (i = 0; i != n1; i++, v++) {
        d.vx = v->vx - gSuckInPoint.vx;
        d.vy = v->vy - gSuckInPoint.vy;
        d.vz = v->vz - gSuckInPoint.vz;
        Square0(&d, &sq);
        SquareRoot0(sq.vx + sq.vy + sq.vz);
        if (v->vy < lim) {
            a = (v->vy + amp + (actor->pos.vy >> 12)) * suck->dur / (amp + amp / 2);
            w = suck->t - a;
            c = suck->dur - a;
            w = (w << 10) / c;
            ang = w + 0x400;
            v->vx += d.vx * rcos(ang) / 4096;
            v->vy += d.vy * rcos(ang) / 4096 + rcos(w * 2 + 0x400) * k / 4096;
            v->vz += d.vz * rcos(ang) / 4096;
        }
    }
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    actorDrawMeshes(actor, gOt);
    actor->flags |= 1;
}
