#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_CRACK = 0x100,   /* s dummy, s dummy, s dummy, s dummy */
};

typedef struct {
    u16 type, arg;
    s32 data;
} Cmd;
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
    u8 pad0[0x4];
    SVECTOR *verts;
    u8 pad8[0xC];
    u16 count;
} Mesh_cent;
typedef struct {
    u16 time, wait, duration, slideEnd;
    u8 center[0x10];
    s32 x, y, z;      /* 0x18 */
    u8 pad24[0x14];
    Model *model;         /* 0x38 */
    u8 pad3C[0xC];
    s32 dustMade;         /* 0x48 */
} Ob;
typedef struct {
    s16 time, wait, duration, slideEnd;
    u8 center[0x10];
    VECTOR pos;           /* 0x18 */
    s16 rotX, rotY, rotZ, pad2E; /* 0x28 */
    SVECTOR speed;        /* 0x30 */
    s32 model, number;       /* 0x38 */
    s16 colorR, colorG, colorB, pad46; /* 0x40 */
    s32 dustMade;         /* 0x48 */
} Tk;
typedef struct {
    u16 x, y, z, w;
} U4;
typedef struct {
    u8 r, g, b;
} C3;
typedef struct {
    s32 next, name;
    u32 a : 7;
    u32 pointer : 1;
    u32 owner : 6;
    u32 size : 17;
    u32 ready : 1;
    s32 data[1];
} Nh;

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
extern C3 gPieceColor;
void resourceMake(Nh *);
void modelFileToPointers(void *);
void modelFileToOffsets(void *);
void modelSetColor(Model *, u8 *);
void programStart(void);

void groundPaintModel(Model *model, Ground *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 a0, s32 a1, SVECTOR *a2, Cell *a3, u8 *a4, u8 *a5);
void groundPaintFT3(SVECTOR *verts, u16 count, Tri *tri, Cell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, Quad *q, u8 *grid);
void groundPaintGT3(SVECTOR *verts, s32 count, u8 *tri, u8 *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, u8 *quad, u8 *grid);
void meshCenter(Mesh_cent *mesh, s32 *out);
void modelRotateAbout(VECTOR *pos, SVECTOR *rot, VECTOR *ofs);
void groundPieceTask(Ob *p);
void groundPieceStart(s32 u, s32 a, SVECTOR *r, VECTOR *p, s32 d, s32 e, s32 f, s32 g);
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
    Cmd *c;
    SVECTOR *verts;
    s32 count;
    u8 unused[8];

    c = (Cmd *)model->prims;
    gPaintX = x;
    gPaintMode = mode;
    gPaintDepth = model->depth;
    gPaintZ = z;
    verts = model->verts;
    count = *(s32 *)c;
    c = (Cmd *)((s32 *)c + 1);
    for (; count != 0; c++, count--) {
        switch (c->type) {
        case 0x24:
            groundPaintFT3(verts, c->arg, (Tri *)c->data, (Cell *)*(s32 *)((u8 *)ground + 8));
            break;
        case 0x2C:
            groundPaintFT4(verts, c->arg, (Quad *)c->data, (u8 *)*(s32 *)((u8 *)ground + 8));
            break;
        case 0x34:
            groundPaintGT3(verts, c->arg, (u8 *)c->data, (u8 *)*(s32 *)((u8 *)ground + 8));
            break;
        case 0x3C:
            groundPaintGT4(verts, c->arg, (u8 *)c->data, (u8 *)*(s32 *)((u8 *)ground + 8));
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
void meshCenter(Mesh_cent *mesh, s32 *out) {
    s32 sum[4];
    SVECTOR *v;
    s32 i;

    memset(sum, 0, sizeof(sum));
    v = mesh->verts;
    for (i = 0; i < mesh->count; i++, v++) {
        sum[0] += v->vx;
        sum[1] += v->vy;
        sum[2] += v->vz;
    }
    sum[0] /= mesh->count;
    sum[1] /= mesh->count;
    sum[2] /= mesh->count;
    out[0] = sum[0];
    out[1] = sum[1];
    out[2] = sum[2];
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

/* Task: a piece of ground waits for its turn, then throws up dust once and is drawn in its color. */
void groundPieceTask(Ob *p) {
    SVECTOR r;
    VECTOR v;
    SVECTOR a, b;

    memset(&r, 0, 8);
    memset(&v, 0, 16);
    p->time += gFrames;
    if (p->wait < p->time) {
        v.vx = p->x >> 4;
        v.vy = p->y >> 4;
        v.vz = p->z >> 4;
        if (p->dustMade == 0) {
            gFoundResource = resourceFind(0xA, 0x6B6F6D73);
            if (gFoundResource != 0) {
                a.vx = v.vx;
                a.vy = v.vy;
                a.vz = v.vz;
                genSetPos(gFoundResource, &a);
                genMakeParticle(resourceData(gFoundResource));
                p->dustMade = 1;
            }
            gFoundResource = resourceFind(0xA, ((rand() % 3 + '0') << 24) | 0x313068);
            if (gFoundResource != 0) {
                b.vx = v.vx;
                b.vy = v.vy;
                b.vz = v.vz;
                genSetPos(gFoundResource, &b);
                genMakeParticle(resourceData(gFoundResource));
                p->dustMade = 1;
            }
        }
        modelRotateAbout((VECTOR *)p->center, &r, &v);
        p->model->depth = 0x32;
        modelSetColor(p->model, (u8 *)&gPieceColor);
        modelDraw(p->model, gOt);
    }
    if (p->time > p->duration) {
        taskFree(p);
    }
}

/* Start the task of a piece of ground that breaks out: how long it waits and lasts, its speed and place. */
void groundPieceStart(s32 u, s32 a, SVECTOR *r, VECTOR *p, s32 d, s32 e, s32 f, s32 g) {
    Tk *t = taskAlloc(0x4C, groundPieceTask);

    if (t != 0) {
        t->time = 0;
        t->wait = d;
        t->duration = e;
        t->slideEnd = f;
        t->model = a;
        meshCenter((Mesh_cent *)a, (s32 *)t->center);
        t->speed = *r;
        t->pos = *p;
        t->rotX = 0;
        t->rotY = 0;
        t->rotZ = 0;
        t->colorR = 0x800;
        t->colorG = 0x800;
        t->colorB = 0x800;
        t->number = g;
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
    SVECTOR a = gCrackSpeed;
    VECTOR b;
    VECTOR c;
    s32 x0, y0, x1, y1;
    s32 d, n, dir, x, z, st, i;

    memset(&b, 0, 16);
    gWho = lookupTarget(0);
    groundCellAt(gWho->actor->pos.vx >> 12, gWho->actor->pos.vz >> 12, &x0, &y0);
    gWho = lookupCaster(0);
    actorGetPointPos(gWho->actor, 8, &c);
    groundCellAt(c.vx, c.vz, &x1, &y1);
    gCommandTime = 0;
    gCommandFrames = msg->h[2];
    d = x0 - x1;
    n = d;
    if (n < 0) {
        n = x1 - x0;
    }
    dir = 1;
    if (d < 0) {
        dir = -1;
    }
    x = x1;
    z = y1 << 12;
    st = ((y0 - y1) << 12) / n;
    for (i = 0; i < n + 1; i++) {
        Resource *res = resourceFind(0xE, ((i + 0x30) << 16) + 0x30003062);
        if (res != 0) {
            gCrackModel = resourceData(res);
            gCrackModel->depth = 0x50;
            groundCellPos(x, z >> 12, &b);
            groundPaintModel(gCrackModel, gGround, 2, b.vx, b.vz);
            b.vx <<= 4;
            b.vz <<= 4;
            groundPieceStart(0, (s32)gCrackModel, &a, &b, i * 4, gCommandFrames, 0, i);
        }
        x += dir;
        z += st;
    }
    gCommandNow = 0x100;
}

/* Start: hide the usual ground, take the color of the pieces from the particles "ring" and copy one of three models 30
 * times for the pieces of the crack. */
void programStart(void) {
    SVECTOR v = gPieceColorStart;
    U4 c;
    U4 *e;
    Nh *r, *d;
    s32 i, n, j;

    gEffectTime = 0;
    r = 0;
    while ((r = (Nh *)resourceFindNext((Resource *)r, 0x13, 0)) != 0) {
        gGround = resourceData((Resource *)r);
        gGround->flags = 0;
        gGround->depth = 100;
    }
    e = particleFindCommand((u8 *)((ParticleGen *)resourceData(resourceFind(0xA, 0x676E6972)))->script, 0x20);
    c.x = e->y;
    c.y = e->z;
    c.z = e->w;
    gPieceColor.r = c.x >> 4;
    gPieceColor.g = c.y >> 4;
    gPieceColor.b = c.z >> 4;
    for (i = 0; i < 30; i++) {
        r = (Nh *)resourceFind(2, ((rand() % 3 + 0x30) << 24) | 0x303062);
        n = r->size * 4;
        modelFileToOffsets(resourceData((Resource *)r));
        n += 0xC;
        d = memAlloc(n, 1, 6);
        memcpy(d, r, n);
        d->ready = 0;
        d->pointer = 0;
        d->name = 0x30003062 + ((i + 0x31) << 16);
        d->next = 0;
        modelFileToPointers(d->data);
        resourceAdd((Resource *)d, 0);
        resourceMake(d);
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
