#include "battle.h"
#include "game.h"
#include "battle_effect.h"
#include "game/particle_parts.h"

/* Finding the characters of an effect, and camera scripts. */

/* A camera script (resource type 0xC): the camera goes along points. */
typedef struct CameraKey {
    struct CameraKey *next;           /* in the editor */
    s16 x, y, z;                      /* where it is */
    s16 lens;                         /* projection distance */
    s16 atX, atY, atZ;                /* what it looks at */
    s16 roll;
} CameraKey;
typedef struct {
    u32 follow : 1;                   /* look for the character again in every frame */
    u32 mode : 3;                     /* the editor: 0 "warikomi" (instead of the others), 1 "atokara" (after them), 2 "yaranai" (not at all if there are others) */
    u32 free : 1;                     /* may go below the ground */
    u32 sized : 1;                    /* larger for large characters */
    u32 near : 1;                     /* not farther than 0x1800 from the middle */
    u32 rest : 25;
    s16 length;                       /* 0x04, frames */
    s16 curve;                        /* how the speed changes, see curveTime */
    s16 timing;                       /* which of the paths decides the speed: 0 eye, 1 at, 2 lens */
    s16 speed;                        /* how fast it takes the place of the camera before */
    u8 who, part, who2, part2;        /* 0x0C, what the points belong to, see charPlaceBetween */
    union {
        s32 count;                    /* in a file: keys follow */
        CameraKey *list;              /* in the editor (an address, so below 0) */
    } u;
    CameraKey keys[1];
} CameraScript;
typedef struct CameraTask {
    struct CameraTask *next;
    CameraScript *script;
    Path *eye, *at, *lens;            /* lens: projection distance and roll */
    s16 time;                         /* 0x14, 0x1000: the end */
    s32 name;
    MATRIX m;                         /* 0x1C */
} CameraTask;
extern char gUnlinkCamText[];             /* "unlink CamTask" */
extern CameraTask *gCameraTasks;        /* the first one moves the camera */
extern SVECTOR gCameraUp;            /* what is up for the camera */
extern u8 gCameraMatrixNew;                 /* gCameraMatrixNext has changed */
extern s32 gCameraMoveSpeed;                /* speed of cameraMoveTo's move, 0: it is over */
extern SVECTOR gCameraMoveEye, gCameraMoveTarget;  /* where it goes */
extern MATRIX gCameraMatrixNext;             /* the next camera matrix */
extern s32 gCameraMoveLens;
void cameraMakePaths(CameraKey *keys, Path **eyeOut, Path **atOut, Path **lensOut, s32 timing, s32 count, u8 linked);
void cameraScriptUnlink(CameraTask *);
void cameraScriptTask(CameraTask *);
s32 func_803401EC(s32 who);           /* tool for tests: is there one? */

/* Find a command in a particle script, 0: not there. */
void *particleFindCommand(u8 *script, s32 code) {
    CommandHead head;
    u16 *h;

    if (script != 0) {
        h = (u16 *)&head;
        do {
            *h = *(u16 *)script;
            if (head.code == code) {
                return script;
            }
            if (head.code == 0) {
                break;
            }
            if (head.jump) {
                script = *(u8 **)(script + ((((CommandHead *)script)->size + 3) & ~3));
            } else {
                script += head.size;
            }
        } while (script != 0);
    }
    return 0;
}

/* The program that runs tells how to find characters. */
extern BattleCharFunc gCharFinder;     /* all of them */
extern BattleCharFunc gActionFinder;
extern BattleCharFunc gUnusedFinder;
extern BattleCharFunc gCasterFinder2;
extern BattleCharFunc gNextActionFinder;

/* No program that knows the characters runs. */
void clearFinders(void) {
    gCasterFinder2 = 0;
    gUnusedFinder = 0;
    gCasterFinder = 0;
    gTargetFinder = 0;
    gCharFinder = 0;
    gNextActionFinder = 0;
    gActionFinder = 0;
}

/* How to find any character, ... */
void setCharFinder(BattleCharFunc func) {
    gCharFinder = func;
}

/* ... the action that is under way, ... */
void setActionFinder(void *func) {
    gActionFinder = func;
}

/* ... its targets, ... */
void setTargetFinder(BattleCharFunc func) {
    gTargetFinder = func;
}

/* ... its casters, ... */
void setCasterFinder(BattleCharFunc func) {
    gCasterFinder = func;
}

/* ... the action that comes after it, ... */
void setNextActionFinder(void *func) {
    gNextActionFinder = func;
}

/* ... (nothing sets this one) ... */
void setUnusedFinder(BattleCharFunc func) {
    gUnusedFinder = func;
}

/* ... and the casters again: battle gives the same function for both. */
void setCasterFinder2(BattleCharFunc func) {
    gCasterFinder2 = func;
}

/* Character number index, 0: there is none. The others below ask in the same way. */
BattleChar *lookupChar(s32 index) {
    if (gCharFinder != 0) {
        return gCharFinder(index);
    }
    return 0;
}

/* The characters of the action that runs. */
BattleChar *lookupAction(s32 index) {
    if (gActionFinder != 0) {
        return gActionFinder(index);
    }
    return 0;
}

/* The caster. -1: what stands for it, 1 and on: the others who do it together. */
BattleChar *lookupCaster(s32 index) {
    if (gCasterFinder != 0) {
        return gCasterFinder(index);
    }
    return 0;
}

#define find(func, index) \
    BattleChar *r; \
    if (func == 0) { \
        r = 0; \
    } else { \
        r = func(index); \
    } \
    return r;

/* The target, the same way. */
BattleChar *lookupTarget(s32 index) {
    find(gTargetFinder, index)
}

/* Those of the next action. */
BattleChar *lookupNextAction(s32 index) {
    find(gNextActionFinder, index)
}

/* The casters, with the other function. */
BattleChar *lookupCaster2(s32 index) {
    find(gCasterFinder2, index)
}

/* With the function that nothing sets. */
BattleChar *lookupUnused(s32 index) {
    find(gUnusedFinder, index)
}

/* Go on with cameraMoveTo's move until both points are nearly there. */
void cameraMoveStep(void) {
    s32 t;
    s32 eyeArrived, b;

    if (gCameraMoveSpeed != 0) {
        t = gCameraMoveSpeed;
        gCameraLensNew = gCameraLens + (gCameraMoveLens - gCameraLens) * t / 256;
        eyeArrived = cameraMovePoint(&gCameraPos, &gCameraMoveEye, t);
        b = cameraMovePoint(&gCameraLookAt, &gCameraMoveTarget, gCameraMoveSpeed);
        eyeArrived *= gCameraMoveSpeed;
        b *= gCameraMoveSpeed;
        if (eyeArrived < 256 && b < 256) {
            cameraLook();
            gCameraMoveSpeed = 0;
        } else {
            cameraLook();
            gCameraMoveSpeed = t;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/game/camera", gFontTim);

/* How many keys a camera script has: the number in it, or count the list. */
static inline s32 countKeys(CameraScript *script) {
    CameraKey *k;
    s32 n;

    if (script->u.count > 0) {
        return script->u.count;
    }
    k = script->u.list;
    n = 0;
    while (k != 0) {
        k = k->next;
        n++;
    }
    return n;
}

/* Give back the paths of a camera task. */
static inline void freePaths(CameraTask *camera) {
    if (camera->eye != 0) {
        memFree(camera->eye);
        camera->eye = 0;
    }
    if (camera->at != 0) {
        memFree(camera->at);
        camera->at = 0;
    }
    if (camera->lens != 0) {
        memFree(camera->lens);
        camera->lens = 0;
    }
}

/* Those of all camera tasks from this one on. */
static inline void freeAllPaths(CameraTask *camera) {
    for (; camera != 0; camera = camera->next) {
        freePaths(camera);
    }
}

/* One step of a camera script. */
void cameraScriptStep(CameraTask *camera) {
    CameraScript *script;
    s32 angle;
    s32 t;
    Actor *actor;
    SVECTOR v;
    VECTOR v2;
    VECTOR squares;
    SVECTOR eye;
    char name[8];

    script = camera->script;
    if (camera->eye == 0) {
        if (script->u.count < 0) {
            cameraMakePaths(script->u.list, &camera->eye, &camera->at, &camera->lens, script->timing, countKeys(script), 1);
        } else {
            cameraMakePaths(script->keys, &camera->eye, &camera->at, &camera->lens, script->timing, countKeys(script), 0);
        }
    }
    if (script->follow) {
        actor = charPlaceBetween(&camera->m, script->who, script->part, script->who2, script->part2, 0);
        if (script->sized && actor != 0) {
            v2.vx = actor->effectSize;
            v2.vy = actor->effectSize;
            v2.vz = actor->effectSize;
            ScaleMatrix(&camera->m, &v2);
        }
    }
    t = curveTime(camera->time, script->curve);
    pathAt(camera->eye, t, &v);
    ApplyMatrixSV(&camera->m, &v, &v);
    v.vx += camera->m.t[0];
    v.vy += camera->m.t[1];
    v.vz += camera->m.t[2];
    cameraMovePoint(&gCameraPos, &v, script->speed);
    if (script->near) {
        v2.vx = gCameraPos.vx;
        v2.vy = 0;
        v2.vz = gCameraPos.vz;
        Square0(&v2, &squares);
        if (SquareRoot0(squares.vx + squares.vz) > 0x1800) {
            angle = ratan2(gCameraPos.vz, gCameraPos.vx);
            gCameraPos.vx = (rcos(angle) * 0x1800) / 4096;
            gCameraPos.vz = (rsin(angle) * 0x1800) / 4096;
        }
    }
    pathAt(camera->at, t, &v);
    ApplyMatrixSV(&camera->m, &v, &v);
    v.vx += camera->m.t[0];
    v.vy += camera->m.t[1];
    v.vz += camera->m.t[2];
    cameraMovePoint(&gCameraLookAt, &v, script->speed);
    pathAt(camera->lens, t, &v);
    gCameraLensNew = v.vx;
    gCameraRoll = v.vy;
    if (!script->free && script->who != 0 && gCameraPos.vy > 0) {
        gCameraPos.vy = 0;
    }
    cameraLook();
    if (!script->free && script->who != 0) {
        /* the ground below the camera must not be higher than 0x100 on the screen */
        eye.vx = gCameraPos.vx;
        eye.vy = gCameraPos.vy;
        eye.vz = gCameraPos.vz;
        eye.vy = 0;
        ApplyMatrixSV(&gCameraMatrixNext, &eye, &eye);
        eye.vx += gCameraMatrixNext.t[0];
        eye.vy += gCameraMatrixNext.t[1];
        eye.vz += gCameraMatrixNext.t[2];
        if (eye.vy < 0x100) {
            gCameraMatrixNext.t[1] += 0x100 - eye.vy;
        }
    }
    if (gDevKeysShown != 0 && gDevMachine != 0) {
        memClear(name, 8);
        *(s32 *)name = camera->name;
        dbgPrintf("                       %s\n", name);
    }
    if (gAttackLoaded == 0) {
        freePaths(camera);
    }
}

INCLUDE_RODATA("asm/nonmatchings/game/camera", gUnlinkCamText);

/* The last camera task of the list. */
static inline CameraTask *lastTask(void) {
    CameraTask *camera = gCameraTasks;
    CameraTask *last = 0;

    while (camera != 0) {
        last = camera;
        camera = camera->next;
    }
    return last;
}

/* Start a camera script; with only one point there is no task, the camera just goes there. */
CameraTask *cameraScriptStart(CameraScript *script, s32 name) {
    MATRIX matrix;
    VECTOR scale;
    SVECTOR v;
    CameraTask *task, *next, *last;
    CameraKey *k;
    Actor *actor;

    if (gProgramKind == 0) {
        gAttackLoaded = 1;
    }
    if (gCameraTasks != 0) {
        switch (script->mode) {
        case 0:
        case 1:
            break;
        case 2:
            return 0;
        }
    }
    if (gDevMachine != 0 && !(func_803401EC(script->who) && func_803401EC(script->who2))) {
        /* "Ain't got the target or caster this position is relative to" */
        errorPrint("\221\212\221\316\222l\202\360\216w\222\350\202\265\202\304\202\242\202\351\ntarget\ncaster\n\202\252\202\313\202\245");
        return 0;
    }
    actor = charPlaceBetween(&matrix, script->who, script->part, script->who2, script->part2, 0);
    if (script->sized && actor != 0) {
        scale.vx = actor->effectSize;
        scale.vy = actor->effectSize;
        scale.vz = actor->effectSize;
        ScaleMatrix(&matrix, &scale);
    }
    if (script->mode != 1) {
        k = script->u.list;
        if ((s32)k >= 0) {
            k = script->keys;
        }
        v.vx = k->x;
        v.vy = k->y;
        v.vz = k->z;
        ApplyMatrixSV(&matrix, &v, &v);
        v.vx += matrix.t[0];
        v.vy += matrix.t[1];
        v.vz += matrix.t[2];
        gCameraPos.vx = v.vx;
        gCameraPos.vy = v.vy;
        gCameraPos.vz = v.vz;
        v.vx = k->atX;
        v.vy = k->atY;
        v.vz = k->atZ;
        ApplyMatrixSV(&matrix, &v, &v);
        v.vx += matrix.t[0];
        v.vy += matrix.t[1];
        v.vz += matrix.t[2];
        gCameraLookAt.vx = v.vx;
        gCameraLookAt.vy = v.vy;
        gCameraLookAt.vz = v.vz;
        gCameraLensNew = k->lens;
        gCameraRoll = k->roll;
        cameraLook();
        if (0) {    /* never runs, but its text is in the program */
            dbgPrintf("              set camera by %x\n", 0, 0, 0);
            dbgPrintf("              Projection:   %x\n", 0, 0, 0);
            dbgPrintf("         eye:          %4x,%4x,%4x\n", 0, 0, 0);
            dbgPrintf("         at:           %4x,%4x,%4x\n", 0, 0, 0);
        }
    }
    gCameraScriptName = name;
    if (countKeys(script) < 2) {
        return 0;
    }
    task = taskAllocMust(sizeof(CameraTask), cameraScriptTask);
    task->script = script;
    task->time = 0;
    task->name = name;
    task->m = matrix;
    task->at = 0;
    task->eye = 0;
    task->lens = 0;
    if (script->mode == 1) {
        last = lastTask();
        if (last != 0) {
            last->next = task;
        } else {
            freeAllPaths(gCameraTasks);
            gCameraTasks = task;
        }
        task->next = 0;
    } else {
        next = gCameraTasks;
        task->next = next;
        freeAllPaths(next);
        gCameraTasks = task;
    }
    return task;
}

/* Make the paths of a camera script. */
#define collect(X, Y, Z) \
    if (linked) { \
        for (point = buf, i = 0, k = keys; i != cnt; i++, point++) { \
            point->vx = k->X; \
            point->vy = k->Y; \
            point->vz = Z; \
            k = k->next; \
        } \
    } else { \
        for (point = buf, i = 0, k = keys; i != cnt; i++, point++) { \
            point->vx = k->X; \
            point->vy = k->Y; \
            point->vz = Z; \
            k++; \
        } \
    }
/* Make the three paths of a camera script: eye, point it looks at, lens and roll. */
void cameraMakePaths(CameraKey *keys, Path **eyeOut, Path **atOut, Path **lensOut, s32 timing, s32 count, u8 linked) {
    s32 cnt = count;
    SVECTOR *buf;
    SVECTOR *point;
    Path *eye;
    Path *path;
    Path *lens;
    CameraKey *k;
    PathPoint *src;
    PathPoint *dst1;
    PathPoint *dst2;
    s32 n;
    s32 i;

    if (cnt < 5) {
        n = 5;
    } else {
        n = cnt;
    }
    buf = memAlloc(n << 4, 0, 1);
    n <<= 7;
    n += sizeof(Path);
    eye = memAlloc(n, 1, 1);
    path = memAlloc(n, 1, 1);
    lens = memAlloc(n, 1, 1);
    eye->count = 0;
    path->count = 0;
    lens->count = 0;
    collect(atX, atY, k->atZ)
    splineLines(cnt, buf, pathAddLine, path);
    path->count++;
    pathMeasure(path);
    collect(x, y, k->z)
    splineLines(cnt, buf, pathAddLine, eye);
    eye->count++;
    pathMeasure(eye);
    collect(lens, roll, 0)
    splineLines(cnt, buf, pathAddLine, lens);
    lens->count++;
    pathMeasure(lens);
    n = eye->count - 1;
    if (eye->count == path->count && lens->count != eye->count) {
        errorStop();
    }
    switch (timing) {
    case 1:
        dst1 = eye->points;
        src = path->points;
        dst2 = lens->points;
        break;
    case 2:
        dst2 = eye->points;
        dst1 = path->points;
        src = lens->points;
        break;
    default:
        src = eye->points;
        dst1 = path->points;
        dst2 = lens->points;
        break;
    }
    if (n > 0) {
        i = 0;
        do {
            dst1->t = src->t;
            dst2->t = src->t;
            src++;
            dst1++;
            dst2++;
        } while (++i != n);
    }
    memFree(buf);
    *eyeOut = eye;
    *atOut = path;
    *lensOut = lens;
}

/* The camera's matrix: from eye to target. */
static inline void lookAt(SVECTOR *eye, SVECTOR *target, SVECTOR *upward, MATRIX *matrix) {
    VECTOR delta, z, x, y;
    s32 upX;

    delta.vx = target->vx - eye->vx;
    delta.vy = target->vy - eye->vy;
    delta.vz = target->vz - eye->vz;
    upX = upward->vx;
    y.vx = upX;
    y.vy = upward->vy;
    y.vz = upward->vz;
    VectorNormal(&delta, &z);
    OuterProduct12(&y, &z, &delta);
    VectorNormal(&delta, &x);
    OuterProduct12(&z, &x, &delta);
    VectorNormal(&delta, &y);
    if (matrix) upX = 1; /* FAKE: leaves no code, decides registers */
    matrix->m[0][0] = x.vx;
    matrix->m[0][1] = x.vy;
    matrix->m[0][2] = x.vz;
    matrix->m[1][0] = y.vx;
    matrix->m[1][1] = y.vy;
    matrix->m[1][2] = y.vz;
    matrix->m[2][0] = z.vx;
    matrix->m[2][1] = z.vy;
    matrix->m[2][2] = z.vz;
    ApplyMatrix(matrix, eye, &delta);
    gCameraMatrixNew = 1;
    gCameraMoveSpeed = 0;
    matrix->t[0] = -delta.vx;
    matrix->t[1] = -delta.vy;
    matrix->t[2] = -delta.vz;
}

/* The camera matrix for the eye and the point it looks at. */
void cameraLook(void) {
    s32 x;
    SVECTOR up;
    SVECTOR rot;
    VECTOR delta;
    MATRIX matrix;

    delta.vx = gCameraLookAt.vx - gCameraPos.vx;
    delta.vy = gCameraLookAt.vy - gCameraPos.vy;
    delta.vz = gCameraLookAt.vz - gCameraPos.vz;
    x = -delta.vx;
    rot.vy = ratan2(x, -delta.vz);
    rot.vx = 0;
    rot.vz = gCameraRoll * 4;
    RotMatrix(&rot, &matrix);
    up.vx = 0;
    up.vy = 0x1000;
    up.vz = 0;
    ApplyMatrixSV(&matrix, &up, &gCameraUp);
    if (up.vy) x = 1; /* FAKE: leaves no code, decides registers */
    lookAt(&gCameraPos, &gCameraLookAt, &gCameraUp, &gCameraMatrixNext);
}

#define rotate(r, m, x, y, z) { \
    SVECTOR *r_ = r; \
    MATRIX *matrix = m; \
    (r)->vx = x; \
    (r)->vy = y; \
    (r)->vz = z; \
    RotMatrix(r_, matrix); \
}
#define moveTo(m, x, y, z) \
    v.vx = x; \
    v.vy = y; \
    v.vz = z; \
    TransMatrix(m, &v);

extern MATRIX gCharPlaceMatrix;             /* not used afterwards */
extern SVECTOR gCharPlaces[];

/* Place and direction of a character, for cameras and effects. who is a "target point" of the effect editor
 * (docs/effect_commands.md): 1: caster, 2: target, 3: all casters, 4: all targets, 5: everybody, 7: the
 * middle of the arena, 8: what stands for the caster, 9 to 11: one caster, 12: what stands for the target,
 * 13 to 21: one target, 22: as 4, but on the ground, 23: the places of the targets, 24: the middle again
 * ("heso", the navel), 25 and 26: the side where the caster or the target is.
 * part: see actorAttachPoint. */
Actor *charPlace(MATRIX *out, s32 who, s32 part) {
    VECTOR v;
    SVECTOR r, noShift;
    Actor *ret = 0;
    Actor *actor;
    BattleChar *fighter;
    s32 i, sum;

    noShift.vx = 0;
    noShift.vy = 0;
    noShift.vz = 0;
    switch (who) {
    case 7:
    case 0x18:
    zero:
        moveTo(out, 0, 0, 0)
        rotate(&r, out, 0, 0, 0)
        break;
    case 0x19:
        actor = lookupCaster(0)->actor;
        goto side;
    case 0x1A:
        actor = lookupTarget(0)->actor;
    side:
        if (actor->pos.vx > 0) {
            moveTo(out, 0x800, 0, 0)
            rotate(&r, out, 0, 0, 0)
        } else {
            moveTo(out, -0x800, 0, 0)
            rotate(&r, out, 0, 0x800, 0)
        }
        break;
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
        fighter = lookupTarget(who - 0xD);
        if (fighter == 0) {
            goto zero;
        }
        actor = fighter->actor;
        actorAttachPoint(actor, part, &noShift, out);
        rotate(&r, out, 0, actor->rot.vy, 0)
        ret = actor;
        break;
    case 0xA:
    case 0xB:
        fighter = lookupCaster(who - 9);
        if (fighter == 0) {
            goto zero;
        }
        actor = fighter->actor;
        actorAttachPoint(actor, part, &noShift, out);
        rotate(&r, out, 0, actor->rot.vy, 0)
        ret = actor;
        break;
    case 1:
    case 9:
        fighter = lookupCaster(0);
        if (fighter == 0) {
            goto zero;
        }
        actor = fighter->actor;
        actorAttachPoint(actor, part, &noShift, out);
        rotate(&r, out, 0, actor->rot.vy, 0)
        ret = actor;
        break;
    case 2:
    case 0xD:
        fighter = lookupTarget(0);
        if (fighter == 0) {
            goto zero;
        }
        actor = fighter->actor;
        actorAttachPoint(actor, part, &noShift, out);
        rotate(&r, out, 0, actor->rot.vy, 0)
        ret = actor;
        break;
    case 8:
        fighter = lookupCaster(-1);
    other:
        if (fighter == 0) {
            goto zero;
        }
        if (!(*(u8 *)&fighter->flags >> 7)) {
            actor = fighter->actor;
            if (actor != 0) {
                actorAttachPoint(actor, part, &noShift, out);
                rotate(&r, out, 0, actor->rot.vy, 0)
                ret = actor;
            }
        } else {
            Particle *particle = (Particle *)fighter->actor;    /* a particle stands for it */

            if ((particle->res->flags & 0x3F) == 0x14) {
                actorAttachPoint(resourceData(particle->res), part, &noShift, out);
                rotate(&r, out, 0, actor->rot.vy, 0)     /* bug: nothing has set actor */
                ret = actor;
            } else {
                rotate(&r, out, 0, -ratan2(particle->vz >> 4, particle->vx >> 4), 0)
                out->t[0] = high(particle->x);
                out->t[1] = high(particle->y);
                out->t[2] = high(particle->z);
            }
        }
        break;
    case 0xC:
        fighter = lookupTarget(-1);
        goto other;
    case 5: {
        SVECTOR max, min;

        i = 0;
        while ((fighter = lookupChar(i)) != 0) {
            actorAttachPoint(fighter->actor, part, &gCharPlaces[i], &gCharPlaceMatrix);
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        pointsBox(gCharPlaces, i, &noShift, &max, &min);
        moveTo(out, noShift.vx, noShift.vy, noShift.vz)
        rotate(gCharPlaces, out, 0, 0, 0)
        break;
    }
    case 3: {
        SVECTOR max, min;

        sum = 0;
        i = 0;
        while ((fighter = lookupCaster(i)) != 0) {
            actor = fighter->actor;
            sum += actor->rot.vy & 0xFFF;
            actorAttachPoint(actor, part, &gCharPlaces[i], &gCharPlaceMatrix);
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        sum /= i;
        pointsBox(gCharPlaces, i, &noShift, &max, &min);
        moveTo(out, noShift.vx, noShift.vy, noShift.vz)
        rotate(gCharPlaces, out, 0, sum, 0)
        break;
    }
    case 4: {
        SVECTOR max, min;

        sum = 0;
        i = 0;
        while ((fighter = lookupTarget(i)) != 0) {
            actor = fighter->actor;
            sum += actor->rot.vy & 0xFFF;
            actorAttachPoint(actor, part, &gCharPlaces[i], &gCharPlaceMatrix);
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        sum /= i;
        pointsBox(gCharPlaces, i, &noShift, &max, &min);
        moveTo(out, noShift.vx, noShift.vy, noShift.vz)
        rotate(gCharPlaces, out, 0, sum, 0)
        break;
    }
    case 0x16: {
        SVECTOR max, min;

        sum = 0;
        i = 0;
        while ((fighter = lookupTarget(i)) != 0) {
            actor = fighter->actor;
            sum += actor->rot.vy & 0xFFF;
            actorAttachPoint(actor, part, &gCharPlaces[i], &gCharPlaceMatrix);
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        sum /= i;
        pointsBox(gCharPlaces, i, &noShift, &max, &min);
        noShift.vy = 0;
        moveTo(out, noShift.vx, noShift.vy, noShift.vz)
        rotate(gCharPlaces, out, 0, sum, 0)
        break;
    }
    case 0x17: {
        SVECTOR max, min;

        sum = 0;
        i = 0;
        while ((fighter = lookupTarget(i)) != 0) {
            actor = fighter->actor;
            sum += actor->rot.vy & 0xFFF;
            gCharPlaces[i].vx = fighter->pos.vx;
            gCharPlaces[i].vy = fighter->pos.vy;
            gCharPlaces[i].vz = fighter->pos.vz;
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        sum /= i;
        pointsBox(gCharPlaces, i, &noShift, &max, &min);
        noShift.vy = 0;
        moveTo(out, noShift.vx, noShift.vy, noShift.vz)
        rotate(gCharPlaces, out, 0, sum, 0)
        break;
    }
    }
    return ret;
}
extern MATRIX *gBetweenMatrix;
extern s8 gBetweenWho, gBetweenPart, gBetweenWho2, gBetweenPart2, gBetweenArg;
extern Actor *gBetweenResult;

/* The matrix of a character, or (who2 is not 0) one that reaches from the first to the second:
 * what is in it goes from one to the other, 0x1000 in it is the whole way. */
Actor *charPlaceBetween(MATRIX *matrix, s32 who, s32 part, s32 who2, s32 part2, s32 arg) {
    register u32 sp asm("$29");
    SVECTOR pos;
    SVECTOR b;
    SVECTOR rot;
    MATRIX toMatrix;
    VECTOR delta;
    VECTOR squares;
    VECTOR scale;
    s32 len;
    s32 stretch;

    if (sp <= 0x1F80017F) {
        gBetweenMatrix = matrix;
        gBetweenWho = who;
        gBetweenPart = part;
        gBetweenWho2 = who2;
        gBetweenPart2 = part2;
        gBetweenArg = arg;
        if (gBigStackUses == 0) {
            pushStack(gBigStackTop);
        }
        gBigStackUses++;
        gBetweenResult = charPlaceBetween(gBetweenMatrix, gBetweenWho, gBetweenPart, gBetweenWho2, gBetweenPart2, gBetweenArg);
        gBigStackUses--;
        if (gBigStackUses == 0) {
            popStack();
        }
        if (gBigStackUses < 0) {
            gBigStackUses = 0;
        }
        return gBetweenResult;
    }
    if (who == 0) {
        *matrix = gNoRotation;
        matrix->t[2] = 0;
        matrix->t[1] = 0;
        matrix->t[0] = 0;
        return;    /* bug: whatever is in the register */
    }
    charPlace(matrix, who, part);
    if (who2 == 0) {
        return;    /* the result of charPlace is still there */
    }
    charPlace(&toMatrix, who2, part2);
    pos.vx = matrix->t[0];
    pos.vy = matrix->t[1];
    pos.vz = matrix->t[2];
    b.vx = toMatrix.t[0];
    b.vy = toMatrix.t[1];
    b.vz = toMatrix.t[2];
    delta.vy = b.vy - pos.vy;
    delta.vx = b.vx - pos.vx;
    delta.vz = b.vz - pos.vz;
    Square0(&delta, &squares);
    len = SquareRoot0(squares.vx + squares.vz);
    rot.vx = 0;
    rot.vy = -ratan2(delta.vz, delta.vx);
    rot.vz = ratan2(delta.vy, (len << 1) >> 1);
    RotMatrix(&rot, matrix);
    if (rot.vz & 0x3FF) {
        rot.vz++;
    }
    stretch = (len << 13) / rcos(rot.vz);
    scale.vy = 0x1000;
    pos.vx += b.vx;
    pos.vy += b.vy;
    pos.vz += b.vz;
    pos.vx /= 2;
    pos.vy /= 2;
    pos.vz /= 2;
    scale.vx = stretch;
    scale.vz = stretch;
    matrix->t[0] = pos.vx;
    matrix->t[1] = pos.vy;
    matrix->t[2] = pos.vz;
    ScaleMatrix(matrix, &scale);
}

/* n, an "attach point" of the editor: 0: where it stands, 1: its top, 2 to 0x21: bone n - 2, 0x22: the ground
 * below it, 0x23: its middle (not in the editor's list). */
void actorAttachPoint(Actor *actor, s32 n, SVECTOR *pos, MATRIX *matrix) {
    Actor *owner = actor;
    VECTOR v;
    SVECTOR rot;
    s32 unused[2];
    s32 bonePoint;
    MATRIX *bone;

    memset(&rot, 0, sizeof(rot));
    if (owner->other != 0) {
        owner = owner->other;
    }
    switch (n) {
    case 0:
        pos->vx = owner->pos.vx >> 12;
        pos->vy = owner->pos.vy >> 12;
        pos->vz = owner->pos.vz >> 12;
        rot.vy = owner->rot.vy;
        RotMatrix(&rot, matrix);
        break;
    case 1:
        pos->vx = owner->pos.vx >> 12;
        pos->vy = (owner->pos.vy >> 12) + owner->top;
        pos->vz = owner->pos.vz >> 12;
        rot.vy = owner->rot.vy;
        RotMatrix(&rot, matrix);
        break;
    case 0x22:
        pos->vx = owner->pos.vx >> 12;
        pos->vy = 0;
        pos->vz = owner->pos.vz >> 12;
        rot.vy = owner->rot.vy;
        RotMatrix(&rot, matrix);
        break;
    case 0x23:
        pos->vx = owner->pos.vx >> 12;
        pos->vy = (owner->pos.vy >> 12) + owner->top / 2;
        pos->vz = owner->pos.vz >> 12;
        rot.vy = owner->rot.vy;
        RotMatrix(&rot, matrix);
        break;
    default:
        actorGetPoint(owner, n - 2, &bonePoint, &bone);
        ApplyMatrixSV(bone, (SVECTOR *)bonePoint, pos);
        pos->vx += bone->t[0];
        pos->vy += bone->t[1];
        pos->vz += bone->t[2];
        *matrix = *bone;
        break;
    }
    v.vx = pos->vx;
    v.vy = pos->vy;
    v.vz = pos->vz;
    TransMatrix(matrix, &v);
}

/* Build a look-at matrix from the eye, the target and the upward direction. */
void lookAtMatrix(MATRIX *matrix, SVECTOR *eye, SVECTOR *target, SVECTOR *upward) {
    VECTOR delta, z, x, y;

    delta.vx = target->vx - eye->vx;
    delta.vy = target->vy - eye->vy;
    delta.vz = target->vz - eye->vz;
    y.vx = upward->vx;
    y.vy = upward->vy;
    y.vz = upward->vz;
    VectorNormal(&delta, &z);
    OuterProduct12(&y, &z, &delta);
    VectorNormal(&delta, &x);
    OuterProduct12(&z, &x, &delta);
    VectorNormal(&delta, &y);
    matrix->m[0][0] = x.vx;
    matrix->m[0][1] = x.vy;
    matrix->m[0][2] = x.vz;
    matrix->m[1][0] = y.vx;
    matrix->m[1][1] = y.vy;
    matrix->m[1][2] = y.vz;
    matrix->m[2][0] = z.vx;
    matrix->m[2][1] = z.vy;
    matrix->m[2][2] = z.vz;
    ApplyMatrix(matrix, eye, &delta);
    matrix->t[0] = -delta.vx;
    matrix->t[1] = -delta.vy;
    matrix->t[2] = -delta.vz;
}

/* End all camera scripts. */
void cameraScriptEndAll(void) {
    CameraTask *camera;

    while ((camera = gCameraTasks) != 0) {
        freePaths(camera);
        cameraScriptUnlink(camera);
        taskFree(camera);
    }
    gCameraMoveSpeed = 0;
    gCameraMatrixNew = 0;
    gCameraScriptName = 0;
    gAttackLoaded = 0;
}

/* Start the camera script with this name, if there is one. */
void cameraScriptStartByName(s32 name) {
    Resource *res = resourceFind(0xC, name);

    if (res != 0) {
        cameraScriptStart(resourceData(res), name);
        gCameraMoveSpeed = 0;
    }
}

/* Is a camera script running? name 0: any. */
u8 cameraScriptRunning(s32 name) {
    CameraTask *camera = gCameraTasks;

    if (camera == 0) {
        return 0;
    }
    do {
        if (name == 0 || camera->name == name) {
            return 1;
        }
        camera = camera->next;
    } while (camera != 0);
    return 0;
}

/* Set the camera matrix. */
void cameraSetMatrix(MATRIX *matrix) {
    gCameraMatrixNext = *matrix;
    gCameraMatrixNew = 1;
}

/* This one takes over the camera; it comes back to the others later. */
void cameraScriptPush(CameraTask *camera) {
    freeAllPaths(camera->next = gCameraTasks);
    gCameraTasks = camera;
}

/* Take it out of the list. */
void cameraScriptUnlink(CameraTask *unwanted) {
    CameraTask *task = gCameraTasks;
    CameraTask *prev = 0;
    CameraTask *next;

    while (task != 0) {
        if (task == unwanted) {
            if (prev != 0) {
                prev->next = task->next;
            } else {
                next = task->next;
                freeAllPaths(gCameraTasks);
                gCameraTasks = next;
            }
            break;
        }
        prev = task;
        task = task->next;
    }
    if (task == 0) {
        errorPrint(gUnlinkCamText);
    }
}

/* End all with this script. */
void cameraScriptEnd(Resource *res) {
    CameraTask *camera;

restart:
    camera = gCameraTasks;
    while (camera != 0) {
        if (camera->name == res->name || camera->script == resourceData(res)) {
            freePaths(camera);
            cameraScriptUnlink(camera);
            taskFree(camera);
            goto restart;
        }
        camera = camera->next;
    }
}

/* Start this camera script. */
void cameraScriptStartRes(Resource *res) {
    cameraScriptStart(resourceData(res), res->name);
    gCameraMoveSpeed = 0;
}

/* End those that belong to `name`. */
void cameraScriptEndByName(s32 name) {
    Resource *res = 0;

    while ((res = resourceFindNext(res, 0xC, name)) != 0) {
        cameraScriptEnd(res);
    }
}

/* Give back the paths of all camera tasks. */
void cameraFreePaths(void) {
    freeAllPaths(gCameraTasks);
}

/* Let the camera glide to another place; speed: 256 is at once. */
void cameraMoveTo(SVECTOR *eye, SVECTOR *target, s32 lens, s32 speed) {
    gCameraMoveEye.vx = eye->vx;
    gCameraMoveEye.vy = eye->vy;
    gCameraMoveEye.vz = eye->vz;
    gCameraMoveLens = lens;
    gCameraMoveTarget.vx = target->vx;
    gCameraMoveTarget.vy = target->vy;
    gCameraMoveTarget.vz = target->vz;
    gCameraMoveSpeed = speed;
}

/* Move a point by speed / 256 of the way to goal; returns how far that was. */
s32 cameraMovePoint(SVECTOR *point, SVECTOR *goal, s32 speed) {
    VECTOR step;
    VECTOR squares;

    step.vx = (goal->vx - point->vx) * speed / 256;
    step.vy = (goal->vy - point->vy) * speed / 256;
    step.vz = (goal->vz - point->vz) * speed / 256;
    point->vx += step.vx;
    point->vy += step.vy;
    point->vz += step.vz;
    Square0(&step, &squares);
    return SquareRoot0(squares.vx + squares.vy + squares.vz);
}

/* This is the camera matrix from now on; what the scripts have changed gets into it. */
void cameraUse(void *matrix) {
    u8 unused[0x60];

    if (gCameraMatrixNew != 0) {
        *(MATRIX *)matrix = gCameraMatrixNext;
    }
    gCameraMatrixNew = 0;
    gCameraMatrix = matrix;
    if (gCameraLensNew != 0) {
        gCameraLens = gCameraLensNew;
        fogSetNearFar(gFogNear, gFogFar, gCameraLens);
        SetGeomScreen(gCameraLens);
        gCameraLensNew = 0;
    }
}

/* Projection distance, from the next frame on. */
void cameraSetLens(s32 distance) {
    gCameraLensNew = distance;
}

/* The task of a camera script. */
void cameraScriptTask(CameraTask *camera) {
    s32 speed;
    s32 unused[2];
    s16 length = camera->script->length;

    if (length != 0) {
        speed = 0x40000 / length;
        speed >>= 6;
    } else {
        speed = 0;
    }
    camera->time += speed * gFrames;
    if (camera->time >= 0x1000) {
        if (gCameraTasks == camera) {
            camera->time = 0xFFF;
            cameraScriptStep(camera);
        }
        freePaths(camera);
        cameraScriptUnlink(camera);
        taskFree(camera);
    }
    if (gCameraTasks == camera && gFrames != 0) {
        cameraScriptStep(camera);
    }
}

/* This one takes over the camera; the others are forgotten. */
void cameraScriptReplace(CameraTask *camera) {
    freeAllPaths(gCameraTasks);
    gCameraTasks = camera;
}

/* Put it at the end of the list. */
void cameraScriptAppend(CameraTask *camera) {
    CameraTask *last = lastTask();

    if (last != 0) {
        last->next = camera;
    } else {
        freeAllPaths(gCameraTasks);
        gCameraTasks = camera;
    }
    camera->next = 0;
}

/* A camera script from a file is ready as it is. */
void cameraFromFile(void) {
}
