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
    s32 f0;
    u8 uv0[2];
    u16 clut;
    u8 uv1[2];
    u16 tpage;
    u8 uv2[2];
    u16 i2, i0, i1;
} Tri;
typedef struct {
    u16 f0, clut, f4, tpage;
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
    u16 h0, h2, h4, h6;
    u8 p8[0x10];
    VECTOR v18;
    u8 pad28[0x8];
    s16 h30, h32, h34, h36;
    Model *w38;
    s32 w3C;
} Ob;
typedef struct {
    u16 h0, h2, h4, h6;
    u8 m8[0x10];
    s32 w18, w1C, w20, w24;
    SVECTOR r28;
    SVECTOR s30;
    Model *w38;
    s32 w3C;
    s16 h40[3];
} Ob2;
typedef struct {
    s16 h0, h2, h4, h6;
    u8 p8[0x10];
    VECTOR v18;
    s16 h28, h2A, h2C, h2E;
    SVECTOR v30;
    Model *w38;
    s32 w3C;
    s16 h40, h42, h44, h46;
    s32 w48;
} Tk;
typedef struct {
    s32 w0;
    u32 w4, w8;
    s32 wC;
    s16 h10, h12;
    s32 w14, w18;
    s16 h1C;
} Nd;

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
extern Nd *gGround;
extern Model *gCrackModel;
extern Resource *gFoundResource;
extern s32 gCommandFrames; /* and how many it takes */
void resourceMake(Nd *);
void modelFileToPointers(void *);
void modelFileToOffsets(void *);
void modelSetFlags(s32, s32);
void modelSetColor(s32, u8 *);
void modelSetBlend(s32, s32);
void groundPieceTask(Ob *);
void groundShardTask(Ob2 *);
void programStart(void);

void groundPaintModel(Model *obj, Nd *ctx, s32 arg2, s32 arg3, s32 arg4);
void groundPaintVertex(s32 a0, s32 a1, SVECTOR *a2, Cell *a3, u8 *a4, u8 *a5);
void groundPaintFT3(SVECTOR *verts, u16 count, Tri *tri, Cell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, Quad *q, u8 *grid);
void groundPaintGT3(SVECTOR *verts, s32 count, u8 *tri, u8 *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, u8 *quad, u8 *grid);
void meshCenter(Model *mesh, s32 *out);
void modelRotateAbout(VECTOR *pos, SVECTOR *rot, VECTOR *ofs);
void groundPieceStart(s32 u, Model *a, SVECTOR *r, VECTOR *p, s32 d, s32 e, s32 f, s32 g);
void commandCrack(EffectMsg *e);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_CRACK runs the effect, others go to the default
 * handler. Modes 0, 1 and EFC_CRACK return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case EFC_CRACK:
        commandCrack(arg1);
        break;
    case 0:
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, arg1);
        break;
    default:
        ret = effectCommand(mode, arg1);
        break;
    }
    return ret;
}

/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C are
 * drawn by their handlers with the object's work area and ctx->+8. */
void groundPaintModel(Model *obj, Nd *ctx, s32 arg2, s32 arg3, s32 arg4) {
    Cmd *c;
    SVECTOR *work;
    s32 n;
    u8 unused[8];

    c = (Cmd *)obj->prims;
    gPaintX = arg3;
    gPaintMode = arg2;
    gPaintDepth = obj->depth;
    gPaintZ = arg4;
    work = obj->verts;
    n = *(s32 *)c;
    c = (Cmd *)((s32 *)c + 1);
    for (; n != 0; c++, n--) {
        switch (c->type) {
        case 0x24:
            groundPaintFT3(work, c->arg, (Tri *)c->data, (Cell *)ctx->w8);
            break;
        case 0x2C:
            groundPaintFT4(work, c->arg, (Quad *)c->data, (u8 *)ctx->w8);
            break;
        case 0x34:
            groundPaintGT3(work, c->arg, (u8 *)c->data, (u8 *)ctx->w8);
            break;
        case 0x3C:
            groundPaintGT4(work, c->arg, (u8 *)c->data, (u8 *)ctx->w8);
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

void groundPieceTask(Ob *p) {
    SVECTOR r;
    VECTOR v;
    s32 i, d;

    memset(&r, 0, 8);
    v = gPieceCenter;
    p->h0 += gFrames;
    if (p->h2 < p->h0) {
        if (p->h0 < p->h6) {
            d = (s16)(u16)gFrames;
            p->v18.vx += p->h30 * d;
            p->v18.vy += p->h32 * d;
            p->v18.vz += p->h34 * d;
            p->h32 += d * 32;
            v.vx = p->v18.vx >> 4;
            v.vy = p->v18.vy >> 4;
            v.vz = p->v18.vz >> 4;
        } else if (p->h0 < p->h6 + 0x14) {
            v.vx = (p->v18.vx >> 4) + rand() % 10;
            v.vy = (p->v18.vy >> 4) + rand() % 30;
            v.vz = (p->v18.vz >> 4) + rand() % 10;
        } else {
            v.vx = p->v18.vx >> 4;
            v.vy = p->v18.vy >> 4;
            v.vz = p->v18.vz >> 4;
        }
    } else {
        v.vx = p->v18.vx >> 4;
        v.vy = p->v18.vy >> 4;
        v.vz = p->v18.vz >> 4;
    }
    modelRotateAbout((VECTOR *)p->p8, &r, &v);
    modelDraw(p->w38, gOt);
    if (p->h0 > p->h4) {
        for (i = 0; i < 5; i++) {
            SVECTOR q = gShardSpeed;
            Model *m;
            s32 k = ((i + '0') << 24) + 0x3062;
            gFoundResource = resourceFind(0xE, ((p->w3C + '0') << 16) + k);
            q.vx = 0x18 - rand() % 48;
            q.vy = 0xF - rand() % 30;
            q.vz = 0x1E - rand() % 60;
            if (gFoundResource != 0) {
                m = resourceData(gFoundResource);
                groundPaintModel(m, gGround, 2, p->v18.vx >> 4, 0);
                groundPieceStart(1, m, &q, &p->v18, 0, 0x78, rand() % 16, p->w3C);
            }
        }
        taskFree(p);
    }
}

void groundShardTask(Ob2 *o) {
    SVECTOR r = {0};
    VECTOR t = gPieceCenter;
    u8 c[4];

    r = o->r28;
    t.vx = o->w18 >> 4;
    t.vy = o->w1C >> 4;
    t.vz = o->w20 >> 4;
    modelRotateAbout((VECTOR *)o->m8, &r, &t);
    if (o->h0 >= o->h2) {
        if (o->h0 < o->h6 + 0x28) {
            if (o->h0 < o->h6) {
                o->r28.vx += o->s30.vx * gFrames;
                o->r28.vy += o->s30.vy * gFrames;
                o->r28.vz += o->s30.vz * gFrames;
                o->w1C -= gFrames * 200;
            } else {
                o->w1C += gFrames * 100;
            }
            modelDraw(o->w38, gOt);
        } else {
            if (o->h40[0] > 0) o->h40[0] -= gFrames * 13;
            else o->h40[0] = 0;
            if (o->h40[1] > 0) o->h40[1] -= gFrames * 13;
            else o->h40[1] = 0;
            if (o->h40[2] > 0) o->h40[2] -= gFrames * 13;
            else o->h40[2] = 0;
            c[0] = (u16)o->h40[0] >> 4;
            c[1] = (u16)o->h40[1] >> 4;
            c[2] = (u16)o->h40[2] >> 4;
            modelSetColor((s32)o->w38, c);
            modelSetFlags((s32)o->w38, 2);
            modelSetBlend((s32)o->w38, 1);
            modelDraw(o->w38, gOt);
            modelSetColor((s32)o->w38, c);
            modelSetBlend((s32)o->w38, 2);
            modelDraw(o->w38, gOt);
        }
    }
    o->h0 += gFrames;
    if (o->h4 < o->h0) taskFree(o);
}

void groundPieceStart(s32 u, Model *a, SVECTOR *r, VECTOR *p, s32 d, s32 e, s32 f, s32 g) {
    Tk *t;

    if (u == 0) {
        t = taskAlloc(0x4C, groundPieceTask);
    } else {
        t = taskAlloc(0x4C, groundShardTask);
    }
    if (t != 0) {
        t->h0 = 0;
        t->h2 = d;
        t->h4 = e;
        t->h6 = f;
        t->w38 = a;
        meshCenter(a, (s32 *)t->p8);
        t->v30 = *r;
        t->v18 = *p;
        t->h28 = 0;
        t->h2A = 0;
        t->h2C = 0;
        t->h40 = 0x800;
        t->h42 = 0x800;
        t->h44 = 0x800;
        t->w3C = g;
        t->w48 = 0;
    }
}

void commandCrack(EffectMsg *e) {
    SVECTOR r = gCrackSpeed;
    VECTOR v;
    s32 i;

    memset(&v, 0, 16);
    gCommandTime = 0;
    gCommandFrames = e->h[2];
    for (i = 0; i < 8; i++) {
        Resource *t;
        s32 k;
        if (i == 0) {
            k = 0x65736162;
        } else {
            k = ((i + '0') << 24) + 0x736162;
        }
        t = resourceFind(0xE, k);
         if (t != 0) {
            Model *m = resourceData(t);
            gCrackModel = m;
            m->depth = 0x50;
            groundPaintModel(m, gGround, 2, v.vx >> 4, 0);
            groundPieceStart(0, gCrackModel, &r, &v, gPieceWaits[i], gCommandFrames, gPieceSlideEnds[i], i);
            v.vx -= 0x2000;
        }
    }
    gCommandNow = 0x100;
}

void programStart(void) {
    SVECTOR v = gPieceColorStart;
    VECTOR z;
    Nd *p, *q;
    BattleChar *k;
    s32 i, j, u;
    u32 sz, t;

    gEffectTime = 0;
    p = 0;
    while ((p = (Nd *)resourceFindNext((Resource *)p, 0x13, 0)) != 0) {
        gGround = resourceData((Resource *)p);
        gGround->h12 = 1;
        gGround->h1C = 0x64;
    }
    memset(&z, 0, 0x10);
    p = (Nd *)resourceFind(2, 0x65736162);
    {
        u32 n = ((p->w8 >> 14) & 0x1FFFF) * 4;
        modelFileToOffsets(resourceData((Resource *)p));
        sz = n + 0xC;
    }
    for (i = 0; i < 7; i++) {
        q = memAlloc(sz, 1, 6);
        memcpy(q, p, sz);
        t = q->w8 & 0x7FFFFFFF;
        q->w4 = ((i + 0x31) << 24) + 0x736162;
        q->w0 = 0;
        t &= ~0x80;
        q->w8 = t;
        modelFileToPointers(&q->wC);
        resourceAdd((Resource *)q, 0);
        resourceMake(q);
    }
    modelFileToPointers(resourceData((Resource *)p));
    for (j = 0; j < 5; j++) {
        p = (Nd *)resourceFind(2, ((j + 0x30) << 24) + 0x303062);
        {
            u32 n = ((p->w8 >> 14) & 0x1FFFF) * 4;
            modelFileToOffsets(resourceData((Resource *)p));
            sz = n + 0xC;
        }
        u = ((j + 0x30) << 24) + 0x3062;
        for (i = 0; i < 7; i++) {
            q = memAlloc(sz, 1, 6);
            memcpy(q, p, sz);
q->w0 = 0;
q->w4 = ((i + 0x31) << 16) + u;
q->w8 = q->w8 & 0x7FFFFFFF;
q->w8 = q->w8 & ~0x80;
            modelFileToPointers(&q->wC);
            resourceAdd((Resource *)q, 0);
            resourceMake(q);
        }
        modelFileToPointers(resourceData((Resource *)p));
    }
    gWho = lookupCaster(0);
    gCasterActor = gWho->actor;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    gCommandNow = 0;
    gWho = k = lookupCaster(0);
    k->motion = 0x80;
    scriptStart(k->actor, 0x80, k->partner);
    semaphoreUp();
}

void programFrame(void) {
    RECT r = gHoleRect;

    gEffectTime += gFrames;
    if (gCommandNow == 0x100) {
        gCommandTime += gFrames;
        gGround->h12 = 1;
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        groundDrawWithHole((Ground *)gGround, gOt, (s16 *)&r);
        if (gCommandTime > gCommandFrames) {
            gCommandNow = 0;
        }
    } else {
        gGround->h12 = 0;
    }
}

void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
