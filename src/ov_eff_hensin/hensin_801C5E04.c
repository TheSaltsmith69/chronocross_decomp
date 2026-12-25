#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_ERASE = 0x180,    /* s dummy, s dummy */
    EFC_APPEAR = 0x181,   /* s dummy, s dummy */
    EFC_FREE = 0x182,     /* s dummy, s dummy */
    EFC_CHANGE = 0x183,   /* s dummy, s dummy */
};

typedef struct {
    s32 col;
    u32 a, b;
} Prim;
typedef struct {
    u8 tag[3];
    u8 len;
    CVECTOR c0;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    CVECTOR c1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    CVECTOR c2;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
} Gt3;
typedef struct {
    s32 col, col2;
    u32 b, a;
} Prim2;
typedef struct {
    u8 addr[3];
    u8 len;
    CVECTOR c0;
    s32 xy0;
    u32 uvclut;
    CVECTOR c1;
    s32 xy1;
    u32 uvtpage;
    CVECTOR c2;
    s32 xy2;
    u16 uv2, pad26;
    CVECTOR c3;
    s32 xy3;
    u16 uv3, pad32;
} PolyGT4;
typedef struct {
    s32 col;
    u32 a, b;
} Prim3;
typedef struct {
    s32 col, col2;
    u32 b, a;
} Prim4;
typedef struct {
    SVECTOR p0;
    SVECTOR p1;
    s32 vel[3];
    u8 pad1C[0x4];
    u16 uv0, uv1, tpage, clut;
    s32 t, tmax;
} Spark;
typedef struct {
    u8 addr[3];
    u8 len, r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad;
} PolyFT3;
typedef struct {
    s16 a, b;
} Pair;
typedef struct {
    SVECTOR pos;
    SVECTOR pos2;
    s32 dx, dy, dz, pad1C;
    Pair uv;
    u16 attr, clut;
    s32 timer, delay;
} Spark2;
typedef struct {
    s32 count, first;     /* parts; where the first begins */
} Bf;
typedef struct {
    Actor *q;
} Mp;
typedef struct {
    s32 number, step;
    Bf *data;             /* 0x08 */
} Hn;
typedef struct {
    s32 v[8];
} B32;

extern s32 gDepthShift;
extern s32 gParentMatrix;
extern s32 gMostVerts;
extern s32 gOldMostVerts;
extern u16 gEdgeUvB asm("gEdgeUvA+2");
extern u16 gEdgeUvB asm("gEdgeUvA+2");
extern SVECTOR gSplitNoTurn;
extern VECTOR gSplitNoPlace;
extern u8 gNewFormMemName[];
extern u8 gMotionMemName[];
extern B32 gIdentity;
extern s32 gPartNumber;
extern s32 gPolyNumber;
extern s32 gSplitHeight; /* height of the cut */
extern s32 gHalfCounts[2]; /* corners of a polygon above and below the cut */
extern s32 gCutSide;
extern s32 gCutCount;
extern s32 gSparkArg;
extern u8 gEffectCommands[];
extern s32 gSplitAt;
extern s32 gUnusedCasterCount;
extern s32 gUnusedBA0C;
extern s32 gCommandNow; /* the command that is running, 0: none */
extern s32 gCommandTime; /* its frames so far */
extern s32 gCommandFrames; /* and how many it takes */
extern s32 gNewFormLoaded;
extern s32 gEffectTime;
extern u16 gMeshTPage;
extern u16 gMeshClut;
extern CVECTOR gMeshColor;
extern u16 gMeshTPageAdd;
extern u16 gMeshClutAdd;
extern u32 *gMeshOt;
extern MATRIX gHalfMatrices[];
extern s32 gHalfHidden[2]; /* which half is not drawn */
extern SVECTOR gSplitPlace;
extern SVECTOR gEdgePoints[4]; /* new corners on the cut */
extern CVECTOR gEdgeColors[4];
extern u16 gEdgeUvs[8];
extern SVECTOR *gCutVerts[2][5];
extern CVECTOR *gHalfColors[2][5]; /* and their colors, */
extern u16 gHalfUvs[2][5]; /* places in the texture */
extern u16 gEdgeUvA;
extern Actor *gCasterActors[];
extern BattleChar *gWho; /* the character being worked on */
extern Ground *gGround;
extern s32 gOldFormHeight;
extern s32 gNewFormHeight;
extern Mp gNewForm;
extern Bf *gNewFormFile;
void newFormLoad(s32);
void programFrame(void);

void halfMatrixSet(s32 n, MATRIX *src);
void halfHiddenSet(s32 arg0, s32 arg1);
void splitHeightSet(s32 arg0);
void splitActorDraw(Actor *obj, u32 *arg1);
void drawParts(Actor *obj, u32 *arg1);
void drawTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim *p);
void drawTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, u32 uv01, u16 uv2);
void drawQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim2 *p);
void drawQuad(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, CVECTOR *n3, u32 uv01, u32 uv23);
s32 edgeCut(SVECTOR *p0, SVECTOR *p1, s8 *c0, s8 *c1, u16 uv0, u16 uv1, s32 y, SVECTOR *outp, s8 *outc, u16 *outuv);
s32 splitDrawTri(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *c0, CVECTOR *c1, CVECTOR *c2, u32 uv01, u16 uv2);
s32 splitDrawQuad(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, CVECTOR *c0, CVECTOR *c1, CVECTOR *c2, CVECTOR *c3, u32 uv01, u32 uv23);
void sparkParts(Actor *obj, s32 arg1);
void sparkTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim3 *p);
void sparkQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim4 *p);
s32 sparkTri(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *c0, CVECTOR *c1, CVECTOR *c2, u32 uv01, u16 uv2);
s32 sparkQuad(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, CVECTOR *c0, CVECTOR *c1, CVECTOR *c2, CVECTOR *c3, u32 uv01, u32 uv23);
void rotatePoint(SVECTOR *p, SVECTOR *c, s16 angle, s16 axis);
void sparkTask(Spark *sp);
s32 sparkMake(void);
void newFormFree(void);
void commandErase(EffectMsg *arg);
void commandAppear(EffectMsg *arg);
void commandFree();
void commandChange();
void newFormLoadTask(Hn *p);
void programStart(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_ERASE/EFC_APPEAR/EFC_FREE/EFC_CHANGE run the
 * effects, others go to the default handler. Modes 0, EFC_ERASE, EFC_APPEAR, EFC_FREE, EFC_CHANGE, 1 return `ret`
 * unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_ERASE:
        commandErase(arg1);
        break;
    case EFC_APPEAR:
        commandAppear(arg1);
        break;
    case EFC_FREE:
        commandFree(arg1);
        break;
    case EFC_CHANGE:
        commandChange(arg1);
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

/* Store a 32-byte record in slot N. */
void halfMatrixSet(s32 n, MATRIX *src) {
    gHalfMatrices[n] = *src;
}

/* Hide (1) or show (0) the half n of the cut model. */
void halfHiddenSet(s32 arg0, s32 arg1)
{
  *(arg0 + (gHalfHidden)) = arg1;
  arg0 = (arg0 * 2) * 2;
}

/* The height at which the model is cut in two. */
void splitHeightSet(s32 arg0) {
    gSplitHeight = arg0;
}

/* Per-frame update of the effect object: refresh its model and matrices, load the camera
 * matrix into the GTE, draw, and publish the object's position (in whole units). */
void splitActorDraw(Actor *obj, u32 *arg1) {
    SVECTOR a;
    SVECTOR b;
    VECTOR c;
    VECTOR d;

    a = gSplitNoTurn;
    memset(&b, 0, sizeof(b));
    c = gSplitNoPlace;
    memset(&d, 0, sizeof(d));
    actorBoneMatrices(obj);
    actorWorldMatrices(obj);
    actorGetBox(obj, (SVECTOR *)((u8 *)obj + 0x1E4), (SVECTOR *)((u8 *)obj + 0x1EC));
    shadowDraw(obj, arg1);
    actorSkin(obj, gVertBuffer, gDepthBuffer);
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    drawParts(obj, arg1);
    gSplitPlace.vx = obj->pos.vx >> 12;
    gSplitPlace.vy = obj->pos.vy >> 12;
    gSplitPlace.vz = obj->pos.vz >> 12;
}

/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void drawParts(Actor *obj, u32 *arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    SVECTOR *m0, *m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    gMeshOt = arg1;
    gPartNumber = 0;
    m0 = gVertBuffer;
    nparts = *obj->model->meshes;
    m1 = gDepthBuffer;
    for (i = 0; i < nparts; i++) {
        gMeshColor = obj->colors[i];
        gMeshColor.r = gMeshColor.r * obj->color.r / 128;
        gMeshColor.g = gMeshColor.g * obj->color.g / 128;
        gMeshColor.b = gMeshColor.b * obj->color.b / 128;
        gMeshClut = obj->clut;
        gMeshTPage = obj->tpage & 0xFF9F;
        cd = gMeshColor.cd;
        gMeshTPage |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            gMeshColor.cd |= 2;
        }
        if (obj->flags & 0x100) {
            gMeshColor.cd |= 1;
        }
        if (obj->flags & 0x20) {
            gMeshColor.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            gMeshColor.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            gMeshColor.cd |= 0x80;
        }
        actorMeshPrims(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(gMeshColor.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    drawTris(m0, m1, p->a, (Prim *)p->b);
                    break;
                case 0x2C:
                    drawQuads(m0, m1, p->a, (Prim2 *)p->b);
                    break;
                }
            }
            p++;
        }
    }
}

/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void drawTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim *p) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2;
    CVECTOR c0, c1, c2;
    SVECTOR *s;
    s32 pos;
    SVECTOR *d0, *d1, *d2;
    CVECTOR *e0, *e1, *e2;
    s32 n;
    u32 a, b, hi;
    s32 k, col;
    s16 w0, w1, w2;
    u16 tex, cur;
    u16 f0, f1;
    s16 i0, i1, i2;

    pos = 0;
    n = count;
    gPolyNumber = 0;
    b = p[0].b;
    a = p[0].a;
    i2 = a >> 16;
    tex = a;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        gMeshClutAdd = f0;
        gMeshTPageAdd = f1;
        cur = tex;
        gPolyNumber++;
        if (i0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i0);
            s->pad = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i1);
            s->pad = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i2);
            s->pad = i2;
            v2 = *s;
        }
        if (n >= 2) {
            b = p[1].b;
            a = p[1].a;
            i2 = a >> 16;
            tex = a;
            f0 = b & 1;
            f1 = (b >> 16) & 1;
            i0 = (s16)b >> 1;
            i1 = (s16)(b >> 16) >> 1;
        }
        d0 = (SVECTOR *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.pad;
        col = p->col;
        w1 = v1.pad;
        w2 = v2.pad;
        c0 = *(CVECTOR *)((u8 *)cols + (w0 >> 1));
        c1 = *(CVECTOR *)((u8 *)cols + (w1 >> 1));
        c2 = *(CVECTOR *)((u8 *)cols + (w2 >> 1));
        splitDrawTri(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_avsz3() __asm__ volatile ("nop; nop; avsz3")

#define gte_stflg(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")

#define gte_stopz(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

#define gte_stotz(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsxy3(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")

#define gte_stsz3c(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")

/* Draw one gouraud textured triangle; normals give environment-map coordinates when requested. */
void drawTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, u32 uv01, u16 uv2) {
    s32 sz[4];
    s32 flag;
    s32 otz;
    Gt3 *p;

    gte_ldv3(a, b, c);
    gte_rtpt();
    gte_stflg(&flag);
    gte_nclip();
    gte_stopz(&otz);
    if (otz <= 0 || flag < 0) {
        return;
    }
    if ((u8 *)((Gt3 *)gPacket + 2) > gPacketEnd) {
        return;
    }
    p = (Gt3 *)gPacket;
    gPacket = (u8 *)(p + 1);
    gte_stopz(&otz);
    gte_stsxy3(&p->x0, &p->x1, &p->x2);
    if (gMeshColor.cd & 0x10) {
        gte_stsz3c(sz);
        otz = sz[0];
        if (otz < sz[1]) {
            otz = sz[1];
        }
        if (otz < sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3();
        gte_stotz(&otz);
    }
    otz >>= gDepthShift;
    p->c0 = gMeshColor;
    p->c1 = gMeshColor;
    p->c2 = gMeshColor;
    p->len = 9;
    p->c0.cd = 0x34;
    if (gMeshColor.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    *(u32 *)&p->u0 = (uv01 & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
    *(u32 *)&p->u1 = (uv01 >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
    *(u16 *)&p->u2 = uv2;
    if (gMeshColor.cd & 0x60) {
        p->u0 = ((s8)n0->r >> 1) + 0x40;
        p->v0 = ((s8)n0->g >> 1) - 0x40;
        p->u1 = ((s8)n1->r >> 1) + 0x40;
        p->v1 = ((s8)n1->g >> 1) - 0x40;
        p->u2 = ((s8)n2->r >> 1) + 0x40;
        p->v2 = ((s8)n2->g >> 1) - 0x40;
        if (!(gMeshColor.cd & 0x80)) {
            p->tpage = ((gMeshColor.cd & 0xC) << 3) | 0x95;
            p->clut = 0x3BC0;
        }
        if (gMeshColor.cd & 0x40) {
            SetSemiTrans(p, 1);
            AddPrim(&gMeshOt[otz], p);
            p = (Gt3 *)gPacket;
            gPacket = (u8 *)(p + 1);
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            p->c0 = gMeshColor;
            p->c1 = gMeshColor;
            p->c2 = gMeshColor;
            p->len = 9;
            p->c0.cd = 0x34;
            if (gMeshColor.cd & 2) {
                SetSemiTrans(p, 1);
            } else {
                SetSemiTrans(p, 0);
            }
            *(u32 *)&p->u0 = (uv01 & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
            *(u32 *)&p->u1 = (uv01 >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
            *(u16 *)&p->u2 = uv2;
        }
    }
    AddPrim(&gMeshOt[otz], p);
}

/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void drawQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim2 *p) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2, v3;
    CVECTOR c0, c1, c2, c3;
    SVECTOR *s;
    SVECTOR *d0, *d1, *d2, *d3;
    s32 pos, n, k, col, col2;
    u32 a, b;
    u16 f0, f1;
    s16 i0, i1, i2, i3, j0, j1, j2, j3;

    pos = 0;
    n = count;
    b = p[0].b;
    a = p[0].a;
    i2 = a;
    i3 = a >> 16;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        j0 = i0;
        j1 = i1;
        j2 = i2;
        j3 = i3;
        gMeshClutAdd = f0;
        gMeshTPageAdd = f1;
        if (j0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j0);
            s->pad = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j1);
            s->pad = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j2);
            s->pad = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j3);
            s->pad = j3;
            v3 = *s;
        }
        if (n >= 2) {
            b = p[1].b;
            a = p[1].a;
            i2 = a;
            i3 = a >> 16;
            f0 = b & 1;
            f1 = (b >> 16) & 1;
            i0 = (s16)b >> 1;
            i1 = (s16)(b >> 16) >> 1;
        }
        d0 = (SVECTOR *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVECTOR *)((u8 *)cache + ((pos + 24) & 0xF8));
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        *d3 = v3;
        pos += 32;
        n--;
        col2 = p->col2;
        j0 = v0.pad;
        j1 = v1.pad;
        j2 = v2.pad;
        j3 = v3.pad;
        col = p->col;
        c0 = *(CVECTOR *)((u8 *)cols + (j0 >> 1));
        c1 = *(CVECTOR *)((u8 *)cols + (j1 >> 1));
        c2 = *(CVECTOR *)((u8 *)cols + (j2 >> 1));
        c3 = *(CVECTOR *)((u8 *)cols + (j3 >> 1));
        splitDrawQuad(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

#define gte_stsxy3c(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")

/* Draws a textured, gouraud-shaded quad (two GT4 prims when the draw flags ask for an extra
   environment-mapped pass, with UVs taken from the vertex normals). */
void drawQuad(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2,
                   CVECTOR *n3, u32 uv01, u32 uv23) {
    s32 sxy[3];
    s32 sz[3];
    s32 flg;
    s32 otz;
    PolyGT4 *prim;
    u32 tp;

    gte_ldv3(v0, v1, v2);
    gte_rtpt();
    gte_stflg(&flg);
    gte_nclip();
    gte_stopz(&otz);
    gte_stsxy3c(sxy);
    gte_ldv0(v3);
    gte_rtps();
    if (otz <= 0) {
        gte_nclip();
        gte_stopz(&otz);
        if (otz >= 0) {
            return;
        }
    }
    gte_stflg(&flg);
    if (flg < 0) {
        return;
    }
    if ((u8 *)((PolyGT4 *)gPacket + 2) > gPacketEnd) {
        return;
    }
    prim = (PolyGT4 *)gPacket;
    gPacket = (u8 *)(prim + 1);
    *(s32 *)((u8 *)prim + 0x8) = sxy[0];
    *(s32 *)((u8 *)prim + 0x14) = sxy[1];
    *(s32 *)((u8 *)prim + 0x20) = sxy[2];
    gte_stsxy(&prim->xy3);
    if (gMeshColor.cd & 0x10) {
        gte_stsz3c(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3();
        gte_stotz(&otz);
    }
    otz >>= gDepthShift;
    if (otz >> (14 - gDepthShift)) {
        return;
    }
    prim->c0 = gMeshColor;
    prim->c1 = gMeshColor;
    prim->c2 = gMeshColor;
    prim->c3 = gMeshColor;
    prim->len = 0xC;
    prim->c0.cd = 0x3C;
    if (gMeshColor.cd & 2) {
            SetSemiTrans(prim, 1);
        } else {
            SetSemiTrans(prim, 0);
        }
    *(u32 *)((u8 *)prim + 0xC) = (uv01 & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
    tp = (uv01 >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
    *(u16 *)((u8 *)prim + 0x30) = uv23 >> 16;
    *(u16 *)((u8 *)prim + 0x24) = uv23;
    *(u32 *)((u8 *)prim + 0x18) = tp;
    if (gMeshColor.cd & 0x60) {
        ((u8 *)&prim->uvclut)[0] = ((s8)n0->r >> 1) + 0x40;
        ((u8 *)&prim->uvclut)[1] = ((s8)n0->g >> 1) - 0x40;
        ((u8 *)&prim->uvtpage)[0] = ((s8)n1->r >> 1) + 0x40;
        ((u8 *)&prim->uvtpage)[1] = ((s8)n1->g >> 1) - 0x40;
        ((u8 *)&prim->uv2)[0] = ((s8)n2->r >> 1) + 0x40;
        ((u8 *)&prim->uv2)[1] = ((s8)n2->g >> 1) - 0x40;
        ((u8 *)&prim->uv3)[0] = ((s8)n3->r >> 1) + 0x40;
        ((u8 *)&prim->uv3)[1] = ((s8)n3->g >> 1) - 0x40;
        if (!(gMeshColor.cd & 0x80)) {
            ((u16 *)&prim->uvtpage)[1] = ((gMeshColor.cd & 0xC) << 3) | 0x95;
            ((u16 *)&prim->uvclut)[1] = 0x3BC0;
        }
        if (gMeshColor.cd & 0x40) {
            SetSemiTrans(prim, 1);
            AddPrim(gMeshOt + otz, prim);
            prim = (PolyGT4 *)gPacket;
            gPacket = (u8 *)(prim + 1);
            *(s32 *)((u8 *)prim + 0x8) = sxy[0];
            *(s32 *)((u8 *)prim + 0x14) = sxy[1];
            *(s32 *)((u8 *)prim + 0x20) = sxy[2];
            gte_stsxy(&prim->xy3);
            prim->c0 = gMeshColor;
            prim->c1 = gMeshColor;
            prim->c2 = gMeshColor;
            prim->c3 = gMeshColor;
            prim->len = 0xC;
            prim->c0.cd = 0x3C;
            if (gMeshColor.cd & 2) {
            SetSemiTrans(prim, 1);
        } else {
            SetSemiTrans(prim, 0);
        }
            *(u32 *)((u8 *)prim + 0xC) = (uv01 & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
            tp = (uv01 >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
            *(u16 *)((u8 *)prim + 0x30) = uv23 >> 16;
            *(u16 *)((u8 *)prim + 0x24) = uv23;
            *(u32 *)((u8 *)prim + 0x18) = tp;
        }
    }
    AddPrim(gMeshOt + otz, prim);
}

/* Clips edge p0-p1 at height y: if the edge crosses y, interpolates the point, its colour and its
   texture coordinates there and returns 1; otherwise returns 0. The d != 0 test is redundant
   (equal heights already returned), as in the original. */
s32 edgeCut(SVECTOR *p0, SVECTOR *p1, s8 *c0, s8 *c1, u16 uv0, u16 uv1, s32 y,
                  SVECTOR *outp, s8 *outc, u16 *outuv) {
    s32 d;
    s16 dy;
    s32 t0, t1;
    u8 u0, u1, v0, v1;
    u8 u, v;

    if (p0->vy < y && p1->vy < y) {
        return 0;
    }
    if (p0->vy > y && p1->vy > y) {
        return 0;
    }
    if (p0->vy == p1->vy) {
        return 0;
    }
    d = p1->vy - p0->vy;
    dy = y - p0->vy;
    if (d != 0) {
        t0 = (dy << 12) / d;
        u0 = uv0 >> 8;
        u1 = uv1 >> 8;
        v0 = uv0;
        v1 = uv1;
        t0 = 0x1000 - t0;
        t1 = 0x1000 - t0;
        LoadAverageShort12(p0, p1, t0, t1, outp);
        u = ((u32)u0 * t0 + (u32)u1 * t1) >> 12;
        outc[0] = (c0[0] * t0 + c1[0] * t1) >> 12;
        v = ((u32)v0 * t0 + (u32)v1 * t1) >> 12;
        outc[1] = (c0[1] * t0 + c1[1] * t1) >> 12;
        outc[2] = (c0[2] * t0 + c1[2] * t1) >> 12;
    }
    *outuv = (u << 8) | v;
    return 1;
}

#define CNT_h76B4_h7710 gHalfCounts[gCutSide]

#define EDGE_h76B4_h7710(pa, pb, ca, cb, uva, uvb) \
    gEdgeUvA = uva; \
    gCutVerts[gCutSide][CNT_h76B4_h7710] = pa; \
    gEdgeUvB = uvb; \
    gHalfColors[gCutSide][CNT_h76B4_h7710] = ca; \
    gHalfUvs[gCutSide][CNT_h76B4_h7710] = uva; \
    CNT_h76B4_h7710++; \
    if (edgeCut(pa, pb, (s8 *)ca, (s8 *)cb, gEdgeUvA, gEdgeUvB, y, &gEdgePoints[gCutCount], (s8 *)&gEdgeColors[gCutCount], &gEdgeUvs[gCutCount])) { \
        gCutVerts[gCutSide][CNT_h76B4_h7710] = &gEdgePoints[gCutCount]; \
        gHalfColors[gCutSide][CNT_h76B4_h7710] = &gEdgeColors[gCutCount]; \
        gHalfUvs[gCutSide][CNT_h76B4_h7710] = gEdgeUvs[gCutCount]; \
        CNT_h76B4_h7710++; \
        gCutSide = (gCutSide + 1) & 1; \
        gCutVerts[gCutSide][CNT_h76B4_h7710] = &gEdgePoints[gCutCount]; \
        gHalfColors[gCutSide][CNT_h76B4_h7710] = &gEdgeColors[gCutCount]; \
        gHalfUvs[gCutSide][CNT_h76B4_h7710] = gEdgeUvs[gCutCount]; \
        gCutCount++; \
        CNT_h76B4_h7710++; \
    }

/* Draw a triangle that may straddle the split height, each part with its own matrix. */
s32 splitDrawTri(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *c0, CVECTOR *c1, CVECTOR *c2, u32 uv01, u16 uv2) {
    s32 y, i, side;
    u32 uv0, uv1;
    u16 uvs;

    gCutSide = 0;
    gHalfCounts[1] = 0;
    y = gSplitHeight;
    gHalfCounts[0] = 0;
    gCutCount = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy) {
        SetRotMatrix(&gHalfMatrices[0]);
        SetTransMatrix(&gHalfMatrices[0]);
        if (gHalfHidden[0] == 0) {
            drawTri(v0, v1, v2, c0, c1, c2, uv01, uv2);
        }
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy) {
        SetRotMatrix(&gHalfMatrices[1]);
        SetTransMatrix(&gHalfMatrices[1]);
        if (gHalfHidden[1] == 0) {
            drawTri(v0, v1, v2, c0, c1, c2, uv01, uv2);
        }
        return 2;
    }
    EDGE_h76B4_h7710(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h76B4_h7710(v1, v2, c1, c2, uv01 >> 16, uv2);
    EDGE_h76B4_h7710(v2, v0, c2, c0, uv2, uv01);
    for (i = 0; i < 2; i++) {
        side = 0;
        if (gCutVerts[i][0]->vy >= y - 2 && gCutVerts[i][1]->vy >= y - 2 && gCutVerts[i][2]->vy >= y - 2) {
            side = 1;
        }
        if (gHalfHidden[side] == 0) {
            SetRotMatrix(&gHalfMatrices[side]);
            SetTransMatrix(&gHalfMatrices[side]);
            if (gHalfCounts[i] == 3) {
                uv0 = gHalfUvs[i][0] | (gHalfUvs[i][1] << 16);
                uvs = gHalfUvs[i][2];
                drawTri(gCutVerts[i][0], gCutVerts[i][1], gCutVerts[i][2], gHalfColors[i][0], gHalfColors[i][1], gHalfColors[i][2], uv0, uvs);
            } else {
                uv0 = gHalfUvs[i][0] | (gHalfUvs[i][1] << 16);
                uv1 = gHalfUvs[i][3] | (gHalfUvs[i][2] << 16);
                drawQuad(gCutVerts[i][0], gCutVerts[i][1], gCutVerts[i][3], gCutVerts[i][2], gHalfColors[i][0], gHalfColors[i][1], gHalfColors[i][3], gHalfColors[i][2], uv0, uv1);
            }
        }
    }
}

#define CNT_h809C gHalfCounts[gCutSide]

#define EDGE_h809C(pa, pb, ca, cb, uva, uvb) \
    gEdgeUvA = uva; \
    gCutVerts[gCutSide][CNT_h809C] = pa; \
    gEdgeUvB = uvb; \
    gHalfColors[gCutSide][CNT_h809C] = ca; \
    gHalfUvs[gCutSide][CNT_h809C] = uva; \
    CNT_h809C++; \
    if (edgeCut(pa, pb, (s8 *)ca, (s8 *)cb, gEdgeUvA, gEdgeUvB, y, &gEdgePoints[gCutCount], (s8 *)&gEdgeColors[gCutCount], &gEdgeUvs[gCutCount])) { \
        gCutVerts[gCutSide][CNT_h809C] = &gEdgePoints[gCutCount]; \
        gHalfColors[gCutSide][CNT_h809C] = &gEdgeColors[gCutCount]; \
        gHalfUvs[gCutSide][CNT_h809C] = gEdgeUvs[gCutCount]; \
        CNT_h809C++; \
        gCutSide = (gCutSide + 1) & 1; \
        gCutVerts[gCutSide][CNT_h809C] = &gEdgePoints[gCutCount]; \
        gHalfColors[gCutSide][CNT_h809C] = &gEdgeColors[gCutCount]; \
        gHalfUvs[gCutSide][CNT_h809C] = gEdgeUvs[gCutCount]; \
        gCutCount++; \
        CNT_h809C++; \
    }

/* Draw a quad that may straddle the split height, each part with its own matrix. */
s32 splitDrawQuad(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, CVECTOR *c0, CVECTOR *c1, CVECTOR *c2, CVECTOR *c3, u32 uv01, u32 uv23) {
    s32 y, i, side;
    u32 uv0, uv1;
    u16 uvs;

    gCutSide = 0;
    gHalfCounts[1] = 0;
    y = gSplitHeight;
    gHalfCounts[0] = 0;
    gCutCount = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy && y >= v3->vy) {
        SetRotMatrix(&gHalfMatrices[0]);
        SetTransMatrix(&gHalfMatrices[0]);
        if (gHalfHidden[0] == 0) {
            drawQuad(v0, v1, v2, v3, c0, c1, c2, c3, uv01, uv23);
        }
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy && y < v3->vy) {
        SetRotMatrix(&gHalfMatrices[1]);
        SetTransMatrix(&gHalfMatrices[1]);
        if (gHalfHidden[1] == 0) {
            drawQuad(v0, v1, v2, v3, c0, c1, c2, c3, uv01, uv23);
        }
        return 2;
    }
    EDGE_h809C(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h809C(v1, v3, c1, c3, uv01 >> 16, uv23 >> 16);
    EDGE_h809C(v3, v2, c3, c2, uv23 >> 16, uv23);
    EDGE_h809C(v2, v0, c2, c0, uv23, uv01);
    for (i = 0; i < 2; i++) {
        side = 0;
        if (gCutVerts[i][0]->vy >= y - 2 && gCutVerts[i][1]->vy >= y - 2 && gCutVerts[i][2]->vy >= y - 2) {
            side = 1;
        }
        if (gHalfHidden[side] == 0) {
            SetRotMatrix(&gHalfMatrices[side]);
            SetTransMatrix(&gHalfMatrices[side]);
            switch (gHalfCounts[i]) {
            case 3:
                uv0 = gHalfUvs[i][0] | (gHalfUvs[i][1] << 16);
                uvs = gHalfUvs[i][2];
                drawTri(gCutVerts[i][0], gCutVerts[i][1], gCutVerts[i][2], gHalfColors[i][0], gHalfColors[i][1], gHalfColors[i][2], uv0, uvs);
                break;
            case 4:
                uv0 = gHalfUvs[i][0] | (gHalfUvs[i][1] << 16);
                uv1 = gHalfUvs[i][3] | (gHalfUvs[i][2] << 16);
                drawQuad(gCutVerts[i][0], gCutVerts[i][1], gCutVerts[i][3], gCutVerts[i][2], gHalfColors[i][0], gHalfColors[i][1], gHalfColors[i][3], gHalfColors[i][2], uv0, uv1);
                break;
            case 5:
                uv0 = gHalfUvs[i][0] | (gHalfUvs[i][1] << 16);
                uvs = gHalfUvs[i][2];
                drawTri(gCutVerts[i][0], gCutVerts[i][1], gCutVerts[i][2], gHalfColors[i][0], gHalfColors[i][1], gHalfColors[i][2], uv0, uvs);
                uv0 = gHalfUvs[i][0] | (gHalfUvs[i][2] << 16);
                uv1 = gHalfUvs[i][4] | (gHalfUvs[i][3] << 16);
                drawQuad(gCutVerts[i][0], gCutVerts[i][2], gCutVerts[i][4], gCutVerts[i][3], gHalfColors[i][0], gHalfColors[i][2], gHalfColors[i][4], gHalfColors[i][3], uv0, uv1);
                break;
            }
        }
    }
}

/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void sparkParts(Actor *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    SVECTOR *m0, *m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    gSparkArg = arg1;
    gPartNumber = 0;
    m0 = gVertBuffer;
    nparts = *obj->model->meshes;
    m1 = gDepthBuffer;
    for (i = 0; i < nparts; i++) {
        gMeshColor = obj->colors[i];
        gMeshColor.r = gMeshColor.r * obj->color.r / 128;
        gMeshColor.g = gMeshColor.g * obj->color.g / 128;
        gMeshColor.b = gMeshColor.b * obj->color.b / 128;
        gMeshClut = obj->clut;
        gMeshTPage = obj->tpage & 0xFF9F;
        cd = gMeshColor.cd;
        gMeshColor.cd = cd & 0xF2;
        gMeshTPage |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            gMeshColor.cd |= 2;
        }
        if (obj->flags & 0x100) {
            gMeshColor.cd |= 1;
        }
        if (obj->flags & 0x20) {
            gMeshColor.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            gMeshColor.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            gMeshColor.cd |= 0x80;
        }
        actorMeshPrims(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(gMeshColor.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    sparkTris(m0, m1, p->a, (Prim3 *)p->b);
                    break;
                case 0x2C:
                    sparkQuads(m0, m1, p->a, (Prim4 *)p->b);
                    break;
                }
            }
            p++;
        }
    }
}

/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void sparkTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim3 *p) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2;
    CVECTOR c0, c1, c2;
    SVECTOR *s;
    s32 pos;
    SVECTOR *d0, *d1, *d2;
    CVECTOR *e0, *e1, *e2;
    s32 n;
    u32 a, b, hi;
    s32 k, col;
    s16 w0, w1, w2;
    u16 tex, cur;
    u16 f0, f1;
    s16 i0, i1, i2;

    pos = 0;
    n = count;
    gPolyNumber = 0;
    b = p[0].b;
    a = p[0].a;
    i2 = a >> 16;
    tex = a;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        gMeshClutAdd = f0;
        gMeshTPageAdd = f1;
        cur = tex;
        gPolyNumber++;
        if (i0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i0);
            s->pad = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i1);
            s->pad = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i2);
            s->pad = i2;
            v2 = *s;
        }
        if (n >= 2) {
            b = p[1].b;
            a = p[1].a;
            i2 = a >> 16;
            tex = a;
            f0 = b & 1;
            f1 = (b >> 16) & 1;
            i0 = (s16)b >> 1;
            i1 = (s16)(b >> 16) >> 1;
        }
        d0 = (SVECTOR *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.pad;
        col = p->col;
        w1 = v1.pad;
        w2 = v2.pad;
        c0 = *(CVECTOR *)((u8 *)cols + (w0 >> 1));
        c1 = *(CVECTOR *)((u8 *)cols + (w1 >> 1));
        c2 = *(CVECTOR *)((u8 *)cols + (w2 >> 1));
        sparkTri(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void sparkQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim4 *p) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2, v3;
    CVECTOR c0, c1, c2, c3;
    SVECTOR *s;
    SVECTOR *d0, *d1, *d2, *d3;
    s32 pos, n, k, col, col2;
    u32 a, b;
    u16 f0, f1;
    s16 i0, i1, i2, i3, j0, j1, j2, j3;

    pos = 0;
    n = count;
    b = p[0].b;
    a = p[0].a;
    i2 = a;
    i3 = a >> 16;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        j0 = i0;
        j1 = i1;
        j2 = i2;
        j3 = i3;
        gMeshClutAdd = f0;
        gMeshTPageAdd = f1;
        if (j0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j0);
            s->pad = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j1);
            s->pad = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j2);
            s->pad = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j3);
            s->pad = j3;
            v3 = *s;
        }
        if (n >= 2) {
            b = p[1].b;
            a = p[1].a;
            i2 = a;
            i3 = a >> 16;
            f0 = b & 1;
            f1 = (b >> 16) & 1;
            i0 = (s16)b >> 1;
            i1 = (s16)(b >> 16) >> 1;
        }
        d0 = (SVECTOR *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVECTOR *)((u8 *)cache + ((pos + 24) & 0xF8));
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        *d3 = v3;
        pos += 32;
        n--;
        col2 = p->col2;
        j0 = v0.pad;
        j1 = v1.pad;
        j2 = v2.pad;
        j3 = v3.pad;
        col = p->col;
        c0 = *(CVECTOR *)((u8 *)cols + (j0 >> 1));
        c1 = *(CVECTOR *)((u8 *)cols + (j1 >> 1));
        c2 = *(CVECTOR *)((u8 *)cols + (j2 >> 1));
        c3 = *(CVECTOR *)((u8 *)cols + (j3 >> 1));
        sparkQuad(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

#define CNT_h96F0_h974C gHalfCounts[gCutSide]

#define EDGE_h96F0_h974C(pa, pb, ca, cb, uva, uvb) \
    gEdgeUvA = uva; \
    gCutVerts[gCutSide][CNT_h96F0_h974C] = pa; \
    gEdgeUvB = uvb; \
    gHalfUvs[gCutSide][CNT_h96F0_h974C] = uva; \
    CNT_h96F0_h974C++; \
    if (edgeCut(pa, pb, (s8 *)ca, (s8 *)cb, gEdgeUvA, gEdgeUvB, y, &gEdgePoints[gCutCount], (s8 *)&gEdgeColors[gCutCount], &gEdgeUvs[gCutCount])) { \
        gCutVerts[gCutSide][CNT_h96F0_h974C] = &gEdgePoints[gCutCount]; \
        gHalfColors[gCutSide][CNT_h96F0_h974C] = &gEdgeColors[gCutCount]; \
        gHalfUvs[gCutSide][CNT_h96F0_h974C] = gEdgeUvs[gCutCount]; \
        CNT_h96F0_h974C++; \
        gCutSide = (gCutSide + 1) & 1; \
        gCutVerts[gCutSide][CNT_h96F0_h974C] = &gEdgePoints[gCutCount]; \
        gHalfColors[gCutSide][CNT_h96F0_h974C] = &gEdgeColors[gCutCount]; \
        gHalfUvs[gCutSide][CNT_h96F0_h974C] = gEdgeUvs[gCutCount]; \
        gCutCount++; \
        CNT_h96F0_h974C++; \
    }

/* Triangle version of sparkQuad: split at height gSplitHeight into the polygons above and below. */
s32 sparkTri(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *c0, CVECTOR *c1, CVECTOR *c2, u32 uv01, u16 uv2) {
    s32 y;

    gCutSide = 0;
    gHalfCounts[1] = 0;
    y = gSplitHeight;
    gHalfCounts[0] = 0;
    gCutCount = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy) {
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy) {
        return 2;
    }
    EDGE_h96F0_h974C(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h96F0_h974C(v1, v2, c1, c2, uv01 >> 16, uv2);
    EDGE_h96F0_h974C(v2, v0, c2, c0, uv2, uv01);
    return sparkMake();
}

#define CNT_h9E2C gHalfCounts[gCutSide]

#define EDGE_h9E2C(pa, pb, ca, cb, uva, uvb)                                                        \
    gEdgeUvA = uva;                                                                    \
    gCutVerts[gCutSide][CNT_h9E2C] = pa;                                                 \
    gEdgeUvB = uvb;                                                                    \
    gHalfUvs[gCutSide][CNT_h9E2C] = uva;                                                \
    CNT_h9E2C++;                                                                                  \
    if (edgeCut(pa, pb, (s8 *)ca, (s8 *)cb, gEdgeUvA, gEdgeUvB, y,                 \
                         &gEdgePoints[gCutCount], (s8 *)&gEdgeColors[gCutCount],         \
                         &gEdgeUvs[gCutCount])) {                                     \
        gCutVerts[gCutSide][CNT_h9E2C] = &gEdgePoints[gCutCount];                  \
        gHalfColors[gCutSide][CNT_h9E2C] = &gEdgeColors[gCutCount];                  \
        gHalfUvs[gCutSide][CNT_h9E2C] = gEdgeUvs[gCutCount];                   \
        CNT_h9E2C++;                                                                              \
        gCutSide = (gCutSide + 1) & 1;                                               \
        gCutVerts[gCutSide][CNT_h9E2C] = &gEdgePoints[gCutCount];                  \
        gHalfColors[gCutSide][CNT_h9E2C] = &gEdgeColors[gCutCount];                  \
        gHalfUvs[gCutSide][CNT_h9E2C] = gEdgeUvs[gCutCount];                   \
        gCutCount++;                                                                       \
        CNT_h9E2C++;                                                                              \
    }

/* Splits quad v0 v1 v3 v2 at height gSplitHeight into the polygons above and below it (two vertex
   lists, switching list at each crossing). Returns 1 if the quad is wholly at or above the line,
   2 if wholly below. */
s32 sparkQuad(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, CVECTOR *c0, CVECTOR *c1,
                  CVECTOR *c2, CVECTOR *c3, u32 uv01, u32 uv23) {
    s32 y;

    gCutSide = 0;
    gHalfCounts[1] = 0;
    y = gSplitHeight;
    gHalfCounts[0] = 0;
    gCutCount = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy && y >= v3->vy) {
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy && y < v3->vy) {
        return 2;
    }
    EDGE_h9E2C(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h9E2C(v1, v3, c1, c3, uv01 >> 16, uv23 >> 16);
    EDGE_h9E2C(v3, v2, c3, c2, uv23 >> 16, uv23);
    EDGE_h9E2C(v2, v0, c2, c0, uv23, uv01);
    return sparkMake();
}

/* Rotate point p about center c by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void rotatePoint(SVECTOR *p, SVECTOR *c, s16 angle, s16 axis) {
    SVECTOR d;

    d.vx = p->vx - c->vx;
    d.vy = p->vy - c->vy;
    d.vz = p->vz - c->vz;
    switch (axis) {
    case 0:
        p->vy = (d.vy * rcos(angle) - d.vz * rsin(angle)) >> 12;
        p->vz = (d.vy * rsin(angle) + d.vz * rcos(angle)) >> 12;
        p->vx = d.vx;
        break;
    case 1:
        p->vx = (d.vz * rsin(angle) + d.vx * rcos(angle)) >> 12;
        p->vz = (d.vz * rcos(angle) - d.vx * rsin(angle)) >> 12;
        p->vy = d.vy;
        break;
    case 2:
        p->vx = (d.vx * rcos(angle) - d.vy * rsin(angle)) >> 12;
        p->vy = (d.vx * rsin(angle) + d.vy * rcos(angle)) >> 12;
        p->vz = d.vz;
        break;
    }
    p->vx += c->vx;
    p->vy += c->vy;
    p->vz += c->vz;
}

#define gte_stsxy3_ft3(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")

/* Spark update and draw: steps the timer (forwards or backwards; the spark ends at either end),
   bends a small triangle around the segment midpoint, moves it along its velocity and draws it
   as a textured triangle that darkens with time. */
void sparkTask(Spark *sp) {
    SVECTOR v0;
    SVECTOR v1;
    SVECTOR v2;
    SVECTOR mid;
    u8 unused[0x10];
    s32 otz;
    s32 ang;
    s32 col;
    PolyFT3 *prim;

    if (gSparkArg != 0) {
        if (--sp->t < 0) {
            taskFree(sp);
        }
    } else if (++sp->t >= sp->tmax) {
        taskFree(sp);
    }
    ang = (sp->t << 24) >> 16;
    mid.vx = (sp->p0.vx + sp->p1.vx) >> 1;
    mid.vy = (sp->p0.vy + sp->p1.vy) >> 1;
    mid.vz = (sp->p0.vz + sp->p1.vz) >> 1;
    v0 = sp->p0;
    v1 = sp->p1;
    v2.vx = v0.vx + 5;
    v2.vy = v0.vy + 5;
    v2.vz = v0.vz + 5;
    rotatePoint(&v0, &mid, ang, 2);
    rotatePoint(&v1, &mid, ang, 2);
    rotatePoint(&v2, &mid, ang, 2);
    v0.vx += sp->vel[0] * sp->t;
    v0.vy += sp->vel[1] * sp->t;
    v0.vz += sp->vel[2] * sp->t;
    v1.vx += sp->vel[0] * sp->t;
    v1.vy += sp->vel[1] * sp->t;
    v1.vz += sp->vel[2] * sp->t;
    v2.vx += sp->vel[0] * sp->t;
    v2.vy += sp->vel[1] * sp->t;
    v2.vz += sp->vel[2] * sp->t;
    col = -0x70 - sp->t * 14;
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    prim = (PolyFT3 *)gPacket;
    gPacket = (u8 *)(prim + 1);
    gte_ldv3(&v0, &v1, &v2);
    gte_rtpt();
    gte_stsxy3_ft3(prim);
    gte_avsz3();
    gte_stotz(&otz);
    *(u16 *)((u8 *)prim + 0x16) = sp->tpage;
    *(u16 *)((u8 *)prim + 0xE) = sp->clut;
    *(u16 *)((u8 *)prim + 0xC) = sp->uv0;
    *(u16 *)((u8 *)prim + 0x14) = sp->uv1;
    *(u16 *)((u8 *)prim + 0x1C) = sp->uv1;
    otz >>= gDepthShift;
    *((u8 *)prim + 0x3) = 7;
    *((u8 *)prim + 0x4) = col;
    *((u8 *)prim + 0x5) = col;
    *((u8 *)prim + 0x6) = col;
    *((u8 *)prim + 0x7) = 0x24;
    SetSemiTrans(prim, 1);
    AddPrim(gOt + otz, prim);
}

/* Spawn one spark task (once the effect is past stage 1) with a random X/Z drift. */
s32 sparkMake(void) {
    Spark2 *s;

    if (gCutCount >= 2) {
        s = taskAlloc(0x30, sparkTask);
        if (s != NULL) {
            s->timer = 0;
            s->pos = gEdgePoints[0];
            s->pos2 = gEdgePoints[1];
            s->uv.a = (*(Pair *)gEdgeUvs).a;
            s->uv.b = (*(Pair *)gEdgeUvs).b;
            s->attr = (gMeshTPage & 0xFF9F) | 0x20;
            s->clut = gMeshClut;
            s->dx = (rand() % 3 - 1) * 3;
            s->dy = -1;
            s->dz = (rand() % 3 - 1) * 3;
            if (gSparkArg != 0) {
                s->timer = 10;
                s->delay = 0;
            } else {
                s->timer = 0;
                s->delay = 10;
            }
        }
    }
}

/* Load the new form at once. Never used, newFormLoadTask does it in the background. */
void newFormLoad(s32 n)
{
  Actor **new_var;
  s32 v[4];
  s32 k;
  Bf *b;
  fileSetDirectory(0xE);
  k = n << 1;
  k += n;
  k += 2;
  b = memAlloc(fileSize(k), 1, 6);
  fileLoad(k, b, 0);
  filesWait(0);
  if (n >= 0x40)
  {
    imagesLoad(b, 1, 0x1C0, 0x100, 1, 0x100, 0xEA);
  }
  else
  {
    imagesLoad((Bf *) (b->first + ((s32) b)), 1, 0x1C0, 0x100, 1, 0x100, 0xEA);
  }
  memFree(b);
  k = n << 1;
  k += n;
  k += 3;
  gNewFormFile = memAlloc(fileSize(k), 1, 6);
  fileLoad(k, gNewFormFile, 0);
  filesWait(0);
  actorFileToPointers(gNewFormFile);
  new_var = &gNewForm.q;
  actorSetTexture(gNewForm.q = actorCreate(gNewFormFile, 1), 1, 0, 0x1C0, 0x100);
  actorSetClut(*new_var, 0x100, 0xEA);
  actorSetMotionSpeed(*new_var, 0x40);
  actorMoveUvDown(*new_var);
  actorClearFlags(*new_var, ACTOR_SHADOW);
  actorStartMotion(gNewForm.q, 0xD, 0);
  actorBoneMatrices(gNewForm.q);
  actorWorldMatrices(gNewForm.q);
  actorUpdateMotion(gNewForm.q);
  actorGetPointPos(*new_var, 0xE, (VECTOR *)(gNewForm.q->pos = (*(Mp *)gCasterActors).q->pos, gNewForm.q->rot = (*(Mp *)gCasterActors).q->rot, v));
  gNewFormLoaded = 1;
  gNewFormHeight = -v[1];
}

void newFormFree(void) {
    if (gNewFormLoaded != 0) {
        actorFree(gNewForm.q);
        memFree(gNewFormFile);
    }
    gNewFormLoaded = 0;
}

/* EFC_ERASE handler: remember the mode and the effect's s16 at +4, clear the counter. */
void commandErase(EffectMsg *arg) {
    s32 v;

    gCommandNow = EFC_ERASE;
    v = arg->h[2];
    gCommandTime = 0;
    gCommandFrames = v;
}

/* EFC_ERASE handler: remember the mode and the effect's s16 at +4, clear the counter. */
void commandAppear(EffectMsg *arg) {
    s32 v;

    gCommandNow = EFC_APPEAR;
    v = arg->h[2];
    gCommandTime = 0;
    gCommandFrames = v;
}

void commandFree() {
    fighterReplace();
}

void commandChange() {
    newFormFree();
    actorClearFlags((Actor *)gCasterActors[0], ACTOR_HIDDEN);
    fighterReplaceLoad();
    gCommandNow = 0;
}

void newFormLoadTask(Hn *p) {
    VECTOR v;
    s32 n;
    Actor **nv;

    if (filesLoading() == 0) {
        if (p->step == 0) {
            if (p->number >= 0x40) {
                imagesLoad(p->data, 1, 0x1C0, 0x100, 1, 0x100, 0xEA);
            } else {
                imagesLoad((Bf *)(p->data->first + (s32)p->data), 1, 0x1C0, 0x100, 1, 0x100, 0xEA);
            }
            DrawSync(0);
            memFree(p->data);
            p->step++;
            fileSetDirectory(0xE);
            n = fileSize(p->number * 3 + 3);
            memNameNext(gNewFormMemName);
            p->data = memAlloc(n, 1, 6);
            fileLoad(p->number * 3 + 3, p->data, 0);
        } else {
            actorFileToPointers(p->data);
            actorSetTexture(gNewForm.q = actorCreate(p->data, 1), 1, 0, 0x1C0, 0x100);
            nv = &gNewForm.q;
            actorSetClut(gNewForm.q, 0x100, 0xEA);
            actorSetMotionSpeed(gNewForm.q, 0x40);
            actorMoveUvDown(gNewForm.q);
            actorClearFlags(gNewForm.q, ACTOR_SHADOW);
            actorStartMotion(gNewForm.q, 0xD, 0);
            actorUpdateMotion(gNewForm.q);
            actorBoneMatrices(gNewForm.q);
            actorWorldMatrices(gNewForm.q);
            actorGetPointPos(*nv, 0xE, (gNewForm.q->pos = (*(Mp *)gCasterActors).q->pos, gNewForm.q->rot = (*(Mp *)gCasterActors).q->rot, &v));
            gNewFormHeight = -v.vy;
            effectScriptStart();
            gNewFormLoaded = 1;
            gNewFormFile = p->data;
            taskFree(p);
            semaphoreDown();
        }
    }
}

void programStart(void) {
    VECTOR v;
    Resource *e;
    Hn *t;
    s32 i, n;
    s32 unused[2];

    gSplitAt = 0;
    e = 0;
    while ((e = resourceFindNext(e, 0x13, 0)) != 0) {
        gGround = resourceData(e);
        gGround->flags = 0;
    }
    for (i = 0; i < 1; i++) {
        gWho = lookupCaster(i);
        gCasterActors[i] = gWho->actor;
    }
    gUnusedCasterCount = i;
    actorBoneMatrices(gCasterActors[0]);
    actorWorldMatrices(gCasterActors[0]);
    actorGetPointPos(gCasterActors[0], 0xE, &v);
    gOldFormHeight = -v.vy;
    taskEndAllOf(newFormLoadTask);
    t = taskAllocMust(0xC, newFormLoadTask);
    t->step = 0;
    t->number = ((u16 *)((BattleChar *(*)())lookupAction)())[1] & 0x7FFF;
    fileSetDirectory(0xE);
    semaphoreUp();
    n = fileSize(t->number * 3 + 2);
    memNameNext(gMotionMemName);
    t->data = memAlloc(n, 1, 6);
    fileLoad(t->number * 3 + 2, t->data, 0);
    gUnusedBA0C = 0;
    toolsAddCommands(gEffectCommands);
}

void programFrame(void) {
    B32 m = gIdentity;
    s32 t;

    gEffectTime += gFrames;
    halfMatrixSet(0, gCameraMatrix);
    halfMatrixSet(1, gCameraMatrix);
    switch (gCommandNow) {
    case EFC_ERASE:
        gCommandTime += gFrames;
        gSplitAt = gCommandTime * gOldFormHeight / gCommandFrames;
        halfHiddenSet(0, 1);
        halfHiddenSet(1, 0);
        actorClearFlags((Actor *)gCasterActors[0], ACTOR_HIDDEN);
        gActorCamera = gCameraMatrix;
        actorSetMotionSpeed((Actor *)gCasterActors[0], 0);
        actorUpdateMotion((Actor *)gCasterActors[0]);
        t = gOldFormHeight;
        gParentMatrix = 0;
        splitHeightSet(gSplitAt - t);
        splitActorDraw((Actor *)gCasterActors[0], gOt);
        sparkParts((Actor *)gCasterActors[0], 0);
        actorSetFlags((Actor *)gCasterActors[0], ACTOR_HIDDEN);
        break;
    case EFC_APPEAR:
        gCommandTime += gFrames;
        gSplitAt = gCommandTime * gNewFormHeight / gCommandFrames;
        halfHiddenSet(0, 1);
        halfHiddenSet(1, 0);
        actorSetFlags((Actor *)gCasterActors[0], ACTOR_HIDDEN);
        gActorCamera = gCameraMatrix;
        actorSetMotionSpeed(gNewForm.q, 0);
        actorUpdateMotion(gNewForm.q);
        gParentMatrix = 0;
        splitHeightSet(100 - gSplitAt);
        splitActorDraw(gNewForm.q, gOt);
        splitHeightSet(-gSplitAt);
        sparkParts(gNewForm.q, 1);
        break;
    }
}

void programEnd(void) {
    gOldMostVerts = gMostVerts;
    toolsRemoveCommands(gEffectCommands);
}
