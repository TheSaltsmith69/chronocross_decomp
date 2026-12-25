#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_POSITION = 0x180,       /* s xpos, s zpos */
    EFC_WAVE_ON = 0x181,        /* s X, s Y, s Z, s TIME */
    EFC_WAVE_OFF = 0x182,
    EFC_MOTION_READ = 0x183,
    EFC_SARAMAN_HIDE = 0x184,
};

typedef struct {
    u16 type, count;
    s32 data;
} Primitives;
typedef struct {
    CVECTOR c;
    u32 uv0, uv1;
    u16 uv2, v0, v1, v2;
} FaceFT3;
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
} PolyFT3;
typedef struct {
    CVECTOR c;
    u32 uv0, uv1, uv2;
    u16 v0, v1, v2, v3;
} FaceFT4;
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
} PolyFT4;
typedef struct {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    u32 uv0, uv1;
    u16 uv2, v0, v1, v2;
} FaceGT3;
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
} PolyGT3;
typedef struct {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR c3;
    u32 uv0, uv1, uv2;
    u16 v0, v1, v2, v3;
} FaceGT4;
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
    CVECTOR c3;
    s32 x3;
    u16 uv3, p3;
} PolyGT4;

void ApplyMatrix(MATRIX *, SVECTOR *, VECTOR *);
extern u8 gFogOn;
extern s32 gDepthShift;
extern s32 gParentMatrix;
extern MATRIX gIdentity;
extern VECTOR gPinPlace;
extern u8 gEffectCommands[];
extern s32 gGroundX;
extern s32 gGroundZ;
extern s32 gEffectTime;
extern s32 gPiecesShown;
extern s32 gUnusedWaveOn; /* only set */
extern s32 gMotionLoads;
extern s32 gMotionNow;
extern s32 gMotionsLoaded;
extern s32 gMotionReady[];
extern s32 gSoundWaits;
extern s32 gSaramanShown;
extern s32 gSoundsGiven;
extern u16 gPaintDepth;
extern s32 gPaintX;
extern s32 gPaintZ;
extern s32 gPaintMode;
extern s16 gHoleRect[]; /* part of the ground that is left out */
extern s32 gUnusedWaveX; /* X, Y, Z, TIME of the command; nothing reads them */
extern s32 gUnusedWaveY;
extern s32 gUnusedWaveZ;
extern s32 gUnusedWaveFrames;
extern Actor *gSaraman;
extern BattleChar *gWho; /* the character being worked on */
extern Ground *gGround;
extern Resource *gFoundResource;
extern Model *gBaseModel;
extern Model *gPieces[];
extern VECTOR gPieceCenters[];
extern SVECTOR gPieceTurns[];
extern s32 gPieceDistances[];
extern VECTOR gPieceSpeeds[];
extern u8 *gMotionFiles[];
extern u8 *gSoundFile;
void DpqColor(CVECTOR *, s32, CVECTOR *);
void soundPause(s32);
void soundResume(s32);
void actorSetMoreMotions(Actor *, u8 *);
void actorClearMoreMotions(Actor *);
s32 waitScriptMotion(Actor *, s32);
void fighterDraw(Actor *, u8 *);
void programStart(void);

void meshCenter(Model *mesh, VECTOR *out);
void modelRotateAbout(VECTOR *pos, SVECTOR *rot, VECTOR *ofs);
void groundPaintModel(Model *model, Ground *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 cx, s32 cz, SVECTOR *vert, GroundCell *cell, u8 *uv_out, CVECTOR *c);
void groundPaintFT3(SVECTOR *verts, u16 count, ModelFT3 *tri, GroundCell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, ModelFT4 *q, GroundCell *grid);
void groundPaintGT3(SVECTOR *verts, u16 count, ModelGT3 *tri, GroundCell *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, ModelGT4 *quad, GroundCell *grid);
void commandPosition(EffectMsg *msg);
void commandWaveOn(EffectMsg *msg);
void commandWaveOff();
void commandSaramanHide();
void commandMotionRead();
void particlePinToActor(Particle *particle);
void programFrame();
void programEnd(void);
void meshDraw(Model *model, s32 ot);
void meshDrawFT3(SVECTOR *v, u16 n, FaceFT3 *f, s32 *ot);
void meshDrawFT4(SVECTOR *v, u16 n, FaceFT4 *f, s32 *ot);
void meshDrawGT3(SVECTOR *v, u16 n, FaceGT3 *f, s32 *ot);
void meshDrawGT4(SVECTOR *v, u16 n, FaceGT4 *f, s32 *ot);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case EFC_POSITION:
        commandPosition(msg);
        break;
    case EFC_WAVE_ON:
        commandWaveOn(msg);
        break;
    case EFC_WAVE_OFF:
        commandWaveOff(msg);
        break;
    case EFC_MOTION_READ:
        commandMotionRead(msg);
        break;
    case EFC_SARAMAN_HIDE:
        commandSaramanHide(msg);
        break;
    case 0:
        programStart();
        break;
    case 1:
        programFrame(msg);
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

/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C are
 * drawn by their handlers with the object's work area and ctx->+8. */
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
void groundPaintVertex(s32 cx, s32 cz, SVECTOR *vert, GroundCell *cell, u8 *uv_out, CVECTOR *c) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z;
    u8 u, v;
    u16 v2;
    s32 mode = gPaintMode;

    cx <<= 10;
    cz <<= 10;
    x = vert->vx - cx;
    z = cz - vert->vz;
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
    u0 = (((cell->uv2[0] - cell->uv0[0]) * dy) >> 12) + cell->uv0[0];
    v0 = (((cell->uv2[1] - cell->uv0[1]) * dy) >> 12) + cell->uv0[1];
    u1 = (((cell->uv3[0] - cell->uv1[0]) * dy) >> 12) + cell->uv1[0];
    v1 = (((cell->uv3[1] - cell->uv1[1]) * dy) >> 12) + cell->uv1[1];
    r0 = (((cell->c[2].r - cell->c[0].r) * dy) >> 12) + cell->c[0].r;
    g0 = (((cell->c[2].g - cell->c[0].g) * dy) >> 12) + cell->c[0].g;
    b0 = (((cell->c[2].b - cell->c[0].b) * dy) >> 12) + cell->c[0].b;
    r1 = (((cell->c[3].r - cell->c[1].r) * dy) >> 12) + cell->c[1].r;
    g1 = (((cell->c[3].g - cell->c[1].g) * dy) >> 12) + cell->c[1].g;
    b1 = (((cell->c[3].b - cell->c[1].b) * dy) >> 12) + cell->c[1].b;
    switch (mode) {
    case 1:
        c->r = (((r1 - r0) * dx) >> 12) + r0;
        c->g = (((g1 - g0) * dx) >> 12) + g0;
        c->b = (((b1 - b0) * dx) >> 12) + b0;
        break;
    case 2:
        if (c->r == 0x80 && c->g == 0x80 && c->b == 0x80) {
            c->r = (((r1 - r0) * dx) >> 12) + r0;
            c->g = (((g1 - g0) * dx) >> 12) + g0;
            c->b = (((b1 - b0) * dx) >> 12) + b0;
        }
        break;
    }
    u = (((u1 - u0) * dx) >> 12) + u0;
    v = (((v1 - v0) * dx) >> 12) + v0;
    v2 = v;
    v2 <<= 8;
    v2 |= u;
    *(u16 *)uv_out = v2;
}

/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void groundPaintFT3(SVECTOR *verts, u16 count, ModelFT3 *tri, GroundCell *grid) {
    SVECTOR v[3];
    u8 unused[0x30];
    s32 ox = gPaintX;
    s32 oz = gPaintZ;
    s32 cx, cz;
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
        v[0].vx += ox;
        v[0].vz += oz;
        v[1].vx += ox;
        v[1].vz += oz;
        v[2].vx += ox;
        v[2].vz += oz;
        cx = (v[0].vx + v[1].vx + v[2].vx) / 3072;
        cz = (v[0].vz + v[1].vz + v[2].vz) / 3072;
        cell = &grid[cx + -cz * 10];
        groundPaintVertex(cx, cz, &v[0], cell, tri->uv0, &tri->c);
        groundPaintVertex(cx, cz, &v[1], cell, tri->uv1, &tri->c);
        groundPaintVertex(cx, cz, &v[2], cell, tri->uv2, &tri->c);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

/* Draw `count` quads: fetch the four vertices, shift them by the global offsets, find the grid
 * cell of their centre and draw each corner against that cell. */
void groundPaintFT4(SVECTOR *verts, u16 count, ModelFT4 *q, GroundCell *grid) {
    SVECTOR v[4];
    u8 unused[48];
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    GroundCell *cell;
    s32 n;

    ox = gPaintX;
    oz = gPaintZ;
    for (n = count; n != 0; n--, q++) {
        v[0] = verts[q->i[0]];
        v[1] = verts[q->i[1]];
        v[2] = verts[q->i[2]];
        v[3] = verts[q->i[3]];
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
        cell = &grid[cx + -cz * 10];
        groundPaintVertex(cx, cz, &v[0], cell, q->uv0, &q->c);
        groundPaintVertex(cx, cz, &v[1], cell, q->uv1, &q->c);
        groundPaintVertex(cx, cz, &v[2], cell, q->uv2, &q->c);
        groundPaintVertex(cx, cz, &v[3], cell, q->uv3, &q->c);
        q->clut = cell->clut;
        q->tpage = cell->tpage;
    }
}

/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let groundPaintVertex fit each vertex to that cell. */
void groundPaintGT3(SVECTOR *verts, u16 count, ModelGT3 *tri, GroundCell *grid) {
    s32 ox = gPaintX;
    s32 oz = gPaintZ;
    SVECTOR v[3];
    u8 unused[48];
    s32 cx, cz;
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
        v[0].vx += ox;
        v[0].vz += oz;
        v[1].vx += ox;
        v[1].vz += oz;
        v[2].vx += ox;
        v[2].vz += oz;
        cx = (v[0].vx + v[1].vx + v[2].vx) / 3072;
        cz = (v[0].vz + v[1].vz + v[2].vz) / 3072;
        cell = &grid[cx + -cz * 10];
        groundPaintVertex(cx, cz, &v[0], cell, tri->uv0, &tri->c[0]);
        groundPaintVertex(cx, cz, &v[1], cell, tri->uv1, &tri->c[1]);
        groundPaintVertex(cx, cz, &v[2], cell, tri->uv2, &tri->c[2]);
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
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    GroundCell *cell;

    ox = gPaintX;
    oz = gPaintZ;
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
        cell = &grid[cx + -cz * 10];
        groundPaintVertex(cx, cz, &v0, cell, quad->uv0, &quad->c[0]);
        groundPaintVertex(cx, cz, &v1, cell, quad->uv1, &quad->c[1]);
        groundPaintVertex(cx, cz, &v2, cell, quad->uv2, &quad->c[2]);
        groundPaintVertex(cx, cz, &v3, cell, quad->uv3, &quad->c[3]);
        n--;
        quad->clut = cell->clut;
        quad->tpage = cell->tpage;
        quad++;
    }
}

/* Start: take the last of the party out of the memory, find Saraman, the ground and its 18 pieces, and load the
 * sounds. */
void programStart(void) {
    s32 pad[6];
    Resource *res;
    s32 i, c, d, h;

    gEffectTime = 0;
    partyTakeAway(1);
    res = 0;
    while ((res = resourceFindNext(res, 0x13, 0)) != 0) {
        gGround = resourceData(res);
        gGround->flags = 0;
    }
    while ((res = resourceFindNext(res, 0x14, 0x61726173)) != 0) {
        gSaraman = resourceData(res);
        gSaraman->pos.vx = 0;
        gSaraman->pos.vy = 0;
        gSaraman->pos.vz = 0;
        gSaraman->rot.vx = 0;
        gSaraman->rot.vy = 0;
        gSaraman->rot.vz = 0;
        actorStartMotion(gSaraman, 0, 0);
        actorSetTexture(gSaraman, 1, 0, 0x1C0, 0x100);
        actorSetClut(gSaraman, 0x100, 0xEE);
        actorMoveUvDown(gSaraman);
        gMotionNow = 0;
        gSaraman->loop = 0;
    }
    while ((gFoundResource = resourceFindNext(gFoundResource, 0xE, 0x65736162)) != 0) {
        gBaseModel = resourceData(gFoundResource);
        gBaseModel->flags = 0;
    }
    for (i = 0; i < 0x12; i++) {
        c = i / 10;
        h = (c + 0x30) << 8;
        d = ((i - c * 10 + 0x30) << 16) + 0x6D;
        while ((gFoundResource = resourceFindNext(gFoundResource, 0xE, h + d)) != 0) {
            gPieces[i] = resourceData(gFoundResource);
        }
    }
    for (i = 0; i < 4; i++) {
        while ((gFoundResource = resourceFindNext(gFoundResource, 0xE, ((i + 0x30) << 24) + 0x686168)) != 0) {
            groundPaintModel(resourceData(gFoundResource), gGround, 1, gGroundX, gGroundZ);
        }
    }
    for (i = 3; i >= 0; i--) gMotionFiles[i] = 0;
    i = 0;
    while ((gWho = lookupChar(i)) != 0) {
        actorClearFlags(gWho->actor, ACTOR_BLINKS);
        i++;
    }
    fileSetDirectory(0xB);
    gSoundFile = memAlloc(fileSize(0x2C), 0, 6);
    fileLoad(0x2C, gSoundFile, 0);
    gSoundsGiven = 0;
    actorSetFlags(gSaraman, ACTOR_HIDDEN);
    gSoundWaits = 0;
    gSaramanShown = 0;
    timelineStartByName(0x74696E69);
    toolsAddCommands(gEffectCommands);
    semaphoreUp();
}

/* Command POSITION: choose the cells of the ground where Saraman comes out, and get its 18 pieces ready. */
void commandPosition(EffectMsg *msg) {
    VECTOR v;
    s32 i = 0;
    s32 x, z;

    x = msg->h[4] * 1024;
    gHoleRect[0] = x - 0x800;
    z = msg->h[5] * 1024;
    gHoleRect[2] = x + 0x800;
    gHoleRect[1] = z + 0x800;
    gHoleRect[3] = z - 0x800;
    gGroundX = msg->h[4] * 1024;
    gGroundZ = msg->h[5] * 1024;
    v.vy = 0;
    v.vx = gGroundX;
    v.vz = gGroundZ;
    do {
        meshCenter(gPieces[i], &gPieceCenters[i]);
        gPieces[i]->depth = 0;
        gPieceTurns[i].vx = 0;
        gPieceTurns[i].vy = 0;
        gPieceTurns[i].vz = 0;
        gPieceDistances[i] = SquareRoot0(gPieceCenters[i].vx * gPieceCenters[i].vx + gPieceCenters[i].vy * gPieceCenters[i].vy + gPieceCenters[i].vz * gPieceCenters[i].vz) >> 4;
        gPieceSpeeds[i].vx = -(gPieceCenters[i].vx >> 2);
        gPieceSpeeds[i].vy = rand() % 20 + 10;
        gPieceSpeeds[i].vz = -(gPieceCenters[i].vz >> 2);
        i++;
    } while (i < 18);
    groundPaintModel(gBaseModel, gGround, 1, gGroundX, gGroundZ);
    for (i = 0; i < 18; i++) {
        groundPaintModel(gPieces[i], gGround, 1, gGroundX, gGroundZ);
    }
}

/* Command WAVE_ON: show the pieces of the ground. The rest is kept, but never used. */
void commandWaveOn(EffectMsg *msg) {
    u8 unused[16];

    gPiecesShown = 1;
    gUnusedWaveOn = 1;
    gUnusedWaveX = msg->h[4];
    gUnusedWaveY = msg->h[5];
    gUnusedWaveZ = msg->h[6];
    gUnusedWaveFrames = msg->h[7];
}

/* Command WAVE_OFF: without effect. */
void commandWaveOff() {
    gUnusedWaveOn = 0;
}

/* Command SARAMAN_HIDE: hide Saraman and the pieces of the ground. */
void commandSaramanHide() {
    actorSetFlags(gSaraman, ACTOR_HIDDEN);
    gPiecesShown = 0;
}

/* Command MOTION_READ: load the next of the three motion files. */
void commandMotionRead() {
    s32 data;
    data = (s32)memAlloc(fileSize(gMotionsLoaded + 0x2D), 0, 6);
    gMotionFiles[gMotionsLoaded] = (u8 *)data;
    fileLoad(gMotionsLoaded + 0x2D, (void *)data, 0);
    gMotionLoads = 1;
}

/* Pin the object to bone 1, 500 units above it, facing along the bone. Never used. */
void particlePinToActor(Particle *particle) {
    VECTOR v;
    SVECTOR s;
    VECTOR c = gPinPlace;
    VECTOR unused;
    SVECTOR *p;
    MATRIX *matrix;

    actorGetPoint(gSaraman, 1, (s32 *)&p, &matrix);
    s = *p;
    s.vy -= 0x1F4;
    ApplyMatrix(matrix, &s, &v);
    particle->rotY = -ratan2(matrix->m[2][2], matrix->m[2][0]) + 0x800;
    particle->flags |= 0x200000;
    particle->flags |= 0x400000;
    particle->x = (matrix->t[0] + v.vx) << 16;
    particle->y = (matrix->t[1] + v.vy) << 16;
    particle->z = (matrix->t[2] + v.vz) << 16;
    particleTask(particle);
}

/* Every frame: load the sounds and motions one after another, let Saraman play them, and draw Saraman and the pieces
 * of the ground that fly up. The sound pauses if a motion is late. */
void programFrame() {
    MATRIX m0 = gIdentity;
    MATRIX m1 = gIdentity;
    MATRIX m2;
    SVECTOR r;
    VECTOR a, b, c;
    s32 i;

    gEffectTime += gFrames;
    if (gSoundsGiven == 0 && filesWait(1) == 0 && gEffectTime > 0x50) {
        gSoundsGiven = 1;
        instrumentsLoad(gSoundFile, 1);
        memFree(gSoundFile);
        commandMotionRead(0);
    }
    if (gMotionLoads != 0 && filesWait(1) == 0) {
        if (gMotionsLoaded == 0) {
            effectScriptStart();
            semaphoreDown();
            actorClearFlags(gSaraman, ACTOR_HIDDEN);
            gSaramanShown = 1;
            gPiecesShown = 1;
        }
        gMotionLoads = 0;
        gMotionReady[gMotionsLoaded] = 1;
        gMotionsLoaded++;
    }
    if (waitScriptMotion(gSaraman, 0) != 0 && gSaramanShown != 0) {
        if (gMotionNow < 3) {
            if (gMotionReady[gMotionNow] == 0) {
                soundPause(2);
                gFrames = 0;
                gSoundWaits = 1;
            } else {
                if (gSoundWaits != 0) {
                    soundResume(2);
                    gSoundWaits = 0;
                }
                actorClearMoreMotions(gSaraman);
                actorSetMoreMotions(gSaraman, gMotionFiles[gMotionNow]);
                actorStartMotion(gSaraman, 0x80, 1);
                if (gMotionNow == 0) {
                    actorUpdateMotion(gSaraman);
                }
                actorClearFlags(gSaraman, ACTOR_HIDDEN);
                if (gMotionNow > 0) {
                    memFree(gMotionFiles[gMotionNow - 1]);
                    gMotionFiles[gMotionNow - 1] = 0;
                }
                gMotionNow++;
            }
        } else if (gMotionFiles[2] != 0) {
            actorClearMoreMotions(gSaraman);
            actorStartMotion(gSaraman, 0, 0);
            for (i = 0; i < 0x573C; i++) {
                gMotionFiles[2][i] = 1;
            }
            actorUpdateMotion(gSaraman);
            memFree(gMotionFiles[2]);
            gMotionFiles[2] = 0;
            partyLoadAgain();
        }
    }
    gSaraman->pos.vx = gGroundX << 12;
    gSaraman->pos.vz = gGroundZ << 12;
    gSaraman->rot.vy = 0x400;
    gActorCamera = gCameraMatrix;
    actorSetMotionSpeed(gSaraman, (gFrames << 22) >> 16);
    actorUpdateMotion(gSaraman);
    gParentMatrix = 0;
    actorClearFlags(gSaraman, ACTOR_SHADOW);
    actorBoneMatrices(gSaraman);
    actorWorldMatrices(gSaraman);
    if (gFogOn != 0) {
        fighterDraw(gSaraman, (u8 *)gOt);
    } else {
        actorDraw(gSaraman, gOt);
    }
    if (gPiecesShown == 1) {
        memset(&r, 0, sizeof(r));
        memset(&a, 0, sizeof(a));
        b.vx = gGroundX;
        b.vy = 0;
        b.vz = gGroundZ;
        gGround->flags = 1;
        gGround->depth = 0x64;
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        groundDrawWithHole(gGround, gOt, gHoleRect);
        gGround->flags = 1;
        gBaseModel->depth = 0x64;
        modelRotateAbout(&a, &r, &b);
        if (gFogOn != 0) {
            meshDraw(gBaseModel, (s32)(gOt + 50));
        } else {
            modelDraw(gBaseModel, gOt + 50);
        }
        for (i = 0; i < 0x12; i++) {
            c = b;
            if (gEffectTime > gPieceDistances[i]) {
                c.vy += gPieceSpeeds[i].vy * (gEffectTime - gPieceDistances[i]);
                gPieceTurns[i].vx += 0x1E;
                gPieceTurns[i].vy += 0x50;
                gPieceTurns[i].vz += 0x46;
                gPieces[i]->depth = 0x64;
            }
            modelRotateAbout(&gPieceCenters[i], &gPieceTurns[i], &c);
            if (m2.t[1] < 0x708) {
                if (gFogOn != 0) {
                    meshDraw(gPieces[i], (s32)(gOt + 50));
                } else {
                    modelDraw(gPieces[i], gOt + 50);
                }
            }
        }
    } else {
        gGround->flags = 0;
    }
}

/* End: the ground is drawn as usual again; give back the memory of the motions. */
void programEnd(void) {
    s32 file;
    s32 i;
    s32 *files;
    i = 0;
    gGround->flags = 0;
    files = (s32 *)gMotionFiles;
    do {
        file = *files;
        if (file != 0) {
            memFree((void *)file);
        }
        i += 1;
        files += 1;
    } while (i < 3);
    toolsRemoveCommands(gEffectCommands);
}

/* Draw the packet list by primitive type. */
void meshDraw(Model *model, s32 ot) {
    Primitives *s = (Primitives *)model->prims;
    SVECTOR *t = model->verts;
    s32 n = *(s32 *)s;
    s32 unused[2];

    s = (Primitives *)((s32 *)s + 1);
    while (n != 0) {
        switch (s->type) {
        case 0x24:
            meshDrawFT3(t, s->count, (FaceFT3 *)s->data, (s32 *)ot);
            break;
        case 0x2C:
            meshDrawFT4(t, s->count, (FaceFT4 *)s->data, (s32 *)ot);
            break;
        case 0x34:
            meshDrawGT3(t, s->count, (FaceGT3 *)s->data, (s32 *)ot);
            break;
        case 0x3C:
            meshDrawGT4(t, s->count, (FaceGT4 *)s->data, (s32 *)ot);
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

/* Draw the plain textured triangles of a model, with fog. */
void meshDrawFT3(SVECTOR *v, u16 n, FaceFT3 *f, s32 *ot) {
    s32 pad[18];
    s32 flg, otz, dp;
    PolyFT3 *p = (PolyFT3 *)gPacket;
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
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) continue;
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
    gPacket = (u8 *)p;
}

/* Draw the plain textured quads of a model, with fog. */
void meshDrawFT4(SVECTOR *v, u16 n, FaceFT4 *f, s32 *ot) {
    s32 pad[18];
    s32 flg, otz, dp;
    PolyFT4 *p = (PolyFT4 *)gPacket;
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
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) continue;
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
    gPacket = (u8 *)p;
}

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_stopz(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

/* Draw the shaded textured triangles of a model, with fog. */
void meshDrawGT3(SVECTOR *v, u16 n, FaceGT3 *f, s32 *ot) {
    s32 pad[18];
    s32 dp0, dp1, dp2, flg, otz;
    PolyGT3 *p = (PolyGT3 *)gPacket;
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
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) continue;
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
    gPacket = (u8 *)p;
}

/* Draw the shaded textured quads of a model, with fog. */
void meshDrawGT4(SVECTOR *v, u16 n, FaceGT4 *f, s32 *ot) {
    s32 pad[18];
    s32 dp0, dp1, dp2, flg, otz, dp3;
    PolyGT4 *p = (PolyGT4 *)gPacket;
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
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) continue;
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
    gPacket = (u8 *)p;
}
