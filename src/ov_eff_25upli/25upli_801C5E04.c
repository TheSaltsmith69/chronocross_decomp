#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_NEXT_STEP = 0x180,
};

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

extern MATRIX gIdentity;
extern u8 gEffectCommands[];
extern s32 gStepTime; /* frames in this step */
extern s32 gStep;
extern SVECTOR gHoleRect; /* part of the ground that is left out */
extern s32 gPaintDepth;
extern s32 gPaintX;
extern s32 gPaintZ;
extern s32 gPaintMode;
extern BattleChar *gWho; /* the character being worked on */
extern Ground *gGround;
extern SVECTOR gEffectPos;
extern SVECTOR gHolePlace;
extern Mesh_cent *gHoleModel;
extern Mesh_cent *gPieces[];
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
extern Mesh_cent *gRim;
void modelSetFlags(Model *, s32);
void commandNextStep(void);
void groundPiecesMake(void);

void groundPaintModel(Mesh_cent *model, Ground *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 a0, s32 a1, SVECTOR *a2, Cell *a3, u8 *a4, u8 *a5);
void groundPaintFT3(SVECTOR *verts, u16 count, Tri *tri, Cell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, Quad *q, u8 *grid);
void groundPaintGT3(SVECTOR *verts, s32 count, u8 *tri, u8 *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, u8 *quad, u8 *grid);
void meshCenter(Mesh_cent *mesh, VECTOR *out);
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

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gIdentity);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gNoDefaults);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gNameNextStep);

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
    *(u16 *)&gPaintDepth = model->depth;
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

/* Command NEXT_STEP: the next step of the pieces of the ground: shake, rise, sink, fly to the target, fall on it,
 * break. Sets the speeds for it. */
void commandNextStep(void) {
    s32 a;
    MATRIX *m;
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
            actorGetPoint(target->actor, 0, &a, &m);
            gHandGoal.vx = m->t[0] - 0x200;
            gHandGoal.vy = m->t[1] - 0x400;
            gHandGoal.vz = m->t[2] + 0x200;
            gHandPull.vx = gHandSpeed.vx = -((gEffectPos.vx - m->t[0] - 0x200) << 12) / 40;
            gHandPull.vz = gHandSpeed.vz = -((gEffectPos.vz - m->t[2] + 0x200) << 12) / 40;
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
    s32 o;
    s32 i;
    caster = lookupCaster(0);
    gWho = caster;
    if (caster) {
        s32 a;
        s32 x;
        s32 z;
        s32 k;
        s32 t;
        s32 u;
        actor = caster->actor;
        a = actor->rot.vy;
        k = rsin(a);
        t = k;
        u = rcos(a);
        k = -0x320;
        x = ((u + t) * k) >> 12;
        z = ((rcos(a) - rsin(a)) * k) >> 12;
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

#define NO_TURN { a.vx = 0; a.vy = 0; a.vz = 0; }

#define SET_PLACE(v) { p.vx = (v).vx; p.vy = (v).vy; p.vz = (v).vz; }

/* Every frame: move and draw the pieces of the ground as the step says, and the ground with a hole. */
void programFrame(void) {
    SVECTOR a;
    VECTOR p;
    SVECTOR v;
    s32 i;
    Resource *q;

    gStepTime += gFrames;
    for (i = 0; i < 4; i++) {
        ((Model *)gPieces[i])->color = gGround->color;
    }
    ((Model *)gRim)->color = gGround->color;
    switch (gStep) {
    case 0:
        for (i = 0; i < 4; i++) {
            NO_TURN
            SET_PLACE(gEffectPos)
            modelRotateAbout(&p, &a, &p);
            ((Model *)gPieces[i])->depth = 0x64;
            modelDraw(((Model **)gPieces)[i], gOt);
        }
        NO_TURN
        SET_PLACE(gEffectPos)
        modelRotateAbout(&p, &a, &p);
        gRim->depth = 0x64;
        break;
    case 1:
        a.vx = rand() % 40;
        a.vy = rand() % 40;
        a.vz = rand() % 40;
        SET_PLACE(gEffectPos)
        modelRotateAbout(&gHandCenter, &a, &p);
        for (i = 0; i < 4; i++) {
            ((Model *)gPieces[i])->depth = 0x64;
            modelDraw(((Model **)gPieces)[i], gOt);
        }
        NO_TURN
        SET_PLACE(gEffectPos)
        modelRotateAbout(&p, &a, &p);
        gRim->depth = 0x64;
        break;
    case 2:
        if (gHandSpeed.vy < 0) {
            gHandSpeed.vy += gHandBrake * gFrames;
        }
        gEffectPos.vy += gHandSpeed.vy * gFrames >> 12;
        NO_TURN
        SET_PLACE(gEffectPos)
        modelRotateAbout(&gHandCenter, &a, &p);
        for (i = 0; i < 4; i++) {
            ((Model *)gPieces[i])->depth = 0x64;
            modelDraw(((Model **)gPieces)[i], gOt);
        }
        NO_TURN
        SET_PLACE(gHolePlace)
        modelRotateAbout(&p, &a, &p);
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
        modelRotateAbout(&gHandCenter, &a, &p);
        for (i = 0; i < 4; i++) {
            ((Model *)gPieces[i])->depth = 0;
            modelDraw(((Model **)gPieces)[i], gOt);
        }
        NO_TURN
        SET_PLACE(gHolePlace)
        modelRotateAbout(&p, &a, &p);
        gRim->depth = 0x8C;
        modelDrawFlags(0x20, (Model *)gRim, 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        break;
    case 4:
        gEffectPos.vx += gHandSpeed.vx * gFrames >> 12;
        gEffectPos.vz += gHandSpeed.vz * gFrames >> 12;
        gHandSpeed.vy += gHandPull.vy * gFrames;
        a.vx = gHandTurnSpeed.vx * gStepTime;
        a.vy = gHandTurnSpeed.vy * gStepTime;
        a.vz = gHandTurnSpeed.vz * gStepTime;
        p.vx = gEffectPos.vx;
        p.vy = gEffectPos.vy + (-(rsin(gHandSpeed.vy) * 1500) >> 12);
        p.vz = gEffectPos.vz;
        modelRotateAbout(&gHandCenter, &a, &p);
        for (i = 0; i < 4; i++) {
            ((Model *)gPieces[i])->depth = 0;
            modelDraw(((Model **)gPieces)[i], gOt);
        }
        NO_TURN
        SET_PLACE(gHolePlace)
        modelRotateAbout(&p, &a, &p);
        gRim->depth = 0x8C;
        modelDrawFlags(0x20, (Model *)gRim, 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        break;
    case 5:
        gEffectPos.vy += gHandSpeed.vy * gFrames >> 12;
        if (gEffectPos.vy > gHandGoal.vy) {
            ((void (*)())commandNextStep)(0);
        }
        gHandSpeed.vy += gHandPull.vy * gFrames;
        a.vx = gHandTurnSpeed.vx * gStepTime;
        a.vy = gHandTurnSpeed.vy * gStepTime;
        a.vz = gHandTurnSpeed.vz * gStepTime;
        SET_PLACE(gEffectPos)
        modelRotateAbout(&gHandCenter, &a, &p);
        for (i = 0; i < 4; i++) {
            ((Model *)gPieces[i])->depth = 0;
            modelDraw(((Model **)gPieces)[i], gOt);
        }
        NO_TURN
        SET_PLACE(gHolePlace)
        modelRotateAbout(&p, &a, &p);
        gRim->depth = 0x8C;
        modelDrawFlags(0x20, (Model *)gRim, 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        break;
    case 6:
        for (i = 0; i < 4; i++) {
            gPiecePlaces[i].vx += gPieceSpeeds[i].vx * gFrames >> 12;
            gPiecePlaces[i].vy += gPieceSpeeds[i].vy * gFrames >> 12;
            gPiecePlaces[i].vz += gPieceSpeeds[i].vz * gFrames >> 12;
            if (gPiecePlaces[i].vy > 0) {
                q = resourceFind(0xA, 0x306D656B);
                if (q) {
                    gPiecePlaces[i].vy = 0;
                    genSetPos(q, &gPiecePlaces[i]);
                    genMakeParticle(resourceData(q));
                }
                modelSetFlags(((Model **)gPieces)[i], 1);
            }
            gPieceSpeeds[i].vy += gFrames * 0x3000;
            a.vx = gPieceTurnSpeeds[i].vx * gStepTime;
            a.vy = gPieceTurnSpeeds[i].vy * gStepTime;
            a.vz = gPieceTurnSpeeds[i].vz * gStepTime;
            SET_PLACE(gPiecePlaces[i])
            modelRotateAbout(&gPieceCenters[i], &a, &p);
            ((Model *)gPieces[i])->depth = 0;
            modelDraw(((Model **)gPieces)[i], gOt);
        }
        NO_TURN
        SET_PLACE(gHolePlace)
        modelRotateAbout(&p, &a, &p);
        gRim->depth = 0x8C;
        modelDrawFlags(0x20, (Model *)gRim, 0, 0, gOt, 0, 0, 0, 0, 0x808080);
        break;
    }
    v.vx = gEffectPos.vx - 0x200;
    v.vz = gEffectPos.vz + 0x200;
    v.vy = gEffectPos.vy + 0x400;
    {
        Resource *q = resourceFind(0xA, 0x336D656B);

        if (q) {
            genSetPos(q, &v);
        }
    }
    {
        Resource *q = resourceFind(0xA, 0x616E6F6B);

        if (q) {
            genSetPos(q, &v);
        }
    }
    {
        Resource *q = resourceFind(0xA, 0x31306773);

        if (q) {
            genSetPos(q, &v);
        }
    }
    {
        Resource *q = resourceFind(0xA, 0x6F726F62);

        if (q) {
            genSetPos(q, &v);
        }
    }
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    groundDrawWithHole((Ground *)gGround, gOt, (s16 *)&gHoleRect);
}

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gEffectCommands);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gStepTime);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gStep);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gHoleRect);

s32 gPaintDepth RODATA = 0;

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gPaintX);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gPaintZ);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gPaintMode);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gWho);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gGround);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gEffectPos);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gHolePlace);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gHoleModel);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gPieces);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gPieceCenters);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gHandCenter);

/* End: the battle ground is drawn as usual again. */
void programEnd(void) {
    gGround->flags = 0;
}

VECTOR gHandGoal RODATA = {0};

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gHandSpeed);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gHandSpeedY);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gHandPull);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gHandPullY);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gHandTurnSpeed);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gPiecePlaces);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gUnusedPieceTurns);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gPieceSpeeds);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gPieceTurnSpeeds);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gHandBrake);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", gRim);
