#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_CRACK = 0x100,   /* s dummy, s dummy, s dummy, s dummy */
};

typedef struct {
    u16 time, wait, duration, slideEnd;
    u8 center[0x10];
    s32 x, y, z;      /* 0x18 */
    u8 pad24[0x14];
    Model *model;         /* 0x38 */
    u8 pad3C[0xC];
    s32 dustMade;         /* 0x48 */
} GroundPiece;
typedef struct {
    s16 time, wait, duration, slideEnd;
    u8 center[0x10];
    VECTOR pos;           /* 0x18 */
    s16 rotX, rotY, rotZ, pad2E; /* 0x28 */
    SVECTOR speed;        /* 0x30 */
    s32 model, number;       /* 0x38 */
    s16 colorR, colorG, colorB, pad46; /* 0x40 */
    s32 dustMade;         /* 0x48 */
} GroundPieceStart;
typedef struct {
    u16 x, y, z, w;
} FineColor;
typedef struct {
    u8 r, g, b;
} ColorBytes;
typedef struct {
    s32 next, name;
    u32 a : 7;
    u32 pointer : 1;
    u32 owner : 6;
    u32 size : 17;
    u32 ready : 1;
    s32 data[1];
} GroundFileHead;

extern MATRIX gIdentity;
extern SVECTOR gCrackSpeed;
extern SVECTOR gPieceColorStart;
extern SVECTOR gUnusedHoleRect;
extern u8 gEffectCommands[];
extern SVECTOR gPiecePlaces[];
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
extern ColorBytes gPieceColor;
void resourceMake(GroundFileHead *);
void modelFileToPointers(void *);
void modelFileToOffsets(void *);
void modelSetColor(Model *, u8 *);
void programStart(void);

void groundPaintModel(Model *model, Ground *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 cellX, s32 cellZ, SVECTOR *vert, GroundCell *cell, u8 *uv_out, CVECTOR *color);
void groundPaintFT3(SVECTOR *verts, u16 count, ModelFT3 *tri, GroundCell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, ModelFT4 *face, GroundCell *grid);
void groundPaintGT3(SVECTOR *verts, u16 count, ModelGT3 *tri, GroundCell *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, ModelGT4 *quad, GroundCell *grid);
void meshCenter(Model *mesh, s32 *out);
void modelRotateAbout(VECTOR *pos, SVECTOR *rot, VECTOR *ofs);
void groundPieceTask(GroundPiece *piece);
void groundPieceStart(s32 u, s32 mesh, SVECTOR *r, VECTOR *pos, s32 wait, s32 duration, s32 slideEnd, s32 number);
void groundCellAt(s32 x, s32 z, s32 *column, s32 *row);
void groundCellPos(s32 column, s32 row, VECTOR *pos);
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

/* Task: a piece of ground waits for its turn, then throws up dust once and is drawn in its color. */
void groundPieceTask(GroundPiece *piece) {
    SVECTOR r;
    VECTOR v;
    SVECTOR piecePos, b;

    memset(&r, 0, 8);
    memset(&v, 0, 16);
    piece->time += gFrames;
    if (piece->wait < piece->time) {
        v.vx = piece->x >> 4;
        v.vy = piece->y >> 4;
        v.vz = piece->z >> 4;
        if (piece->dustMade == 0) {
            gFoundResource = resourceFind(0xA, 0x6B6F6D73);
            if (gFoundResource != 0) {
                piecePos.vx = v.vx;
                piecePos.vy = v.vy;
                piecePos.vz = v.vz;
                genSetPos(gFoundResource, &piecePos);
                genMakeParticle(resourceData(gFoundResource));
                piece->dustMade = 1;
            }
            gFoundResource = resourceFind(0xA, ((rand() % 3 + '0') << 24) | 0x313068);
            if (gFoundResource != 0) {
                b.vx = v.vx;
                b.vy = v.vy;
                b.vz = v.vz;
                genSetPos(gFoundResource, &b);
                genMakeParticle(resourceData(gFoundResource));
                piece->dustMade = 1;
            }
        }
        modelRotateAbout((VECTOR *)piece->center, &r, &v);
        piece->model->depth = 0x32;
        modelSetColor(piece->model, (u8 *)&gPieceColor);
        modelDraw(piece->model, gOt);
    }
    if (piece->time > piece->duration) {
        taskFree(piece);
    }
}

/* Start the task of a piece of ground that breaks out: how long it waits and lasts, its speed and place. */
void groundPieceStart(s32 u, s32 mesh, SVECTOR *r, VECTOR *pos, s32 wait, s32 duration, s32 slideEnd, s32 number) {
    GroundPieceStart *t = taskAlloc(0x4C, groundPieceTask);

    if (t != 0) {
        t->time = 0;
        t->wait = wait;
        t->duration = duration;
        t->slideEnd = slideEnd;
        t->model = mesh;
        meshCenter((Model *)mesh, (s32 *)t->center);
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

/* Which piece of the ground is at this place? */
void groundCellAt(s32 x, s32 z, s32 *column, s32 *row) {
    *column = (s32) (x + 0x1400) >> 9;
    *row = (s32) (z + 0x1400) >> 8;
}

/* The place of a piece of the ground. */
void groundCellPos(s32 column, s32 row, VECTOR *pos) {
    pos->vx = (s32) ((column << 9) - 0x1200);
    pos->vz = (s32) ((row << 8) - 0x1500);
}

/* Command CRACK: the ground breaks in a line of cells from the caster to the target, one piece every four frames. */
void commandCrack(EffectMsg *msg) {
    SVECTOR speed = gCrackSpeed;
    VECTOR b;
    VECTOR crackPos;
    s32 whoX, whoY, crackX, crackY;
    s32 diffX, n, dir, x, z, slope, i;

    memset(&b, 0, 16);
    gWho = lookupTarget(0);
    groundCellAt(gWho->actor->pos.vx >> 12, gWho->actor->pos.vz >> 12, &whoX, &whoY);
    gWho = lookupCaster(0);
    actorGetPointPos(gWho->actor, 8, &crackPos);
    groundCellAt(crackPos.vx, crackPos.vz, &crackX, &crackY);
    gCommandTime = 0;
    gCommandFrames = msg->h[2];
    diffX = whoX - crackX;
    n = diffX;
    if (n < 0) {
        n = crackX - whoX;
    }
    dir = 1;
    if (diffX < 0) {
        dir = -1;
    }
    x = crackX;
    z = crackY << 12;
    slope = ((whoY - crackY) << 12) / n;
    for (i = 0; i < n + 1; i++) {
        Resource *res = resourceFind(0xE, ((i + 0x30) << 16) + 0x30003062);
        if (res != 0) {
            gCrackModel = resourceData(res);
            gCrackModel->depth = 0x50;
            groundCellPos(x, z >> 12, &b);
            groundPaintModel(gCrackModel, gGround, 2, b.vx, b.vz);
            b.vx <<= 4;
            b.vz <<= 4;
            groundPieceStart(0, (s32)gCrackModel, &speed, &b, i * 4, gCommandFrames, 0, i);
        }
        x += dir;
        z += slope;
    }
    gCommandNow = 0x100;
}

/* Start: hide the usual ground, take the color of the pieces from the particles "ring" and copy one of three models 30
 * times for the pieces of the crack. */
void programStart(void) {
    SVECTOR v = gPieceColorStart;
    FineColor fineColor;
    FineColor *color;
    GroundFileHead *r, *head;
    s32 i, n, j;

    gEffectTime = 0;
    r = 0;
    while ((r = (GroundFileHead *)resourceFindNext((Resource *)r, 0x13, 0)) != 0) {
        gGround = resourceData((Resource *)r);
        gGround->flags = 0;
        gGround->depth = 100;
    }
    color = particleFindCommand((u8 *)((ParticleGen *)resourceData(resourceFind(0xA, 0x676E6972)))->script, 0x20);
    fineColor.x = color->y;
    fineColor.y = color->z;
    fineColor.z = color->w;
    gPieceColor.r = fineColor.x >> 4;
    gPieceColor.g = fineColor.y >> 4;
    gPieceColor.b = fineColor.z >> 4;
    for (i = 0; i < 30; i++) {
        r = (GroundFileHead *)resourceFind(2, ((rand() % 3 + 0x30) << 24) | 0x303062);
        n = r->size * 4;
        modelFileToOffsets(resourceData((Resource *)r));
        n += 0xC;
        head = memAlloc(n, 1, 6);
        memcpy(head, r, n);
        head->ready = 0;
        head->pointer = 0;
        head->name = 0x30003062 + ((i + 0x31) << 16);
        head->next = 0;
        modelFileToPointers(head->data);
        resourceAdd((Resource *)head, 0);
        resourceMake(head);
        modelFileToPointers(resourceData((Resource *)r));
    }
    for (j = 0; j < 6; j++) {
        groundPaintModel(resourceData(resourceFind(0xE, ((j + 0x30) << 24) + 0x303068)), gGround, 2, gPiecePlaces[j].vx, gPiecePlaces[j].vz);
    }
    gWho = lookupCaster(0);
    gCasterActor = gWho->actor;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    gCommandNow = 0;
    gWho = lookupCaster(0);
    gWho->motion = 0x80;
    scriptStart(gWho->actor, 0x80, gWho->partner);
}

/* Every frame: only the time of the command goes on. */
void programFrame(void) {
    SVECTOR v;
    v = gUnusedHoleRect;
    gEffectTime += gFrames;
    if (gCommandNow == 0x100) {
        gCommandTime += gFrames;
        if (gCommandFrames < gCommandTime) {
            gCommandNow = 0;
        }
    }
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
