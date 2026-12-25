#include "effect.h"

typedef struct {
    u16 type, arg;
    s32 data;
} Cmd;
typedef struct {
    Cmd *list;
    SVECTOR *work;
    u8 pad8[0xC];
    u16 count;               /* 0x14 */
    u8 pad16[0x10];
    u16 depth;                   /* 0x26 */
} Obj;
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
typedef union {
    s32 w;
    u16 h[2];
} Ht;
typedef struct {
    u8 pad0[0x2];
    s16 x, yLow, y, zLow, z;
} Ob;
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
} Gt3;
typedef struct {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    u32 uv0, uv1;
    u16 uv2, i2, i0, i1;
} Face;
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
} Gt4;
typedef struct {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR c3;
    u32 uv0, uv1;
    u16 uv2, uv3, i0, i1, i2, i3;
} Face4;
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
} Gt3_2;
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
} Gt4_2;
typedef struct {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR c3;
    u32 uv0, uv1;
    u16 uv2, uv3, i0, i1, i2, i3;
} Face4_2;

extern u8 gFogOn;
extern s32 gDepthShift;
extern SVECTOR gHoleRect; /* part of the ground that is left out */
extern s32 gEffectTime;
extern s32 gHasHit;
extern s32 gGridNew; /* which of the two grids is the newest */
extern s32 gGridOld; /* and the one before (drawn) */
extern u16 gPaintDepth;
extern s32 gPaintX;
extern s32 gPaintZ;
extern s32 gPaintMode;
extern Ground *gGround;
extern Obj *gWavyGround;
extern Resource *gFoundResource;
extern Ht gGroundHeights[][0x15][0x15];
void DpqColor(CVECTOR *, s32, CVECTOR *);

void groundPaintModel(Obj *model, Ground *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 a0, s32 a1, SVECTOR *a2, Cell *a3, u8 *a4, u8 *a5);
void groundPaintFT3(SVECTOR *verts, u16 count, Tri *tri, Cell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, Quad *q, u8 *grid);
void groundPaintGT3(SVECTOR *verts, s32 count, u8 *tri, u8 *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, u8 *quad, u8 *grid);
void programStart(void);
void particleHitGround(Ob *p);
void particlePushGround(Particle *particle);
void programFrame(void);
void programEnd(void);
void wavyGroundDraw(Obj *model, u32 *ot);
void wavyGroundDrawFogGT3(SVECTOR *verts, u16 count, Face *f, u32 *ot);
void wavyGroundDrawFogGT4(SVECTOR *verts, u16 count, Face4 *f, u32 *ot);
void wavyGroundDrawGT3(SVECTOR *verts, u16 count, Face *f, u32 *ot);
void wavyGroundDrawGT4(SVECTOR *verts, u16 count, Face4_2 *f, u32 *ot);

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
void groundPaintModel(Obj *model, Ground *ground, s32 mode, s32 x, s32 z) {
    Cmd *c;
    SVECTOR *verts;
    s32 count;
    u8 unused[8];

    c = model->list;
    gPaintX = x;
    gPaintMode = mode;
    gPaintDepth = model->depth;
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

/* Start: find the ground and the model that makes waves, all at height 0, and start the script. */
void programStart(void) {
    Resource *res;
    s32 i, j, k;

    gEffectTime = 0;
    res = 0;
    while ((res = resourceFindNext(res, 0x13, 0)) != 0) {
        gGround = resourceData(res);
        gGround->flags = 1;
        gGround->depth = 0x64;
    }
    while ((res = resourceFindNext(res, 0xE, 0x316C646D)) != 0) {
        gWavyGround = resourceData(res);
        gWavyGround->depth = 0x64;
        groundPaintModel(gWavyGround, gGround, 1, 0, 0);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 21; j++) {
            for (k = 0; k < 21; k++) {
                gGroundHeights[i][j][k].w = 0;
            }
        }
    }
    effectScriptStart();
    gHasHit = 0;
}

/* The particle, and a big wave in the ground when it lands. */
void particleHitGround(Ob *p) {
    Ob *q = p;
    SVECTOR v;
    Resource *res;

    if (q->y >= -0x2ED) {
        s32 x = (q->x + 0x1400) >> 9;
        s32 z = (q->z + 0x1400) >> 9;
        if (x > 0 && x < 20 && z > 0 && z < 20) {
            gGroundHeights[gGridNew][x][z].w = 0x800;
        }
        if (gHasHit == 0) {
            res = resourceFind(0xA, '6');
            {
                s32 a = q->x, b;
                v.vx = a;
                v.vy = 0;
                b = q->z;
                v.vz = b;
            }
            genSetPos(res, &v);
            genMakeParticle(resourceData(res));
            res = resourceFind(0xA, 0x3331);
            {
                s32 a = q->x, b;
                v.vx = a;
                v.vy = 0;
                b = q->z;
                v.vz = b;
            }
            genSetPos(res, &v);
            genStart(res);
            res = resourceFind(0xA, '3');
            {
                s32 a = q->x, b;
                v.vx = a;
                v.vy = -100;
                b = q->z;
                v.vz = b;
            }
            genSetPos(res, &v);
            genStart(res);
            gHasHit = 1;
        }
    }
    particleTask((Particle *)p);
}

/* The particle, and a small wave in the ground below it. */
void particlePushGround(Particle *particle) {
    s32 x, z;
    if (((s16 *)particle)[3] >= -0x15D) {
        x = (((s16 *)particle)[1] + 0x1400) >> 9;
        z = (((s16 *)particle)[5] + 0x1400) >> 9;
        if (x > 0 && x < 20 && z > 0 && z < 20) {
            gGroundHeights[gGridNew][x][z].w = 0x80;
        }
    }
    particleTask(particle);
}

/* Every frame: let the particles "2" and "3" hit the ground, move its waves on and draw it. */
void programFrame(void) {
    SVECTOR v = gHoleRect;
    s32 i, j;
    Particle *particle = 0;

    gEffectTime += gFrames;
    gFoundResource = resourceFind(0xA, 0x32);
    while ((particle = genNextParticle(particle, gFoundResource)) != 0) {
        taskSetFunc(particle, particleHitGround);
    }
    gFoundResource = resourceFind(0xA, 0x33);
    while ((particle = genNextParticle(particle, gFoundResource)) != 0) {
        taskSetFunc(particle, particlePushGround);
    }
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    groundDrawWithHole((Ground *)gGround, gOt, (s16 *)&v);
    if (gFrames != 0) {
        for (i = 1; i < 20; i++) {
            for (j = 1; j < 20; j++) {
                s32 t = gGroundHeights[gGridNew][i - 1][j].w;
                t += gGroundHeights[gGridNew][i + 1][j].w;
                t += gGroundHeights[gGridNew][i][j - 1].w;
                t += gGroundHeights[gGridNew][i][j + 1].w;
                t >>= 1;
                t -= gGroundHeights[gGridOld][i][j].w;
                t -= t >> 2;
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
}

/* End: the battle ground is drawn as usual again. */
void programEnd(void) {
    gGround->flags = 0;
}

/* Run an object's command list (a count, then 8-byte commands): types 0x34 and 0x3C go to one
 * pair of handlers or the other depending on gFogOn. */
void wavyGroundDraw(Obj *model, u32 *ot) {
    Cmd *c;
    SVECTOR *verts;
    s32 count;
    u8 unused[8];

    c = model->list;
    verts = model->work;
    if (gFogOn != 0) {
        count = *(s32 *)c;
        c = (Cmd *)((s32 *)c + 1);
        for (; count != 0; c++, count--) {
            switch (c->type) {
            case 0x34:
                wavyGroundDrawFogGT3(verts, c->arg, (Face *)c->data, ot);
                break;
            case 0x3C:
                wavyGroundDrawFogGT4(verts, c->arg, (Face4 *)c->data, ot);
                break;
            }
        }
    } else {
        count = *(s32 *)c;
        c = (Cmd *)((s32 *)c + 1);
        for (; count != 0; c++, count--) {
            switch (c->type) {
            case 0x34:
                wavyGroundDrawGT3(verts, c->arg, (Face *)c->data, ot);
                break;
            case 0x3C:
                wavyGroundDrawGT4(verts, c->arg, (Face4_2 *)c->data, ot);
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
void wavyGroundDrawFogGT3(SVECTOR *verts, u16 count, Face *f, u32 *ot) {
    s32 unused[2];
    SVECTOR v0, v1, v2;
    s32 unused2[12];
    s32 d[6];
    Gt3 *p = (Gt3 *)gPacket;
    s32 n = count;

    while (n != 0) {
        v0 = verts[f->i0];
        v1 = verts[f->i1];
        v2 = verts[f->i2];
        SET_GROUND_HEIGHT(v0);
        SET_GROUND_HEIGHT(v1);
        SET_GROUND_HEIGHT(v2);
        gte_ldv0(&v0);
        gte_rtps();
        gte_stdp(&d[0]);
        gte_ldv0(&v1);
        gte_rtps();
        gte_stdp(&d[1]);
        gte_ldv0(&v2);
        gte_rtps();
        gte_stdp(&d[2]);
        gte_nclip();
        gte_stopz(&d[3]);
        if (d[3] > 0) {
            gte_stsxy3_gt3(p);
            gte_avsz3();
            ((u8 *)p)[3] = 7;
            gte_stotz(&d[3]);
            d[3] >>= gDepthShift;
            if ((d[3] >> (14 - gDepthShift)) == 0) {
                u32 *q;

                *&p->uv0 = *&f->uv0;
                *&p->uv1 = *&f->uv1;
                p->uv2 = f->uv2;
                DpqColor(&f->c0, d[0], &p->c0);
                DpqColor(&f->c1, d[1], &p->c1);
                DpqColor(&f->c2, d[2], &p->c2);
                ((u8 *)p)[3] = 9;
                p->c0.cd = 0x34;
                q = &ot[d[3]];
                AddPrim(q + 200, p);
                p++;
            }
        }
        n--;
        f++;
    }
    gPacket = (u8 *)p;
}

#define gte_stflg(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")

/* Draw gouraud textured quads whose vertices follow the animated height field. */
void wavyGroundDrawFogGT4(SVECTOR *verts, u16 count, Face4 *f, u32 *ot) {
    SVECTOR v0, v1, v2, v3;
    s32 unused2[12];
    s32 flag, d0, d1, d2, otz, d3, u1, u2;
    s32 *a, *b;
    Gt4 *p = (Gt4 *)gPacket;
    u32 *q;
    s32 n = count;

    while (n != 0) {
        v0 = verts[f->i0];
        v1 = verts[f->i1];
        v2 = verts[f->i2];
        v3 = verts[f->i3];
        SET_GROUND_HEIGHT(v0);
        SET_GROUND_HEIGHT(v1);
        SET_GROUND_HEIGHT(v2);
        SET_GROUND_HEIGHT(v3);
        gte_ldv0(&v0);
        gte_rtps();
        gte_stflg(&flag);
        if (flag & 0x80000000) {
            goto next;
        }
        gte_stdp(&d0);
        gte_ldv0(&v1);
        gte_rtps();
        gte_stflg(&flag);
        if (flag & 0x80000000) {
            goto next;
        }
        gte_stdp(&d1);
        gte_ldv0(&v2);
        gte_rtps();
        gte_stflg(&flag);
        if (flag & 0x80000000) {
            goto next;
        }
        gte_stdp(&d2);
        *&p->uv0 = *&f->uv0;
        *&p->uv1 = *&f->uv1;
        gte_stsxy3_gt3(p);
        gte_avsz3();
        *&p->uv2 = *&f->uv2;
        *&p->uv3 = *&f->uv3;
        ((u8 *)p)[3] = 9;
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if ((otz >> (14 - gDepthShift)) == 0) {
            gte_ldv0(&v3);
            gte_rtps();
            gte_stdp(&d3);
            gte_stsxy(&p->x3);
            *&p->uv0 = *&f->uv0;
            *&p->uv1 = *&f->uv1;
            *(u32 *)&p->uv2 = *(u32 *)&f->uv2;
            DpqColor(&f->c0, d0, &p->c0);
            DpqColor(&f->c1, d1, &p->c1);
            DpqColor(&f->c2, d2, &p->c2);
            DpqColor(&f->c3, d3, &p->c3);
            ((u8 *)p)[3] = 12;
            p->c0.cd = 0x3C;
            q = &ot[otz];
            AddPrim(q + 200, p);
            p++;
            a = &u1; /* two unused stack slots, as in the original */
            b = a;
            a = b;
            a = &u2;
            b = a;
            a = b;
        }
    next:
        n--;
        f++;
    }
    gPacket = (u8 *)p;
}

/* Draw gouraud textured triangles whose vertices follow the animated height field. */
void wavyGroundDrawGT3(SVECTOR *verts, u16 count, Face *f, u32 *ot) {
    s32 unused[2];
    SVECTOR v0, v1, v2;
    s32 unused2[12];
    s32 d[6];
    Gt3_2 *p = (Gt3_2 *)gPacket;
    s32 n = count;

    while (n != 0) {
        v0 = verts[f->i0];
        v1 = verts[f->i1];
        v2 = verts[f->i2];
        SET_GROUND_HEIGHT(v0);
        SET_GROUND_HEIGHT(v1);
        SET_GROUND_HEIGHT(v2);
        gte_ldv0(&v0);
        gte_rtps();
        gte_stdp(&d[0]);
        gte_ldv0(&v1);
        gte_rtps();
        gte_stdp(&d[1]);
        gte_ldv0(&v2);
        gte_rtps();
        gte_stdp(&d[2]);
        gte_nclip();
        gte_stopz(&d[3]);
        if (d[3] > 0) {
            gte_stsxy3_gt3(p);
            gte_avsz3();
            ((u8 *)p)[3] = 7;
            gte_stotz(&d[3]);
            d[3] >>= gDepthShift;
            if ((d[3] >> (14 - gDepthShift)) == 0) {
                u32 *q;

                *&p->uv0 = *&f->uv0;
                *&p->uv1 = *&f->uv1;
                p->uv2 = f->uv2;
                *(u32 *)&p->c0 = *(u32 *)&f->c0;
                *(u32 *)&p->c1 = *(u32 *)&f->c1;
                *(u32 *)&p->c2 = *(u32 *)&f->c2;
                ((u8 *)p)[3] = 9;
                p->c0.cd = 0x34;
                q = &ot[d[3]];
                AddPrim(q + 200, p);
                p++;
            }
        }
        n--;
        f++;
    }
    gPacket = (u8 *)p;
}

/* Draw gouraud textured quads whose vertices follow the animated height field. */
void wavyGroundDrawGT4(SVECTOR *verts, u16 count, Face4_2 *f, u32 *ot) {
    SVECTOR v0, v1, v2, v3;
    s32 unused2[12];
    s32 d[8];
    Gt4_2 *p = (Gt4_2 *)gPacket;
    u32 *q;
    s32 n = count;

    while (n != 0) {
        v0 = verts[f->i0];
        v1 = verts[f->i1];
        v2 = verts[f->i2];
        v3 = verts[f->i3];
        SET_GROUND_HEIGHT(v0);
        SET_GROUND_HEIGHT(v1);
        SET_GROUND_HEIGHT(v2);
        SET_GROUND_HEIGHT(v3);
        gte_ldv0(&v0);
        gte_rtps();
        gte_stflg(&d[0]);
        if (d[0] & 0x80000000) {
            goto next;
        }
        gte_stdp(&d[1]);
        gte_ldv0(&v1);
        gte_rtps();
        gte_stflg(&d[0]);
        if (d[0] & 0x80000000) {
            goto next;
        }
        gte_stdp(&d[2]);
        gte_ldv0(&v2);
        gte_rtps();
        gte_stflg(&d[0]);
        if (d[0] & 0x80000000) {
            goto next;
        }
        gte_stdp(&d[3]);
        *&p->uv0 = *&f->uv0;
        *&p->uv1 = *&f->uv1;
        gte_stsxy3_gt3(p);
        gte_avsz3();
        *&p->uv2 = *&f->uv2;
        *&p->uv3 = *&f->uv3;
        ((u8 *)p)[3] = 9;
        gte_stotz(&d[4]);
        d[4] >>= gDepthShift;
        if ((d[4] >> (14 - gDepthShift)) == 0) {
                gte_ldv0(&v3);
                gte_rtps();
                gte_stdp(&d[5]);
                gte_stsxy(&p->x3);
                *&p->uv0 = *&f->uv0;
                *&p->uv1 = *&f->uv1;
                *(u32 *)&p->uv2 = *(u32 *)&f->uv2;
                *(u32 *)&p->c0 = *(u32 *)&f->c0;
                *(u32 *)&p->c1 = *(u32 *)&f->c1;
                *(u32 *)&p->c2 = *(u32 *)&f->c2;
                *(u32 *)&p->c3 = *(u32 *)&f->c3;
                ((u8 *)p)[3] = 12;
                p->c0.cd = 0x3C;
                q = &ot[d[4]];
                AddPrim(q + 200, p);
                p++;
        }
next:
        n--;
        f++;
    }
    gPacket = (u8 *)p;
}
