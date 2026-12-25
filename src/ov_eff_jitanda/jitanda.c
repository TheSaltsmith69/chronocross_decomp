#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_RIPPLE = 0x180,   /* s DEPTH, s WIDTH */
};

typedef union {
    s32 w;
    u16 h[2];
} GroundHeight;
typedef struct {
    u16 type, arg;
    s32 data;
} Primitives;
typedef struct {
    u32 tag;
    CVECTOR c0;
    s16 x0, y0;
    u32 uv0;
    CVECTOR c1;
    s16 x1, y1;
    u32 uv1;
    CVECTOR c2;
    s16 x2, y2;
    u16 uv2, pad;
} PolyGT3;
typedef struct {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    u32 uv0, uv1;
    u16 uv2, i2, i0, i1;
} FaceGT3;
typedef struct {
    u32 tag;
    CVECTOR c0;
    s16 x0, y0;
    u32 uv0;
    CVECTOR c1;
    s16 x1, y1;
    u32 uv1;
    CVECTOR c2;
    s16 x2, y2;
    u16 uv2, p2;
    CVECTOR c3;
    s16 x3, y3;
    u16 uv3, p3;
} PolyGT4;
typedef struct {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR c3;
    u32 uv0, uv1;
    u16 uv2, uv3, i0, i1, i2, i3;
} FaceGT4;

extern u8 gFogOn;
extern s32 gDepthShift;
extern s16 gScriptSharedVars;
extern SVECTOR gHoleRect; /* part of the ground that is left out */
extern u8 gEffectCommands[];
extern s32 gEffectTime;
extern s32 gGridNew; /* which of the two grids is the newest */
extern s32 gGridOld; /* and the one before (drawn) */
extern u16 gPaintDepth;
extern s32 gPaintX;
extern s32 gPaintZ;
extern s32 gPaintMode;
extern BattleChar *gWho; /* the character being worked on */
extern Ground *gGround;
extern Model *gWavyGround;
extern s16 gRippleRow;
extern s16 gRippleColumn;
extern GroundHeight gGroundHeights[][0x15][0x15];
void DpqColor(CVECTOR *, s32, CVECTOR *);

void groundPaintModel(Model *model, Ground *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 cellX, s32 cellZ, SVECTOR *vert, GroundCell *cell, u8 *uv_out, CVECTOR *color);
void groundPaintFT3(SVECTOR *verts, u16 count, ModelFT3 *tri, GroundCell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, ModelFT4 *face, GroundCell *grid);
void groundPaintGT3(SVECTOR *verts, u16 count, ModelGT3 *tri, GroundCell *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, ModelGT4 *quad, GroundCell *grid);
void commandRipple(EffectMsg *msg);
void programStart(void);
void programFrame(void);
void programEnd(void);
void wavyGroundDraw(Model *model, u32 *ot);
void wavyGroundDrawFogGT3(SVECTOR *verts, u16 count, FaceGT3 *face, u32 *ot);
void wavyGroundDrawFogGT4(SVECTOR *verts, u16 count, FaceGT4 *face, u32 *ot);
void wavyGroundDrawGT3(SVECTOR *verts, u16 count, FaceGT3 *face, u32 *ot);
void wavyGroundDrawGT4(SVECTOR *verts, u16 count, FaceGT4 *face, u32 *ot);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_RIPPLE runs the effect, others go to the default
 * handler. Modes 0, 1 and EFC_RIPPLE return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_RIPPLE:
        commandRipple(msg);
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

/* Fill a square of the height map around the hit point. */
void commandRipple(EffectMsg *msg) {
    EffectMsg *t = msg;
    s32 n = t->h[5];
    s32 i, j, x, y;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            y = gRippleRow + i - n / 2;
            x = gRippleColumn + j - n / 2;
            if (y > 0 && y < 0x14 && x > 0 && x < 0x14) {
                gGroundHeights[gGridNew][y][x].w = t->h[4];
            }
        }
    }
}

/* Start: the wave of the ground begins where the caster stands; find the ground and the model that makes waves, all at
 * height 0, and start the scripts. */
void programStart(void) {
    Resource *res;
    s32 i, j, k;
    Actor *actor;

    gScriptSharedVars = 0;
    for (i = 0; (gWho = lookupTarget(i)) != 0; i++) {
        actorClearFlags(gWho->actor, ACTOR_SHADOW);
    }
    actor = (gWho = lookupCaster(0))->actor;
    gEffectTime = 0;
    gRippleRow = ((actor->pos.vx >> 12) + 0x1400) >> 9;
    gRippleColumn = ((actor->pos.vz >> 12) + 0x1400) >> 9;
    res = 0;
    while ((res = resourceFindNext(res, 0x13, 0)) != 0) {
        gGround = resourceData(res);
        gGround->flags = 1;
        gGround->depth = 100;
    }
    while ((res = resourceFindNext(res, 0xE, 0x316C646D)) != 0) {
        gWavyGround = resourceData(res);
        gWavyGround->depth = 100;
        groundPaintModel(gWavyGround, gGround, 1, 0, 0);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 21; j++) {
            for (k = 0; k < 21; k++) {
                gGroundHeights[i][j][k].w = 0;
            }
        }
    }
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    gWho = lookupCaster(0);
    gWho->motion = 0x80;
    scriptStart(gWho->actor, 0x80, gWho->partner);
}

/* Every frame: move the waves of the ground on and draw it; the targets go up and down with it. */
void programFrame(void) {
    SVECTOR v = gHoleRect;
    s32 i, j;

    gEffectTime += gFrames;
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    groundDrawWithHole(gGround, gOt, (s16 *)&v);
    if (gFrames != 0) {
        for (i = 1; i < 20; i++) {
            for (j = 1; j < 20; j++) {
                s32 t = gGroundHeights[gGridNew][i - 1][j].w;
                t += gGroundHeights[gGridNew][i + 1][j].w;
                t += gGroundHeights[gGridNew][i][j - 1].w;
                t += gGroundHeights[gGridNew][i][j + 1].w;
                t >>= 1;
                t -= gGroundHeights[gGridOld][i][j].w;
                t -= t >> 4;
                gGroundHeights[gGridOld][i][j].w = t;
            }
        }
        if (gGridNew == 0) {
            gGridOld = 0;
            gGridNew = 1;
        } else {
            gGridNew = 0;
            gGridOld = 1;
        }
    }
    wavyGroundDraw(gWavyGround, gOt);
    if (gScriptSharedVars == 0) {
        for (i = 0;; i++) {
            BattleChar *target = lookupTarget(i);
            Actor *actor;
            s32 x, z;
            gWho = target;
            if (target == 0) {
                break;
            }
            actor = target->actor;
            x = ((actor->pos.vx >> 12) + 0x1400) >> 9;
            z = ((actor->pos.vz >> 12) + 0x1400) >> 9;
            actor->pos.vy = gGroundHeights[gGridNew][x][z].w << 12;
        }
    }
}

/* End: the ground is drawn as usual again; the targets stand on it and have shadows. */
void programEnd(void) {
    s32 i = 0;
    Actor *actor;
    gGround->flags = 0;
    while ((gWho = lookupTarget(i)) != 0) {
        i++;
        actor = gWho->actor;
        actor->pos.vy = 0;
        actorSetFlags(actor, ACTOR_SHADOW);
    }
    toolsRemoveCommands(gEffectCommands);
}

/* Run an object's command list (a count, then 8-byte commands): types 0x34 and 0x3C go to one
 * pair of handlers or the other depending on gFogOn. */
void wavyGroundDraw(Model *model, u32 *ot) {
    Primitives *primitives;
    SVECTOR *verts;
    s32 count;
    u8 unused[8];

    primitives = (Primitives *)model->prims;
    verts = model->verts;
    if (gFogOn != 0) {
        count = *(s32 *)primitives;
        primitives = (Primitives *)((s32 *)primitives + 1);
        for (; count != 0; primitives++, count--) {
            switch (primitives->type) {
            case 0x34:
                wavyGroundDrawFogGT3(verts, primitives->arg, (FaceGT3 *)primitives->data, ot);
                break;
            case 0x3C:
                wavyGroundDrawFogGT4(verts, primitives->arg, (FaceGT4 *)primitives->data, ot);
                break;
            }
        }
    } else {
        count = *(s32 *)primitives;
        primitives = (Primitives *)((s32 *)primitives + 1);
        for (; count != 0; primitives++, count--) {
            switch (primitives->type) {
            case 0x34:
                wavyGroundDrawGT3(verts, primitives->arg, (FaceGT3 *)primitives->data, ot);
                break;
            case 0x3C:
                wavyGroundDrawGT4(verts, primitives->arg, (FaceGT4 *)primitives->data, ot);
                break;
            }
        }
    }
}

#define gte_stdp(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_avsz3() __asm__ volatile ("nop; nop; avsz3")

#define gte_stopz(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

#define gte_stotz(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")

/* Move a corner of the ground to the height of the wave there. */
#define SET_GROUND_HEIGHT(v) v.vy = gGroundHeights[gGridOld][(v.vx + 0x1400) >> 9][(v.vz + 0x1400) >> 9].h[0]

/* Draw gouraud textured triangles whose vertices follow the animated height field. */
void wavyGroundDrawFogGT3(SVECTOR *verts, u16 count, FaceGT3 *face, u32 *ot) {
    s32 unused[2];
    SVECTOR v0, v1, v2;
    s32 unused2[12];
    s32 depths[6];
    PolyGT3 *poly = (PolyGT3 *)gPacket;
    s32 n = count;

    while (n != 0) {
        v0 = verts[face->i0];
        v1 = verts[face->i1];
        v2 = verts[face->i2];
        SET_GROUND_HEIGHT(v0);
        SET_GROUND_HEIGHT(v1);
        SET_GROUND_HEIGHT(v2);
        gte_ldv0(&v0);
        gte_rtps();
        gte_stdp(&depths[0]);
        gte_ldv0(&v1);
        gte_rtps();
        gte_stdp(&depths[1]);
        gte_ldv0(&v2);
        gte_rtps();
        gte_stdp(&depths[2]);
        gte_nclip();
        gte_stopz(&depths[3]);
        if (depths[3] > 0) {
            gte_stsxy3_gt3(poly);
            gte_avsz3();
            ((u8 *)poly)[3] = 7;
            gte_stotz(&depths[3]);
            depths[3] >>= gDepthShift;
            if ((depths[3] >> (14 - gDepthShift)) == 0) {
                u32 *otEntry;

                *&poly->uv0 = *&face->uv0;
                *&poly->uv1 = *&face->uv1;
                poly->uv2 = face->uv2;
                DpqColor(&face->c0, depths[0], &poly->c0);
                DpqColor(&face->c1, depths[1], &poly->c1);
                DpqColor(&face->c2, depths[2], &poly->c2);
                ((u8 *)poly)[3] = 9;
                poly->c0.cd = 0x34;
                otEntry = &ot[depths[3]];
                AddPrim(otEntry + 200, poly);
                poly++;
            }
        }
        n--;
        face++;
    }
    gPacket = (u8 *)poly;
}

#define gte_stflg(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")

/* Draw gouraud textured quads whose vertices follow the animated height field. */
void wavyGroundDrawFogGT4(SVECTOR *verts, u16 count, FaceGT4 *face, u32 *ot) {
    SVECTOR v0, v1, v2, v3;
    s32 unused2[12];
    s32 flag, depth0, depth1, depth2, otz, depth3, unusedSlot1, unusedSlot2;
    s32 *uvWords, *b;
    PolyGT4 *poly = (PolyGT4 *)gPacket;
    u32 *otEntry;
    s32 n = count;

    while (n != 0) {
        v0 = verts[face->i0];
        v1 = verts[face->i1];
        v2 = verts[face->i2];
        v3 = verts[face->i3];
        SET_GROUND_HEIGHT(v0);
        SET_GROUND_HEIGHT(v1);
        SET_GROUND_HEIGHT(v2);
        SET_GROUND_HEIGHT(v3);
        gte_ldv0(&v0);
        gte_rtps();
        gte_stflg(&flag);
        if (!(flag & 0x80000000)) {
            gte_stdp(&depth0);
            gte_ldv0(&v1);
            gte_rtps();
            gte_stflg(&flag);
            if (!(flag & 0x80000000)) {
                gte_stdp(&depth1);
                gte_ldv0(&v2);
                gte_rtps();
                gte_stflg(&flag);
                if (!(flag & 0x80000000)) {
                    gte_stdp(&depth2);
                    *&poly->uv0 = *&face->uv0;
                    *&poly->uv1 = *&face->uv1;
                    gte_stsxy3_gt3(poly);
                    gte_avsz3();
                    *&poly->uv2 = *&face->uv2;
                    *&poly->uv3 = *&face->uv3;
                    ((u8 *)poly)[3] = 9;
                    gte_stotz(&otz);
                    otz >>= gDepthShift;
                    if ((otz >> (14 - gDepthShift)) == 0) {
                        gte_ldv0(&v3);
                        gte_rtps();
                        gte_stdp(&depth3);
                        gte_stsxy(&poly->x3);
                        *&poly->uv0 = *&face->uv0;
                        *&poly->uv1 = *&face->uv1;
                        *(u32 *)&poly->uv2 = *(u32 *)&face->uv2;
                        DpqColor(&face->c0, depth0, &poly->c0);
                        DpqColor(&face->c1, depth1, &poly->c1);
                        DpqColor(&face->c2, depth2, &poly->c2);
                        DpqColor(&face->c3, depth3, &poly->c3);
                        ((u8 *)poly)[3] = 12;
                        poly->c0.cd = 0x3C;
                        otEntry = &ot[otz];
                        AddPrim(otEntry + 200, poly);
                        poly++;
                        uvWords = &unusedSlot1; /* two unused stack slots, as in the original */
                        b = uvWords;
                        uvWords = b;
                        uvWords = &unusedSlot2;
                        b = uvWords;
                        uvWords = b;
                    }
                }
            }
        }
        n--;
        face++;
    }
    gPacket = (u8 *)poly;
}

/* Draw gouraud textured triangles whose vertices follow the animated height field. */
void wavyGroundDrawGT3(SVECTOR *verts, u16 count, FaceGT3 *face, u32 *ot) {
    s32 unused[2];
    SVECTOR v0, v1, v2;
    s32 unused2[12];
    s32 depths[6];
    PolyGT3 *poly = (PolyGT3 *)gPacket;
    s32 n = count;

    while (n != 0) {
        v0 = verts[face->i0];
        v1 = verts[face->i1];
        v2 = verts[face->i2];
        SET_GROUND_HEIGHT(v0);
        SET_GROUND_HEIGHT(v1);
        SET_GROUND_HEIGHT(v2);
        gte_ldv0(&v0);
        gte_rtps();
        gte_stdp(&depths[0]);
        gte_ldv0(&v1);
        gte_rtps();
        gte_stdp(&depths[1]);
        gte_ldv0(&v2);
        gte_rtps();
        gte_stdp(&depths[2]);
        gte_nclip();
        gte_stopz(&depths[3]);
        if (depths[3] > 0) {
            gte_stsxy3_gt3(poly);
            gte_avsz3();
            ((u8 *)poly)[3] = 7;
            gte_stotz(&depths[3]);
            depths[3] >>= gDepthShift;
            if ((depths[3] >> (14 - gDepthShift)) == 0) {
                u32 *otEntry;

                *&poly->uv0 = *&face->uv0;
                *&poly->uv1 = *&face->uv1;
                poly->uv2 = face->uv2;
                *(u32 *)&poly->c0 = *(u32 *)&face->c0;
                *(u32 *)&poly->c1 = *(u32 *)&face->c1;
                *(u32 *)&poly->c2 = *(u32 *)&face->c2;
                ((u8 *)poly)[3] = 9;
                poly->c0.cd = 0x34;
                otEntry = &ot[depths[3]];
                AddPrim(otEntry + 200, poly);
                poly++;
            }
        }
        n--;
        face++;
    }
    gPacket = (u8 *)poly;
}

/* Draw gouraud textured quads whose vertices follow the animated height field. */
void wavyGroundDrawGT4(SVECTOR *verts, u16 count, FaceGT4 *face, u32 *ot) {
    SVECTOR v0, v1, v2, v3;
    s32 unused2[12];
    s32 depths[8];
    PolyGT4 *poly = (PolyGT4 *)gPacket;
    u32 *otEntry;
    s32 n = count;

    while (n != 0) {
        v0 = verts[face->i0];
        v1 = verts[face->i1];
        v2 = verts[face->i2];
        v3 = verts[face->i3];
        SET_GROUND_HEIGHT(v0);
        SET_GROUND_HEIGHT(v1);
        SET_GROUND_HEIGHT(v2);
        SET_GROUND_HEIGHT(v3);
        gte_ldv0(&v0);
        gte_rtps();
        gte_stflg(&depths[0]);
        if (!(depths[0] & 0x80000000)) {
            gte_stdp(&depths[1]);
            gte_ldv0(&v1);
            gte_rtps();
            gte_stflg(&depths[0]);
            if (!(depths[0] & 0x80000000)) {
                gte_stdp(&depths[2]);
                gte_ldv0(&v2);
                gte_rtps();
                gte_stflg(&depths[0]);
                if (!(depths[0] & 0x80000000)) {
                    gte_stdp(&depths[3]);
                    *&poly->uv0 = *&face->uv0;
                    *&poly->uv1 = *&face->uv1;
                    gte_stsxy3_gt3(poly);
                    gte_avsz3();
                    *&poly->uv2 = *&face->uv2;
                    *&poly->uv3 = *&face->uv3;
                    ((u8 *)poly)[3] = 9;
                    gte_stotz(&depths[4]);
                    depths[4] >>= gDepthShift;
                    if ((depths[4] >> (14 - gDepthShift)) == 0) {
                            gte_ldv0(&v3);
                            gte_rtps();
                            gte_stdp(&depths[5]);
                            gte_stsxy(&poly->x3);
                            *&poly->uv0 = *&face->uv0;
                            *&poly->uv1 = *&face->uv1;
                            *(u32 *)&poly->uv2 = *(u32 *)&face->uv2;
                            *(u32 *)&poly->c0 = *(u32 *)&face->c0;
                            *(u32 *)&poly->c1 = *(u32 *)&face->c1;
                            *(u32 *)&poly->c2 = *(u32 *)&face->c2;
                            *(u32 *)&poly->c3 = *(u32 *)&face->c3;
                            ((u8 *)poly)[3] = 12;
                            poly->c0.cd = 0x3C;
                            otEntry = &ot[depths[4]];
                            AddPrim(otEntry + 200, poly);
                            poly++;
                    }
                }
            }
        }
        n--;
        face++;
    }
    gPacket = (u8 *)poly;
}
