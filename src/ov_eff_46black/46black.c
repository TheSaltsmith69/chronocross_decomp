#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_TARGET_START = 0x180,   /* s ROLL, s WAIT, s FRAME, s DUMMY */
    EFC_BG_START = 0x181,       /* s ROLL, s WAIT, s FRAME, s DUMMY */
    EFC_EF_END = 0x182,
};

typedef struct {
    CVECTOR c;
    s32 uv0, uv1;
    u16 uv2, i0, i1, i2;
} FaceFT3;
typedef struct {
    u16 uv0, clut, uv1, tpage, uv2, uv3;
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR c3;
} Cell;
typedef struct {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    s32 uv0, uv1;
    u16 uv2, i0, i1, i2;
} FaceGT3;
typedef struct {
    SVECTOR *verts;
    FaceFT3 *prims4;
    Cell *cells;           /* 0x08 */
    s32 nverts;           /* 0x0C */
    u16 nprims4, flags;     /* 0x10 */
    u8 r, g, b, cd;  /* 0x14 */
    u8 pad18[0x4];
    s16 depth;            /* 0x1C */
    u16 nprims20;         /* 0x1E */
    FaceGT3 *prims20;         /* 0x20 */
} SwirlGround;
typedef struct {
    Actor *actor;
    u8 pad4[0x10];
    u32 common : 8;
    u32 hidden : 1;
} HiddenActor;
typedef struct {
    u32 tag;
    CVECTOR c0;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad;
} PolyFT3;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    s16 x0, y0;
    u16 uv0, clut;
    CVECTOR c1;
    s16 x1, y1;
    u16 uv1, tpage;
    CVECTOR c2;
    s16 x2, y2, uv2, pad;
} PolyGT3;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    s16 x0, y0;
    u16 uv0, clut;
    CVECTOR c1;
    s16 x1, y1;
    u16 uv1, tpage;
    CVECTOR c2;
    s16 x2, y2;
    u16 uv2, pad;
    CVECTOR c3;
    s16 x3, y3;
    u16 uv3, pad3;
} PolyGT4;

extern u8 gFogOn;
extern s32 gDepthShift;
extern s32 gParentMatrix;
extern u8 gDbgTimeFormat[];
extern MATRIX gIdentity;
extern u8 gEffectCommands[];
extern s32 gEffectTime;
extern s32 gDbgTime;
extern s32 gTargetTime;
extern s32 gGroundTime;
extern s32 gTargetSwirls;
extern s32 gGroundSwirls;
extern s32 gTargetRoll;
extern s32 gTargetWait;
extern s32 gTargetFrames;
extern s32 gGroundRoll;
extern s32 gGroundWait;
extern s32 gGroundFrames;
extern BattleChar *gWho; /* the character being worked on */
extern SwirlGround *gGround;
extern s16 gSwirlDepth;
extern s16 gSwirlTranslucent;
extern s16 gSwirlBlend;
extern s32 gSwirlColor;
void DpqColor(CVECTOR *, s32, CVECTOR *);
void ReadRotMatrix(MATRIX *);
void matrixInverse(MATRIX *, MATRIX *);
void modelDrawFog(Model *, s32);
s32 fighterDrawParts(s32, s32);
void programFrame(void);

void commandTargetStart(EffectMsg *msg);
void commandBgStart(EffectMsg *msg);
void commandEfEnd();
void particleDrawSwirling(Particle *particle);
void programStart(void);
void programEnd(void);
void swirlVertex(SVECTOR *out, SVECTOR *vert, s32 t);
void swirlGroundVertex(SVECTOR *out, SVECTOR *vert, s32 t);
void actorSkinWeighted(Actor *actor, SVECTOR *out, CVECTOR *outNormals);
void actorDrawSkinned(Actor *actor, u32 *ot);
void modelDrawSwirling(Model *model, u32 *ot);
void swirlGroundDraw(SwirlGround *ground, s32 ot);
void swirlGroundDrawFT3(SVECTOR *verts, u16 cnt, FaceFT3 *face, s32 *ot);
void swirlGroundDrawFogGT3(SVECTOR *verts, u16 cnt, FaceGT3 *face, s32 *ot);
void swirlGroundDrawFogFT3(SVECTOR *verts, u16 cnt, FaceFT3 *face, s32 *ot);
void swirlGroundDrawGT3(SVECTOR *verts, u16 cnt, FaceGT3 *face, s32 *ot);
void swirlGroundDrawCells(Cell *cells, s32 *ot, SVECTOR *r);
void swirlGroundDrawFogCells(Cell *cells, s32 *ot, SVECTOR *r);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_TARGET_START/EFC_BG_START/EFC_EF_END run the
 * effects, others go to the default handler. Modes 0, EFC_TARGET_START, EFC_BG_START, EFC_EF_END, 1 return `ret` unset
 * (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_TARGET_START:
        commandTargetStart(msg);
        break;
    case EFC_BG_START:
        commandBgStart(msg);
        break;
    case EFC_EF_END:
        commandEfEnd(msg);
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

/* Command TARGET_START: the targets begin to swirl into the middle. */
void commandTargetStart(EffectMsg *msg) {
    s32 i;

    gTargetSwirls = 1;
    gTargetTime = 0x28;
    gTargetRoll = msg->h[4];
    gTargetWait = msg->h[5];
    gTargetFrames = msg->h[6];
    i = 0;
    while ((gWho = lookupTarget(i)) != 0) {
        BattleChar *target = lookupTarget(i);
        Actor *actor = target->actor;

        i++;
        gWho = target;
        actorStartMotion(actor, 5, 0x1E);
    }
}

/* Command BG_START: the ground begins to swirl into the middle. */
void commandBgStart(EffectMsg *msg) {
    gGroundSwirls = 1;
    gGroundTime = 0;
    gGroundRoll = msg->h[4];
    gGroundWait = msg->h[5];
    gGroundFrames = msg->h[6];
}

/* Command EF_END: nothing swirls any more; the particles "near" and "far" are drawn as usual again. */
void commandEfEnd() {
    Resource *res = 0;
    Particle *first, *each;

    gTargetSwirls = 0;
    gGroundSwirls = 0;
    gTargetTime = 0;
    gGroundTime = 0;
    while ((res = resourceFindNext(res, 0xA, 0x7261656E)) != 0) {
        first = genNextParticle(0, res);
        if (first != 0 && (first->res->flags & 0x3F) == 0xE) {
            taskSetDraw(first, particleDrawModel);
        }
    }
    while ((res = resourceFindNext(res, 0xA, 0x726166)) != 0) {
        each = 0;
        while ((each = genNextParticle(each, res)) != 0) {
            if ((each->res->flags & 0x3F) == 0xE) {
                taskSetDraw(each, particleDrawModel);
            }
        }
    }
}

/* Sync the object's sprite with it: angle, semi-transparency mode (low 3 bits of the flags at
 * +0x88, 0 = opaque) and position, then submit it. Skipped while particleSetGte is busy. */
void particleDrawSwirling(Particle *particle) {
    Particle *obj;
    u8 hidden;
    Model *model;

    hidden = particleSetGte(particle);
    obj = particle;
    model = resourceData(obj->res);
    if (hidden == 0) {
        model->depth = obj->depth;
        if (obj->flags & 7) {
            model->flags |= MODEL_TRANSLUCENT;
            model->blend |= 0x62;
            model->blend |= ((*(u8 *)&obj->flags & 7) - 1) << 5;
        } else {
            model->flags &= ~MODEL_TRANSLUCENT;
            model->blend &= ~2;
        }
        *(s32 *)&model->color = *(s32 *)&obj->color;
        modelDrawSwirling(model, gOt);
    }
}

/* Start: find the ground, let the particles "near" and "far" swirl and hide the targets, which this effect draws
 * itself. */
void programStart(void) {
    Resource *res;
    Particle *particle;
    s32 i;

    gEffectTime = 0;
    res = 0;
    while ((res = resourceFindNext(res, 0x13, 0)) != 0) {
        gGround = resourceData(res);
        gGround->flags = 1;
        gGround->depth = 0x64;
    }
    while ((res = resourceFindNext(res, 0xA, 0x7261656E)) != 0) {
        particle = 0;
        while ((particle = genNextParticle(particle, res)) != 0) {
            if ((particle->res->flags & 0x3F) == 0xE) {
                taskSetDraw(particle, particleDrawSwirling);
            }
        }
    }
    while ((res = resourceFindNext(res, 0xA, 0x726166)) != 0) {
        particle = 0;
        while ((particle = genNextParticle(particle, res)) != 0) {
            if ((particle->res->flags & 0x3F) == 0xE) {
                taskSetDraw(particle, particleDrawSwirling);
            }
        }
    }
    i = 0;
    while ((gWho = lookupTarget(i)) != 0) {
        gWho = lookupTarget(i);
        actorSetFlags(gWho->actor, ACTOR_HIDDEN);
        i++;
    }
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Every frame: draw the ground and one side, all of it swirling, in place of the usual drawing. */
void programFrame(void) {
    s32 i;
    s32 target;
    s32 frames;

    gEffectTime += frames = gFrames;
    if (gTargetSwirls != 0) {
        gTargetTime += frames;
    }
    if (gGroundSwirls != 0) {
        gGroundTime += frames;
    }
    gDbgTime += frames;
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    swirlGroundDraw(gGround, (s32)(gOt + 400));
    gWho = lookupTarget(0);
    if (gWho->model & 0x8000) {
        i = 0;
        for (;;) {
            target = (s32)lookupTarget(i);
            gWho = (BattleChar *)target;
            if (target == 0) {
                break;
            }
        target = *(s32 *)target;
        actorClearFlags((Actor *)target, ACTOR_HIDDEN);
            i++;
        gActorCamera = gCameraMatrix;
        actorSetMotionSpeed((Actor *)target, (gFrames << 22) >> 16);
        actorUpdateMotion((Actor *)target);
        gParentMatrix = 0;
        actorDrawSkinned((Actor *)target, gOt);
        actorSetFlags((Actor *)target, ACTOR_HIDDEN);
        }
    } else {
        i = 0;
        for (;;) {
            target = (s32)lookupChar(i);
            gWho = (BattleChar *)target;
            if (target == 0) {
                break;
            }
            if (!(((BattleChar *)target)->model & 0x8000) && !((((BattleChar *)target)->flags >> 8) & 1)) {
        target = *(s32 *)target;
        actorClearFlags((Actor *)target, ACTOR_HIDDEN);
        gActorCamera = gCameraMatrix;
        actorSetMotionSpeed((Actor *)target, (gFrames << 22) >> 16);
        actorUpdateMotion((Actor *)target);
        gParentMatrix = 0;
        actorDrawSkinned((Actor *)target, gOt);
        actorSetFlags((Actor *)target, ACTOR_HIDDEN);
            }
            i++;
        }
    }
    if (gDevMachine != 0) {
        dbgPrintf(gDbgTimeFormat, gDbgTime);
    }
}

/* End: the ground is drawn as usual again and everybody who was not hidden before is shown. */
void programEnd(void) {
    s32 i = 0;
    HiddenActor *actor;
    gGround->flags = 0;
    while ((actor = (HiddenActor *)(gWho = lookupChar(i))) != 0) {
        if (actor->hidden == 0) {
            actorClearFlags(actor->actor, ACTOR_HIDDEN);
        }
        i++;
    }
    toolsRemoveCommands(gEffectCommands);
}

/* Move a vertex of a target on its way into the middle: after a wait that grows with the distance it goes in and up to
 * 200 above the ground, turning around the middle. */
void swirlVertex(SVECTOR *out, SVECTOR *vert, s32 t) {
    SVECTOR way;
    VECTOR moved;
    s32 k, n;

    n = SquareRoot0(vert->vx * vert->vx + vert->vy * vert->vy + vert->vz * vert->vz);
    way.vx = -vert->vx;
    way.vy = -0xC8 - vert->vy;
    way.vz = -vert->vz;
    k = t - (n >> gTargetWait);
    if (k < 0) {
        k = 0;
    }
    if (k <= gTargetFrames) {
        moved.vx = vert->vx + way.vx / gTargetFrames * k;
        moved.vy = vert->vy + way.vy / gTargetFrames * k;
        moved.vz = vert->vz + way.vz / gTargetFrames * k;
        out->vx = (moved.vz * rsin(k << gTargetRoll) >> 12) + (moved.vx * rcos(k << gTargetRoll) >> 12);
        out->vy = moved.vy;
        out->vz = (moved.vz * rcos(k << gTargetRoll) >> 12) - (moved.vx * rsin(k << gTargetRoll) >> 12);
    } else {
        out->vx = 0;
        out->vy = -0xC8;
        out->vz = 0;
    }
}

/* Move a vertex of the ground on its way into the middle: after a wait that grows with the distance it goes in and up
 * to 200 above the ground, turning around the middle. */
void swirlGroundVertex(SVECTOR *out, SVECTOR *vert, s32 t) {
    SVECTOR way;
    VECTOR moved;
    s32 k, n;

    n = SquareRoot0(vert->vx * vert->vx + vert->vy * vert->vy + vert->vz * vert->vz);
    way.vx = -vert->vx;
    way.vy = -0xC8 - vert->vy;
    way.vz = -vert->vz;
    k = t - (n >> gGroundWait);
    if (k < 0) {
        k = 0;
    }
    if (k <= gGroundFrames) {
        moved.vx = vert->vx + way.vx / gGroundFrames * k;
        moved.vy = vert->vy + way.vy / gGroundFrames * k;
        moved.vz = vert->vz + way.vz / gGroundFrames * k;
        out->vx = (moved.vz * rsin(k << gGroundRoll) >> 12) + (moved.vx * rcos(k << gGroundRoll) >> 12);
        out->vy = moved.vy;
        out->vz = (moved.vz * rcos(k << gGroundRoll) >> 12) - (moved.vx * rsin(k << gGroundRoll) >> 12);
    } else {
        out->vx = 0;
        out->vy = -0xC8;
        out->vz = 0;
    }
}

#define gte_rtv0() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 3, 0")

#define gte_stlv_sv(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")

#define gte_rt() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")

#define gte_SetRotMatrix(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")

#define gte_SetTransMatrix(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")

/* Skin a model's vertices and normals like the program does; swirlVertex then moves every vertex. */
void actorSkinWeighted(Actor *actor, SVECTOR *out, CVECTOR *outNormals) {
    SVECTOR pad;
    CVECTOR packed;
    SVECTOR v, place0, place1;
    s32 pad2[4];
    MATRIX matrix0, matrix1;
    s32 *mesh = actor->model->meshes;
    s32 n = *mesh++;
    Bone *bone = actor->bones;
    s32 *weights, *entry;
    CVECTOR *nrm;
    SVECTOR *vert;
    s32 cnt, k, pairs, words, pairWord, weight1, weight0;
    MATRIX *matrix;

    while (--n != -1) {
        entry = (s32 *)*mesh++;
        nrm = (CVECTOR *)entry[2];
        cnt = entry[3];
        vert = (SVECTOR *)entry[4];
        weights = entry + 5;
        while (--cnt != -1) {
            k = *weights++;
            matrix = &bone[k >> 16].world;
            k &= 0xFFFF;
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            do {
            packed = *nrm;
            v.vx = (s8)packed.r << 5;
            v.vy = (s8)packed.g << 5;
            v.vz = (s8)packed.b << 5;
            gte_ldv0(&v);
            gte_rtv0();
            gte_stlv_sv(&v);
            nrm++;
            packed.r = (u16)v.vx >> 5;
            packed.g = (u16)v.vy >> 5;
            packed.b = (u16)v.vz >> 5;
            *outNormals++ = packed;
            gte_ldv0(vert);
            gte_rt();
            vert++;
            gte_stlv_sv(out);
            swirlVertex(out, out, gTargetTime);
            out++;
            } while (--k != 0);
        }
        cnt = *weights++;
        vert = (SVECTOR *)*weights++;
        while (--cnt != -1) {
            pairs = *weights++;
            words = *weights++;
            pairWord = *weights++;
            weight1 = words >> 16;
            words &= 0xFFFF;
            weight0 = pairWord >> 16;
            pairWord &= 0xFFFF;
            matrix0 = bone[pairWord].world;
            matrix1 = bone[words].world;
            do {
            gte_SetRotMatrix(&matrix0);
            gte_SetTransMatrix(&matrix0);
            packed = *nrm;
            v.vx = (s8)packed.r << 5;
            v.vy = (s8)packed.g << 5;
            v.vz = (s8)packed.b << 5;
            gte_ldv0(&v);
            gte_rtv0();
            gte_stlv_sv(&v);
            nrm += 2;
            packed.r = (u16)v.vx >> 5;
            packed.g = (u16)v.vy >> 5;
            packed.b = (u16)v.vz >> 5;
            *outNormals++ = packed;
            gte_ldv0(vert);
            gte_rt();
            vert++;
            gte_stlv_sv(&place0);
            gte_SetRotMatrix(&matrix1);
            gte_SetTransMatrix(&matrix1);
            gte_ldv0(vert);
            gte_rt();
            vert++;
            gte_stlv_sv(&place1);
            LoadAverageShort12(&place0, &place1, weight0, weight1, out);
            swirlVertex(out, out, gTargetTime);
            out++;
            } while (--pairs != 0);
        }
    }
}

/* Draw an actor with the vertices moved by this effect's own actorSkinWeighted. */
void actorDrawSkinned(Actor *actor, u32 *ot) {
    SVECTOR *verts;
    s32 normals;

    verts = gVertBuffer;
    normals = (s32)gDepthBuffer;
    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    actorSkinWeighted(actor, verts, (CVECTOR *)normals);
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    if (gFogOn == 0) {
        actorDrawMeshes(actor, ot);
        return;
    }
    fighterDrawParts((s32)actor, (s32)ot);
}

/* Draw a model whose vertices swirl into the middle. */
void modelDrawSwirling(Model *model, u32 *ot) {
    SVECTOR *old = model->verts;
    SVECTOR *buf = memAlloc(0x3E80, 1, 6);
    SVECTOR pad;
    MATRIX ownMatrix, inverse;
    MATRIX matrix = gIdentity;
    SVECTOR v, pad2;
    SVECTOR *src, *dst;
    s32 n;

    ReadRotMatrix(&ownMatrix);
    matrixInverse(gCameraMatrix, &inverse);
    inverse.t[0] = 0;
    inverse.t[1] = 0;
    inverse.t[2] = 0;
    matrix.t[0] = -gCameraMatrix->t[0];
    matrix.t[1] = -gCameraMatrix->t[1];
    matrix.t[2] = -gCameraMatrix->t[2];
    CompMatrix(&inverse, &matrix, &inverse);
    CompMatrix(&inverse, &ownMatrix, &ownMatrix);
    SetRotMatrix(&ownMatrix);
    SetTransMatrix(&ownMatrix);
    dst = buf;
    src = old;
    for (n = model->nverts; n != 0; n--) {
        gte_ldv0(src);
        gte_rt();
        gte_stlv_sv(&v);
        swirlGroundVertex(dst, &v, gGroundTime);
        src++;
        dst++;
    }
    model->verts = buf;
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    if (gFogOn == 0) {
        modelDrawNormal((Model *)model, ot);
    } else {
        modelDrawFog(model, (s32)ot);
    }
    model->verts = old;
    memFree(buf);
}

/* Draw the ground while it swirls, with or without fog. */
void swirlGroundDraw(SwirlGround *ground, s32 ot) {
    SVECTOR z;
    CVECTOR color;

    memset(&z, 0, 8);
    gSwirlBlend = 0;
    gSwirlTranslucent = ground->flags & 2;
    color.r = ground->b;
    color.g = ground->g;
    color.b = ground->r;
    gSwirlDepth = 0x64;
    gSwirlColor = *(s32 *)&color;
    if (gFogOn == 0) {
        swirlGroundDrawFT3(ground->verts, ground->nprims4, ground->prims4, (s32 *)ot);
        swirlGroundDrawCells(ground->cells, (s32 *)ot, &z);
        swirlGroundDrawGT3(ground->verts, ground->nprims20, ground->prims20, (s32 *)ot);
    } else {
        swirlGroundDrawFogFT3(ground->verts, ground->nprims4, ground->prims4, (s32 *)ot);
        swirlGroundDrawFogCells(ground->cells, (s32 *)ot, &z);
        swirlGroundDrawFogGT3(ground->verts, ground->nprims20, ground->prims20, (s32 *)ot);
    }
}

#define gte_stflg(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_stopz(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsxy3_g3(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")

#define gte_avsz3() __asm__ volatile ("nop; nop; avsz3")

#define gte_stotz(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")

/* Draw the plain textured triangles of the ground. */
void swirlGroundDrawFT3(SVECTOR *verts, u16 cnt, FaceFT3 *face, s32 *ot) {
    CVECTOR mixed;
    SVECTOR v0, v1, v2;
    s32 pad[12];
    s32 flg, otz;
    PolyFT3 *poly = (PolyFT3 *)gPacket;
    s16 ofs = (u16)gSwirlDepth;
    u16 semi = (u16)gSwirlTranslucent;
    u16 abr = (u16)gSwirlBlend;
    u32 col = gSwirlColor;
    s32 n = cnt;

    for (; n != 0; n--, face++) {
        v0 = verts[face->i1];
        v1 = verts[face->i2];
        v2 = verts[face->i0];
        swirlGroundVertex(&v0, &v0, gGroundTime);
        swirlGroundVertex(&v1, &v1, gGroundTime);
        swirlGroundVertex(&v2, &v2, gGroundTime);
        gte_ldv3(&v0, &v1, &v2);
        gte_rtpt();
        gte_stflg(&flg);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_g3(poly);
        gte_avsz3();
        ((P_TAG *)poly)->len = 7;
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) continue;
        *(s32 *)&poly->uv0 = face->uv0;
        *(s32 *)&poly->uv1 = face->uv1;
        poly->uv2 = face->uv2;
        mixed.r = (((col >> 16) & 0xFF) * face->c.r) >> 7;
        mixed.g = (((col >> 8) & 0xFF) * face->c.g) >> 7;
        mixed.b = ((col & 0xFF) * face->c.b) >> 7;
        poly->c0 = mixed;
        ((P_TAG *)poly)->len = 7;
        poly->c0.cd = 0x24;
        if (semi) {
            SetSemiTrans(poly, 1);
        }
        poly->tpage &= 0xFF9F; poly->tpage |= abr;
        poly->tag = ((ot + otz)[ofs] & 0xFFFFFF) | 0x7000000;
        (ot + otz)[ofs] = (u32)poly & 0xFFFFFF;
        poly++;
    }
    gPacket = (u8 *)poly;
}

#define gte_stdp(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")

/* Draw the shaded textured triangles of the ground with fog. */
void swirlGroundDrawFogGT3(SVECTOR *verts, u16 cnt, FaceGT3 *face, s32 *ot) {
    CVECTOR c0, c1, c2;
    SVECTOR v0, v1, v2;
    s32 pad[12];
    s32 flg, otz, depthPart;
    PolyGT3 *poly = (PolyGT3 *)gPacket;
    s16 ofs = (u16)gSwirlDepth;
    u16 semi = (u16)gSwirlTranslucent;
    u16 abr = (u16)gSwirlBlend;
    u32 col = gSwirlColor;
    s32 n = cnt;

    for (; n != 0; n--, face++) {
        v0 = verts[face->i1];
        v1 = verts[face->i2];
        v2 = verts[face->i0];
        swirlGroundVertex(&v0, &v0, gGroundTime);
        swirlGroundVertex(&v1, &v1, gGroundTime);
        swirlGroundVertex(&v2, &v2, gGroundTime);
        gte_ldv3(&v0, &v1, &v2);
        gte_rtpt();
        gte_stflg(&flg);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_gt3(poly);
        gte_avsz3();
        poly->len = 7;
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) continue;
        *(s32 *)&poly->uv0 = face->uv0;
        *(s32 *)&poly->uv1 = face->uv1;
        *(u16 *)&poly->uv2 = face->uv2;
        c0.r = (((col >> 16) & 0xFF) * face->c0.r) >> 7;
        c0.g = (((col >> 8) & 0xFF) * face->c0.g) >> 7;
        c0.b = ((col & 0xFF) * face->c0.b) >> 7;
        c1.r = (((col >> 16) & 0xFF) * face->c1.r) >> 7;
        c1.g = (((col >> 8) & 0xFF) * face->c1.g) >> 7;
        c1.b = ((col & 0xFF) * face->c1.b) >> 7;
        c2.r = (((col >> 16) & 0xFF) * face->c2.r) >> 7;
        c2.g = (((col >> 8) & 0xFF) * face->c2.g) >> 7;
        c2.b = ((col & 0xFF) * face->c2.b) >> 7;
        gte_stdp(&depthPart);
        DpqColor(&c0, depthPart, &poly->c0);
        DpqColor(&c1, depthPart, &poly->c1);
        DpqColor(&c2, depthPart, &poly->c2);
        poly->len = 9;
        poly->c0.cd = 0x34;
        AddPrim(ot + otz + ofs, poly);
        if (semi) {
            SetSemiTrans(poly, 1);
        }
        poly->tpage &= 0xFF9F; poly->tpage |= abr;
        poly++;
    }
    gPacket = (u8 *)poly;
}

/* Draw the plain textured triangles of the ground with fog. */
void swirlGroundDrawFogFT3(SVECTOR *verts, u16 cnt, FaceFT3 *face, s32 *ot) {
    CVECTOR mixed;
    SVECTOR v0, v1, v2;
    s32 pad[12];

    s32 flg, otz, depthPart;
    PolyGT3 *poly = (PolyGT3 *)gPacket;
    s16 ofs = (u16)gSwirlDepth;
    u16 semi = (u16)gSwirlTranslucent;
    u16 abr = (u16)gSwirlBlend;
    u32 col = gSwirlColor;
    s32 n = cnt;
    s32 y;

    for (; n != 0; n--, face++) {
        v0 = verts[face->i1];
        v1 = verts[face->i2];
        v2 = verts[face->i0];
        swirlGroundVertex(&v0, &v0, gGroundTime);
        swirlGroundVertex(&v1, &v1, gGroundTime);
        swirlGroundVertex(&v2, &v2, gGroundTime);
        gte_ldv3(&v0, &v1, &v2);
        gte_rtpt();
        gte_stflg(&flg);
        __asm__ ("" : : "g"(y)); /* FAKE: unused stack slot */
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_gt3(poly);
        gte_avsz3();
        poly->len = 7;
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) continue;
        mixed.r = (((col >> 16) & 0xFF) * face->c.r) >> 7;
        mixed.g = (((col >> 8) & 0xFF) * face->c.g) >> 7;
        mixed.b = ((col & 0xFF) * face->c.b) >> 7;
        gte_stdp(&depthPart);
        DpqColor(&mixed, depthPart, &poly->c0);
        DpqColor(&mixed, depthPart, &poly->c1);
        DpqColor(&mixed, depthPart, &poly->c2);
        *(s32 *)&poly->uv0 = face->uv0;
        *(s32 *)&poly->uv1 = face->uv1;
        *(u16 *)&poly->uv2 = face->uv2;
        poly->len = 9;
        poly->c0.cd = 0x34;
        AddPrim(ot + otz + ofs, poly);
        if (semi) {
            SetSemiTrans(poly, 1);
        }
        poly->tpage &= 0xFF9F; poly->tpage |= abr;
        poly++;
    }
    gPacket = (u8 *)poly;
}

/* Draw the shaded textured triangles of the ground. */
void swirlGroundDrawGT3(SVECTOR *verts, u16 cnt, FaceGT3 *face, s32 *ot) {
    CVECTOR c0, c1, c2;
    SVECTOR v0, v1, v2;
    s32 pad[12];
    s32 flg, otz;
    PolyGT3 *poly = (PolyGT3 *)gPacket;
    s16 ofs = (u16)gSwirlDepth;
    u16 semi = (u16)gSwirlTranslucent;
    u16 abr = (u16)gSwirlBlend;
    u32 col = gSwirlColor;
    s32 n = cnt;

    for (; n != 0; n--, face++) {
        v0 = verts[face->i1];
        v1 = verts[face->i2];
        v2 = verts[face->i0];
        swirlGroundVertex(&v0, &v0, gGroundTime);
        swirlGroundVertex(&v1, &v1, gGroundTime);
        swirlGroundVertex(&v2, &v2, gGroundTime);
        gte_ldv3(&v0, &v1, &v2);
        gte_rtpt();
        gte_stflg(&flg);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_gt3(poly);
        gte_avsz3();
        poly->len = 7;
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) continue;
        *(s32 *)&poly->uv0 = face->uv0;
        *(s32 *)&poly->uv1 = face->uv1;
        *(u16 *)&poly->uv2 = face->uv2;
        c0.r = (((col >> 16) & 0xFF) * face->c0.r) >> 7;
        c0.g = (((col >> 8) & 0xFF) * face->c0.g) >> 7;
        c0.b = ((col & 0xFF) * face->c0.b) >> 7;
        c1.r = (((col >> 16) & 0xFF) * face->c1.r) >> 7;
        c1.g = (((col >> 8) & 0xFF) * face->c1.g) >> 7;
        c1.b = ((col & 0xFF) * face->c1.b) >> 7;
        c2.r = (((col >> 16) & 0xFF) * face->c2.r) >> 7;
        c2.g = (((col >> 8) & 0xFF) * face->c2.g) >> 7;
        c2.b = ((col & 0xFF) * face->c2.b) >> 7;
        poly->c0 = c0;
        poly->c1 = c1;
        poly->c2 = c2;
        poly->len = 9;
        poly->c0.cd = 0x34;
        AddPrim(ot + otz + ofs, poly);
        if (semi) {
            SetSemiTrans(poly, 1);
        }
        poly->tpage &= 0xFF9F; poly->tpage |= abr;
        poly++;
    }
    gPacket = (u8 *)poly;
}

#define gte_stsxy3(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")

/* Draw the cells of the ground, without those in the rectangle r. */
void swirlGroundDrawCells(Cell *cells, s32 *ot, SVECTOR *r) {
    SVECTOR v0, v1, v2, v3;
    CVECTOR c0, c1, c2, c3;
    s32 flg, otz;
    s32 x, y;
    s32 i = 0;
    s16 ofs = (u16)gSwirlDepth;
    u16 semi = (u16)gSwirlTranslucent;
    u16 abr = (u16)gSwirlBlend;
    u32 col = gSwirlColor;
    PolyGT4 *poly = (PolyGT4 *)gPacket;
    Cell *cell;

    for (y = 0x1400; y > -0x1400; y -= 0x400) {
        for (x = -0x1400; x < 0x1400; x += 0x400, i++) {
            if (x >= r->vx && x < r->vz && y <= r->vy && y > r->pad) {
                continue;
            }
            v0.vx = x;
            v0.vz = y;
            v1.vx = x + 0x400;
            v1.vz = y;
            v2.vx = x;
            v2.vz = y - 0x400;
            v3.vx = x + 0x400;
            v3.vz = y - 0x400;
            v0.vy = 0;
            v1.vy = 0;
            v2.vy = 0;
            v3.vy = 0;
            swirlGroundVertex(&v0, &v0, gGroundTime);
            swirlGroundVertex(&v1, &v1, gGroundTime);
            swirlGroundVertex(&v2, &v2, gGroundTime);
            swirlGroundVertex(&v3, &v3, gGroundTime);
            gte_ldv3(&v0, &v1, &v2);
            gte_rtpt();
            gte_stflg(&flg);
            if (flg < 0) {
                continue;
            }
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            gte_ldv0(&v3);
            gte_rtps();
            gte_stsxy(&poly->x3);
            if (poly->x0 < 0 && poly->x1 < 0 && poly->x2 < 0 && poly->x3 < 0) {
                continue;
            }
            if (poly->y0 < 0 && poly->y1 < 0 && poly->y2 < 0 && poly->y3 < 0) {
                continue;
            }
            gte_avsz3();
            gte_stotz(&otz);
            otz >>= gDepthShift;
            if (otz >> (0xE - gDepthShift)) {
                continue;
            }
            cell = &cells[i];
            *(s32 *)&poly->uv0 = *(s32 *)&cell->uv0;
            *(s32 *)&poly->uv1 = *(s32 *)&cell->uv1;
            poly->uv2 = cell->uv2;
            poly->uv3 = cell->uv3;
            c0.r = (((col >> 16) & 0xFF) * cell->c0.r) >> 7;
            c0.g = (((col >> 8) & 0xFF) * cell->c0.g) >> 7;
            c0.b = ((col & 0xFF) * cell->c0.b) >> 7;
            c1.r = (((col >> 16) & 0xFF) * cell->c1.r) >> 7;
            c1.g = (((col >> 8) & 0xFF) * cell->c1.g) >> 7;
            c1.b = ((col & 0xFF) * cell->c1.b) >> 7;
            c2.r = (((col >> 16) & 0xFF) * cell->c2.r) >> 7;
            c2.g = (((col >> 8) & 0xFF) * cell->c2.g) >> 7;
            c2.b = ((col & 0xFF) * cell->c2.b) >> 7;
            c3.r = (((col >> 16) & 0xFF) * cell->c3.r) >> 7;
            c3.g = (((col >> 8) & 0xFF) * cell->c3.g) >> 7;
            c3.b = ((col & 0xFF) * cell->c3.b) >> 7;
            poly->c0 = c0;
            poly->c1 = c1;
            poly->c2 = c2;
            poly->c3 = c3;
            poly->len = 0xC;
            poly->c0.cd = 0x3C;
            AddPrim(ot + otz + ofs, poly);
            if (semi) {
                SetSemiTrans(poly, 1);
            }
            poly->tpage &= 0xFF9F; poly->tpage |= abr;
            poly++;
        }
    }
    {
        u8 **packet = &gPacket;
        __asm__(""); /* FAKE: keeps the address load apart from the store */
        *packet = (u8 *)poly;
    }
}

/* Draw the cells of the ground with fog, without those in the rectangle r. */
void swirlGroundDrawFogCells(Cell *cells, s32 *ot, SVECTOR *r) {
    SVECTOR v0, v1, v2, v3;
    CVECTOR c0, c1, c2, c3;
    s32 flg, dp0, dp1, dp2, otz, dp3;
    s32 x, y;
    s32 i = 0;
    s16 ofs = (u16)gSwirlDepth;
    u16 semi = (u16)gSwirlTranslucent;
    u16 abr = (u16)gSwirlBlend;
    u32 col = gSwirlColor;
    PolyGT4 *poly = (PolyGT4 *)gPacket;
    Cell *cell;
    v0.vy = 0;
    v1.vy = 0;
    v2.vy = 0;
    v3.vy = 0;

    for (y = 0x1400; y > -0x1400; y -= 0x400) {
        for (x = -0x1400; x < 0x1400; x += 0x400, i++) {
            if (x >= r->vx && x < r->vz && y <= r->vy && y > r->pad) {
                continue;
            }
            v0.vx = x;
            v0.vz = y;
            v1.vx = x + 0x400;
            v1.vz = y;
            v2.vx = x;
            v2.vz = y - 0x400;
            v3.vx = x + 0x400;
            v3.vz = y - 0x400;
            v0.vy = 0;
            v1.vy = 0;
            v2.vy = 0;
            v3.vy = 0;
            swirlGroundVertex(&v0, &v0, gGroundTime);
            swirlGroundVertex(&v1, &v1, gGroundTime);
            swirlGroundVertex(&v2, &v2, gGroundTime);
            swirlGroundVertex(&v3, &v3, gGroundTime);
            gte_ldv0(&v0);
            gte_rtps();
            gte_stflg(&flg);
            if (flg & 0x80000000) {
                continue;
            }
            gte_stdp(&dp0);
            gte_ldv0(&v1);
            gte_rtps();
            gte_stflg(&flg);
            if (flg & 0x80000000) {
                continue;
            }
            gte_stdp(&dp1);
            gte_ldv0(&v2);
            gte_rtps();
            gte_stflg(&flg);
            if (flg & 0x80000000) {
                continue;
            }
            gte_stdp(&dp2);
            gte_nclip();
            gte_stopz(&otz);
            if (otz <= 0) {
                continue;
            }
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            gte_ldv0(&v3);
            gte_rtps();
            gte_stdp(&dp3);
            gte_stsxy(&poly->x3);
            if (poly->x0 < 0 && poly->x1 < 0 && poly->x2 < 0 && poly->x3 < 0) {
                continue;
            }
            if (poly->y0 < 0 && poly->y1 < 0 && poly->y2 < 0 && poly->y3 < 0) {
                continue;
            }
            gte_avsz3();
            gte_stotz(&otz);
            otz >>= gDepthShift;
            if (otz >> (0xE - gDepthShift)) {
                continue;
            }
            cell = &cells[i];
            c0.r = (((col >> 16) & 0xFF) * cell->c0.r) >> 7;
            c0.g = (((col >> 8) & 0xFF) * cell->c0.g) >> 7;
            c0.b = ((col & 0xFF) * cell->c0.b) >> 7;
            c1.r = (((col >> 16) & 0xFF) * cell->c1.r) >> 7;
            c1.g = (((col >> 8) & 0xFF) * cell->c1.g) >> 7;
            c1.b = ((col & 0xFF) * cell->c1.b) >> 7;
            c2.r = (((col >> 16) & 0xFF) * cell->c2.r) >> 7;
            c2.g = (((col >> 8) & 0xFF) * cell->c2.g) >> 7;
            c2.b = ((col & 0xFF) * cell->c2.b) >> 7;
            c3.r = (((col >> 16) & 0xFF) * cell->c3.r) >> 7;
            c3.g = (((col >> 8) & 0xFF) * cell->c3.g) >> 7;
            c3.b = ((col & 0xFF) * cell->c3.b) >> 7;
            DpqColor(&c0, dp0, &poly->c0);
            DpqColor(&c1, dp1, &poly->c1);
            DpqColor(&c2, dp2, &poly->c2);
            DpqColor(&c3, dp3, &poly->c3);
            *(s32 *)&poly->uv0 = *(s32 *)&cell->uv0;
            *(s32 *)&poly->uv1 = *(s32 *)&cell->uv1;
            poly->uv2 = cell->uv2;
            poly->uv3 = cell->uv3;
            poly->tpage = cell->tpage;
            poly->clut = cell->clut;
            poly->len = 0xC;
            poly->c0.cd = 0x3C;
            AddPrim(ot + otz + ofs, poly);
            if (semi) {
                SetSemiTrans(poly, 1);
            }
            poly->tpage &= 0xFF9F; poly->tpage |= abr;
            poly++;
        }
    }
    {
        u8 **packet = &gPacket;
        __asm__(""); /* FAKE: keeps the address load apart from the store */
        *packet = (u8 *)poly;
    }
}
