/* Models (the developers' names begin with "Kz_model": probably Kazumi Kobayashi), characters with their
 * animations and scripts, scenery. */
#include "battle.h"
#include "game.h"

/* RES_MODEL_DATA */
typedef struct {
    s32 count;                          /* below 0: the pointers are still offsets from here */
    u16 nverts, nfaces;
    SVECTOR *verts;
    void *faces;                        /* the first primitive of all */
    s32 *prims[1];                      /* of each model */
} ModelFile;
/* A model as modelCreate makes it. */
typedef struct {
    Model m;
    SVECTOR box[6];                     /* a box around it (five points) and before them its middle */
    void (*draw)();                     /* 0x58 */
} ModelObject;

extern char gNoMemoryText[];               /* "Not enough memory." */
extern s32 gNormalFace;                  /* number of the face, for modelCalcVertNormals */
extern s32 gNormalShift;                  /* shift for the edges of a face, so that OuterProduct0 does not overflow */
void modelResetDraw(Model *);

/* Offsets of a model file to pointers, ... */
void modelFileToPointers(void *file) {
    s32 *h = file;
    s32 n, cnt, j;
    s32 *p, *q;
    s32 *b;

    b = h;
    if (h[0] < 0) {
        n = h[0] & 0x7FFFFFFF;
        cnt = (s32)(h + 4); /* FAKE: through cnt, only decides the registers */
        p = (s32 *)cnt;
        cnt = n - 1;
        h[0] = n;
        h[2] += (s32)h;
        h[3] += (s32)h;
        for (; cnt != -1; cnt--) {
            *p += (s32)b;
            q = (s32 *)*p;
            p++;
            j = *q;
            j--;
            q++;
            for (; j != -1; j--) {
                q++;
                *q += (s32)b;
                q++;
            }
        }
    }
}

/* ... and back. */
void modelFileToOffsets(void *file) {
    s32 *h = file;
    s32 n, cnt, lim, lim2;
    s32 *p, *q;
    s32 *base;

    n = h[0];
    base = h;
    if (n < 0) {
        return;
    }
    p = h + 4;
    cnt = n;
    cnt--;
    h[2] -= (s32)h;
    h[3] -= (s32)h;
    if (n != 0) {
        lim = -1;
        do {
            q = (s32 *)*p;
            *p = (s32)q - (s32)base;
            p++;
            n = *q;
            n--;
            q++;
            if (n != lim) {
                lim2 = -1;
                do {
                    q++;
                    *q -= (s32)base;
                    n--;
                    q++;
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
    ModelObject *o = memAlloc(sizeof(ModelObject), top, 4);
    ModelFile *f = file;
    s32 j;

    INIT_MODEL(o, f, i);
    return &o->m;
}

/* The same in the memory from o to end; returns what is behind it. */
ModelObject *modelCreateAt(ModelFile *f, s32 i, ModelObject *o, ModelObject *end) {
    s32 j;

    if (end < o + 1) {
        errorPrint(gNoMemoryText);
    }
    INIT_MODEL(o, f, i);
    return o + 1;
}

/* Free a model. */
void modelFree(Model *m) {
    if (m != NULL) {
        if (m->normals != NULL) {
            memFree(m->normals);
        }
        if (m->faceNormals != NULL) {
            memFree(m->faceNormals);
        }
        memFree(m);
    }
}

/* Set flags (MODEL_...), ... */
void modelSetFlags(Model *m, s32 flags) {
    m->flags |= flags;
}

/* ... clear them. */
void modelClearFlags(Model *m, s32 flags) {
    m->flags &= ~flags;
}

/* The color of the whole model. */
void modelSetColor(Model *m, CVECTOR *color) {
    memcpy(&m->color, color, sizeof(CVECTOR));
}

/* The way to blend, as in the packets. */
void modelSetBlend(Model *m, s32 blend) {
    m->blend = (blend & 3) << 5;
}

/* Nearer (below 0) or farther than it is. */
void modelSetDepth(Model *m, s32 depth) {
    m->depth = depth;
}

/* What draws it, ... */
void modelSetDraw(Model *m, void *draw) {
    ((ModelObject *)m)->draw = draw;
}

/* ... as usual. */
void modelResetDraw(Model *m) {
    ((ModelObject *)m)->draw = modelDrawNormal;
}

/* How many faces, ... */
void modelCountFaces(Model *m, s32 *faces) {
    *faces = m->nfaces;
}

/* ... bytes the corners of all models in this file need, ... */
void modelFileVertsSize(void *file, s32 *size) {
    *size = ((ModelFile *)file)->nfaces * sizeof(SVECTOR);
}

/* ... corners. */
void modelCountVerts(Model *m, s32 *verts) {
    *verts = m->nverts;
}

/* The normal of a face. */
s32 calcFaceNormal(SVECTOR *p0, SVECTOR *p1, SVECTOR *p2, SVECTOR *normal) {
    Vec3 a, b, c;
    s32 s;

    a.vx = p1->vx - p0->vx;
    a.vy = p1->vy - p0->vy;
    a.vz = p1->vz - p0->vz;
    b.vx = p2->vx - p0->vx;
    b.vy = p2->vy - p0->vy;
    b.vz = p2->vz - p0->vz;
    s = gNormalShift;
    OuterProduct0((VECTOR *)&a, (VECTOR *)&b, (VECTOR *)&c);
    c.vx >>= s;
    c.vy >>= s;
    c.vz >>= s;
    return VectorNormalS((VECTOR *)&c, normal);
}

void moveTextureFT3(ModelFT3 *, s32 count, s32 x, s32 y);
void moveTextureGT3(ModelGT3 *, s32 count, s32 x, s32 y);
void moveTextureFT4(ModelFT4 *, s32 count, s32 x, s32 y);
void moveTextureGT4(ModelGT4 *, s32 count, s32 x, s32 y);
/* Its texture has another place now: add this to x and y. */
void modelMoveTexture(Model *m, s32 x, s32 y) {
    s32 *p = m->prims;
    s32 n = *p++;
    s32 id, count;
    void *prim;

    while (--n != -1) {
        id = *p++;
        prim = (void *)*p++;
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

const s32 gUvJumpPad = 0; /* aligns the jump table */
void setClutFT3(ModelFT3 *, s32 count, s32 x, s32 y);
void setClutGT3(ModelGT3 *, s32 count, s32 x, s32 y);
void setClutFT4(ModelFT4 *, s32 count, s32 x, s32 y);
void setClutGT4(ModelGT4 *, s32 count, s32 x, s32 y);
/* The colors of its texture are there now. */
void modelSetClut(Model *m, s32 x, s32 y) {
    s32 *p = m->prims;
    s32 n = *p++;
    s32 id, count;
    void *prim;

    while (--n != -1) {
        id = *p++;
        prim = (void *)*p++;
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

const s32 pad_8008E5A4 = 0; /* aligns the jump table */
void applyUvAddFT3(Model *, ModelFT3 *, s32 count);
void applyUvAddGT3(Model *, ModelGT3 *, s32 count);
void applyUvAddFT4(Model *, ModelFT4 *, s32 count);
void applyUvAddGT4(Model *, ModelGT4 *, s32 count);
/* Move it inside its texture page by Model.uvAdd. */
void modelApplyUvAdd(Model *m) {
    s32 *p = m->prims;
    s32 n = *p++;

    while (--n != -1) {
        s32 id = *p++;
        void *prim = (void *)*p++;
        s32 count = id >> 16;

        switch (id & 0x3C) {
        case 0x20:
            break;
        case 0x24:
            applyUvAddFT3(m, prim, count);
            break;
        case 0x34:
            applyUvAddGT3(m, prim, count);
            break;
        case 0x2C:
            applyUvAddFT4(m, prim, count);
            break;
        case 0x3C:
            applyUvAddGT4(m, prim, count);
            break;
        }
    }
}

#define MOVE_UV3(type)               \
    u16 add = m->uvAdd;                \
                                     \
    do {                             \
        count--;                     \
        *(s32 *)prim->uv0 += add;    \
        *(s32 *)prim->uv1 += add;    \
        *(s32 *)prim->uv2 += add;    \
        prim++;                      \
    } while (count != 0)

/* Move the texture of textured triangles inside its page by Model.uvAdd. */
void applyUvAddFT3(Model *m, ModelFT3 *prim, s32 count) {
    MOVE_UV3(ModelFT3);
}

/* Move the texture of shaded textured triangles inside its page by Model.uvAdd. */
void applyUvAddGT3(Model *m, ModelGT3 *prim, s32 count) {
    MOVE_UV3(ModelGT3);
}

#define MOVE_UV4(type)                             \
    u16 add = m->uvAdd;                              \
                                                   \
    do {                                           \
        count--;                                   \
        *(s32 *)prim->uv0 += add;                  \
        *(s32 *)prim->uv1 += add;                  \
        *(s32 *)prim->uv2 += (add << 16) | add;    \
        prim++;                                    \
    } while (count != 0)

/* Move the texture of textured quads inside its page by Model.uvAdd. */
void applyUvAddFT4(Model *m, ModelFT4 *prim, s32 count) {
    MOVE_UV4(ModelFT4);
}

/* Move the texture of shaded textured quads inside its page by Model.uvAdd. */
void applyUvAddGT4(Model *m, ModelGT4 *prim, s32 count) {
    MOVE_UV4(ModelGT4);
}

/* "The normals of the polygons are not computed yet." */
const char gBadPolygonText[] = "\203\174\203\212\203\123\203\223\226\100\220\374\202\360\202\334\202\276\213\201\202\337\202\304\202\310\202\242\202\305\202\267\201\102\012";
/* "There is no memory for the normals of the corners." */
const char gBadVertexText[] = "\222\270\223\137\226\100\220\374\203\146\201\133\203\136\202\314\203\201\203\202\203\212\202\252\212\155\225\333\202\263\202\352\202\304\202\334\202\271\202\361\201\102\012";
const s32 pad_8008E66C = 0; /* aligns the jump table */
void addNormalsF3(PrimList *, SVECTOR *faces, SVECTOR *normals);
void addNormalsFT3(PrimList *, SVECTOR *faces, SVECTOR *normals);
void addNormalsG3(PrimList *, SVECTOR *faces, SVECTOR *normals);
void addNormalsGT3(PrimList *, SVECTOR *faces, SVECTOR *normals);
void addNormalsF4(PrimList *, SVECTOR *faces, SVECTOR *normals);
void addNormalsFT4(PrimList *, SVECTOR *faces, SVECTOR *normals);
void addNormalsG4(PrimList *, SVECTOR *faces, SVECTOR *normals);
void addNormalsGT4(PrimList *, SVECTOR *faces, SVECTOR *normals);
/* The normals of the corners: from those of the faces around each. */
void modelCalcVertNormals(Model *m) {
    PrimList *p;
    SVECTOR *normals;
    SVECTOR *faces = m->faceNormals;
    s32 n;
    s32 k;

    if (faces == NULL) {
        errorPrint((char *)gBadPolygonText);
        return;
    }
    normals = m->normals;
    if (normals == NULL) {
        errorPrint((char *)gBadVertexText);
        return;
    }
    k = m->nverts;
    while ((u32)k-- > 0) {
        ((s32 *)normals)[1] = 0;
        ((s32 *)normals)[0] = 0;
        normals++;
    }
    gNormalFace = 0;
    p = (PrimList *)m->prims;
    normals = m->normals;
    n = *(s32 *)p;
    p = (PrimList *)((s32 *)p + 1);
    while (--n != -1) {
        switch (*(s32 *)p & 0x3C) {
        case 0x20:
            addNormalsF3(p, faces, normals);
            break;
        case 0x24:
            addNormalsFT3(p, faces, normals);
            break;
        case 0x30:
            addNormalsG3(p, faces, normals);
            break;
        case 0x34:
            addNormalsGT3(p, faces, normals);
            break;
        case 0x28:
            addNormalsF4(p, faces, normals);
            break;
        case 0x2C:
            addNormalsFT4(p, faces, normals);
            break;
        case 0x38:
            addNormalsG4(p, faces, normals);
            break;
        case 0x3C:
            addNormalsGT4(p, faces, normals);
            break;
        }
        p++;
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
    s32 n = p->count;                                   \
    type *prim = p->data;                               \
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
void addNormalsF3(PrimList *p, SVECTOR *faces, SVECTOR *normals) {
    ADD_TRIANGLES(ModelF3, i[0], i[2]);
}

/* Add the normals of textured triangles to their corners. */
void addNormalsFT3(PrimList *p, SVECTOR *faces, SVECTOR *normals) {
    ADD_TRIANGLES(ModelFT3, i0, i2);
}

/* Add the normals of shaded triangles to their corners. */
void addNormalsG3(PrimList *p, SVECTOR *faces, SVECTOR *normals) {
    ADD_TRIANGLES(ModelG3, i[0], i[2]);
}

/* Add the normals of shaded textured triangles to their corners. */
void addNormalsGT3(PrimList *p, SVECTOR *faces, SVECTOR *normals) {
    ADD_TRIANGLES(ModelGT3, i0, i2);
}

#define ADD_QUADS(type)                                 \
    s32 face, n;                                        \
    type *prim;                                         \
    s32 i01, i23;                                       \
    SVECTOR *a, *b, *c, *d;                             \
                                                        \
    face = gNormalFace;                                  \
    n = p->count;                                       \
    prim = p->data;                                     \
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
void addNormalsF4(PrimList *p, SVECTOR *faces, SVECTOR *normals) {
    ADD_QUADS(ModelF4);
}

/* Add the normals of textured quads to their corners. */
void addNormalsFT4(PrimList *p, SVECTOR *faces, SVECTOR *normals) {
    ADD_QUADS(ModelFT4);
}

/* Add the normals of shaded quads to their corners. */
void addNormalsG4(PrimList *p, SVECTOR *faces, SVECTOR *normals) {
    ADD_QUADS(ModelG4);
}

/* Add the normals of shaded textured quads to their corners. */
void addNormalsGT4(PrimList *p, SVECTOR *faces, SVECTOR *normals) {
    ADD_QUADS(ModelGT4);
}

/* Compute the normals of the corners in new memory (its message has the name of Kz_modelGetNormalPolygon as well), ... */
void modelMakeVertNormals(Model *m, s32 top) {
    if (m->normals == NULL) {
        m->normals = memAlloc(m->nverts * sizeof(SVECTOR), top, 4);
        if (m->normals == NULL) {
            errorPrint("Kz_modelGetNormalPolygon()\n  \x92\xB8\x93_\x96@\x90\xFC\x83""f\x81[\x83^\x82\xCC\x83\x81\x83\x82\x83\x8A\x82\xF0\x8Am\x95\xDB\x82\xC5\x82\xAB\x82\xC8\x82\xA2\x82\xC5\x82\xB7\x81""B\n");    /* "can't get memory for the data of the corners' normals" */
        } else {
            modelCalcVertNormals(m);
        }
    }
}

/* ... in the memory from mem to end; returns what is behind them (bug: but with the number of faces). */
SVECTOR *modelMakeVertNormalsAt(Model *m, SVECTOR *mem, SVECTOR *end) {
    if (m->normals == NULL) {
        if (end < mem + m->nverts) {
            errorPrint("Kz_modelSetNormalPolygon()\n  \x92\xB8\x93_\x96@\x90\xFC\x83""f\x81[\x83^\x82\xAA\x93\xFC\x82\xE8\x82\xAB\x82\xE7\x82\xC8\x82\xA2\x82\xC5\x82\xB7\x81""B\n", mem, end);    /* "they don't fit" */
        } else {
            m->normals = mem;
            modelCalcVertNormals(m);
            return mem + m->nfaces;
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
void Kz_modelCalcNormalPolygon(Model *m) {
    SVECTOR *out;
    PrimList *p;
    s32 n;

    if (m->faceNormals == NULL) {
        errorPrint("Kz_modelCalcNormalPolygon()\n  \226\100\220\374\203\146\201\133\203\136\227\314\210\346\202\252\212\155\225\333\202\263\202\352\202\304\202\334\202\271\202\361\201\102\n");    /* "there is no memory for the normals" */
        return;
    }
    out = m->faceNormals;
    p = (PrimList *)m->prims;
    n = *(s32 *)p;
    p = (PrimList *)((s32 *)p + 1);
    while (--n != -1) {
        switch (*(s32 *)p & 0x3C) {
        case 0x20:
            out = calcNormalsF3(m, p, out);
            break;
        case 0x24:
            out = calcNormalsFT3(m, p, out);
            break;
        case 0x30:
            out = calcNormalsG3(m, p, out);
            break;
        case 0x34:
            out = calcNormalsGT3(m, p, out);
            break;
        case 0x28:
            out = calcNormalsF4(m, p, out);
            break;
        case 0x2C:
            out = calcNormalsFT4(m, p, out);
            break;
        case 0x38:
            out = calcNormalsG4(m, p, out);
            break;
        case 0x3C:
            out = calcNormalsGT4(m, p, out);
            break;
        }
        p++;
    }
}

/* first: where the numbers of the first two corners are, other: the third corner, of a quad the last one. */
#define FACE_NORMALS(type, first, other)                                                                    \
    s32 n = p->count;                                                                                       \
    type *prim;                                                                                             \
    s32 i0 = (s32)p->data;                                                                                  \
    SVECTOR *verts = m->verts;                                                                              \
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
SVECTOR *calcNormalsF3(Model *m, PrimList *p, SVECTOR *out) {
    FACE_NORMALS(ModelF3, i[0], prim->i[2]);
}

/* Work out the normals of textured triangles; returns where the next ones go. */
SVECTOR *calcNormalsFT3(Model *m, PrimList *p, SVECTOR *out) {
    FACE_NORMALS(ModelFT3, i0, *(s32 *)prim->uv2 >> 16);
}

/* Work out the normals of shaded triangles; returns where the next ones go. */
SVECTOR *calcNormalsG3(Model *m, PrimList *p, SVECTOR *out) {
    FACE_NORMALS(ModelG3, i[0], prim->i[2]);
}

/* Work out the normals of shaded textured triangles; returns where the next ones go. */
SVECTOR *calcNormalsGT3(Model *m, PrimList *p, SVECTOR *out) {
    FACE_NORMALS(ModelGT3, i0, *(s32 *)prim->uv2 >> 16);
}

/* Work out the normals of plain quads; returns where the next ones go. */
SVECTOR *calcNormalsF4(Model *m, PrimList *p, SVECTOR *out) {
    FACE_NORMALS(ModelF4, i[0], *(s32 *)&prim->i[2] >> 16);
}

/* Work out the normals of textured quads; returns where the next ones go. */
SVECTOR *calcNormalsFT4(Model *m, PrimList *p, SVECTOR *out) {
    FACE_NORMALS(ModelFT4, i[0], *(s32 *)&prim->i[2] >> 16);
}

/* Work out the normals of shaded quads; returns where the next ones go. */
SVECTOR *calcNormalsG4(Model *m, PrimList *p, SVECTOR *out) {
    FACE_NORMALS(ModelG4, i[0], *(s32 *)&prim->i[2] >> 16);
}

/* Work out the normals of shaded textured quads; returns where the next ones go. */
SVECTOR *calcNormalsGT4(Model *m, PrimList *p, SVECTOR *out) {
    FACE_NORMALS(ModelGT4, i[0], *(s32 *)&prim->i[2] >> 16);
}

/* Compute the normals of the faces in new memory, ... */
void Kz_modelGetNormalPolygon(Model *m, s32 top) {
    if (m->faceNormals == NULL) {
        m->faceNormals = memAlloc(m->nfaces * sizeof(SVECTOR), top, 4);
        if (m->faceNormals == NULL) {
            errorPrint("Kz_modelGetNormalPolygon()\n  \x83|\x83\x8A\x83S\x83\x93\x96@\x90\xFC\x83""f\x81[\x83^\x82\xCC\x83\x81\x83\x82\x83\x8A\x82\xF0\x8Am\x95\xDB\x82\xC5\x82\xAB\x82\xC8\x82\xA2\x82\xC5\x82\xB7\x81""B\n");    /* "can't get memory for the data of the polygons' normals" */
        } else {
            Kz_modelCalcNormalPolygon(m);
        }
    }
}

/* ... in the memory from mem to end; returns what is behind them. */
SVECTOR *Kz_modelSetNormalPolygon(Model *m, SVECTOR *mem, SVECTOR *end) {
    if (m->faceNormals == NULL) {
        if (end < mem + m->nfaces) {
            errorPrint("Kz_modelSetNormalPolygon()\n  \x83|\x83\x8A\x83S\x83\x93\x96@\x90\xFC\x83" "f\x81[\x83^\x82\xAA\x93\xFC\x82\xE8\x82\xAB\x82\xE7\x82\xC8\x82\xA2\x82\xC5\x82\xB7\x81" "B\n", mem, end);    /* "they don't fit" */
        } else {
            m->faceNormals = mem;
            Kz_modelCalcNormalPolygon(m);
            return mem + m->nfaces;
        }
    }
}

/* Draw a model. */
void modelDraw(Model *m, u32 *ot) {
    ((ModelObject *)m)->draw(m, ot);
}

void modelDrawNormalF3(Model *, PrimList *, u32 *ot);
void modelDrawNormalG3(Model *, PrimList *, u32 *ot);
void modelDrawNormalF4(Model *, PrimList *, u32 *ot);
void modelDrawNormalG4(Model *, PrimList *, u32 *ot);
void modelDrawNormalFT3(Model *, PrimList *, u32 *ot);
void modelDrawNormalGT3(Model *, PrimList *, u32 *ot);
void modelDrawNormalFT4(Model *, PrimList *, u32 *ot);
void modelDrawNormalGT4(Model *, PrimList *, u32 *ot);
/* Those without a texture need a DR_TPAGE as well. */
void modelDrawNormal(Model *m, u32 *ot) {
    PrimList *e;
    s32 n;
    s32 k;

    if (m->flags & MODEL_HIDDEN) {
        return;
    }
    e = (PrimList *)m->prims;
    n = *(s32 *)e;
    e = (PrimList *)((s32 *)e + 1);
    while (--n != -1) {
        k = (s32)*(u32 *)e >> 16;
        switch (*(u32 *)e & 0x3C) {
        case 0x20:
            if (gPacket + k * (sizeof(POLY_F3) + sizeof(DR_TPAGE)) < gPacketEnd) {
                modelDrawNormalF3(m, e, ot);
            }
            break;
        case 0x30:
            if (gPacket + k * (sizeof(POLY_G3) + sizeof(DR_TPAGE)) < gPacketEnd) {
                modelDrawNormalG3(m, e, ot);
            }
            break;
        case 0x28:
            if (gPacket + k * (sizeof(POLY_F4) + sizeof(DR_TPAGE)) < gPacketEnd) {
                modelDrawNormalF4(m, e, ot);
            }
            break;
        case 0x38:
            if (gPacket + k * (sizeof(POLY_G4) + sizeof(DR_TPAGE)) < gPacketEnd) {
                modelDrawNormalG4(m, e, ot);
            }
            break;
        case 0x24:
            modelDrawNormalFT3(m, e, ot);
            break;
        case 0x34:
            modelDrawNormalGT3(m, e, ot);
            break;
        case 0x2c:
            modelDrawNormalFT4(m, e, ot);
            break;
        case 0x3c:
            modelDrawNormalGT4(m, e, ot);
            break;
        }
        e++;
    }
}

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", modelDrawNormalF3);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", modelDrawNormalFT3);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", modelDrawNormalG3);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", modelDrawNormalGT3);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", modelDrawNormalF4);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", modelDrawNormalFT4);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", modelDrawNormalG4);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", modelDrawNormalGT4);

void modelDrawFogF3(Model *, PrimList *, u32 *ot);
void modelDrawFogF4(Model *, PrimList *, u32 *ot);
void modelDrawFogG3(Model *, PrimList *, u32 *ot);
void modelDrawFogG4(Model *, PrimList *, u32 *ot);
void modelDrawFogFT3(Model *, PrimList *, u32 *ot);
void modelDrawFogGT3(Model *, PrimList *, u32 *ot);
void modelDrawFogFT4(Model *, PrimList *, u32 *ot);
void modelDrawFogGT4(Model *, PrimList *, u32 *ot);
/* The same with fog, for modelSetDraw. */
void modelDrawFog(Model *m, u32 *ot) {
    PrimList *e;
    s32 n;
    s32 k;

    if (m->flags & MODEL_HIDDEN) {
        return;
    }
    e = (PrimList *)m->prims;
    n = *(s32 *)e;
    e = (PrimList *)((s32 *)e + 1);
    while (--n != -1) {
        k = (s32)*(u32 *)e >> 16;
        switch (*(u32 *)e & 0x3C) {
        case 0x20:
            if (gPacket + k * (sizeof(POLY_F3) + sizeof(DR_TPAGE)) < gPacketEnd) {
                modelDrawFogF3(m, e, ot);
            }
            break;
        case 0x28:
            if (gPacket + k * (sizeof(POLY_F4) + sizeof(DR_TPAGE)) < gPacketEnd) {
                modelDrawFogF4(m, e, ot);
            }
            break;
        case 0x30:
            if (gPacket + k * (sizeof(POLY_G3) + sizeof(DR_TPAGE)) < gPacketEnd) {
                modelDrawFogG3(m, e, ot);
            }
            break;
        case 0x38:
            if (gPacket + k * (sizeof(POLY_G4) + sizeof(DR_TPAGE)) < gPacketEnd) {
                modelDrawFogG4(m, e, ot);
            }
            break;
        case 0x24:
            modelDrawFogFT3(m, e, ot);
            break;
        case 0x34:
            modelDrawFogGT3(m, e, ot);
            break;
        case 0x2c:
            modelDrawFogFT4(m, e, ot);
            break;
        case 0x3c:
            modelDrawFogGT4(m, e, ot);
            break;
        }
        e++;
    }
}

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", modelDrawFogF3);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", modelDrawFogFT3);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", modelDrawFogG3);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", modelDrawFogGT3);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", modelDrawFogF4);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", modelDrawFogFT4);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", modelDrawFogG4);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", modelDrawFogGT4);


/* A part with one texture. The corners are sorted by the bones they move with. */
typedef struct {
    u8 *prims, *verts;
    void *normals;        /* 0x08 */
    s32 nsingles;
    SVECTOR *corners;
    struct { u16 count, bone; } singles[1];     /* those with one bone; then come those with two, see meshesToPointers */
} ActorMesh;
/* A motion is the number of its key frames, 2 bits for each bone (1: it turns, 2: it moves) and a pointer to each frame. The first
 * frame has all bones, the others only those with bits. */
typedef struct { s16 vx, vy, vz; } KeyVec;
typedef struct { KeyVec rot, pos; } KeyBone;
#define BITS_WORDS(nbones) (((nbones) * 2 + 31) >> 5)

typedef struct {
    s32 uv01, uv2;                      /* the places in the texture, two bytes each */
    s32 secondColors;                   /* 1: with the second line of the colors */
} ActorFT3;
typedef struct {
    s32 uv01, uv23;
    s32 secondColors, padC;
} ActorFT4;
/* The task of actorMakeWhiteClut. */
typedef struct {
    void *next, *prev, *func;
    Actor *actor;
    s32 loaded;
    u16 *colors;
    RECT r;
} ClutTask;

typedef void (*PoseFunc)(Bone *, KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n);
typedef void (*PoseGetFunc)(KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n, SVECTOR *rot, VECTOR *pos);
extern PoseFunc gPoseBone;
extern PoseGetFunc gPoseGet, gPoseGetLast;
extern VECTOR gNoPlace;               /* 0, 0, 0 */
extern SVECTOR gNoTurn;              /* 0, 0, 0 */
extern MATRIX gPlainMatrix;               /* changes nothing */
void motionsToPointers(void *motions, s32 nbones);
void actorSetup(ActorFile *file, Actor *a);
void actorAddResources(Actor *a);
s32 actorFileCountBones(ActorFile *file);
void actorFileCountVerts(ActorFile *file, s32 *n);
void actorCountCluts(Actor *a, s32 *n);
void whitenColors(u16 *colors, s32 n);
void whiteClutTask(ClutTask *t);
s32 boneCountChildren(ActorFile *file, s32 bone);
void motionKeyBone(Bone *, KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n);
void motionKeyPose(KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n, SVECTOR *rot, VECTOR *pos);
void motionBetweenBone(Bone *, KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n);
void motionBetweenPose(KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n, SVECTOR *rot, VECTOR *pos);
void boneRestMatrix(Actor *a, s32 bone, MATRIX *m);
void boneRestWorldMatrix(Actor *a, s32 bone, MATRIX *m);
void headLookMove(Actor *a, Bone *b, s32 bone);
void actorSetEffectSize(Actor *);
void particleTasksEnd(Actor *);
void actorDrawNormal(Actor *a, u32 *ot);
MATRIX *MulMatrix(MATRIX *m0, MATRIX *m1);
MATRIX *MulMatrix0(MATRIX *m0, MATRIX *m1, MATRIX *m2);
MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
void TransposeMatrix(MATRIX *m0, MATRIX *m1);
void LoadAverage12(VECTOR *v0, VECTOR *v1, s32 p0, s32 p1, VECTOR *v2);

/* Draw a character. */
void actorDraw(Actor *a, u32 *ot) {
    a->draw(a, ot);
}

/* The matrix of each bone, in its parent: from its own turn and place and those of the motion. */
void actorBoneMatrices(Actor *a) {
    SVECTOR v;
    VECTOR s;
    SVECTOR w;
    MATRIX m, n;
    BoneInfo *q;
    s32 zz;
    s32 xy, z, xy2, z2;
    Bone *p = a->bones;
    s32 c = a->nbones;
    s32 i = 0;

    do {
        q = p->info;
        if (!q->flags.b.own) {
            xy = *(s32 *)&q->rx;
            z = *(s32 *)&q->rz;
            xy2 = *(s32 *)&p->rot.vx;
            z2 = *(s32 *)&p->rot.vz;
            {
                s32 x = (s16)xy + (s16)xy2;

                v.vx = x;
            }
            v.vy = (xy >> 16) + (xy2 >> 16);
            v.vz = zz = (s16)z + (s16)z2;
            RotMatrixZYX_gte(&v, &p->local);
        tail:
            s.vx = p->scale.vx;
            s.vy = p->scale.vy;
            s.vz = p->scale.vz;
            ScaleMatrix(&p->local, &s);
            p->local.t[0] = q->tx + p->pos.vx;
            p->local.t[1] = q->ty + p->pos.vy;
            p->local.t[2] = q->tz + p->pos.vz;
        } else if (p->move == NULL) {
            xy = *(s32 *)&q->rx;
            z = *(s32 *)&q->rz;
            xy2 = *(s32 *)&p->rot.vx;
            z2 = *(s32 *)&p->rot.vz;
            {
                s32 x = (s16)xy;

                v.vx = x;
            }
            v.vy = xy >> 16;
            v.vz = z;
            w.vx = xy2;
            w.vy = xy2 >> 16;
            w.vz = z2;
            RotMatrixZYX_gte(&v, &m);
            RotMatrixZYX_gte(&w, &n);
            MulMatrix0(&m, &n, &p->local);
            goto tail;
        } else {
            p->move(a, p, i);
        }
        p++;
        i++;
    } while (--c != 0);
}

/* The matrix of the whole character. */
#define ACTOR_MATRIX(a, m, s, X, Y, Z)          \
    if (gProgramKind == 0) {                      \
        RotMatrix(&a->rot, &m);                 \
    } else {                                    \
        RotMatrixZYX(&a->rot, &m);              \
    }                                           \
    if (gParentMatrix != NULL) {                   \
        MulMatrix2(gParentMatrix, &m);             \
    }                                           \
    s.vx = a->scale.vx;                         \
    s.vy = a->scale.vy;                         \
    s.vz = a->scale.vz;                         \
    ScaleMatrix(&m, &s);                        \
    if (a->flags & ACTOR_MIRROR_X) {            \
        m.m[0][0] = -m.m[0][0];                 \
        m.m[0][1] = -m.m[0][1];                 \
        m.m[0][2] = -m.m[0][2];                 \
    }                                           \
    if (a->flags & ACTOR_MIRROR_Y) {            \
        m.m[1][0] = -m.m[1][0];                 \
        m.m[1][1] = -m.m[1][1];                 \
        m.m[1][2] = -m.m[1][2];                 \
    }                                           \
    if (a->flags & ACTOR_MIRROR_Z) {            \
        m.m[2][0] = -m.m[2][0];                 \
        m.m[2][1] = -m.m[2][1];                 \
        m.m[2][2] = -m.m[2][2];                 \
    }                                           \
    m.t[0] = (X) >> 12;                         \
    m.t[1] = (Y) >> 12;                         \
    m.t[2] = (Z) >> 12

/* The matrix of each bone, in the world. */
void actorWorldMatrices(Actor *a) {
    MATRIX m;
    VECTOR s;
    Bone *p = a->bones;
    s32 c = a->nbones;
    Bone *q;
    s32 n;

    do {
        n = p->info->parent;
        if (n != -1) {
            q = &a->bones[n];
            if (q->todo != 0) {
                CompMatrix(&q->world, &p->local, &p->world);
                p->todo = p->children;
                q->todo--;
            } else if (p->todo != 0) {
                CompMatrix(&q->world, &p->local, &p->world);
            }
        } else {
            ACTOR_MATRIX(a, m, s, a->pos.vx, a->pos.vy, a->pos.vz);
            CompMatrix(&m, &p->local, &p->world);
        }
        p++;
    } while (--c != 0);
}

/* List a bone and all its parents; for the next three, which do only these. */
s16 *boneListParents(Actor *a, s16 bone, s16 *count) {
    s16 *list = memAlloc(a->nbones * sizeof(s16), 1, 4);
    Bone *p;
    s32 n;

    if (list == NULL) {
        return NULL;
    }
    p = &a->bones[bone];
    list[0] = bone;
    n = 1;
    while (p->info->parent != -1) {
        list[n] = p->info->parent;
        p = &a->bones[p->info->parent];
        n++;
    }
    *count = n;
    return list;
}

/* Turn and place at this time of the motion. */
void boneListPose(Actor *a, s16 n, s16 *list, s16 time) {
    u32 bits[8];
    s16 count[4] = {0, 1, 1, 2};
    s32 *s = a->motion;
    Bone *p = a->bones;
    s32 i, j, words, k, length;

    words = BITS_WORDS(a->nbones);
    for (i = 0; i < words; i++) {
        bits[i] = *s++;
    }
    k = 0;
    length = a->length;
    gPoseBone = (time & 0xFF) == 0 ? motionKeyBone : motionBetweenBone;
    j = n - 1;
    i = 0;
    while (j >= 0) {
        if (i == list[j]) {
            j--;
            gPoseBone(&p[i], (KeyVec **)s, bits, i, time, length, k);
        }
        k += count[bits[(i * 2) >> 5] & 3];
        bits[(i * 2) >> 5] >>= 2;
        i++;
    }
}

/* As actorBoneMatrices. */
void boneListMatrices(Actor *a, s16 n, s16 *list) {
    SVECTOR v;
    VECTOR s;
    BoneInfo *q;
    Bone *p;
    s32 x, zz;
    s32 xy, z, xy2, z2;
    s32 i;

    for (i = 0; i < n; i++) {
        p = &a->bones[list[i]];
        q = p->info;
        xy = *(s32 *)&q->rx;
        z = *(s32 *)&q->rz;
        xy2 = *(s32 *)&p->rot.vx;
        z2 = *(s32 *)&p->rot.vz;
        v.vx = x = (s16)xy + (s16)xy2;
        v.vy = (xy >> 16) + (xy2 >> 16);
        zz = (s16)z + (s16)z2;
        v.vz = zz;
        RotMatrixZYX_gte(&v, &p->local);
        s.vx = p->scale.vx;
        s.vy = p->scale.vy;
        s.vz = p->scale.vz;
        ScaleMatrix(&p->local, &s);
        p->local.t[0] = q->tx + p->pos.vx;
        p->local.t[1] = q->ty + p->pos.vy;
        p->local.t[2] = q->tz + p->pos.vz;
    }
}

/* As actorWorldMatrices, where it is after so many frames. */
void boneListWorldMatrices(Actor *a, s16 n, s16 *list, s16 frames) {
    MATRIX m;
    VECTOR s;
    s32 i;

    for (i = n - 1; i >= 0; i--) {
        Bone *p = &a->bones[list[i]];
        s32 parent = p->info->parent;

        if (parent != -1) {
            CompMatrix(&a->bones[parent].world, &p->local, &p->world);
        } else {
            ACTOR_MATRIX(a, m, s, a->pos.vx + a->speed.vx * frames, a->pos.vy + a->speed.vy * frames, a->pos.vz + a->speed.vz * frames);
            CompMatrix(&m, &p->local, &p->world);
        }
    }
}

/* A count and that many offsets: to pointers, ... */
void offsetsToPointers(s32 *p) {
    s32 base;
    s32 n;
    s32 v;

    base = (s32)p;
    n = p[0];
    p++;
    if (p[0] < 0) {
        return;
    }
    while (--n != -1) {
        v = *p;
        if (v != 0) {
            *p = v + base;
            p++;
        }
    }
}

/* ... and back. */
void pointersToOffsets(s32 *p) {
    s32 base = (s32)p;
    s32 n = p[0];
    s32 v;

    p = p + 1;
    if (*p >= 0) {
        return;
    }
    while (--n != -1) {
        v = *p;
        if (v) {
            *p = v - base;
            p++;
        }
    }
}

void meshesToPointers(s32 *p);
void meshesToOffsets(s32 *p);
void motionsToOffsets(s32 *p, s32 nbones);
/* A file of a character: offsets to pointers, ... */
void actorFileToPointers(void *data) {
    ActorFile *file = data;
    s32 n;
    s32 count = file->count;

    offsetsToPointers((s32 *)file);
    meshesToPointers(file->meshes);
    motionsToPointers(file->motions, actorFileCountBones(file));
    if (count >= 5) {
        if (file->scripts != NULL) {
            offsetsToPointers(file->scripts);
        }
    }
    actorFileCountVerts(file, &n);
    if (gMostVerts < n) {
        gMostVerts = n;
    }
}

/* ... and back. */
void actorFileToOffsets(void *data) {
    ActorFile *file = data;
    s32 count = file->count;

    meshesToOffsets(file->meshes);
    motionsToOffsets(file->motions, actorFileCountBones(file));
    if (count >= 5) {
        if (file->scripts != NULL) {
            pointersToOffsets(file->scripts);
        }
    }
    pointersToOffsets((s32 *)file);
}

/* The meshes: to pointers, ... */
void meshesToPointers(s32 *p) {
    s32 *h = p;
    s32 base = (s32)p;
    s32 n = *p++;
    s32 c, a, b;

    do {
        *p++ += base;
    } while (--n != 0);
    p += 2;
    n = *h;
    do {
        a = *p + base;                  /* ActorMesh */
        *p++ = a;
        b = *p + base;
        *p++ = b;
        *p++ += base;
        c = *p++;
        *p++ += b;
        p += c;                         /* corners with one bone */
        c = *p++;
        *p++ += b;
        p += c * 3;                     /* with two: 3 words each */
        c = *p++;
        do {
            p++;                        /* PrimList */
            *p++ += a;
        } while (--c != 0);
    } while (--n != 0);
}

/* ... and back. */
void meshesToOffsets(s32 *p) {
    s32 *h = p;
    s32 base = (s32)p;
    s32 n = *p++;
    s32 c, a, b;

    do {
        *p++ -= base;
    } while (--n != 0);
    p += 2;
    n = *h;
    do {
        a = p[0];
        b = p[1];
        *p++ = a - base;
        *p++ -= base;
        *p++ -= base;
        c = *p++;
        *p++ -= b;
        p += c;
        c = *p++;
        *p++ -= b;
        p += c * 3;
        c = *p++;
        do {
            p++;
            *p++ -= a;
        } while (--c != 0);
    } while (--n != 0);
}

/* The motions: to pointers, if they are not already, ... */
void motionsToPointers(void *motions, s32 nbones) {
    s32 *p = motions;
    s32 base = (s32)p;
    s32 count = *p;
    s32 bits;
    s32 *key;
    s32 n;

    p++;
    if (*p < 0) {
        return;
    }
    bits = BITS_WORDS(nbones) * 4;
    do {
        *p += base;
        key = (s32 *)*p;
        n = *key++;
        key = (s32 *)((u8 *)key + bits);
        do {
            *key += *p;
            key++;
        } while (--n != 0);
        p++;
        count--;
    } while (count != 0);
}

/* ... and back. */
void motionsToOffsets(s32 *p, s32 nbones) {
    s32 base;
    s32 n;
    s32 m;
    s32 bits;
    s32 *motion;
    s32 *key;

    base = (s32)p;
    n = *p;
    p++;
    bits = BITS_WORDS(nbones) * 4;
    do {
        motion = (s32 *)*p;
        *p = (s32)motion - base;
        key = motion;
        m = *key++;
        key = (s32 *)((u8 *)key + bits);
        do {
            *key++ -= (s32)motion;
        } while (--m != 0);
        p++;
    } while (--n != 0);
}

/* Set up a character; its bones are behind it. */
void actorSetup(ActorFile *file, Actor *a) {
    s32 i, n;
    Bone *b;
    BoneInfo *info;
    CVECTOR *c;
    u32 count;
    void *scripts;
    Bone *bones;

    a->model = file;
    a->motion = a->lastMotion = 0;
    a->motions = 0;
    a->unused10 = 0;
    a->nbones = actorFileCountBones(file);
    bones = (Bone *)(a + 1);
    a->motionSpeed = 0x100;
    a->loop = 1;
    a->unused14 = a->number = a->time = a->length = a->lastTime = a->lastLength = a->blendTime = a->blend = 0;
    a->unused28 = 0;
    a->scriptSpeed = 0x40;
    *(s32 *)&a->color = *(s32 *)&a->waterColor = 0x808080;
    a->tpage = a->clut = a->whiteClut = 0;
    a->headSlow = 0xE00;
    a->uvAdd = a->waterDepth = a->water = 0;
    a->flags = 0x200;
    a->pos = gNoPlace;
    a->speed = gNoPlace;
    a->rot = gNoTurn;
    a->scale.vx = a->scale.vy = a->scale.vz = 0x1000;
    a->bones = bones;
    b = bones;
    info = (BoneInfo *)(file->skeleton + 1);
    for (i = 0; i < a->nbones; i++) {
        b->todo = 0;
        b->children = boneCountChildren(file, i);
        b->local = gPlainMatrix;
        b->world = gPlainMatrix;
        b->rot = gNoTurn;
        b->pos = gNoPlace;
        b->scale.vx = b->scale.vy = b->scale.vz = 0x1000;
        b->info = info;
        b->move = NULL;
        info->flags.all = 0;
        b++;
        info++;
    }
    n = actorFileCountMeshes(file);
    c = file->places->colors;
    for (i = 0; i < n; i++) {
        a->colors[i] = *c++;
    }
    count = file->count;
    scripts = file->scripts;
    if (count >= 5 && scripts != file) {
        a->scripts = scripts;
    } else {
        a->scripts = 0;
    }
    a->takenBy = NULL;
    a->args = NULL;
    a->moreScripts = NULL;
    a->late = 0;
    a->depth = 0;
    for (i = 3; i >= 0; i--) {
        a->calls[i] = 0;
    }
    for (i = 15; i >= 0; i--) {
        a->vars[i] = 0;
    }
    a->moveTime = 0;
    a->signal = 1;
    a->trail[0] = a->trail[1] = -1;
    a->trailBlend = 0;
    *(s32 *)&a->trailColorA = *(s32 *)&a->trailColorB = 0x808080;
    a->trailFade = 0;
    for (i = 0; i < 8; i++) {
        a->trails[i].next = (TrailNode *)&a->trails[i];
        a->trails[i].prev = (TrailNode *)&a->trails[i];
        a->trails[i].draw = NULL;
    }
    a->eyes = 0;
    a->unused1BD = 1;
    a->unused1BE = 2;
    a->eyesDrawn = 0;
    for (i = 0; i < 2; i++) {
        a->held[i].file = NULL;
        a->held[i].model = NULL;
        *(VECTOR *)&a->held[i].x = gNoPlace;
        a->held[i].rot = gNoTurn;
        a->held[i].bone = 0;
    }
    a->blinkTime = 0;
    a->look.vx = 0;
    a->look.vy = 0;
    a->look.vz = -0x1000;
    a->headDir.vx = 0;
    a->headDir.vy = 0x1000;
    a->headDir.vz = 0;
    actorSetEffectSize(a);
    actorResetDraw(a);
    a->other = NULL;
}

/* Make a character from its file, in new memory, ... */
Actor *actorCreate(void *file, s32 top) {
    Actor *a = memAlloc(actorFileCountBones(file) * sizeof(Bone) + sizeof(Actor), top, 4);

    actorSetup(file, a);
    actorAddResources(a);
    return a;
}

/* ... in this memory; returns what is behind it. */
void *actorCreateAt(void *file, Actor *a, void *unused) {
    actorSetup(file, a);
    actorAddResources(a);
    return &a->bones[a->nbones];
}

/* Free a character. */
void actorFree(Actor *a) {
    particleTasksEnd(a);
    actorFreeResources(a);
    memFree(a);
}

/* The resources of its file, if it has some: make them known, ... */
void actorAddResources(Actor *a) {
    ActorFile *file = a->model;

    if (file->count >= 6) {
        Resource *r = file->file;

        if (r != NULL && !(r->flags & 0x3F)) {
            fileOpen(r);
            fileUseAll(file->file);
        }
    }
}

/* ... free them. */
void actorFreeResources(Actor *a) {
    ActorFile *file = a->model;

    if (file->count >= 6) {
        Resource *r = file->file;

        if (r != NULL) {
            if (r->flags & 0x3F) {
                fileClose(r);
            }
        }
    }
}

/* Give it a copy of itself that can have other values, for its shadow, ... */
void actorAddShadowCopy(Actor *a, s32 top) {
    s32 n = actorFileCountBones(a->model);
    Actor *s;
    s32 i;

    if (a->other == NULL) {
        memNameNext("OBJHEAD SHADOW");
        s = memAlloc(n * sizeof(Bone) + sizeof(Actor), top, 4);
        *s = *a;
        s->bones = (Bone *)(s + 1);
        for (i = 0; i < s->nbones; i++) {
            s->bones[i] = a->bones[i];
        }
        a->other = s;
    }
}

/* ... free that. */
void actorFreeShadowCopy(Actor *a) {
    if (a->other != NULL) {
        memFree(a->other);
        a->other = NULL;
    }
}

/* How many bones, ... */
s32 actorFileCountBones(ActorFile *file) {
    return *file->skeleton;
}

/* ... meshes, ... */
s32 actorFileCountMeshes(ActorFile *file) {
    return *file->meshes;
}

/* ... motions, ... */
void actorCountMotions(Actor *a, s32 *n) {
    *n = *a->model->motions;
}

/* The primitives of a mesh: a count, then PrimLists of ActorFT3 and ActorFT4. */
void actorMeshPrims(Actor *a, s32 mesh, void *prims) {
    s32 *p = (s32 *)a->model->meshes[mesh + 1];

    p = &p[p[3] + 5];
    *(s32 **)prims = (s32 *)((u8 *)p + (*p * 12 + 8));
}

/* ... corners, ... */
void actorFileCountVerts(ActorFile *file, s32 *n) {
    s32 *list;
    s32 *p;
    u8 *q;
    s32 count;
    s32 c;

    *n = 0;
    list = file->meshes;
    count = *list++;
    do {
        p = (s32 *)*list++;
        c = p[3];
        q = (u8 *)(p + 5);
        while (--c != -1) {
            *n += *(u16 *)q;
            q += 4;
        }
        c = *(s32 *)q;
        q += 8;
        while (--c != -1) {
            *n += *(s32 *)q;
            q += 12;
        }
        count--;
    } while (count != 0);
}

/* How many corners an actor has. */
void actorCountVerts(Actor *a, s32 *n) {
    actorFileCountVerts(a->model, n);
}

/* ... faces. */
void actorCountFaces(Actor *a, s32 *faces) {
    s32 *p;
    s32 i, n, c;

    *faces = 0;
    n = *a->model->meshes;
    i = 0;
    do {
        actorMeshPrims(a, i, &p);
        c = *p++;
        do {
            *faces += ((u16 *)p++)[1];
            p++;
        } while (--c != 0);
        i++;
    } while (--n != 0);
}

/* The four s16 behind the list of the meshes. */
void actorGetModelSize(Actor *a, s16 *size) {
    s32 *p = a->model->meshes;

    p += *p;
    *(SVECTOR *)size = *(SVECTOR *)(p + 1);
}

/* Where its texture is, ... */
void actorGetTexturePos(Actor *a, s16 *x, s16 *y) {
    s32 page = a->tpage & 0x1F;

    *x = (page & 0xF) << 6;
    *y = (page >> 4) << 8;
}

/* ... its colors. */
void actorGetClutPos(Actor *a, s16 *x, s16 *y) {
    u16 clut = a->clut;

    *x = (clut & 0x3F) * 16;
    *y = (u32)(clut & 0x7FFF) >> 6;
}

/* How many lines of 256 colors it has: 2 if one of its faces uses the second. */
void actorCountCluts(Actor *a, s32 *n) {
    s32 *p;
    s32 all = 0;
    s32 *list = a->model->meshes;
    s32 count = *list++;

    do {
        s32 *q = (s32 *)*list++;
        s32 c;

        q = (s32 *)((u8 *)q + (q[3] * 4 + 0x14));
        p = (s32 *)((u8 *)q + (*q * 12 + 8));
        c = *p++;
        do {
            s32 id = *p++;
            s32 *prim = (s32 *)*p++;
            s32 m = id >> 16;

            switch (id & 0xFFFF) {
            case 0x24:
                for (; m != 0; m--) {
                    all |= ((ActorFT3 *)prim)->secondColors;
                    prim += sizeof(ActorFT3) / 4;
                }
                break;
            case 0x2C:
                for (; m != 0; m--) {
                    all |= ((ActorFT4 *)prim)->secondColors;
                    prim += sizeof(ActorFT4) / 4;
                }
                break;
            }
        } while (--c != 0);
    } while (--count != 0);
    *n = (all & 1) + 1;
}

/* Make all colors white, but not 0 (nothing there); they keep the bit for translucent. */
void whitenColors(u16 *colors, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        if (colors[i] != 0) {
            colors[i] |= 0x7FFF;
        }
    }
}

/* Task: load the palette with its colors made white, one frame later give back the memory. */
void whiteClutTask(ClutTask *t) {
    if (t->loaded == 0) {
        t->loaded = 1;
        whitenColors(t->colors, t->r.h << 8);
        LoadImage(&t->r, t->colors);
        return;
    }
    memFree(t->colors);
    actorTaskEnd(t);
}

/* Put a white copy of its colors at x, y, for when it flashes; now, or (later) with a task without waiting. */
void actorMakeWhiteClut(Actor *a, s32 later, s32 x, s32 y) {
    RECT r;
    s32 n;
    u16 *colors;

    actorCountCluts(a, &n);
    actorGetClutPos(a, &r.x, &r.y);
    r.w = 0x100;
    r.h = n;
    colors = memAlloc(n << 9, 1, 4);
    StoreImage(&r, colors);
    if (later == 0) {
        DrawSync(0);
        whitenColors(colors, n << 8);
        r.x = x;
        r.y = y;
        LoadImage(&r, colors);
        DrawSync(0);
        memFree(colors);
    } else {
        ClutTask *t = actorTaskStart(a, whiteClutTask);

        t->loaded = 0;
        t->actor = a;
        t->colors = colors;
        t->r.x = x;
        t->r.y = y;
        t->r.w = 0x100;
        t->r.h = n;
    }
    a->whiteClut = (y << 6) | ((x >> 4) & 0x3F);
}

/* Two lines that are only white, the first with a transparent color 0. */
void loadWhiteCluts(s32 x, s32 y) {
    RECT r;
    u16 *colors;
    s32 i;
    s32 w;

    r.x = x;
    r.y = y;
    r.w = 0x100;
    r.h = 1;
    colors = memAlloc(0x200, 1, 4);
    colors[0] = 0;
    for (i = 1; i < 0x100; i++) {
        colors[i] = 0xFFFF;
    }
    LoadImage(&r, colors);
    DrawSync(0);
    r.y += 2;
    w = 0xFFFF;
    for (i = 0xFF; i >= 0; i--) {
        colors[i] = w;
    }
    LoadImage(&r, colors);
    DrawSync(0);
    memFree(colors);
}

#define FOR_TEXTURED(file, triangles, quads)                    \
    u32 *p = (u32 *)((ActorFile *)file)->meshes;                \
    s32 n = *p++;                                               \
    s32 add = (v & 0xFF) << 8;                                  \
    u32 *m, *o;                                                 \
    s32 count, id, num;                                         \
    void *prim;                                                 \
                                                                \
    do {                                                        \
        o = (u32 *)*p++;                                        \
        o = (u32 *)((u8 *)o + (o[3] * 4 + 0x14));               \
        m = (u32 *)((u8 *)o + (*o * 12 + 8));                   \
        count = *m++;                                           \
        do {                                                    \
            id = *m++;                                          \
            prim = (void *)*m++;                                \
            num = id >> 16;                                     \
            switch (id & 0xFF) {                                \
            case 0x24:                                          \
                triangles(prim, num, add);                      \
                break;                                          \
            case 0x2C:                                          \
                quads(prim, num, add);                          \
                break;                                          \
            }                                                   \
        } while (--count != 0);                                 \
    } while (--n != 0)

void moveUvDownFT3(ActorFT3 *, s32 n, u16 add);
void moveUvDownFT4(ActorFT4 *, s32 n, u16 add);
void moveUvUpFT3(ActorFT3 *, s32 n, u16 add);
void moveUvUpFT4(ActorFT4 *, s32 n, u16 add);

/* Its texture is v lines lower in the texture page, ... */
void actorFileMoveUvDown(void *file, s32 u, u16 v) {
    FOR_TEXTURED(file, moveUvDownFT3, moveUvDownFT4);
}

#define CHANGE_UV(op, type, second, add2)       \
    s32 add1 = (add << 16) | add;               \
    s32 *a = &prim->uv01;                       \
    s32 *b = &prim->second;                     \
                                                \
    do {                                        \
        *a op add1;                             \
        a += sizeof(type) / 4;                  \
        *b op add2;                             \
        b += sizeof(type) / 4;                  \
    } while (--n != 0)

/* Move the texture of textured triangles lower. */
void moveUvDownFT3(ActorFT3 *prim, s32 n, u16 add) {
    CHANGE_UV(+=, ActorFT3, uv2, add);
}

/* Move the texture of textured quads lower. */
void moveUvDownFT4(ActorFT4 *prim, s32 n, u16 add) {
    CHANGE_UV(+=, ActorFT4, uv23, add1);
}

/* ... or higher. */
void actorFileMoveUvUp(void *file, s32 u, u16 v) {
    FOR_TEXTURED(file, moveUvUpFT3, moveUvUpFT4);
}

/* Move the texture of textured triangles higher. */
void moveUvUpFT3(ActorFT3 *prim, s32 n, u16 add) {
    CHANGE_UV(-=, ActorFT3, uv2, add);
}

/* Move the texture of textured quads higher. */
void moveUvUpFT4(ActorFT4 *prim, s32 n, u16 add) {
    CHANGE_UV(-=, ActorFT4, uv23, add1);
}

/* The same with what actorSetTexture has found. */
void actorMoveUvDown(Actor *a) {
    u16 add = a->uvAdd;

    actorFileMoveUvDown(a->model, add & 0xFF, add >> 8);
}

/* ... or higher. */
void actorMoveUvUp(Actor *a) {
    u16 add = a->uvAdd;

    actorFileMoveUvUp(a->model, add & 0xFF, add >> 8);
}

/* What draws it, ... */
void actorSetDraw(Actor *a, void *draw) {
    a->draw = draw;
}

/* ... as usual. */
void actorResetDraw(Actor *a) {
    a->draw = actorDrawNormal;
}

/* Set flags (ACTOR_...), ... */
void actorSetFlags(Actor *a, s32 flags) {
    a->flags |= flags;
}

/* ... clear them. */
void actorClearFlags(Actor *a, s32 flags) {
    a->flags &= ~flags;
}

/* Its color, ... */
void actorSetColor(Actor *a, s32 color) {
    *(s32 *)&a->color = color;
}

/* ... under water. */
void actorSetWaterColor(Actor *a, s32 color) {
    *(s32 *)&a->waterColor = color;
}

/* The way to blend. */
void actorSetBlend(Actor *a, s32 blend) {
    a->tpage = (a->tpage & 0xFF9F) | ((blend & 3) << 5);
}

/* Where its texture is (how: 1: 256 colors); what is not at the edge of a texture page goes to uvAdd. */
void actorSetTexture(Actor *a, s32 how, s32 blend, u32 x, s32 y) {
    a->tpage = ((how & 3) << 7) | ((blend & 3) << 5) | ((s16)(y & 0x100) >> 4) | ((x & 0x3FF) >> 6) | ((y & 0x200) << 2); /* getTPage */
    a->uvAdd = (y & 0xFF) << 8;
}

/* Where its colors are, ... */
void actorSetClut(Actor *a, u32 x, s32 y) {
    a->clut = getClut(x, y);
}

/* ... the white ones. */
void actorSetWhiteClut(Actor *a, u32 x, s32 y) {
    a->whiteClut = getClut(x, y);
}

/* How far its texture is moved. */
void actorSetUvAdd(Actor *a, s16 add) {
    a->uvAdd = add;
}

/* Set the place, ... */
void actorSetPos(Actor *a, VECTOR *pos) {
    a->pos.vx = pos->vx;
    a->pos.vy = pos->vy;
    a->pos.vz = pos->vz;
}

/* ... the turn, ... */
void actorSetRot(Actor *a, SVECTOR *rot) {
    *(s32 *)&a->rot.vx = *(s32 *)&rot->vx;
    *(s32 *)&a->rot.vz = *(s32 *)&rot->vz;
}

/* ... the size, ... */
void actorSetScale(Actor *a, SVECTOR *scale) {
    *(s32 *)&a->scale.vx = *(s32 *)&scale->vx;
    *(s32 *)&a->scale.vz = *(s32 *)&scale->vz;
}

/* Flags of a mesh: set, ... */
void actorSetMeshFlags(Actor *a, s32 mesh, s32 flags) {
    a->colors[mesh].cd |= flags;
}

/* ... clear. */
void actorClearMeshFlags(Actor *a, s32 mesh, s32 flags) {
    a->colors[mesh].cd &= ~flags;
}

/* It stands in water: how deep, where the surface is. */
void actorSetWater(Actor *a, s32 depth, s32 y) {
    *(s32 *)&a->waterDepth = (y << 16) | depth;
}

/* All its matrices. */
void actorUpdateMatrices(Actor *a) {
    VECTOR v;

    actorBoneMatrices(a);
    actorWorldMatrices(a);
    actorGetPointPos(a, POINT_TOP, &v);
    a->top = v.vy;
}

/* ... and the speed of the motion. */
void actorSetMotionSpeed(Actor *a, s16 speed) {
    a->motionSpeed = speed;
}

/* Start a motion (the developers called it Kz_motionSetNumber). number: from 0x80 on one of those from
 * actorSetMoreMotions. how: frames to get from the last motion to this one; 0x8000: that one goes on meanwhile; 0x6000: the way to blend, see actorUpdateMotion. */
void actorStartMotion(Actor *a, s32 number, s32 how) {
    u32 *t;
    s32 n;

    a->lastMotion = a->motion;
    a->lastTime = a->time;
    a->lastLength = a->length;
    if (number & 0x80) {
        t = a->motions;
        number -= 0x80;
        if (t != NULL) {
            if (number >= *t) {
                dbgPrintf("Kz_motionSetNumber(): err000 %x\n", number + 0x80);
                return;
            }
        } else {
            dbgPrintf("Kz_motionSetNumber(): err001\n");
            return;
        }
    } else {
        t = (u32 *)a->model->motions;
        if (number >= *t) {
            dbgPrintf("Kz_motionSetNumber(): err002 %x\n"); /* bug: without the number */
            return;
        }
    }
    t = (u32 *)t[number + 1];
    n = *(u16 *)t;
    t++;
    a->motion = (s32 *)t;
    t = (u32 *)(how & 0x1FFF); /* FAKE: in t, only decides the registers */
    a->blendTime = (s32)t;
    a->blend = 0;
    a->unused28 = 0;
    a->number = number;
    a->time = 0;
    a->motionSpeed = 0;
    a->length = n << 8;
    if (how & 0x8000) {
        actorSetFlags(a, ACTOR_BLEND_MOVES);
    } else {
        actorClearFlags(a, ACTOR_BLEND_MOVES);
    }
    actorClearFlags(a, ACTOR_BLEND_HOW);
    actorSetFlags(a, how & ACTOR_BLEND_HOW);
}

#define LESS_THAN_A_TURN(x)             \
    if (__builtin_abs(x) >= 0x1000) {   \
        if (x < 0) {                    \
            x = -(-x & 0xFFF);          \
        } else {                        \
            x = x & 0xFFF;              \
        }                               \
    }
#define SHORT_WAY(from, to, d)          \
    if (__builtin_abs(d) > 0xC00) {     \
        if (d < 0) {                    \
            to += 0x1000;               \
        } else {                        \
            to -= 0x1000;               \
        }                               \
    }

/* Change two rotations so that it is the short way from one to the other. */
void rotShortestWay(SVECTOR *a, SVECTOR *b) {
    KeyVec d;

    d.vx = b->vx - a->vx;
    d.vy = b->vy - a->vy;
    d.vz = b->vz - a->vz;
    if (__builtin_abs(d.vx) >= 0x1000) {
        LESS_THAN_A_TURN(b->vx)
        LESS_THAN_A_TURN(a->vx)
    }
    if (__builtin_abs(d.vy) >= 0x1000) {
        LESS_THAN_A_TURN(b->vy)
        LESS_THAN_A_TURN(a->vy)
    }
    if (__builtin_abs(d.vz) >= 0x1000) {
        LESS_THAN_A_TURN(b->vz)
        LESS_THAN_A_TURN(a->vz)
    }
    d.vx = b->vx - a->vx;
    d.vy = b->vy - a->vy;
    d.vz = b->vz - a->vz;
    SHORT_WAY(a->vx, b->vx, d.vx)
    SHORT_WAY(a->vy, b->vy, d.vy)
    SHORT_WAY(a->vz, b->vz, d.vz)
}

/* The time in a motion goes on; at the end it begins again (Actor.loop) or stops. */
void motionAdvance(Actor *a, s16 *time, s16 *length, s16 *speed) {
    s16 l = *length;
    s16 s = *speed;
    s16 d = s;

    if (l < __builtin_abs(s)) {
        if (s > 0) {
            d = l;
        } else {
            d = -l;
        }
    }
    *time += d;
    if (a->loop != 0) {
        if (*time < 0) {
            *time += l;
        } else if (*time >= l) {
            *time -= l;
        }
    } else {
        if (*time < 0) {
            *time = 0;
            *speed = 0;
        } else if (*time >= l - 0x100) {
            *time = l - 0x100;
            *speed = 0;
        }
    }
}

/* Mix two vectors with the GTE: gte_lddp(how much), load one, gte_gpf12(); the same with gte_gpl12() adds the other. */
#define gte_lddp(r0) __asm__ volatile ("mtc2 %0, $8" : : "r"(r0))
#define gte_ldsvir(r0) __asm__ volatile ("lhu $12, 0(%0); lhu $13, 2(%0); lhu $14, 4(%0); mtc2 $12, $9; mtc2 $13, $10; mtc2 $14, $11" : : "r"(r0) : "$12", "$13", "$14")
#define gte_gpf12() __asm__ volatile ("nop; nop; gpf 1")
#define gte_gpl12() __asm__ volatile ("nop; nop; gpl 1")
#define gte_stsvir(r0) __asm__ volatile ("mfc2 $12, $9; mfc2 $13, $10; mfc2 $14, $11; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_stlvir(r0) __asm__ volatile ("swc2 $9, 0(%0); swc2 $10, 4(%0); swc2 $11, 8(%0)" : : "r"(r0) : "memory")
#define MIX_SVECTORS(a, partA, b, partB, out)   \
    gte_lddp(partA);                            \
    gte_ldsvir(a);                              \
    gte_gpf12();                                \
    gte_lddp(partB);                            \
    gte_ldsvir(b);                              \
    gte_gpl12();                                \
    gte_stsvir(out)
#define MIX_VECTORS(a, partA, b, partB, out)    \
    gte_lddp(partA);                            \
    gte_ldlvl(a);                               \
    gte_gpf12();                                \
    gte_lddp(partB);                            \
    gte_ldlvl(b);                               \
    gte_gpl12();                                \
    gte_stlvir(out)

/* A frame of its motion: turn and place of each bone, mixed with those of the last motion for some time. */
void actorUpdateMotion(Actor *a) {
    u32 bits[8], lastBits[8];
    u8 count[4] = {0, 1, 1, 2};
    SVECTOR rot, lastRot;
    VECTOR pos, lastPos;
    Bone *p;
    s32 n, i, m, dt;
    s32 *keys, *lastKeys;
    s32 k, lastK;
    s32 time, length, lastTime, lastLength;
    u32 w;

    motionAdvance(a, &a->time, &a->length, &a->motionSpeed);
    p = a->bones;
    n = a->nbones;
    keys = a->motion;
    lastKeys = a->lastMotion;
    m = BITS_WORDS(n);
    for (i = 0; i < m; i++) {
        bits[i] = *keys++;
        lastBits[i] = *lastKeys++;
    }
    if (a->blendTime == 0) {
        i = 0;
        k = 0;
        time = a->time;
        length = a->length;
        gPoseBone = (time & 0xFF) == 0 ? motionKeyBone : motionBetweenBone;
        do {
            gPoseBone(p, (KeyVec **)keys, bits, i, time, length, k);
            p->todo = p->children;
            k += count[bits[(i * 2) >> 5] & 3];
            bits[(i * 2) >> 5] >>= 2;
            p++;
            i++;
        } while (--n);
    } else {
        if (a->flags & ACTOR_BLEND_MOVES) {
            motionAdvance(a, &a->lastTime, &a->lastLength, &a->motionSpeed);
        }
        w = a->blend;
        i = 0;
        k = lastK = 0;
        time = a->time;
        length = a->length;
        lastTime = a->lastTime;
        lastLength = a->lastLength;
        gPoseGet = (time & 0xFF) == 0 ? motionKeyPose : motionBetweenPose;
        gPoseGetLast = (lastTime & 0xFF) == 0 ? motionKeyPose : motionBetweenPose;
        do {
            gPoseGet((KeyVec **)keys, bits, i, time, length, k, &rot, &pos);
            gPoseGetLast((KeyVec **)lastKeys, lastBits, i, lastTime, lastLength, lastK, &lastRot, &lastPos);
            if (!p->info->flags.b.own) {
                rotShortestWay(&lastRot, &rot);
                MIX_SVECTORS(&lastRot, 0x1000 - w, &rot, w, &p->rot);
            }
            MIX_VECTORS(&lastPos, 0x1000 - w, &pos, w, &p->pos);
            p->todo = p->children;
            k += count[bits[(i * 2) >> 5] & 3];
            lastK += count[lastBits[(i * 2) >> 5] & 3];
            bits[(i * 2) >> 5] >>= 2;
            lastBits[(i * 2) >> 5] >>= 2;
            p++;
            i++;
        } while (--n);
        switch ((a->flags & ACTOR_BLEND_HOW) >> 13) {
        case 1:                         /* fast, then slower: a quarter of what is left */
            for (dt = gFrames; dt != 0; dt--) {
                i = 0x1000 - w;
                if (i < 4) {
                    w = 0x1000;
                } else {
                    w += i / 4;
                }
            }
            break;
        case 0:                         /* the others are all the same */
            w += 0x1000 / a->blendTime * gFrames;
            break;
        case 2:
            w += 0x1000 / a->blendTime * gFrames;
            break;
        case 3:
            w += 0x1000 / a->blendTime * gFrames;
            break;
        }
        if (w > 0x1000) {
            w = 0x1000;
        }
        if ((w >= 0x1000) & (a->blend >= 0x1000)) {
            a->blendTime = 0;
        }
        a->blend = w;
    }
}

/* Turn and place of a bone: for a time that is a key frame. n: how many vectors of the frame are for the bones before it. */
void motionKeyBone(Bone *p, KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n) {
    s16 *s;

    time >>= 8;
    if (time == 0) {
        s = (s16 *)&((KeyBone *)keys[0])[bone];
        if (!p->info->flags.b.own) {
            p->rot.vx = s[0];
            p->rot.vy = s[1];
            p->rot.vz = s[2];
        }
        p->pos.vx = s[3];
        p->pos.vy = s[4];
        p->pos.vz = s[5];
        return;
    }
    if (bits[(bone * 2) >> 5] & 1) {
        if (!p->info->flags.b.own) {
            s = (s16 *)&keys[time][n];
            p->rot.vx = s[0];
            p->rot.vy = s[1];
            p->rot.vz = s[2];
        }
        n++;
    }
    if (bits[(bone * 2) >> 5] & 2) {
        s = (s16 *)&keys[time][n];
        p->pos.vx = s[0];
        p->pos.vy = s[1];
        p->pos.vz = s[2];
    }
}

/* The same to rot and pos. */
void motionKeyPose(KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n, SVECTOR *rot, VECTOR *pos) {
    s32 f = time >> 8;
    KeyVec *s;

    if (f == 0) {
        s = &((KeyBone *)keys[0])[bone].rot;
        rot->vx = s[0].vx;
        rot->vy = s[0].vy;
        rot->vz = s[0].vz;
        pos->vx = s[1].vx;
        pos->vy = s[1].vy;
        pos->vz = s[1].vz;
        return;
    }
    if (bits[(bone * 2) >> 5] & 1) {
        s = &keys[f][n];
        n++;
    } else {
        s = &((KeyBone *)keys[0])[bone].rot;
    }
    rot->vx = s->vx;
    rot->vy = s->vy;
    rot->vz = s->vz;
    if (bits[(bone * 2) >> 5] & 2) {
        s = &keys[f][n];
    } else {
        s = &((KeyBone *)keys[0])[bone].pos;
    }
    pos->vx = s->vx;
    pos->vy = s->vy;
    pos->vz = s->vz;
}

/* The two key frames around the time; after the last one comes the first again. */
#define GET_KEYS(a, b, what)                            \
    if (time == 0) {                                    \
        a = &((KeyBone *)keys[0])[bone].what;           \
    } else {                                            \
        a = &keys[time][n];                             \
    }                                                   \
    if (time + 1 >= length >> 8) {                      \
        b = &((KeyBone *)keys[0])[bone].what;           \
    } else {                                            \
        b = &keys[time + 1][n];                         \
    }
#define COPY_VECTOR(to, from)   \
    (to).vx = (from)->vx;       \
    (to).vy = (from)->vy;       \
    (to).vz = (from)->vz

/* Turn and place of a bone: for a time between two key frames, ... */
void motionBetweenBone(Bone *p, KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n) {
    SVECTOR rotA, rotB;
    VECTOR posA, posB;
    KeyVec *a, *b;
    s16 part = (time & 0xFF) << 4;

    time >>= 8;
    if (bits[(bone * 2) >> 5] & 1) {
        if (!p->info->flags.b.own) {
            GET_KEYS(a, b, rot)
            COPY_VECTOR(rotA, a);
            COPY_VECTOR(rotB, b);
            rotShortestWay(&rotB, &rotA);
            MIX_SVECTORS(&rotA, 0x1000 - part, &rotB, part, &p->rot);
        }
        n++;
    }
    if (bits[(bone * 2) >> 5] & 2) {
        GET_KEYS(a, b, pos)
        COPY_VECTOR(posA, a);
        COPY_VECTOR(posB, b);
        MIX_VECTORS(&posA, 0x1000 - part, &posB, part, &p->pos);
    }
}

/* ... to rot and pos. */
void motionBetweenPose(KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n, SVECTOR *rot, VECTOR *pos) {
    SVECTOR rotA, rotB;
    VECTOR posA, posB;
    KeyVec *a, *b;
    s16 part = (time & 0xFF) << 4;

    time >>= 8;
    if (bits[(bone * 2) >> 5] & 1) {
        GET_KEYS(a, b, rot)
        COPY_VECTOR(rotA, a);
        COPY_VECTOR(rotB, b);
        rotShortestWay(&rotB, &rotA);
        MIX_SVECTORS(&rotA, 0x1000 - part, &rotB, part, rot);
        n++;
    } else {
        a = &((KeyBone *)keys[0])[bone].rot;
        COPY_VECTOR(*rot, a);
    }
    if (bits[(bone * 2) >> 5] & 2) {
        GET_KEYS(a, b, pos)
        COPY_VECTOR(posA, a);
        COPY_VECTOR(posB, b);
        MIX_VECTORS(&posA, 0x1000 - part, &posB, part, pos);
    } else {
        a = &((KeyBone *)keys[0])[bone].pos;
        COPY_VECTOR(*pos, a);
    }
}

/* More motions for a character (numbers from 0x80 on), ... */
void actorSetMoreMotions(Actor *a, void *motions) {
    motionsToPointers(motions, a->nbones);
    a->motions = motions;
}

/* ... only its own. */
void actorClearMoreMotions(Actor *a) {
    a->motions = NULL;
}

/* How many children a bone has. */
s32 boneCountChildren(ActorFile *file, s32 bone) {
    BoneInfo *info = (BoneInfo *)(file->skeleton + 1);
    s32 n = *file->skeleton;
    s32 count = 0;

    while (--n != -1) {
        if (bone == info->parent) {
            count++;
        }
        info++;
    }
    return count;
}

/* A point of the character (POINT_...) and the matrix of its bone, ... */
void actorGetPoint(Actor *a, s32 point, s32 *v, MATRIX **m) {
    SVECTOR *p = &a->model->places->points[point];

    *v = (s32)p;
    *m = &a->bones[p->pad].world;
}

/* ... where it is in the world. */
void actorGetPointPos(Actor *a, s32 point, VECTOR *pos) {
    s32 v;
    MATRIX *m;

    actorGetPoint(a, point, &v, &m);
    ApplyMatrix(m, (SVECTOR *)v, pos);
    pos->vx += m->t[0];
    pos->vy += m->t[1];
    pos->vz += m->t[2];
}

/* The box around it, as it is now, but not turned: from the places of its bones. */
void actorGetBox(Actor *a, SVECTOR *min, SVECTOR *max) {
    SVECTOR lo, hi, r, v;
    VECTOR o;
    MATRIX m;
    s32 unused[16]; /* FAKE: unused */
    s32 i;

    lo.vx = lo.vy = lo.vz = 0x7FFF;
    hi.vx = hi.vy = hi.vz = -0x8000;
    r.vx = -a->rot.vx;
    r.vy = -a->rot.vy;
    r.vz = -a->rot.vz;
    RotMatrix(&r, &m);
    m.t[0] = -a->bones->local.t[0];
    m.t[1] = 0;
    m.t[2] = -a->bones->local.t[2];
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    for (i = 0; i < a->nbones; i++) {
        v.vx = a->bones[i].world.t[0] - (a->pos.vx >> 12);
        v.vy = a->bones[i].world.t[1] - (a->pos.vy >> 12);
        v.vz = a->bones[i].world.t[2] - (a->pos.vz >> 12);
        gte_ldv0(&v);
        gte_rt();
        gte_stlvnl(&o);
        if (o.vx < lo.vx) {
            lo.vx = o.vx;
        }
        if (o.vx > hi.vx) {
            hi.vx = o.vx;
        }
        if (o.vy < lo.vy) {
            lo.vy = o.vy;
        }
        if (o.vy > hi.vy) {
            hi.vy = o.vy;
        }
        if (o.vz < lo.vz) {
            lo.vz = o.vz;
        }
        if (o.vz > hi.vz) {
            hi.vz = o.vz;
        }
    }
    *min = lo;
    *max = hi;
}

/* The matrix of a bone without a motion: in its parent, ... */
void boneRestMatrix(Actor *a, s32 bone, MATRIX *m) {
    SVECTOR r;

    r.vx = a->bones[bone].info->rx;
    r.vy = a->bones[bone].info->ry;
    r.vz = a->bones[bone].info->rz;
    RotMatrixZYX_gte(&r, m);
    m->t[0] = a->bones[bone].info->tx;
    m->t[1] = a->bones[bone].info->ty;
    m->t[2] = a->bones[bone].info->tz;
}

/* ... in the world. */
void boneRestWorldMatrix(Actor *a, s32 bone, MATRIX *m) {
    MATRIX own;

    boneRestMatrix(a, bone, &own);
    CompMatrix(&a->bones[a->bones[bone].info->parent].world, &own, m);
}

/* From now on its head turns to Actor.look. m: turns it before its own rotation, or 0. slow: up to 0xFFF, 0: as before. */
void actorStartLook(Actor *a, MATRIX *m, s32 slow) {
    s32 unused[2]; /* FAKE: unused */
    VECTOR s, r, v;
    MATRIX c, d;
    s32 i;

    if ((u16)(slow - 1) < 0xFFF) {
        a->headSlow = slow;
    }
    i = a->model->places->points[POINT_HEAD].pad;
    if (!a->bones[i].info->flags.b.own) {
        boneRestWorldMatrix(a, i, &c);
        v.vx = 0;
        v.vy = 0;
        v.vz = 0x1000;
        RotMatrix(&a->rot, &d);
        if (m != NULL) {
            MulMatrix2(m, &d);
        }
        ApplyMatrixLV(&d, &v, &v);
        s.vx = 0x1000000 / a->scale.vx;
        s.vy = 0x1000000 / a->scale.vy;
        s.vz = 0x1000000 / a->scale.vz;
        ScaleMatrix(&c, &s);
        TransposeMatrix(&c, &d);
        ApplyMatrixLV(&d, &v, &r);
        VectorNormal(&r, &r);
        a->headDir = r;
        a->bones[i].info->flags.b.own = 1;
        a->bones[i].info->flags.b.stop = 0;
        a->bones[i].move = headLookMove;
    }
}

/* It looks straight ahead again, then the head moves with the motion as before. */
void actorStopLook(Actor *a, MATRIX *m) {
    VECTOR p, v;
    MATRIX r;
    s32 i = a->model->places->points[POINT_HEAD].pad;

    if (a->bones[i].info->flags.b.own == 1) {
        actorGetPointPos(a, POINT_HEAD, &p);
        v.vx = 0;
        v.vy = 0;
        v.vz = -0x1000;
        RotMatrix(&a->rot, &r);
        if (m != NULL) {
            MulMatrix2(m, &r);
        }
        ApplyMatrixLV(&r, &v, &v);
        a->look.vx = p.vx + v.vx;
        a->look.vy = p.vy + v.vy;
        a->look.vz = p.vz + v.vz;
        a->bones[i].info->flags.b.stop = 1;
    }
}

/* The rotation (x and z) that turns the y axis to v. */
void rotToDirection(VECTOR *v, SVECTOR *rot) {
    MATRIX m;
    VECTOR r;

    rot->vx = -ratan2(v->vz, v->vy);
    rot->vy = 0;
    rot->vz = 0;
    RotMatrix(rot, &m);
    ApplyMatrixLV(&m, v, &r);
    rot->vx = -rot->vx;
    rot->vz = -ratan2(r.vx, r.vy);
}

#define ABS(n) ((n) < 0 ? -(n) : (n))
/* Bone.move of a head that looks at Actor.look: some of the way each frame, and not farther than a neck can. */
void headLookMove(Actor *a, Bone *unused, s32 bone) {
    MATRIX m, r;
    VECTOR d, v, u;
    SVECTOR now, goal;
    s32 slow = a->headSlow;
    s32 lo, hi, n;

    boneRestWorldMatrix(a, bone, &m);
    actorGetPointPos(a, POINT_HEAD, &u);
    u.vx -= a->look.vx;
    u.vy -= a->look.vy;
    u.vz -= a->look.vz;
    VectorNormal(&u, &u);
    d.vx = 0x1000000 / a->scale.vx;
    d.vy = 0x1000000 / a->scale.vy;
    d.vz = 0x1000000 / a->scale.vz;
    ScaleMatrix(&m, &d);
    TransposeMatrix(&m, &r);
    ApplyMatrixLV(&r, &u, &v);
    VectorNormal(&v, &v);
    rotToDirection(&v, &goal);
    rotToDirection(&a->headDir, &now);
    if (goal.vz < now.vz) {
        lo = goal.vz;
        hi = now.vz;
    } else {
        lo = now.vz;
        hi = goal.vz;
    }
    if (lo < -0x180) {
        lo = -0x180;
    }
    if (hi > 0x200) {
        hi = 0x200;
    }
    n = gFrames;
    u = a->headDir;
    d = v;
    for (; n != 0; n--) {
        v = d;
        LoadAverage12(&a->headDir, &v, slow, 0x1000 - slow, &v);
        VectorNormal(&v, &v);
        rotToDirection(&v, &now);
        if (now.vx > 0x200) {
            now.vx = 0x200;
        } else if (now.vx < -0x200) {
            now.vx = -0x200;
        }
        if (now.vz > hi) {
            now.vz = hi;
        } else if (now.vz < lo) {
            now.vz = lo;
        }
        RotMatrix(&now, &r);
        v.vx = 0;
        v.vy = 0x1000;
        v.vz = 0;
        ApplyMatrixLV(&r, &v, &v);
        VectorNormal(&v, &v);
        a->headDir = v;
    }
    r.t[0] = a->bones[bone].info->tx;
    r.t[1] = a->bones[bone].info->ty;
    r.t[2] = a->bones[bone].info->tz;
    boneRestMatrix(a, bone, &m);
    MulMatrix(&r, &m);
    a->bones[bone].local = r;
    d.vx = v.vx - u.vx;
    d.vy = v.vy - u.vy;
    d.vz = v.vz - u.vz;
    if (ABS(d.vx) < 0x40 && ABS(d.vz) < 0x40) {
        a->bones[bone].info->flags.b.turns = 0;
        if (a->bones[bone].info->flags.b.stop) {
            a->bones[bone].info->flags.b.stop = 0;
            a->bones[bone].info->flags.b.own = 0;
            a->bones[bone].move = NULL;
        }
    } else {
        a->bones[bone].info->flags.b.turns = 1;
    }
}

/* Does nothing. */
void actorEmpty1(void) {
}

/* Memory for the corners of the character that is drawn: their places on the screen, then their depths. n: of the biggest one. */
void allocVertexBuffer(s32 n, s32 top) {
    memNameNext("VERTEX BUF");
    gVertsOut = gVertBuffer = memAlloc(n * sizeof(SVECTOR) + n * 4, top, 4);
    gVertsDrawn = gVertBuffer;
    gDepthsDrawn = gDepthsOut = gDepthBuffer = (SVECTOR *)((u8 *)gVertBuffer + n * 8);
}

/* Free it. */
void freeVertexBuffer(void) {
    if (gVertBuffer != NULL) {
        memFree(gVertBuffer);
        gVertsOut = NULL;
        gVertBuffer = NULL;
        gVertsDrawn = NULL;
    }
}


typedef struct {
    RECT r[3];                          /* open, half closed, closed; the right eye is beside the left one */
} Eyes;
/* What Actor has from 0x100 on. Some functions only match with a pointer to it. */
typedef struct {
    void *scripts, *moreScripts;
    s16 *args;
    Actor *takenBy;       /* 0x10C */
    s16 late, depth;
    s16 *calls[4];
    u8 pad24[0x98];
    u8 eyes, unused1BD, unused1BE, drawn;
} ActorState;
#define stateOf(a) ((ActorState *)&(a)->scripts)
extern Eyes gPartyEyes[];               /* pictures of the eyes of each party member, not of the model */
extern MATRIX gModelLight;               /* directions of three lights, see colorLightsTask, ... */
extern MATRIX gModelLightColor;               /* ... their colors: blue, green, red */
extern MATRIX *gHighlightMatrix;              /* matrix of the model that has highlights */
extern SVECTOR gLightDirection;              /* direction of the light */
extern SVECTOR gEyePlace;              /* place of the eye */
extern s32 gHighlightFace;                  /* number of the first face, for its normal */
extern s16 gScriptSharedVars[];                /* variables that all scripts share */
s32 VectorNormalSS(SVECTOR *v0, SVECTOR *v1);
void vertsTransform(SVECTOR *in, SVECTOR *out, s32 n, s32 step);
void vertsMix(SVECTOR *a, SVECTOR *b, s16 partA, s16 partB, SVECTOR *out, s32 n);
void drawHighlightsGT3(Model *m, ModelGT3 *f, u32 *ot);
void drawHighlightsGT4(Model *m, ModelGT4 *f, u32 *ot);
s32 highlightAt(SVECTOR *normal, SVECTOR *corner, SVECTOR *eye, SVECTOR *light);
void actorStartColorLights(Actor *a);
void modelDrawHighlights(Model *m, u32 *ot);
void modelDrawLit(Model *m, u32 *ot);

/* Close and open the eyes now and then. */
void actorBlink(Actor *a) {
    if (a->flags & ACTOR_BLINKS) {
        a->blinkTime -= gFrames;
        if (a->blinkTime <= 0) {
            s32 n;

            if (a->eyes == 0) {
                a->blinkTime = 6;
                n = 2;
            } else {
                a->blinkTime = (rand() % 60) * (rand() % 6 + 4);
                n = 0;
            }
            actorSetEyes(a, n);
        }
    }
}

/* Copy the open eyes of the texture to where the other pictures of the eyes are. */
void actorSaveOpenEyes(Actor *a) {
    RECT left, right, to, to2;
    u16 x, y;
    s32 i;
    u32 uv;

    actorGetTexturePos(a, (s16 *)&x, (s16 *)&y);
    i = (x >> 6) - 10;
    if (i < 3) {
        uv = ((u32 **)a->scripts)[1][0x20];
        left.w = right.w = 0x10;
        left.h = right.h = 0x20;
        left.x = x + ((uv & 0xFF) >> 1);
        left.y = y + ((uv >> 8) & 0xFF);
        right.x = x + ((uv >> 17) & 0x7F);
        right.y = y + (uv >> 24);
        to = gPartyEyes[i].r[0];
        to2 = gPartyEyes[i].r[0];
        to2.x += 0x10;
        MoveImage(&left, to.x, to.y);
        DrawSync(0);
        MoveImage(&right, to2.x, to2.y);
        DrawSync(0);
    }
}

/* Put other eyes in the texture. */
void actorSetEyes(Actor *a, s32 n) {
    RECT left, right, from, from2;
    u16 x, y;
    s32 i, z;
    u32 uv;
    DR_MOVE *p;
    ActorState *e = stateOf(a);

    if (e->eyes != n) {
        actorGetTexturePos(a, (s16 *)&x, (s16 *)&y);
        i = (x >> 6) - 10;
        uv = ((u32 **)a->scripts)[1][0x20];
        left.w = right.w = 0x10;
        left.h = right.h = 0x20;
        left.x = x + ((uv & 0xFF) >> 1);
        left.y = y + ((uv >> 8) & 0xFF);
        right.x = x + ((uv >> 17) & 0x7F);
        right.y = y + (uv >> 24);
        from = gPartyEyes[i].r[n];
        from2 = gPartyEyes[i].r[n];
        from2.x += 0x10;
        p = (DR_MOVE *)gPacket;
        if ((u8 *)(p + 2) < gPacketEnd) {
            gPacket = (u8 *)(p + 2);
            SetDrawMove(p, &from, left.x, left.y);
            SetDrawMove(p + 1, &from2, right.x, right.y);
            z = 10 - e->drawn;      /* later ones are drawn first, so that the last one wins */
            if (z < 0) {
                z = 0;
            }
            addPrim(gOt + z, p);
            addPrim(gOt + z, p + 1);
        }
        e->eyes = n;
        e->drawn++;
    }
}

/* Once per frame for all. */
void updateBlinks(void) {
    s32 i = 0;
    BattleChar *c;

    while ((c = lookupChar(i)) != NULL) {
        i++;
        c->actor->eyesDrawn = 0;
    }
}

/* The corners of a character in the world, to *out: each is moved by its bone, or by two, each to some part. */
void actorTransformVerts(Actor *a, SVECTOR **out) {
    SVECTOR b0[16], b1[16];
    s32 n;
    s32 *meshes;
    SVECTOR *to;
    Bone *bones;
    s32 *s, *mesh;
    SVECTOR *from;
    s32 count, k, bone, bone2;
    s16 part, part2;

    meshes = a->model->meshes;
    to = *out;
    n = *meshes++;
    bones = a->bones;
    do {
        mesh = (s32 *)*meshes++;
        count = mesh[3];
        from = (SVECTOR *)mesh[4];
        s = mesh + 5;
        while (--count != -1) {
            bone = *s++;
            k = bone & 0xFFFF;
            bone >>= 16;
            gte_SetRotMatrix(&bones[bone].world);
            gte_SetTransMatrix(&bones[bone].world);
            vertsTransform(from, to, k, sizeof(SVECTOR));
            from += k;
            to += k;
        }
        count = *s++;
        from = (SVECTOR *)*s++;
        while (--count != -1) {
            k = *s++;
            bone = *s++;
            bone2 = *s++;
            part = bone >> 16;
            part2 = bone2 >> 16;
            bone &= 0xFFFF;
            bone2 &= 0xFFFF;
            while (k > 16) {
                gte_SetRotMatrix(&bones[bone2].world);
                gte_SetTransMatrix(&bones[bone2].world);
                vertsTransform(from, b1, 16, 2 * sizeof(SVECTOR));
                gte_SetRotMatrix(&bones[bone].world);
                gte_SetTransMatrix(&bones[bone].world);
                vertsTransform(from + 1, b0, 16, 2 * sizeof(SVECTOR));
                vertsMix(b0, b1, part, part2, to, 16);
                from += 32;
                k -= 16;
                to += 16;
            }
            gte_SetRotMatrix(&bones[bone2].world);
            gte_SetTransMatrix(&bones[bone2].world);
            vertsTransform(from, b1, k, 2 * sizeof(SVECTOR));
            gte_SetRotMatrix(&bones[bone].world);
            gte_SetTransMatrix(&bones[bone].world);
            vertsTransform(from + 1, b0, k, 2 * sizeof(SVECTOR));
            vertsMix(b0, b1, part, part2, to, k);
            from += k * 2;
            to += k;
        }
    } while (--n != 0);
}

/* Move n corners by the matrix that is in the GTE. */
INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", vertsTransform);

/* Mix two lists of corners. */
INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", vertsMix);

/* The file of the weapon for a hand. */
void actorSetWeapon(Actor *a, void *file, s32 hand) {
    a->held[hand].file = file;
}

#define PLACE_WEAPON(h, place)      \
    h.rot.vx = place->rx;           \
    h.rot.vy = place->ry;           \
    h.rot.vz = place->rz;           \
    h.x = place->x << 12;           \
    h.y = place->y << 12;           \
    h.z = place->z << 12;           \
    h.bone = place->bone;           \
    h.hidden = 0

/* Make the models of its weapons in the memory from mem to end, ... */
void actorMakeWeaponsAt(Actor *a, void *mem, void *end) {
    HandPlace *place = a->model->places->hands;
    void *file;
    s32 i;

    for (i = 0; i < 2; i++, place++) {
        file = a->held[i].file;
        if (file != NULL) {
            modelFileToPointers(file);
            modelCreateAt(file, 0, mem, end);
            a->held[i].model = (Model *)mem;
            mem = (ModelObject *)mem + 1;
            if (a->flags & ACTOR_COLOR_LIGHTS) {
                modelSetDraw(a->held[i].model, modelDrawLit);
            } else {
                modelSetDraw(a->held[i].model, modelDrawHighlights);
            }
        }
        PLACE_WEAPON(a->held[i], place);
    }
    if (file != NULL) {
        if (a->flags & ACTOR_COLOR_LIGHTS) {
            Kz_modelGetNormalPolygon(a->held[0].model, 1);
            modelMakeVertNormalsAt(a->held[0].model, mem, end);
            memFree(a->held[0].model->faceNormals);
            a->held[0].model->faceNormals = NULL;
            a->held[1].model->normals = mem;
        } else {
            Kz_modelSetNormalPolygon(a->held[0].model, mem, end);
            a->held[1].model->faceNormals = mem;
        }
    }
    if (a->flags & ACTOR_COLOR_LIGHTS) {
        actorStartColorLights(a);
    }
}

/* ... in new memory. */
void actorMakeWeapons(Actor *a, s32 top) {
    HandPlace *place = a->model->places->hands;
    void *file;
    s32 i;

    for (i = 0; i < 2; i++) {
        file = a->held[i].file;
        if (file != NULL) {
            modelFileToPointers(file);
            memNameNext("WEPON");
            a->held[i].model = modelCreate(file, 0, top);
            if (a->flags & ACTOR_COLOR_LIGHTS) {
                memNameNext("WEPON PNORM");
                Kz_modelGetNormalPolygon(a->held[i].model, (top + 1) & 1);
                memNameNext("WEPON VNORM");
                modelMakeVertNormals(a->held[i].model, top);
                memFree(a->held[i].model->faceNormals);
                a->held[i].model->faceNormals = NULL;
                modelSetDraw(a->held[i].model, modelDrawLit);
            } else {
                Kz_modelGetNormalPolygon(a->held[i].model, top);
                modelSetDraw(a->held[i].model, modelDrawHighlights);
            }
        }
        PLACE_WEAPON(a->held[i], place);
        place++;
    }
    if (a->flags & ACTOR_COLOR_LIGHTS) {
        actorStartColorLights(a);
    }
}
/* For gWhoNames. */
const char gGetActorText[] = "GET_ACTOR";
const char gGetTargetText[] = "GET_TARGET";
const char gGetCasterText[] = "GET_CASTER";
const char gFinderTextPad[] = ""; /* aligns the jump table */

/* Free the models of its weapons. */
void actorFreeWeapons(Actor *a) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (a->held[i].model != NULL) {
            modelFree(a->held[i].model);
            a->held[i].model = NULL;
        }
    }
}

/* Draw its weapons. */
void actorDrawWeapons(Actor *a, u32 *ot) {
    MATRIX own, m;
    u8 unused[0x20]; /* FAKE: unused */
    SVECTOR v;
    VECTOR d;
    s16 *p;
    MATRIX *bone;
    HeldItem *h;
    Model *model;
    s32 i, near;
    s32 flags, blend;

    if (*(u32 *)&a->uvAdd & ((ACTOR_HIDDEN | ACTOR_NO_WEAPONS) << 16)) {
        return;
    }
    for (h = a->held, i = 2; i != 0; h++, i--) {
        model = h->model;
        if (model != NULL && h->hidden == 0) {
            RotMatrixZYX_gte(&h->rot, &own);
            actorGetPoint(a, h->bone, (s32 *)&p, &bone);
            own.t[0] = p[0] + (h->x >> 12);
            own.t[1] = p[1] + (h->y >> 12);
            own.t[2] = p[2] + (h->z >> 12);
            CompMatrix(bone, &own, &m);
            if (!(a->flags & ACTOR_COLOR_LIGHTS)) {
                SetLightMatrix(&m);
                gHighlightMatrix = &m;
                v.vx = m.t[0] - gShadowLight.vx;
                v.vy = m.t[1] - gShadowLight.vy;
                v.vz = m.t[2] - gShadowLight.vz;
                if ((__builtin_abs(v.vx) > 0x4000) | (__builtin_abs(v.vy) > 0x4000) | (__builtin_abs(v.vz) > 0x4000)) {
                    v.vx = 0x1000;
                    v.vz = 0;
                    v.vy = 0;
                }
                VectorNormalSS(&v, &gLightDirection);
            } else {
                MulMatrix0(&m, &gModelLight, &own);
                SetLightMatrix(&own);
                SetColorMatrix(&gModelLightColor);
                SetBackColor(0xC0, 0xC0, 0xC0);
            }
            CompMatrix(gActorCamera, &m, &own);
            SetRotMatrix(&own);
            SetTransMatrix(&own);
            flags = model->flags;
            blend = (u16)model->blend;
            if (a->flags & ACTOR_TRANSLUCENT) {
                model->flags = flags | MODEL_TRANSLUCENT;
                model->blend |= a->tpage & 0x60;
            }
            d.vx = __builtin_abs(gEyePlace.vx - own.t[0]);
            d.vy = __builtin_abs(gEyePlace.vy - own.t[1]);
            d.vz = __builtin_abs(gEyePlace.vz - own.t[2]);
            near = d.vx < 0x1000;
            if (d.vy < 0x1000) {
                near++;
            }
            if (d.vz < 0x1000) {
                near++;
            }
            if (a->flags & ACTOR_COLOR_LIGHTS) {
                modelSetDraw(model, modelDrawLit);
            } else if (near == 3) {
                modelSetDraw(model, modelDrawHighlights);
            } else {
                modelResetDraw(model);
            }
            modelDraw(model, ot);
            model->blend = blend;
            model->flags = flags;
        }
    }
}

typedef struct {
    ACTOR_TASK;
    SVECTOR rot;
    SVECTOR lights[3];
} LightsTask;

/* The three colored lights turn. */
void colorLightsTask(LightsTask *t) {
    MATRIX m;

    t->rot.vx += 0x20;
    t->rot.vz += 0x40;
    t->rot.vx &= 0xFFF;
    t->rot.vz &= 0xFFF;
    RotMatrixZYX_gte(&t->rot, &m);
    ApplyMatrixSV(&m, &t->lights[0], (SVECTOR *)gModelLight.m[0]);
    ApplyMatrixSV(&m, &t->lights[1], (SVECTOR *)gModelLight.m[1]);
    ApplyMatrixSV(&m, &t->lights[2], (SVECTOR *)gModelLight.m[2]);
}

/* Does nothing. */
void actorEmpty2(void) {
}

/* Start the three colored lights around an actor. */
void actorStartColorLights(Actor *a) {
    LightsTask *t = actorTaskStart(a, colorLightsTask);

    t->actor = a;
    t->rot.vx = t->rot.vy = t->rot.vz = 0;
    t->lights[0].vx = 0;
    t->lights[0].vy = 0x1000;
    t->lights[0].vz = 0;
    t->lights[1].vx = -0xB50;
    t->lights[1].vy = -0xB50;
    t->lights[1].vz = 0;
    t->lights[2].vx = 0xB50;
    t->lights[2].vy = -0xB50;
    t->lights[2].vz = 0;
}

/* Draw a model with highlights (only GT3 and GT4). */
void modelDrawHighlights(Model *m, u32 *ot) {
    u32 *p;
    s32 n;

    gHighlightFace = 0;
    if (!(m->flags & MODEL_HIDDEN)) {
        p = (u32 *)m->prims;
        n = *p++;
        while (--n != -1) {
            u32 v = *p;

            switch (v & 0x3C) {
            case 0x34:
                drawHighlightsGT3(m, (ModelGT3 *)p, ot);
                break;
            case 0x3C:
                drawHighlightsGT4(m, (ModelGT4 *)p, ot);
                break;
            }
            p += 2;
            gHighlightFace += v >> 16;
        }
    }
}

#define ADD_LIGHT(c, light)                         \
    t = c.r + light;                                \
    *(s8 *)&c.r = t < 0x100 ? t : -1;                     \
    t = c.g + light;                                \
    *(s8 *)&c.g = t < 0x100 ? t : -1;                     \
    t = c.b + light;                                \
    *(s8 *)&c.b = t < 0x100 ? t : -1

/* Draw shaded textured triangles with highlights. */
void drawHighlightsGT3(Model *m, ModelGT3 *f, u32 *ot) {
    CVECTOR color /* not used */, c0, c1, c2;
    SVECTOR light, eye;
    s32 t, opz, xy0, xy1, xy2, otz;
    s32 translucent, blend, add, last;
    u16 uv;
    s32 shift, n, face;
    SVECTOR *verts, *normals;
    s32 l0, l1, l2;
    u32 i0, i1, i2;
    POLY_GT3 *p;

    p = (POLY_GT3 *)gPacket;
    light = gLightDirection;
    eye = gEyePlace;
    add = m->depth;
    shift = gDepthShift;
    face = gHighlightFace;
    last = (1 << (14 - shift)) - 1;
    translucent = m->flags & MODEL_TRANSLUCENT;
    blend = (u16)m->blend << 16;
    color = m->color;
    n = ((PrimList *)f)->count;
    f = ((PrimList *)f)->data;
    verts = m->verts;
    normals = m->faceNormals;
    if ((u8 *)(p + n) < gPacketEnd) {
        while (--n != -1) {
            i1 = *(u32 *)&f->i0;
            i2 = *(u32 *)f->uv2;
            i0 = i1 & 0xFFFF;
            i1 >>= 16;
            uv = i2;
            i2 >>= 16;
            gte_ldv3(&verts[i0], &verts[i1], &verts[i2]);
            gte_rtpt();
            gte_stflg(&t);
            if (t < 0) {
                goto next;
            }
            gte_nclip();
            gte_stopz(&opz);
            if (opz <= 0) {
                goto next;
            }
            gte_stsxy3(&xy0, &xy1, &xy2);
            gte_avsz3();
            t = xy0 & xy1 & xy2;
            t |= t >> 16;
            if (t & 0x8000) {           /* all are left of the screen or above it */
                goto next;
            }
            gte_stotz(&otz);
            otz = (otz >> shift) + add;
            if (otz > last) {
                otz = last;
            } else if (otz < 0) {
                otz = 0;
            }
            c2 = f->c[2];
            c1 = f->c[1];
            c0 = f->c[0];
            l0 = highlightAt(&normals[face], &verts[i0], &eye, &light);
            l1 = highlightAt(&normals[face], &verts[i1], &eye, &light);
            l2 = highlightAt(&normals[face], &verts[i2], &eye, &light);
            ADD_LIGHT(c2, l2);
            ADD_LIGHT(c1, l1);
            ADD_LIGHT(c0, l0);
            c0.cd |= translucent;
            *(s32 *)&p->x0 = xy0;
            *(s32 *)&p->x1 = xy1;
            *(s32 *)&p->x2 = xy2;
            *(s32 *)&p->r0 = *(s32 *)&c0;
            *(s32 *)&p->r1 = *(s32 *)&c1;
            *(s32 *)&p->r2 = *(s32 *)&c2;
            *(u32 *)&p->u0 = *(u32 *)f->uv0;
            if (translucent) {
                *(u32 *)&p->u1 = (*(u32 *)f->uv1 & 0xFF9FFFFF) | blend;
            } else {
                *(u32 *)&p->u1 = *(u32 *)f->uv1;
            }
            *(u16 *)&p->u2 = uv;
            gte_AddPrim(&ot[otz], p, 0x0900);
            p++;
        next:
            do { /* FAKE: only decides the registers */
                f++;
            } while (0);
            face++;
        }
        gPacket = (u8 *)p;
    }
}

/* Draw shaded textured quads with highlights. */
void drawHighlightsGT4(Model *m, ModelGT4 *f, u32 *ot) {
    CVECTOR color /* not used */, c0, c1, c2, c3;
    SVECTOR light, eye;
    s32 t, opz, xy0, xy1, xy2, xy3, otz;
    s32 translucent, blend, add, last, shift, n, face;
    SVECTOR *verts, *normals;
    s32 l0, l1, l2, l3;
    u32 i0, i1, i2, i3;
    POLY_GT4 *p;

    p = (POLY_GT4 *)gPacket;
    light = gLightDirection;
    eye = gEyePlace;
    add = m->depth;
    shift = gDepthShift;
    face = gHighlightFace;
    last = (1 << (14 - shift)) - 1;
    translucent = m->flags & MODEL_TRANSLUCENT;
    blend = (u16)m->blend << 16;
    color = m->color;
    n = ((PrimList *)f)->count;
    f = ((PrimList *)f)->data;
    verts = m->verts;
    normals = m->faceNormals;
    if ((u8 *)(p + n) < gPacketEnd) {
        while (--n != -1) {
            i1 = *(u32 *)&f->i[0];
            i3 = *(u32 *)&f->i[2];
            i0 = i1 & 0xFFFF;
            i1 >>= 16;
            i2 = i3 & 0xFFFF;
            i3 >>= 16;
            gte_ldv3(&verts[i0], &verts[i1], &verts[i2]);
            gte_rtpt();
            gte_stflg(&t);
            if (t & 0x80000000) {
                goto next;
            }
            gte_nclip();
            gte_stopz(&opz);
            if (opz <= 0) {
                goto next;
            }
            gte_stsxy3(&xy0, &xy1, &xy2);
            gte_ldv0(&verts[i3]);
            gte_rtps();
            gte_stflg(&t);
            if (t & 0x80000000) {
                goto next;
            }
            gte_stsxy(&xy3);
            gte_avsz4();
            t = xy0 & xy1 & xy2 & xy3;
            t |= t >> 16;
            if (t & 0x8000) {
                goto next;
            }
            gte_stotz(&otz);
            otz = (otz >> shift) + add;
            if (otz > last) {
                otz = last;
            } else if (otz < 0) {
                otz = 0;
            }
            c3 = f->c[3];
            c2 = f->c[2];
            c1 = f->c[1];
            c0 = f->c[0];
            l0 = highlightAt(&normals[face], &verts[i0], &eye, &light);
            l1 = highlightAt(&normals[face], &verts[i1], &eye, &light);
            l2 = highlightAt(&normals[face], &verts[i2], &eye, &light);
            l3 = highlightAt(&normals[face], &verts[i3], &eye, &light);
            ADD_LIGHT(c3, l3);
            ADD_LIGHT(c2, l2);
            ADD_LIGHT(c1, l1);
            ADD_LIGHT(c0, l0);
            c0.cd |= translucent;
            *(s32 *)&p->x0 = xy0;
            *(s32 *)&p->x1 = xy1;
            *(s32 *)&p->x2 = xy2;
            *(s32 *)&p->x3 = xy3;
            xy0 = *(u32 *)f->uv2;       /* FAKE: in xy0, only decides the stack */
            *(s32 *)&p->r0 = *(s32 *)&c0;
            *(s32 *)&p->r1 = *(s32 *)&c1;
            *(s32 *)&p->r2 = *(s32 *)&c2;
            *(s32 *)&p->r3 = *(s32 *)&c3;
            *(u32 *)&p->u0 = *(u32 *)f->uv0;
            if (translucent) {
                *(u32 *)&p->u1 = (*(u32 *)f->uv1 & 0xFF9FFFFF) | blend;
            } else {
                *(u32 *)&p->u1 = *(u32 *)f->uv1;
            }
            *(u16 *)&p->u2 = *(u16 *)&xy0;
            *(u16 *)&p->u3 = ((u16 *)&xy0)[1];
            gte_AddPrim(&ot[otz], p, 0x0C00);
            p++;
        next:
            f++;
            face++;
        }
        gPacket = (u8 *)p;
    }
}

#define gte_llv0() __asm__ volatile ("nop; nop; mvmva 1, 1, 0, 3, 0")
/* How bright a highlight is at a corner, 0 to 0xFF: how well the light that the face reflects hits the eye, to the power of 12. */
s32 highlightAt(SVECTOR *normal, SVECTOR *corner, SVECTOR *eye, SVECTOR *light) {
    SVECTOR n, v, e, l, r;
    s32 s, t;

    l.vx = -light->vx;
    l.vy = -light->vy;
    l.vz = -light->vz;
    gte_ldv0(normal);
    gte_llv0();
    gte_stsvir(&n);
    VectorNormalSS(&n, &n);
    gte_ldv0(corner);
    gte_llv0();
    gte_stsvir(&v);
    v.vx += gHighlightMatrix->t[0];
    v.vy += gHighlightMatrix->t[1];
    v.vz += gHighlightMatrix->t[2];
    e.vx = eye->vx - v.vx;
    e.vy = eye->vy - v.vy;
    e.vz = eye->vz - v.vz;
    VectorNormalSS(&e, &e);
    s = (n.vx * l.vx + n.vy * l.vy + n.vz * l.vz) >> 11;
    if (s > 0) {
        r.vx = ((s * n.vx) >> 12) - l.vx;
        r.vy = ((s * n.vy) >> 12) - l.vy;
        r.vz = ((s * n.vz) >> 12) - l.vz;
        VectorNormalSS(&r, &r);
        s = (r.vx * e.vx + r.vy * e.vy + r.vz * e.vz) >> 12;
        if (s > 0) {
            s = (s * s) >> 12;
            s = (s * s) >> 12;
            t = s;
            s = (s * s) >> 12;
            s = (s * t) >> 16;
            if (s >= 0x100) {
                s = 0xFF;
            }
            goto end;
        }
    }
    s = 0;
end:
    return s;
}

/* A point of a smooth curve near three points (a B-spline): t = 0: halfway from p[0] to p[1], 0x1000: halfway from p[1] to p[2]. */
void curveMiddlePoint(s32 t, SVECTOR *p, SVECTOR *out) {
    s32 rest = 0x1000 - t;
    s32 a = (rest * rest * 8) >> 12;
    s32 b = ((rest * t) >> 8) + 0x8000;
    s32 c = (t * t * 8) >> 12;

    out->vx = (p[0].vx * a + p[1].vx * b + p[2].vx * c) >> 16;
    out->vy = (p[0].vy * a + p[1].vy * b + p[2].vy * c) >> 16;
    out->vz = (p[0].vz * a + p[1].vz * b + p[2].vz * c) >> 16;
}

#define SHORT_ANGLE(d)                  \
    if (__builtin_abs(d) >= 0x800) {    \
        if (d < 0) {                    \
            d += 0x1000;                \
        } else if (d > 0) {             \
            d -= 0x1000;                \
        }                               \
    }

/* How far to turn from a to b, the short way round. */
void rotDifference(SVECTOR *a, SVECTOR *b, SVECTOR *d) {
    d->vx = b->vx - a->vx;
    d->vy = b->vy - a->vy;
    d->vz = b->vz - a->vz;
    SHORT_ANGLE(d->vx)
    SHORT_ANGLE(d->vy)
    SHORT_ANGLE(d->vz)
}

/* A variable of the character's script, 0x80: one that all share: its value, ... */
s16 scriptGetVar(Actor *a, s32 n) {
    if (!(n & 0x80)) {
        return a->vars[n & 0x7F];
    }
    return gScriptSharedVars[n & 0x7F];
}

/* ... where it is. */
s16 *scriptVar(Actor *a, s32 n) {
    if (!(n & 0x80)) {
        return &a->vars[n & 0x7F];
    }
    return &gScriptSharedVars[n & 0x7F];
}

/* What its file has before the scripts. */
u8 *actorGetFileHead(Actor *a) {
    return ((u8 **)a->scripts)[1];
}

/* Direction and distance from a to b: on the ground, ... */
void dirAndDistGround(VECTOR *a, VECTOR *b, VECTOR *dir, s32 *dist) {
    VECTOR d;

    d.vx = (b->vx - a->vx) >> 12;
    d.vz = (b->vz - a->vz) >> 12;
    d.vy = 0;
    *dist = SquareRoot0(d.vx * d.vx + d.vz * d.vz);
    VectorNormal(&d, dir);
}

/* ... with the height, ... */
void dirAndDist(VECTOR *a, VECTOR *b, VECTOR *dir, s32 *dist) {
    VECTOR d;

    d.vx = (b->vx - a->vx) >> 12;
    d.vz = (b->vz - a->vz) >> 12;
    d.vy = (b->vy - a->vy) >> 12;
    *dist = SquareRoot0(d.vx * d.vx + d.vy * d.vy + d.vz * d.vz);
    VectorNormal(&d, dir);
}

/* ... until this point of a touches b. */
void dirAndDistToTouch(Actor *a, Actor *b, VECTOR *dir, s32 *dist, s16 point) {
    VECTOR p, q;
    s32 r, t;

    dirAndDistGround(&a->pos, &b->pos, dir, dist);
    actorGetPointPos(a, point, &p);
    actorGetPointPos(b, POINT_HIT, &q);
    p.vx -= a->pos.vx >> 12;
    p.vz -= a->pos.vz >> 12;
    p.vy = 0;
    t = p.vx * p.vx + p.vz * p.vz;
    q.vx -= b->pos.vx >> 12;
    q.vz -= b->pos.vz >> 12;
    q.vy = 0;
    r = SquareRoot0(t);
    r += SquareRoot0(q.vx * q.vx + q.vz * q.vz);
    *dist -= r;
}

/* Where a has to go for that. */
void actorPlaceToTouch(Actor *a, Actor *b, VECTOR *pos, s16 point) {
    VECTOR dir;
    s32 dist;

    dirAndDistToTouch(a, b, &dir, &dist, point);
    pos->vx = a->pos.vx + dir.vx * dist;
    pos->vy = a->pos.vy + dir.vy * dist;
    pos->vz = a->pos.vz + dir.vz * dist;
}

/* The middle of a character, or that of a side of the box around it. */
void actorGetSidePos(Actor *a, u32 side, VECTOR *pos) {
    SVECTOR v;
    MATRIX m;
    VECTOR r;

    switch (side) {
    case 0:
        v.vx = 0;
        v.vy = 0;
        v.vz = 0;
        break;
    case 1:
        v.vx = a->max.vx;
        v.vy = 0;
        v.vz = 0;
        break;
    case 2:
        v.vx = a->min.vx;
        v.vy = 0;
        v.vz = 0;
        break;
    case 3:
        v.vx = 0;
        v.vy = 0;
        v.vz = a->min.vz;
        break;
    case 4:
        v.vx = 0;
        v.vy = 0;
        v.vz = a->max.vz;
        break;
    }
    RotMatrix(&a->rot, &m);
    m.t[0] = m.t[1] = m.t[2] = 0;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    gte_ldv0(&v);
    gte_rt();
    gte_stlvnl(&r);
    pos->vx = a->pos.vx + (r.vx << 12);
    pos->vy = a->pos.vy + (r.vy << 12);
    pos->vz = a->pos.vz + (r.vz << 12);
}

/* A point of an oval on the ground that is turned. */
void ovalPoint(s32 rx, s32 rz, s32 turn, s32 angle, VECTOR *pos) {
    pos->vx = rx * (rcos(turn) * rcos(angle) >> 12) - rz * (rsin(turn) * rsin(angle) >> 12);
    pos->vz = rx * (rsin(turn) * rcos(angle) >> 12) + rz * (rcos(turn) * rsin(angle) >> 12);
    pos->vy = 0;
}

/* More scripts for a character, ... */
void scriptSetMore(Actor *a, void *scripts) {
    offsetsToPointers(scripts);
    a->moreScripts = scripts;
}

/* ... only its own. */
void scriptClearMore(Actor *a) {
    a->moreScripts = NULL;
}

typedef s32 (*ScriptCommand)(Actor *);

extern ScriptCommand gActorCommands[];      /* the commands: from 0x32 on those of battle_800AA9DC.c */
extern s16 *gUnusedSwitch[];               /* the last SWITCH command; nothing reads it */
extern s32 gUnused32C4; /* only cleared */
extern s32 gKeepScripts;                  /* see unk_80040928.c */

#define FRAMES (*(s16 *)0x1F800010)     /* gFrames */
void actorTaskInit(void);               /* no tasks */
void actorTaskRunAll(void);             /* run them */

/* Generators of particles that a script starts at a point of the character. */
#define GEN_FOLLOWS 0x80                /* it goes with the character */
typedef struct {
    ACTOR_TASK;
    u8 how;                             /* 0x10: the angles: 0: as they are, 1: added to those of the character, 2: of the bone; GEN_FOLLOWS */
    u8 point;
    s16 time;                           /* 0x12: frames left, 0: no end */
    s16 rx, ry, rz;
    s16 x, y, z;                        /* 0x1A: added to the place */
    MATRIX m;                           /* 0x20 */
} GenTask;

/* The arguments of SET EFFECT. */
typedef struct {
    s16 code;
    u8 how, pad3;
    union {
        s16 h;
        u8 b;
    } point;
    s16 name[2];                        /* of the generators, four letters */
    s16 x, y, z;
    s16 rx, ry, rz;
} SetEffectArgs;

/* Start a script of a character. file: from 0x80 on one of those from scriptSetMore. For the developers it was
 * Kz_anmseqSetNubmer (or Number: the message may have a typo). */
void scriptStart(Actor *a, s32 file, s32 number) {
    s32 n = file;
    s32 *p;
    s32 base, off;

    if (file < 0x80) {
        p = a->scripts;
    } else {
        p = a->moreScripts;
        file &= 0x7F;
    }
    if (p == NULL) {
        dbgPrintf("Kz_anmseqSetNubmer(): err000\n");
        return;
    }
    if ((u32)file >= *p) {
        dbgPrintf("Kz_anmseqSetNubmer(): err001 %x\n", n);
        return;
    }
    file++;
    base = p[file];
    off = ((s16 *)base)[number];
    if (off == 0) {
        dbgPrintf("Kz_anmseqSetNubmer(): err002 %x %x\n", file, number);
        return;
    }
    a->args = (s16 *)(base + off);
    a->late = 0;
    a->takenBy = NULL;
    a->depth = 0;
}

static const char gScriptTextPad[] = "";

/* Run it for this frame. A command returns how many halfwords to go on, 0: that is all for now. */
void scriptRun(Actor *a) {
    ActorState *s = stateOf(a);
    s32 n = 0;

    if (s->args != NULL) {
        do {
            s->args += n;
            n = gActorCommands[s->args[0]](a);
        } while (n != 0);
    }
}

/* The commands. Their arguments follow the code. The names are ours, not those of the developers. */

/* 0x26: a variable: a number, ... */
s32 scriptSet(Actor *a) {
    s16 *arg = a->args;

    *scriptVar(a, arg[1]) = arg[2];
    return 3;
}

/* 0x29: ... another variable */
s32 scriptCopy(Actor *a) {
    s16 *arg = a->args;
    s16 *v = scriptVar(a, arg[1]);

    *v = *scriptVar(a, arg[2]);
    return 3;
}

#define END_SCRIPT(a) \
    (a)->args = NULL; \
    (a)->late = 0;

/* 0: the end, and one thing less that the battle waits for */
s32 scriptEndCounted(Actor *a) {
    END_SCRIPT(a)
    semaphoreDown();
    return 0;
}

/* 0x24: the end, the files of the attack are no longer needed */
s32 scriptEndAttack(Actor *a) {
    gAttackScripts = 0;
    END_SCRIPT(a)
    return 0;
}

/* 0x2A: just the end */
s32 scriptEnd(Actor *a) {
    END_SCRIPT(a)
    return 0;
}

/* 1: go to */
s32 scriptGoto(Actor *a) {
    ActorState *s = stateOf(a);

    s->args += s->args[1];
    return 1;
}

/* 2: call, ... */
s32 scriptCall(Actor *a) {
    ActorState *s = stateOf(a);
    s16 *arg;

    arg = s->calls[s->depth++] = s->args;
    s->args += arg[1];
    return 1;
}

/* 3: ... and return */
s32 scriptReturn(Actor *a) {
    ActorState *s = stateOf(a);

    s->args = s->calls[--s->depth];
    return 2;
}

#define COMPARE(r, how, x, y) \
    switch (how) { \
    case 0: \
        r = x == y; \
        break; \
    case 1: \
        r = x < y; \
        break; \
    case 2: \
        r = x > y; \
        break; \
    case 3: \
        r = x <= y; \
        break; \
    case 4: \
        r = x >= y; \
        break; \
    case 5: \
        r = x != y; \
        break; \
    case 6: \
        r = (x & y) != 0; \
        break; \
    }

/* 4: if: compare two variables, go on elsewhere when it is not so */
s32 scriptGotoUnless(Actor *a) {
    s16 *arg = a->args;
    s16 x = scriptGetVar(a, arg[1]);
    s16 y = scriptGetVar(a, arg[2]);
    s32 r;

    COMPARE(r, arg[3], x, y)
    if (r == 0) {
        return arg[4];
    }
    return 5;
}

/* Pads the jump table above to 8 words. */
const s32 pad_8008EB20 = 0;

/* 5: like scriptElse, but remembers where it was */
s32 scriptSkipRemember(Actor *a) {
    ActorState *s = stateOf(a);
    s16 *arg = s->args;

    gUnusedSwitch[0] = arg;
    s->args = arg + arg[1];
    return 2;
}

/* 6: if: compare two variables; when it is not so go to what is behind the scriptElse or scriptEndIf there */
s32 scriptIf(Actor *a) {
    s16 *arg = a->args;
    s16 x = scriptGetVar(a, arg[1]);
    s16 y = scriptGetVar(a, arg[2]);
    s32 r, n;

    COMPARE(r, arg[3], x, y)
    if (r == 0) {
        n = arg[4] + 2;
    } else {
        n = 5;
    }
    return n;
}

/* 7: else: here the first part is done, go to what is behind the scriptEndIf */
s32 scriptElse(Actor *a) {
    ActorState *s = stateOf(a);

    s->args += s->args[1];
    return 2;
}

/* 8: the end of an if */
s32 scriptEndIf(Actor *a) {
    return 2;
}

/* Wait. They return 1 when it is over; late then says how much too late. */

/* So many frames. 0: for ever. */
s32 waitScriptFrames(Actor *a, s32 frames) {
    ActorState *s = stateOf(a);
    s32 done = 0;

    if (s->late <= 0) {
        s->late += frames;
        if (frames > 0) {
            done = s->late <= 0;
        }
    } else {
        s->late -= FRAMES;
        if (s->late <= 0) {
            done = 1;
        }
    }
    return done;
}

/* Until so many frames before the end of the motion: a key frame takes 4. */
s32 waitScriptMotion(Actor *a, s32 frames) {
    ActorState *s = stateOf(a);
    s32 done = 0;

    if (s->late <= 0) {
        s16 n = ((a->length >> 8) - 1) * 4 - frames;

        if (n > 0) {
            s->late += n;
            done = s->late <= 0;
        } else {
            done = 1;
        }
    } else {
        s->late -= FRAMES;
        if (s->late <= 0) {
            done = 1;
        }
    }
    return done;
}

/* Until so many frames before the end of the movement. */
s32 waitScriptMove(Actor *a, s32 frames) {
    ActorState *s = stateOf(a);
    s32 done = 0;

    if (s->late <= 0) {
        s16 n = a->moveTime - frames;

        if (n > 0) {
            s->late += n;
            if (s->late <= 0) {
                done = 1;
            }
        } else {
            done = 1;
        }
    } else {
        s->late -= FRAMES;
        if (s->late <= 0) {
            done = 1;
        }
    }
    return done;
}

/* 9: wait */
s32 scriptWait(Actor *a) {
    return (waitScriptFrames(a, a->args[1]) != 0) * 2;
}

/* 0x30: as many frames as a variable says */
s32 scriptWaitVar(Actor *a) {
    return (waitScriptFrames(a, *scriptVar(a, a->args[1]) & 0x1FFF) != 0) * 2;
}

/* If the same character attacks next, the script ends here: the attacks follow each other at once. */
#define END_IF_NEXT(a) { \
    BattleAction *next = ((BattleAction *(*)(void))lookupNextAction)(); \
 \
    if (next != NULL && next->kind == 1) { \
        BattleChar *c = lookupCaster2(0); \
 \
        if (c != NULL && c->actor == a) { \
            END_SCRIPT(a) \
            semaphoreDown(); \
            return 0; \
        } \
    } \
}

/* 0x28: wait, but not if the same character attacks next */
s32 scriptWaitOrCombo(Actor *a) {
    s32 n;

    END_IF_NEXT(a)
    n = scriptWait(a);
    if (n == 2) {
        gAttackBefore = -1;
    }
    return n;
}

/* 0xA: wait for the end of the motion, ... */
s32 scriptWaitMotion(Actor *a) {
    return waitScriptMotion(a, 0) != 0;
}

/* 0x27: ... or some frames before, ... */
s32 scriptWaitMotionBefore(Actor *a) {
    return (waitScriptMotion(a, a->args[1]) != 0) * 2;
}

/* 0x2C: ... but not if the same character attacks next */
s32 scriptWaitMotionOrCombo(Actor *a) {
    s32 n;

    END_IF_NEXT(a)
    n = scriptWaitMotionBefore(a);
    if (n == 2) {
        gAttackBefore = -1;
    }
    return n;
}

/* 0x2B: wait for the end of the movement, or some frames before */
s32 scriptWaitMove(Actor *a) {
    return (waitScriptMove(a, a->args[1]) != 0) * 2;
}

/* 0x2F: how many vertical blanks a frame takes at least */
s32 scriptFrameRate(Actor *a) {
    gFrameVblanks = a->args[1];
    return 2;
}

/* 0xB: start a motion: number, how, ... */
s32 scriptMotion(Actor *a) {
    s16 *arg = a->args;

    actorStartMotion(a, arg[1], arg[2]);
    return 3;
}

/* 0x25: ... both from variables */
s32 scriptMotionVar(Actor *a) {
    s16 *arg = a->args;
    s16 number = scriptGetVar(a, arg[1]);
    s16 how = scriptGetVar(a, arg[2]);

    actorStartMotion(a, number, how);
    return 3;
}

/* 0xC: how fast it is */
s32 scriptMotionSpeed(Actor *a) {
    a->scriptSpeed = a->args[1];
    return 2;
}

/* 0xD: it repeats, ... */
s32 scriptLoopOn(Actor *a) {
    a->loop = 1;
    return 1;
}

/* 0xE: ... not */
s32 scriptLoopOff(Actor *a) {
    a->loop = 0;
    return 1;
}

/* 0xF: show the character, ... */
s32 scriptShow(Actor *a) {
    actorClearFlags(a, ACTOR_HIDDEN);
    return 1;
}

/* 0x10: ... hide it */
s32 scriptHide(Actor *a) {
    actorSetFlags(a, ACTOR_HIDDEN);
    return 1;
}

/* 0x11: show a mesh, ... */
s32 scriptShowMesh(Actor *a) {
    actorClearMeshFlags(a, a->args[1], 1);
    return 2;
}

/* 0x12: ... hide it */
s32 scriptHideMesh(Actor *a) {
    actorSetMeshFlags(a, a->args[1], 1);
    return 2;
}

/* 0x31: flag 0x10 of a mesh: each face is sorted by its farthest corner, not by the average */
s32 scriptSortFarthest(Actor *a) {
    s16 *arg = a->args;

    if (arg[2] == 0) {
        a->colors[arg[1]].cd &= ~0x10;
    } else {
        a->colors[arg[1]].cd |= 0x10;
    }
    return 3;
}

/* The matrix of a generator: v: the point, m: its bone. */
void particleTaskPlace(GenTask *task, SVECTOR *v, MATRIX *m) {
    GenTask *t = task; /* FAKE: only decides the order of the first instructions */
    SVECTOR r;
    VECTOR s;

    switch (t->how & 0x7F) {
    case 0:
        RotMatrixZYX((SVECTOR *)&t->rx, &t->m);
        break;
    case 1:
        r.vx = t->rx + t->actor->rot.vx;
        r.vy = t->ry + t->actor->rot.vy;
        r.vz = t->rz + t->actor->rot.vz;
        RotMatrixZYX(&r, &t->m);
        break;
    case 2:
        RotMatrixZYX((SVECTOR *)&t->rx, &t->m);
        MulMatrix(&t->m, m);
        break;
    }
    s.vx = t->actor->scale.vx;
    s.vy = t->actor->scale.vy;
    s.vz = t->actor->scale.vz;
    ScaleMatrix(&t->m, &s);
    ApplyMatrix(m, v, &s);
    t->m.t[0] = m->t[0] + s.vx + t->x;
    t->m.t[1] = m->t[1] + s.vy + t->y;
    t->m.t[2] = m->t[2] + s.vz + t->z;
}

/* Task: a generator goes with the character. */
void particleTaskRun(GenTask *t) {
    s32 v;
    MATRIX *m;

    if (t->how & GEN_FOLLOWS) {
        actorGetPoint(t->actor, t->point, &v, &m);
        particleTaskPlace(t, (SVECTOR *)v, m);
    }
    if (t->time != 0) {
        t->time -= gFrames;
        if (t->time <= 0) {
            actorTaskEnd(t);
        }
    }
}

/* End these tasks of a character. */
void particleTasksEnd(Actor *a) {
    ActorTask *t = NULL;

    while ((t = actorTaskNext(t, particleTaskRun)) != NULL) {
        ActorTask *prev = t->prev;

        if (t->actor == a) {
            actorTaskEnd(t);
            t = prev;
        }
    }
}

/* 0x13: start all generators with a name at a point of the character. If the command comes too late,
 * the point is where it was then. */
s32 scriptStartParticles(Actor *a) {
    s32 v;
    MATRIX *m;
    s16 n;
    SetEffectArgs *arg = (SetEffectArgs *)a->args;
    s32 name = arg->name[0] | (arg->name[1] << 16);
    s16 *bones;
    Resource *r;
    GenTask *t;

    bones = NULL;
    if (a->late >= 0) {
        actorGetPoint(a, arg->point.h, &v, &m);
    } else {
        SVECTOR *points = a->model->places->points;
        s16 time = a->time + a->late * a->scriptSpeed;
        s16 bone = points[arg->point.h].pad;

        if (time < 0) {
            time = a->length + time;
        }
        bones = boneListParents(a, bone, &n);
        boneListPose(a, n, bones, time);
        boneListMatrices(a, n, bones);
        boneListWorldMatrices(a, n, bones, -gFrames);
        m = &a->bones[bones[0]].world;
        v = (s32)&points[arg->point.h];
    }
    r = NULL;
    while ((r = resourceFindNext(r, RES_GENERATOR, name)) != NULL) {
        t = actorTaskStart(a, particleTaskRun);
        t->actor = a;
        t->how = arg->how;
        t->point = arg->point.b;
        t->time = genLength(r);
        t->x = arg->x;
        t->y = arg->y;
        t->z = arg->z;
        t->rx = arg->rx;
        t->ry = arg->ry;
        t->rz = arg->rz;
        particleTaskPlace(t, (SVECTOR *)v, m);
        genSetMatrix(r, &t->m);
        genStart(r);
    }
    if (bones != NULL) {
        memFree(bones);
    }
    return 11;
}

/* 0x14: nothing */
s32 scriptNop8(Actor *a) {
    return 8;
}

/* Calculate with variables: 0x15: ++, ... */
s32 scriptIncrement(Actor *a) {
    ++*scriptVar(a, a->args[1]);
    return 2;
}

/* 0x16 */
s32 scriptDecrement(Actor *a) {
    --*scriptVar(a, a->args[1]);
    return 2;
}

#define CALCULATE(op) \
    s16 *arg = a->args; \
    s16 *v = scriptVar(a, arg[1]); \
 \
    *v op *scriptVar(a, arg[2]); \
    return 3;

/* 0x17 */
s32 scriptAdd(Actor *a) {
    CALCULATE(+=)
}

/* 0x18 */
s32 scriptSubtract(Actor *a) {
    CALCULATE(-=)
}

/* 0x19 */
s32 scriptDivide(Actor *a) {
    CALCULATE(/=)
}

/* 0x1A */
s32 scriptMultiply(Actor *a) {
    CALCULATE(*=)
}

/* 0x1B */
s32 scriptModulo(Actor *a) {
    CALCULATE(%=)
}

/* 0x2D */
s32 scriptAnd(Actor *a) {
    CALCULATE(&=)
}

/* 0x2E */
s32 scriptOr(Actor *a) {
    CALCULATE(|=)
}

/* 0x1C: sine of an angle (a number, not a variable), ... */
s32 scriptSine(Actor *a) {
    s16 *arg = a->args;
    s16 *v = scriptVar(a, arg[2]);

    *v = rsin(arg[1] & 0xFFF);
    return 3;
}

/* 0x1D: ... cosine, ... */
s32 scriptCosine(Actor *a) {
    s16 *arg = a->args;
    s16 *v = scriptVar(a, arg[2]);

    *v = rcos(arg[1] & 0xFFF);
    return 3;
}

/* 0x1E: ... the angle of x, y */
s32 scriptAngle(Actor *a) {
    s16 *arg = a->args;
    s16 *v = scriptVar(a, arg[3]);

    *v = ratan2(arg[2], arg[1]);
    return 4;
}

/* 0x1F: a random number below ... */
s32 scriptRandom(Actor *a) {
    s16 *arg = a->args;
    s16 *v = scriptVar(a, arg[2]);

    *v = rand() % arg[1];
    return 3;
}

/* 0x20: distance of two places, each in two variables: x, z */
s32 scriptDistance(Actor *a) {
    VECTOR p, q, dir;
    s32 dist;
    s16 *arg = a->args;
    s16 *from = scriptVar(a, arg[1]);
    s16 *to = scriptVar(a, arg[2]);
    s16 *v = scriptVar(a, arg[3]);

    p.vx = from[0];
    p.vz = from[1];
    p.vy = 0;
    q.vx = to[0];
    q.vz = to[1];
    q.vy = 0;
    dirAndDistGround(&p, &q, &dir, &dist);
    *v = dist;
    return 4;
}

/* 0x21: nothing */
s32 scriptNop4(Actor *a) {
    return 4;
}

/* 0x22: nothing */
s32 scriptNop2(Actor *a) {
    return 2;
}

/* 0x23: print a variable */
s32 scriptPrint(Actor *a) {
    /* FAKE: s32 */
    dbgPrintf("%3x\n", ((s32 (*)(Actor *, s32))scriptGetVar)(a, a->args[1]));
    return 2;
}

/* Begin: no tasks, the light from above. */
void initActors(void) {
    s32 i;
    s8 *p;

    actorTaskInit();
    i = 3;
    p = gLightTasks + i;
    gAttackResources = NULL;
    gAttackScripts = 0;
    gAttackHand = 1;
    gAttackBefore = -1;
    gUnused32C4 = 0;
    gCameraStartedLast = 0;
    gGenStartedLast = 0;
    gBackColorKept.r = gBackColorKept.g = gBackColorKept.b = gBackColorKept.cd = 0;
    gShadowLight.vx = gShadowLight.vz = 0;
    gShadowLight.vy = -0xC00;
    gShadowDark = 0xFF;
    gMostVerts = 0x200;
    gKeepScripts = 0;
    gParentMatrix = NULL;
    gLightDirection.vx = 0;
    gLightDirection.vy = 0x1000;
    gLightDirection.vz = 0;
    for (; i >= 0; i--) {
        *p-- = 0;
    }
    if (gProgramKind == 1) {
        loadWhiteCluts(0, 0xF3);
    }
}

/* Each frame: the tasks, then the scripts of all characters. */
void updateActors(void) {
    DR_STP *p;
    s32 i;
    BattleChar *c;

    gEyePlace = gCameraPos;
    p = (DR_STP *)gPacket;
    if ((u8 *)(p + 1) < gPacketEnd) {
        gPacket = (u8 *)(p + 1);
        setlen(p, 2);
        p->code[0] = 0xE6000000;
        p->code[1] = 0;
        addPrim(gOt, p);
    }
    if (gProgramKind == 1) {
        updateBlinks();
    }
    actorTaskRunAll();
    i = 0;
    while ((c = lookupChar(i)) != NULL) {
        Actor *a = c->actor;

        if (a != NULL) {
            /* half between two key frames, and the game is slow: go on only to the next key frame */
            if (*(u8 *)&a->time == 0x80 && gFrames == 4) {
                actorSetMotionSpeed(a, a->scriptSpeed * 2);
            } else {
                actorSetMotionSpeed(a, gFrames * a->scriptSpeed);
            }
            scriptRun(a);
        }
        i++;
    }
    i = 0;
    while ((c = lookupChar(i)) != NULL) {
        Actor *a = c->actor;

        if (a != NULL) {
            trailsDraw(a);
        }
        i++;
    }
    if (gProgramKind == 1) {
        i = 0;
        while ((c = lookupChar(i)) != NULL) {
            s32 blinks = (c->flags >> 12) & 1;
            Actor *a = c->actor;

            if (blinks && a != NULL) {
                actorBlink(a);
            }
            i++;
        }
    }
}

/* Tasks: 128 places of 0x40 bytes, each in one of two lists: those that run and those that are free. */
typedef struct {
    ACTOR_TASK;
    u8 data[0x30];
} TaskPlace;
typedef struct {
    ActorTask *next, *prev;             /* the list itself when it is empty */
    void *func;                         /* 0 */
    s32 unusedC;
} TaskList;

extern TaskPlace gActorTaskPlaces[128];
extern TaskList gActorTasks;             /* those that run */
extern TaskList gActorTasksFree;             /* free */
extern s32 gActorTasksRun;                  /* how many ran in this frame */
extern s32 gUnusedLitFace;                  /* number of the face; nothing reads it */

/* Put a node into a list behind another, ... */
void listInsert(void *after, void *node) {
    ActorTask *a = after;
    ActorTask *t = node;
    ActorTask *next = a->next;

    t->next = next;
    a->next = t;
    t->prev = next->prev;
    next->prev = t;
}

/* ... take it out. */
void listRemove(void *node) {
    ActorTask *t = node;
    ActorTask *prev = t->prev;
    ActorTask *next = t->next;

    prev->next = next;
    next->prev = prev;
    t->prev = NULL;
    t->next = NULL;
    t->func = NULL;
}

/* No tasks. */
void actorTaskInit(void) {
    TaskPlace *t = gActorTaskPlaces;
    s32 i = 127;

    gActorTasks.next = (ActorTask *)&gActorTasks;
    gActorTasks.prev = (ActorTask *)&gActorTasks;
    gActorTasks.func = NULL;
    gActorTasksFree.next = (ActorTask *)&gActorTasksFree;
    gActorTasksFree.prev = (ActorTask *)&gActorTasksFree;
    gActorTasksFree.func = NULL;
    do {
        listInsert(gActorTasksFree.prev, t++);
    } while (--i != -1);
}

/* Start one. The actor is only for the caller, it is not used. For the developers it was Kz_porcCreate (proc?). */
void *actorTaskStart(Actor *a, void *func) {
    ActorTask *t = gActorTasksFree.next;

    if (t == (ActorTask *)&gActorTasksFree) {
        /* "There is no free memory." */
        errorPrint("Kz_porcCreate()\n  \x8B\xF3\x82\xA2\x82\xC4\x82\xE9\x83\x81\x83\x82\x83\x8A\x82\xAA\x82\xC8\x82\xA2\x82\xC5\x82\xB7\x81""B\n");
        return NULL;
    }
    listRemove(t);
    listInsert(gActorTasks.prev, t);
    t->func = func;
    return t;
}

/* End it. */
void actorTaskEnd(void *task) {
    listRemove(task);
    listInsert(gActorTasksFree.prev, task);
    ((ActorTask *)task)->func = NULL;
}

/* End all. */
void actorTaskEndAll(void) {
    ActorTask *t = gActorTasks.next;

    while (t != (ActorTask *)&gActorTasks) {
        ActorTask *next = t->next;

        if (t->func != NULL) {
            actorTaskEnd(t);
        }
        t = next;
    }
}

/* The first task with this function. */
void *actorTaskFind(void *func) {
    ActorTask *t = gActorTasks.next;

    while (t != (ActorTask *)&gActorTasks) {
        void *f = t->func;
        ActorTask *next = t->next;

        if (f == func) {
            return t;
        }
        t = next;
    }
    return NULL;
}

/* The next one behind prev, 0: the first. */
void *actorTaskNext(void *prev, void *func) {
    ActorTask *t;

    if (prev == NULL) {
        t = (ActorTask *)&gActorTasks;
    } else {
        t = prev;
    }
    t = t->next;
    while (t != (ActorTask *)&gActorTasks) {
        void *f = t->func;
        ActorTask *next = t->next;

        if (f == func) {
            return t;
        }
        t = next;
    }
    return NULL;
}

/* Run them all. */
void actorTaskRunAll(void) {
    ActorTask *t = gActorTasks.next;

    gActorTasksRun = 0;
    while (t != (ActorTask *)&gActorTasks) {
        void (*func)(ActorTask *);
        ActorTask *next;

        gActorTasksRun++;
        func = t->func;
        next = t->next;
        if (func != NULL) {
            func(t);
        }
        t = next;
    }
}

#define LIGHTING 0x160                  /* Actor.flags, 0x60 of a mesh: main.c draws it, see actorSkin */
#define MESH_HIDDEN 1
#define MESH_FARTHEST 0x10              /* its faces are sorted by the farthest corner, not by the average */
#define MESH_LIGHTING 0x60

void actorDrawMeshes(Actor *, u32 *ot);
void actorDrawMeshesMirrored(Actor *, u32 *ot);
void actorDrawMeshesFading(Actor *, u32 *ot);

/* Draw a character. */
void actorDrawNormal(Actor *a, u32 *ot) {
    VECTOR v;
    SVECTOR s;
    s32 i, n;
    u8 f;

    gVertsOut = gVertsDrawn = gVertBuffer;
    gDepthsOut = gDepthsDrawn = gDepthBuffer;
    if (!(a->flags & ACTOR_HIDDEN)) {
        if (a->flags & LIGHTING) {
            actorGetPointPos(a, 9, &v);
            s.vx = v.vx;
            s.vy = v.vy;
            s.vz = v.vz;
            lightsApply(&s, 0);
        }
        if (a->flags & LIGHTING) {
            actorSkin(a, gVertsOut, gDepthsOut);
        } else {
            n = actorFileCountMeshes(a->model);
            for (i = 0, f = 0; i < n; i++) {
                f |= a->colors[i].cd;
            }
            if (f & MESH_LIGHTING) {
                actorSkin(a, gVertsOut, gDepthsOut);
            } else {
                actorTransformVerts(a, &gVertsOut);
            }
        }
        actorGetBox(a, &a->min, &a->max);
        gte_SetRotMatrix(gActorCamera);
        gte_SetTransMatrix(gActorCamera);
        actorDrawMeshes(a, ot);
        if (a->flags & ACTOR_SHADOW) {
            shadowDraw(a, ot);
        }
    }
}

/* Color and texture page for a mesh. The way to blend is that of the page, or what the mesh has in bits 2 and 3. */
#define MESH_COLOR(a, c) \
    gModelColor.r = a->color.r * c.r / 128; \
    gModelColor.g = a->color.g * c.g / 128; \
    gModelColor.b = a->color.b * c.b / 128;
#define MESH_PAGE(a, c) \
    gModelColor.cd = (c.cd | a->flags) & ACTOR_TRANSLUCENT; \
    if (a->flags & ACTOR_TRANSLUCENT) { \
        gModelTPage = a->tpage; \
    } else { \
        gModelTPage = (a->tpage & 0xFF9F) | ((c.cd & 0xC) << 3); \
    }

void actorDrawMeshFT3(Actor *, void *data, s32 count, u32 *ot);    /* POLY_FT3, ... */
void actorDrawMeshFT3Far(Actor *, void *data, s32 count, u32 *ot);    /* ... MESH_FARTHEST */
void actorDrawMeshFT4(Actor *, void *data, s32 count, u32 *ot);    /* POLY_FT4, ... */
void actorDrawMeshFT4Far(Actor *, void *data, s32 count, u32 *ot);

/* Draw the meshes of an actor, all that are not hidden, with light if they have any. */
void actorDrawMeshes(Actor *a, u32 *ot) {
    CVECTOR c;
    s32 *p;
    s32 i, n, type, count;
    void *data;

    for (i = *a->model->meshes - 1; i >= 0; i--) {
        actorMeshPrims(a, i, &p);
        n = *p++;
        c = a->colors[i];
        MESH_COLOR(a, c)
        MESH_PAGE(a, c)
        if (!(c.cd & MESH_HIDDEN)) {
            do {
                type = *p++;
                data = (void *)*p++;
                count = type >> 16;
                type &= 0xFFFF;
                gModelColor.cd = (c.cd | a->flags) & ACTOR_TRANSLUCENT;
                switch (type) {
                case 0x24:
                    if ((a->flags & LIGHTING) || (c.cd & MESH_LIGHTING)) {
                        gModelColor.cd = c.cd;
                        actorDrawFT3(a, data, count, ot);
                    } else if (gPacket + count * sizeof(POLY_FT3) < gPacketEnd) {
                        if (c.cd & MESH_FARTHEST) {
                            actorDrawMeshFT3Far(a, data, count, ot);
                        } else {
                            actorDrawMeshFT3(a, data, count, ot);
                        }
                    }
                    break;
                case 0x2C:
                    if ((a->flags & LIGHTING) || (c.cd & MESH_LIGHTING)) {
                        gModelColor.cd = c.cd;
                        actorDrawFT4(a, data, count, ot);
                    } else if (gPacket + count * sizeof(POLY_FT4) < gPacketEnd) {
                        if (c.cd & MESH_FARTHEST) {
                            actorDrawMeshFT4Far(a, data, count, ot);
                        } else {
                            actorDrawMeshFT4(a, data, count, ot);
                        }
                    }
                    break;
                }
            } while (--n != 0);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", actorDrawMeshFT3);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", actorDrawMeshFT3Far);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", actorDrawMeshFT4);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", actorDrawMeshFT4Far);

/* The corners on the screen, the box, then all meshes. */
#define DRAW_ACTOR(a, ot, meshes) \
    if (!(a->flags & ACTOR_HIDDEN)) { \
        gVertsOut = gVertsDrawn = gVertBuffer; \
        actorTransformVerts(a, &gVertsOut); \
        actorGetBox(a, &a->min, &a->max); \
        gte_SetRotMatrix(gActorCamera); \
        gte_SetTransMatrix(gActorCamera); \
        meshes(a, ot); \
        if (a->flags & ACTOR_SHADOW) { \
            shadowDraw(a, ot); \
        } \
    }

/* Actor.draw for a mirrored character: that turns its faces round, so only those that show their back are drawn. */
void actorDrawMirrored(Actor *a, u32 *ot) {
    DRAW_ACTOR(a, ot, actorDrawMeshesMirrored)
}

void actorDrawMirroredFT3(Actor *, void *data, s32 count, u32 *ot);
void actorDrawMirroredFT3Far(Actor *, void *data, s32 count, u32 *ot);
void actorDrawMirroredFT4(Actor *, void *data, s32 count, u32 *ot);
void actorDrawMirroredFT4Far(Actor *, void *data, s32 count, u32 *ot);

/* The same for a mirrored one. */
void actorDrawMeshesMirrored(Actor *a, u32 *ot) {
    CVECTOR c;
    s32 pad;
    s32 *p;
    s32 i, n;

    for (i = *a->model->meshes - 1; i >= 0; i--) {
        actorMeshPrims(a, i, &p);
        n = *p++;
        c = a->colors[i];
        MESH_COLOR(a, c)
        MESH_PAGE(a, c)
        if (!(c.cd & MESH_HIDDEN)) {
            do {
                s32 type = *p++;
                void *data = (void *)*p++;
                s32 count = type >> 16;

                switch (type & 0xFFFF) {
                case 0x24:
                    if (gPacket + count * sizeof(POLY_FT3) < gPacketEnd) {
                        if (c.cd & MESH_FARTHEST) {
                            actorDrawMirroredFT3Far(a, data, count, ot);
                        } else {
                            actorDrawMirroredFT3(a, data, count, ot);
                        }
                    }
                    break;
                case 0x2C:
                    if (gPacket + count * sizeof(POLY_FT4) < gPacketEnd) {
                        if (c.cd & MESH_FARTHEST) {
                            actorDrawMirroredFT4Far(a, data, count, ot);
                        } else {
                            actorDrawMirroredFT4(a, data, count, ot);
                        }
                    }
                    break;
                }
            } while (--n != 0);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", actorDrawMirroredFT3);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", actorDrawMirroredFT3Far);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", actorDrawMirroredFT4);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", actorDrawMirroredFT4Far);

/* Actor.draw while a character fades: every face twice, with the colors of clut added to the background and those of whiteClut
 * subtracted from it. */
void actorDrawFading(Actor *a, u32 *ot) {
    DRAW_ACTOR(a, ot, actorDrawMeshesFading)
}

void actorDrawFadingFT3(Actor *, void *data, s32 count, u32 *ot);
void actorDrawFadingFT3Far(Actor *, void *data, s32 count, u32 *ot);
void actorDrawFadingFT4(Actor *, void *data, s32 count, u32 *ot);
void actorDrawFadingFT4Far(Actor *, void *data, s32 count, u32 *ot);

/* The same for a fading one: each polygon twice. */
void actorDrawMeshesFading(Actor *a, u32 *ot) {
    CVECTOR c;
    s32 *p;
    s32 i, n;

    for (i = *a->model->meshes - 1; i >= 0; i--) {
        actorMeshPrims(a, i, &p);
        n = *p++;
        c = a->colors[i];
        MESH_COLOR(a, c)
        gModelColor.cd = ACTOR_TRANSLUCENT;
        gModelTPage = a->tpage & 0xFF9F;
        if (!(c.cd & MESH_HIDDEN)) {
            do {
                s32 type = *p++;
                void *data = (void *)*p++;
                s32 count = type >> 16;

                switch (type & 0xFFFF) {
                case 0x24:
                    if (gPacket + count * (sizeof(POLY_FT3) * 2) < gPacketEnd) {
                        if (c.cd & MESH_FARTHEST) {
                            actorDrawFadingFT3Far(a, data, count, ot);
                        } else {
                            actorDrawFadingFT3(a, data, count, ot);
                        }
                    }
                    break;
                case 0x2C:
                    if (gPacket + count * (sizeof(POLY_FT4) * 2) < gPacketEnd) {
                        if (c.cd & MESH_FARTHEST) {
                            actorDrawFadingFT4Far(a, data, count, ot);
                        } else {
                            actorDrawFadingFT4(a, data, count, ot);
                        }
                    }
                    break;
                }
            } while (--n != 0);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", actorDrawFadingFT3);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", actorDrawFadingFT3Far);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", actorDrawFadingFT4);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", actorDrawFadingFT4Far);

void drawLitF3(Model *, PrimList *, u32 *ot);
void drawLitFT3(Model *, PrimList *, u32 *ot);
void drawLitGT3(Model *, PrimList *, u32 *ot);
void drawLitF4(Model *, PrimList *, u32 *ot);
void drawLitFT4(Model *, PrimList *, u32 *ot);
void drawLitGT4(Model *, PrimList *, u32 *ot);
/* Draw a model with lights that the GTE computes for each corner (its light and color matrices are set
 * before), for the weapons of ACTOR_COLOR_LIGHTS. */
void modelDrawLit(Model *m, u32 *ot) {
    PrimList *e;
    s32 n;
    u32 k;

    gUnusedLitFace = 0;
    if (m->flags & MODEL_HIDDEN) {
        return;
    }
    e = (PrimList *)m->prims;
    n = *(s32 *)e;
    e = (PrimList *)((s32 *)e + 1);
    while (--n != -1) {
        k = *(u32 *)e >> 16;
        switch (*(u32 *)e & 0x3C) {
        case 0x20:
            if (gPacket + k * sizeof(POLY_F3) < gPacketEnd) {
                drawLitF3(m, e, ot);
            }
            break;
        case 0x28:
            if (gPacket + k * sizeof(POLY_F4) < gPacketEnd) {
                drawLitF4(m, e, ot);
            }
            break;
        case 0x24:
            if (gPacket + k * sizeof(POLY_FT3) < gPacketEnd) {
                drawLitFT3(m, e, ot);
            }
            break;
        case 0x2C:
            if (gPacket + k * sizeof(POLY_FT4) < gPacketEnd) {
                drawLitFT4(m, e, ot);
            }
            break;
        case 0x34:
            if (gPacket + k * sizeof(POLY_GT3) < gPacketEnd) {
                drawLitGT3(m, e, ot);
            }
            break;
        case 0x3C:
            if (gPacket + k * sizeof(POLY_GT4) < gPacketEnd) {
                drawLitGT4(m, e, ot);
            }
            break;
        }
        e++;
    }
}

/* Each function draws all faces of one type. The GTE wants the normals the other way round. */
#define NEGATE(n, normal) \
    n.vx = -(normal).vx; \
    n.vy = -(normal).vy; \
    n.vz = -(normal).vz;
#define NEW_PACKET(p, type) \
    p = (type *)gPacket; \
    gPacket = (u8 *)(p + 1);
#define ADD_PACKET(ot, p, length) \
    gte_stotz(&otz); \
    otz >>= gDepthShift; \
    gte_AddPrim(&ot[otz], p, length);
#define LIGHT_CORNER(n, color, out) \
    gte_ldv0(&n); \
    gte_ldrgb(&color); \
    gte_nccs(); \
    gte_strgb(&out);

/* A triangle: its corners, not when it shows its back. */
#define TRIANGLE(corner01, corner2) \
    i1 = *(u32 *)&corner01 >> 16; \
    i0 = *(u32 *)&corner01 & 0xFFFF; \
    i2 = corner2; \
    gte_ldv3(&verts[i0], &verts[i1], &verts[i2]); \
    gte_rtpt(); \
    gte_stflg(&flag); \
    gte_nclip(); \
    gte_stopz(&opz); \
    if (opz <= 0) continue; \
    if (flag < 0) continue; \
    NEGATE(n0, normals[i0]) \
    NEGATE(n1, normals[i1]) \
    NEGATE(n2, normals[i2])

/* A quadrangle: not when both halves show their back. */
#define QUADRANGLE() \
    i1 = *(u32 *)&f->i[0] >> 16; \
    i1 = *(u32 *)&f->i[0] >> 16; /* FAKE: twice, only decides the registers */ \
    i0 = *(u32 *)&f->i[0] & 0xFFFF; \
    i3 = *(u32 *)&f->i[2] >> 16; \
    i2 = *(u32 *)&f->i[2] & 0xFFFF; \
    gte_ldv3(&verts[i0], &verts[i1], &verts[i2]); \
    gte_rtpt(); \
    gte_stflg(&flag); \
    gte_nclip(); \
    gte_stopz(&opz); \
    if (flag & 0x80000000) continue; \
    gte_stsxy0(&xy0); \
    gte_ldv0(&verts[i3]); \
    gte_rtps(); \
    gte_stflg(&flag); \
    if (flag & 0x80000000) continue; \
    gte_nclip(); \
    gte_stopz(&opz2); \
    if (opz <= 0 && opz2 >= 0) continue; \
    NEGATE(n0, normals[i0]) \
    NEGATE(n1, normals[i1]) \
    NEGATE(n2, normals[i2]) \
    NEGATE(n3, normals[i3])

/* Draw plain triangles with light on each corner. */
void drawLitF3(Model *m, PrimList *list, u32 *ot) {
    SVECTOR n0, n1, n2;
    s32 flag, opz, otz;
    s32 n = list->count;
    ModelF3 *f = list->data;
    SVECTOR *verts = m->verts;
    SVECTOR *normals = m->normals;
    s32 i0, i1, i2;
    POLY_G3 *p;

    for (n = n - 1; n != -1; f++, gUnusedLitFace++, n--) {
        TRIANGLE(f->i[0], f->i[2])
        NEW_PACKET(p, POLY_G3)
        gte_ldv3(&n0, &n1, &n2);
        gte_ldrgb(&f->c);
        gte_ncct();
        gte_strgb3(&p->r0, &p->r1, &p->r2);
        p->code = f->c.cd | 0x30;
        gte_stsxy3(&p->x0, &p->x1, &p->x2);
        gte_avsz3();
        ADD_PACKET(ot, p, 0x600)
    }
}

/* Draw textured triangles with light on each corner. */
void drawLitFT3(Model *m, PrimList *list, u32 *ot) {
    SVECTOR n0, n1, n2;
    s32 flag, opz, otz;
    s32 n = list->count;
    ModelFT3 *f = list->data;
    SVECTOR *verts = m->verts;
    SVECTOR *normals = m->normals;
    s32 i0, i1, i2;
    POLY_GT3 *p;

    for (n = n - 1; n != -1; f++, gUnusedLitFace++, n--) {
        TRIANGLE(f->i0, f->i2)
        NEW_PACKET(p, POLY_GT3)
        gte_ldv3(&n0, &n1, &n2);
        gte_ldrgb(&f->c);
        gte_ncct();
        gte_strgb3(&p->r0, &p->r1, &p->r2);
        gte_stsxy3(&p->x0, &p->x1, &p->x2);
        gte_avsz3();
        p->code = f->c.cd | 0x34;
        *(u32 *)&p->u0 = *(u32 *)f->uv0;
        *(u32 *)&p->u1 = *(u32 *)f->uv1;
        *(u16 *)&p->u2 = *(u16 *)f->uv2;
        ADD_PACKET(ot, p, 0x900)
    }
}

/* Draw shaded textured triangles with light on each corner. */
void drawLitGT3(Model *m, PrimList *list, u32 *ot) {
    SVECTOR n0, n1, n2;
    s32 flag, opz, otz;
    s32 n = list->count;
    ModelGT3 *f = list->data;
    SVECTOR *verts = m->verts;
    SVECTOR *normals = m->normals;
    s32 i0, i1, i2;
    POLY_GT3 *p;

    for (n = n - 1; n != -1; f++, gUnusedLitFace++, n--) {
        TRIANGLE(f->i0, f->i2)
        NEW_PACKET(p, POLY_GT3)
        LIGHT_CORNER(n0, f->c[0], p->r0)
        LIGHT_CORNER(n1, f->c[1], p->r1)
        LIGHT_CORNER(n2, f->c[2], p->r2)
        gte_stsxy3(&p->x0, &p->x1, &p->x2);
        gte_avsz3();
        *(u32 *)&p->u0 = *(u32 *)f->uv0;
        *(u32 *)&p->u1 = *(u32 *)f->uv1;
        *(u16 *)&p->u2 = *(u16 *)f->uv2;
        ADD_PACKET(ot, p, 0x900)
    }
}

/* Draw plain quads with light on each corner. */
void drawLitF4(Model *m, PrimList *list, u32 *ot) {
    SVECTOR n0, n1, n2, n3;
    u32 flag;
    s32 opz, xy0, opz2, otz;
    s32 n = list->count;
    ModelF4 *f = list->data;
    SVECTOR *verts = m->verts;
    SVECTOR *normals = m->normals;
    s32 i0, i1, i2, i3;
    POLY_G4 *p;

    for (n = n - 1; n != -1; f++, gUnusedLitFace++, n--) {
        QUADRANGLE()
        NEW_PACKET(p, POLY_G4)
        gte_ldv3(&n1, &n2, &n3);
        gte_ldrgb(&f->c);
        gte_ncct();
        gte_strgb3(&p->r1, &p->r2, &p->r3);
        LIGHT_CORNER(n0, f->c, p->r0)
        p->code = f->c.cd | 0x38;
        gte_stsxy3(&p->x1, &p->x2, &p->x3);
        *(s32 *)&p->x0 = xy0;
        gte_avsz4();
        ADD_PACKET(ot, p, 0x800)
    }
}

/* Draw textured quads with light on each corner. */
void drawLitFT4(Model *m, PrimList *list, u32 *ot) {
    SVECTOR n0, n1, n2, n3;
    u32 flag;
    s32 opz, xy0, opz2, otz;
    s32 n = list->count;
    ModelFT4 *f = list->data;
    SVECTOR *verts = m->verts;
    SVECTOR *normals = m->normals;
    s32 i0, i1, i2, i3;
    POLY_GT4 *p;

    for (n = n - 1; n != -1; f++, gUnusedLitFace++, n--) {
        QUADRANGLE()
        NEW_PACKET(p, POLY_GT4)
        gte_ldv3(&n1, &n2, &n3);
        gte_ldrgb(&f->c);
        gte_ncct();
        gte_strgb3(&p->r1, &p->r2, &p->r3);
        LIGHT_CORNER(n0, f->c, p->r0)
        gte_stsxy3(&p->x1, &p->x2, &p->x3);
        gte_avsz4();
        p->code = f->c.cd | 0x3C;
        *(s32 *)&p->x0 = xy0;
        *(u32 *)&p->u0 = *(u32 *)f->uv0;
        *(u32 *)&p->u1 = *(u32 *)f->uv1;
        *(u16 *)&p->u2 = *(u16 *)f->uv2;
        *(u16 *)&p->u3 = *(u16 *)f->uv3;
        ADD_PACKET(ot, p, 0xC00)
    }
}

/* Draw shaded textured quads with light on each corner. */
void drawLitGT4(Model *m, PrimList *list, u32 *ot) {
    SVECTOR n0, n1, n2, n3;
    u32 flag;
    s32 opz, xy0, opz2, otz;
    s32 n = list->count;
    ModelGT4 *f = list->data;
    SVECTOR *verts = m->verts;
    SVECTOR *normals = m->normals;
    s32 i0, i1, i2, i3;
    POLY_GT4 *p;

    for (n = n - 1; n != -1; f++, gUnusedLitFace++, n--) {
        QUADRANGLE()
        NEW_PACKET(p, POLY_GT4)
        LIGHT_CORNER(n0, f->c[0], p->r0)
        LIGHT_CORNER(n1, f->c[1], p->r1)
        LIGHT_CORNER(n2, f->c[2], p->r2)
        LIGHT_CORNER(n3, f->c[3], p->r3)
        gte_stsxy3(&p->x1, &p->x2, &p->x3);
        gte_avsz4();
        *(s32 *)&p->x0 = xy0;
        *(u32 *)&p->u0 = *(u32 *)f->uv0;
        *(u32 *)&p->u1 = *(u32 *)f->uv1;
        *(u16 *)&p->u2 = *(u16 *)f->uv2;
        *(u16 *)&p->u3 = *(u16 *)f->uv3;
        ADD_PACKET(ot, p, 0xC00)
    }
}
