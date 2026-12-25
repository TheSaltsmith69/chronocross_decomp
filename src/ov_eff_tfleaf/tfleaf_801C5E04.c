#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_SUSPEND = 0x100,   /* s takasa, s houbutu */
};

typedef struct {
    s16 x0, x2;
    u8 pad4[0x8];
    s32 xC;
    s16 x10, x12;
} S5FE0;
typedef struct {
    s16 t, dur;
    s32 far, near;
    Actor *obj;
    s16 amp, k;
} Wk;

extern Resource *gOpenFile;
extern u8 gEffectCommands[];
extern SVECTOR gSuckInPoint; /* where the character is pulled to */

void programStart(void);
void programEnd(void);
void programFrame(void);
void suckIn(s32 a0, EffectMsg *a1);
void suckInTask(Wk *wk);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *a) {
    s32 ret;

    switch (mode) {
    case 0x6A:
        if (gOpenFile != 0) {
            fileClose(gOpenFile);
            memFree(gOpenFile);
            gOpenFile = 0;
        }
        ret = effectCommand(0x6A, a);
        break;
    case EFC_SUSPEND:
        suckIn(mode, a);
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

void programStart(void) {
    Resource *temp_v0;
    Resource *temp_v0_2;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    temp_v0 = resourceFind(0x25, 0x65726874);
    if (temp_v0 != 0) {
        temp_v0_2 = unpackNew(resourceData(temp_v0), 0);
        gOpenFile = temp_v0_2;
        fileOpen(temp_v0_2);
        fileUseAll(gOpenFile);
        fileDropAfterDraw(gOpenFile);
        fileMakeAll(gOpenFile);
    }
}

void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    if (gOpenFile != 0) {
        fileClose(gOpenFile);
        memFree(gOpenFile);
        gOpenFile = 0;
    }
}

void programFrame(void) {
}

void suckIn(s32 a0, EffectMsg *a1) {
    Resource *r = fileFindResource(0x14, 0, gEffectFile->flags & 0x3F);
    S5FE0 *p = taskAllocMust(0x14, suckInTask);
    p->x0 = 0;
    p->x2 = a1->h[2];
    p->xC = (s32)resourceData(r);
    p->x10 = a1->h[4];
    p->x12 = a1->h[5];
    r = resourceFind(0xA, 0x32666C77);
    genKill(r);
    timelineStartByName(0x70617274);
}

/* Suck a character into the point gSuckInPoint: a wave runs along the body and pulls the vertices it has passed. */
void suckInTask(Wk *wk) {
    VECTOR sq0, d0, vec;
    SVECTOR sv;
    VECTOR sq, d;
    s32 n0, n1, lim, k;
    Actor *obj = wk->obj;
    SVECTOR *v;
    s32 i, r, amp, a, w, ang, half, c;

    if (wk->t == 0) {
        s32 min = 0x7FFF;
        s32 max = 0;
        s32 i;
        SVECTOR *v;

        actorBoneMatrices(obj);
        actorWorldMatrices(obj);
        gVertsOut = gVertsDrawn = gVertBuffer;
        gDepthsOut = gDepthsDrawn = gDepthBuffer;
        actorCountVerts(obj, &n0);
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
        obj->pos.vx = gSuckInPoint.vx << 12;
        obj->pos.vy = gSuckInPoint.vy << 12;
        obj->pos.vz = gSuckInPoint.vz << 12;
        taskFree(wk);
        return;
    }
    actorSetMotionSpeed(obj, gFrames << 2);
    actorUpdateMotion(obj);
    actorBoneMatrices(obj);
    actorWorldMatrices(obj);
    gVertsOut = gVertsDrawn = gVertBuffer;
    gDepthsOut = gDepthsDrawn = gDepthBuffer;
    actorGetPointPos(obj, 9, &vec);
    sv.vx = vec.vx;
    sv.vy = vec.vy;
    sv.vz = vec.vz;
    lightsApply(&sv, 0);
    if (obj->flags & 0x160) {
        actorSkin(obj, gVertsOut, gDepthsOut);
    } else {
        s16 f;
        s32 cnt = actorFileCountMeshes(obj->model);

        f = 0;

        for (a = 0; a < cnt; a++) {
            f |= (&obj->colors[0].cd)[a * 4];
        }
        if (f & 0x60) {
            actorSkin(obj, gVertsOut, gDepthsOut);
        } else {
            actorTransformVerts(obj, &gVertsOut);
        }
    }
    actorGetBox(obj, &obj->min, &obj->max);
    actorCountVerts(obj, &n1);
    amp = wk->amp;
    v = gVertBuffer;
    lim = (amp + amp / 2) * wk->t / wk->dur - (amp + amp / 2) + (obj->pos.vy >> 12) + amp / 2;
    k = wk->k;
    for (i = 0; i != n1; i++, v++) {
        d.vx = v->vx - gSuckInPoint.vx;
        d.vy = v->vy - gSuckInPoint.vy;
        d.vz = v->vz - gSuckInPoint.vz;
        Square0(&d, &sq);
        SquareRoot0(sq.vx + sq.vy + sq.vz);
        if (v->vy < lim) {
            a = (v->vy + amp + (obj->pos.vy >> 12)) * wk->dur / (amp + amp / 2);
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
    actorDrawMeshes(obj, gOt);
    obj->flags |= 1;
}
