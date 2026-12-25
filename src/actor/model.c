#include "battle.h"
#include "game.h"
#include "actor/actor_parts.h"

/* Models: files, colors, textures, normals (the developers' names begin with "Kz_model": probably
 * Kazumi Kobayashi). */

extern char gNoMemoryText[];               /* "Not enough memory." */
extern s32 gNormalFace;                  /* number of the face, for modelCalcVertNormals */
extern s32 gNormalShift;                  /* shift for the edges of a face, so that OuterProduct0 does not overflow */

/* Offsets of a model file to pointers, ... */
void modelFileToPointers(void *file) {
    s32 *h = file;
    s32 n, cnt, j;
    s32 *entry, *list;
    s32 *b;

    b = h;
    if (h[0] < 0) {
        n = h[0] & 0x7FFFFFFF;
        cnt = (s32)(h + 4); /* FAKE: through cnt, only decides the registers */
        entry = (s32 *)cnt;
        cnt = n - 1;
        h[0] = n;
        h[2] += (s32)h;
        h[3] += (s32)h;
        for (; cnt != -1; cnt--) {
            *entry += (s32)b;
            list = (s32 *)*entry;
            entry++;
            j = *list;
            j--;
            list++;
            for (; j != -1; j--) {
                list++;
                *list += (s32)b;
                list++;
            }
        }
    }
}

/* ... and back. */
void modelFileToOffsets(void *file) {
    s32 *h = file;
    s32 n, cnt, lim, lim2;
    s32 *entry, *list;
    s32 *base;

    n = h[0];
    base = h;
    if (n < 0) {
        return;
    }
    entry = h + 4;
    cnt = n;
    cnt--;
    h[2] -= (s32)h;
    h[3] -= (s32)h;
    if (n != 0) {
        lim = -1;
        do {
            list = (s32 *)*entry;
            *entry = (s32)list - (s32)base;
            entry++;
            n = *list;
            n--;
            list++;
            if (n != lim) {
                lim2 = -1;
                do {
                    list++;
                    *list -= (s32)base;
                    n--;
                    list++;
                } while (n != lim2);
            }
            cnt--;
        } while (cnt != lim);
    }
    h[0] |= 0x80000000;
}

#define INIT_MODEL(o, file, i)                                  \
    o->m.prims = ((s32 **)file)[i + 4];     /* file->prims[i] */ \
    o->m.verts = file->verts;                                   \
    o->m.faces = file->faces;                                      \
    *(s32 *)&o->m.nverts = *(s32 *)&file->nverts;               \
    o->m.normals = 0;                                           \
    o->m.faceNormals = 0;                                       \
    o->m.unused18 = o->m.flags = 0;                             \
    o->m.uvAdd = o->m.depth = 0;                                  \
    o->m.blend = 0;                                             \
    *(s32 *)&o->m.color = 0x808080;                             \
    for (j = 0; j < 6; j++) {                                   \
        o->box[j].vx = o->box[j].vy = o->box[j].vz = 0;         \
    }                                                           \
    modelResetDraw(&o->m)

/* Make a model from number i of a file; top: at which end of the memory. */
Model *modelCreate(void *file, s32 i, s32 top) {
    ModelObject *object = memAlloc(sizeof(ModelObject), top, 4);
    ModelFile *modelFile = file;
    s32 j;

    INIT_MODEL(object, modelFile, i);
    return &object->m;
}

/* The same in the memory from object to end; returns what is behind it. */
ModelObject *modelCreateAt(ModelFile *file, s32 i, ModelObject *object, ModelObject *end) {
    s32 j;

    if (end < object + 1) {
        errorPrint(gNoMemoryText);
    }
    INIT_MODEL(object, file, i);
    return object + 1;
}

/* Free a model. */
void modelFree(Model *model) {
    if (model != NULL) {
        if (model->normals != NULL) {
            memFree(model->normals);
        }
        if (model->faceNormals != NULL) {
            memFree(model->faceNormals);
        }
        memFree(model);
    }
}

/* Set flags (MODEL_...), ... */
void modelSetFlags(Model *model, s32 flags) {
    model->flags |= flags;
}

/* ... clear them. */
void modelClearFlags(Model *model, s32 flags) {
    model->flags &= ~flags;
}

/* The color of the whole model. */
void modelSetColor(Model *model, CVECTOR *color) {
    memcpy(&model->color, color, sizeof(CVECTOR));
}

/* The way to blend, as in the packets. */
void modelSetBlend(Model *model, s32 blend) {
    model->blend = (blend & 3) << 5;
}

/* Nearer (below 0) or farther than it is. */
void modelSetDepth(Model *model, s32 depth) {
    model->depth = depth;
}

/* What draws it, ... */
void modelSetDraw(Model *model, void *draw) {
    ((ModelObject *)model)->draw = draw;
}

/* ... as usual. */
void modelResetDraw(Model *model) {
    ((ModelObject *)model)->draw = modelDrawNormal;
}

/* How many faces, ... */
void modelCountFaces(Model *model, s32 *faces) {
    *faces = model->nfaces;
}

/* ... bytes the corners of all models in this file need, ... */
void modelFileVertsSize(void *file, s32 *size) {
    *size = ((ModelFile *)file)->nfaces * sizeof(SVECTOR);
}

/* ... corners. */
void modelCountVerts(Model *model, s32 *verts) {
    *verts = model->nverts;
}

/* The normal of a face. */
s32 calcFaceNormal(SVECTOR *corner0, SVECTOR *corner1, SVECTOR *corner2, SVECTOR *normal) {
    Vec3 side1, side2, cross;
    s32 normalShift;

    side1.vx = corner1->vx - corner0->vx;
    side1.vy = corner1->vy - corner0->vy;
    side1.vz = corner1->vz - corner0->vz;
    side2.vx = corner2->vx - corner0->vx;
    side2.vy = corner2->vy - corner0->vy;
    side2.vz = corner2->vz - corner0->vz;
    normalShift = gNormalShift;
    OuterProduct0((VECTOR *)&side1, (VECTOR *)&side2, (VECTOR *)&cross);
    cross.vx >>= normalShift;
    cross.vy >>= normalShift;
    cross.vz >>= normalShift;
    return VectorNormalS((VECTOR *)&cross, normal);
}

void moveTextureFT3(ModelFT3 *, s32 count, s32 x, s32 y);
void moveTextureGT3(ModelGT3 *, s32 count, s32 x, s32 y);
void moveTextureFT4(ModelFT4 *, s32 count, s32 x, s32 y);
void moveTextureGT4(ModelGT4 *, s32 count, s32 x, s32 y);
/* Its texture has another place now: add this to x and y. */
void modelMoveTexture(Model *model, s32 x, s32 y) {
    s32 *words = model->prims;
    s32 n = *words++;
    s32 id, count;
    void *prim;

    while (--n != -1) {
        id = *words++;
        prim = (void *)*words++;
        count = id >> 16;
        switch (id & 0x3C) {
        case 0x20:
            break;
        case 0x24:
            moveTextureFT3(prim, count, x, y);
            break;
        case 0x34:
            moveTextureGT3(prim, count, x, y);
            break;
        case 0x2C:
            moveTextureFT4(prim, count, x, y);
            break;
        case 0x3C:
            moveTextureGT4(prim, count, x, y);
            break;
        }
    }
}

#define MOVE_TPAGE(type)                                                                                               \
    s32 tx, ty;                                                                                                        \
    u32 w, t;                                                                                                          \
                                                                                                                       \
    do {                                                                                                               \
        w = *(u32 *)prim->uv1;                                                                                         \
        count--;                                                                                                       \
        t = w >> 16;                                                                                                   \
        tx = (t << 6) & 0x3C0;                                                                                         \
        ty = (t << 4) & 0x100;                                                                                         \
        tx += x;                                                                                                       \
        ty += y;                                                                                                       \
        *(u32 *)prim->uv1 = (w & 0xFFE0FFFF) | (((ty & 0x100) >> 4 | (tx & 0x3FF) >> 6 | (ty & 0x200) << 2) << 16);    \
        prim++;                                                                                                        \
    } while (count != 0)

/* Move the texture page of textured triangles by x, y. */
void moveTextureFT3(ModelFT3 *prim, s32 count, s32 x, s32 y) {
    MOVE_TPAGE(ModelFT3);
}

/* Move the texture page of shaded textured triangles by x, y. */
void moveTextureGT3(ModelGT3 *prim, s32 count, s32 x, s32 y) {
    MOVE_TPAGE(ModelGT3);
}

/* Move the texture page of textured quads by x, y. */
void moveTextureFT4(ModelFT4 *prim, s32 count, s32 x, s32 y) {
    MOVE_TPAGE(ModelFT4);
}

/* Move the texture page of shaded textured quads by x, y. */
void moveTextureGT4(ModelGT4 *prim, s32 count, s32 x, s32 y) {
    MOVE_TPAGE(ModelGT4);
}

void setClutFT3(ModelFT3 *, s32 count, s32 x, s32 y);
void setClutGT3(ModelGT3 *, s32 count, s32 x, s32 y);
void setClutFT4(ModelFT4 *, s32 count, s32 x, s32 y);
void setClutGT4(ModelGT4 *, s32 count, s32 x, s32 y);
/* The colors of its texture are there now. */
void modelSetClut(Model *model, s32 x, s32 y) {
    s32 *words = model->prims;
    s32 n = *words++;
    s32 id, count;
    void *prim;

    while (--n != -1) {
        id = *words++;
        prim = (void *)*words++;
        count = id >> 16;
        switch (id & 0x3C) {
        case 0x20:
            break;
        case 0x24:
            setClutFT3(prim, count, x, y);
            break;
        case 0x34:
            setClutGT3(prim, count, x, y);
            break;
        case 0x2C:
            setClutFT4(prim, count, x, y);
            break;
        case 0x3C:
            setClutGT4(prim, count, x, y);
            break;
        }
    }
}

#define SET_CLUT(type)                                   \
    s32 clut = ((y << 6) | ((x >> 4) & 0x3F)) << 16;     \
                                                         \
    do {                                                 \
        count--;                                         \
        *(s32 *)prim->uv0 = *(u16 *)prim->uv0 | clut;    \
        prim++;                                          \
    } while (count != 0)

/* Set the palette of textured triangles. */
void setClutFT3(ModelFT3 *prim, s32 count, s32 x, s32 y) {
    SET_CLUT(ModelFT3);
}

/* Set the palette of shaded textured triangles. */
void setClutGT3(ModelGT3 *prim, s32 count, s32 x, s32 y) {
    SET_CLUT(ModelGT3);
}

/* Set the palette of textured quads. */
void setClutFT4(ModelFT4 *prim, s32 count, s32 x, s32 y) {
    SET_CLUT(ModelFT4);
}

/* Set the palette of shaded textured quads. */
void setClutGT4(ModelGT4 *prim, s32 count, s32 x, s32 y) {
    SET_CLUT(ModelGT4);
}

void applyUvAddFT3(Model *, ModelFT3 *, s32 count);
void applyUvAddGT3(Model *, ModelGT3 *, s32 count);
void applyUvAddFT4(Model *, ModelFT4 *, s32 count);
void applyUvAddGT4(Model *, ModelGT4 *, s32 count);
/* Move it inside its texture page by Model.uvAdd. */
void modelApplyUvAdd(Model *model) {
    s32 *words = model->prims;
    s32 n = *words++;

    while (--n != -1) {
        s32 id = *words++;
        void *prim = (void *)*words++;
        s32 count = id >> 16;

        switch (id & 0x3C) {
        case 0x20:
            break;
        case 0x24:
            applyUvAddFT3(model, prim, count);
            break;
        case 0x34:
            applyUvAddGT3(model, prim, count);
            break;
        case 0x2C:
            applyUvAddFT4(model, prim, count);
            break;
        case 0x3C:
            applyUvAddGT4(model, prim, count);
            break;
        }
    }
}

#define MOVE_UV3(type)               \
    u16 add = model->uvAdd;                \
                                     \
    do {                             \
        count--;                     \
        *(s32 *)prim->uv0 += add;    \
        *(s32 *)prim->uv1 += add;    \
        *(s32 *)prim->uv2 += add;    \
        prim++;                      \
    } while (count != 0)

/* Move the texture of textured triangles inside its page by Model.uvAdd. */
void applyUvAddFT3(Model *model, ModelFT3 *prim, s32 count) {
    MOVE_UV3(ModelFT3);
}

/* Move the texture of shaded textured triangles inside its page by Model.uvAdd. */
void applyUvAddGT3(Model *model, ModelGT3 *prim, s32 count) {
    MOVE_UV3(ModelGT3);
}

#define MOVE_UV4(type)                             \
    u16 add = model->uvAdd;                              \
                                                   \
    do {                                           \
        count--;                                   \
        *(s32 *)prim->uv0 += add;                  \
        *(s32 *)prim->uv1 += add;                  \
        *(s32 *)prim->uv2 += (add << 16) | add;    \
        prim++;                                    \
    } while (count != 0)

/* Move the texture of textured quads inside its page by Model.uvAdd. */
void applyUvAddFT4(Model *model, ModelFT4 *prim, s32 count) {
    MOVE_UV4(ModelFT4);
}

/* Move the texture of shaded textured quads inside its page by Model.uvAdd. */
void applyUvAddGT4(Model *model, ModelGT4 *prim, s32 count) {
    MOVE_UV4(ModelGT4);
}

/* "The normals of the polygons are not computed yet." */
const char gBadPolygonText[] = "\203\174\203\212\203\123\203\223\226\100\220\374\202\360\202\334\202\276\213\201\202\337\202\304\202\310\202\242\202\305\202\267\201\102\012";
/* "There is no memory for the normals of the corners." */
const char gBadVertexText[] = "\222\270\223\137\226\100\220\374\203\146\201\133\203\136\202\314\203\201\203\202\203\212\202\252\212\155\225\333\202\263\202\352\202\304\202\334\202\271\202\361\201\102\012";
void addNormalsF3(PrimList *, SVECTOR *faces, SVECTOR *normals);
void addNormalsFT3(PrimList *, SVECTOR *faces, SVECTOR *normals);
void addNormalsG3(PrimList *, SVECTOR *faces, SVECTOR *normals);
void addNormalsGT3(PrimList *, SVECTOR *faces, SVECTOR *normals);
void addNormalsF4(PrimList *, SVECTOR *faces, SVECTOR *normals);
void addNormalsFT4(PrimList *, SVECTOR *faces, SVECTOR *normals);
void addNormalsG4(PrimList *, SVECTOR *faces, SVECTOR *normals);
void addNormalsGT4(PrimList *, SVECTOR *faces, SVECTOR *normals);
/* The normals of the corners: from those of the faces around each. */
void modelCalcVertNormals(Model *model) {
    PrimList *prims;
    SVECTOR *normals;
    SVECTOR *faces = model->faceNormals;
    s32 n;
    s32 k;

    if (faces == NULL) {
        errorPrint((char *)gBadPolygonText);
        return;
    }
    normals = model->normals;
    if (normals == NULL) {
        errorPrint((char *)gBadVertexText);
        return;
    }
    k = model->nverts;
    while ((u32)k-- > 0) {
        ((s32 *)normals)[1] = 0;
        ((s32 *)normals)[0] = 0;
        normals++;
    }
    gNormalFace = 0;
    prims = (PrimList *)model->prims;
    normals = model->normals;
    n = *(s32 *)prims;
    prims = (PrimList *)((s32 *)prims + 1);
    while (--n != -1) {
        switch (*(s32 *)prims & 0x3C) {
        case 0x20:
            addNormalsF3(prims, faces, normals);
            break;
        case 0x24:
            addNormalsFT3(prims, faces, normals);
            break;
        case 0x30:
            addNormalsG3(prims, faces, normals);
            break;
        case 0x34:
            addNormalsGT3(prims, faces, normals);
            break;
        case 0x28:
            addNormalsF4(prims, faces, normals);
            break;
        case 0x2C:
            addNormalsFT4(prims, faces, normals);
            break;
        case 0x38:
            addNormalsG4(prims, faces, normals);
            break;
        case 0x3C:
            addNormalsGT4(prims, faces, normals);
            break;
        }
        prims++;
    }
}

/* The way it is written (for the compiler the number comes first) is how the original has it. */
#define CORNER(list, i) ((SVECTOR *)((i) * 8 + (s32)(list)))
#define ADD_NORMAL(to, face)    \
    (to).vx += (face).vx;       \
    (to).vy += (face).vy;       \
    (to).vz += (face).vz

/* Add the normals of these faces to their corners. i01, i2: where the numbers of the corners are. */
#define ADD_TRIANGLES(type, i01, i2)                    \
    s32 face = gNormalFace;                              \
    s32 n = prims->count;                                   \
    type *prim = prims->data;                               \
    s32 c, a, b;                                        \
                                                        \
    while (--n != -1) {                                 \
        a = *(s32 *)&prim->i01;                         \
        c = prim->i2;                                   \
        prim++;                                         \
        b = a >> 16;                                    \
        a &= 0xFFFF;                                    \
        ADD_NORMAL(normals[a], faces[face]);            \
        ADD_NORMAL(normals[b], faces[face]);            \
        ADD_NORMAL(normals[c], faces[face]);            \
        face++;                                         \
        VectorNormalSS(&normals[a], &normals[a]);       \
        VectorNormalSS(&normals[b], &normals[b]);       \
        VectorNormalSS(&normals[c], &normals[c]);       \
    }                                                   \
    gNormalFace = face

/* Add the normals of plain triangles to their corners. */
void addNormalsF3(PrimList *prims, SVECTOR *faces, SVECTOR *normals) {
    ADD_TRIANGLES(ModelF3, i[0], i[2]);
}

/* Add the normals of textured triangles to their corners. */
void addNormalsFT3(PrimList *prims, SVECTOR *faces, SVECTOR *normals) {
    ADD_TRIANGLES(ModelFT3, i0, i2);
}

/* Add the normals of shaded triangles to their corners. */
void addNormalsG3(PrimList *prims, SVECTOR *faces, SVECTOR *normals) {
    ADD_TRIANGLES(ModelG3, i[0], i[2]);
}

/* Add the normals of shaded textured triangles to their corners. */
void addNormalsGT3(PrimList *prims, SVECTOR *faces, SVECTOR *normals) {
    ADD_TRIANGLES(ModelGT3, i0, i2);
}

#define ADD_QUADS(type)                                 \
    s32 face, n;                                        \
    type *prim;                                         \
    s32 i01, i23;                                       \
    SVECTOR *a, *b, *c, *d;                             \
                                                        \
    face = gNormalFace;                                  \
    n = prims->count;                                       \
    prim = prims->data;                                     \
    while (--n != -1) {                                 \
        i01 = *(s32 *)&prim->i[0];                      \
        i23 = *(s32 *)&prim->i[2];                      \
        prim++;                                         \
        a = CORNER(normals, i01 & 0xFFFF);                           \
        b = CORNER(normals, i01 >> 16);                              \
        c = CORNER(normals, i23 & 0xFFFF);                           \
        d = CORNER(normals, i23 >> 16);                              \
        ADD_NORMAL(*a, faces[face]);                    \
        ADD_NORMAL(*b, faces[face]);                    \
        ADD_NORMAL(*c, faces[face]);                    \
        ADD_NORMAL(*d, faces[face]);                    \
        face++;                                         \
        VectorNormalSS(a, a);                           \
        VectorNormalSS(b, b);                           \
        VectorNormalSS(c, c);                           \
        VectorNormalSS(d, d);                           \
    }                                                   \
    gNormalFace = face

/* Add the normals of plain quads to their corners. */
void addNormalsF4(PrimList *prims, SVECTOR *faces, SVECTOR *normals) {
    ADD_QUADS(ModelF4);
}

/* Add the normals of textured quads to their corners. */
void addNormalsFT4(PrimList *prims, SVECTOR *faces, SVECTOR *normals) {
    ADD_QUADS(ModelFT4);
}

/* Add the normals of shaded quads to their corners. */
void addNormalsG4(PrimList *prims, SVECTOR *faces, SVECTOR *normals) {
    ADD_QUADS(ModelG4);
}

/* Add the normals of shaded textured quads to their corners. */
void addNormalsGT4(PrimList *prims, SVECTOR *faces, SVECTOR *normals) {
    ADD_QUADS(ModelGT4);
}

/* Compute the normals of the corners in new memory (its message has the name of Kz_modelGetNormalPolygon as well), ... */
void modelMakeVertNormals(Model *model, s32 top) {
    if (model->normals == NULL) {
        model->normals = memAlloc(model->nverts * sizeof(SVECTOR), top, 4);
        if (model->normals == NULL) {
            errorPrint("Kz_modelGetNormalPolygon()\n  \x92\xB8\x93_\x96@\x90\xFC\x83""f\x81[\x83^\x82\xCC\x83\x81\x83\x82\x83\x8A\x82\xF0\x8Am\x95\xDB\x82\xC5\x82\xAB\x82\xC8\x82\xA2\x82\xC5\x82\xB7\x81""B\n");    /* "can't get memory for the data of the corners' normals" */
        } else {
            modelCalcVertNormals(model);
        }
    }
}

/* ... in the memory from mem to end; returns what is behind them (bug: but with the number of faces). */
SVECTOR *modelMakeVertNormalsAt(Model *model, SVECTOR *mem, SVECTOR *end) {
    if (model->normals == NULL) {
        if (end < mem + model->nverts) {
            errorPrint("Kz_modelSetNormalPolygon()\n  \x92\xB8\x93_\x96@\x90\xFC\x83""f\x81[\x83^\x82\xAA\x93\xFC\x82\xE8\x82\xAB\x82\xE7\x82\xC8\x82\xA2\x82\xC5\x82\xB7\x81""B\n", mem, end);    /* "they don't fit" */
        } else {
            model->normals = mem;
            modelCalcVertNormals(model);
            return mem + model->nfaces;
        }
    }
}

SVECTOR *calcNormalsF3(Model *, PrimList *, SVECTOR *out);
SVECTOR *calcNormalsFT3(Model *, PrimList *, SVECTOR *out);
SVECTOR *calcNormalsG3(Model *, PrimList *, SVECTOR *out);
SVECTOR *calcNormalsGT3(Model *, PrimList *, SVECTOR *out);
SVECTOR *calcNormalsF4(Model *, PrimList *, SVECTOR *out);
SVECTOR *calcNormalsFT4(Model *, PrimList *, SVECTOR *out);
SVECTOR *calcNormalsG4(Model *, PrimList *, SVECTOR *out);
SVECTOR *calcNormalsGT4(Model *, PrimList *, SVECTOR *out);
/* The normals of the faces. The names with Kz_ are those of the developers, from the messages here. */
void Kz_modelCalcNormalPolygon(Model *model) {
    SVECTOR *out;
    PrimList *prims;
    s32 n;

    if (model->faceNormals == NULL) {
        errorPrint("Kz_modelCalcNormalPolygon()\n  \226\100\220\374\203\146\201\133\203\136\227\314\210\346\202\252\212\155\225\333\202\263\202\352\202\304\202\334\202\271\202\361\201\102\n");    /* "there is no memory for the normals" */
        return;
    }
    out = model->faceNormals;
    prims = (PrimList *)model->prims;
    n = *(s32 *)prims;
    prims = (PrimList *)((s32 *)prims + 1);
    while (--n != -1) {
        switch (*(s32 *)prims & 0x3C) {
        case 0x20:
            out = calcNormalsF3(model, prims, out);
            break;
        case 0x24:
            out = calcNormalsFT3(model, prims, out);
            break;
        case 0x30:
            out = calcNormalsG3(model, prims, out);
            break;
        case 0x34:
            out = calcNormalsGT3(model, prims, out);
            break;
        case 0x28:
            out = calcNormalsF4(model, prims, out);
            break;
        case 0x2C:
            out = calcNormalsFT4(model, prims, out);
            break;
        case 0x38:
            out = calcNormalsG4(model, prims, out);
            break;
        case 0x3C:
            out = calcNormalsGT4(model, prims, out);
            break;
        }
        prims++;
    }
}

/* first: where the numbers of the first two corners are, other: the third corner, of a quad the last one. */
#define FACE_NORMALS(type, first, other)                                                                    \
    s32 n = prims->count;                                                                                       \
    type *prim;                                                                                             \
    s32 i0 = (s32)prims->data;                                                                                  \
    SVECTOR *verts = model->verts;                                                                              \
    s32 i01, last;                                                                                          \
                                                                                                            \
    prim = (type *)i0; /* FAKE: through i0, only decides the registers */                                   \
    while (--n != -1) {                                                                                     \
        i01 = *(s32 *)&prim->first;                                                                         \
        last = other;                                                                                       \
        prim++;                                                                                             \
        i0 = i01 & 0xFFFF;                                                                                  \
        i0 *= 8;                                                                                            \
        calcFaceNormal(CORNER(verts, i01 >> 16), (SVECTOR *)(i0 + (s32)verts), CORNER(verts, last), out);    \
        out++;                                                                                              \
    }                                                                                                       \
    return out

/* Work out the normals of plain triangles; returns where the next ones go. */
SVECTOR *calcNormalsF3(Model *model, PrimList *prims, SVECTOR *out) {
    FACE_NORMALS(ModelF3, i[0], prim->i[2]);
}

/* Work out the normals of textured triangles; returns where the next ones go. */
SVECTOR *calcNormalsFT3(Model *model, PrimList *prims, SVECTOR *out) {
    FACE_NORMALS(ModelFT3, i0, *(s32 *)prim->uv2 >> 16);
}

/* Work out the normals of shaded triangles; returns where the next ones go. */
SVECTOR *calcNormalsG3(Model *model, PrimList *prims, SVECTOR *out) {
    FACE_NORMALS(ModelG3, i[0], prim->i[2]);
}

/* Work out the normals of shaded textured triangles; returns where the next ones go. */
SVECTOR *calcNormalsGT3(Model *model, PrimList *prims, SVECTOR *out) {
    FACE_NORMALS(ModelGT3, i0, *(s32 *)prim->uv2 >> 16);
}

/* Work out the normals of plain quads; returns where the next ones go. */
SVECTOR *calcNormalsF4(Model *model, PrimList *prims, SVECTOR *out) {
    FACE_NORMALS(ModelF4, i[0], *(s32 *)&prim->i[2] >> 16);
}

/* Work out the normals of textured quads; returns where the next ones go. */
SVECTOR *calcNormalsFT4(Model *model, PrimList *prims, SVECTOR *out) {
    FACE_NORMALS(ModelFT4, i[0], *(s32 *)&prim->i[2] >> 16);
}

/* Work out the normals of shaded quads; returns where the next ones go. */
SVECTOR *calcNormalsG4(Model *model, PrimList *prims, SVECTOR *out) {
    FACE_NORMALS(ModelG4, i[0], *(s32 *)&prim->i[2] >> 16);
}

/* Work out the normals of shaded textured quads; returns where the next ones go. */
SVECTOR *calcNormalsGT4(Model *model, PrimList *prims, SVECTOR *out) {
    FACE_NORMALS(ModelGT4, i[0], *(s32 *)&prim->i[2] >> 16);
}

/* Compute the normals of the faces in new memory, ... */
void Kz_modelGetNormalPolygon(Model *model, s32 top) {
    if (model->faceNormals == NULL) {
        model->faceNormals = memAlloc(model->nfaces * sizeof(SVECTOR), top, 4);
        if (model->faceNormals == NULL) {
            errorPrint("Kz_modelGetNormalPolygon()\n  \x83|\x83\x8A\x83S\x83\x93\x96@\x90\xFC\x83""f\x81[\x83^\x82\xCC\x83\x81\x83\x82\x83\x8A\x82\xF0\x8Am\x95\xDB\x82\xC5\x82\xAB\x82\xC8\x82\xA2\x82\xC5\x82\xB7\x81""B\n");    /* "can't get memory for the data of the polygons' normals" */
        } else {
            Kz_modelCalcNormalPolygon(model);
        }
    }
}

/* ... in the memory from mem to end; returns what is behind them. */
SVECTOR *Kz_modelSetNormalPolygon(Model *model, SVECTOR *mem, SVECTOR *end) {
    if (model->faceNormals == NULL) {
        if (end < mem + model->nfaces) {
            errorPrint("Kz_modelSetNormalPolygon()\n  \x83|\x83\x8A\x83S\x83\x93\x96@\x90\xFC\x83" "f\x81[\x83^\x82\xAA\x93\xFC\x82\xE8\x82\xAB\x82\xE7\x82\xC8\x82\xA2\x82\xC5\x82\xB7\x81" "B\n", mem, end);    /* "they don't fit" */
        } else {
            model->faceNormals = mem;
            Kz_modelCalcNormalPolygon(model);
            return mem + model->nfaces;
        }
    }
}
