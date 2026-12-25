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
void cameraMakePaths(CameraKey *keys, Path **eye, Path **at, Path **lens, s32 timing, s32 count, u8 linked);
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
    s32 a, b;

    if (gCameraMoveSpeed != 0) {
        t = gCameraMoveSpeed;
        gCameraLensNew = gCameraLens + (gCameraMoveLens - gCameraLens) * t / 256;
        a = cameraMovePoint(&gCameraPos, &gCameraMoveEye, t);
        b = cameraMovePoint(&gCameraLookAt, &gCameraMoveTarget, gCameraMoveSpeed);
        a *= gCameraMoveSpeed;
        b *= gCameraMoveSpeed;
        if (a < 256 && b < 256) {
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
static inline s32 countKeys(CameraScript *s) {
    CameraKey *k;
    s32 n;

    if (s->u.count > 0) {
        return s->u.count;
    }
    k = s->u.list;
    n = 0;
    while (k != 0) {
        k = k->next;
        n++;
    }
    return n;
}

/* Give back the paths of a camera task. */
static inline void freePaths(CameraTask *o) {
    if (o->eye != 0) {
        memFree(o->eye);
        o->eye = 0;
    }
    if (o->at != 0) {
        memFree(o->at);
        o->at = 0;
    }
    if (o->lens != 0) {
        memFree(o->lens);
        o->lens = 0;
    }
}

/* Those of all camera tasks from this one on. */
static inline void freeAllPaths(CameraTask *o) {
    for (; o != 0; o = o->next) {
        freePaths(o);
    }
}

/* One step of a camera script. */
void cameraScriptStep(CameraTask *o) {
    CameraScript *s;
    s32 at;
    s32 t;
    Actor *actor;
    SVECTOR v;
    VECTOR v2;
    VECTOR sq;
    SVECTOR eye;
    char name[8];

    s = o->script;
    if (o->eye == 0) {
        if (s->u.count < 0) {
            cameraMakePaths(s->u.list, &o->eye, &o->at, &o->lens, s->timing, countKeys(s), 1);
        } else {
            cameraMakePaths(s->keys, &o->eye, &o->at, &o->lens, s->timing, countKeys(s), 0);
        }
    }
    if (s->follow) {
        actor = charPlaceBetween(&o->m, s->who, s->part, s->who2, s->part2, 0);
        if (s->sized && actor != 0) {
            v2.vx = actor->effectSize;
            v2.vy = actor->effectSize;
            v2.vz = actor->effectSize;
            ScaleMatrix(&o->m, &v2);
        }
    }
    t = curveTime(o->time, s->curve);
    pathAt(o->eye, t, &v);
    ApplyMatrixSV(&o->m, &v, &v);
    v.vx += o->m.t[0];
    v.vy += o->m.t[1];
    v.vz += o->m.t[2];
    cameraMovePoint(&gCameraPos, &v, s->speed);
    if (s->near) {
        v2.vx = gCameraPos.vx;
        v2.vy = 0;
        v2.vz = gCameraPos.vz;
        Square0(&v2, &sq);
        if (SquareRoot0(sq.vx + sq.vz) > 0x1800) {
            at = ratan2(gCameraPos.vz, gCameraPos.vx);
            gCameraPos.vx = (rcos(at) * 0x1800) / 4096;
            gCameraPos.vz = (rsin(at) * 0x1800) / 4096;
        }
    }
    pathAt(o->at, t, &v);
    ApplyMatrixSV(&o->m, &v, &v);
    v.vx += o->m.t[0];
    v.vy += o->m.t[1];
    v.vz += o->m.t[2];
    cameraMovePoint(&gCameraLookAt, &v, s->speed);
    pathAt(o->lens, t, &v);
    gCameraLensNew = v.vx;
    gCameraRoll = v.vy;
    if (!s->free && s->who != 0 && gCameraPos.vy > 0) {
        gCameraPos.vy = 0;
    }
    cameraLook();
    if (!s->free && s->who != 0) {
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
        *(s32 *)name = o->name;
        dbgPrintf("                       %s\n", name);
    }
    if (gAttackLoaded == 0) {
        freePaths(o);
    }
}

INCLUDE_RODATA("asm/nonmatchings/game/camera", gUnlinkCamText);

/* The last camera task of the list. */
static inline CameraTask *lastTask(void) {
    CameraTask *o = gCameraTasks;
    CameraTask *last = 0;

    while (o != 0) {
        last = o;
        o = o->next;
    }
    return last;
}

/* Start a camera script; with only one point there is no task, the camera just goes there. */
CameraTask *cameraScriptStart(CameraScript *s, s32 name) {
    MATRIX m;
    VECTOR scale;
    SVECTOR v;
    CameraTask *o, *next, *last;
    CameraKey *k;
    Actor *actor;

    if (gProgramKind == 0) {
        gAttackLoaded = 1;
    }
    if (gCameraTasks != 0) {
        switch (s->mode) {
        case 0:
        case 1:
            break;
        case 2:
            return 0;
        }
    }
    if (gDevMachine != 0 && !(func_803401EC(s->who) && func_803401EC(s->who2))) {
        /* "Ain't got the target or caster this position is relative to" */
        errorPrint("\221\212\221\316\222l\202\360\216w\222\350\202\265\202\304\202\242\202\351\ntarget\ncaster\n\202\252\202\313\202\245");
        return 0;
    }
    actor = charPlaceBetween(&m, s->who, s->part, s->who2, s->part2, 0);
    if (s->sized && actor != 0) {
        scale.vx = actor->effectSize;
        scale.vy = actor->effectSize;
        scale.vz = actor->effectSize;
        ScaleMatrix(&m, &scale);
    }
    if (s->mode != 1) {
        k = s->u.list;
        if ((s32)k >= 0) {
            k = s->keys;
        }
        v.vx = k->x;
        v.vy = k->y;
        v.vz = k->z;
        ApplyMatrixSV(&m, &v, &v);
        v.vx += m.t[0];
        v.vy += m.t[1];
        v.vz += m.t[2];
        gCameraPos.vx = v.vx;
        gCameraPos.vy = v.vy;
        gCameraPos.vz = v.vz;
        v.vx = k->atX;
        v.vy = k->atY;
        v.vz = k->atZ;
        ApplyMatrixSV(&m, &v, &v);
        v.vx += m.t[0];
        v.vy += m.t[1];
        v.vz += m.t[2];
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
    if (countKeys(s) < 2) {
        return 0;
    }
    o = taskAllocMust(sizeof(CameraTask), cameraScriptTask);
    o->script = s;
    o->time = 0;
    o->name = name;
    o->m = m;
    o->at = 0;
    o->eye = 0;
    o->lens = 0;
    if (s->mode == 1) {
        last = lastTask();
        if (last != 0) {
            last->next = o;
        } else {
            freeAllPaths(gCameraTasks);
            gCameraTasks = o;
        }
        o->next = 0;
    } else {
        next = gCameraTasks;
        o->next = next;
        freeAllPaths(next);
        gCameraTasks = o;
    }
    return o;
}

/* Make the paths of a camera script. */
#define collect(X, Y, Z) \
    if (linked) { \
        for (p = buf, i = 0, k = keys; i != cnt; i++, p++) { \
            p->vx = k->X; \
            p->vy = k->Y; \
            p->vz = Z; \
            k = k->next; \
        } \
    } else { \
        for (p = buf, i = 0, k = keys; i != cnt; i++, p++) { \
            p->vx = k->X; \
            p->vy = k->Y; \
            p->vz = Z; \
            k++; \
        } \
    }
/* Make the three paths of a camera script: eye, point it looks at, lens and roll. */
void cameraMakePaths(CameraKey *keys, Path **eyeOut, Path **atOut, Path **lensOut, s32 timing, s32 count, u8 linked) {
    s32 cnt = count;
    SVECTOR *buf;
    SVECTOR *p;
    Path *eye;
    Path *at;
    Path *lens;
    CameraKey *k;
    PathPoint *src;
    PathPoint *d1;
    PathPoint *d2;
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
    at = memAlloc(n, 1, 1);
    lens = memAlloc(n, 1, 1);
    eye->count = 0;
    at->count = 0;
    lens->count = 0;
    collect(atX, atY, k->atZ)
    splineLines(cnt, buf, pathAddLine, at);
    at->count++;
    pathMeasure(at);
    collect(x, y, k->z)
    splineLines(cnt, buf, pathAddLine, eye);
    eye->count++;
    pathMeasure(eye);
    collect(lens, roll, 0)
    splineLines(cnt, buf, pathAddLine, lens);
    lens->count++;
    pathMeasure(lens);
    n = eye->count - 1;
    if (eye->count == at->count && lens->count != eye->count) {
        errorStop();
    }
    switch (timing) {
    case 1:
        d1 = eye->points;
        src = at->points;
        d2 = lens->points;
        break;
    case 2:
        d2 = eye->points;
        d1 = at->points;
        src = lens->points;
        break;
    default:
        src = eye->points;
        d1 = at->points;
        d2 = lens->points;
        break;
    }
    if (n > 0) {
        i = 0;
        do {
            d1->t = src->t;
            d2->t = src->t;
            src++;
            d1++;
            d2++;
        } while (++i != n);
    }
    memFree(buf);
    *eyeOut = eye;
    *atOut = at;
    *lensOut = lens;
}

/* The camera's matrix: from eye to at. */
static inline void lookAt(SVECTOR *eye, SVECTOR *at, SVECTOR *up, MATRIX *m) {
    VECTOR a, z, x, y;
    s32 e;

    a.vx = at->vx - eye->vx;
    a.vy = at->vy - eye->vy;
    a.vz = at->vz - eye->vz;
    e = up->vx;
    y.vx = e;
    y.vy = up->vy;
    y.vz = up->vz;
    VectorNormal(&a, &z);
    OuterProduct12(&y, &z, &a);
    VectorNormal(&a, &x);
    OuterProduct12(&z, &x, &a);
    VectorNormal(&a, &y);
    if (m) e = 1; /* FAKE: leaves no code, decides registers */
    m->m[0][0] = x.vx;
    m->m[0][1] = x.vy;
    m->m[0][2] = x.vz;
    m->m[1][0] = y.vx;
    m->m[1][1] = y.vy;
    m->m[1][2] = y.vz;
    m->m[2][0] = z.vx;
    m->m[2][1] = z.vy;
    m->m[2][2] = z.vz;
    ApplyMatrix(m, eye, &a);
    gCameraMatrixNew = 1;
    gCameraMoveSpeed = 0;
    m->t[0] = -a.vx;
    m->t[1] = -a.vy;
    m->t[2] = -a.vz;
}

/* The camera matrix for the eye and the point it looks at. */
void cameraLook(void) {
    s32 x;
    SVECTOR up;
    SVECTOR rot;
    VECTOR d;
    MATRIX m;

    d.vx = gCameraLookAt.vx - gCameraPos.vx;
    d.vy = gCameraLookAt.vy - gCameraPos.vy;
    d.vz = gCameraLookAt.vz - gCameraPos.vz;
    x = -d.vx;
    rot.vy = ratan2(x, -d.vz);
    rot.vx = 0;
    rot.vz = gCameraRoll * 4;
    RotMatrix(&rot, &m);
    up.vx = 0;
    up.vy = 0x1000;
    up.vz = 0;
    ApplyMatrixSV(&m, &up, &gCameraUp);
    if (up.vy) x = 1; /* FAKE: leaves no code, decides registers */
    lookAt(&gCameraPos, &gCameraLookAt, &gCameraUp, &gCameraMatrixNext);
}

#define rotate(r, m, x, y, z) { \
    SVECTOR *r_ = r; \
    MATRIX *m_ = m; \
    (r)->vx = x; \
    (r)->vy = y; \
    (r)->vz = z; \
    RotMatrix(r_, m_); \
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
Actor *charPlace(MATRIX *m, s32 who, s32 part) {
    VECTOR v;
    SVECTOR r, c;
    Actor *ret = 0;
    Actor *o;
    BattleChar *q;
    s32 i, sum;

    c.vx = 0;
    c.vy = 0;
    c.vz = 0;
    switch (who) {
    case 7:
    case 0x18:
    zero:
        moveTo(m, 0, 0, 0)
        rotate(&r, m, 0, 0, 0)
        break;
    case 0x19:
        o = lookupCaster(0)->actor;
        goto side;
    case 0x1A:
        o = lookupTarget(0)->actor;
    side:
        if (o->pos.vx > 0) {
            moveTo(m, 0x800, 0, 0)
            rotate(&r, m, 0, 0, 0)
        } else {
            moveTo(m, -0x800, 0, 0)
            rotate(&r, m, 0, 0x800, 0)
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
        q = lookupTarget(who - 0xD);
        if (q == 0) {
            goto zero;
        }
        o = q->actor;
        actorAttachPoint(o, part, &c, m);
        rotate(&r, m, 0, o->rot.vy, 0)
        ret = o;
        break;
    case 0xA:
    case 0xB:
        q = lookupCaster(who - 9);
        if (q == 0) {
            goto zero;
        }
        o = q->actor;
        actorAttachPoint(o, part, &c, m);
        rotate(&r, m, 0, o->rot.vy, 0)
        ret = o;
        break;
    case 1:
    case 9:
        q = lookupCaster(0);
        if (q == 0) {
            goto zero;
        }
        o = q->actor;
        actorAttachPoint(o, part, &c, m);
        rotate(&r, m, 0, o->rot.vy, 0)
        ret = o;
        break;
    case 2:
    case 0xD:
        q = lookupTarget(0);
        if (q == 0) {
            goto zero;
        }
        o = q->actor;
        actorAttachPoint(o, part, &c, m);
        rotate(&r, m, 0, o->rot.vy, 0)
        ret = o;
        break;
    case 8:
        q = lookupCaster(-1);
    other:
        if (q == 0) {
            goto zero;
        }
        if (!(*(u8 *)&q->flags >> 7)) {
            o = q->actor;
            if (o != 0) {
                actorAttachPoint(o, part, &c, m);
                rotate(&r, m, 0, o->rot.vy, 0)
                ret = o;
            }
        } else {
            Particle *e = (Particle *)q->actor;    /* a particle stands for it */

            if ((e->res->flags & 0x3F) == 0x14) {
                actorAttachPoint(resourceData(e->res), part, &c, m);
                rotate(&r, m, 0, o->rot.vy, 0)     /* bug: nothing has set o */
                ret = o;
            } else {
                rotate(&r, m, 0, -ratan2(e->vz >> 4, e->vx >> 4), 0)
                m->t[0] = high(e->x);
                m->t[1] = high(e->y);
                m->t[2] = high(e->z);
            }
        }
        break;
    case 0xC:
        q = lookupTarget(-1);
        goto other;
    case 5: {
        SVECTOR max, min;

        i = 0;
        while ((q = lookupChar(i)) != 0) {
            actorAttachPoint(q->actor, part, &gCharPlaces[i], &gCharPlaceMatrix);
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        pointsBox(gCharPlaces, i, &c, &max, &min);
        moveTo(m, c.vx, c.vy, c.vz)
        rotate(gCharPlaces, m, 0, 0, 0)
        break;
    }
    case 3: {
        SVECTOR max, min;

        sum = 0;
        i = 0;
        while ((q = lookupCaster(i)) != 0) {
            o = q->actor;
            sum += o->rot.vy & 0xFFF;
            actorAttachPoint(o, part, &gCharPlaces[i], &gCharPlaceMatrix);
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        sum /= i;
        pointsBox(gCharPlaces, i, &c, &max, &min);
        moveTo(m, c.vx, c.vy, c.vz)
        rotate(gCharPlaces, m, 0, sum, 0)
        break;
    }
    case 4: {
        SVECTOR max, min;

        sum = 0;
        i = 0;
        while ((q = lookupTarget(i)) != 0) {
            o = q->actor;
            sum += o->rot.vy & 0xFFF;
            actorAttachPoint(o, part, &gCharPlaces[i], &gCharPlaceMatrix);
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        sum /= i;
        pointsBox(gCharPlaces, i, &c, &max, &min);
        moveTo(m, c.vx, c.vy, c.vz)
        rotate(gCharPlaces, m, 0, sum, 0)
        break;
    }
    case 0x16: {
        SVECTOR max, min;

        sum = 0;
        i = 0;
        while ((q = lookupTarget(i)) != 0) {
            o = q->actor;
            sum += o->rot.vy & 0xFFF;
            actorAttachPoint(o, part, &gCharPlaces[i], &gCharPlaceMatrix);
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        sum /= i;
        pointsBox(gCharPlaces, i, &c, &max, &min);
        c.vy = 0;
        moveTo(m, c.vx, c.vy, c.vz)
        rotate(gCharPlaces, m, 0, sum, 0)
        break;
    }
    case 0x17: {
        SVECTOR max, min;

        sum = 0;
        i = 0;
        while ((q = lookupTarget(i)) != 0) {
            o = q->actor;
            sum += o->rot.vy & 0xFFF;
            gCharPlaces[i].vx = q->pos.vx;
            gCharPlaces[i].vy = q->pos.vy;
            gCharPlaces[i].vz = q->pos.vz;
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        sum /= i;
        pointsBox(gCharPlaces, i, &c, &max, &min);
        c.vy = 0;
        moveTo(m, c.vx, c.vy, c.vz)
        rotate(gCharPlaces, m, 0, sum, 0)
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
Actor *charPlaceBetween(MATRIX *m, s32 who, s32 part, s32 who2, s32 part2, s32 arg) {
    register u32 sp asm("$29");
    SVECTOR a;
    SVECTOR b;
    SVECTOR rot;
    MATRIX m2;
    VECTOR d;
    VECTOR sq;
    VECTOR scale;
    s32 len;
    s32 s;

    if (sp <= 0x1F80017F) {
        gBetweenMatrix = m;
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
        *m = gNoRotation;
        m->t[2] = 0;
        m->t[1] = 0;
        m->t[0] = 0;
        return;    /* bug: whatever is in the register */
    }
    charPlace(m, who, part);
    if (who2 == 0) {
        return;    /* the result of charPlace is still there */
    }
    charPlace(&m2, who2, part2);
    a.vx = m->t[0];
    a.vy = m->t[1];
    a.vz = m->t[2];
    b.vx = m2.t[0];
    b.vy = m2.t[1];
    b.vz = m2.t[2];
    d.vy = b.vy - a.vy;
    d.vx = b.vx - a.vx;
    d.vz = b.vz - a.vz;
    Square0(&d, &sq);
    len = SquareRoot0(sq.vx + sq.vz);
    rot.vx = 0;
    rot.vy = -ratan2(d.vz, d.vx);
    rot.vz = ratan2(d.vy, (len << 1) >> 1);
    RotMatrix(&rot, m);
    if (rot.vz & 0x3FF) {
        rot.vz++;
    }
    s = (len << 13) / rcos(rot.vz);
    scale.vy = 0x1000;
    a.vx += b.vx;
    a.vy += b.vy;
    a.vz += b.vz;
    a.vx /= 2;
    a.vy /= 2;
    a.vz /= 2;
    scale.vx = s;
    scale.vz = s;
    m->t[0] = a.vx;
    m->t[1] = a.vy;
    m->t[2] = a.vz;
    ScaleMatrix(m, &scale);
}

/* n, an "attach point" of the editor: 0: where it stands, 1: its top, 2 to 0x21: bone n - 2, 0x22: the ground
 * below it, 0x23: its middle (not in the editor's list). */
void actorAttachPoint(Actor *actor, s32 n, SVECTOR *pos, MATRIX *m) {
    Actor *a = actor;
    VECTOR v;
    SVECTOR rot;
    s32 unused[2];
    s32 at;
    MATRIX *bone;

    memset(&rot, 0, sizeof(rot));
    if (a->other != 0) {
        a = a->other;
    }
    switch (n) {
    case 0:
        pos->vx = a->pos.vx >> 12;
        pos->vy = a->pos.vy >> 12;
        pos->vz = a->pos.vz >> 12;
        rot.vy = a->rot.vy;
        RotMatrix(&rot, m);
        break;
    case 1:
        pos->vx = a->pos.vx >> 12;
        pos->vy = (a->pos.vy >> 12) + a->top;
        pos->vz = a->pos.vz >> 12;
        rot.vy = a->rot.vy;
        RotMatrix(&rot, m);
        break;
    case 0x22:
        pos->vx = a->pos.vx >> 12;
        pos->vy = 0;
        pos->vz = a->pos.vz >> 12;
        rot.vy = a->rot.vy;
        RotMatrix(&rot, m);
        break;
    case 0x23:
        pos->vx = a->pos.vx >> 12;
        pos->vy = (a->pos.vy >> 12) + a->top / 2;
        pos->vz = a->pos.vz >> 12;
        rot.vy = a->rot.vy;
        RotMatrix(&rot, m);
        break;
    default:
        actorGetPoint(a, n - 2, &at, &bone);
        ApplyMatrixSV(bone, (SVECTOR *)at, pos);
        pos->vx += bone->t[0];
        pos->vy += bone->t[1];
        pos->vz += bone->t[2];
        *m = *bone;
        break;
    }
    v.vx = pos->vx;
    v.vy = pos->vy;
    v.vz = pos->vz;
    TransMatrix(m, &v);
}

/* Build a look-at matrix from eye, target and up vectors. */
void lookAtMatrix(MATRIX *m, SVECTOR *eye, SVECTOR *at, SVECTOR *up) {
    VECTOR d, z, x, y;

    d.vx = at->vx - eye->vx;
    d.vy = at->vy - eye->vy;
    d.vz = at->vz - eye->vz;
    y.vx = up->vx;
    y.vy = up->vy;
    y.vz = up->vz;
    VectorNormal(&d, &z);
    OuterProduct12(&y, &z, &d);
    VectorNormal(&d, &x);
    OuterProduct12(&z, &x, &d);
    VectorNormal(&d, &y);
    m->m[0][0] = x.vx;
    m->m[0][1] = x.vy;
    m->m[0][2] = x.vz;
    m->m[1][0] = y.vx;
    m->m[1][1] = y.vy;
    m->m[1][2] = y.vz;
    m->m[2][0] = z.vx;
    m->m[2][1] = z.vy;
    m->m[2][2] = z.vz;
    ApplyMatrix(m, eye, &d);
    m->t[0] = -d.vx;
    m->t[1] = -d.vy;
    m->t[2] = -d.vz;
}

/* End all camera scripts. */
void cameraScriptEndAll(void) {
    CameraTask *o;

    while ((o = gCameraTasks) != 0) {
        freePaths(o);
        cameraScriptUnlink(o);
        taskFree(o);
    }
    gCameraMoveSpeed = 0;
    gCameraMatrixNew = 0;
    gCameraScriptName = 0;
    gAttackLoaded = 0;
}

/* Start the camera script with this name, if there is one. */
void cameraScriptStartByName(s32 name) {
    Resource *r = resourceFind(0xC, name);

    if (r != 0) {
        cameraScriptStart(resourceData(r), name);
        gCameraMoveSpeed = 0;
    }
}

/* Is a camera script running? name 0: any. */
u8 cameraScriptRunning(s32 name) {
    CameraTask *o = gCameraTasks;

    if (o == 0) {
        return 0;
    }
    do {
        if (name == 0 || o->name == name) {
            return 1;
        }
        o = o->next;
    } while (o != 0);
    return 0;
}

/* Set the camera matrix. */
void cameraSetMatrix(MATRIX *m) {
    gCameraMatrixNext = *m;
    gCameraMatrixNew = 1;
}

/* This one takes over the camera; it comes back to the others later. */
void cameraScriptPush(CameraTask *o) {
    freeAllPaths(o->next = gCameraTasks);
    gCameraTasks = o;
}

/* Take it out of the list. */
void cameraScriptUnlink(CameraTask *o) {
    CameraTask *p = gCameraTasks;
    CameraTask *prev = 0;
    CameraTask *next;

    while (p != 0) {
        if (p == o) {
            if (prev != 0) {
                prev->next = p->next;
            } else {
                next = p->next;
                freeAllPaths(gCameraTasks);
                gCameraTasks = next;
            }
            break;
        }
        prev = p;
        p = p->next;
    }
    if (p == 0) {
        errorPrint(gUnlinkCamText);
    }
}

/* End all with this script. */
void cameraScriptEnd(Resource *r) {
    CameraTask *o;

restart:
    o = gCameraTasks;
    while (o != 0) {
        if (o->name == r->name || o->script == resourceData(r)) {
            freePaths(o);
            cameraScriptUnlink(o);
            taskFree(o);
            goto restart;
        }
        o = o->next;
    }
}

/* Start this camera script. */
void cameraScriptStartRes(Resource *r) {
    cameraScriptStart(resourceData(r), r->name);
    gCameraMoveSpeed = 0;
}

/* End those that belong to `name`. */
void cameraScriptEndByName(s32 name) {
    Resource *r = 0;

    while ((r = resourceFindNext(r, 0xC, name)) != 0) {
        cameraScriptEnd(r);
    }
}

/* Give back the paths of all camera tasks. */
void cameraFreePaths(void) {
    freeAllPaths(gCameraTasks);
}

/* Let the camera glide to another place; speed: 256 is at once. */
void cameraMoveTo(SVECTOR *eye, SVECTOR *at, s32 lens, s32 speed) {
    gCameraMoveEye.vx = eye->vx;
    gCameraMoveEye.vy = eye->vy;
    gCameraMoveEye.vz = eye->vz;
    gCameraMoveLens = lens;
    gCameraMoveTarget.vx = at->vx;
    gCameraMoveTarget.vy = at->vy;
    gCameraMoveTarget.vz = at->vz;
    gCameraMoveSpeed = speed;
}

/* Move a by speed / 256 of the way to b; returns how far that was. */
s32 cameraMovePoint(SVECTOR *a, SVECTOR *b, s32 speed) {
    VECTOR d;
    VECTOR sq;

    d.vx = (b->vx - a->vx) * speed / 256;
    d.vy = (b->vy - a->vy) * speed / 256;
    d.vz = (b->vz - a->vz) * speed / 256;
    a->vx += d.vx;
    a->vy += d.vy;
    a->vz += d.vz;
    Square0(&d, &sq);
    return SquareRoot0(sq.vx + sq.vy + sq.vz);
}

/* m is the camera matrix from now on; what the scripts have changed gets into it. */
void cameraUse(void *m) {
    u8 unused[0x60];

    if (gCameraMatrixNew != 0) {
        *(MATRIX *)m = gCameraMatrixNext;
    }
    gCameraMatrixNew = 0;
    gCameraMatrix = m;
    if (gCameraLensNew != 0) {
        gCameraLens = gCameraLensNew;
        fogSetNearFar(gFogNear, gFogFar, gCameraLens);
        SetGeomScreen(gCameraLens);
        gCameraLensNew = 0;
    }
}

/* Projection distance, from the next frame on. */
void cameraSetLens(s32 h) {
    gCameraLensNew = h;
}

/* The task of a camera script. */
void cameraScriptTask(CameraTask *o) {
    s32 speed;
    s32 unused[2];
    s16 length = o->script->length;

    if (length != 0) {
        speed = 0x40000 / length;
        speed >>= 6;
    } else {
        speed = 0;
    }
    o->time += speed * gFrames;
    if (o->time >= 0x1000) {
        if (gCameraTasks == o) {
            o->time = 0xFFF;
            cameraScriptStep(o);
        }
        freePaths(o);
        cameraScriptUnlink(o);
        taskFree(o);
    }
    if (gCameraTasks == o && gFrames != 0) {
        cameraScriptStep(o);
    }
}

/* This one takes over the camera; the others are forgotten. */
void cameraScriptReplace(CameraTask *o) {
    freeAllPaths(gCameraTasks);
    gCameraTasks = o;
}

/* Put it at the end of the list. */
void cameraScriptAppend(CameraTask *o) {
    CameraTask *last = lastTask();

    if (last != 0) {
        last->next = o;
    } else {
        freeAllPaths(gCameraTasks);
        gCameraTasks = o;
    }
    o->next = 0;
}

/* A camera script from a file is ready as it is. */
void cameraFromFile(void) {
}
