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
void programFrame(void);
void suckIn(s32 mode, EffectMsg *msg);
void suckInTask(SuckIn *wk);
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

/* Start: add the commands, unpack and open the file inside the effect's file and start the script. */
void programStart(void) {
    Resource *res;
    Resource *file;

    toolsAddCommands(gEffectCommands);
    res = resourceFind(0x25, 0x706D6F63);
    if (res != 0) {
        file = unpackNew(resourceData(res), 0);
        gOpenFile = file;
        fileOpen(file);
        fileUseAll(gOpenFile);
        fileDropAfterDraw(gOpenFile);
        fileMakeAll(gOpenFile);
    }
    effectScriptStart();
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* Command SUSPEND: the actor of the effect is sucked in and its timeline "trap" starts. */
void suckIn(s32 mode, EffectMsg *msg) {
    s32 n = gEffectFile->flags & 0x3F;
    Resource *res = fileFindResource(0x14, 0, n);
    SuckIn *t = taskAllocMust(0x14, suckInTask);

    t->t = 0;
    t->dur = msg->u[2];
    t->obj = resourceData(res);
    t->amp = msg->u[4];
    t->k = msg->u[5];
    res = 0;
    while ((res = fileFindNextResource(res, 0xA, 0, n)) != 0) {
        genKill(res);
        genSetOff(resourceData(res), 1);
    }
    res = 0;
    while ((res = fileFindNextResource(res, 0x10, 0, n)) != 0) {
        if (res->name != 0x6E69616D) {
            timelineEnd(res);
        }
    }
    res = 0;
    while ((res = fileFindNextResource(res, 0xC, 0, n)) != 0) {
        cameraScriptEnd(res);
    }
    timelineStartByName(0x70617274);
}

/* Suck a character into the point gSuckInPoint: a wave runs along the body and pulls the vertices it has passed. */
void suckInTask(SuckIn *wk) {
    VECTOR sq0, d0, vec;
    SVECTOR sv;
    VECTOR sq, d;
    s32 n0, n1, lim, k;
    Actor *actor = wk->obj;
    SVECTOR *v;
    s32 i, r, amp, a, w, ang, c;

    if (wk->t == 0) {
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
        wk->near = min;
        wk->far = max + (max - min) / 16;
    }
    wk->t += gFrames;
    if (wk->t > wk->dur) {
        actor->pos.vx = gSuckInPoint.vx << 12;
        actor->pos.vy = gSuckInPoint.vy << 12;
        actor->pos.vz = gSuckInPoint.vz << 12;
        taskFree(wk);
        return;
    }
    actorSetMotionSpeed(actor, gFrames << 5);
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
    amp = wk->amp;
    v = gVertBuffer;
    lim = (amp + amp / 2) * wk->t / wk->dur - (amp + amp / 2) + (actor->pos.vy >> 12) + amp / 2;
    k = wk->k;
    for (i = 0; i != n1; i++, v++) {
        d.vx = v->vx - gSuckInPoint.vx;
        d.vy = v->vy - gSuckInPoint.vy;
        d.vz = v->vz - gSuckInPoint.vz;
        Square0(&d, &sq);
        SquareRoot0(sq.vx + sq.vy + sq.vz);
        if (v->vy < lim) {
            a = (v->vy + amp + (actor->pos.vy >> 12)) * wk->dur / (amp + amp / 2);
            w = wk->t - a;
            c = wk->dur - a;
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

/* End: take the commands away and close the unpacked file. */
void programEnd(void) {
    if (gOpenFile != 0) {
        fileClose(gOpenFile);
        memFree(gOpenFile);
        gOpenFile = 0;
    }
    toolsRemoveCommands(gEffectCommands);
}
