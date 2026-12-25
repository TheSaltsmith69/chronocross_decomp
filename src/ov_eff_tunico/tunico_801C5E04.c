#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C68D0, see
 * docs/effect_commands.md). */
enum {
    EFC_SUSPEND = 0x100,   /* s takasa, s houbutu */
};

typedef struct {
    s16 t, dur;
    s32 far, near;
    Actor *obj;
    s16 amp, k;
} Wk;

extern Resource *D_801C68C4;
extern s32 D_801C68C8;
extern s32 D_801C68CC;
extern u8 D_801C68D0[];
extern SVECTOR D_801C6900;
extern BattleChar D_801C6910[];
extern BattleChar D_801C6C10[];
extern BattleChar *(*D_801C6F10)(s32);
extern BattleChar *(*D_801C6F14)(s32);

BattleChar *replacedCaster(s32 index);
BattleChar *replacedTarget(s32 index);
void programStart(void);
void programFrame(void);
void suckIn(s32 arg0, EffectMsg *arg1);
void suckInTask(Wk *wk);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_SUSPEND runs the effect, others go to the default
 * handler. Modes 0, 1 and EFC_SUSPEND return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case EFC_SUSPEND:
        suckIn(mode, arg1);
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

/* Used in place of the usual caster finder while the effect runs. */
BattleChar *replacedCaster(s32 index) {
    gProgramKind = 1;
    if (index < 0) {
        return otherCaster();
    }
    if (index >= D_801C68C8) {
        return 0;
    }
    return &D_801C6910[index];
}

/* Used in place of the usual target finder while the effect runs. */
BattleChar *replacedTarget(s32 index) {
    gProgramKind = 1;
    if (index < 0) {
        return otherTarget();
    }
    if (index >= D_801C68CC) {
        return 0;
    }
    return &D_801C6C10[index];
}

void programStart(void) {
    SVECTOR p;
    s32 un[6];
    VECTOR d, sq;
    MATRIX e;
    s32 best, i, n;
    Resource *h;
    BattleChar *o, *near;

    best = 0x7FFF;
    charPlace(&e, 0x19, 0);
    D_801C68CC = 0;
    p.vx = e.t[0];
    p.vy = e.t[1];
    p.vz = e.t[2];
    D_801C6F14 = gTargetFinder;
    D_801C6F10 = gCasterFinder;
    while (lookupTarget(D_801C68CC) != 0) {
        D_801C6C10[D_801C68CC] = *lookupTarget(D_801C68CC);
        D_801C68CC++;
    }
    i = 0;
    while ((o = lookupChar(i++)) != 0) {
        d.vx = p.vx - o->pos.vx;
        d.vy = p.vy - o->pos.vy;
        d.vz = p.vz - o->pos.vz;
        Square0(&d, &sq);
        n = SquareRoot0(sq.vx + sq.vy + sq.vz);
        if (n < best) {
            best = n;
            near = o;
        }
    }
    D_801C68C8 = 1;
    D_801C6910[0] = *near;
    setTargetFinder(replacedTarget);
    setCasterFinder(replacedCaster);
    h = resourceFind(0x25, 0x706D6F63);
    if (h != 0) {
        D_801C68C4 = unpackNew(resourceData(h), 0);
        fileOpen(D_801C68C4);
        fileUseAll(D_801C68C4);
        fileDropAfterDraw(D_801C68C4);
        fileMakeAll(D_801C68C4);
    }
    toolsAddCommands(D_801C68D0);
    effectScriptStart();
}

void programFrame(void) {
}

void suckIn(s32 arg0, EffectMsg *arg1)
{
  Resource *temp_s1;
  Wk *temp_v0;
  temp_s1 = fileFindResource(0x14, 0, (gEffectFile->flags) & 0x3F);
  temp_v0 = taskAllocMust(0x14, suckInTask);
  temp_v0->t = 0;
  temp_v0->dur = (u16) (arg1->u[2]);
  temp_v0->obj = resourceData(temp_s1);
  temp_v0->amp = (u16) (arg1->u[4]);
  temp_v0->k = (u16) (arg1->u[5]);
  timelineStartByName(0x70617274);
}

/* Suck a character into the point D_801C6900: a wave runs along the body and pulls the vertices it has passed. */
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
            d0.vx = v->vx - D_801C6900.vx;
            d0.vy = v->vy - D_801C6900.vy;
            d0.vz = v->vz - D_801C6900.vz;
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
        obj->pos.vx = D_801C6900.vx << 12;
        obj->pos.vy = D_801C6900.vy << 12;
        obj->pos.vz = D_801C6900.vz << 12;
        taskFree(wk);
        return;
    }
    actorSetMotionSpeed(obj, gFrames << 6);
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
        d.vx = v->vx - D_801C6900.vx;
        d.vy = v->vy - D_801C6900.vy;
        d.vz = v->vz - D_801C6900.vz;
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

void programEnd(void) {
    toolsRemoveCommands(D_801C68D0);
    if (D_801C68C4 != 0) {
        fileClose(D_801C68C4);
        memFree(D_801C68C4);
        D_801C68C4 = 0;
    }
    setTargetFinder(D_801C6F14);
    setCasterFinder(D_801C6F10);
}
