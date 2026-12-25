#include "field.h"
#include "game.h"

/* Drawing models in a special way: mixed from two, moving pictures, reflections, lines; lens flares. */

extern s32 gModelDrawFlags;           /* DRAW_* */
extern s32 gModelFace;           /* number of the polygon in its model */
extern SVECTOR *gMixFaceNormals, *gMixNormals; /* normals of model b: of the faces, the corners */
extern s32 gUnusedMixColor; /* only set */
extern s32 gMixPartA, gMixPartB;       /* how much of a, b */
extern s32 gUnusedMixMasked, gUnusedMixDv;
extern s32 gModelDepth;           /* added to the depth */
extern MATRIX *gReflectMatrix;       /* turns normals for DRAW_REFLECT */
extern SVECTOR *gModelVerts, *gMixVerts; /* vertices of a, b */
extern SVECTOR *gModelFaceNormals, *gModelNormals; /* normals of a: of the faces, the corners */
extern s32 gNormalShift;
void modelMakeVertNormals(Model *, s32); /* compute the normals of the corners */
void Kz_modelGetNormalPolygon(Model *, s32); /* of the faces */
void modelMix(s32 nverts, s32 nnormals, s32 t, s32 flags);
void modelDrawFT3(u16 n, ModelFT3 *face, u32 *ot, u8 moveU, u8 moveV, RECT *window, s32 blend, s32 color, s16 t);
void modelDrawFT4(u16 n, ModelFT4 *face, u32 *ot, u8 moveU, u8 moveV, RECT *window, s32 blend, s32 color, s16 t);
void modelDrawGT3(u16 n, ModelGT3 *face, ModelGT3 *mixFace, u32 *ot, u8 moveU, u8 moveV, RECT *window, s32 blend, s32 color, s16 t);
void modelDrawGT4(u16 n, ModelGT4 *face, ModelGT4 *mixFace, u32 *ot, u8 moveU, u8 moveV, RECT *window, s32 blend, s32 color, s16 t);
void modelDrawF3(u16 n, ModelF3 *face, u32 *ot, s32 blend, s32 color, s16 t);
void modelDrawF4(u16 n, ModelF4 *face, u32 *ot, s32 blend, s32 color, s16 t);
void modelDrawLines(u16 n, ModelG4 *face, u32 *ot, s32 blend, u32 color, s16 t);
void modelDrawG3(u16 n, ModelG3 *face, ModelG3 *mixFace, u32 *ot, s32 blend, s32 color, s16 t);
void modelDrawG4(u16 n, ModelG4 *face, ModelG4 *mixFace, u32 *ot, s32 blend, s32 color, s16 t);

/* colorA times colorB, 0x80 is 1; with a mix of colorB and colorC. */
void colorMixMul(CVECTOR *dst, CVECTOR *colorA, CVECTOR *colorB, CVECTOR *colorC, s32 partB, s32 partC) {
    dst->r = (colorA->r * ((colorB->r * partB + colorC->r * partC) >> 12)) >> 7;
    dst->g = (colorA->g * ((colorB->g * partB + colorC->g * partC) >> 12)) >> 7;
    dst->b = (colorA->b * ((colorB->b * partB + colorC->b * partC) >> 12)) >> 7;
}

/* colorA times colorB, 0x80 is 1. */
void colorMul(CVECTOR *dst, CVECTOR *colorA, CVECTOR *colorB) {
    dst->r = (colorA->r * colorB->r) >> 7;
    dst->g = (colorA->g * colorB->g) >> 7;
    dst->b = (colorA->b * colorB->b) >> 7;
}

/* The same, but at most 0xFF. */
void colorMulClamp(CVECTOR *dst, CVECTOR *colorA, CVECTOR *colorB) {
    s32 red = (colorA->r * colorB->r) >> 7;
    s32 green = (colorA->g * colorB->g) >> 7;
    s32 blue = (colorA->b * colorB->b) >> 7;

    if (red >= 0x100) {
        red = 0xFF;
    }
    if (green >= 0x100) {
        green = 0xFF;
    }
    if (blue >= 0x100) {
        blue = 0xFF;
    }
    dst->r = red;
    dst->g = green;
    dst->b = blue;
}

/* For DRAW_REFLECT: the place in the picture (64 x 64, round (64, 192)) that a corner reflects. */
void reflectUv(u16 *outUv, SVECTOR *normal) {
    VECTOR v;

    ApplyRotMatrix(normal, &v);
    VectorNormal(&v, &v);
    v.vy >>= 6;
    v.vx >>= 6;
    *outUv = ((*(u16 *)&v.vy + 0xC0) << 8) | (*(u16 *)&v.vx + 0x40);
}

/* For DRAW_MIX: vertices and normals between the two models. */
void modelMix(s32 nverts, s32 nnormals, s32 t, s32 flags) {
    s32 i;
    SVECTOR *vertA, *vertB, *dst;
    s32 partA, partB;
    s32 unused[2];   /* FAKE: for the size of the stack */

    vertA = gModelVerts;
    vertB = gMixVerts;
    dst = gVertBuffer;
    gModelVerts = dst;
    partA = 0x1000 - t;
    partB = t;
    for (i = 0; i < nverts; i++) {
        LoadAverageShort12(vertA, vertB, partA, partB, dst);
        vertA++;
        vertB++;
        dst++;
    }
    dst = gDepthBuffer;
    if (flags & (DRAW_REFLECT | DRAW_LIGHT)) {
        vertA = gModelNormals;
        vertB = gMixNormals;
        gModelNormals = dst;
        for (i = 0; i < nverts; i++) {
            LoadAverageShort12(vertA, vertB, partA, partB, dst);
            vertA++;
            vertB++;
            dst++;
        }
    }
}

/* Draw a model. flags: DRAW_*. b, t: for DRAW_MIX. du, dv, window: for DRAW_SCROLL.
 * blend: 0: none, else 1 + the way to blend. Callers give a color, but the model's own is used. */
void modelDrawFlags(flags, a, b, t, ot, du, dv, window, blend, color)
    s32 flags;
    Model *a, *b;
    s16 t;
    u32 *ot;
    u16 du;
    s16 dv;
    s32 window, blend, color;
{
    s32 *listA;
    s32 *listB;
    u16 u;
    s32 col;
    u32 masked;
    u32 tmp;
    s32 n;

    listA = a->prims;
    gModelDrawFlags = flags;
    listB = listA;
    if (flags & DRAW_MIX) {
        listB = b->prims;
    }
    masked = du & 0x7F;
    u = masked;
    dv &= 0x7F;
    if (t > 0x1000) {
        t = 0x1000;
    }
    gMixPartA = 0x1000 - t;
    gMixPartB = t;
    gUnusedMixMasked = masked;
    gUnusedMixDv = dv;
    gModelDepth = a->depth;
    tmp = a->color.r | (a->color.g << 8) | (a->color.b << 16);
    gModelVerts = a->verts;
    gMixVerts = b->verts;
    gNormalShift = 6;
    gUnusedMixColor = tmp;
    col = tmp;
    if (flags & (DRAW_REFLECT | DRAW_LIGHT)) {
        if (a->faceNormals == 0) {
            Kz_modelGetNormalPolygon(a, 0);
        }
        if (a->normals == 0) {
            modelMakeVertNormals(a, 0);
        }
    }
    if ((gModelDrawFlags & DRAW_MIX) && b != NULL && (gModelDrawFlags & (DRAW_REFLECT | DRAW_LIGHT))) {
        if (b->faceNormals == 0) {
            Kz_modelGetNormalPolygon(b, 0);
        }
        if (b->normals == 0) {
            modelMakeVertNormals(b, 0);
        }
        gMixFaceNormals = b->faceNormals;
        gMixNormals = b->normals;
    }
    gModelFaceNormals = a->faceNormals;
    gModelNormals = a->normals;
    gMixFaceNormals = b->faceNormals;
    gMixNormals = b->normals;
    if (gModelDrawFlags & DRAW_MIX) {
        modelMix(a->nverts, a->nfaces, t, gModelDrawFlags);
    }
    gModelFace = 0;
    n = *listA++;
    listB++;
#define A ((PrimList *)listA)
#define B ((PrimList *)listB)
    for (; n != 0; listA += 2, n--, listB += 2) {
        switch (A->type) {
        case 0x24:
            modelDrawFT3(A->count, A->data, ot, u, dv, (RECT *)window, blend, col, t);
            break;
        case 0x2C:
            modelDrawFT4(A->count, A->data, ot, u, dv, (RECT *)window, blend, col, t);
            break;
        case 0x20:
            modelDrawF3(A->count, A->data, ot, blend, col, t);
            break;
        case 0x28:
            modelDrawF4(A->count, A->data, ot, blend, col, t);
            break;
        case 0x30:
            modelDrawG3(A->count, A->data, B->data, ot, blend, col, t);
            break;
        case 0x38:
            if (gModelDrawFlags & DRAW_LINES) {
                modelDrawLines(A->count, A->data, ot, blend, col, t);
            } else {
                modelDrawG4(A->count, A->data, B->data, ot, blend, col, t);
            }
            break;
        case 0x34:
            modelDrawGT3(A->count, A->data, B->data, ot, u, dv, (RECT *)window, blend, col, t);
            break;
        case 0x3C:
            modelDrawGT4(A->count, A->data, B->data, ot, u, dv, (RECT *)window, blend, col, t);
            break;
        }
    }
#undef A
#undef B
}

/* Parts of the functions for the kinds of polygons, which follow. */

/* Put three corners on the screen; leave the polygon out if it faces the wrong way or is too near. */
#define PROJECT(v0, v1, v2) \
    gte_ldv3(v0, v1, v2); \
    gte_rtpt(); \
    gte_stflg(&flag); \
    gte_nclip(); \
    gte_stopz(&z); \
    if (!(flags & DRAW_ALL)) { \
        if (flags & DRAW_BACKS) { \
            if (z > 0) { \
                goto next; \
            } \
        } else if (z <= 0) { \
            goto next; \
        } \
    } \
    if (flag < 0) { \
        goto next; \
    }

/* Its place in the ordering table. */
#define FIND_DEPTH() \
    gte_avsz3(); \
    gte_stotz(&z); \
    z = (z >> gDepthShift) + depth; \
    if (z < 0) { \
        z = 0; \
    } \
    if (z >= 0x1000) { \
        z = 0xFFF; \
    }

/* The fourth corner. */
#define PROJECT4(v, sxy) \
    gte_ldv0(v); \
    gte_rtps(); \
    gte_stsxy(sxy);

/* DRAW_REFLECT: the picture is at (320, 256) in the VRAM. */
#define USE_PICTURE(p) \
    (p)->tpage = (((blend - 1) & 3) << 5) | 0x95; \
    (p)->clut = 0x3BC0;

#define COPY_COLOR(to, from) *(u32 *)(to) = *(u32 *)(from)

/* FAKE: takes a place on the stack. */
#define UNUSED_SLOT() { s32 y; __asm__ ("" : : "g"(y)); }

/* FT3 */
void modelDrawFT3(u16 n, ModelFT3 *face, u32 *ot, u8 moveU, u8 moveV, RECT *window, s32 blend, s32 color, s16 t) {
    CVECTOR mixed;
    RECT r;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    s32 depth;
    SVECTOR *normals;
    u32 flags;
    POLY_FT3 *poly;
    POLY_FT3 *done;
    DR_TWIN *twin;
    DR_TWIN *twinOff;
    SVECTOR *v;
    u32 i;

    depth = gModelDepth;
    normals = gModelNormals;
    flags = gModelDrawFlags;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (gPacket + n * (sizeof(POLY_FT3) + 2 * sizeof(DR_TWIN)) > gPacketEnd) {
        return;
    }
    blend <<= 5;
    poly = (POLY_FT3 *)gPacket;
    i = n;
    while (i != 0) {
        v = gModelVerts;
        PROJECT(&v[face->i0], &v[face->i1], &v[face->i2]);
        gte_stsxy3_ft3(poly);
        if (flags & DRAW_CLIP) {
            if (poly->x0 < 0 && poly->x1 < 0 && poly->x2 < 0) {
                goto next;
            }
            if (poly->y0 < 0 && poly->y1 < 0 && poly->y2 < 0) {
                goto next;
            }
        }
        *(u32 *)&poly->u1 = *(u32 *)face->uv1;
        *(u32 *)&poly->u0 = *(u32 *)face->uv0;
        *(u16 *)&poly->u2 = *(u16 *)face->uv2;
        FIND_DEPTH();
        if (flags & DRAW_REFLECT) {
            PushMatrix();
            SetRotMatrix(gReflectMatrix);
            reflectUv((u16 *)&poly->u0, &normals[face->i0]);
            reflectUv((u16 *)&poly->u1, &normals[face->i1]);
            reflectUv((u16 *)&poly->u2, &normals[face->i2]);
            USE_PICTURE(poly);
            PopMatrix();
        }
        poly->tpage = (poly->tpage & 0xFF9F) | blend;
        colorMul(&mixed, (CVECTOR *)&color, &face->c);
        if (flags & DRAW_FOG) {
            gte_stdp(&fog);
            DpqColor(&mixed, fog, &mixed);
        }
        if (flags & DRAW_LIGHT) {
            if (flags & DRAW_SHINE) {
                ColorMatCol(&gModelFaceNormals[gModelFace], &mixed, (CVECTOR *)&poly->r0, 4);
            } else {
                NormalColorCol(&gModelFaceNormals[gModelFace], &mixed, (CVECTOR *)&poly->r0);
            }
        } else {
            COPY_COLOR(&poly->r0, &mixed);
        }
        setPolyFT3(poly);
        if (semi) {
            SetSemiTrans(poly, 1);
        }
        if (flags & DRAW_SCROLL) {
            poly->v0 += moveV;
            poly->v1 += moveV;
            poly->v2 += moveV;
            poly->u0 += moveU;
            poly->u1 += moveU;
            poly->u2 += moveU;
            done = poly++;
            twin = (DR_TWIN *)poly;
            poly = (POLY_FT3 *)(twin + 1);
            memset(&r, 0, sizeof(RECT));
            setTexWindow(twin, &r);
            AddPrim(ot + z, twin);
            AddPrim(ot + z, done);
            twinOff = (DR_TWIN *)poly;
            poly = (POLY_FT3 *)(twinOff + 1);
            setTexWindow(twinOff, window);
            AddPrim(ot + z, twinOff);
        } else {
            AddPrim(ot + z, poly);
            poly++;
        }
    next:
        i--;
        gModelFace++;
        face++;
    }
    gPacket = (u8 *)poly;
}

/* FT4 */
void modelDrawFT4(u16 n, ModelFT4 *face, u32 *ot, u8 moveU, u8 moveV, RECT *window, s32 blend, s32 color, s16 t) {
    CVECTOR mixed;
    RECT r;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    u32 i;
    s32 depth;
    SVECTOR *normals;
    u32 flags;
    POLY_FT4 *poly;
    POLY_FT4 *done;
    DR_TWIN *twin;
    DR_TWIN *twinOff;

    depth = gModelDepth;
    normals = gModelNormals;
    flags = gModelDrawFlags;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (gPacket + n * (sizeof(POLY_FT4) + 2 * sizeof(DR_TWIN)) > gPacketEnd) {
        return;
    }
    blend <<= 5;
    poly = (POLY_FT4 *)gPacket;
    i = n;
    while (i != 0) {
        PROJECT(&gModelVerts[face->i[0]], &gModelVerts[face->i[1]], &gModelVerts[face->i[2]]);
        gte_stsxy3_ft3(poly);
        if (flags & DRAW_CLIP) {
            if (poly->x0 < 0 && poly->x1 < 0 && poly->x2 < 0 && poly->x3) {   /* a mistake: x3 is still from an old packet, y3 is not looked at */
                goto next;
            }
            if (poly->y0 < 0 && poly->y1 < 0 && poly->y2 < 0 && poly->x3) {
                goto next;
            }
        }
        *(u32 *)&poly->u1 = *(u32 *)face->uv1;
        *(u32 *)&poly->u0 = *(u32 *)face->uv0;
        *(u16 *)&poly->u2 = *(u16 *)face->uv2;
        *(u16 *)&poly->u3 = *(u16 *)face->uv3;
        FIND_DEPTH();
        PROJECT4(&gModelVerts[face->i[3]], &poly->x3);
        if (flags & DRAW_REFLECT) {
            PushMatrix();
            SetRotMatrix(gReflectMatrix);
            reflectUv((u16 *)&poly->u0, &normals[face->i[0]]);
            reflectUv((u16 *)&poly->u1, &normals[face->i[1]]);
            reflectUv((u16 *)&poly->u2, &normals[face->i[2]]);
            reflectUv((u16 *)&poly->u3, &normals[face->i[3]]);
            USE_PICTURE(poly);
            PopMatrix();
        }
        poly->tpage = (poly->tpage & 0xFF9F) | blend;
        colorMul(&mixed, (CVECTOR *)&color, &face->c);
        if (flags & DRAW_FOG) {
            gte_stdp(&fog);
            DpqColor(&mixed, fog, &mixed);
        }
        if (flags & DRAW_LIGHT) {
            if (flags & DRAW_SHINE) {
                ColorMatCol(&gModelFaceNormals[gModelFace], &mixed, (CVECTOR *)&poly->r0, 4);
            } else {
                NormalColorCol(&gModelFaceNormals[gModelFace], &mixed, (CVECTOR *)&poly->r0);
            }
        } else {
            COPY_COLOR(&poly->r0, &mixed);
        }
        setPolyFT4(poly);
        if (semi) {
            SetSemiTrans(poly, 1);
        }
        if (flags & DRAW_SCROLL) {
            poly->v0 += moveV;
            poly->v1 += moveV;
            poly->v2 += moveV;
            poly->v3 += moveV;
            poly->u0 += moveU;
            poly->u1 += moveU;
            poly->u2 += moveU;
            poly->u3 += moveU;
            done = poly++;
            twin = (DR_TWIN *)poly;
            poly = (POLY_FT4 *)(twin + 1);
            memset(&r, 0, sizeof(RECT));
            SetTexWindow(twin, &r);
            addPrim(ot + z, twin);
            addPrim(ot + z, done);
            twinOff = (DR_TWIN *)poly;
            poly = (POLY_FT4 *)(twinOff + 1);
            SetTexWindow(twinOff, window);
            addPrim(ot + z, twinOff);
        } else {
            AddPrim(ot + z, poly);
            poly++;
        }
    next:
        i--;
        UNUSED_SLOT();
        gModelFace++;
        face++;
    }
    gPacket = (u8 *)poly;
}

/* GT3 */
void modelDrawGT3(u16 n, ModelGT3 *face, ModelGT3 *mixFace, u32 *ot, u8 moveU, u8 moveV, RECT *window, s32 blend, s32 color, s16 t) {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    RECT r;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    u32 i;
    s32 depth;
    s32 partF;
    s32 partG;
    SVECTOR *normals;
    u32 flags;
    POLY_GT3 *poly;
    SVECTOR *v;
    POLY_GT3 *done;
    DR_TWIN *twin;
    DR_TWIN *twinOff;

    depth = gModelDepth;
    normals = gModelNormals;
    flags = gModelDrawFlags;
    partF = 0x1000 - t;
    partG = t;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    blend <<= 5;
    if (gPacket + n * (sizeof(POLY_GT3) + 2 * sizeof(DR_TWIN)) > gPacketEnd) {
        return;
    }
    poly = (POLY_GT3 *)gPacket;
    i = n;
    while (i != 0) {
        v = gModelVerts;
        PROJECT(&v[face->i0], &v[face->i1], &v[face->i2]);
        gte_stsxy3_gt3(poly);
        if (flags & DRAW_CLIP) {
            if (poly->x0 < 0 && poly->x1 < 0 && poly->x2 < 0) {
                goto next;
            }
            if (poly->y0 < 0 && poly->y1 < 0 && poly->y2 < 0) {
                goto next;
            }
        }
        *(u32 *)&poly->u1 = *(u32 *)face->uv1;
        *(u32 *)&poly->u0 = *(u32 *)face->uv0;
        *(u16 *)&poly->u2 = *(u16 *)face->uv2;
        FIND_DEPTH();
        if (flags & DRAW_REFLECT) {
            UNUSED_SLOT();
            PushMatrix();
            SetRotMatrix(gReflectMatrix);
            reflectUv((u16 *)&poly->u0, &normals[face->i0]);
            reflectUv((u16 *)&poly->u1, &normals[face->i1]);
            reflectUv((u16 *)&poly->u2, &normals[face->i2]);
            USE_PICTURE(poly);
            PopMatrix();
        }
        poly->tpage = (poly->tpage & 0xFF9F) | blend;
        if ((flags & (DRAW_MIX | DRAW_MIXCOLORS)) == (DRAW_MIX | DRAW_MIXCOLORS)) {
            colorMixMul(&c0, (CVECTOR *)&color, &face->c[0], &mixFace->c[0], partF, partG);
            colorMixMul(&c1, (CVECTOR *)&color, &face->c[1], &mixFace->c[1], partF, partG);
            colorMixMul(&c2, (CVECTOR *)&color, &face->c[2], &mixFace->c[2], partF, partG);
        } else {
            colorMul(&c0, (CVECTOR *)&color, &face->c[0]);
            colorMul(&c1, (CVECTOR *)&color, &face->c[1]);
            colorMul(&c2, (CVECTOR *)&color, &face->c[2]);
        }
        if (flags & DRAW_FOG) {
            gte_stdp(&fog);
            DpqColor3(&c0, &c1, &c2, fog, &c0, &c1, &c2);
        }
        if (flags & DRAW_LIGHT) {
            if (flags & DRAW_SHINE) {
                ColorMatCol(&normals[face->i0], &c0, (CVECTOR *)&poly->r0, 4);
                ColorMatCol(&normals[face->i1], &c1, (CVECTOR *)&poly->r1, 4);
                ColorMatCol(&normals[face->i2], &c2, (CVECTOR *)&poly->r2, 4);
            } else {
                NormalColorCol(&normals[face->i0], &c0, (CVECTOR *)&poly->r0);
                NormalColorCol(&normals[face->i1], &c1, (CVECTOR *)&poly->r1);
                NormalColorCol(&normals[face->i2], &c2, (CVECTOR *)&poly->r2);
            }
        } else {
            COPY_COLOR(&poly->r0, &c0);
            COPY_COLOR(&poly->r1, &c1);
            COPY_COLOR(&poly->r2, &c2);
        }
        setPolyGT3(poly);
        if (semi) {
            SetSemiTrans(poly, 1);
        }
        if (flags & DRAW_SCROLL) {
            poly->v0 += moveV;
            poly->v1 += moveV;
            poly->v2 += moveV;
            poly->u0 += moveU;
            poly->u1 += moveU;
            poly->u2 += moveU;
            done = poly++;
            twin = (DR_TWIN *)poly;
            poly = (POLY_GT3 *)(twin + 1);
            memset(&r, 0, sizeof(RECT));
            setTexWindow(twin, &r);
            AddPrim(ot + z, twin);
            AddPrim(ot + z, done);
            twinOff = (DR_TWIN *)poly;
            poly = (POLY_GT3 *)(twinOff + 1);
            setTexWindow(twinOff, window);
            AddPrim(ot + z, twinOff);
        } else {
            AddPrim(ot + z, poly);
            poly++;
        }
    next:
        i--;
        gModelFace++;
        face++;
        mixFace++;
    }
    gPacket = (u8 *)poly;
}

/* GT4 */
void modelDrawGT4(u16 n, ModelGT4 *face, ModelGT4 *mixFace, u32 *ot, u8 moveU, u8 moveV, RECT *window, s32 blend, s32 color, s16 t) {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR c3;
    RECT r;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    u32 i;
    s32 depth;
    s32 partF;
    s32 partG;
    SVECTOR *normals;
    u32 flags;
    POLY_GT4 *poly;
    SVECTOR *v;
    POLY_GT4 *done;
    DR_TWIN *twin;
    DR_TWIN *twinOff;

    depth = gModelDepth;
    normals = gModelNormals;
    flags = gModelDrawFlags;
    partF = 0x1000 - t;
    partG = t;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    blend <<= 5;
    if (gPacket + n * (sizeof(POLY_GT4) + 2 * sizeof(DR_TWIN)) > gPacketEnd) {
        return;
    }
    poly = (POLY_GT4 *)gPacket;
    i = n;
    while (i != 0) {
        v = gModelVerts;
        PROJECT(&v[face->i[0]], &v[face->i[1]], &v[face->i[2]]);
        gte_stsxy3_gt3(poly);
        if (flags & DRAW_CLIP) {
            if (poly->x0 < 0 && poly->x1 < 0 && poly->x2 < 0 && poly->x3) {   /* the same mistake */
                goto next;
            }
            if (poly->y0 < 0 && poly->y1 < 0 && poly->y2 < 0 && poly->x3) {
                goto next;
            }
        }
        *(u32 *)&poly->u1 = *(u32 *)face->uv1;
        *(u32 *)&poly->u0 = *(u32 *)face->uv0;
        *(u16 *)&poly->u2 = *(u16 *)face->uv2;
        *(u16 *)&poly->u3 = *(u16 *)face->uv3;
        FIND_DEPTH();
        PROJECT4(&gModelVerts[face->i[3]], &poly->x3);
        if (flags & DRAW_REFLECT) {
            PushMatrix();
            SetRotMatrix(gReflectMatrix);
            reflectUv((u16 *)&poly->u0, &normals[face->i[0]]);
            reflectUv((u16 *)&poly->u1, &normals[face->i[1]]);
            reflectUv((u16 *)&poly->u2, &normals[face->i[2]]);
            reflectUv((u16 *)&poly->u3, &normals[face->i[3]]);
            USE_PICTURE(poly);
            PopMatrix();
        }
        poly->tpage = (poly->tpage & 0xFF9F) | blend;
        if ((flags & (DRAW_MIX | DRAW_MIXCOLORS)) == (DRAW_MIX | DRAW_MIXCOLORS)) {
            colorMixMul(&c0, (CVECTOR *)&color, &face->c[0], &mixFace->c[0], partF, partG);
            colorMixMul(&c1, (CVECTOR *)&color, &face->c[1], &mixFace->c[1], partF, partG);
            colorMixMul(&c2, (CVECTOR *)&color, &face->c[2], &mixFace->c[2], partF, partG);
            colorMixMul(&c3, (CVECTOR *)&color, &face->c[3], &mixFace->c[3], partF, partG);
        } else {
            colorMul(&c0, (CVECTOR *)&color, &face->c[0]);
            colorMul(&c1, (CVECTOR *)&color, &face->c[1]);
            colorMul(&c2, (CVECTOR *)&color, &face->c[2]);
            colorMul(&c3, (CVECTOR *)&color, &face->c[3]);
        }
        if (flags & DRAW_FOG) {
            gte_stdp(&fog);
            DpqColor3(&c0, &c1, &c2, fog, &c0, &c1, &c2);
            DpqColor(&c3, fog, &c3);
        }
        if (flags & DRAW_LIGHT) {
            if (flags & DRAW_SHINE) {
                ColorMatCol(&normals[face->i[0]], &c0, (CVECTOR *)&poly->r0, 4);
                ColorMatCol(&normals[face->i[1]], &c1, (CVECTOR *)&poly->r1, 4);
                ColorMatCol(&normals[face->i[2]], &c2, (CVECTOR *)&poly->r2, 4);
                ColorMatCol(&normals[face->i[3]], &c3, (CVECTOR *)&poly->r3, 4);
            } else {
                NormalColorCol(&normals[face->i[0]], &c0, (CVECTOR *)&poly->r0);
                NormalColorCol(&normals[face->i[1]], &c1, (CVECTOR *)&poly->r1);
                NormalColorCol(&normals[face->i[2]], &c2, (CVECTOR *)&poly->r2);
                NormalColorCol(&normals[face->i[3]], &c3, (CVECTOR *)&poly->r3);
            }
        } else {
            COPY_COLOR(&poly->r0, &c0);
            COPY_COLOR(&poly->r1, &c1);
            COPY_COLOR(&poly->r2, &c2);
            COPY_COLOR(&poly->r3, &c3);
        }
        setPolyGT4(poly);
        if (semi) {
            SetSemiTrans(poly, 1);
        }
        if (flags & DRAW_SCROLL) {
            poly->v0 += moveV;
            poly->v1 += moveV;
            poly->v2 += moveV;
            poly->v3 += moveV;
            poly->u0 += moveU;
            poly->u1 += moveU;
            poly->u2 += moveU;
            poly->u3 += moveU;
            done = poly++;
            twin = (DR_TWIN *)poly;
            poly = (POLY_GT4 *)(twin + 1);
            memset(&r, 0, sizeof(RECT));
            SetTexWindow(twin, &r);
            addPrim(ot + z, twin);
            addPrim(ot + z, done);
            twinOff = (DR_TWIN *)poly;
            poly = (POLY_GT4 *)(twinOff + 1);
            SetTexWindow(twinOff, window);
            addPrim(ot + z, twinOff);
        } else {
            AddPrim(ot + z, poly);
            poly++;
        }
    next:
        i--;
        gModelFace++;
        face++;
        mixFace++;
    }
    UNUSED_SLOT();
    gPacket = (u8 *)poly;
}

/* What follows a polygon without a texture: the packet that says how to blend it. */
#define ADD_BLEND_MODE() \
    if (blend && !(flags & DRAW_REFLECT)) { \
        d = (DR_TPAGE *)p; \
        p += sizeof(DR_TPAGE); \
        setDrawTPage(d, 0, 1, getTPage(0, blend, 0, 0)); \
        AddPrim(ot + z, d); \
    }

extern CVECTOR gPlainColor;

/* F3; with DRAW_REFLECT it becomes an FT3. */
void modelDrawF3(u16 n, ModelF3 *face, u32 *ot, s32 blend, s32 color, s16 t) {
    CVECTOR mixed;
    CVECTOR tint;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    s32 depth;
    SVECTOR *normals;
    u32 flags;
    u8 *p;
    SVECTOR *v;
    u32 i;
    DR_TPAGE *d;

    depth = gModelDepth;
    normals = gModelNormals;
    flags = gModelDrawFlags;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (gPacket + n * sizeof(POLY_FT3) > gPacketEnd) {
        return;
    }
    p = gPacket;
    i = n;
    while (i != 0) {
        v = gModelVerts;
        PROJECT(&v[face->i[0]], &v[face->i[1]], &v[face->i[2]]);
        FIND_DEPTH();
        colorMul(&mixed, (CVECTOR *)&color, &face->c);
        if (flags & DRAW_FOG) {
            tint = gPlainColor;
            gte_stdp(&fog);
            DpqColor(&tint, fog, &tint);
            colorMulClamp(&mixed, &mixed, &tint);
        }
        if (flags & DRAW_REFLECT) {
#define P ((POLY_FT3 *)p)
            gte_stsxy3_ft3(p);
            PushMatrix();
            SetRotMatrix(gReflectMatrix);
            reflectUv((u16 *)&P->u0, &normals[face->i[0]]);
            reflectUv((u16 *)&P->u1, &normals[face->i[1]]);
            reflectUv((u16 *)&P->u2, &normals[face->i[2]]);
            USE_PICTURE(P);
            PopMatrix();
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&gModelFaceNormals[gModelFace], &mixed, (CVECTOR *)&P->r0, 4);
                } else {
                    NormalColorCol(&gModelFaceNormals[gModelFace], &mixed, (CVECTOR *)&P->r0);
                }
            } else {
                COPY_COLOR(&P->r0, &mixed);
            }
            setPolyFT3(P);
            if (semi) {
                SetSemiTrans(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_FT3);
#undef P
        } else {
#define P ((POLY_F3 *)p)
            gte_stsxy3_f3(p);
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&gModelFaceNormals[gModelFace], &mixed, (CVECTOR *)&P->r0, 4);
                } else {
                    NormalColorCol(&gModelFaceNormals[gModelFace], &mixed, (CVECTOR *)&P->r0);
                }
            } else {
                COPY_COLOR(&P->r0, &mixed);
            }
            setPolyF3(P);
            if (semi) {
                SetSemiTrans(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_F3);
            ADD_BLEND_MODE();
#undef P
        }
    next:
        i--;
        gModelFace++;
        face++;
    }
    gPacket = p;
}

/* F4 */
void modelDrawF4(u16 n, ModelF4 *face, u32 *ot, s32 blend, s32 color, s16 t) {
    CVECTOR mixed;
    CVECTOR tint;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    s32 depth;
    SVECTOR *normals;
    u32 flags;
    u8 *p;
    SVECTOR *v;
    u32 i;
    DR_TPAGE *d;

    depth = gModelDepth;
    normals = gModelNormals;
    flags = gModelDrawFlags;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (gPacket + n * sizeof(POLY_FT4) > gPacketEnd) {
        return;
    }
    p = gPacket;
    i = n;
    while (i != 0) {
        v = gModelVerts;
        PROJECT(&v[face->i[0]], &v[face->i[1]], &v[face->i[2]]);
        FIND_DEPTH();
        colorMul(&mixed, (CVECTOR *)&color, &face->c);
        if (flags & DRAW_FOG) {
            tint = gPlainColor;
            gte_stdp(&fog);
            DpqColor(&tint, fog, &tint);
            colorMulClamp(&mixed, &mixed, &tint);
        }
        if (flags & DRAW_REFLECT) {
#define P ((POLY_FT4 *)p)
            UNUSED_SLOT();
            gte_stsxy3_ft3(p);
            PROJECT4(&gModelVerts[face->i[3]], &P->x3);
            PushMatrix();
            SetRotMatrix(gReflectMatrix);
            reflectUv((u16 *)&P->u0, &normals[face->i[0]]);
            reflectUv((u16 *)&P->u1, &normals[face->i[1]]);
            reflectUv((u16 *)&P->u2, &normals[face->i[2]]);
            reflectUv((u16 *)&P->u3, &normals[face->i[3]]);
            USE_PICTURE(P);
            PopMatrix();
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&gModelFaceNormals[gModelFace], &mixed, (CVECTOR *)&P->r0, 4);
                } else {
                    NormalColorCol(&gModelFaceNormals[gModelFace], &mixed, (CVECTOR *)&P->r0);
                }
            } else {
                COPY_COLOR(&P->r0, &mixed);
            }
            setPolyFT4(P);
            if (semi) {
                SetSemiTrans(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_FT4);
#undef P
        } else {
#define P ((POLY_F4 *)p)
            gte_stsxy3_f3(p);
            PROJECT4(&gModelVerts[face->i[3]], &P->x3);
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&gModelFaceNormals[gModelFace], &mixed, (CVECTOR *)&P->r0, 4);
                } else {
                    NormalColorCol(&gModelFaceNormals[gModelFace], &mixed, (CVECTOR *)&P->r0);
                }
            } else {
                COPY_COLOR(&P->r0, &mixed);
            }
            setPolyF4(P);
            if (semi) {
                SetSemiTrans(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_F4);
            ADD_BLEND_MODE();
#undef P
        }
    next:
        i--;
        gModelFace++;
        face++;
    }
    gPacket = p;
}

/* The color that fog changes for polygons without a texture. */
RODATA CVECTOR gPlainColor = { 0x80, 0x80, 0x80 };

/* DRAW_LINES: a G4 is a line between the first two of its corners whose color is not black. */
void modelDrawLines(u16 n, ModelG4 *face, u32 *ot, s32 blend, u32 color, s16 t) {
    s32 ends[4];
    CVECTOR white = { 0xFF, 0xFF, 0xFF, 0 };
    CVECTOR mixed = { 0x80, 0x80, 0x80, 0 };
    s32 depthPart, flag;
    s32 semi;
    s32 depth = gModelDepth;
    LINE_G4 *line;
    s32 unused;
    s32 i, z;
    s32 *first;

    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    line = (LINE_G4 *)gPacket;
    i = n;
    if (i != 0) {
        first = ends;
        do {
            s32 *end = first;
            s32 count = 0;

            if (face->c[0].r != 0) {
                ends[0] = face->i[0];
                end++;
                count++;
            }
            if (face->c[1].r != 0) {
                *end = face->i[1];
                end++;
                count++;
            }
            if (face->c[2].r != 0) {
                *end = face->i[2];
                end++;
                count++;
            }
            if (face->c[3].r != 0) {
                *end = face->i[3];
                end++;
                count++;
            }
            if (count >= 2) {
                z = (RotTransPers(&gModelVerts[ends[0]], (s32 *)&line->x0, &depthPart, &flag) + RotTransPers(&gModelVerts[ends[1]], (s32 *)&line->x1, &depthPart, &flag)) >> 1;
                z >>= gDepthShift;
                colorMul(&mixed, (CVECTOR *)&color, &white);
                z += depth;
                line->r0 = mixed.r;
                line->g0 = mixed.g;
                line->b0 = mixed.b;
                line->r1 = mixed.r;
                line->g1 = mixed.g;
                line->b1 = mixed.b;
                setLineG2(line);
                AddPrim(ot + z, line);
                if (semi != 0) {
                    SetSemiTrans(line, 1);
                }
                line++;
                if (blend != 0) {
                    DR_TPAGE *tpage = (DR_TPAGE *)line;

                    line = (LINE_G4 *)(tpage + 1);
                    setDrawTPage(tpage, 0, 1, getTPage(0, blend, 0, 0));
                    AddPrim(ot + z, tpage);
                }
            }
            __asm__ ("" : : "g"(unused)); /* FAKE: unused stack slot */
            i--;
            face++;
            gModelFace++;
        } while (i != 0);
    }
    gPacket = (u8 *)line;
}

/* G3; with DRAW_REFLECT it becomes a GT3. */
void modelDrawG3(u16 n, ModelG3 *face, ModelG3 *mixFace, u32 *ot, s32 blend, s32 color, s16 t) {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR tint;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    u32 i;
    s32 depth;
    s32 partF;
    s32 partG;
    SVECTOR *normals;
    u32 flags;
    u8 *p;
    SVECTOR *v;
    DR_TPAGE *d;

    depth = gModelDepth;
    normals = gModelNormals;
    flags = gModelDrawFlags;
    partF = 0x1000 - t;
    partG = t;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (gPacket + n * (sizeof(POLY_G3) + sizeof(DR_TPAGE)) > gPacketEnd) {
        return;
    }
    p = gPacket;
    i = n;
    while (i != 0) {
        UNUSED_SLOT();
        v = gModelVerts;
        PROJECT(&v[face->i[0]], &v[face->i[1]], &v[face->i[2]]);
        FIND_DEPTH();
        if ((flags & (DRAW_MIX | DRAW_MIXCOLORS)) == (DRAW_MIX | DRAW_MIXCOLORS)) {
            colorMixMul(&c0, (CVECTOR *)&color, &face->c[0], &mixFace->c[0], partF, partG);
            colorMixMul(&c1, (CVECTOR *)&color, &face->c[1], &mixFace->c[1], partF, partG);
            colorMixMul(&c2, (CVECTOR *)&color, &face->c[2], &mixFace->c[2], partF, partG);
        } else {
            colorMul(&c0, (CVECTOR *)&color, &face->c[0]);
            colorMul(&c1, (CVECTOR *)&color, &face->c[1]);
            colorMul(&c2, (CVECTOR *)&color, &face->c[2]);
        }
        if (flags & DRAW_FOG) {
            tint = gPlainColor;
            gte_stdp(&fog);
            DpqColor(&tint, fog, &tint);
            colorMulClamp(&c0, &c0, &tint);
            colorMulClamp(&c1, &c1, &tint);
            colorMulClamp(&c2, &c2, &tint);
        }
        if (flags & DRAW_REFLECT) {
#define P ((POLY_GT3 *)p)
            gte_stsxy3_gt3(p);
            PushMatrix();
            SetRotMatrix(gReflectMatrix);
            reflectUv((u16 *)&P->u0, &normals[face->i[0]]);
            reflectUv((u16 *)&P->u1, &normals[face->i[1]]);
            reflectUv((u16 *)&P->u2, &normals[face->i[2]]);
            USE_PICTURE(P);
            PopMatrix();
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&normals[face->i[0]], &c0, (CVECTOR *)&P->r0, 4);
                    ColorMatCol(&normals[face->i[1]], &c1, (CVECTOR *)&P->r1, 4);
                    ColorMatCol(&normals[face->i[2]], &c2, (CVECTOR *)&P->r2, 4);
                } else {
                    NormalColorCol(&normals[face->i[0]], &c0, (CVECTOR *)&P->r0);
                    NormalColorCol(&normals[face->i[1]], &c1, (CVECTOR *)&P->r1);
                    NormalColorCol(&normals[face->i[2]], &c2, (CVECTOR *)&P->r2);
                }
            } else {
                COPY_COLOR(&P->r0, &c0);
                COPY_COLOR(&P->r1, &c1);
                COPY_COLOR(&P->r2, &c2);
            }
            setPolyGT3(P);
            if (semi) {
                SetSemiTrans(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_GT3);
#undef P
        } else {
#define P ((POLY_G3 *)p)
            gte_stsxy3_ft3(p);
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&normals[face->i[0]], &c0, (CVECTOR *)&P->r0, 4);
                    ColorMatCol(&normals[face->i[1]], &c1, (CVECTOR *)&P->r1, 4);
                    ColorMatCol(&normals[face->i[2]], &c2, (CVECTOR *)&P->r2, 4);
                } else {
                    NormalColorCol(&normals[face->i[0]], &c0, (CVECTOR *)&P->r0);
                    NormalColorCol(&normals[face->i[1]], &c1, (CVECTOR *)&P->r1);
                    NormalColorCol(&normals[face->i[2]], &c2, (CVECTOR *)&P->r2);
                }
            } else {
                COPY_COLOR(&P->r0, &c0);
                COPY_COLOR(&P->r1, &c1);
                COPY_COLOR(&P->r2, &c2);
            }
            setPolyG3(P);
            if (semi) {
                SetSemiTrans(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_G3);
            ADD_BLEND_MODE();
#undef P
        }
    next:
        i--;
        gModelFace++;
        face++;
        mixFace++;
    }
    gPacket = p;
}

/* G4 */
void modelDrawG4(u16 n, ModelG4 *face, ModelG4 *mixFace, u32 *ot, s32 blend, s32 color, s16 t) {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR c3;
    CVECTOR tint;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    u32 i;
    s32 depth;
    s32 partF;
    s32 partG;
    SVECTOR *normals;
    u32 flags;
    u8 *p;
    SVECTOR *v;
    DR_TPAGE *d;

    depth = gModelDepth;
    normals = gModelNormals;
    flags = gModelDrawFlags;
    partF = 0x1000 - t;
    partG = t;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (gPacket + n * (sizeof(POLY_G4) + sizeof(DR_TPAGE)) > gPacketEnd) {
        return;
    }
    p = gPacket;
    i = n;
    while (i != 0) {
        UNUSED_SLOT();
        v = gModelVerts;
        PROJECT(&v[face->i[0]], &v[face->i[1]], &v[face->i[2]]);
        FIND_DEPTH();
        if ((flags & (DRAW_MIX | DRAW_MIXCOLORS)) == (DRAW_MIX | DRAW_MIXCOLORS)) {
            colorMixMul(&c0, (CVECTOR *)&color, &face->c[0], &mixFace->c[0], partF, partG);
            colorMixMul(&c1, (CVECTOR *)&color, &face->c[1], &mixFace->c[1], partF, partG);
            colorMixMul(&c2, (CVECTOR *)&color, &face->c[2], &mixFace->c[2], partF, partG);
            colorMixMul(&c3, (CVECTOR *)&color, &face->c[3], &mixFace->c[3], partF, partG);
        } else {
            colorMul(&c0, (CVECTOR *)&color, &face->c[0]);
            colorMul(&c1, (CVECTOR *)&color, &face->c[1]);
            colorMul(&c2, (CVECTOR *)&color, &face->c[2]);
            colorMul(&c3, (CVECTOR *)&color, &face->c[3]);
        }
        if (flags & DRAW_FOG) {
            tint = gPlainColor;
            gte_stdp(&fog);
            DpqColor(&tint, fog, &tint);
            colorMulClamp(&c0, &c0, &tint);
            colorMulClamp(&c1, &c1, &tint);
            colorMulClamp(&c2, &c2, &tint);
            colorMulClamp(&c3, &c3, &tint);
        }
        if (flags & DRAW_REFLECT) {
#define P ((POLY_GT4 *)p)
            gte_stsxy3_gt3(p);
            PROJECT4(&gModelVerts[face->i[3]], &P->x3);
            PushMatrix();
            SetRotMatrix(gReflectMatrix);
            reflectUv((u16 *)&P->u0, &normals[face->i[0]]);
            reflectUv((u16 *)&P->u1, &normals[face->i[1]]);
            reflectUv((u16 *)&P->u2, &normals[face->i[2]]);
            reflectUv((u16 *)&P->u3, &normals[face->i[3]]);
            USE_PICTURE(P);
            PopMatrix();
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&normals[face->i[0]], &c0, (CVECTOR *)&P->r0, 4);
                    ColorMatCol(&normals[face->i[1]], &c1, (CVECTOR *)&P->r1, 4);
                    ColorMatCol(&normals[face->i[2]], &c2, (CVECTOR *)&P->r2, 4);
                    ColorMatCol(&normals[face->i[3]], &c3, (CVECTOR *)&P->r3, 4);
                } else {
                    NormalColorCol(&normals[face->i[0]], &c0, (CVECTOR *)&P->r0);
                    NormalColorCol(&normals[face->i[1]], &c1, (CVECTOR *)&P->r1);
                    NormalColorCol(&normals[face->i[2]], &c2, (CVECTOR *)&P->r2);
                    NormalColorCol(&normals[face->i[3]], &c3, (CVECTOR *)&P->r3);
                }
            } else {
                COPY_COLOR(&P->r0, &c0);
                COPY_COLOR(&P->r1, &c1);
                COPY_COLOR(&P->r2, &c2);
                COPY_COLOR(&P->r3, &c3);
            }
            setPolyGT4(P);
            if (semi) {
                SetSemiTrans(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_GT4);
#undef P
        } else {
#define P ((POLY_G4 *)p)
            gte_stsxy3_ft3(p);
            PROJECT4(&gModelVerts[face->i[3]], &P->x3);
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&normals[face->i[0]], &c0, (CVECTOR *)&P->r0, 4);
                    ColorMatCol(&normals[face->i[1]], &c1, (CVECTOR *)&P->r1, 4);
                    ColorMatCol(&normals[face->i[2]], &c2, (CVECTOR *)&P->r2, 4);
                    ColorMatCol(&normals[face->i[3]], &c3, (CVECTOR *)&P->r3, 4);
                } else {
                    NormalColorCol(&normals[face->i[0]], &c0, (CVECTOR *)&P->r0);
                    NormalColorCol(&normals[face->i[1]], &c1, (CVECTOR *)&P->r1);
                    NormalColorCol(&normals[face->i[2]], &c2, (CVECTOR *)&P->r2);
                    NormalColorCol(&normals[face->i[3]], &c3, (CVECTOR *)&P->r3);
                }
            } else {
                COPY_COLOR(&P->r0, &c0);
                COPY_COLOR(&P->r1, &c1);
                COPY_COLOR(&P->r2, &c2);
                COPY_COLOR(&P->r3, &c3);
            }
            setPolyG4(P);
            if (semi) {
                SetSemiTrans(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_G4);
            ADD_BLEND_MODE();
#undef P
        }
    next:
        i--;
        gModelFace++;
        face++;
        mixFace++;
    }
    gPacket = p;
}

/* Lens flare: count images on the line from a light through the middle of the screen, and light all
 * over it, the more the nearer the light is to the middle. */
void lensFlareDraw(u16 *images, SVECTOR *pos, u32 *ot, u32 color) {
    s32 sxy, depthPart, flag;
    s32 n, x, y, dx, dy, stepX, stepY, i;
    s32 r, g, b, distance, rest, max;
    POLY_F4 *poly;
    DR_TPAGE *tpage;

    n = images[1];
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    RotTransPers(pos, &sxy, &depthPart, &flag);
    y = sxy >> 16;
    x = sxy & 0xFFFF;
    if (x >= 0 && y >= 0 && x <= 320 && y <= 224) {
        dx = 320 - x - x;
        dy = 224 - y - y;
        stepX = (dx << 12) / n;
        x <<= 12;
        stepY = (dy << 12) / n;
        y <<= 12;
        for (i = 0; i < n; i++) {
            SetRotMatrix(gCameraMatrix);
            SetTransMatrix(gCameraMatrix);
            shapeDraw((s16)(x >> 12), (s16)(y >> 12), images, i + 1, ot + 1, 2, 0x808080);
            x += stepX;
            y += stepY;
        }
        color &= 0xFFFFFF;
        if (color != 0) {
            distance = dx * dx + dy * dy;
            max = 320 * 320 + 224 * 224;
            {
                u8 *next = gPacket;

                poly = (POLY_F4 *)next;
                gPacket = next + sizeof(POLY_F4);
            }
            b = color >> 16;
            g = (color >> 8) & 0xFF;
            r = color & 0xFF;
            rest = max - distance;
            if (r != 0) {
                r = max / r;
                r = rest / r;
            }
            if (g != 0) {
                g = max / g;
                g = rest / g;
            }
            if (b != 0) {
                b = max / b;
                b = rest / b;
            }
            setPolyF4(poly);
            setRGB0(poly, r, g, b);
            setXY4(poly, 0, 0, 320, 0, 0, 224, 320, 224);
            SetSemiTrans(poly, 1);
            AddPrim(ot, poly);
            tpage = (DR_TPAGE *)gPacket;
            gPacket = (u8 *)(tpage + 1);
            setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
            AddPrim(ot, tpage);
        }
    }
}
