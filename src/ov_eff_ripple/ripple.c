#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_RIPPLE = 0x180,       /* s WIDTH, s DEPTH */
    EFC_RIPPLE_OFF = 0x181,
    EFC_NEXT_STEP = 0x182,
};

/* The ripple effect: a ring and a hand standing on the ground, then the screen as rippling
 * water. The variables live in this overlay's .rodata, see below. */
extern MATRIX gIdentity;             /* identity */
extern MATRIX gGridMatrix;
extern u8 gEffectCommands[];
extern s32 gStepTime;                /* frames in this step */
extern s32 gStep;                /* step of the hand's movement */
extern s32 gPoseTime;
extern s32 gGridNew, gGridOld;    /* water grids: the newest, and the one before (drawn) */
extern s32 gRippleSize, gRippleStart, gRippleHeight;
extern s32 gWaterOn;                /* water is on */
extern u16 gPaintDepth;
extern s32 gPaintX, gPaintZ;    /* x and z of the model on the ground */
extern s32 gPaintMode;                /* how groundPaintVertex colors */
extern BattleChar *gWho; /* the character being worked on */
extern Ground *gGround;
extern Model *gFoundModel;
extern void *gFoundResource;
extern s16 gHoleRect[]; /* part of the ground that is left out */
extern SVECTOR gEffectPos, gWaterPlace;
extern VECTOR gHandCenter, gHandGoal;
extern VECTOR gHandSpeed, gHandPull; /* velocity and acceleration of the hand */
extern VECTOR gHandTurnSpeed;             /* its rotation speed */
extern Model *gHandPoses[3];          /* poses of the hand */
extern s32 gHandBrake;
extern Model *gRing;             /* ring */
extern s32 gWaterHeights[2][33][33];     /* water heights */
extern s32 gRippleRow, gRippleColumn;

void groundPaintModel(Model *model, Ground *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 cellX, s32 cellZ, SVECTOR *vert, GroundCell *cell, u8 *uv_out, CVECTOR *color);
void groundPaintFT3(SVECTOR *verts, u16 count, ModelFT3 *tri, GroundCell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, ModelFT4 *face, GroundCell *grid);
void groundPaintGT3(SVECTOR *verts, u16 count, ModelGT3 *tri, GroundCell *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, ModelGT4 *quad, GroundCell *grid);
void modelRotateAbout(VECTOR *pos, SVECTOR *rot, VECTOR *ofs);
void modelCopyPrims(Model *from, Model *to);
void commandNextStep(s32 arg);
void rippleCenterSet(void);
void programStart(void);
void commandRipple(void *arg);
void commandRippleOff(s32 unusedArg);
void programFrame(void);
void programEnd(void);
void rippleStep(void);
void pictureKeep(u32 *ot);
void rippleDraw(u32 *ot);
void rippleDrawGrid(s32 unused, u32 *ot);

/* Effect entry: modes 0/1 and EFC_RIPPLE-EFC_NEXT_STEP run hooks, 2 runs a hook then the default handler, others go to
 * the default handler. The hook modes return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, void *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_NEXT_STEP:
        commandNextStep((s32)msg);
        break;
    case EFC_RIPPLE:
        commandRipple(msg);
        break;
    case EFC_RIPPLE_OFF:
        commandRippleOff((s32)msg);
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

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gIdentity);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gNameNextStep);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gNameRippleOff);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gNoDefaults);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gLabelsRipple);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gTypesRipple);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gNameRipple);

/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C
 * get the ground's texture under them from their handlers. */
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
void meshCenter(Model *mesh, s32 *out) {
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
    out[0] = sum[0];
    out[1] = sum[1];
    out[2] = sum[2];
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

/* Let the second model use the polygons of the first: only its vertices are its own. */
void modelCopyPrims(Model *from, Model *to) {
    s32 unused[2];
    s32 *words = from->prims;
    s32 *b = to->prims;
    s32 n = *words++;

    b++;
    while (n != 0) {
        switch (*(u16 *)words) {
        case 0x24:
        case 0x2C:
            b[1] = words[1];
            break;
        case 0x34:
        case 0x3C:
            b[1] = words[1];
            break;
        }
        words += 2;
        n--;
        b += 2;
    }
}

/* Command NEXT_STEP: the next step of the hand: shake, rise, sink, fly to the target, fall on it. Sets the speeds for
 * it. */
void commandNextStep(s32 arg) {
    s32 k, r;
    s32 bonePoint;
    MATRIX *matrix;

    gPoseTime = 0;
    k = gStep;
    gStep = k + 1;
    switch (k) {
    case 1:
        gHandSpeed.vx = gHandSpeed.vz = 0;
        gHandSpeed.vy = -0xC8000;
        gHandBrake = 0x7000;
        break;
    case 2:
        gHandSpeed.vx = gHandSpeed.vz = 0;
        gHandSpeed.vy = 0xA000;
        break;
    case 3:
        gWho = lookupTarget(0);
        if (gWho != 0) {
            actorGetPoint(gWho->actor, 0, &bonePoint, &matrix);
            gHandGoal.vx = matrix->t[0] - 0x200;
            gHandGoal.vy = matrix->t[1] - 0x400;
            gHandGoal.vz = matrix->t[2] + 0x200;
            gHandSpeed.vx = -((gEffectPos.vx - matrix->t[0] - 0x200) << 12) / 40;
            gHandPull.vx = gHandSpeed.vx;
            gHandSpeed.vz = -((gEffectPos.vz - matrix->t[2] + 0x200) << 12) / 40;
            gHandPull.vz = gHandSpeed.vz;
            gHandPull.vy = 0x39;
            gHandPull.vx >>= 3;
            gHandTurnSpeed.vx = 0;
            gHandTurnSpeed.vy = 0;
            gHandTurnSpeed.vz = 0x19;
            gHandPull.vz >>= 3;
            gHandSpeed.vy = 0xB00;
            gEffectPos.vy += (rsin(gHandSpeed.vy) * 1500) >> 12;
        }
        break;
    case 4:
        r = rsin(gHandSpeed.vy);
        gHandSpeed.vy = 0x190000;
        gHandPull.vy = 0x258;
        gEffectPos.vy += -(r * 1500) >> 12;
        break;
    case 5:
        break;
    }
    gStepTime = 0;
}

const s32 jtbl_801C8934_pad = 0;

/* Put the effect and the water in the middle of the ground. */
void rippleCenterSet(void) {
    BattleChar *caster = lookupCaster(0);
    s32 viewAngle;
    gWho = caster;
    if (caster != 0) {
        viewAngle = caster->actor->rot.vy;
        rsin(viewAngle);
        rcos(viewAngle);
        rcos(viewAngle);
        rsin(viewAngle);
        gEffectPos.vx = 0;
        gEffectPos.vy = 0;
        gWaterPlace = gEffectPos;
    }
    gHandCenter.vx = 0;
    gHandCenter.vy = -0x800;
    gHandCenter.vz = 0;
}

/* Start: find the ground, the ring and the three shapes of the hand, with the look of the battle ground, and flat
 * water. */
void programStart(void) {
    s32 i, j, k;
    Model *model;
    Ground *u;

    gFoundResource = resourceFind(0x13, 0);
    if (gFoundResource != 0) {
        u = resourceData(gFoundResource);
        gGround = u;
        u->flags = 1;
        u->depth = 0x64;
    }
    gEffectPos.vx = 0;
    gEffectPos.vy = 0;
    gEffectPos.vz = 0;
    gFoundResource = resourceFind(0xE, 0x676E6972); /* "ring" */
    if (gFoundResource != 0) {
        gFoundModel = resourceData(gFoundResource);
        groundPaintModel(gFoundModel, gGround, 2, gEffectPos.vx, gEffectPos.vz);
        gRing = gFoundModel;
    }
    gFoundResource = resourceFind(0xE, 0x646E6168); /* "hand" */
    if (gFoundResource != 0) {
        gFoundModel = resourceData(gFoundResource);
        groundPaintModel(gFoundModel, gGround, 2, gEffectPos.vx, gEffectPos.vz);
        gFoundResource = resourceFind(0xE, 0x316E6168); /* "han1" */
        if (gFoundResource != 0) {
            model = resourceData(gFoundResource);
            modelCopyPrims(gFoundModel, model);
            gHandPoses[0] = model;
        }
        gFoundResource = resourceFind(0xE, 0x673268); /* "h2g" */
        if (gFoundResource != 0) {
            model = resourceData(gFoundResource);
            modelCopyPrims(gFoundModel, model);
            gHandPoses[1] = model;
        }
        gFoundResource = resourceFind(0xE, 0x303067); /* "g00" */
        if (gFoundResource != 0) {
            model = resourceData(gFoundResource);
            modelCopyPrims(gFoundModel, model);
            gHandPoses[2] = model;
        }
    }
    gStepTime = 0;
    gHoleRect[0] = gEffectPos.vx - 0x800;
    gHoleRect[2] = gEffectPos.vx + 0x800;
    gHoleRect[1] = gEffectPos.vz + 0x800;
    gHoleRect[3] = gEffectPos.vz - 0x800;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 33; j++) {
            for (k = 0; k < 33; k++) {
                gWaterHeights[i][j][k] = 0;
            }
        }
    }
    gStepTime = 0;
    gStep = 0;
    gHandBrake = 0;
    rippleCenterSet();
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

typedef struct { u8 pad0[8]; s16 size, height; } RippleArg;

/* Command RIPPLE: raise a square of the water to begin a wave. */
void commandRipple(void *arg) {
    s32 i, j, x, y;
    RippleArg *args = arg;

    gRippleRow = 0xC;
    gRippleColumn = 0xC;
    gRippleSize = args->size;
    gRippleHeight = args->height;
    for (i = 0; i < gRippleSize; i++) {
        for (j = 0; j < gRippleSize; j++) {
            y = gRippleRow + (i - gRippleStart);
            x = gRippleColumn + (j - gRippleStart);
            if (y >= 2 && y < 0x20 && x >= 2 && x < 0x20) {
                gWaterHeights[gGridNew][y][x] = gRippleHeight;
            }
        }
    }
    gWaterOn = 1;
}

/* Command RIPPLE_OFF: smooth the water and stop drawing it. */
void commandRippleOff(s32 unusedArg) {
    s32 grid, y, x;

    for (grid = 0; grid < 2; grid++) {
        for (y = 0; y < 33; y++) {
            for (x = 0; x < 33; x++) {
                gWaterHeights[grid][y][x] = 0;
            }
        }
    }
    gWaterOn = 0;
}

/* Every frame: move and draw the hand as the step says, the ring, the ground with a hole and the water. */
void programFrame(void) {
    SVECTOR rot;
    VECTOR v;

    gStepTime += gFrames;
    gPoseTime += gFrames;
    gRing->color = gGround->color;
    gHandPoses[0]->color = gGround->color;
    gHandPoses[1]->color = gGround->color;
    gHandPoses[2]->color = gGround->color;
    switch (gStep) {
    case 0:
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = gEffectPos.vx;
        v.vy = gEffectPos.vy;
        v.vz = gEffectPos.vz;
        modelRotateAbout(&v, &rot, &v);
        gHandPoses[0]->depth = 0x64;
        modelDraw(gHandPoses[0], gOt);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = gEffectPos.vx;
        v.vy = gEffectPos.vy;
        v.vz = gEffectPos.vz;
        modelRotateAbout(&v, &rot, &v);
        gRing->depth = 0x64;
        modelDrawFlags(0x20, gRing, 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        break;
    case 1:
        rot.vx = rand() % 40;
        rot.vy = rand() % 40;
        rot.vz = rand() % 40;
        v.vx = gEffectPos.vx;
        v.vy = gEffectPos.vy;
        v.vz = gEffectPos.vz;
        modelRotateAbout(&gHandCenter, &rot, &v);
        gHandPoses[0]->depth = 0x64;
        modelDraw(gHandPoses[0], gOt);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = gEffectPos.vx;
        v.vy = gEffectPos.vy;
        v.vz = gEffectPos.vz;
        modelRotateAbout(&v, &rot, &v);
        gRing->depth = 0x64;
        modelDrawFlags(0x20, gRing, 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        break;
    case 2:
        if (gHandSpeed.vy < 0) {
            gHandSpeed.vy += gHandBrake * gFrames;
        }
        gEffectPos.vy += (gHandSpeed.vy * gFrames) >> 12;
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = gEffectPos.vx;
        v.vy = gEffectPos.vy + 0x400;
        v.vz = gEffectPos.vz;
        modelRotateAbout(&gHandCenter, &rot, &v);
        gHandPoses[0]->depth = 0x64;
        modelDrawFlags(0x22, gHandPoses[0], gHandPoses[1], gPoseTime * 85, gOt, 0, 0, 0, 0, 0x808080);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = gWaterPlace.vx;
        v.vy = gWaterPlace.vy;
        v.vz = gWaterPlace.vz;
        modelRotateAbout(&v, &rot, &v);
        gRing->depth = 0x8C;
        modelDrawFlags(0x20, gRing, 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        break;
    case 3:
        if (gStepTime > 40) {
            gStepTime = 0;
            gHandSpeed.vy = -gHandSpeed.vy;
        }
        gEffectPos.vy += (gHandSpeed.vy * gFrames) >> 12;
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = gEffectPos.vx;
        v.vy = gEffectPos.vy + 0x400;
        v.vz = gEffectPos.vz;
        modelRotateAbout(&gHandCenter, &rot, &v);
        gHandPoses[1]->depth = 0;
        modelDrawFlags(0x22, gHandPoses[1], gHandPoses[2], gPoseTime * 80, gOt, 0, 0, 0, 0, 0x808080);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = gWaterPlace.vx;
        v.vy = gWaterPlace.vy;
        v.vz = gWaterPlace.vz;
        modelRotateAbout(&v, &rot, &v);
        gRing->depth = 0x8C;
        modelDrawFlags(0x20, gRing, 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        break;
    case 4:
        gEffectPos.vx += (gHandSpeed.vx * gFrames) >> 12;
        gEffectPos.vz += (gHandSpeed.vz * gFrames) >> 12;
        gHandSpeed.vy += gHandPull.vy * gFrames;
        rot.vx = gHandTurnSpeed.vx * gStepTime;
        rot.vy = gHandTurnSpeed.vy * gStepTime;
        rot.vz = gHandTurnSpeed.vz * gStepTime;
        v.vx = gEffectPos.vx;
        v.vy = gEffectPos.vy + (-(rsin(gHandSpeed.vy) * 1500) >> 12) + 0x400;
        v.vz = gEffectPos.vz;
        modelRotateAbout(&gHandCenter, &rot, &v);
        gHandPoses[2]->depth = 0;
        modelDrawFlags(0x20, gHandPoses[2], 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = gWaterPlace.vx;
        v.vy = gWaterPlace.vy;
        v.vz = gWaterPlace.vz;
        modelRotateAbout(&v, &rot, &v);
        gRing->depth = 0x8C;
        modelDrawFlags(0x20, gRing, 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        break;
    case 5:
        gEffectPos.vy += (gHandSpeed.vy * gFrames) >> 12;
        if (gEffectPos.vy > 0) {
            commandNextStep(0);
        }
        rot.vx = gHandTurnSpeed.vx * gStepTime;
        rot.vy = gHandTurnSpeed.vy * gStepTime;
        rot.vz = 0x400;
        v.vx = gEffectPos.vx;
        v.vy = gEffectPos.vy + 0x400;
        v.vz = gEffectPos.vz;
        modelRotateAbout(&gHandCenter, &rot, &v);
        gHandPoses[2]->depth = 0;
        modelDrawFlags(0x20, gHandPoses[2], 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = gWaterPlace.vx;
        v.vy = gWaterPlace.vy;
        v.vz = gWaterPlace.vz;
        modelRotateAbout(&v, &rot, &v);
        gRing->depth = 0x8C;
        modelDrawFlags(0x20, gRing, 0, 0, gOt, 0, 0, 0, 0, 0x808080);
    case 6:
        gEffectPos.vy = 0x400;
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0x400;
        v.vx = gEffectPos.vx;
        v.vy = gEffectPos.vy;
        v.vz = gEffectPos.vz;
        modelRotateAbout(&gHandCenter, &rot, &v);
        gHandPoses[2]->depth = 0;
        modelDrawFlags(0x20, gHandPoses[2], 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = gWaterPlace.vx;
        v.vy = gWaterPlace.vy;
        v.vz = gWaterPlace.vz;
        modelRotateAbout(&v, &rot, &v);
        gRing->depth = 0x8C;
        modelDrawFlags(0x20, gRing, 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        break;
    }
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    groundDrawWithHole(gGround, gOt, gHoleRect);
    rippleStep();
}

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gGridMatrix);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gEffectCommands);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gStepTime);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gStep);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gPoseTime);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gGridNew);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gGridOld);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gRippleSize);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gRippleStart);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gRippleHeight);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gWaterOn);

u16 gPaintDepth RODATA = 0;
u16 gPaintDepth_pad RODATA = 0;

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gPaintX);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gPaintZ);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gPaintMode);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gWho);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gGround);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gFoundModel);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gFoundResource);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gHoleRect);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gEffectPos);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gWaterPlace);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gHandCenter);

/* End: the battle ground is drawn as usual again. */
void programEnd(void) {
    gGround->flags = 0;
}

VECTOR gHandGoal RODATA = {0};

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gHandSpeed);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gHandSpeedY);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gHandPull);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gHandPullY);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gHandTurnSpeed);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gHandPoses);

/* One step of the water ripple simulation. */
void rippleStep(void) {
    s32 x, y, v;

    if (gWaterOn != 0) {
        if (gFrames != 0) {
            for (y = 1; y < 32; y++) {
                for (x = 1; x < 32; x++) {
                    v = gWaterHeights[gGridNew][y - 1][x];
                    v += gWaterHeights[gGridNew][y + 1][x];
                    v += gWaterHeights[gGridNew][y][x - 1];
                    v += gWaterHeights[gGridNew][y][x + 1];
                    v >>= 1;
                    v -= gWaterHeights[gGridOld][y][x];
                    v -= v >> 3;
                    gWaterHeights[gGridOld][y][x] = v;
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
        rippleDraw(gOt + 0x6E);
        pictureKeep(gOt + 0x69);
    }
}

/* Copy the picture of the last frame aside; the water shows it. */
void pictureKeep(u32 *ot) {
    RECT rect;
    DISPENV env;
    DR_MOVE *move;
    DR_STP *stp;
    GetDispEnv(&env);
    move = (DR_MOVE *)gPacket;
    rect = env.disp;
    gPacket = (u8 *)(move + 1);
    SetDrawMove(move, &rect, 0x1C0, 0x100);
    AddPrim(ot, move);
    stp = (DR_STP *)gPacket;
    gPacket = (u8 *)(stp + 1);
    setlen(stp, 2);
    stp->code[0] = 0xE6000001;
    stp->code[1] = 0;
    AddPrim(ot + 1, stp);
}

const s32 gHandPose1Space = 0;

const s32 gHandPose2Space = 0;

const s32 gUnused8B94 = 0;

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gHandBrake);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gRing);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple", gWaterHeights);

/* The first argument is never set: the original passes whatever is in v0. */
void rippleDraw(u32 *ot) {
    s32 unused[2];
    s32 u;

    rippleDrawGrid(u, ot);
}

s32 gRippleRow RODATA = 0;

s32 gRippleColumn RODATA = 0;
s32 gUnusedADC8[14] RODATA = {0};

/* Draws the water: the screen copy (at 0x1C0, 0x100 in VRAM) as 32x32 tiles of 10x7 pixels. Each corner
 * is moved in depth and shaded by its height in the ripple grid. */
void rippleDrawGrid(s32 unused, u32 *ot) {
    SVECTOR v[4];
    MATRIX matrix = gGridMatrix;
    POLY_GT4 *poly;
    s32 i, j, row, col, x, y, sx, sy;
    s32 w, h;

    w = 10;
    h = 7;
    matrix.t[2] = ReadGeomScreen();
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 32; j++) {
            x = j * w;
            y = i * h;
            sx = x - 160;
            sy = y - 112;
            v[0].vx = sx;
            v[0].vy = sy;
            v[1].vx = sx + w;
            v[1].vy = sy;
            v[2].vx = sx;
            v[2].vy = sy + h;
            v[3].vx = sx + w;
            v[3].vy = sy + h;
            col = j;
            row = i;
            v[0].vz = gWaterHeights[gGridOld][col][row];
            col = j + 1;
            row = i;
            v[1].vz = gWaterHeights[gGridOld][col][row];
            col = j;
            row = i + 1;
            v[2].vz = gWaterHeights[gGridOld][col][row];
            col = j + 1;
            row = i + 1;
            v[3].vz = gWaterHeights[gGridOld][col][row];
            poly = (POLY_GT4 *)gPacket;
            gPacket = (u8 *)(poly + 1);
            gte_ldv3(&v[0], &v[1], &v[2]);
            gte_rtpt();
            gte_stsxy3_gt3(poly);
            gte_ldv0(&v[3]);
            gte_rtps();
            gte_stsxy(&poly->x3);
            poly->u0 = x & 0x3F;
            poly->v0 = y;
            poly->u1 = (x & 0x3F) + w;
            poly->v1 = y;
            poly->u2 = x & 0x3F;
            poly->v2 = y + h;
            poly->u3 = (x & 0x3F) + w;
            poly->v3 = y + h;
            poly->r0 = 0x80 - ((v[0].vz << 4) >> 8);
            poly->g0 = 0x80 - ((v[0].vz << 4) >> 8);
            poly->b0 = 0x80 - ((v[0].vz << 4) >> 8);
            poly->r1 = 0x80 - ((v[1].vz << 4) >> 8);
            poly->g1 = 0x80 - ((v[1].vz << 4) >> 8);
            poly->b1 = 0x80 - ((v[1].vz << 4) >> 8);
            poly->r2 = 0x80 - ((v[2].vz << 4) >> 8);
            poly->g2 = 0x80 - ((v[2].vz << 4) >> 8);
            poly->b2 = 0x80 - ((v[2].vz << 4) >> 8);
            poly->r3 = 0x80 - ((v[3].vz << 4) >> 8);
            poly->g3 = 0x80 - ((v[3].vz << 4) >> 8);
            poly->b3 = 0x80 - ((v[3].vz << 4) >> 8);
            poly->tpage = (((x & 0xFFF0) + 0x1C0) & 0x3FF) >> 6 | 0x130;
            setlen(poly, 12);
            poly->code = 0x3C;
            AddPrim(ot + 4, poly);
        }
    }
    pictureKeep(ot + 7);
}
