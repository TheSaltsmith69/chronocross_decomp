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
} Fc;
typedef struct {
    u16 uv0, clut, uv1, tpage, uv2, uv3;
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR c3;
} Fc3;
typedef struct {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    s32 uv0, uv1;
    u16 uv2, i0, i1, i2;
} Fc2;
typedef struct {
    SVECTOR *verts;
    Fc *prims4;
    Fc3 *cells;           /* 0x08 */
    s32 nverts;           /* 0x0C */
    u16 nprims4, flags;     /* 0x10 */
    u8 r, g, b, cd;  /* 0x14 */
    u8 pad18[0x4];
    s16 depth;            /* 0x1C */
    u16 nprims20;         /* 0x1E */
    Fc2 *prims20;         /* 0x20 */
} Dw;
typedef struct {
    Actor *actor;
    u8 pad4[0x10];
    u32 common : 8;
    u32 hidden : 1;
} S65B8;
typedef struct {
    u32 tag;
    CVECTOR c0;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad;
} Pk;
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
} Pk2;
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
} Pk3;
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
} Pk4;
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
} Pk5;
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
} Pk6;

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
extern Dw *gGround;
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
void particleDrawSwirling(u8 *particle);
void programStart(void);
void programEnd(void);
void swirlVertex(SVECTOR *o, SVECTOR *v, s32 t);
void swirlGroundVertex(SVECTOR *o, SVECTOR *v, s32 t);
void actorSkinWeighted(Actor *actor, SVECTOR *out, CVECTOR *no);
void actorDrawSkinned(Actor *actor, u32 *ot);
void modelDrawSwirling(Model *model, u32 *a);
void swirlGroundDraw(Dw *p, s32 ot);
void swirlGroundDrawFT3(SVECTOR *vt, u16 cnt, Fc *f, s32 *ot);
void swirlGroundDrawFogGT3(SVECTOR *vt, u16 cnt, Fc2 *f, s32 *ot);
void swirlGroundDrawFogFT3(SVECTOR *vt, u16 cnt, Fc *f, s32 *ot);
void swirlGroundDrawGT3(SVECTOR *vt, u16 cnt, Fc2 *f, s32 *ot);
void swirlGroundDrawCells(Fc3 *fc, s32 *ot, SVECTOR *r);
void swirlGroundDrawFogCells(Fc3 *fc, s32 *ot, SVECTOR *r);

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
    Particle *o, *q;

    gTargetSwirls = 0;
    gGroundSwirls = 0;
    gTargetTime = 0;
    gGroundTime = 0;
    while ((res = resourceFindNext(res, 0xA, 0x7261656E)) != 0) {
        o = genNextParticle(0, res);
        if (o != 0 && (o->res->flags & 0x3F) == 0xE) {
            taskSetDraw(o, particleDrawModel);
        }
    }
    while ((res = resourceFindNext(res, 0xA, 0x726166)) != 0) {
        q = 0;
        while ((q = genNextParticle(q, res)) != 0) {
            if ((q->res->flags & 0x3F) == 0xE) {
                taskSetDraw(q, particleDrawModel);
            }
        }
    }
}

/* Sync the object's sprite with it: angle, semi-transparency mode (low 3 bits of the flags at
 * +0x88, 0 = opaque) and position, then submit it. Skipped while particleSetGte is busy. */
void particleDrawSwirling(u8 *particle) {
    u8 *obj;
    u8 hidden;
    Model *model;

    hidden = particleSetGte((Particle *)particle);
    obj = particle;
    model = resourceData((Resource *)*(s32 *)(obj + 0x1C));
    if (hidden == 0) {
        *(u16 *)((u8 *)model + 0x26) = *(u16 *)(obj + 0x7E);
        if (*(s32 *)(obj + 0x88) & 7) {
            *(u16 *)((u8 *)model + 0x1A) |= 2;
            *(u16 *)((u8 *)model + 0x20) |= 0x62;
            *(u16 *)((u8 *)model + 0x20) |= ((*(obj + 0x88) & 7) - 1) << 5;
        } else {
            *(u16 *)((u8 *)model + 0x1A) &= ~2;
            *(u16 *)((u8 *)model + 0x20) &= ~2;
        }
        *(s32 *)((u8 *)model + 0x1C) = *(s32 *)(obj + 0x74);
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
    s32 o;
    s32 dt;

    gEffectTime += dt = gFrames;
    if (gTargetSwirls != 0) {
        gTargetTime += dt;
    }
    if (gGroundSwirls != 0) {
        gGroundTime += dt;
    }
    gDbgTime += dt;
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    swirlGroundDraw(gGround, (s32)gOt + 0x640);
    gWho = lookupTarget(0);
    if (gWho->model & 0x8000) {
        i = 0;
        for (;;) {
            o = (s32)lookupTarget(i);
            gWho = (BattleChar *)o;
            if (o == 0) {
                break;
            }
        o = *(s32 *)o;
        actorClearFlags((Actor *)o, ACTOR_HIDDEN);
            i++;
        gActorCamera = gCameraMatrix;
        actorSetMotionSpeed((Actor *)o, (gFrames << 22) >> 16);
        actorUpdateMotion((Actor *)o);
        gParentMatrix = 0;
        actorDrawSkinned((Actor *)o, gOt);
        actorSetFlags((Actor *)o, ACTOR_HIDDEN);
        }
    } else {
        i = 0;
        for (;;) {
            o = (s32)lookupChar(i);
            gWho = (BattleChar *)o;
            if (o == 0) {
                break;
            }
            if (!(((BattleChar *)o)->model & 0x8000) && !((((BattleChar *)o)->flags >> 8) & 1)) {
        o = *(s32 *)o;
        actorClearFlags((Actor *)o, ACTOR_HIDDEN);
        gActorCamera = gCameraMatrix;
        actorSetMotionSpeed((Actor *)o, (gFrames << 22) >> 16);
        actorUpdateMotion((Actor *)o);
        gParentMatrix = 0;
        actorDrawSkinned((Actor *)o, gOt);
        actorSetFlags((Actor *)o, ACTOR_HIDDEN);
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
    S65B8 *p;
    gGround->flags = 0;
    while ((p = (S65B8 *)(gWho = lookupChar(i))) != 0) {
        if (p->hidden == 0) {
            actorClearFlags(p->actor, ACTOR_HIDDEN);
        }
        i++;
    }
    toolsRemoveCommands(gEffectCommands);
}

/* Move a vertex of a target on its way into the middle: after a wait that grows with the distance it goes in and up to
 * 200 above the ground, turning around the middle. */
void swirlVertex(SVECTOR *o, SVECTOR *v, s32 t) {
    SVECTOR d;
    VECTOR e;
    s32 k, n;

    n = SquareRoot0(v->vx * v->vx + v->vy * v->vy + v->vz * v->vz);
    d.vx = -v->vx;
    d.vy = -0xC8 - v->vy;
    d.vz = -v->vz;
    k = t - (n >> gTargetWait);
    if (k < 0) {
        k = 0;
    }
    if (k <= gTargetFrames) {
        e.vx = v->vx + d.vx / gTargetFrames * k;
        e.vy = v->vy + d.vy / gTargetFrames * k;
        e.vz = v->vz + d.vz / gTargetFrames * k;
        o->vx = (e.vz * rsin(k << gTargetRoll) >> 12) + (e.vx * rcos(k << gTargetRoll) >> 12);
        o->vy = e.vy;
        o->vz = (e.vz * rcos(k << gTargetRoll) >> 12) - (e.vx * rsin(k << gTargetRoll) >> 12);
    } else {
        o->vx = 0;
        o->vy = -0xC8;
        o->vz = 0;
    }
}

/* Move a vertex of the ground on its way into the middle: after a wait that grows with the distance it goes in and up
 * to 200 above the ground, turning around the middle. */
void swirlGroundVertex(SVECTOR *o, SVECTOR *v, s32 t) {
    SVECTOR d;
    VECTOR e;
    s32 k, n;

    n = SquareRoot0(v->vx * v->vx + v->vy * v->vy + v->vz * v->vz);
    d.vx = -v->vx;
    d.vy = -0xC8 - v->vy;
    d.vz = -v->vz;
    k = t - (n >> gGroundWait);
    if (k < 0) {
        k = 0;
    }
    if (k <= gGroundFrames) {
        e.vx = v->vx + d.vx / gGroundFrames * k;
        e.vy = v->vy + d.vy / gGroundFrames * k;
        e.vz = v->vz + d.vz / gGroundFrames * k;
        o->vx = (e.vz * rsin(k << gGroundRoll) >> 12) + (e.vx * rcos(k << gGroundRoll) >> 12);
        o->vy = e.vy;
        o->vz = (e.vz * rcos(k << gGroundRoll) >> 12) - (e.vx * rsin(k << gGroundRoll) >> 12);
    } else {
        o->vx = 0;
        o->vy = -0xC8;
        o->vz = 0;
    }
}

#define gte_rtv0() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 3, 0")

#define gte_stlv_sv(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")

#define gte_rt() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")

#define gte_SetRotMatrix(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")

#define gte_SetTransMatrix(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")

/* Skin a model's vertices and normals like the program does; swirlVertex then moves every vertex. */
void actorSkinWeighted(Actor *actor, SVECTOR *out, CVECTOR *no) {
    SVECTOR pad;
    CVECTOR c;
    SVECTOR v, a, b;
    s32 pad2[4];
    MATRIX m0, m1;
    s32 *q = actor->model->meshes;
    s32 n = *q++;
    Bone *bn = actor->bones;
    s32 *s, *e;
    CVECTOR *nrm;
    SVECTOR *vt;
    s32 cnt, k, k2, w, w2, h1, h2;
    MATRIX *m;

    while (--n != -1) {
        e = (s32 *)*q++;
        nrm = (CVECTOR *)e[2];
        cnt = e[3];
        vt = (SVECTOR *)e[4];
        s = e + 5;
        while (--cnt != -1) {
            k = *s++;
            m = &bn[k >> 16].world;
            k &= 0xFFFF;
            SetRotMatrix(m);
            SetTransMatrix(m);
            do {
            c = *nrm;
            v.vx = (s8)c.r << 5;
            v.vy = (s8)c.g << 5;
            v.vz = (s8)c.b << 5;
            gte_ldv0(&v);
            gte_rtv0();
            gte_stlv_sv(&v);
            nrm++;
            c.r = (u16)v.vx >> 5;
            c.g = (u16)v.vy >> 5;
            c.b = (u16)v.vz >> 5;
            *no++ = c;
            gte_ldv0(vt);
            gte_rt();
            vt++;
            gte_stlv_sv(out);
            swirlVertex(out, out, gTargetTime);
            out++;
            } while (--k != 0);
        }
        cnt = *s++;
        vt = (SVECTOR *)*s++;
        while (--cnt != -1) {
            k2 = *s++;
            w = *s++;
            w2 = *s++;
            h1 = w >> 16;
            w &= 0xFFFF;
            h2 = w2 >> 16;
            w2 &= 0xFFFF;
            m0 = bn[w2].world;
            m1 = bn[w].world;
            do {
            gte_SetRotMatrix(&m0);
            gte_SetTransMatrix(&m0);
            c = *nrm;
            v.vx = (s8)c.r << 5;
            v.vy = (s8)c.g << 5;
            v.vz = (s8)c.b << 5;
            gte_ldv0(&v);
            gte_rtv0();
            gte_stlv_sv(&v);
            nrm += 2;
            c.r = (u16)v.vx >> 5;
            c.g = (u16)v.vy >> 5;
            c.b = (u16)v.vz >> 5;
            *no++ = c;
            gte_ldv0(vt);
            gte_rt();
            vt++;
            gte_stlv_sv(&a);
            gte_SetRotMatrix(&m1);
            gte_SetTransMatrix(&m1);
            gte_ldv0(vt);
            gte_rt();
            vt++;
            gte_stlv_sv(&b);
            LoadAverageShort12(&a, &b, h2, h1, out);
            swirlVertex(out, out, gTargetTime);
            out++;
            } while (--k2 != 0);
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
void modelDrawSwirling(Model *model, u32 *a) {
    SVECTOR *old = model->verts;
    SVECTOR *buf = memAlloc(0x3E80, 1, 6);
    SVECTOR pad;
    MATRIX m0, m1;
    MATRIX m2 = gIdentity;
    SVECTOR v, pad2;
    SVECTOR *s, *d;
    s32 n;

    ReadRotMatrix(&m0);
    matrixInverse(gCameraMatrix, &m1);
    m1.t[0] = 0;
    m1.t[1] = 0;
    m1.t[2] = 0;
    m2.t[0] = -gCameraMatrix->t[0];
    m2.t[1] = -gCameraMatrix->t[1];
    m2.t[2] = -gCameraMatrix->t[2];
    CompMatrix(&m1, &m2, &m1);
    CompMatrix(&m1, &m0, &m0);
    SetRotMatrix(&m0);
    SetTransMatrix(&m0);
    d = buf;
    s = old;
    for (n = model->nverts; n != 0; n--) {
        gte_ldv0(s);
        gte_rt();
        gte_stlv_sv(&v);
        swirlGroundVertex(d, &v, gGroundTime);
        s++;
        d++;
    }
    model->verts = buf;
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    if (gFogOn == 0) {
        modelDrawNormal((Model *)model, a);
    } else {
        modelDrawFog(model, (s32)a);
    }
    model->verts = old;
    memFree(buf);
}

/* Draw the ground while it swirls, with or without fog. */
void swirlGroundDraw(Dw *p, s32 ot) {
    SVECTOR z;
    CVECTOR c;

    memset(&z, 0, 8);
    gSwirlBlend = 0;
    gSwirlTranslucent = p->flags & 2;
    c.r = p->b;
    c.g = p->g;
    c.b = p->r;
    gSwirlDepth = 0x64;
    gSwirlColor = *(s32 *)&c;
    if (gFogOn == 0) {
        swirlGroundDrawFT3(p->verts, p->nprims4, p->prims4, (s32 *)ot);
        swirlGroundDrawCells(p->cells, (s32 *)ot, &z);
        swirlGroundDrawGT3(p->verts, p->nprims20, p->prims20, (s32 *)ot);
    } else {
        swirlGroundDrawFogFT3(p->verts, p->nprims4, p->prims4, (s32 *)ot);
        swirlGroundDrawFogCells(p->cells, (s32 *)ot, &z);
        swirlGroundDrawFogGT3(p->verts, p->nprims20, p->prims20, (s32 *)ot);
    }
}

#define gte_stflg(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_stopz(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsxy3_g3(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")

#define gte_avsz3() __asm__ volatile ("nop; nop; avsz3")

#define gte_stotz(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")

/* Draw the plain textured triangles of the ground. */
void swirlGroundDrawFT3(SVECTOR *vt, u16 cnt, Fc *f, s32 *ot) {
    s32 *a;
    CVECTOR c;
    SVECTOR v0, v1, v2;
    s32 pad[12];
    s32 flg, otz, dp;
    Pk *p = (Pk *)gPacket;
    s16 ofs = (u16)gSwirlDepth;
    u16 semi = (u16)gSwirlTranslucent;
    u16 abr = (u16)gSwirlBlend;
    u32 col = gSwirlColor;
    s32 n = cnt;

    for (; n != 0; n--, f++) {
        v0 = vt[f->i1];
        v1 = vt[f->i2];
        v2 = vt[f->i0];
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
        gte_stsxy3_g3(p);
        gte_avsz3();
        ((u8 *)p)[3] = 7;
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) continue;
        *(s32 *)&p->uv0 = f->uv0;
        *(s32 *)&p->uv1 = f->uv1;
        p->uv2 = f->uv2;
        c.r = (((col >> 16) & 0xFF) * f->c.r) >> 7;
        c.g = (((col >> 8) & 0xFF) * f->c.g) >> 7;
        c.b = ((col & 0xFF) * f->c.b) >> 7;
        p->c0 = c;
        ((u8 *)p)[3] = 7;
        p->c0.cd = 0x24;
        if (semi) {
            SetSemiTrans(p, 1);
        }
        p->tpage &= 0xFF9F; p->tpage |= abr;
        p->tag = ((ot + otz)[ofs] & 0xFFFFFF) | 0x7000000;
        (ot + otz)[ofs] = (u32)p & 0xFFFFFF;
        p++;
    }
    gPacket = (u8 *)p;
}

#define gte_stdp(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")

/* Draw the shaded textured triangles of the ground with fog. */
void swirlGroundDrawFogGT3(SVECTOR *vt, u16 cnt, Fc2 *f, s32 *ot) {
    CVECTOR c0, c1, c2;
    SVECTOR v0, v1, v2;
    s32 pad[12];
    u32 t;
    s32 flg, otz, dp;
    Pk2 *p = (Pk2 *)gPacket;
    s16 ofs = (u16)gSwirlDepth;
    u16 semi = (u16)gSwirlTranslucent;
    u16 abr = (u16)gSwirlBlend;
    u32 col = gSwirlColor;
    s32 n = cnt;

    for (; n != 0; n--, f++) {
        v0 = vt[f->i1];
        v1 = vt[f->i2];
        v2 = vt[f->i0];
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
        gte_stsxy3_gt3(p);
        gte_avsz3();
        p->len = 7;
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) continue;
        *(s32 *)&p->uv0 = f->uv0;
        *(s32 *)&p->uv1 = f->uv1;
        *(u16 *)&p->uv2 = f->uv2;
        c0.r = (((col >> 16) & 0xFF) * f->c0.r) >> 7;
        c0.g = (((col >> 8) & 0xFF) * f->c0.g) >> 7;
        c0.b = ((col & 0xFF) * f->c0.b) >> 7;
        c1.r = (((col >> 16) & 0xFF) * f->c1.r) >> 7;
        c1.g = (((col >> 8) & 0xFF) * f->c1.g) >> 7;
        c1.b = ((col & 0xFF) * f->c1.b) >> 7;
        c2.r = (((col >> 16) & 0xFF) * f->c2.r) >> 7;
        c2.g = (((col >> 8) & 0xFF) * f->c2.g) >> 7;
        c2.b = ((col & 0xFF) * f->c2.b) >> 7;
        gte_stdp(&dp);
        DpqColor(&c0, dp, &p->c0);
        DpqColor(&c1, dp, &p->c1);
        DpqColor(&c2, dp, &p->c2);
        p->len = 9;
        p->c0.cd = 0x34;
        AddPrim(ot + otz + ofs, p);
        if (semi) {
            SetSemiTrans(p, 1);
        }
        p->tpage &= 0xFF9F; p->tpage |= abr;
        p++;
    }
    gPacket = (u8 *)p;
}

/* Draw the plain textured triangles of the ground with fog. */
void swirlGroundDrawFogFT3(SVECTOR *vt, u16 cnt, Fc *f, s32 *ot) {
    CVECTOR c;
    SVECTOR v0, v1, v2;
    s32 pad[12];

    s32 flg, otz, dp;
    Pk3 *p = (Pk3 *)gPacket;
    s16 ofs = (u16)gSwirlDepth;
    u16 semi = (u16)gSwirlTranslucent;
    u16 abr = (u16)gSwirlBlend;
    u32 col = gSwirlColor;
    s32 n = cnt;
    s32 y;

    for (; n != 0; n--, f++) {
        v0 = vt[f->i1];
        v1 = vt[f->i2];
        v2 = vt[f->i0];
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
        gte_stsxy3_gt3(p);
        gte_avsz3();
        p->len = 7;
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) continue;
        c.r = (((col >> 16) & 0xFF) * f->c.r) >> 7;
        c.g = (((col >> 8) & 0xFF) * f->c.g) >> 7;
        c.b = ((col & 0xFF) * f->c.b) >> 7;
        gte_stdp(&dp);
        DpqColor(&c, dp, &p->c0);
        DpqColor(&c, dp, &p->c1);
        DpqColor(&c, dp, &p->c2);
        *(s32 *)&p->uv0 = f->uv0;
        *(s32 *)&p->uv1 = f->uv1;
        *(u16 *)&p->uv2 = f->uv2;
        p->len = 9;
        p->c0.cd = 0x34;
        AddPrim(ot + otz + ofs, p);
        if (semi) {
            SetSemiTrans(p, 1);
        }
        p->tpage &= 0xFF9F; p->tpage |= abr;
        p++;
    }
    gPacket = (u8 *)p;
}

/* Draw the shaded textured triangles of the ground. */
void swirlGroundDrawGT3(SVECTOR *vt, u16 cnt, Fc2 *f, s32 *ot) {
    CVECTOR c0, c1, c2;
    SVECTOR v0, v1, v2;
    s32 pad[12];
    u32 t;
    s32 flg, otz, dp;
    Pk4 *p = (Pk4 *)gPacket;
    s16 ofs = (u16)gSwirlDepth;
    u16 semi = (u16)gSwirlTranslucent;
    u16 abr = (u16)gSwirlBlend;
    u32 col = gSwirlColor;
    s32 n = cnt;

    for (; n != 0; n--, f++) {
        v0 = vt[f->i1];
        v1 = vt[f->i2];
        v2 = vt[f->i0];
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
        gte_stsxy3_gt3(p);
        gte_avsz3();
        p->len = 7;
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) continue;
        *(s32 *)&p->uv0 = f->uv0;
        *(s32 *)&p->uv1 = f->uv1;
        *(u16 *)&p->uv2 = f->uv2;
        c0.r = (((col >> 16) & 0xFF) * f->c0.r) >> 7;
        c0.g = (((col >> 8) & 0xFF) * f->c0.g) >> 7;
        c0.b = ((col & 0xFF) * f->c0.b) >> 7;
        c1.r = (((col >> 16) & 0xFF) * f->c1.r) >> 7;
        c1.g = (((col >> 8) & 0xFF) * f->c1.g) >> 7;
        c1.b = ((col & 0xFF) * f->c1.b) >> 7;
        c2.r = (((col >> 16) & 0xFF) * f->c2.r) >> 7;
        c2.g = (((col >> 8) & 0xFF) * f->c2.g) >> 7;
        c2.b = ((col & 0xFF) * f->c2.b) >> 7;
        p->c0 = c0;
        p->c1 = c1;
        p->c2 = c2;
        p->len = 9;
        p->c0.cd = 0x34;
        AddPrim(ot + otz + ofs, p);
        if (semi) {
            SetSemiTrans(p, 1);
        }
        p->tpage &= 0xFF9F; p->tpage |= abr;
        p++;
    }
    gPacket = (u8 *)p;
}

#define gte_stsxy3(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")

/* Draw the cells of the ground, without those in the rectangle r. */
void swirlGroundDrawCells(Fc3 *fc, s32 *ot, SVECTOR *r) {
    SVECTOR v0, v1, v2, v3;
    CVECTOR c0, c1, c2, c3;
    s32 flg, otz;
    s32 x, y;
    s32 i = 0;
    s16 ofs = (u16)gSwirlDepth;
    u16 semi = (u16)gSwirlTranslucent;
    u16 abr = (u16)gSwirlBlend;
    u32 col = gSwirlColor;
    Pk5 *p = (Pk5 *)gPacket;
    Fc3 *f;

    y = 0x1400;
    while (y > -0x1400) {
    x = -0x1400;
    
    do {
        if (x >= r->vx && x < r->vz && y <= r->vy && y > r->pad) goto skip;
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
        if (flg < 0) goto skip;
        gte_stsxy3(&p->x0, &p->x1, &p->x2);
        gte_ldv0(&v3);
        gte_rtps();
        gte_stsxy(&p->x3);
        if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) goto skip;
        if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0) goto skip;
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) goto skip;
        f = &fc[i];
        *(s32 *)&p->uv0 = *(s32 *)&f->uv0;
        *(s32 *)&p->uv1 = *(s32 *)&f->uv1;
        p->uv2 = f->uv2;
        p->uv3 = f->uv3;
        c0.r = (((col >> 16) & 0xFF) * f->c0.r) >> 7;
        c0.g = (((col >> 8) & 0xFF) * f->c0.g) >> 7;
        c0.b = ((col & 0xFF) * f->c0.b) >> 7;
        c1.r = (((col >> 16) & 0xFF) * f->c1.r) >> 7;
        c1.g = (((col >> 8) & 0xFF) * f->c1.g) >> 7;
        c1.b = ((col & 0xFF) * f->c1.b) >> 7;
        c2.r = (((col >> 16) & 0xFF) * f->c2.r) >> 7;
        c2.g = (((col >> 8) & 0xFF) * f->c2.g) >> 7;
        c2.b = ((col & 0xFF) * f->c2.b) >> 7;
        c3.r = (((col >> 16) & 0xFF) * f->c3.r) >> 7;
        c3.g = (((col >> 8) & 0xFF) * f->c3.g) >> 7;
        c3.b = ((col & 0xFF) * f->c3.b) >> 7;
        p->c0 = c0;
        p->c1 = c1;
        p->c2 = c2;
        p->c3 = c3;
        p->len = 0xC;
        p->c0.cd = 0x3C;
        AddPrim(ot + otz + ofs, p);
        if (semi) {
            SetSemiTrans(p, 1);
        }
        p->tpage &= 0xFF9F; p->tpage |= abr;
        p++;
    skip:
    x += 0x400;
    i++;
    } while (x < 0x1400);
    y -= 0x400;
    }
    {
    u8 **pp = &gPacket;
    __asm__ (""); /* FAKE: keeps the address load apart from the store */
    *pp = (u8 *)p;
    }
}

/* Draw the cells of the ground with fog, without those in the rectangle r. */
void swirlGroundDrawFogCells(Fc3 *fc, s32 *ot, SVECTOR *r) {
    SVECTOR v0, v1, v2, v3;
    CVECTOR c0, c1, c2, c3;
    s32 flg, dp0, dp1, dp2, otz, dp3;
    s32 x, y;
    s32 i = 0;
    s16 ofs = (u16)gSwirlDepth;
    u16 semi = (u16)gSwirlTranslucent;
    u16 abr = (u16)gSwirlBlend;
    u32 col = gSwirlColor;
    Pk6 *p = (Pk6 *)gPacket;
    Fc3 *f;
    v0.vy = 0;
    v1.vy = 0;
    v2.vy = 0;
    v3.vy = 0;

    y = 0x1400;
    while (y > -0x1400) {
    x = -0x1400;
    
    do {
        if (x >= r->vx && x < r->vz && y <= r->vy && y > r->pad) goto skip;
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
        if (flg & 0x80000000) goto skip;
        gte_stdp(&dp0);
        gte_ldv0(&v1);
        gte_rtps();
        gte_stflg(&flg);
        if (flg & 0x80000000) goto skip;
        gte_stdp(&dp1);
        gte_ldv0(&v2);
        gte_rtps();
        gte_stflg(&flg);
        if (flg & 0x80000000) goto skip;
        gte_stdp(&dp2);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0) goto skip;
        gte_stsxy3(&p->x0, &p->x1, &p->x2);
        gte_ldv0(&v3);
        gte_rtps();
        gte_stdp(&dp3);
        gte_stsxy(&p->x3);
        if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) goto skip;
        if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0) goto skip;
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) goto skip;
        f = &fc[i];
        c0.r = (((col >> 16) & 0xFF) * f->c0.r) >> 7;
        c0.g = (((col >> 8) & 0xFF) * f->c0.g) >> 7;
        c0.b = ((col & 0xFF) * f->c0.b) >> 7;
        c1.r = (((col >> 16) & 0xFF) * f->c1.r) >> 7;
        c1.g = (((col >> 8) & 0xFF) * f->c1.g) >> 7;
        c1.b = ((col & 0xFF) * f->c1.b) >> 7;
        c2.r = (((col >> 16) & 0xFF) * f->c2.r) >> 7;
        c2.g = (((col >> 8) & 0xFF) * f->c2.g) >> 7;
        c2.b = ((col & 0xFF) * f->c2.b) >> 7;
        c3.r = (((col >> 16) & 0xFF) * f->c3.r) >> 7;
        c3.g = (((col >> 8) & 0xFF) * f->c3.g) >> 7;
        c3.b = ((col & 0xFF) * f->c3.b) >> 7;
        DpqColor(&c0, dp0, &p->c0);
        DpqColor(&c1, dp1, &p->c1);
        DpqColor(&c2, dp2, &p->c2);
        DpqColor(&c3, dp3, &p->c3);
        *(s32 *)&p->uv0 = *(s32 *)&f->uv0;
        *(s32 *)&p->uv1 = *(s32 *)&f->uv1;
        p->uv2 = f->uv2;
        p->uv3 = f->uv3;
        p->tpage = f->tpage;
        p->clut = f->clut;
        p->len = 0xC;
        p->c0.cd = 0x3C;
        AddPrim(ot + otz + ofs, p);
        if (semi) {
            SetSemiTrans(p, 1);
        }
        p->tpage &= 0xFF9F; p->tpage |= abr;
        p++;
    skip:
    x += 0x400;
    i++;
    } while (x < 0x1400);
    y -= 0x400;
    }
    {
    u8 **pp = &gPacket;
    { s32 fk; __asm__ ("" : : "g"(fk)); } /* FAKE: keeps the address load apart from the store */
    *pp = (u8 *)p;
    }
}
