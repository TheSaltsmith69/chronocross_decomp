#include "effect.h"

typedef struct {
    u16 type, arg;
    s32 data;
} Cmd;
typedef struct {
    Cmd *list;
    SVECTOR *work;
    u8 pad8[0xC];
    u16 nverts;               /* 0x14 */
    u8 pad16[0x10];
    u16 depth;                   /* 0x26 */
} Mesh_cent;
typedef struct {
    s32 c;
    u8 uv0[2];
    u16 clut;
    u8 uv1[2];
    u16 tpage;
    u8 uv2[2];
    u16 i2, i0, i1;
} Tri;
typedef struct {
    u16 uv0, clut, uv1, tpage;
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
    s16 x0, y0, x1, y1;
} Rc;

extern MATRIX gIdentity;
extern Rc gHoleRect; /* part of the ground that is left out */
extern s32 gStepTime; /* frames in this step */
extern s32 gTargetCount;
extern s32 gStep;
extern u16 gPaintDepth;
extern s32 gPaintX;
extern s32 gPaintZ;
extern s32 gPaintMode;
extern Actor *gTargetActors[];
extern BattleChar *gWho; /* the character being worked on */
extern Ground *gGround;
extern Mesh_cent *gFoundPiece;
extern Mesh_cent *gPieces[];
extern Mesh_cent *gPieces1[];
extern Mesh_cent *gRim;
extern Mesh_cent *gRim1;
extern VECTOR gPieceCenters[];
extern VECTOR gPieceCenters1[];
extern SVECTOR gPieceTurns[];
extern SVECTOR gPieceTurnSpeeds[];
extern s32 gPieceRises[];
extern s32 gPieceSpeeds[];
extern SVECTOR gEffectPos;
extern Resource *gFoundResource;
extern VECTOR gTargetPlaces[];
extern SVECTOR gTargetTurns[];
extern SVECTOR gTargetSpeeds[];
extern s32 gUnused8990[];
extern Mesh_cent *gTargetMotions;
void programStart(void);

void groundPaintModel(Mesh_cent *model, Ground *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 a0, s32 a1, SVECTOR *a2, Cell *a3, u8 *a4, u8 *a5);
void groundPaintFT3(SVECTOR *verts, u16 count, Tri *tri, Cell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, Quad *q, u8 *grid);
void groundPaintGT3(SVECTOR *verts, s32 count, u8 *tri, u8 *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, u8 *quad, u8 *grid);
void meshCenter(Mesh_cent *mesh, VECTOR *out);
void modelRotateAbout(VECTOR *pos, SVECTOR *rot, VECTOR *ofs);
void groundPiecesMake(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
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

/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C are
 * drawn by their handlers with the object's work area and ctx->cells. */
void groundPaintModel(Mesh_cent *model, Ground *ground, s32 mode, s32 x, s32 z) {
    Cmd *c;
    SVECTOR *verts;
    s32 count;
    u8 unused[8];

    c = model->list;
    gPaintX = x;
    gPaintMode = mode;
    gPaintDepth = model->depth;
    gPaintZ = z;
    verts = model->work;
    count = *(s32 *)c;
    c = (Cmd *)((s32 *)c + 1);
    for (; count != 0; c++, count--) {
        switch (c->type) {
        case 0x24:
            groundPaintFT3(verts, c->arg, (Tri *)c->data, (Cell *)ground->cells);
            break;
        case 0x2C:
            groundPaintFT4(verts, c->arg, (Quad *)c->data, (u8 *)ground->cells);
            break;
        case 0x34:
            groundPaintGT3(verts, c->arg, (u8 *)c->data, (u8 *)ground->cells);
            break;
        case 0x3C:
            groundPaintGT4(verts, c->arg, (u8 *)c->data, (u8 *)ground->cells);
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
    s32 mode = gPaintMode;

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
    s32 ox = gPaintX;
    s32 oz = gPaintZ;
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

    ox = gPaintX;
    oz = gPaintZ;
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
    s32 ox = gPaintX;
    s32 oz = gPaintZ;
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

    ox = gPaintX;
    oz = gPaintZ;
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

/* Centre of a mesh's vertices: the average of their x, y and z. */
void meshCenter(Mesh_cent *mesh, VECTOR *out) {
    s32 sum[4];
    SVECTOR *v;
    s32 i;

    memset(sum, 0, sizeof(sum));
    v = mesh->work;
    for (i = 0; i < mesh->nverts; i++, v++) {
        sum[0] += v->vx;
        sum[1] += v->vy;
        sum[2] += v->vz;
    }
    sum[0] /= mesh->nverts;
    sum[1] /= mesh->nverts;
    sum[2] /= mesh->nverts;
    out->vx = sum[0];
    out->vy = sum[1];
    out->vz = sum[2];
}

/* Builds the model matrix: move to the origin, rotate by `rot`, move back out by pos + ofs, then
   apply the camera matrix and load the result into the GTE. */
void modelRotateAbout(VECTOR *pos, SVECTOR *rot, VECTOR *ofs) {
    VECTOR v;
    MATRIX m0 = gIdentity;
    MATRIX m1 = gIdentity;
    MATRIX m2 = gIdentity;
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
    CompMatrix(gCameraMatrix, &out, &out);
    SetRotMatrix(&out);
    SetTransMatrix(&out);
}

/* Find the pieces of the ground that break out and give them the look of the battle ground. */
void groundPiecesMake(void) {
    Resource *res;
    s32 i;

    res = 0;
    while ((res = resourceFindNext(res, 0x13, 0)) != 0) {
        gGround = resourceData(res);
        gGround->flags = 1;
        gGround->depth = 0x64;
    }
    for (i = 0; i < 10; i++) {
        while ((res = resourceFindNext(res, 0xE, ((i + 0x30) << 16) + 0x306D)) != 0) {
            gPieces[i] = resourceData(res);
            gPieces[i]->depth = 0x64;
            groundPaintModel(gPieces[i], gGround, 1, gEffectPos.vx, gEffectPos.vz);
            meshCenter(gPieces[i], &gPieceCenters[i]);
            gPieceTurns[i].vx = rand() % 200 - 100;
            gPieceTurns[i].vy = rand() % 200 - 100;
            gPieceTurns[i].vz = rand() % 200 - 100;
            gPieceTurnSpeeds[i].vx = rand() % 100 - 50;
            gPieceTurnSpeeds[i].vy = rand() % 100 - 50;
            gPieceTurnSpeeds[i].vz = rand() % 100 - 50;
            gPieceSpeeds[i] = -rand() % 100 - 50;
            gPieceRises[i] = 0;
        }
    }
    while ((res = resourceFindNext(res, 0xE, 0x756B6177)) != 0) {
        gRim = resourceData(res);
        gRim->depth = 0x64;
        groundPaintModel(gRim, gGround, 1, gEffectPos.vx, gEffectPos.vz);
    }
    while ((res = resourceFindNext(res, 0xE, 0x65686168)) != 0) {
        gFoundPiece = resourceData(res);
        groundPaintModel(gFoundPiece, gGround, 1, gEffectPos.vx, gEffectPos.vz);
    }
    while ((res = resourceFindNext(res, 0xE, 0x30306D68)) != 0) {
        gFoundPiece = resourceData(res);
        groundPaintModel(gFoundPiece, gGround, 1, gEffectPos.vx, gEffectPos.vz);
    }
    while ((res = resourceFindNext(res, 0xE, 0x31306D68)) != 0) {
        gFoundPiece = resourceData(res);
        groundPaintModel(gFoundPiece, gGround, 1, gEffectPos.vx, gEffectPos.vz);
    }
    while ((res = resourceFindNext(res, 0xE, 0x61306D68)) != 0) {
        gFoundPiece = resourceData(res);
        groundPaintModel(gFoundPiece, gGround, 1, gEffectPos.vx, gEffectPos.vz);
    }
    while ((res = resourceFindNext(res, 0xE, 0x62306D68)) != 0) {
        gFoundPiece = resourceData(res);
        groundPaintModel(gFoundPiece, gGround, 1, gEffectPos.vx, gEffectPos.vz);
    }
    while ((res = resourceFindNext(res, 0xE, 0x61316D68)) != 0) {
        gFoundPiece = resourceData(res);
        groundPaintModel(gFoundPiece, gGround, 1, gEffectPos.vx, gEffectPos.vz);
    }
    while ((res = resourceFindNext(res, 0xE, 0x62316D68)) != 0) {
        gFoundPiece = resourceData(res);
        groundPaintModel(gFoundPiece, gGround, 1, gEffectPos.vx, gEffectPos.vz);
    }
    for (i = 0; i < 10; i++) {
        while ((res = resourceFindNext(res, 0xE, ((i + 0x30) << 16) + 0x316D)) != 0) {
            gPieces1[i] = resourceData(res);
            gPieces1[i]->depth = 0x64;
            groundPaintModel(gPieces1[i], gGround, 2, gEffectPos.vx, gEffectPos.vz);
            meshCenter(gPieces1[i], &gPieceCenters1[i]);
        }
    }
    while ((res = resourceFindNext(res, 0xE, 0x316B6177)) != 0) {
        gRim1 = resourceData(res);
        gRim1->depth = 0x64;
        groundPaintModel(gRim1, gGround, 2, gEffectPos.vx, gEffectPos.vz);
    }
    while ((res = resourceFindNext(res, 0x1A, 0x64616564)) != 0) {
        gTargetMotions = resourceData(res);
    }
}

/* Start: remember the targets and their places, put the middle of the effect between them, on the grid, and get the
 * pieces of the ground and the particles ready. */
void programStart(void) {
    SVECTOR a, c;
    SVECTOR v[10];
    s32 i;
    Actor *actor;
    BattleChar *target;

    gStepTime = 0;
    gStep = 0;
    *(volatile s32 *)&gTargetCount = 0;
    i = 0;
    while ((gWho = lookupTarget(i)) != 0) {
        target = lookupTarget(i);
        actor = target->actor;
        gWho = target;
        gTargetActors[*(volatile s32 *)&gTargetCount] = actor;
        (*(volatile s32 *)&gTargetCount)++;
        v[i].vx = actor->pos.vx >> 12;
        v[i].vy = actor->pos.vy >> 12;
        v[i].vz = actor->pos.vz >> 12;
        gTargetPlaces[i] = actor->pos;
        gTargetTurns[i] = actor->rot;
        gTargetSpeeds[i].vx = (gEffectPos.vx - v[i].vx) >> 8;
        gTargetSpeeds[i].vz = (gEffectPos.vz - v[i].vz) >> 8;
        gUnused8990[i] = 0;
        i++;
    }
    if (i) {
        pointsBox(v, i, &gEffectPos, &a, &c);
        gEffectPos.vx = (gEffectPos.vx >> 10) << 10;
        gEffectPos.vz = (gEffectPos.vz >> 10) << 10;
        gEffectPos.vx += 0x400;
        gEffectPos.vz += 0x400;
    } else {
        gEffectPos.vx = 0;
        gEffectPos.vz = 0;
    }
    groundPiecesMake();
    gFoundResource = resourceFind(0xA, 0x31);
    genSetPos(gFoundResource, &gEffectPos);
    gFoundResource = resourceFind(0xA, 0x32);
    genSetPos(gFoundResource, &gEffectPos);
    gFoundResource = resourceFind(0xA, 0x33);
    genSetPos(gFoundResource, &gEffectPos);
    gFoundResource = resourceFind(0xA, 0x34);
    genSetPos(gFoundResource, &gEffectPos);
    gFoundResource = resourceFind(0xA, 0x35);
    genSetPos(gFoundResource, &gEffectPos);
    gFoundResource = resourceFind(0xA, 0x36);
    genSetPos(gFoundResource, &gEffectPos);
    a = gEffectPos;
    a.vy = -0x1388;
    gFoundResource = resourceFind(0xA, 0x37);
    genSetPos(gFoundResource, &a);
    gFoundResource = resourceFind(0xA, 0x38);
    genSetPos(gFoundResource, &a);
    effectScriptStart();
}

/* Every frame: first the crack opens, then the pieces and the targets fly off, then the targets fall down and land in
 * their places. */
void programFrame(void) {
    Rc r = gHoleRect;
    s32 i, t, n;
    BattleChar *target;
    Actor *actor;

    r.x0 = gEffectPos.vx - 0x800;
    r.y0 = gEffectPos.vz + 0x800;
    r.x1 = gEffectPos.vx + 0x800;
    r.y1 = gEffectPos.vz - 0x800;
    gStepTime += gFrames;
    t = gStepTime * 16;
    for (i = 0; i < 10; i++) {
        ((Model *)gPieces[i])->color = gGround->color;
        ((Model *)gPieces1[i])->color = gGround->color;
        ((Model *)gRim)->color = gGround->color;
        ((Model *)gRim1)->color = gGround->color;
    }
    switch (gStep) {
    case 0: {
        SVECTOR c, a;
        VECTOR p;

        memset(&c, 0, sizeof(c));
        for (i = 0; i < 10; i++) {
            a.vx = gPieceTurns[i].vx * t >> 11;
            a.vy = gPieceTurns[i].vy * t >> 11;
            a.vz = gPieceTurns[i].vz * t >> 11;
            p.vx = gEffectPos.vx;
            p.vy = gEffectPos.vy;
            p.vz = gEffectPos.vz;
            modelRotateAbout(&gPieceCenters[i], &a, &p);
            modelDrawFlags(0x102, ((Model **)gPieces)[i], ((Model **)gPieces1)[i], t * 2, gOt, 0, 0, (s32)&c, 0, 0x808080);
        }
        a.vx = 0;
        a.vy = 0;
        a.vz = 0;
        p.vx = gEffectPos.vx;
        p.vy = gEffectPos.vy;
        p.vz = gEffectPos.vz;
        modelRotateAbout(&p, &a, &p);
        modelDrawFlags(0x102, (Model *)gRim, (Model *)gRim1, t * 2, gOt, 0, 0, (s32)&c, 0, 0x808080);
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        groundDrawWithHole((Ground *)gGround, gOt, (s16 *)&r);
        if (t >= 0x800) {
            gStepTime = 0;
            gStep++;
            for (i = 0; (gWho = lookupTarget(i)) != 0; i++) {
                target = lookupTarget(i);
                actor = target->actor;
                gWho = target;
                actorStartMotion(actor, 6, 0);
            }
        }
        break;
    }
    case 1: {
        SVECTOR a;
        VECTOR p;

        for (i = 0; i < 10; i++) {
            gPieceTurns[i].vx += gPieceTurnSpeeds[i].vx * gFrames;
            gPieceTurns[i].vy += gPieceTurnSpeeds[i].vy * gFrames;
            gPieceTurns[i].vz += gPieceTurnSpeeds[i].vz * gFrames;
            a = gPieceTurns[i];
            gPieceRises[i] += gPieceSpeeds[i] * gFrames;
            p.vx = gEffectPos.vx;
            p.vy = gPieceRises[i];
            p.vz = gEffectPos.vz;
            modelRotateAbout(&gPieceCenters[i], &a, &p);
            modelDraw(((Model **)gPieces1)[i], gOt);
        }
        for (i = 0; i < gTargetCount; i++) {
            gTargetActors[i]->pos.vy += (gPieceSpeeds[i] << 12) * gFrames;
            gTargetActors[i]->pos.vx += gTargetSpeeds[i].vx * gFrames;
            gTargetActors[i]->pos.vz += gTargetSpeeds[i].vz * gFrames;
            gTargetActors[i]->rot.vx += gPieceTurnSpeeds[i].vx * gFrames;
            gTargetActors[i]->rot.vy += gPieceTurnSpeeds[i].vy * gFrames;
            gTargetActors[i]->rot.vz += gPieceTurnSpeeds[i].vz * gFrames;
        }
        a.vx = 0;
        a.vy = 0;
        a.vz = 0;
        p.vx = gEffectPos.vx;
        p.vy = gEffectPos.vy;
        p.vz = gEffectPos.vz;
        modelRotateAbout(&p, &a, &p);
        modelDraw((Model *)gRim1, gOt);
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        groundDrawWithHole((Ground *)gGround, gOt, (s16 *)&r);
        if (t >= 0x800) {
            gStepTime = 0;
            gStep++;
        }
        break;
    }
    case 2:
        for (i = 0; i < gTargetCount; i++) {
            gTargetActors[i]->pos.vy = i * 0x320000 - 0x20D0000;
            gTargetActors[i]->pos.vx = gTargetPlaces[i].vx;
            gTargetActors[i]->pos.vz = gTargetPlaces[i].vz;
            gTargetActors[i]->rot = gTargetTurns[i];
        }
        gGround->flags = 0;
        if (t >= 0x7E8) {
            gStepTime = 0;
            gStep++;
            for (i = 0; (gWho = lookupTarget(i)) != 0; i++) {
                target = lookupTarget(i);
                actor = target->actor;
                gWho = target;
                actorStartMotion(actor, 8, 0);
            }
        }
        break;
    case 3:
        for (i = 0; i < gTargetCount; i++) {
            if (gTargetActors[i]->pos.vy < 0) {
                gTargetActors[i]->pos.vy += (gStepTime * 25 << 12) * gFrames;
                if (gTargetActors[i]->pos.vy >= 0) {
                    SVECTOR s;
                    VECTOR pad;

                    gTargetActors[i]->pos.vy = 0;
                    gFoundResource = resourceFind(0xA, ((i + 0x30) << 24) + 0x30306B);
                    s.vx = gTargetPlaces[i].vx >> 12;
                    s.vy = gTargetPlaces[i].vy >> 12;
                    s.vz = gTargetPlaces[i].vz >> 12;
                    genSetPos(gFoundResource, &s);
                    genStart(gFoundResource);
                    gTargetActors[i]->loop = 0;
                    scriptSetMore(gTargetActors[i], gTargetMotions);
                    scriptStart(gTargetActors[i], 0x80, 7);
                }
            }
        }
        break;
    }
}

/* End: put the targets back in their places. */
void programEnd(void) {
    s32 i;
    for (i = 0; i < gTargetCount; i++) {
        gTargetActors[i]->pos = gTargetPlaces[i];
        gTargetActors[i]->rot = gTargetTurns[i];
    }
}
