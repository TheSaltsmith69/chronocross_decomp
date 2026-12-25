#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_NEXT_STEP = 0x180,
};


extern MATRIX gIdentity;
extern u8 gEffectCommands[];
extern s32 gStepTime; /* frames in this step */
extern s32 gStep;
extern SVECTOR gHoleRect; /* part of the ground that is left out */
extern u16 gPaintDepth;
extern s32 gPaintX;
extern s32 gPaintZ;
extern s32 gPaintMode;
extern BattleChar *gWho; /* the character being worked on */
extern Ground *gGround;
extern SVECTOR gEffectPos;
extern SVECTOR gHolePlace;
extern Model *gHoleModel;
extern Model *gPieces[];
extern VECTOR gPieceCenters[];
extern VECTOR gHandCenter;
extern VECTOR gHandGoal;
extern VECTOR gHandSpeed;
extern VECTOR gHandPull;
extern VECTOR gHandTurnSpeed;
extern SVECTOR gPiecePlaces[];
extern SVECTOR gUnusedPieceTurns[];
extern VECTOR gPieceSpeeds[];
extern SVECTOR gPieceTurnSpeeds[];
extern s32 gHandBrake;
extern Model *gRim;
void modelSetFlags(Model *, s32);
void commandNextStep(void);
void groundPiecesMake(void);

void groundPaintModel(Model *model, Ground *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 cellX, s32 cellZ, SVECTOR *vert, GroundCell *cell, u8 *uv_out, CVECTOR *color);
void groundPaintFT3(SVECTOR *verts, u16 count, ModelFT3 *tri, GroundCell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, ModelFT4 *face, GroundCell *grid);
void groundPaintGT3(SVECTOR *verts, u16 count, ModelGT3 *tri, GroundCell *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, ModelGT4 *quad, GroundCell *grid);
void meshCenter(Model *mesh, VECTOR *out);
void modelRotateAbout(VECTOR *pos, SVECTOR *rot, VECTOR *ofs);
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_NEXT_STEP runs the effect, others go to the default
 * handler. Modes 0, 1 and EFC_NEXT_STEP return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case EFC_NEXT_STEP:
        ((void (*)())commandNextStep)((s32)msg);
        break;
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

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gIdentity);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gNoDefaults);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gNameNextStep);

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

/* Command NEXT_STEP: the next step of the pieces of the ground: shake, rise, sink, fly to the target, fall on it,
 * break. Sets the speeds for it. */
void commandNextStep(void) {
    s32 bonePoint;
    MATRIX *matrix;
    BattleChar *target;
    s32 i, t, r;

    t = gStep;
    gStep = t + 1;
    switch (t) {
    case 1:
        gHandSpeed.vx = gHandSpeed.vz = 0;
        gHandSpeed.vy = 0xFFF38000;
        gHandBrake = 0x7000;
        break;
    case 2:
        gHandSpeed.vx = gHandSpeed.vz = 0;
        gHandSpeed.vy = 0xA000;
        break;
    case 3:
        target = lookupTarget(0);
        gWho = target;
        if (target != 0) {
            actorGetPoint(target->actor, 0, &bonePoint, &matrix);
            gHandGoal.vx = matrix->t[0] - 0x200;
            gHandGoal.vy = matrix->t[1] - 0x400;
            gHandGoal.vz = matrix->t[2] + 0x200;
            gHandPull.vx = gHandSpeed.vx = -((gEffectPos.vx - matrix->t[0] - 0x200) << 12) / 40;
            gHandPull.vz = gHandSpeed.vz = -((gEffectPos.vz - matrix->t[2] + 0x200) << 12) / 40;
            gHandPull.vy = 0x39;
            gHandPull.vx >>= 3;
            gHandTurnSpeed.vx = 0;
            gHandTurnSpeed.vy = 0;
            gHandTurnSpeed.vz = 0;
            gHandSpeed.vy = 0xB00;
            gHandPull.vz >>= 3;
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
        for (i = 0; i < 4; i++) {
            gPiecePlaces[i] = gEffectPos;
            gUnusedPieceTurns[i].vx = 0;
            gUnusedPieceTurns[i].vy = 0;
            gUnusedPieceTurns[i].vz = 0;
            gPieceSpeeds[i].vy = 0;
            gPieceSpeeds[i].vx = (gPieceCenters[i].vx + 0x200) << 7;
            gPieceSpeeds[i].vz = (gPieceCenters[i].vz - 0x200) << 7;
            gPieceTurnSpeeds[i].vx = rand() % 20 - 10;
            gPieceTurnSpeeds[i].vy = rand() % 30 - 15;
            gPieceTurnSpeeds[i].vz = rand() % 30 - 15;
        }
        genStart(resourceFind(0xA, 0x6D656B68));
        genStart(resourceFind(0xA, 0x6B617262));
        genStart(resourceFind(0xA, 0x7467696C));
        break;
    }
    gStepTime = 0;
}

const s32 jtbl_801C8588_pad = 0;

/* Find the pieces of the ground that break out and give them the look of the battle ground. */
void groundPiecesMake(void) {
    Resource *res = 0;
    Actor *actor;
    BattleChar *caster;
    s32 i;
    caster = lookupCaster(0);
    gWho = caster;
    if (caster) {
        s32 viewAngle;
        s32 x;
        s32 z;
        s32 k;
        s32 t;
        s32 u;
        actor = caster->actor;
        viewAngle = actor->rot.vy;
        k = rsin(viewAngle);
        t = k;
        u = rcos(viewAngle);
        k = -0x320;
        x = ((u + t) * k) >> 12;
        z = ((rcos(viewAngle) - rsin(viewAngle)) * k) >> 12;
        gEffectPos.vx = x + (actor->pos.vx >> 12);
        gEffectPos.vy = actor->pos.vy >> 12;
        gEffectPos.vz = z + (actor->pos.vz >> 12);
        gEffectPos.vx = (gEffectPos.vx >> 10) << 10;
        gEffectPos.vz = (gEffectPos.vz >> 10) << 10;
        gEffectPos.vx = 0;
        gEffectPos.vy = 0;
        gEffectPos.vx = 0x400;
        gHolePlace = gEffectPos;
    }
    while ((res = resourceFindNext(res, 0x13, 0)) != 0) {
        gGround = resourceData(res);
        gGround->flags = 1;
        gGround->depth = 0x64;
    }

    for (i = 0; i < 4; i++) {
        while ((res = resourceFindNext(res, 0xE, ((i + 0x31) << 8) + 0x757A0038)) != 0) {
            gPieces[i] = resourceData(res);
            groundPaintModel(gPieces[i], gGround, 2, gEffectPos.vx, gEffectPos.vz);
            meshCenter(gPieces[i], &gPieceCenters[i]);
        }

    }

    while ((res = resourceFindNext(res, 0xE, 0x757A3538)) != 0) {
        gRim = resourceData(res);
        groundPaintModel(gRim, gGround, 2, gEffectPos.vx, gEffectPos.vz);
    }

    while ((res = resourceFindNext(res, 0xE, 0x33686168)) != 0) {
        gHoleModel = resourceData(res);
        groundPaintModel(gHoleModel, gGround, 1, gEffectPos.vx, gEffectPos.vz);
    }

    res = resourceFind(0xA, 0x30303531);
    if (res) {
        genSetPos(res, &gEffectPos);
    }
    res = resourceFind(0xA, 0x30303631);
    if (res) {
        genSetPos(res, &gEffectPos);
    }
    gHandCenter.vx = -0x200;
    gHandCenter.vy = 0x400;
    gHandCenter.vz = 0x200;
    gHoleRect.vx = gEffectPos.vx - 0x400;
    gHoleRect.vz = gEffectPos.vx;
    gHoleRect.vy = gEffectPos.vz + 0x400;
    gHoleRect.pad = gEffectPos.vz;
}

/* Start: get the pieces of the ground ready, add the commands and start the script. */
void programStart(void) {
    gStepTime = 0;
    gStep = 0;
    gHandBrake = 0;
    gEffectPos.vx = 0;
    gEffectPos.vy = 0;
    gEffectPos.vz = 0;
    groundPiecesMake();
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

#define NO_TURN { turn.vx = 0; turn.vy = 0; turn.vz = 0; }

#define SET_PLACE(v) { pos.vx = (v).vx; pos.vy = (v).vy; pos.vz = (v).vz; }

/* Every frame: move and draw the pieces of the ground as the step says, and the ground with a hole. */
void programFrame(void) {
    SVECTOR turn;
    VECTOR pos;
    SVECTOR v;
    s32 i;
    Resource *res;

    gStepTime += gFrames;
    for (i = 0; i < 4; i++) {
        gPieces[i]->color = gGround->color;
    }
    ((Model *)gRim)->color = gGround->color;
    switch (gStep) {
    case 0:
        for (i = 0; i < 4; i++) {
            NO_TURN
            SET_PLACE(gEffectPos)
            modelRotateAbout(&pos, &turn, &pos);
            gPieces[i]->depth = 0x64;
            modelDraw(((Model **)gPieces)[i], gOt);
        }
        NO_TURN
        SET_PLACE(gEffectPos)
        modelRotateAbout(&pos, &turn, &pos);
        gRim->depth = 0x64;
        break;
    case 1:
        turn.vx = rand() % 40;
        turn.vy = rand() % 40;
        turn.vz = rand() % 40;
        SET_PLACE(gEffectPos)
        modelRotateAbout(&gHandCenter, &turn, &pos);
        for (i = 0; i < 4; i++) {
            gPieces[i]->depth = 0x64;
            modelDraw(((Model **)gPieces)[i], gOt);
        }
        NO_TURN
        SET_PLACE(gEffectPos)
        modelRotateAbout(&pos, &turn, &pos);
        gRim->depth = 0x64;
        break;
    case 2:
        if (gHandSpeed.vy < 0) {
            gHandSpeed.vy += gHandBrake * gFrames;
        }
        gEffectPos.vy += gHandSpeed.vy * gFrames >> 12;
        NO_TURN
        SET_PLACE(gEffectPos)
        modelRotateAbout(&gHandCenter, &turn, &pos);
        for (i = 0; i < 4; i++) {
            gPieces[i]->depth = 0x64;
            modelDraw(((Model **)gPieces)[i], gOt);
        }
        NO_TURN
        SET_PLACE(gHolePlace)
        modelRotateAbout(&pos, &turn, &pos);
        gRim->depth = 0x8C;
        modelDrawFlags(0x20, (Model *)gRim, 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        break;
    case 3:
        if (gStepTime >= 0x29) {
            gStepTime = 0;
            gHandSpeed.vy = -gHandSpeed.vy;
        }
        gEffectPos.vy += gHandSpeed.vy * gFrames >> 12;
        NO_TURN
        SET_PLACE(gEffectPos)
        modelRotateAbout(&gHandCenter, &turn, &pos);
        for (i = 0; i < 4; i++) {
            gPieces[i]->depth = 0;
            modelDraw(((Model **)gPieces)[i], gOt);
        }
        NO_TURN
        SET_PLACE(gHolePlace)
        modelRotateAbout(&pos, &turn, &pos);
        gRim->depth = 0x8C;
        modelDrawFlags(0x20, (Model *)gRim, 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        break;
    case 4:
        gEffectPos.vx += gHandSpeed.vx * gFrames >> 12;
        gEffectPos.vz += gHandSpeed.vz * gFrames >> 12;
        gHandSpeed.vy += gHandPull.vy * gFrames;
        turn.vx = gHandTurnSpeed.vx * gStepTime;
        turn.vy = gHandTurnSpeed.vy * gStepTime;
        turn.vz = gHandTurnSpeed.vz * gStepTime;
        pos.vx = gEffectPos.vx;
        pos.vy = gEffectPos.vy + (-(rsin(gHandSpeed.vy) * 1500) >> 12);
        pos.vz = gEffectPos.vz;
        modelRotateAbout(&gHandCenter, &turn, &pos);
        for (i = 0; i < 4; i++) {
            gPieces[i]->depth = 0;
            modelDraw(((Model **)gPieces)[i], gOt);
        }
        NO_TURN
        SET_PLACE(gHolePlace)
        modelRotateAbout(&pos, &turn, &pos);
        gRim->depth = 0x8C;
        modelDrawFlags(0x20, (Model *)gRim, 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        break;
    case 5:
        gEffectPos.vy += gHandSpeed.vy * gFrames >> 12;
        if (gEffectPos.vy > gHandGoal.vy) {
            ((void (*)())commandNextStep)(0);
        }
        gHandSpeed.vy += gHandPull.vy * gFrames;
        turn.vx = gHandTurnSpeed.vx * gStepTime;
        turn.vy = gHandTurnSpeed.vy * gStepTime;
        turn.vz = gHandTurnSpeed.vz * gStepTime;
        SET_PLACE(gEffectPos)
        modelRotateAbout(&gHandCenter, &turn, &pos);
        for (i = 0; i < 4; i++) {
            gPieces[i]->depth = 0;
            modelDraw(((Model **)gPieces)[i], gOt);
        }
        NO_TURN
        SET_PLACE(gHolePlace)
        modelRotateAbout(&pos, &turn, &pos);
        gRim->depth = 0x8C;
        modelDrawFlags(0x20, (Model *)gRim, 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        break;
    case 6:
        for (i = 0; i < 4; i++) {
            gPiecePlaces[i].vx += gPieceSpeeds[i].vx * gFrames >> 12;
            gPiecePlaces[i].vy += gPieceSpeeds[i].vy * gFrames >> 12;
            gPiecePlaces[i].vz += gPieceSpeeds[i].vz * gFrames >> 12;
            if (gPiecePlaces[i].vy > 0) {
                res = resourceFind(0xA, 0x306D656B);
                if (res) {
                    gPiecePlaces[i].vy = 0;
                    genSetPos(res, &gPiecePlaces[i]);
                    genMakeParticle(resourceData(res));
                }
                modelSetFlags(((Model **)gPieces)[i], 1);
            }
            gPieceSpeeds[i].vy += gFrames * 0x3000;
            turn.vx = gPieceTurnSpeeds[i].vx * gStepTime;
            turn.vy = gPieceTurnSpeeds[i].vy * gStepTime;
            turn.vz = gPieceTurnSpeeds[i].vz * gStepTime;
            SET_PLACE(gPiecePlaces[i])
            modelRotateAbout(&gPieceCenters[i], &turn, &pos);
            gPieces[i]->depth = 0;
            modelDraw(((Model **)gPieces)[i], gOt);
        }
        NO_TURN
        SET_PLACE(gHolePlace)
        modelRotateAbout(&pos, &turn, &pos);
        gRim->depth = 0x8C;
        modelDrawFlags(0x20, (Model *)gRim, 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        break;
    }
    v.vx = gEffectPos.vx - 0x200;
    v.vz = gEffectPos.vz + 0x200;
    v.vy = gEffectPos.vy + 0x400;
    {
        Resource *res = resourceFind(0xA, 0x336D656B);

        if (res) {
            genSetPos(res, &v);
        }
    }
    {
        Resource *res = resourceFind(0xA, 0x616E6F6B);

        if (res) {
            genSetPos(res, &v);
        }
    }
    {
        Resource *res = resourceFind(0xA, 0x31306773);

        if (res) {
            genSetPos(res, &v);
        }
    }
    {
        Resource *res = resourceFind(0xA, 0x6F726F62);

        if (res) {
            genSetPos(res, &v);
        }
    }
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    groundDrawWithHole((Ground *)gGround, gOt, (s16 *)&gHoleRect);
}

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gEffectCommands);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gStepTime);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gStep);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gHoleRect);

u16 gPaintDepth RODATA = 0;
u16 gPaintDepth_pad RODATA = 0;

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gPaintX);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gPaintZ);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gPaintMode);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gWho);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gGround);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gEffectPos);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gHolePlace);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gHoleModel);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gPieces);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gPieceCenters);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gHandCenter);

/* End: the battle ground is drawn as usual again. */
void programEnd(void) {
    gGround->flags = 0;
}

VECTOR gHandGoal RODATA = {0};

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gHandSpeed);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gHandSpeedY);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gHandPull);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gHandPullY);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gHandTurnSpeed);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gPiecePlaces);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gUnusedPieceTurns);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gPieceSpeeds);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gPieceTurnSpeeds);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gHandBrake);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli", gRim);
