#include "effect.h"

typedef struct {
    s16 x0, y0, x1, y1;
} Corners;

extern MATRIX gIdentity;
extern Corners gHoleRect; /* part of the ground that is left out */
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
extern Model *gFoundPiece;
extern Model *gPieces[];
extern Model *gPieces1[];
extern Model *gRim;
extern Model *gRim1;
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
extern Model *gTargetMotions;
void programStart(void);

void groundPaintModel(Model *model, Ground *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 cellX, s32 cellZ, SVECTOR *vert, GroundCell *cell, u8 *uv_out, CVECTOR *color);
void groundPaintFT3(SVECTOR *verts, u16 count, ModelFT3 *tri, GroundCell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, ModelFT4 *face, GroundCell *grid);
void groundPaintGT3(SVECTOR *verts, u16 count, ModelGT3 *tri, GroundCell *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, ModelGT4 *quad, GroundCell *grid);
void meshCenter(Model *mesh, VECTOR *out);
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
void groundPaintModel(Model *model, Ground *ground, s32 mode, s32 x, s32 z) {
    PrimList *prims;
    SVECTOR *verts;
    s32 count;
    u8 unused[8];

    prims = (PrimList *)model->prims;
    gPaintX = x;
    gPaintMode = mode;
    gPaintDepth = model->depth;
    gPaintZ = z;
    verts = model->verts;
    count = *(s32 *)prims;
    prims = (PrimList *)((s32 *)prims + 1);
    for (; count != 0; prims++, count--) {
        switch (prims->type) {
        case 0x24:
            groundPaintFT3(verts, prims->count, prims->data, ground->cells);
            break;
        case 0x2C:
            groundPaintFT4(verts, prims->count, prims->data, ground->cells);
            break;
        case 0x34:
            groundPaintGT3(verts, prims->count, prims->data, ground->cells);
            break;
        case 0x3C:
            groundPaintGT4(verts, prims->count, prims->data, ground->cells);
            break;
        }
    }
}

/* Texture coordinates and colour of a vertex from the ground cell it lies in. */
void groundPaintVertex(s32 cellX, s32 cellZ, SVECTOR *vert, GroundCell *cell, u8 *uv_out, CVECTOR *color) {
    s32 uLeft, vLeft, uRight, vRight, redLeft, greenLeft, blueLeft, redRight, greenRight, blueRight;
    s32 dx, dy, x, z;
    u8 u, v;
    u16 packed;
    s32 mode = gPaintMode;

    cellX <<= 10;
    cellZ <<= 10;
    x = vert->vx - cellX;
    z = cellZ - vert->vz;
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
    uLeft = (((cell->uv2[0] - cell->uv0[0]) * dy) >> 12) + cell->uv0[0];
    vLeft = (((cell->uv2[1] - cell->uv0[1]) * dy) >> 12) + cell->uv0[1];
    uRight = (((cell->uv3[0] - cell->uv1[0]) * dy) >> 12) + cell->uv1[0];
    vRight = (((cell->uv3[1] - cell->uv1[1]) * dy) >> 12) + cell->uv1[1];
    redLeft = (((cell->c[2].r - cell->c[0].r) * dy) >> 12) + cell->c[0].r;
    greenLeft = (((cell->c[2].g - cell->c[0].g) * dy) >> 12) + cell->c[0].g;
    blueLeft = (((cell->c[2].b - cell->c[0].b) * dy) >> 12) + cell->c[0].b;
    redRight = (((cell->c[3].r - cell->c[1].r) * dy) >> 12) + cell->c[1].r;
    greenRight = (((cell->c[3].g - cell->c[1].g) * dy) >> 12) + cell->c[1].g;
    blueRight = (((cell->c[3].b - cell->c[1].b) * dy) >> 12) + cell->c[1].b;
    switch (mode) {
    case 1:
        color->r = (((redRight - redLeft) * dx) >> 12) + redLeft;
        color->g = (((greenRight - greenLeft) * dx) >> 12) + greenLeft;
        color->b = (((blueRight - blueLeft) * dx) >> 12) + blueLeft;
        break;
    case 2:
        if (color->r == 0x80 && color->g == 0x80 && color->b == 0x80) {
            color->r = (((redRight - redLeft) * dx) >> 12) + redLeft;
            color->g = (((greenRight - greenLeft) * dx) >> 12) + greenLeft;
            color->b = (((blueRight - blueLeft) * dx) >> 12) + blueLeft;
        }
        break;
    }
    u = (((uRight - uLeft) * dx) >> 12) + uLeft;
    v = (((vRight - vLeft) * dx) >> 12) + vLeft;
    packed = v;
    packed <<= 8;
    packed |= u;
    *(u16 *)uv_out = packed;
}

/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void groundPaintFT3(SVECTOR *verts, u16 count, ModelFT3 *tri, GroundCell *grid) {
    SVECTOR v[3];
    u8 unused[0x30];
    s32 paintX = gPaintX;
    s32 paintZ = gPaintZ;
    s32 cellX, cellZ;
    GroundCell *cell;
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
        v[0].vx += paintX;
        v[0].vz += paintZ;
        v[1].vx += paintX;
        v[1].vz += paintZ;
        v[2].vx += paintX;
        v[2].vz += paintZ;
        cellX = (v[0].vx + v[1].vx + v[2].vx) / 3072;
        cellZ = (v[0].vz + v[1].vz + v[2].vz) / 3072;
        cell = &grid[cellX + -cellZ * 10];
        groundPaintVertex(cellX, cellZ, &v[0], cell, tri->uv0, &tri->c);
        groundPaintVertex(cellX, cellZ, &v[1], cell, tri->uv1, &tri->c);
        groundPaintVertex(cellX, cellZ, &v[2], cell, tri->uv2, &tri->c);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

/* Draw `count` quads: fetch the four vertices, shift them by the global offsets, find the grid
 * cell of their centre and draw each corner against that cell. */
void groundPaintFT4(SVECTOR *verts, u16 count, ModelFT4 *face, GroundCell *grid) {
    SVECTOR v[4];
    u8 unused[48];
    s32 paintX;
    s32 paintZ;
    s32 cellX;
    s32 cellZ;
    GroundCell *cell;
    s32 n;

    paintX = gPaintX;
    paintZ = gPaintZ;
    for (n = count; n != 0; n--, face++) {
        v[0] = verts[face->i[0]];
        v[1] = verts[face->i[1]];
        v[2] = verts[face->i[2]];
        v[3] = verts[face->i[3]];
        v[0].vx += 0x1400;
        v[0].vz -= 0x1400;
        v[1].vx += 0x1400;
        v[1].vz -= 0x1400;
        v[2].vx += 0x1400;
        v[2].vz -= 0x1400;
        v[3].vx += 0x1400;
        v[3].vz -= 0x1400;
        v[0].vx += paintX;
        v[0].vz += paintZ;
        v[1].vx += paintX;
        v[1].vz += paintZ;
        v[2].vx += paintX;
        v[2].vz += paintZ;
        v[3].vx += paintX;
        v[3].vz += paintZ;
        cellX = (v[0].vx + v[1].vx + v[2].vx + v[3].vx) / 4096;
        cellZ = (v[0].vz + v[1].vz + v[2].vz + v[3].vz) / 4096;
        cell = &grid[cellX + -cellZ * 10];
        groundPaintVertex(cellX, cellZ, &v[0], cell, face->uv0, &face->c);
        groundPaintVertex(cellX, cellZ, &v[1], cell, face->uv1, &face->c);
        groundPaintVertex(cellX, cellZ, &v[2], cell, face->uv2, &face->c);
        groundPaintVertex(cellX, cellZ, &v[3], cell, face->uv3, &face->c);
        face->clut = cell->clut;
        face->tpage = cell->tpage;
    }
}

/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let groundPaintVertex fit each vertex to that cell. */
void groundPaintGT3(SVECTOR *verts, u16 count, ModelGT3 *tri, GroundCell *grid) {
    s32 paintX = gPaintX;
    s32 paintZ = gPaintZ;
    SVECTOR v[3];
    u8 unused[48];
    s32 cellX, cellZ;
    s32 n;
    GroundCell *cell;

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
        v[0].vx += paintX;
        v[0].vz += paintZ;
        v[1].vx += paintX;
        v[1].vz += paintZ;
        v[2].vx += paintX;
        v[2].vz += paintZ;
        cellX = (v[0].vx + v[1].vx + v[2].vx) / 3072;
        cellZ = (v[0].vz + v[1].vz + v[2].vz) / 3072;
        cell = &grid[cellX + -cellZ * 10];
        groundPaintVertex(cellX, cellZ, &v[0], cell, tri->uv0, &tri->c[0]);
        groundPaintVertex(cellX, cellZ, &v[1], cell, tri->uv1, &tri->c[1]);
        groundPaintVertex(cellX, cellZ, &v[2], cell, tri->uv2, &tri->c[2]);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void groundPaintGT4(SVECTOR *verts, u16 count, ModelGT4 *quad, GroundCell *grid) {
    SVECTOR v0, v1, v2, v3;
    u8 unused[48];
    s32 paintX, paintZ;
    s32 n;
    s32 cellX, cellZ;
    GroundCell *cell;

    paintX = gPaintX;
    paintZ = gPaintZ;
    n = count;
    while (n != 0) {
        v0 = verts[quad->i[0]];
        v1 = verts[quad->i[1]];
        v2 = verts[quad->i[2]];
        v3 = verts[quad->i[3]];
        v0.vx += 0x1400;
        v0.vz -= 0x1400;
        v1.vx += 0x1400;
        v1.vz -= 0x1400;
        v2.vx += 0x1400;
        v2.vz -= 0x1400;
        v3.vx += 0x1400;
        v3.vz -= 0x1400;
        v0.vx += paintX;
        v0.vz += paintZ;
        v1.vx += paintX;
        v1.vz += paintZ;
        v2.vx += paintX;
        v2.vz += paintZ;
        v3.vx += paintX;
        v3.vz += paintZ;
        cellX = (v0.vx + v1.vx + v2.vx + v3.vx) / 4096;
        cellZ = (v0.vz + v1.vz + v2.vz + v3.vz) / 4096;
        cell = &grid[cellX + -cellZ * 10];
        groundPaintVertex(cellX, cellZ, &v0, cell, quad->uv0, &quad->c[0]);
        groundPaintVertex(cellX, cellZ, &v1, cell, quad->uv1, &quad->c[1]);
        groundPaintVertex(cellX, cellZ, &v2, cell, quad->uv2, &quad->c[2]);
        groundPaintVertex(cellX, cellZ, &v3, cell, quad->uv3, &quad->c[3]);
        n--;
        quad->clut = cell->clut;
        quad->tpage = cell->tpage;
        quad++;
    }
}

/* Centre of a mesh's vertices: the average of their x, y and z. */
void meshCenter(Model *mesh, VECTOR *out) {
    s32 sum[4];
    SVECTOR *v;
    s32 i;

    memset(sum, 0, sizeof(sum));
    v = mesh->verts;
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
    MATRIX before = gIdentity;
    MATRIX turned = gIdentity;
    MATRIX after = gIdentity;
    MATRIX out;

    v.vx = -pos->vx;
    v.vy = -pos->vy;
    v.vz = -pos->vz;
    TransMatrix(&before, &v);
    RotMatrix(rot, &turned);
    v.vx = pos->vx + ofs->vx;
    v.vy = pos->vy + ofs->vy;
    v.vz = pos->vz + ofs->vz;
    TransMatrix(&after, &v);
    CompMatrix(&turned, &before, &out);
    CompMatrix(&after, &out, &out);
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
    SVECTOR boxMin, boxMax;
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
        pointsBox(v, i, &gEffectPos, &boxMin, &boxMax);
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
    boxMin = gEffectPos;
    boxMin.vy = -0x1388;
    gFoundResource = resourceFind(0xA, 0x37);
    genSetPos(gFoundResource, &boxMin);
    gFoundResource = resourceFind(0xA, 0x38);
    genSetPos(gFoundResource, &boxMin);
    effectScriptStart();
}

/* Every frame: first the crack opens, then the pieces and the targets fly off, then the targets fall down and land in
 * their places. */
void programFrame(void) {
    Corners r = gHoleRect;
    s32 i, t;
    BattleChar *target;
    Actor *actor;

    r.x0 = gEffectPos.vx - 0x800;
    r.y0 = gEffectPos.vz + 0x800;
    r.x1 = gEffectPos.vx + 0x800;
    r.y1 = gEffectPos.vz - 0x800;
    gStepTime += gFrames;
    t = gStepTime * 16;
    for (i = 0; i < 10; i++) {
        gPieces[i]->color = gGround->color;
        ((Model *)gPieces1[i])->color = gGround->color;
        ((Model *)gRim)->color = gGround->color;
        ((Model *)gRim1)->color = gGround->color;
    }
    switch (gStep) {
    case 0: {
        SVECTOR noScroll, turn;
        VECTOR pos;

        memset(&noScroll, 0, sizeof(noScroll));
        for (i = 0; i < 10; i++) {
            turn.vx = gPieceTurns[i].vx * t >> 11;
            turn.vy = gPieceTurns[i].vy * t >> 11;
            turn.vz = gPieceTurns[i].vz * t >> 11;
            pos.vx = gEffectPos.vx;
            pos.vy = gEffectPos.vy;
            pos.vz = gEffectPos.vz;
            modelRotateAbout(&gPieceCenters[i], &turn, &pos);
            modelDrawFlags(0x102, ((Model **)gPieces)[i], ((Model **)gPieces1)[i], t * 2, gOt, 0, 0, (s32)&noScroll, 0, 0x808080);
        }
        turn.vx = 0;
        turn.vy = 0;
        turn.vz = 0;
        pos.vx = gEffectPos.vx;
        pos.vy = gEffectPos.vy;
        pos.vz = gEffectPos.vz;
        modelRotateAbout(&pos, &turn, &pos);
        modelDrawFlags(0x102, (Model *)gRim, (Model *)gRim1, t * 2, gOt, 0, 0, (s32)&noScroll, 0, 0x808080);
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
        SVECTOR turn;
        VECTOR pos;

        for (i = 0; i < 10; i++) {
            gPieceTurns[i].vx += gPieceTurnSpeeds[i].vx * gFrames;
            gPieceTurns[i].vy += gPieceTurnSpeeds[i].vy * gFrames;
            gPieceTurns[i].vz += gPieceTurnSpeeds[i].vz * gFrames;
            turn = gPieceTurns[i];
            gPieceRises[i] += gPieceSpeeds[i] * gFrames;
            pos.vx = gEffectPos.vx;
            pos.vy = gPieceRises[i];
            pos.vz = gEffectPos.vz;
            modelRotateAbout(&gPieceCenters[i], &turn, &pos);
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
        turn.vx = 0;
        turn.vy = 0;
        turn.vz = 0;
        pos.vx = gEffectPos.vx;
        pos.vy = gEffectPos.vy;
        pos.vz = gEffectPos.vz;
        modelRotateAbout(&pos, &turn, &pos);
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
                    SVECTOR place;
                    VECTOR pad;

                    gTargetActors[i]->pos.vy = 0;
                    gFoundResource = resourceFind(0xA, ((i + 0x30) << 24) + 0x30306B);
                    place.vx = gTargetPlaces[i].vx >> 12;
                    place.vy = gTargetPlaces[i].vy >> 12;
                    place.vz = gTargetPlaces[i].vz >> 12;
                    genSetPos(gFoundResource, &place);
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
