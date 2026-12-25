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
} FaceFT3;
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
} PolyGT3;
typedef struct {
    s32 col, col2;
    u32 b, a;
} FaceFT4;
typedef struct {
    u8 addr[3];
    u8 len;
    CVECTOR c0;
    s32 xy0;
    u8 u0, v0;
    u16 clut;
    CVECTOR c1;
    s32 xy1;
    u8 u1, v1;
    u16 tpage;
    CVECTOR c2;
    s32 xy2;
    u8 u2, v2;
    u16 pad26;
    CVECTOR c3;
    s32 xy3;
    u8 u3, v3;
    u16 pad32;
} PolyGT4;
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
} UvPair;
typedef struct {
    SVECTOR pos;
    SVECTOR pos2;
    s32 dx, dy, dz, pad1C;
    UvPair uv;
    u16 attr, clut;
    s32 timer, delay;
} Spark2;
typedef struct {
    s32 count, first;     /* parts; where the first begins */
} ImageFile;
typedef struct {
    Actor *q;
} FormActor;
typedef struct {
    s32 number, step;
    ImageFile *data;             /* 0x08 */
} FormLoad;
typedef struct {
    s32 v[8];
} MatrixWords;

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
extern MatrixWords gIdentity;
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
extern CVECTOR gEdgeNormals[4];
extern u16 gEdgeUvs[8];
extern SVECTOR *gCutVerts[2][5];
extern CVECTOR *gHalfNormals[2][5]; /* and their normals, */
extern u16 gHalfUvs[2][5]; /* places in the texture */
extern u16 gEdgeUvA;
extern Actor *gCasterActors[];
extern BattleChar *gWho; /* the character being worked on */
extern Ground *gGround;
extern s32 gOldFormHeight;
extern s32 gNewFormHeight;
extern FormActor gNewForm;
extern ImageFile *gNewFormFile;
void newFormLoad(s32);
void programFrame(void);

void halfMatrixSet(s32 n, MATRIX *src);
void halfHiddenSet(s32 half, s32 hidden);
void splitHeightSet(s32 height);
void splitActorDraw(Actor *actor, u32 *ot);
void drawParts(Actor *actor, u32 *ot);
void drawTris(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT3 *faces);
void drawTri(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, u32 uv01, u16 uv2);
void drawQuads(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT4 *faces);
void drawQuad(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, SVECTOR *vert3, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, CVECTOR *normal3, u32 uv01, u32 uv23);
s32 edgeCut(SVECTOR *end0, SVECTOR *end1, s8 *normal0, s8 *normal1, u16 uv0, u16 uv1, s32 y, SVECTOR *outPoint, s8 *outNormal, u16 *outUv);
s32 splitDrawTri(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, u32 uv01, u16 uv2);
s32 splitDrawQuad(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, SVECTOR *vert3, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, CVECTOR *normal3, u32 uv01, u32 uv23);
void sparkParts(Actor *actor, s32 backwards);
void sparkTris(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT3 *faces);
void sparkQuads(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT4 *faces);
s32 sparkTri(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, u32 uv01, u16 uv2);
s32 sparkQuad(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, SVECTOR *vert3, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, CVECTOR *normal3, u32 uv01, u32 uv23);
void rotatePoint(SVECTOR *point, SVECTOR *center, s16 angle, s16 axis);
void sparkTask(Spark *spark);
s32 sparkMake(void);
void newFormFree(void);
void commandErase(EffectMsg *arg);
void commandAppear(EffectMsg *arg);
void commandFree();
void commandChange();
void newFormLoadTask(FormLoad *load);
void programStart(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_ERASE/EFC_APPEAR/EFC_FREE/EFC_CHANGE run the
 * effects, others go to the default handler. Modes 0, EFC_ERASE, EFC_APPEAR, EFC_FREE, EFC_CHANGE, 1 return `ret`
 * unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_ERASE:
        commandErase(msg);
        break;
    case EFC_APPEAR:
        commandAppear(msg);
        break;
    case EFC_FREE:
        commandFree(msg);
        break;
    case EFC_CHANGE:
        commandChange(msg);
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

/* Store a 32-byte record in slot N. */
void halfMatrixSet(s32 n, MATRIX *src) {
    gHalfMatrices[n] = *src;
}

/* Hide (1) or show (0) the half n of the cut model. */
void halfHiddenSet(s32 half, s32 hidden) {
    *(half + (gHalfHidden)) = hidden;
    half = (half * 2) * 2;
}

/* The height at which the model is cut in two. */
void splitHeightSet(s32 height) {
    gSplitHeight = height;
}

/* Per-frame update of the effect object: refresh its model and matrices, load the camera
 * matrix into the GTE, draw, and publish the object's position (in whole units). */
void splitActorDraw(Actor *actor, u32 *ot) {
    SVECTOR turn;
    SVECTOR b;
    VECTOR place;
    VECTOR zero;

    turn = gSplitNoTurn;
    memset(&b, 0, sizeof(b));
    place = gSplitNoPlace;
    memset(&zero, 0, sizeof(zero));
    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    actorGetBox(actor, &actor->min, &actor->max);
    shadowDraw(actor, ot);
    actorSkin(actor, gVertBuffer, gDepthBuffer);
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    drawParts(actor, ot);
    gSplitPlace.vx = actor->pos.vx >> 12;
    gSplitPlace.vy = actor->pos.vy >> 12;
    gSplitPlace.vz = actor->pos.vz >> 12;
}

/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void drawParts(Actor *actor, u32 *ot) {
    struct { s16 type; s16 a; s32 b; } *p;
    SVECTOR *verts, *normals;
    s32 nparts;
    s32 i, j, n;
    u8 code;

    gMeshOt = ot;
    gPartNumber = 0;
    verts = gVertBuffer;
    nparts = *actor->model->meshes;
    normals = gDepthBuffer;
    for (i = 0; i < nparts; i++) {
        gMeshColor = actor->colors[i];
        gMeshColor.r = gMeshColor.r * actor->color.r / 128;
        gMeshColor.g = gMeshColor.g * actor->color.g / 128;
        gMeshColor.b = gMeshColor.b * actor->color.b / 128;
        gMeshClut = actor->clut;
        gMeshTPage = actor->tpage & 0xFF9F;
        code = gMeshColor.cd;
        gMeshTPage |= (code & 0xC) << 3;
        if (actor->flags & 2) {
            gMeshColor.cd |= 2;
        }
        if (actor->flags & 0x100) {
            gMeshColor.cd |= 1;
        }
        if (actor->flags & 0x20) {
            gMeshColor.cd |= 0x20;
        }
        if (actor->flags & 0x40) {
            gMeshColor.cd |= 0x40;
        }
        if (actor->flags & 0x80) {
            gMeshColor.cd |= 0x80;
        }
        actorMeshPrims(actor, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(gMeshColor.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    drawTris(verts, normals, p->a, (FaceFT3 *)p->b);
                    break;
                case 0x2C:
                    drawQuads(verts, normals, p->a, (FaceFT4 *)p->b);
                    break;
                }
            }
            p++;
        }
    }
}

/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void drawTris(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT3 *faces) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2;
    CVECTOR normal0, normal1, normal2;
    SVECTOR *vert;
    s32 pos;
    SVECTOR *slot0, *slot1, *slot2;
    s32 n;
    u32 word0, word1;
    s32 k, col;
    s16 offset0, offset1, offset2;
    u16 tex, cur;
    u16 clutAdd, tpageAdd;
    s16 index0, index1, index2;

    pos = 0;
    n = count;
    gPolyNumber = 0;
    word1 = faces[0].b;
    word0 = faces[0].a;
    index2 = word0 >> 16;
    tex = word0;
    clutAdd = word1 & 1;
    tpageAdd = (word1 >> 16) & 1;
    index0 = (s16)word1 >> 1;
    index1 = (s16)(word1 >> 16) >> 1;
    while (n != 0) {
        gMeshClutAdd = clutAdd;
        gMeshTPageAdd = tpageAdd;
        cur = tex;
        gPolyNumber++;
        if (index0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + (index0)) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index0);
            vert->pad = index0;
            v0 = *vert;
        }
        if (index1 < 0) {
            k = index1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index1);
            vert->pad = index1;
            v1 = *vert;
        }
        if (index2 < 0) {
            k = index2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index2);
            vert->pad = index2;
            v2 = *vert;
        }
        if (n >= 2) {
            word1 = faces[1].b;
            word0 = faces[1].a;
            index2 = word0 >> 16;
            tex = word0;
            clutAdd = word1 & 1;
            tpageAdd = (word1 >> 16) & 1;
            index0 = (s16)word1 >> 1;
            index1 = (s16)(word1 >> 16) >> 1;
        }
        slot0 = (SVECTOR *)((u8 *)cache + (pos & 0xF8));
        slot1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        slot2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *slot0 = v0;
        *slot1 = v1;
        *slot2 = v2;
        offset0 = v0.pad;
        col = faces->col;
        offset1 = v1.pad;
        offset2 = v2.pad;
        normal0 = *(CVECTOR *)((u8 *)normals + (offset0 >> 1));
        normal1 = *(CVECTOR *)((u8 *)normals + (offset1 >> 1));
        normal2 = *(CVECTOR *)((u8 *)normals + (offset2 >> 1));
        splitDrawTri(&v0, &v1, &v2, &normal0, &normal1, &normal2, col, cur);
        faces++;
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
void drawTri(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, u32 uv01, u16 uv2) {
    s32 depths[4];
    s32 flag;
    s32 otz;
    PolyGT3 *poly;

    gte_ldv3(vert0, vert1, vert2);
    gte_rtpt();
    gte_stflg(&flag);
    gte_nclip();
    gte_stopz(&otz);
    if (otz <= 0 || flag < 0) {
        return;
    }
    if ((u8 *)((PolyGT3 *)gPacket + 2) > gPacketEnd) {
        return;
    }
    poly = (PolyGT3 *)gPacket;
    gPacket = (u8 *)(poly + 1);
    gte_stopz(&otz);
    gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
    if (gMeshColor.cd & 0x10) {
        gte_stsz3c(depths);
        otz = depths[0];
        if (otz < depths[1]) {
            otz = depths[1];
        }
        if (otz < depths[2]) {
            otz = depths[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3();
        gte_stotz(&otz);
    }
    otz >>= gDepthShift;
    poly->c0 = gMeshColor;
    poly->c1 = gMeshColor;
    poly->c2 = gMeshColor;
    poly->len = 9;
    poly->c0.cd = 0x34;
    if (gMeshColor.cd & 2) {
        SetSemiTrans(poly, 1);
    } else {
        SetSemiTrans(poly, 0);
    }
    *(u32 *)&poly->u0 = (uv01 & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
    *(u32 *)&poly->u1 = (uv01 >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
    *(u16 *)&poly->u2 = uv2;
    if (gMeshColor.cd & 0x60) {
        poly->u0 = ((s8)normal0->r >> 1) + 0x40;
        poly->v0 = ((s8)normal0->g >> 1) - 0x40;
        poly->u1 = ((s8)normal1->r >> 1) + 0x40;
        poly->v1 = ((s8)normal1->g >> 1) - 0x40;
        poly->u2 = ((s8)normal2->r >> 1) + 0x40;
        poly->v2 = ((s8)normal2->g >> 1) - 0x40;
        if (!(gMeshColor.cd & 0x80)) {
            poly->tpage = ((gMeshColor.cd & 0xC) << 3) | 0x95;
            poly->clut = 0x3BC0;
        }
        if (gMeshColor.cd & 0x40) {
            SetSemiTrans(poly, 1);
            AddPrim(&gMeshOt[otz], poly);
            poly = (PolyGT3 *)gPacket;
            gPacket = (u8 *)(poly + 1);
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            poly->c0 = gMeshColor;
            poly->c1 = gMeshColor;
            poly->c2 = gMeshColor;
            poly->len = 9;
            poly->c0.cd = 0x34;
            if (gMeshColor.cd & 2) {
                SetSemiTrans(poly, 1);
            } else {
                SetSemiTrans(poly, 0);
            }
            *(u32 *)&poly->u0 = (uv01 & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
            *(u32 *)&poly->u1 = (uv01 >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
            *(u16 *)&poly->u2 = uv2;
        }
    }
    AddPrim(&gMeshOt[otz], poly);
}

/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void drawQuads(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT4 *faces) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2, v3;
    CVECTOR normal0, normal1, normal2, normal3;
    SVECTOR *vert;
    SVECTOR *slot0, *slot1, *slot2, *slot3;
    s32 pos, n, k, col, col2;
    u32 word0, word1;
    u16 clutAdd, tpageAdd;
    s16 next0, next1, next2, next3, index0, index1, index2, index3;

    pos = 0;
    n = count;
    word1 = faces[0].b;
    word0 = faces[0].a;
    next2 = word0;
    next3 = word0 >> 16;
    clutAdd = word1 & 1;
    tpageAdd = (word1 >> 16) & 1;
    next0 = (s16)word1 >> 1;
    next1 = (s16)(word1 >> 16) >> 1;
    while (n != 0) {
        index0 = next0;
        index1 = next1;
        index2 = next2;
        index3 = next3;
        gMeshClutAdd = clutAdd;
        gMeshTPageAdd = tpageAdd;
        if (index0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + index0) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index0);
            vert->pad = index0;
            v0 = *vert;
        }
        if (index1 < 0) {
            k = index1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index1);
            vert->pad = index1;
            v1 = *vert;
        }
        if (index2 < 0) {
            k = index2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index2);
            vert->pad = index2;
            v2 = *vert;
        }
        if (index3 < 0) {
            k = index3 + 24;
            v3 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index3);
            vert->pad = index3;
            v3 = *vert;
        }
        if (n >= 2) {
            word1 = faces[1].b;
            word0 = faces[1].a;
            next2 = word0;
            next3 = word0 >> 16;
            clutAdd = word1 & 1;
            tpageAdd = (word1 >> 16) & 1;
            next0 = (s16)word1 >> 1;
            next1 = (s16)(word1 >> 16) >> 1;
        }
        slot0 = (SVECTOR *)((u8 *)cache + ((pos) & 0xF8));
        slot1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        slot2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        slot3 = (SVECTOR *)((u8 *)cache + ((pos + 24) & 0xF8));
        *slot0 = v0;
        *slot1 = v1;
        *slot2 = v2;
        *slot3 = v3;
        pos += 32;
        n--;
        col2 = faces->col2;
        index0 = v0.pad;
        index1 = v1.pad;
        index2 = v2.pad;
        index3 = v3.pad;
        col = faces->col;
        normal0 = *(CVECTOR *)((u8 *)normals + (index0 >> 1));
        normal1 = *(CVECTOR *)((u8 *)normals + (index1 >> 1));
        normal2 = *(CVECTOR *)((u8 *)normals + (index2 >> 1));
        normal3 = *(CVECTOR *)((u8 *)normals + (index3 >> 1));
        splitDrawQuad(&v0, &v1, &v2, &v3, &normal0, &normal1, &normal2, &normal3, col, col2);
        faces++;
    }
}

#define gte_stsxy3c(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")

/* Draws a textured, gouraud-shaded quad (two GT4 prims when the draw flags ask for an extra
   environment-mapped pass, with UVs taken from the vertex normals). */
void drawQuad(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, SVECTOR *vert3, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2,
                   CVECTOR *normal3, u32 uv01, u32 uv23) {
    s32 sxy[3];
    s32 depths[3];
    s32 flg;
    s32 otz;
    PolyGT4 *prim;
    u32 uvTpage;

    gte_ldv3(vert0, vert1, vert2);
    gte_rtpt();
    gte_stflg(&flg);
    gte_nclip();
    gte_stopz(&otz);
    gte_stsxy3c(sxy);
    gte_ldv0(vert3);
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
    prim->xy1 = sxy[1];
    prim->xy2 = sxy[2];
    gte_stsxy(&prim->xy3);
    if (gMeshColor.cd & 0x10) {
        gte_stsz3c(depths);
        otz = depths[0];
        if (depths[1] < otz) {
            otz = depths[1];
        }
        if (otz > depths[2]) {
            otz = depths[2];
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
    *(u32 *)&prim->u0 = (uv01 & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
    uvTpage = (uv01 >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
    *(u16 *)&prim->u3 = uv23 >> 16;
    *(u16 *)&prim->u2 = uv23;
    *(u32 *)&prim->u1 = uvTpage;
    if (gMeshColor.cd & 0x60) {
        prim->u0 = ((s8)normal0->r >> 1) + 0x40;
        prim->v0 = ((s8)normal0->g >> 1) - 0x40;
        prim->u1 = ((s8)normal1->r >> 1) + 0x40;
        prim->v1 = ((s8)normal1->g >> 1) - 0x40;
        prim->u2 = ((s8)normal2->r >> 1) + 0x40;
        prim->v2 = ((s8)normal2->g >> 1) - 0x40;
        prim->u3 = ((s8)normal3->r >> 1) + 0x40;
        prim->v3 = ((s8)normal3->g >> 1) - 0x40;
        if (!(gMeshColor.cd & 0x80)) {
            prim->tpage = ((gMeshColor.cd & 0xC) << 3) | 0x95;
            prim->clut = 0x3BC0;
        }
        if (gMeshColor.cd & 0x40) {
            SetSemiTrans(prim, 1);
            AddPrim(gMeshOt + otz, prim);
            prim = (PolyGT4 *)gPacket;
            gPacket = (u8 *)(prim + 1);
            *(s32 *)((u8 *)prim + 0x8) = sxy[0];
            prim->xy1 = sxy[1];
            prim->xy2 = sxy[2];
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
            *(u32 *)&prim->u0 = (uv01 & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
            uvTpage = (uv01 >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
            *(u16 *)&prim->u3 = uv23 >> 16;
            *(u16 *)&prim->u2 = uv23;
            *(u32 *)&prim->u1 = uvTpage;
        }
    }
    AddPrim(gMeshOt + otz, prim);
}

/* Clips edge end0-end1 at height y: if the edge crosses y, interpolates the point, its normal and its
   texture coordinates there and returns 1; otherwise returns 0. The height != 0 test is redundant
   (equal heights already returned), as in the original. */
s32 edgeCut(SVECTOR *end0, SVECTOR *end1, s8 *normal0, s8 *normal1, u16 uv0, u16 uv1, s32 y,
                  SVECTOR *outPoint, s8 *outNormal, u16 *outUv) {
    s32 height;
    s16 dy;
    s32 part0, part1;
    u8 u0, u1, v0, v1;
    u8 u, v;

    if (end0->vy < y && end1->vy < y) {
        return 0;
    }
    if (end0->vy > y && end1->vy > y) {
        return 0;
    }
    if (end0->vy == end1->vy) {
        return 0;
    }
    height = end1->vy - end0->vy;
    dy = y - end0->vy;
    if (height != 0) {
        part0 = (dy << 12) / height;
        u0 = uv0 >> 8;
        u1 = uv1 >> 8;
        v0 = uv0;
        v1 = uv1;
        part0 = 0x1000 - part0;
        part1 = 0x1000 - part0;
        LoadAverageShort12(end0, end1, part0, part1, outPoint);
        u = ((u32)u0 * part0 + (u32)u1 * part1) >> 12;
        outNormal[0] = (normal0[0] * part0 + normal1[0] * part1) >> 12;
        v = ((u32)v0 * part0 + (u32)v1 * part1) >> 12;
        outNormal[1] = (normal0[1] * part0 + normal1[1] * part1) >> 12;
        outNormal[2] = (normal0[2] * part0 + normal1[2] * part1) >> 12;
    }
    *outUv = (u << 8) | v;
    return 1;
}

/* How many corners the half that is being filled has. */
#define HALF_COUNT gHalfCounts[gCutSide]

/* One edge of a polygon, from pa to pb: put corner pa into the half being filled; if the edge crosses the split
 * height, the crossing point ends this half and begins the other one. */
#define SPLIT_EDGE(pa, pb, ca, cb, uva, uvb) \
    gEdgeUvA = uva; \
    gCutVerts[gCutSide][HALF_COUNT] = pa; \
    gEdgeUvB = uvb; \
    gHalfNormals[gCutSide][HALF_COUNT] = ca; \
    gHalfUvs[gCutSide][HALF_COUNT] = uva; \
    HALF_COUNT++; \
    if (edgeCut(pa, pb, (s8 *)ca, (s8 *)cb, gEdgeUvA, gEdgeUvB, y, &gEdgePoints[gCutCount], (s8 *)&gEdgeNormals[gCutCount], &gEdgeUvs[gCutCount])) { \
        gCutVerts[gCutSide][HALF_COUNT] = &gEdgePoints[gCutCount]; \
        gHalfNormals[gCutSide][HALF_COUNT] = &gEdgeNormals[gCutCount]; \
        gHalfUvs[gCutSide][HALF_COUNT] = gEdgeUvs[gCutCount]; \
        HALF_COUNT++; \
        gCutSide = (gCutSide + 1) & 1; \
        gCutVerts[gCutSide][HALF_COUNT] = &gEdgePoints[gCutCount]; \
        gHalfNormals[gCutSide][HALF_COUNT] = &gEdgeNormals[gCutCount]; \
        gHalfUvs[gCutSide][HALF_COUNT] = gEdgeUvs[gCutCount]; \
        gCutCount++; \
        HALF_COUNT++; \
    }

/* Draw a triangle that may straddle the split height, each part with its own matrix. */
s32 splitDrawTri(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, u32 uv01, u16 uv2) {
    s32 y, i, side;
    u32 uv0, uv1;
    u16 uvs;

    gCutSide = 0;
    gHalfCounts[1] = 0;
    y = gSplitHeight;
    gHalfCounts[0] = 0;
    gCutCount = 0;
    if (y >= vert0->vy && y >= vert1->vy && y >= vert2->vy) {
        SetRotMatrix(&gHalfMatrices[0]);
        SetTransMatrix(&gHalfMatrices[0]);
        if (gHalfHidden[0] == 0) {
            drawTri(vert0, vert1, vert2, normal0, normal1, normal2, uv01, uv2);
        }
        return 1;
    }
    if (y < vert0->vy && y < vert1->vy && y < vert2->vy) {
        SetRotMatrix(&gHalfMatrices[1]);
        SetTransMatrix(&gHalfMatrices[1]);
        if (gHalfHidden[1] == 0) {
            drawTri(vert0, vert1, vert2, normal0, normal1, normal2, uv01, uv2);
        }
        return 2;
    }
    SPLIT_EDGE(vert0, vert1, normal0, normal1, uv01, uv01 >> 16);
    SPLIT_EDGE(vert1, vert2, normal1, normal2, uv01 >> 16, uv2);
    SPLIT_EDGE(vert2, vert0, normal2, normal0, uv2, uv01);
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
                drawTri(gCutVerts[i][0], gCutVerts[i][1], gCutVerts[i][2], gHalfNormals[i][0], gHalfNormals[i][1], gHalfNormals[i][2], uv0, uvs);
            } else {
                uv0 = gHalfUvs[i][0] | (gHalfUvs[i][1] << 16);
                uv1 = gHalfUvs[i][3] | (gHalfUvs[i][2] << 16);
                drawQuad(gCutVerts[i][0], gCutVerts[i][1], gCutVerts[i][3], gCutVerts[i][2], gHalfNormals[i][0], gHalfNormals[i][1], gHalfNormals[i][3], gHalfNormals[i][2], uv0, uv1);
            }
        }
    }
}

/* Draw a quad that may straddle the split height, each part with its own matrix. */
s32 splitDrawQuad(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, SVECTOR *vert3, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, CVECTOR *normal3, u32 uv01, u32 uv23) {
    s32 y, i, side;
    u32 uv0, uv1;
    u16 uvs;

    gCutSide = 0;
    gHalfCounts[1] = 0;
    y = gSplitHeight;
    gHalfCounts[0] = 0;
    gCutCount = 0;
    if (y >= vert0->vy && y >= vert1->vy && y >= vert2->vy && y >= vert3->vy) {
        SetRotMatrix(&gHalfMatrices[0]);
        SetTransMatrix(&gHalfMatrices[0]);
        if (gHalfHidden[0] == 0) {
            drawQuad(vert0, vert1, vert2, vert3, normal0, normal1, normal2, normal3, uv01, uv23);
        }
        return 1;
    }
    if (y < vert0->vy && y < vert1->vy && y < vert2->vy && y < vert3->vy) {
        SetRotMatrix(&gHalfMatrices[1]);
        SetTransMatrix(&gHalfMatrices[1]);
        if (gHalfHidden[1] == 0) {
            drawQuad(vert0, vert1, vert2, vert3, normal0, normal1, normal2, normal3, uv01, uv23);
        }
        return 2;
    }
    SPLIT_EDGE(vert0, vert1, normal0, normal1, uv01, uv01 >> 16);
    SPLIT_EDGE(vert1, vert3, normal1, normal3, uv01 >> 16, uv23 >> 16);
    SPLIT_EDGE(vert3, vert2, normal3, normal2, uv23 >> 16, uv23);
    SPLIT_EDGE(vert2, vert0, normal2, normal0, uv23, uv01);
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
                drawTri(gCutVerts[i][0], gCutVerts[i][1], gCutVerts[i][2], gHalfNormals[i][0], gHalfNormals[i][1], gHalfNormals[i][2], uv0, uvs);
                break;
            case 4:
                uv0 = gHalfUvs[i][0] | (gHalfUvs[i][1] << 16);
                uv1 = gHalfUvs[i][3] | (gHalfUvs[i][2] << 16);
                drawQuad(gCutVerts[i][0], gCutVerts[i][1], gCutVerts[i][3], gCutVerts[i][2], gHalfNormals[i][0], gHalfNormals[i][1], gHalfNormals[i][3], gHalfNormals[i][2], uv0, uv1);
                break;
            case 5:
                uv0 = gHalfUvs[i][0] | (gHalfUvs[i][1] << 16);
                uvs = gHalfUvs[i][2];
                drawTri(gCutVerts[i][0], gCutVerts[i][1], gCutVerts[i][2], gHalfNormals[i][0], gHalfNormals[i][1], gHalfNormals[i][2], uv0, uvs);
                uv0 = gHalfUvs[i][0] | (gHalfUvs[i][2] << 16);
                uv1 = gHalfUvs[i][4] | (gHalfUvs[i][3] << 16);
                drawQuad(gCutVerts[i][0], gCutVerts[i][2], gCutVerts[i][4], gCutVerts[i][3], gHalfNormals[i][0], gHalfNormals[i][2], gHalfNormals[i][4], gHalfNormals[i][3], uv0, uv1);
                break;
            }
        }
    }
}

/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void sparkParts(Actor *actor, s32 backwards) {
    struct { s16 type; s16 a; s32 b; } *p;
    SVECTOR *verts, *normals;
    s32 nparts;
    s32 i, j, n;
    u8 code;

    gSparkArg = backwards;
    gPartNumber = 0;
    verts = gVertBuffer;
    nparts = *actor->model->meshes;
    normals = gDepthBuffer;
    for (i = 0; i < nparts; i++) {
        gMeshColor = actor->colors[i];
        gMeshColor.r = gMeshColor.r * actor->color.r / 128;
        gMeshColor.g = gMeshColor.g * actor->color.g / 128;
        gMeshColor.b = gMeshColor.b * actor->color.b / 128;
        gMeshClut = actor->clut;
        gMeshTPage = actor->tpage & 0xFF9F;
        code = gMeshColor.cd;
        gMeshColor.cd = code & 0xF2;
        gMeshTPage |= (code & 0xC) << 3;
        if (actor->flags & 2) {
            gMeshColor.cd |= 2;
        }
        if (actor->flags & 0x100) {
            gMeshColor.cd |= 1;
        }
        if (actor->flags & 0x20) {
            gMeshColor.cd |= 0x20;
        }
        if (actor->flags & 0x40) {
            gMeshColor.cd |= 0x40;
        }
        if (actor->flags & 0x80) {
            gMeshColor.cd |= 0x80;
        }
        actorMeshPrims(actor, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(gMeshColor.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    sparkTris(verts, normals, p->a, (FaceFT3 *)p->b);
                    break;
                case 0x2C:
                    sparkQuads(verts, normals, p->a, (FaceFT4 *)p->b);
                    break;
                }
            }
            p++;
        }
    }
}

/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void sparkTris(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT3 *faces) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2;
    CVECTOR normal0, normal1, normal2;
    SVECTOR *vert;
    s32 pos;
    SVECTOR *slot0, *slot1, *slot2;
    s32 n;
    u32 word0, word1;
    s32 k, col;
    s16 offset0, offset1, offset2;
    u16 tex, cur;
    u16 clutAdd, tpageAdd;
    s16 index0, index1, index2;

    pos = 0;
    n = count;
    gPolyNumber = 0;
    word1 = faces[0].b;
    word0 = faces[0].a;
    index2 = word0 >> 16;
    tex = word0;
    clutAdd = word1 & 1;
    tpageAdd = (word1 >> 16) & 1;
    index0 = (s16)word1 >> 1;
    index1 = (s16)(word1 >> 16) >> 1;
    while (n != 0) {
        gMeshClutAdd = clutAdd;
        gMeshTPageAdd = tpageAdd;
        cur = tex;
        gPolyNumber++;
        if (index0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + (index0)) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index0);
            vert->pad = index0;
            v0 = *vert;
        }
        if (index1 < 0) {
            k = index1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index1);
            vert->pad = index1;
            v1 = *vert;
        }
        if (index2 < 0) {
            k = index2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index2);
            vert->pad = index2;
            v2 = *vert;
        }
        if (n >= 2) {
            word1 = faces[1].b;
            word0 = faces[1].a;
            index2 = word0 >> 16;
            tex = word0;
            clutAdd = word1 & 1;
            tpageAdd = (word1 >> 16) & 1;
            index0 = (s16)word1 >> 1;
            index1 = (s16)(word1 >> 16) >> 1;
        }
        slot0 = (SVECTOR *)((u8 *)cache + (pos & 0xF8));
        slot1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        slot2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *slot0 = v0;
        *slot1 = v1;
        *slot2 = v2;
        offset0 = v0.pad;
        col = faces->col;
        offset1 = v1.pad;
        offset2 = v2.pad;
        normal0 = *(CVECTOR *)((u8 *)normals + (offset0 >> 1));
        normal1 = *(CVECTOR *)((u8 *)normals + (offset1 >> 1));
        normal2 = *(CVECTOR *)((u8 *)normals + (offset2 >> 1));
        sparkTri(&v0, &v1, &v2, &normal0, &normal1, &normal2, col, cur);
        faces++;
    }
}

/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void sparkQuads(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT4 *faces) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2, v3;
    CVECTOR normal0, normal1, normal2, normal3;
    SVECTOR *vert;
    SVECTOR *slot0, *slot1, *slot2, *slot3;
    s32 pos, n, k, col, col2;
    u32 word0, word1;
    u16 clutAdd, tpageAdd;
    s16 next0, next1, next2, next3, index0, index1, index2, index3;

    pos = 0;
    n = count;
    word1 = faces[0].b;
    word0 = faces[0].a;
    next2 = word0;
    next3 = word0 >> 16;
    clutAdd = word1 & 1;
    tpageAdd = (word1 >> 16) & 1;
    next0 = (s16)word1 >> 1;
    next1 = (s16)(word1 >> 16) >> 1;
    while (n != 0) {
        index0 = next0;
        index1 = next1;
        index2 = next2;
        index3 = next3;
        gMeshClutAdd = clutAdd;
        gMeshTPageAdd = tpageAdd;
        if (index0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + index0) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index0);
            vert->pad = index0;
            v0 = *vert;
        }
        if (index1 < 0) {
            k = index1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index1);
            vert->pad = index1;
            v1 = *vert;
        }
        if (index2 < 0) {
            k = index2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index2);
            vert->pad = index2;
            v2 = *vert;
        }
        if (index3 < 0) {
            k = index3 + 24;
            v3 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index3);
            vert->pad = index3;
            v3 = *vert;
        }
        if (n >= 2) {
            word1 = faces[1].b;
            word0 = faces[1].a;
            next2 = word0;
            next3 = word0 >> 16;
            clutAdd = word1 & 1;
            tpageAdd = (word1 >> 16) & 1;
            next0 = (s16)word1 >> 1;
            next1 = (s16)(word1 >> 16) >> 1;
        }
        slot0 = (SVECTOR *)((u8 *)cache + ((pos) & 0xF8));
        slot1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        slot2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        slot3 = (SVECTOR *)((u8 *)cache + ((pos + 24) & 0xF8));
        *slot0 = v0;
        *slot1 = v1;
        *slot2 = v2;
        *slot3 = v3;
        pos += 32;
        n--;
        col2 = faces->col2;
        index0 = v0.pad;
        index1 = v1.pad;
        index2 = v2.pad;
        index3 = v3.pad;
        col = faces->col;
        normal0 = *(CVECTOR *)((u8 *)normals + (index0 >> 1));
        normal1 = *(CVECTOR *)((u8 *)normals + (index1 >> 1));
        normal2 = *(CVECTOR *)((u8 *)normals + (index2 >> 1));
        normal3 = *(CVECTOR *)((u8 *)normals + (index3 >> 1));
        sparkQuad(&v0, &v1, &v2, &v3, &normal0, &normal1, &normal2, &normal3, col, col2);
        faces++;
    }
}

/* The same for the sparks, which do not need the color of a corner. */
#define SPARK_EDGE(pa, pb, ca, cb, uva, uvb) \
    gEdgeUvA = uva; \
    gCutVerts[gCutSide][HALF_COUNT] = pa; \
    gEdgeUvB = uvb; \
    gHalfUvs[gCutSide][HALF_COUNT] = uva; \
    HALF_COUNT++; \
    if (edgeCut(pa, pb, (s8 *)ca, (s8 *)cb, gEdgeUvA, gEdgeUvB, y, &gEdgePoints[gCutCount], (s8 *)&gEdgeNormals[gCutCount], &gEdgeUvs[gCutCount])) { \
        gCutVerts[gCutSide][HALF_COUNT] = &gEdgePoints[gCutCount]; \
        gHalfNormals[gCutSide][HALF_COUNT] = &gEdgeNormals[gCutCount]; \
        gHalfUvs[gCutSide][HALF_COUNT] = gEdgeUvs[gCutCount]; \
        HALF_COUNT++; \
        gCutSide = (gCutSide + 1) & 1; \
        gCutVerts[gCutSide][HALF_COUNT] = &gEdgePoints[gCutCount]; \
        gHalfNormals[gCutSide][HALF_COUNT] = &gEdgeNormals[gCutCount]; \
        gHalfUvs[gCutSide][HALF_COUNT] = gEdgeUvs[gCutCount]; \
        gCutCount++; \
        HALF_COUNT++; \
    }

/* Triangle version of sparkQuad: split at height gSplitHeight into the polygons above and below. */
s32 sparkTri(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, u32 uv01, u16 uv2) {
    s32 y;

    gCutSide = 0;
    gHalfCounts[1] = 0;
    y = gSplitHeight;
    gHalfCounts[0] = 0;
    gCutCount = 0;
    if (y >= vert0->vy && y >= vert1->vy && y >= vert2->vy) {
        return 1;
    }
    if (y < vert0->vy && y < vert1->vy && y < vert2->vy) {
        return 2;
    }
    SPARK_EDGE(vert0, vert1, normal0, normal1, uv01, uv01 >> 16);
    SPARK_EDGE(vert1, vert2, normal1, normal2, uv01 >> 16, uv2);
    SPARK_EDGE(vert2, vert0, normal2, normal0, uv2, uv01);
    return sparkMake();
}

/* Splits quad vert0 vert1 vert3 vert2 at height gSplitHeight into the polygons above and below it (two vertex
 * lists, switching list at each crossing). Returns 1 if the quad is wholly at or above the line, 2 if wholly
 * below. */
s32 sparkQuad(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, SVECTOR *vert3, CVECTOR *normal0, CVECTOR *normal1,
                  CVECTOR *normal2, CVECTOR *normal3, u32 uv01, u32 uv23) {
    s32 y;

    gCutSide = 0;
    gHalfCounts[1] = 0;
    y = gSplitHeight;
    gHalfCounts[0] = 0;
    gCutCount = 0;
    if (y >= vert0->vy && y >= vert1->vy && y >= vert2->vy && y >= vert3->vy) {
        return 1;
    }
    if (y < vert0->vy && y < vert1->vy && y < vert2->vy && y < vert3->vy) {
        return 2;
    }
    SPARK_EDGE(vert0, vert1, normal0, normal1, uv01, uv01 >> 16);
    SPARK_EDGE(vert1, vert3, normal1, normal3, uv01 >> 16, uv23 >> 16);
    SPARK_EDGE(vert3, vert2, normal3, normal2, uv23 >> 16, uv23);
    SPARK_EDGE(vert2, vert0, normal2, normal0, uv23, uv01);
    return sparkMake();
}

/* Rotate a point about center by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void rotatePoint(SVECTOR *point, SVECTOR *center, s16 angle, s16 axis) {
    SVECTOR delta;

    delta.vx = point->vx - center->vx;
    delta.vy = point->vy - center->vy;
    delta.vz = point->vz - center->vz;
    switch (axis) {
    case 0:
        point->vy = (delta.vy * rcos(angle) - delta.vz * rsin(angle)) >> 12;
        point->vz = (delta.vy * rsin(angle) + delta.vz * rcos(angle)) >> 12;
        point->vx = delta.vx;
        break;
    case 1:
        point->vx = (delta.vz * rsin(angle) + delta.vx * rcos(angle)) >> 12;
        point->vz = (delta.vz * rcos(angle) - delta.vx * rsin(angle)) >> 12;
        point->vy = delta.vy;
        break;
    case 2:
        point->vx = (delta.vx * rcos(angle) - delta.vy * rsin(angle)) >> 12;
        point->vy = (delta.vx * rsin(angle) + delta.vy * rcos(angle)) >> 12;
        point->vz = delta.vz;
        break;
    }
    point->vx += center->vx;
    point->vy += center->vy;
    point->vz += center->vz;
}

#define gte_stsxy3_ft3(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")

/* Spark update and draw: steps the timer (forwards or backwards; the spark ends at either end),
   bends a small triangle around the segment midpoint, moves it along its velocity and draws it
   as a textured triangle that darkens with time. */
void sparkTask(Spark *spark) {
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
        if (--spark->t < 0) {
            taskFree(spark);
        }
    } else if (++spark->t >= spark->tmax) {
        taskFree(spark);
    }
    ang = (spark->t << 24) >> 16;
    mid.vx = (spark->p0.vx + spark->p1.vx) >> 1;
    mid.vy = (spark->p0.vy + spark->p1.vy) >> 1;
    mid.vz = (spark->p0.vz + spark->p1.vz) >> 1;
    v0 = spark->p0;
    v1 = spark->p1;
    v2.vx = v0.vx + 5;
    v2.vy = v0.vy + 5;
    v2.vz = v0.vz + 5;
    rotatePoint(&v0, &mid, ang, 2);
    rotatePoint(&v1, &mid, ang, 2);
    rotatePoint(&v2, &mid, ang, 2);
    v0.vx += spark->vel[0] * spark->t;
    v0.vy += spark->vel[1] * spark->t;
    v0.vz += spark->vel[2] * spark->t;
    v1.vx += spark->vel[0] * spark->t;
    v1.vy += spark->vel[1] * spark->t;
    v1.vz += spark->vel[2] * spark->t;
    v2.vx += spark->vel[0] * spark->t;
    v2.vy += spark->vel[1] * spark->t;
    v2.vz += spark->vel[2] * spark->t;
    col = -0x70 - spark->t * 14;
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    prim = (PolyFT3 *)gPacket;
    gPacket = (u8 *)(prim + 1);
    gte_ldv3(&v0, &v1, &v2);
    gte_rtpt();
    gte_stsxy3_ft3(prim);
    gte_avsz3();
    gte_stotz(&otz);
    prim->tpage = spark->tpage;
    prim->clut = spark->clut;
    prim->uv0 = spark->uv0;
    prim->uv1 = spark->uv1;
    *(u16 *)((u8 *)prim + 0x1C) = spark->uv1;
    otz >>= gDepthShift;
    prim->len = 7;
    prim->r0 = col;
    prim->g0 = col;
    prim->b0 = col;
    prim->code = 0x24;
    SetSemiTrans(prim, 1);
    AddPrim(gOt + otz, prim);
}

/* Spawn one spark task (once the effect is past stage 1) with a random X/Z drift. */
s32 sparkMake(void) {
    Spark2 *spark;

    if (gCutCount >= 2) {
        spark = taskAlloc(0x30, sparkTask);
        if (spark != NULL) {
            spark->timer = 0;
            spark->pos = gEdgePoints[0];
            spark->pos2 = gEdgePoints[1];
            spark->uv.a = (*(UvPair *)gEdgeUvs).a;
            spark->uv.b = (*(UvPair *)gEdgeUvs).b;
            spark->attr = (gMeshTPage & 0xFF9F) | 0x20;
            spark->clut = gMeshClut;
            spark->dx = (rand() % 3 - 1) * 3;
            spark->dy = -1;
            spark->dz = (rand() % 3 - 1) * 3;
            if (gSparkArg != 0) {
                spark->timer = 10;
                spark->delay = 0;
            } else {
                spark->timer = 0;
                spark->delay = 10;
            }
        }
    }
}

/* Load the new form at once. Never used, newFormLoadTask does it in the background. */
void newFormLoad(s32 number) {
    Actor **form;
    s32 v[4];
    s32 file;
    ImageFile *data;
    fileSetDirectory(0xE);
    file = number << 1;
    file += number;
    file += 2;
    data = memAlloc(fileSize(file), 1, 6);
    fileLoad(file, data, 0);
    filesWait(0);
    if (number >= 0x40) {
        imagesLoad(data, 1, 0x1C0, 0x100, 1, 0x100, 0xEA);
    } else {
        imagesLoad((ImageFile *) (data->first + ((s32) data)), 1, 0x1C0, 0x100, 1, 0x100, 0xEA);
    }
    memFree(data);
    file = number << 1;
    file += number;
    file += 3;
    gNewFormFile = memAlloc(fileSize(file), 1, 6);
    fileLoad(file, gNewFormFile, 0);
    filesWait(0);
    actorFileToPointers(gNewFormFile);
    form = &gNewForm.q;
    actorSetTexture(gNewForm.q = actorCreate(gNewFormFile, 1), 1, 0, 0x1C0, 0x100);
    actorSetClut(*form, 0x100, 0xEA);
    actorSetMotionSpeed(*form, 0x40);
    actorMoveUvDown(*form);
    actorClearFlags(*form, ACTOR_SHADOW);
    actorStartMotion(gNewForm.q, 0xD, 0);
    actorBoneMatrices(gNewForm.q);
    actorWorldMatrices(gNewForm.q);
    actorUpdateMotion(gNewForm.q);
    actorGetPointPos(*form, 0xE, (VECTOR *)(gNewForm.q->pos = (*(FormActor *)gCasterActors).q->pos, gNewForm.q->rot = (*(FormActor *)gCasterActors).q->rot, v));
    gNewFormLoaded = 1;
    gNewFormHeight = -v[1];
}

/* Give back the memory of the new form. */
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

/* Command FREE: somebody else is to take the place of the caster. */
void commandFree() {
    fighterReplace();
}

/* Command CHANGE: drop the new form and load the fighter that takes the place of the caster. */
void commandChange() {
    newFormFree();
    actorClearFlags((Actor *)gCasterActors[0], ACTOR_HIDDEN);
    fighterReplaceLoad();
    gCommandNow = 0;
}

/* Task: load the new form in the background: first its pictures, then the actor, which gets the place of the caster.
 * Then start the script of the effect. */
void newFormLoadTask(FormLoad *load) {
    VECTOR v;
    s32 n;
    Actor **newActor;

    if (filesLoading() == 0) {
        if (load->step == 0) {
            if (load->number >= 0x40) {
                imagesLoad(load->data, 1, 0x1C0, 0x100, 1, 0x100, 0xEA);
            } else {
                imagesLoad((ImageFile *)(load->data->first + (s32)load->data), 1, 0x1C0, 0x100, 1, 0x100, 0xEA);
            }
            DrawSync(0);
            memFree(load->data);
            load->step++;
            fileSetDirectory(0xE);
            n = fileSize(load->number * 3 + 3);
            memNameNext(gNewFormMemName);
            load->data = memAlloc(n, 1, 6);
            fileLoad(load->number * 3 + 3, load->data, 0);
        } else {
            actorFileToPointers(load->data);
            actorSetTexture(gNewForm.q = actorCreate(load->data, 1), 1, 0, 0x1C0, 0x100);
            newActor = &gNewForm.q;
            actorSetClut(gNewForm.q, 0x100, 0xEA);
            actorSetMotionSpeed(gNewForm.q, 0x40);
            actorMoveUvDown(gNewForm.q);
            actorClearFlags(gNewForm.q, ACTOR_SHADOW);
            actorStartMotion(gNewForm.q, 0xD, 0);
            actorUpdateMotion(gNewForm.q);
            actorBoneMatrices(gNewForm.q);
            actorWorldMatrices(gNewForm.q);
            actorGetPointPos(*newActor, 0xE, (gNewForm.q->pos = (*(FormActor *)gCasterActors).q->pos, gNewForm.q->rot = (*(FormActor *)gCasterActors).q->rot, &v));
            gNewFormHeight = -v.vy;
            effectScriptStart();
            gNewFormLoaded = 1;
            gNewFormFile = load->data;
            taskFree(load);
            semaphoreDown();
        }
    }
}

/* Start: find the ground and the caster and its height, and begin to load the new form. */
void programStart(void) {
    VECTOR v;
    Resource *res;
    FormLoad *t;
    s32 i, n;
    s32 unused[2];

    gSplitAt = 0;
    res = 0;
    while ((res = resourceFindNext(res, 0x13, 0)) != 0) {
        gGround = resourceData(res);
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

/* Every frame: the old form vanishes, then the new one appears, each cut at a height that moves, with sparks at the
 * cut. */
void programFrame(void) {
    MatrixWords identity = gIdentity;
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

/* End: remember the largest number of vertices and take the commands away. */
void programEnd(void) {
    gOldMostVerts = gMostVerts;
    toolsRemoveCommands(gEffectCommands);
}
