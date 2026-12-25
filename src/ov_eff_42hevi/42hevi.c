#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_ANA = 0x100,
    EFC_NEGAPOSI = 0x101,       /* does nothing any more: screenNegativeWipe is still here, but not called */
    EFC_RELEASE = 0x102,
    EFC_PETANKO_RETURN = 0x103,
};

typedef struct {
    s16 time, duration, scaleFrom, scaleTo, x, y, z, padE;
    BattleChar *target;   /* 0x10 */
} RiseAgain;
typedef struct {
    u8 pad0[0x30];
    SVECTOR corners[4];
} GroundBox;
typedef struct {
    u8 code, pad1, who, part;
} PlaceCommand;
typedef struct {
    u8 r0, g0, b0, c0, r1, g1, b1, c1, r2, g2, b2, c2;
    u8 padC[0xA];
    u16 i2, i0, i1;
} MortarFace;
typedef struct {
    s32 prims;
    SVECTOR *verts;
    s32 normals;          /* 0x08 */
    MortarFace *faces;            /* 0x0C */
    u8 pad10[0x4];
    u16 nverts, nfaces;      /* 0x14 */
} Mortar;
typedef struct {
    s16 code, pad2;
    u16 funcLow, funcHigh;
} CallCommand;
typedef struct {
    u8 t0, t1, t2, len, r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PolyFT4;
typedef struct {
    u8 t0, t1, t2, len, r0, g0, b0, code;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
} PolyF4;
typedef struct {
    u8 t0, t1, t2, len;
    u32 code0, code1;
} TextureWindowPacket;
typedef struct {
    s16 left, duration;
} NegativeWipe;

extern RECT gHoleRect; /* part of the ground that is left out */
extern u8 gEffectCommands[];
extern Ground *gGround;
extern Mortar *gMortarModel; /* "suri": the ground bowl */
extern Mortar *gMortarModel2;
extern u16 gPaintDepth;
extern s32 gPaintX;
extern s32 gPaintZ;
extern s32 gPaintMode;
extern Particle *gRing;

void groundPaintModel(Model *model, Ground *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 cellX, s32 cellZ, SVECTOR *vert, GroundCell *cell, u8 *uv_out, CVECTOR *color);
void groundPaintFT3(SVECTOR *verts, u16 count, ModelFT3 *tri, GroundCell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, ModelFT4 *face, GroundCell *grid);
void groundPaintGT3(SVECTOR *verts, u16 count, ModelGT3 *tri, GroundCell *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, ModelGT4 *quad, GroundCell *grid);
void groundPaintByName(s32 name, s32 x, s32 z);
void particleCrushTarget(Particle *particle);
void particleCopyColor(Particle *particle);
void programStart(void);
void programFrame(void);
void screenNegativeWipe(s32 mode, EffectMsg *msg);
void screenNegativeWipeTask(NegativeWipe *wipe);
void riseAgainTask(RiseAgain *t);
void programEnd(void);

/* Effect entry: start, every frame, end and the commands of the effect's script. */
s32 programMain(s32 mode, EffectMsg *msg) {
    EffectMsg *message = msg;
    s32 res;
    MATRIX placeMatrix, placeMatrix2;
    SVECTOR v, w;
    BattleChar *targetWho, *targetWho2;
    Actor *targetActor, *targetActor2;
    RiseAgain *t;
    s32 i, j;
    Resource *n;
    Particle *particle;
    GroundBox *b;

    switch (mode) {
    case EFC_PETANKO_RETURN:
        i = 0;
        while ((targetWho = lookupTarget(i++)) != 0) {
            t = taskAllocMust(0x14, riseAgainTask);
            t->time = 0;
            t->duration = message->u[2];
            t->target = targetWho;
            targetActor = targetWho->actor;
            targetActor->flags |= 0x200;
            t->scaleFrom = targetActor->scale.vy;
            t->scaleTo = 0x1000;
            t->x = targetActor->pos.vx >> 12;
            t->y = targetActor->pos.vy >> 12;
            t->z = targetActor->pos.vz >> 12;
            riseAgainTask(t);
        }
        break;
    case EFC_RELEASE:
        charPlace(&placeMatrix2, 3, 0);
        charPlace(&placeMatrix, 4, 0);
        v.vx = 0;
        v.vy = 0;
        v.vz = 0;
        w.vx = placeMatrix.t[0];
        w.vy = placeMatrix.t[1];
        w.vz = placeMatrix.t[2];
        j = 0;
        while ((targetWho2 = lookupTarget(j++)) != 0) {
            targetActor2 = targetWho2->actor;
            targetActor2->rot.vy = 0xC00;
            targetActor2->scale.vy = 0x1000;
            targetActor2->pos.vx = targetWho2->pos.vx << 12;
            targetActor2->pos.vy = targetWho2->pos.vy << 12;
            targetActor2->pos.vz = targetWho2->pos.vz << 12;
            targetActor2->flags |= 0x200;
        }
        break;
    case EFC_NEGAPOSI:
        break;
    case EFC_ANA:
        n = resourceFind(0xA, 0x30616E61);
        if (n != 0) {
            particle = genMakeParticle(resourceData(n));
            b = resourceData(particle->res);
            particle->x += ((b->corners[0].vx - b->corners[1].vx) / 2) << 16;
            particle->z -= ((b->corners[2].vz - b->corners[3].vz) / 2) << 16;
            particle->x &= 0xFC000000;
            particle->z &= 0xFC000000;
            groundPaintByName(0x61766832, particle->x >> 16, particle->z >> 16);
            groundPaintByName(0x62766832, particle->x >> 16, particle->z >> 16);
            groundPaintByName(0x63766832, particle->x >> 16, particle->z >> 16);
        }
        break;
    case 0:
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        res = effectCommand(2, msg);
        break;
    default:
        res = effectCommand(mode, msg);
        break;
    }
    return res;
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

/* Give the model called name the look of the battle ground. */
void groundPaintByName(s32 name, s32 x, s32 z) {
    Resource *ground;
    Model *model;
    Resource *res;

    ground = resourceFind(0x13, 0);
    res = resourceFind(0xE, name);
    if (res != 0) {
        model = resourceData(res);
        groundPaintModel(model, resourceData(ground), 2, x, z);
    }
}

/* The particle presses its target flat, and dents the ground around it. */
void particleCrushTarget(Particle *particle) {
    u8 buf[0x20];
    SVECTOR v;
    VECTOR delta, b;
    PlaceCommand *command;
    Actor *actor;
    Mortar *mortar;
    SVECTOR *vert;
    s32 i, inside;
    u16 r;

    command = particleFindCommand(particle->gen->script, 0x39);
    if (command != 0) {
        actor = charPlace((MATRIX *)buf, command->who, command->part);
        if (actor != 0) {
            actor->flags &= ~0x200;
            actor->pos.vx = particle->x >> 4;
            actor->pos.vy = particle->y >> 4;
            actor->pos.vz = particle->z >> 4;
            actor->scale.vy = particle->scaleY;
        }
        v.vx = particle->x >> 16;
        v.vy = particle->y >> 16;
        v.vz = particle->z >> 16;
        r = actor->effectWidth / 6;
        mortar = gMortarModel;
        if (r > 0x800) {
            r = 0x800;
        }
        for (i = 0; i != mortar->nverts; i++) {
            vert = &mortar->verts[i];
            delta.vx = vert->vx - v.vx;
            delta.vz = vert->vz - v.vz;
            Square0(&delta, &b);
            inside = r - SquareRoot0(b.vx + b.vz);
            if (inside > 0) {
                inside = v.vy * inside / r;
                if (vert->vy < inside) {
                    vert->vy = inside;
                }
            }
        }
    }
}

/* Task of a particle that always has the color of the particle "ring". */
void particleCopyColor(Particle *particle) {
    particleTask(particle);
    particle->fineColor.v[0] = gRing->fineColor.v[0];
    particle->fineColor.v[1] = gRing->fineColor.v[1];
    particle->fineColor.v[2] = gRing->fineColor.v[2];
    *(s32 *)&particle->color = *(s32 *)&gRing->color;
}

/* Start: get the ground and the mortar ready, attach the functions of this effect to its particles and add the
 * commands. */
void programStart(void) {
    CallCommand *command;
    u32 target;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    groundPaintByName(0x69727573, 0, 0);
    groundPaintByName(0x32727573, 0, 0);
    gMortarModel = resourceData(resourceFind(0xE, 0x69727573));
    gMortarModel2 = resourceData(resourceFind(0xE, 0x32727573));
    gGround = resourceData(resourceFind(0x13, 0));
    gGround->flags |= 1;
    taskSetFunc(genMakeParticle(resourceData(resourceFind(0xA, 0x616B7579))), particleCopyColor);
    gRing = genNextParticle(0, resourceFind(0xA, 0x676E6972));
    target = (u32)particleCrushTarget;
    command = particleFindCommand((u8 *)((ParticleGen *)resourceData(resourceFind(0xA, 0x656C6F68)))->script, 0x48);
    if (command != 0) {
        command->funcLow = target;
        command->funcHigh = target >> 16;
    }
}

/* Every frame: draw the ground with a hole; the mortar gets brighter with its height. */
void programFrame(void) {
    RECT rect = gHoleRect;
    Mortar *mortar;
    MortarFace *dst, *src;
    SVECTOR *v;
    s32 i, x;

    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    groundDrawWithHole((Ground *)gGround, gOt, (s16 *)&rect);
    mortar = gMortarModel;
    dst = mortar->faces;
    src = gMortarModel2->faces;
    for (i = 0; i != mortar->nfaces; i++, dst++, src++) {
        v = &mortar->verts[dst->i0];
        x = src->r0 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        dst->r0 = x;
        x = src->g0 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        dst->g0 = x;
        x = src->b0 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        dst->b0 = x;
        v = &mortar->verts[dst->i1];
        x = src->r1 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        dst->r1 = x;
        x = src->g1 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        dst->g1 = x;
        x = src->b1 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        dst->b1 = x;
        v = &mortar->verts[dst->i2];
        x = src->r2 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        dst->r2 = x;
        x = src->g2 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        dst->g2 = x;
        x = src->b2 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        dst->b2 = x;
    }
}

/* Never used: starts screenNegativeWipeTask. */
void screenNegativeWipe(s32 mode, EffectMsg *msg) {
    NegativeWipe *wipe;

    wipe = taskAllocMust(4, screenNegativeWipeTask);
    wipe->left = msg->u[2];
    wipe->duration = msg->u[2];
}

/* As screenNegativeTask, but the negative grows down from the top of the screen. */
void screenNegativeWipeTask(NegativeWipe *wipe) {
    DISPENV env;
    RECT rect;
    u32 *ot = gOt;
    s32 i, height;

    GetDispEnv(&env);
    wipe->left -= gFrames;
    if (wipe->left < 0) {
        taskFree(wipe);
        return;
    }
    height = (wipe->duration - wipe->left) * env.disp.h / wipe->duration;
    for (i = 4; i >= 0; i--) {
        PolyFT4 *polyTex;
        PolyF4 *polyFlat;
        TextureWindowPacket *t;
        DR_MOVE *move;
        polyTex = (PolyFT4 *)gPacket;
        gPacket = (u8 *)(polyTex + 1);
        SetPolyFT4(polyTex);
        polyTex->r0 = 0x80;
        polyTex->g0 = 0x80;
        polyTex->b0 = 0x80;
        polyTex->code |= 2;
        polyTex->u0 = 0;
        polyTex->v0 = 0;
        polyTex->u1 = 0x40;
        polyTex->v1 = 0;
        polyTex->u2 = 0;
        polyTex->v2 = height;
        polyTex->u3 = 0x40;
        polyTex->v3 = height;
        polyTex->x0 = i << 6;
        polyTex->y0 = 0;
        polyTex->x1 = (i + 1) << 6;
        polyTex->y1 = 0;
        polyTex->x2 = i << 6;
        polyTex->y2 = height;
        polyTex->x3 = (i + 1) << 6;
        polyTex->y3 = height;
        polyTex->tpage = (u16)GetTPage(2, 2, 0x1C0, 0x100);
        AddPrim(ot, polyTex);
        polyFlat = (PolyF4 *)gPacket;
        gPacket = (u8 *)(polyFlat + 1);
        SetPolyF4(polyFlat);
        polyFlat->r0 = 0xFF;
        polyFlat->g0 = 0xFF;
        polyFlat->b0 = 0xFF;
        polyFlat->x0 = i << 6;
        polyFlat->y0 = 0;
        polyFlat->x1 = (i + 1) << 6;
        polyFlat->y1 = 0;
        polyFlat->x2 = i << 6;
        polyFlat->y2 = height;
        polyFlat->x3 = (i + 1) << 6;
        polyFlat->y3 = height;
        AddPrim(ot, polyFlat);
        t = (TextureWindowPacket *)gPacket;
        gPacket = (u8 *)(t + 1);
        t->len = 2;
        t->code0 = 0xE6000000;
        t->code1 = 0;
        AddPrim(ot, t);
        rect = env.disp;
        rect.w = 0x40;
        rect.x += i << 6;
        move = (DR_MOVE *)gPacket;
        gPacket = (u8 *)(move + 1);
        SetDrawMove(move, &rect, 0x1C0, env.disp.h);
        AddPrim(ot, move);
        t = (TextureWindowPacket *)gPacket;
        gPacket = (u8 *)(t + 1);
        t->len = 2;
        t->code0 = 0xE6000001;
        t->code1 = 0;
        AddPrim(ot, t);
    }
}

/* The target gets its height and place back; the dents in the ground go away. */
void riseAgainTask(RiseAgain *t) {
    SVECTOR u, v;
    s32 unused[8];
    Actor *actor;
    s16 r;
    s32 i;
    BattleChar *who;
    Mortar *mortar;
    SVECTOR *vert;

    if (gFrames != 0) {
        who = t->target;
        actor = who->actor;
        if (t->duration != 0) {
            r = t->scaleFrom + (t->scaleTo - t->scaleFrom) * t->time / t->duration;
        }
        v.vx = actor->pos.vx >> 12;
        v.vy = actor->pos.vy >> 12;
        v.vz = actor->pos.vz >> 12;
        {
            SVECTOR *fromPos = &v, *toPos = &who->pos;

            u.vx = fromPos->vx + (toPos->vx - fromPos->vx) * t->time / t->duration;
            u.vy = fromPos->vy + (toPos->vy - fromPos->vy) * t->time / t->duration;
            u.vz = fromPos->vz + (toPos->vz - fromPos->vz) * t->time / t->duration;
        }
        t->time += gFrames;
        if (t->duration < t->time) {
            u = who->pos;
            r = t->scaleTo;
            taskFree(t);
        }
        actor->scale.vy = r;
        actor->pos.vx = u.vx << 12;
        actor->pos.vy = u.vy << 12;
        actor->pos.vz = u.vz << 12;
        mortar = gMortarModel;
        for (i = 0; i != mortar->nverts; i++) {
            vert = &mortar->verts[i];
            vert->vy = vert->vy * 0x6E / 128;
        }
    }
}

/* End: the ground is drawn as usual again; the targets get their size, place and shadow back. */
void programEnd(void) {
    MATRIX b;
    MATRIX placeMatrix;
    SVECTOR zero;
    SVECTOR v;
    s32 i;
    BattleChar *target;
    Actor *actor;

    toolsRemoveCommands(gEffectCommands);
    gGround->flags &= 0xFFFE;
    taskEndAllOf(particleCopyColor);
    charPlace(&placeMatrix, 3, 0);
    charPlace(&b, 4, 0);
    zero.vx = 0;
    zero.vy = 0;
    zero.vz = 0;
    v.vx = b.t[0];
    v.vy = b.t[1];
    v.vz = b.t[2];
    i = 0;
    while ((target = lookupTarget(i++)) != 0) {
        actor = target->actor;
        actor->scale.vy = 0x1000;
        actor->pos.vx = target->pos.vx << 12;
        actor->pos.vy = target->pos.vy << 12;
        actor->pos.vz = target->pos.vz << 12;
        actor->flags |= 0x200;
    }
}
