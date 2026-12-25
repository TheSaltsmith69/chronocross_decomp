#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C8ADC, see
 * docs/effect_commands.md). */
enum {
    EFC_POSITION = 0x180,       /* s xpos, s zpos */
    EFC_WAVE_ON = 0x181,        /* s X, s Y, s Z, s TIME */
    EFC_WAVE_OFF = 0x182,
    EFC_MOTION_READ = 0x183,
    EFC_SARAMAN_HIDE = 0x184,
};

typedef struct {
    u8 pad0[0x4];
    SVECTOR *verts;
    u8 pad8[0xC];
    u16 count;
} Mesh_cent;
typedef struct {
    u16 type, arg;
    s32 data;
} Cmd;
typedef struct {
    s32 f0;
    u8 uv0[2];
    u16 clut;
    u8 uv1[2];
    u16 tpage;
    u8 uv2[2];
    u16 i2, i0, i1;
} Tri;
typedef struct {
    u16 f0, clut, f4, tpage;
    u8 pad8[0x14];
} Cell;
typedef struct {
    u8 pad0[0x6];
    u16 a;
    u8 pad8[0x2];
    u16 b;
    u8 padC[0x4];
    u16 idx[4];
} Quad;
typedef struct {
    u16 h0, h2;
    s32 w4;
} Pk;
typedef struct {
    CVECTOR c;
    u32 uv0, uv1;
    u16 uv2, v0, v1, v2;
} Fc;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    s32 x0;
    u32 uv0;
    s32 x1;
    u32 uv1;
    s32 x2;
    u16 uv2, p2;
} Pk2;
typedef struct {
    CVECTOR c;
    u32 uv0, uv1, uv2;
    u16 v0, v1, v2, v3;
} Fc2;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    s32 x0;
    u32 uv0;
    s32 x1;
    u32 uv1;
    s32 x2;
    u32 uv2;
    s32 x3;
    u16 uv3, p3;
} Pk3;
typedef struct {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    u32 uv0, uv1;
    u16 uv2, v0, v1, v2;
} Fc3;
typedef struct {
    u8 u, v;
    u16 c;
} Uv;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    s32 x0;
    Uv uv0;
    CVECTOR c1;
    s32 x1;
    Uv uv1;
    CVECTOR c2;
    s32 x2;
    Uv uv2;
} Pk4;
typedef struct {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR c3;
    u32 uv0, uv1, uv2;
    u16 v0, v1, v2, v3;
} Fc4;
typedef struct {
    u8 u, v;
    u16 c;
} Uv2;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    s32 x0;
    Uv2 uv0;
    CVECTOR c1;
    s32 x1;
    Uv2 uv1;
    CVECTOR c2;
    s32 x2;
    Uv2 uv2;
    CVECTOR c3;
    s32 x3;
    u16 uv3, p3;
} Pk5;

void ApplyMatrix(MATRIX *, SVECTOR *, VECTOR *);
extern u8 D_8006B30C;
extern s32 D_800A1204;
extern s32 D_800A1258;
extern MATRIX D_801C8A48;
extern VECTOR D_801C8ACC;
extern u8 D_801C8ADC[];
extern s32 D_801C8B6C;
extern s32 D_801C8B70;
extern s32 D_801C8B78;
extern s32 D_801C8B80;
extern s32 D_801C8B84;
extern s32 D_801C8B88;
extern s32 D_801C8B8C;
extern s32 D_801C8B90;
extern s32 D_801C8B94[];
extern s32 D_801C8BA8;
extern s32 D_801C8BAC;
extern s32 D_801C8BB0;
extern u16 D_801C8BB8;
extern s32 D_801C8BBC;
extern s32 D_801C8BC0;
extern s32 D_801C8BC4;
extern s16 D_801C8BC8[];
extern s32 D_801C8BD0;
extern s32 D_801C8BD4;
extern s32 D_801C8BD8;
extern s32 D_801C8BDC;
extern Actor *D_801C8BE8;
extern BattleChar *D_801C8BF0;
extern Ground *D_801C8BF4;
extern Resource *D_801C8BF8;
extern Model *D_801C8BFC;
extern Model *D_801C8C18[];
extern VECTOR D_801C8C68[];
extern SVECTOR D_801C8DA8[];
extern s32 D_801C8E48[];
extern VECTOR D_801C8E98[];
extern u8 *D_801C8FD8[];
extern u8 *D_801C8FE8;
void DpqColor(CVECTOR *, s32, CVECTOR *);
void soundPause(s32);
void soundResume(s32);
void actorSetMoreMotions(Actor *, u8 *);
void actorClearMoreMotions(Actor *);
s32 waitScriptMotion(Actor *, s32);
void fighterDraw(Actor *, u8 *);
void programStart(void);

void meshCenter(Mesh_cent *mesh, VECTOR *out);
void modelRotateAbout(VECTOR *pos, SVECTOR *rot, VECTOR *ofs);
void groundPaintModel(Model *obj, Ground *ctx, s32 arg2, s32 arg3, s32 arg4);
void groundPaintVertex(s32 a0, s32 a1, SVECTOR *a2, Cell *a3, u8 *a4, u8 *a5);
void groundPaintFT3(SVECTOR *verts, u16 count, Tri *tri, Cell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, Quad *q, u8 *grid);
void groundPaintGT3(SVECTOR *verts, s32 count, u8 *tri, u8 *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, u8 *quad, u8 *grid);
void commandPosition(EffectMsg *e);
void commandWaveOn(EffectMsg *arg0);
void commandWaveOff();
void commandSaramanHide();
void commandMotionRead();
void particlePinToActor(Particle *o);
void programFrame();
void programEnd(void);
void meshDraw(Model *a, s32 b);
void meshDrawFT3(SVECTOR *v, u16 n, Fc *f, s32 *ot);
void meshDrawFT4(SVECTOR *v, u16 n, Fc2 *f, s32 *ot);
void meshDrawGT3(SVECTOR *v, u16 n, Fc3 *f, s32 *ot);
void meshDrawGT4(SVECTOR *v, u16 n, Fc4 *f, s32 *ot);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *a) {
    s32 ret;

    switch (mode) {
    case EFC_POSITION:
        commandPosition(a);
        break;
    case EFC_WAVE_ON:
        commandWaveOn(a);
        break;
    case EFC_WAVE_OFF:
        commandWaveOff(a);
        break;
    case EFC_MOTION_READ:
        commandMotionRead(a);
        break;
    case EFC_SARAMAN_HIDE:
        commandSaramanHide(a);
        break;
    case 0:
        programStart();
        break;
    case 1:
        programFrame(a);
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, a);
        break;
    default:
        ret = effectCommand(mode, a);
        break;
    }
    return ret;
}

/* Centre of a mesh's vertices: the average of their x, y and z. */
void meshCenter(Mesh_cent *mesh, VECTOR *out) {
    s32 sum[4];
    SVECTOR *v;
    s32 i;

    memset(sum, 0, sizeof(sum));
    v = mesh->verts;
    for (i = 0; i < mesh->count; i++, v++) {
        sum[0] += v->vx;
        sum[1] += v->vy;
        sum[2] += v->vz;
    }
    sum[0] /= mesh->count;
    sum[1] /= mesh->count;
    sum[2] /= mesh->count;
    out->vx = sum[0];
    out->vy = sum[1];
    out->vz = sum[2];
}

/* Builds the model matrix: move to the origin, rotate by `rot`, move back out by pos + ofs, then
   apply the camera matrix and load the result into the GTE. */
void modelRotateAbout(VECTOR *pos, SVECTOR *rot, VECTOR *ofs) {
    VECTOR v;
    MATRIX m0 = D_801C8A48;
    MATRIX m1 = D_801C8A48;
    MATRIX m2 = D_801C8A48;
    MATRIX out;

    v.vx = -pos->vx;
    v.vy = -pos->vy;
    v.vz = -pos->vz;
    TransMatrix(&m0, &v);
    RotMatrix(rot, &m1);
    v.vx = pos->vx + ofs->vx;
    v.vy = pos->vy + ofs->vy;
    v.vz = pos->vz + ofs->vz;
    TransMatrix(&m2, &v);
    CompMatrix(&m1, &m0, &out);
    CompMatrix(&m2, &out, &out);
    CompMatrix(D_8007ED6C, &out, &out);
    SetRotMatrix(&out);
    SetTransMatrix(&out);
}

/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C are
 * drawn by their handlers with the object's work area and ctx->+8. */
void groundPaintModel(Model *obj, Ground *ctx, s32 arg2, s32 arg3, s32 arg4) {
    Cmd *c;
    SVECTOR *work;
    s32 n;
    u8 unused[8];

    c = (Cmd *)obj->prims;
    D_801C8BBC = arg3;
    D_801C8BC4 = arg2;
    D_801C8BB8 = obj->h26;
    D_801C8BC0 = arg4;
    work = obj->verts;
    n = *(s32 *)c;
    c = (Cmd *)((s32 *)c + 1);
    for (; n != 0; c++, n--) {
        switch (c->type) {
        case 0x24:
            groundPaintFT3(work, c->arg, (Tri *)c->data, (Cell *)ctx->cells);
            break;
        case 0x2C:
            groundPaintFT4(work, c->arg, (Quad *)c->data, (u8 *)ctx->cells);
            break;
        case 0x34:
            groundPaintGT3(work, c->arg, (u8 *)c->data, (u8 *)ctx->cells);
            break;
        case 0x3C:
            groundPaintGT4(work, c->arg, (u8 *)c->data, (u8 *)ctx->cells);
            break;
        }
    }
}

/* Texture coordinates and colour of a vertex from the ground cell it lies in. */
void groundPaintVertex(s32 a0, s32 a1, SVECTOR *a2, Cell *a3, u8 *a4, u8 *a5) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z, uv;
    u8 u, v;
    u16 v2;
    s32 mode = D_801C8BC4;

    a0 <<= 10;
    a1 <<= 10;
    x = a2->vx - a0;
    z = a1 - a2->vz;
    if (x == 0) {
        dx = 0;
    } else {
        dx = (x << 12) >> 10;
    }
    if (z == 0) {
        dy = 0;
    } else {
        dy = (z << 12) >> 10;
    }
    u0 = (((((u8 *)a3)[0+8] - ((u8 *)a3)[0]) * dy) >> 12) + ((u8 *)a3)[0];
    v0 = (((((u8 *)a3)[1+8] - ((u8 *)a3)[1]) * dy) >> 12) + ((u8 *)a3)[1];
    u1 = (((((u8 *)a3)[4+6] - ((u8 *)a3)[4]) * dy) >> 12) + ((u8 *)a3)[4];
    v1 = (((((u8 *)a3)[5+6] - ((u8 *)a3)[5]) * dy) >> 12) + ((u8 *)a3)[5];
    r0 = (((((u8 *)a3)[12+8] - ((u8 *)a3)[12]) * dy) >> 12) + ((u8 *)a3)[12];
    g0 = (((((u8 *)a3)[13+8] - ((u8 *)a3)[13]) * dy) >> 12) + ((u8 *)a3)[13];
    b0 = (((((u8 *)a3)[14+8] - ((u8 *)a3)[14]) * dy) >> 12) + ((u8 *)a3)[14];
    r1 = (((((u8 *)a3)[16+8] - ((u8 *)a3)[16]) * dy) >> 12) + ((u8 *)a3)[16];
    g1 = (((((u8 *)a3)[17+8] - ((u8 *)a3)[17]) * dy) >> 12) + ((u8 *)a3)[17];
    b1 = (((((u8 *)a3)[18+8] - ((u8 *)a3)[18]) * dy) >> 12) + ((u8 *)a3)[18];
    switch (mode) {
    case 1:
        a5[0] = (((r1 - r0) * dx) >> 12) + r0;
        a5[1] = (((g1 - g0) * dx) >> 12) + g0;
        a5[2] = (((b1 - b0) * dx) >> 12) + b0;
        break;
    case 2:
        if (a5[0] == 0x80 && a5[1] == 0x80 && a5[2] == 0x80) {
            a5[0] = (((r1 - r0) * dx) >> 12) + r0;
            a5[1] = (((g1 - g0) * dx) >> 12) + g0;
            a5[2] = (((b1 - b0) * dx) >> 12) + b0;
        }
        break;
    }
    u = (((u1 - u0) * dx) >> 12) + u0;
    v = (((v1 - v0) * dx) >> 12) + v0;
    v2 = v;
    v2 <<= 8;
    v2 |= u;
    *(u16 *)a4 = v2;
}

/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void groundPaintFT3(SVECTOR *verts, u16 count, Tri *tri, Cell *grid) {
    SVECTOR v[3];
    u8 unused[0x30];
    s32 ox = D_801C8BBC;
    s32 oz = D_801C8BC0;
    s32 cx, cz;
    Cell *cell;
    s32 n;

    for (n = count; n != 0; n--) {
        v[0] = verts[tri->i0];
        v[1] = verts[tri->i1];
        v[2] = verts[tri->i2];
        v[0].vx += 0x1400;
        v[0].vz -= 0x1400;
        v[1].vx += 0x1400;
        v[1].vz -= 0x1400;
        v[2].vx += 0x1400;
        v[2].vz -= 0x1400;
        v[0].vx += ox;
        v[0].vz += oz;
        v[1].vx += ox;
        v[1].vz += oz;
        v[2].vx += ox;
        v[2].vz += oz;
        cx = (v[0].vx + v[1].vx + v[2].vx) / 3072;
        cz = (v[0].vz + v[1].vz + v[2].vz) / 3072;
        cell = &grid[cx + -cz * 10];
        groundPaintVertex(cx, cz, &v[0], cell, tri->uv0, (u8 *)tri);
        groundPaintVertex(cx, cz, &v[1], cell, tri->uv1, (u8 *)tri);
        groundPaintVertex(cx, cz, &v[2], cell, tri->uv2, (u8 *)tri);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

/* Draw `count` quads: fetch the four vertices, shift them by the global offsets, find the grid
 * cell of their centre and draw each corner against that cell. */
void groundPaintFT4(SVECTOR *verts, u16 count, Quad *q, u8 *grid) {
    SVECTOR v[4];
    u8 unused[48];
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    Cell *cell;
    s32 n;

    ox = D_801C8BBC;
    oz = D_801C8BC0;
    for (n = count; n != 0; n--, q++) {
        v[0] = verts[q->idx[0]];
        v[1] = verts[q->idx[1]];
        v[2] = verts[q->idx[2]];
        v[3] = verts[q->idx[3]];
        v[0].vx += 0x1400;
        v[0].vz -= 0x1400;
        v[1].vx += 0x1400;
        v[1].vz -= 0x1400;
        v[2].vx += 0x1400;
        v[2].vz -= 0x1400;
        v[3].vx += 0x1400;
        v[3].vz -= 0x1400;
        v[0].vx += ox;
        v[0].vz += oz;
        v[1].vx += ox;
        v[1].vz += oz;
        v[2].vx += ox;
        v[2].vz += oz;
        v[3].vx += ox;
        v[3].vz += oz;
        cx = (v[0].vx + v[1].vx + v[2].vx + v[3].vx) / 4096;
        cz = (v[0].vz + v[1].vz + v[2].vz + v[3].vz) / 4096;
        cell = (Cell *)(grid + (cx + -cz * 10) * 28);
        groundPaintVertex(cx, cz, &v[0], cell, (u8 *)q + 4, (u8 *)q);
        groundPaintVertex(cx, cz, &v[1], cell, (u8 *)q + 8, (u8 *)q);
        groundPaintVertex(cx, cz, &v[2], cell, (u8 *)q + 0xC, (u8 *)q);
        groundPaintVertex(cx, cz, &v[3], cell, (u8 *)q + 0xE, (u8 *)q);
        q->a = cell->clut;
        q->b = cell->tpage;
    }
}

/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let groundPaintVertex fit each vertex to that cell. */
void groundPaintGT3(SVECTOR *verts, s32 count, u8 *tri, u8 *grid) {
    s32 ox = D_801C8BBC;
    s32 oz = D_801C8BC0;
    SVECTOR v[3];
    u8 unused[48];
    s32 cx, cz;
    Cell *cell;

    count &= 0xFFFF;
    if (count != 0) {
        do {
            v[0] = verts[*(u16 *)(tri + 0x18)];
            v[1] = verts[*(u16 *)(tri + 0x1A)];
            v[2] = verts[*(u16 *)(tri + 0x16)];
            v[0].vx += 0x1400;
            v[0].vz -= 0x1400;
            v[1].vx += 0x1400;
            v[1].vz -= 0x1400;
            v[2].vx += 0x1400;
            v[2].vz -= 0x1400;
            v[0].vx += ox;
            v[0].vz += oz;
            v[1].vx += ox;
            v[1].vz += oz;
            v[2].vx += ox;
            v[2].vz += oz;
            cx = (v[0].vx + v[1].vx + v[2].vx) / 3072;
            cz = (v[0].vz + v[1].vz + v[2].vz) / 3072;
            cell = (Cell *)(grid + (cx + -cz * 10) * 0x1C);
            groundPaintVertex(cx, cz, &v[0], cell, (u8 *)(s32 *)(tri + 0xC), (u8 *)(s32 *)tri);
            groundPaintVertex(cx, cz, &v[1], cell, (u8 *)(s32 *)(tri + 0x10), (u8 *)(s32 *)(tri + 4));
            groundPaintVertex(cx, cz, &v[2], cell, (u8 *)(s32 *)(tri + 0x14), (u8 *)(s32 *)(tri + 8));
            count--;
            *(u16 *)(tri + 0xE) = cell->clut;
            *(u16 *)(tri + 0x12) = cell->tpage;
            tri += 0x1C;
        } while (count != 0);
    }
}

/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void groundPaintGT4(SVECTOR *verts, u16 count, u8 *quad, u8 *grid) {
    SVECTOR v0, v1, v2, v3;
    u8 unused[48];
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    Cell *cell;

    ox = D_801C8BBC;
    oz = D_801C8BC0;
    n = count;
    while (n != 0) {
        v0 = verts[*(u16 *)(quad + 0x1C)];
        v1 = verts[*(u16 *)(quad + 0x1E)];
        v2 = verts[*(u16 *)(quad + 0x20)];
        v3 = verts[*(u16 *)(quad + 0x22)];
        v0.vx += 0x1400;
        v0.vz -= 0x1400;
        v1.vx += 0x1400;
        v1.vz -= 0x1400;
        v2.vx += 0x1400;
        v2.vz -= 0x1400;
        v3.vx += 0x1400;
        v3.vz -= 0x1400;
        v0.vx += ox;
        v0.vz += oz;
        v1.vx += ox;
        v1.vz += oz;
        v2.vx += ox;
        v2.vz += oz;
        v3.vx += ox;
        v3.vz += oz;
        cx = (v0.vx + v1.vx + v2.vx + v3.vx) / 4096;
        cz = (v0.vz + v1.vz + v2.vz + v3.vz) / 4096;
        cell = (Cell *)(grid + (cx + -cz * 10) * 0x1C);
        groundPaintVertex(cx, cz, &v0, cell, quad + 0x10, quad);
        groundPaintVertex(cx, cz, &v1, cell, quad + 0x14, quad + 4);
        groundPaintVertex(cx, cz, &v2, cell, quad + 0x18, quad + 8);
        groundPaintVertex(cx, cz, &v3, cell, quad + 0x1A, quad + 0xC);
        n--;
        *(u16 *)(quad + 0x12) = cell->clut;
        *(u16 *)(quad + 0x16) = cell->tpage;
        quad += 0x24;
    }
}

void programStart(void) {
    s32 pad[6];
    Resource *p;
    s32 i, c, d, h;

    D_801C8B78 = 0;
    partyTakeAway(1);
    p = 0;
    while ((p = resourceFindNext(p, 0x13, 0)) != 0) {
        D_801C8BF4 = resourceData(p);
        D_801C8BF4->flags = 0;
    }
    while ((p = resourceFindNext(p, 0x14, 0x61726173)) != 0) {
        D_801C8BE8 = resourceData(p);
        D_801C8BE8->pos.vx = 0;
        D_801C8BE8->pos.vy = 0;
        D_801C8BE8->pos.vz = 0;
        D_801C8BE8->rot.vx = 0;
        D_801C8BE8->rot.vy = 0;
        D_801C8BE8->rot.vz = 0;
        actorStartMotion(D_801C8BE8, 0, 0);
        actorSetTexture(D_801C8BE8, 1, 0, 0x1C0, 0x100);
        actorSetClut(D_801C8BE8, 0x100, 0xEE);
        actorMoveUvDown(D_801C8BE8);
        D_801C8B8C = 0;
        D_801C8BE8->loop = 0;
    }
    while ((D_801C8BF8 = resourceFindNext(D_801C8BF8, 0xE, 0x65736162)) != 0) {
        D_801C8BFC = resourceData(D_801C8BF8);
        D_801C8BFC->flags = 0;
    }
    for (i = 0; i < 0x12; i++) {
        c = i / 10;
        h = (c + 0x30) << 8;
        d = ((i - c * 10 + 0x30) << 16) + 0x6D;
        while ((D_801C8BF8 = resourceFindNext(D_801C8BF8, 0xE, h + d)) != 0) {
            D_801C8C18[i] = resourceData(D_801C8BF8);
        }
    }
    for (i = 0; i < 4; i++) {
        while ((D_801C8BF8 = resourceFindNext(D_801C8BF8, 0xE, ((i + 0x30) << 24) + 0x686168)) != 0) {
            groundPaintModel(resourceData(D_801C8BF8), D_801C8BF4, 1, D_801C8B6C, D_801C8B70);
        }
    }
    for (i = 3; i >= 0; i--) D_801C8FD8[i] = 0;
    i = 0;
    while ((D_801C8BF0 = lookupChar(i)) != 0) {
        actorClearFlags(D_801C8BF0->actor, ACTOR_BLINKS);
        i++;
    }
    fileSetDirectory(0xB);
    D_801C8FE8 = memAlloc(fileSize(0x2C), 0, 6);
    fileLoad(0x2C, D_801C8FE8, 0);
    D_801C8BB0 = 0;
    actorSetFlags(D_801C8BE8, ACTOR_HIDDEN);
    D_801C8BA8 = 0;
    D_801C8BAC = 0;
    timelineStartByName(0x74696E69);
    toolsAddCommands(D_801C8ADC);
    semaphoreUp();
}

void commandPosition(EffectMsg *e) {
    VECTOR v;
    s32 i = 0;
    s32 x, z;

    x = e->h[4] * 1024;
    D_801C8BC8[0] = x - 0x800;
    z = e->h[5] * 1024;
    D_801C8BC8[2] = x + 0x800;
    D_801C8BC8[1] = z + 0x800;
    D_801C8BC8[3] = z - 0x800;
    D_801C8B6C = e->h[4] * 1024;
    D_801C8B70 = e->h[5] * 1024;
    v.vy = 0;
    v.vx = D_801C8B6C;
    v.vz = D_801C8B70;
    do {
        meshCenter((Mesh_cent *)D_801C8C18[i], &D_801C8C68[i]);
        D_801C8C18[i]->h26 = 0;
        D_801C8DA8[i].vx = 0;
        D_801C8DA8[i].vy = 0;
        D_801C8DA8[i].vz = 0;
        D_801C8E48[i] = SquareRoot0(D_801C8C68[i].vx * D_801C8C68[i].vx + D_801C8C68[i].vy * D_801C8C68[i].vy + D_801C8C68[i].vz * D_801C8C68[i].vz) >> 4;
        D_801C8E98[i].vx = -(D_801C8C68[i].vx >> 2);
        D_801C8E98[i].vy = rand() % 20 + 10;
        D_801C8E98[i].vz = -(D_801C8C68[i].vz >> 2);
        i++;
    } while (i < 18);
    groundPaintModel(D_801C8BFC, D_801C8BF4, 1, D_801C8B6C, D_801C8B70);
    for (i = 0; i < 18; i++) {
        groundPaintModel(D_801C8C18[i], D_801C8BF4, 1, D_801C8B6C, D_801C8B70);
    }
}

void commandWaveOn(EffectMsg *arg0) {
    u8 unused[16];

    D_801C8B80 = 1;
    D_801C8B84 = 1;
    D_801C8BD0 = arg0->h[4];
    D_801C8BD4 = arg0->h[5];
    D_801C8BD8 = arg0->h[6];
    D_801C8BDC = arg0->h[7];
}

void commandWaveOff() {
    D_801C8B84 = 0;
}

void commandSaramanHide() {
    actorSetFlags(D_801C8BE8, ACTOR_HIDDEN);
    D_801C8B80 = 0;
}

void commandMotionRead()
{
  s32 temp_v0;
  temp_v0 = (s32)memAlloc(fileSize(D_801C8B90 + 0x2D), 0, 6);
  D_801C8FD8[D_801C8B90] = (u8 *)temp_v0;
  fileLoad(D_801C8B90 + 0x2D, (void *)temp_v0, 0);
  D_801C8B88 = 1;
}

/* Pin the object to bone 1, 500 units above it, facing along the bone. Never used. */
void particlePinToActor(Particle *o) {
    VECTOR v;
    SVECTOR s;
    VECTOR c = D_801C8ACC;
    VECTOR unused;
    SVECTOR *p;
    MATRIX *m;

    actorGetPoint(D_801C8BE8, 1, (s32 *)&p, &m);
    s = *p;
    s.vy -= 0x1F4;
    ApplyMatrix(m, &s, &v);
    o->h5E = -ratan2(m->m[2][2], m->m[2][0]) + 0x800;
    o->flags |= 0x200000;
    o->flags |= 0x400000;
    o->x = (m->t[0] + v.vx) << 16;
    o->y = (m->t[1] + v.vy) << 16;
    o->z = (m->t[2] + v.vz) << 16;
    particleTask(o);
}

void programFrame() {
    MATRIX m0 = D_801C8A48;
    MATRIX m1 = D_801C8A48;
    MATRIX m2;
    SVECTOR r;
    VECTOR a, b, c;
    s32 i;

    D_801C8B78 += D_1F800010;
    if (D_801C8BB0 == 0 && filesWait(1) == 0 && D_801C8B78 > 0x50) {
        D_801C8BB0 = 1;
        instrumentsLoad(D_801C8FE8, 1);
        memFree(D_801C8FE8);
        commandMotionRead(0);
    }
    if (D_801C8B88 != 0 && filesWait(1) == 0) {
        if (D_801C8B90 == 0) {
            effectScriptStart();
            semaphoreDown();
            actorClearFlags(D_801C8BE8, ACTOR_HIDDEN);
            D_801C8BAC = 1;
            D_801C8B80 = 1;
        }
        D_801C8B88 = 0;
        D_801C8B94[D_801C8B90] = 1;
        D_801C8B90++;
    }
    if (waitScriptMotion(D_801C8BE8, 0) != 0 && D_801C8BAC != 0) {
        if (D_801C8B8C < 3) {
            if (D_801C8B94[D_801C8B8C] == 0) {
                soundPause(2);
                D_1F800010 = 0;
                D_801C8BA8 = 1;
            } else {
                if (D_801C8BA8 != 0) {
                    soundResume(2);
                    D_801C8BA8 = 0;
                }
                actorClearMoreMotions(D_801C8BE8);
                actorSetMoreMotions(D_801C8BE8, D_801C8FD8[D_801C8B8C]);
                actorStartMotion(D_801C8BE8, 0x80, 1);
                if (D_801C8B8C == 0) {
                    actorUpdateMotion(D_801C8BE8);
                }
                actorClearFlags(D_801C8BE8, ACTOR_HIDDEN);
                if (D_801C8B8C > 0) {
                    memFree(D_801C8FD8[D_801C8B8C - 1]);
                    D_801C8FD8[D_801C8B8C - 1] = 0;
                }
                D_801C8B8C++;
            }
        } else if (D_801C8FD8[2] != 0) {
            actorClearMoreMotions(D_801C8BE8);
            actorStartMotion(D_801C8BE8, 0, 0);
            for (i = 0; i < 0x573C; i++) {
                D_801C8FD8[2][i] = 1;
            }
            actorUpdateMotion(D_801C8BE8);
            memFree(D_801C8FD8[2]);
            D_801C8FD8[2] = 0;
            partyLoadAgain();
        }
    }
    D_801C8BE8->pos.vx = D_801C8B6C << 12;
    D_801C8BE8->pos.vz = D_801C8B70 << 12;
    D_801C8BE8->rot.vy = 0x400;
    D_800A1274 = D_8007ED6C;
    actorSetMotionSpeed(D_801C8BE8, (D_1F800010 << 22) >> 16);
    actorUpdateMotion(D_801C8BE8);
    D_800A1258 = 0;
    actorClearFlags(D_801C8BE8, ACTOR_SHADOW);
    actorBoneMatrices(D_801C8BE8);
    actorWorldMatrices(D_801C8BE8);
    if (D_8006B30C != 0) {
        fighterDraw(D_801C8BE8, (u8 *)D_8007EE0C);
    } else {
        actorDraw(D_801C8BE8, D_8007EE0C);
    }
    if (D_801C8B80 == 1) {
        memset(&r, 0, sizeof(r));
        memset(&a, 0, sizeof(a));
        b.vx = D_801C8B6C;
        b.vy = 0;
        b.vz = D_801C8B70;
        D_801C8BF4->flags = 1;
        D_801C8BF4->h1C = 0x64;
        SetRotMatrix(D_8007ED6C);
        SetTransMatrix(D_8007ED6C);
        groundDrawWithHole(D_801C8BF4, D_8007EE0C, D_801C8BC8);
        D_801C8BF4->flags = 1;
        D_801C8BFC->h26 = 0x64;
        modelRotateAbout(&a, &r, &b);
        if (D_8006B30C != 0) {
            meshDraw(D_801C8BFC, (s32)((u8 *)D_8007EE0C + 0xC8));
        } else {
            modelDraw(D_801C8BFC, (u32 *)((u8 *)D_8007EE0C + 0xC8));
        }
        for (i = 0; i < 0x12; i++) {
            c = b;
            if (D_801C8B78 > D_801C8E48[i]) {
                c.vy += D_801C8E98[i].vy * (D_801C8B78 - D_801C8E48[i]);
                D_801C8DA8[i].vx += 0x1E;
                D_801C8DA8[i].vy += 0x50;
                D_801C8DA8[i].vz += 0x46;
                D_801C8C18[i]->h26 = 0x64;
            }
            modelRotateAbout(&D_801C8C68[i], &D_801C8DA8[i], &c);
            if (m2.t[1] < 0x708) {
                if (D_8006B30C != 0) {
                    meshDraw(D_801C8C18[i], (s32)((u8 *)D_8007EE0C + 0xC8));
                } else {
                    modelDraw(D_801C8C18[i], (u32 *)((u8 *)D_8007EE0C + 0xC8));
                }
            }
        }
    } else {
        D_801C8BF4->flags = 0;
    }
}

void programEnd(void)
{
  s32 temp_a0;
  s32 var_s1;
  s32 *var_s0;
  var_s1 = 0;
  D_801C8BF4->flags = 0;
  var_s0 = (s32 *)D_801C8FD8;
  do
  {
    temp_a0 = *var_s0;
    if (temp_a0 != 0)
    {
      memFree((void *)temp_a0);
    }
    var_s1 += 1;
    var_s0 += 1;
  }
  while (var_s1 < 3);
  toolsRemoveCommands(D_801C8ADC);
}

/* Draw the packet list by primitive type. */
void meshDraw(Model *a, s32 b) {
    Pk *s = (Pk *)a->prims;
    SVECTOR *t = a->verts;
    s32 n = *(s32 *)s;
    s32 unused[2];

    s = (Pk *)((s32 *)s + 1);
    while (n != 0) {
        switch (s->h0) {
        case 0x24:
            meshDrawFT3(t, s->h2, (Fc *)s->w4, (s32 *)b);
            break;
        case 0x2C:
            meshDrawFT4(t, s->h2, (Fc2 *)s->w4, (s32 *)b);
            break;
        case 0x34:
            meshDrawGT3(t, s->h2, (Fc3 *)s->w4, (s32 *)b);
            break;
        case 0x3C:
            meshDrawGT4(t, s->h2, (Fc4 *)s->w4, (s32 *)b);
            break;
        }
        s++;
        n--;
    }
}

#define gte_stflg(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")

#define gte_stsxy3_g3(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")

#define gte_avsz3() __asm__ volatile ("nop; nop; avsz3")

#define gte_stotz(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")

#define gte_stdp(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")

void meshDrawFT3(SVECTOR *v, u16 n, Fc *f, s32 *ot) {
    s32 pad[18];
    s32 flg, otz, dp;
    Pk2 *p = (Pk2 *)D_1F800014;
    s32 i;

    for (i = n; i != 0; i--, f++) {
        gte_ldv3(&v[f->v1], &v[f->v2], &v[f->v0]);
        gte_rtpt();
        gte_stflg(&flg);
        if (flg < 0) continue;
        gte_stsxy3_g3(p);
        gte_avsz3();
        p->len = 7;
        gte_stotz(&otz);
        otz >>= D_800A1204;
        if (otz >> (0xE - D_800A1204)) continue;
        p->uv0 = f->uv0;
        p->uv1 = f->uv1;
        p->uv2 = f->uv2;
        gte_stdp(&dp);
        DpqColor(&f->c, dp, &p->c0);
        p->len = 7;
        p->c0.cd = 0x24;
        AddPrim(&ot[otz], p);
        p++;
    }
    D_1F800014 = (u8 *)p;
}

void meshDrawFT4(SVECTOR *v, u16 n, Fc2 *f, s32 *ot) {
    s32 pad[18];
    s32 flg, otz, dp;
    Pk3 *p = (Pk3 *)D_1F800014;
    s32 i;

    for (i = n; i != 0; i--, f++) {
        gte_ldv3(&v[f->v0], &v[f->v1], &v[f->v2]);
        gte_rtpt();
        *&p->uv0 = f->uv0;
        *&p->uv1 = f->uv1;
        gte_stflg(&flg);
        if (flg < 0) continue;
        gte_stsxy3_g3(p);
        gte_avsz3();
        *(u16 *)&p->uv2 = ((u16 *)&f->uv2)[0];
        p->uv3 = ((u16 *)&f->uv2)[1];
        p->len = 9;
        gte_stotz(&otz);
        otz >>= D_800A1204;
        if (otz >> (0xE - D_800A1204)) continue;
        gte_ldv0(&v[f->v3]);
        gte_rtps();
        gte_stsxy(&p->x3);
        *&p->uv0 = f->uv0;
        *&p->uv1 = f->uv1;
        *&p->uv2 = f->uv2;
        gte_stdp(&dp);
        DpqColor(&f->c, dp, &p->c0);
        p->len = 9;
        p->c0.cd = 0x2C;
        AddPrim(&ot[otz], p);
        p++;
    }
    D_1F800014 = (u8 *)p;
}

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_stopz(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

void meshDrawGT3(SVECTOR *v, u16 n, Fc3 *f, s32 *ot) {
    s32 pad[18];
    s32 dp0, dp1, dp2, flg, otz;
    Pk4 *p = (Pk4 *)D_1F800014;
    s32 i;

    for (i = n; i != 0; i--, f++) {
        gte_ldv0(&v[f->v1]);
        gte_rtps();
        gte_stdp(&dp0);
        gte_ldv0(&v[f->v2]);
        gte_rtps();
        gte_stdp(&dp1);
        gte_ldv0(&v[f->v0]);
        gte_rtps();
        gte_stdp(&dp2);
        gte_stflg(&flg);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_gt3(p);
        gte_avsz3();
        p->len = 7;
        gte_stotz(&otz);
        otz >>= D_800A1204;
        if (otz >> (0xE - D_800A1204)) continue;
        *(u32 *)&p->uv0 = f->uv0;
        *(u32 *)&p->uv1 = f->uv1;
        *(u16 *)&p->uv2 = f->uv2;
        DpqColor(&f->c0, dp0, &p->c0);
        DpqColor(&f->c1, dp1, &p->c1);
        DpqColor(&f->c2, dp2, &p->c2);
        p->len = 9;
        p->c0.cd = 0x34;
        AddPrim(&ot[otz], p);
        p++;
    }
    D_1F800014 = (u8 *)p;
}

void meshDrawGT4(SVECTOR *v, u16 n, Fc4 *f, s32 *ot) {
    s32 pad[18];
    s32 dp0, dp1, dp2, flg, otz, dp3;
    Pk5 *p = (Pk5 *)D_1F800014;
    s32 i, x;

    for (i = n; i != 0; i--, f++) {
        gte_ldv0(&v[f->v0]);
        gte_rtps();
        gte_stdp(&dp0);
        gte_ldv0(&v[f->v1]);
        gte_rtps();
        gte_stdp(&dp1);
        gte_ldv0(&v[f->v2]);
        gte_rtps();
        gte_stdp(&dp2);
        *(u32 *)&p->uv0 = f->uv0;
        *(u32 *)&p->uv1 = f->uv1;
        gte_stflg(&flg);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_gt3(p);
        gte_avsz3();
        *(u16 *)&p->uv2 = ((u16 *)&f->uv2)[0];
        p->uv3 = ((u16 *)&f->uv2)[1];
        p->len = 9;
        gte_stotz(&otz);
        otz >>= D_800A1204;
        if (otz >> (0xE - D_800A1204)) continue;
        gte_ldv0(&v[f->v3]);
        gte_rtps();
        gte_stdp(&dp3);
        gte_stsxy(&p->x3);
        __asm__ ("" : "=m"(x)); /* FAKE: unused stack slot */
        *(u32 *)&p->uv0 = f->uv0;
        *(u32 *)&p->uv1 = f->uv1;
        *(u32 *)&p->uv2 = f->uv2;
        DpqColor(&f->c0, dp0, &p->c0);
        DpqColor(&f->c1, dp1, &p->c1);
        DpqColor(&f->c2, dp2, &p->c2);
        DpqColor(&f->c3, dp3, &p->c3);
        p->len = 0xC;
        p->c0.cd = 0x3C;
        AddPrim(&ot[otz], p);
        p++;
    }
    D_1F800014 = (u8 *)p;
}
