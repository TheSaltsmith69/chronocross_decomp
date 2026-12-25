#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_CRACK = 0x100,   /* s dummy, s dummy, s dummy, s dummy */
};

typedef struct {
    u16 time, wait, duration, slideEnd;
    u8 center[0x10];
    VECTOR pos;           /* 0x18 */
    u8 pad28[0x8];
    s16 speedX, speedY, speedZ, pad36; /* 0x30 */
    Model *model;         /* 0x38 */
    s32 number;           /* 0x3C */
} GroundPiece;
typedef struct {
    u16 time, wait, duration, slideEnd;
    u8 center[0x10];
    s32 x, y, z, pad24; /* 0x18 */
    SVECTOR rot;          /* 0x28 */
    SVECTOR turn;         /* 0x30 */
    Model *model;         /* 0x38 */
    s32 number;           /* 0x3C */
    s16 color[3];         /* 0x40 */
} GroundShard;
typedef struct {
    s16 time, wait, duration, slideEnd;
    u8 center[0x10];
    VECTOR pos;           /* 0x18 */
    s16 rotX, rotY, rotZ, pad2E; /* 0x28 */
    SVECTOR speed;        /* 0x30 */
    Model *model;         /* 0x38 */
    s32 number;           /* 0x3C */
    s16 colorR, colorG, colorB, pad46; /* 0x40 */
    s32 dustMade;         /* 0x48 */
} GroundPieceStart;
typedef struct {
    s32 next;
    u32 name, flags;
    s32 data;             /* 0x0C */
    s16 unused10, unused12;
    s32 unused14, unused18;
    s16 unused1C;
} GroundFileHead;

extern MATRIX gIdentity;
extern VECTOR gPieceCenter;
extern SVECTOR gShardSpeed;
extern SVECTOR gCrackSpeed;
extern SVECTOR gPieceColorStart;
extern RECT gHoleRect; /* part of the ground that is left out */
extern u8 gEffectCommands[];
extern s32 gPieceWaits[];
extern s32 gPieceSlideEnds[];
extern s32 gEffectTime;
extern s32 gCommandTime; /* its frames so far */
extern s32 gCommandNow; /* the command that is running, 0: none */
extern u16 gPaintDepth;
extern s32 gPaintX;
extern s32 gPaintZ;
extern s32 gPaintMode;
extern Actor *gCasterActor;
extern BattleChar *gWho; /* the character being worked on */
extern Ground *gGround;
extern Model *gCrackModel;
extern Resource *gFoundResource;
extern s32 gCommandFrames; /* and how many it takes */
void resourceMake(GroundFileHead *);
void modelFileToPointers(void *);
void modelFileToOffsets(void *);
void modelSetFlags(s32, s32);
void modelSetColor(s32, u8 *);
void modelSetBlend(s32, s32);
void groundPieceTask(GroundPiece *);
void groundShardTask(GroundShard *);
void programStart(void);

void groundPaintModel(Model *model, Ground *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 cellX, s32 cellZ, SVECTOR *vert, GroundCell *cell, u8 *uv_out, CVECTOR *color);
void groundPaintFT3(SVECTOR *verts, u16 count, ModelFT3 *tri, GroundCell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, ModelFT4 *face, GroundCell *grid);
void groundPaintGT3(SVECTOR *verts, u16 count, ModelGT3 *tri, GroundCell *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, ModelGT4 *quad, GroundCell *grid);
void meshCenter(Model *mesh, s32 *out);
void modelRotateAbout(VECTOR *pos, SVECTOR *rot, VECTOR *ofs);
void groundPieceStart(s32 u, Model *model, SVECTOR *r, VECTOR *pos, s32 wait, s32 duration, s32 slideEnd, s32 number);
void commandCrack(EffectMsg *msg);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_CRACK runs the effect, others go to the default
 * handler. Modes 0, 1 and EFC_CRACK return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case EFC_CRACK:
        commandCrack(msg);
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

/* Task: a piece of ground waits, slides out, and in the end breaks into five shards. */
void groundPieceTask(GroundPiece *piece) {
    SVECTOR r;
    VECTOR v;
    s32 i, frames;

    memset(&r, 0, 8);
    v = gPieceCenter;
    piece->time += gFrames;
    if (piece->wait < piece->time) {
        if (piece->time < piece->slideEnd) {
            frames = (s16)(u16)gFrames;
            piece->pos.vx += piece->speedX * frames;
            piece->pos.vy += piece->speedY * frames;
            piece->pos.vz += piece->speedZ * frames;
            piece->speedY += frames * 32;
            v.vx = piece->pos.vx >> 4;
            v.vy = piece->pos.vy >> 4;
            v.vz = piece->pos.vz >> 4;
        } else if (piece->time < piece->slideEnd + 0x14) {
            v.vx = (piece->pos.vx >> 4) + rand() % 10;
            v.vy = (piece->pos.vy >> 4) + rand() % 30;
            v.vz = (piece->pos.vz >> 4) + rand() % 10;
        } else {
            v.vx = piece->pos.vx >> 4;
            v.vy = piece->pos.vy >> 4;
            v.vz = piece->pos.vz >> 4;
        }
    } else {
        v.vx = piece->pos.vx >> 4;
        v.vy = piece->pos.vy >> 4;
        v.vz = piece->pos.vz >> 4;
    }
    modelRotateAbout((VECTOR *)piece->center, &r, &v);
    modelDraw(piece->model, gOt);
    if (piece->time > piece->duration) {
        for (i = 0; i < 5; i++) {
            SVECTOR shardSpeed = gShardSpeed;
            Model *model;
            s32 k = ((i + '0') << 24) + 0x3062;
            gFoundResource = resourceFind(0xE, ((piece->number + '0') << 16) + k);
            shardSpeed.vx = 0x18 - rand() % 48;
            shardSpeed.vy = 0xF - rand() % 30;
            shardSpeed.vz = 0x1E - rand() % 60;
            if (gFoundResource != 0) {
                model = resourceData(gFoundResource);
                groundPaintModel(model, gGround, 2, piece->pos.vx >> 4, 0);
                groundPieceStart(1, model, &shardSpeed, &piece->pos, 0, 0x78, rand() % 16, piece->number);
            }
        }
        taskFree(piece);
    }
}

/* Task: a shard flies up and turns, falls, then fades away. */
void groundShardTask(GroundShard *shard) {
    SVECTOR r = {0};
    VECTOR t = gPieceCenter;
    u8 color[4];

    r = shard->rot;
    t.vx = shard->x >> 4;
    t.vy = shard->y >> 4;
    t.vz = shard->z >> 4;
    modelRotateAbout((VECTOR *)shard->center, &r, &t);
    if (shard->time >= shard->wait) {
        if (shard->time < shard->slideEnd + 0x28) {
            if (shard->time < shard->slideEnd) {
                shard->rot.vx += shard->turn.vx * gFrames;
                shard->rot.vy += shard->turn.vy * gFrames;
                shard->rot.vz += shard->turn.vz * gFrames;
                shard->y -= gFrames * 200;
            } else {
                shard->y += gFrames * 100;
            }
            modelDraw(shard->model, gOt);
        } else {
            if (shard->color[0] > 0) shard->color[0] -= gFrames * 13;
            else shard->color[0] = 0;
            if (shard->color[1] > 0) shard->color[1] -= gFrames * 13;
            else shard->color[1] = 0;
            if (shard->color[2] > 0) shard->color[2] -= gFrames * 13;
            else shard->color[2] = 0;
            color[0] = (u16)shard->color[0] >> 4;
            color[1] = (u16)shard->color[1] >> 4;
            color[2] = (u16)shard->color[2] >> 4;
            modelSetColor((s32)shard->model, color);
            modelSetFlags((s32)shard->model, 2);
            modelSetBlend((s32)shard->model, 1);
            modelDraw(shard->model, gOt);
            modelSetColor((s32)shard->model, color);
            modelSetBlend((s32)shard->model, 2);
            modelDraw(shard->model, gOt);
        }
    }
    shard->time += gFrames;
    if (shard->duration < shard->time) taskFree(shard);
}

/* Start the task of a piece of ground that breaks out: how long it waits and lasts, its speed and place. */
void groundPieceStart(s32 u, Model *model, SVECTOR *r, VECTOR *pos, s32 wait, s32 duration, s32 slideEnd, s32 number) {
    GroundPieceStart *t;

    if (u == 0) {
        t = taskAlloc(0x4C, groundPieceTask);
    } else {
        t = taskAlloc(0x4C, groundShardTask);
    }
    if (t != 0) {
        t->time = 0;
        t->wait = wait;
        t->duration = duration;
        t->slideEnd = slideEnd;
        t->model = model;
        meshCenter(model, (s32 *)t->center);
        t->speed = *r;
        t->pos = *pos;
        t->rotX = 0;
        t->rotY = 0;
        t->rotZ = 0;
        t->colorR = 0x800;
        t->colorG = 0x800;
        t->colorB = 0x800;
        t->number = number;
        t->dustMade = 0;
    }
}

/* Command CRACK: the ground breaks in a row of eight pieces, each with its own wait. */
void commandCrack(EffectMsg *msg) {
    SVECTOR r = gCrackSpeed;
    VECTOR v;
    s32 i;

    memset(&v, 0, 16);
    gCommandTime = 0;
    gCommandFrames = msg->h[2];
    for (i = 0; i < 8; i++) {
        Resource *res;
        s32 k;
        if (i == 0) {
            k = 0x65736162;
        } else {
            k = ((i + '0') << 24) + 0x736162;
        }
        res = resourceFind(0xE, k);
         if (res != 0) {
            Model *model = resourceData(res);
            gCrackModel = model;
            model->depth = 0x50;
            groundPaintModel(model, gGround, 2, v.vx >> 4, 0);
            groundPieceStart(0, gCrackModel, &r, &v, gPieceWaits[i], gCommandFrames, gPieceSlideEnds[i], i);
            v.vx -= 0x2000;
        }
    }
    gCommandNow = 0x100;
}

/* Start: find the ground and copy the model "base" and the five models of the shards seven times each. */
void programStart(void) {
    SVECTOR v = gPieceColorStart;
    VECTOR z;
    GroundFileHead *groundFile, *copy;
    BattleChar *caster;
    s32 i, j, u;
    u32 size, t;

    gEffectTime = 0;
    groundFile = 0;
    while ((groundFile = (GroundFileHead *)resourceFindNext((Resource *)groundFile, 0x13, 0)) != 0) {
        gGround = resourceData((Resource *)groundFile);
        gGround->flags = 1;
        gGround->depth = 0x64;
    }
    memset(&z, 0, 0x10);
    groundFile = (GroundFileHead *)resourceFind(2, 0x65736162);
    {
        u32 n = ((groundFile->flags >> 14) & 0x1FFFF) * 4;
        modelFileToOffsets(resourceData((Resource *)groundFile));
        size = n + 0xC;
    }
    for (i = 0; i < 7; i++) {
        copy = memAlloc(size, 1, 6);
        memcpy(copy, groundFile, size);
        t = copy->flags & 0x7FFFFFFF;
        copy->name = ((i + 0x31) << 24) + 0x736162;
        copy->next = 0;
        t &= ~0x80;
        copy->flags = t;
        modelFileToPointers(&copy->data);
        resourceAdd((Resource *)copy, 0);
        resourceMake(copy);
    }
    modelFileToPointers(resourceData((Resource *)groundFile));
    for (j = 0; j < 5; j++) {
        groundFile = (GroundFileHead *)resourceFind(2, ((j + 0x30) << 24) + 0x303062);
        {
            u32 n = ((groundFile->flags >> 14) & 0x1FFFF) * 4;
            modelFileToOffsets(resourceData((Resource *)groundFile));
            size = n + 0xC;
        }
        u = ((j + 0x30) << 24) + 0x3062;
        for (i = 0; i < 7; i++) {
            copy = memAlloc(size, 1, 6);
            memcpy(copy, groundFile, size);
            copy->next = 0;
            copy->name = ((i + 0x31) << 16) + u;
            copy->flags = copy->flags & 0x7FFFFFFF;
            copy->flags = copy->flags & ~0x80;
            modelFileToPointers(&copy->data);
            resourceAdd((Resource *)copy, 0);
            resourceMake(copy);
        }
        modelFileToPointers(resourceData((Resource *)groundFile));
    }
    gWho = lookupCaster(0);
    gCasterActor = gWho->actor;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    gCommandNow = 0;
    gWho = caster = lookupCaster(0);
    caster->motion = 0x80;
    scriptStart(caster->actor, 0x80, caster->partner);
    semaphoreUp();
}

/* Every frame: while the command runs, draw the ground with a hole. */
void programFrame(void) {
    RECT rect = gHoleRect;

    gEffectTime += gFrames;
    if (gCommandNow == 0x100) {
        gCommandTime += gFrames;
        gGround->flags = 1;
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        groundDrawWithHole((Ground *)gGround, gOt, (s16 *)&rect);
        if (gCommandTime > gCommandFrames) {
            gCommandNow = 0;
        }
    } else {
        gGround->flags = 0;
    }
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
