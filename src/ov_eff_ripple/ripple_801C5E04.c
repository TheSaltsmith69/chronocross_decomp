#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C8988, see
 * docs/effect_commands.md). */
enum {
    EFC_RIPPLE = 0x180,       /* s WIDTH, s DEPTH */
    EFC_RIPPLE_OFF = 0x181,
    EFC_NEXT_STEP = 0x182,
};

/* The ripple effect: a ring and a hand standing on the ground, then the screen as rippling
 * water. The variables live in this overlay's .rodata, see below. */
extern MATRIX D_801C88DC;             /* identity */
extern MATRIX D_801C8968;
extern u8 D_801C8988[];
extern s32 D_801C89E8;                /* frames in this step */
extern s32 D_801C89F0;                /* step of the hand's movement */
extern s32 D_801C89F4;
extern s32 D_801C89FC, D_801C8A00;    /* water grids: the newest, and the one before (drawn) */
extern s32 D_801C8A04, D_801C8A08, D_801C8A0C;
extern s32 D_801C8A14;                /* water is on */
extern u16 D_801C8A18;
extern s32 D_801C8A1C, D_801C8A20;    /* x and z of the model on the ground */
extern s32 D_801C8A24;                /* how groundPaintVertex colors */
extern BattleChar *D_801C8A30;
extern Ground *D_801C8A34;
extern Model *D_801C8A38;
extern void *D_801C8A3C;
extern s16 D_801C8A40[];
extern SVECTOR D_801C8A88, D_801C8A90;
extern VECTOR D_801C8A98, D_801C8AA8;
extern VECTOR D_801C8AB8, D_801C8AC8; /* velocity and acceleration of the hand */
extern VECTOR D_801C8AD8;             /* its rotation speed */
extern Model *D_801C8B88[3];          /* poses of the hand */
extern s32 D_801C8B98;
extern Model *D_801C8B9C;             /* ring */
extern s32 D_801C8BB8[2][33][33];     /* water heights */
extern s32 D_801CADC0, D_801CADC4;

void groundPaintModel(Model *obj, Ground *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 cx, s32 cz, SVECTOR *v, GroundCell *cell, u8 *uv, CVECTOR *c);
void groundPaintFT3(SVECTOR *verts, u16 count, ModelFT3 *tri, GroundCell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, ModelFT4 *q, GroundCell *grid);
void groundPaintGT3(SVECTOR *verts, u16 count, ModelGT3 *tri, GroundCell *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, ModelGT4 *quad, GroundCell *grid);
void modelRotateAbout(VECTOR *pos, SVECTOR *rot, VECTOR *ofs);
void modelCopyPrims(Model *pa, Model *pb);
void commandNextStep(s32 arg);
void rippleCenterSet(void);
void programStart(void);
void commandRipple(void *arg);
void commandRippleOff(s32 arg);
void programFrame(void);
void programEnd(void);
void rippleStep(void);
void pictureKeep(u32 *ot);
void rippleDraw(u32 *ot);
void rippleDrawGrid(s32 a, u32 *ot);

/* Effect entry: modes 0/1 and EFC_RIPPLE-EFC_NEXT_STEP run hooks, 2 runs a hook then the default handler, others go to
 * the default handler. The hook modes return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, void *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_NEXT_STEP:
        commandNextStep((s32)arg1);
        break;
    case EFC_RIPPLE:
        commandRipple(arg1);
        break;
    case EFC_RIPPLE_OFF:
        commandRippleOff((s32)arg1);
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

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C88DC);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C88FC);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8908);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8914);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8918);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8924);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8928);

/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C
 * get the ground's texture under them from their handlers. */
void groundPaintModel(Model *obj, Ground *ground, s32 mode, s32 x, s32 z) {
    PrimList *c;
    SVECTOR *verts;
    s32 n;
    u8 unused[8];

    c = (PrimList *)obj->prims;
    D_801C8A1C = x;
    D_801C8A24 = mode;
    D_801C8A18 = obj->h26;
    D_801C8A20 = z;
    verts = obj->verts;
    n = *(s32 *)c;
    c = (PrimList *)((s32 *)c + 1);
    for (; n != 0; c++, n--) {
        switch (c->type) {
        case 0x24:
            groundPaintFT3(verts, c->count, c->data, ground->cells);
            break;
        case 0x2C:
            groundPaintFT4(verts, c->count, c->data, ground->cells);
            break;
        case 0x34:
            groundPaintGT3(verts, c->count, c->data, ground->cells);
            break;
        case 0x3C:
            groundPaintGT4(verts, c->count, c->data, ground->cells);
            break;
        }
    }
}

/* Texture coordinates and colour of a vertex from the ground cell it lies in. */
void groundPaintVertex(s32 cx, s32 cz, SVECTOR *vert, GroundCell *cell, u8 *uv_out, CVECTOR *c) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z;
    u8 u, v;
    u16 v2;
    s32 mode = D_801C8A24;

    cx <<= 10;
    cz <<= 10;
    x = vert->vx - cx;
    z = cz - vert->vz;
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
    u0 = (((cell->uv2[0] - cell->uv0[0]) * dy) >> 12) + cell->uv0[0];
    v0 = (((cell->uv2[1] - cell->uv0[1]) * dy) >> 12) + cell->uv0[1];
    u1 = (((cell->uv3[0] - cell->uv1[0]) * dy) >> 12) + cell->uv1[0];
    v1 = (((cell->uv3[1] - cell->uv1[1]) * dy) >> 12) + cell->uv1[1];
    r0 = (((cell->c[2].r - cell->c[0].r) * dy) >> 12) + cell->c[0].r;
    g0 = (((cell->c[2].g - cell->c[0].g) * dy) >> 12) + cell->c[0].g;
    b0 = (((cell->c[2].b - cell->c[0].b) * dy) >> 12) + cell->c[0].b;
    r1 = (((cell->c[3].r - cell->c[1].r) * dy) >> 12) + cell->c[1].r;
    g1 = (((cell->c[3].g - cell->c[1].g) * dy) >> 12) + cell->c[1].g;
    b1 = (((cell->c[3].b - cell->c[1].b) * dy) >> 12) + cell->c[1].b;
    switch (mode) {
    case 1:
        c->r = (((r1 - r0) * dx) >> 12) + r0;
        c->g = (((g1 - g0) * dx) >> 12) + g0;
        c->b = (((b1 - b0) * dx) >> 12) + b0;
        break;
    case 2:
        if (c->r == 0x80 && c->g == 0x80 && c->b == 0x80) {
            c->r = (((r1 - r0) * dx) >> 12) + r0;
            c->g = (((g1 - g0) * dx) >> 12) + g0;
            c->b = (((b1 - b0) * dx) >> 12) + b0;
        }
        break;
    }
    u = (((u1 - u0) * dx) >> 12) + u0;
    v = (((v1 - v0) * dx) >> 12) + v0;
    v2 = v;
    v2 <<= 8;
    v2 |= u;
    *(u16 *)uv_out = v2;
}

/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void groundPaintFT3(SVECTOR *verts, u16 count, ModelFT3 *tri, GroundCell *grid) {
    SVECTOR v[3];
    u8 unused[0x30];
    s32 ox = D_801C8A1C;
    s32 oz = D_801C8A20;
    s32 cx, cz;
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
        v[0].vx += ox;
        v[0].vz += oz;
        v[1].vx += ox;
        v[1].vz += oz;
        v[2].vx += ox;
        v[2].vz += oz;
        cx = (v[0].vx + v[1].vx + v[2].vx) / 3072;
        cz = (v[0].vz + v[1].vz + v[2].vz) / 3072;
        cell = &grid[cx + -cz * 10];
        groundPaintVertex(cx, cz, &v[0], cell, tri->uv0, &tri->c);
        groundPaintVertex(cx, cz, &v[1], cell, tri->uv1, &tri->c);
        groundPaintVertex(cx, cz, &v[2], cell, tri->uv2, &tri->c);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

/* Draw `count` quads: fetch the four vertices, shift them by the global offsets, find the grid
 * cell of their centre and draw each corner against that cell. */
void groundPaintFT4(SVECTOR *verts, u16 count, ModelFT4 *q, GroundCell *grid) {
    SVECTOR v[4];
    u8 unused[48];
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    GroundCell *cell;
    s32 n;

    ox = D_801C8A1C;
    oz = D_801C8A20;
    for (n = count; n != 0; n--, q++) {
        v[0] = verts[q->i[0]];
        v[1] = verts[q->i[1]];
        v[2] = verts[q->i[2]];
        v[3] = verts[q->i[3]];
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
        cell = &grid[cx + -cz * 10];
        groundPaintVertex(cx, cz, &v[0], cell, q->uv0, &q->c);
        groundPaintVertex(cx, cz, &v[1], cell, q->uv1, &q->c);
        groundPaintVertex(cx, cz, &v[2], cell, q->uv2, &q->c);
        groundPaintVertex(cx, cz, &v[3], cell, q->uv3, &q->c);
        q->clut = cell->clut;
        q->tpage = cell->tpage;
    }
}

/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let groundPaintVertex fit each vertex to that cell. */
void groundPaintGT3(SVECTOR *verts, u16 count, ModelGT3 *tri, GroundCell *grid) {
    s32 ox = D_801C8A1C;
    s32 oz = D_801C8A20;
    SVECTOR v[3];
    u8 unused[48];
    s32 cx, cz;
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
        v[0].vx += ox;
        v[0].vz += oz;
        v[1].vx += ox;
        v[1].vz += oz;
        v[2].vx += ox;
        v[2].vz += oz;
        cx = (v[0].vx + v[1].vx + v[2].vx) / 3072;
        cz = (v[0].vz + v[1].vz + v[2].vz) / 3072;
        cell = &grid[cx + -cz * 10];
        groundPaintVertex(cx, cz, &v[0], cell, tri->uv0, &tri->c[0]);
        groundPaintVertex(cx, cz, &v[1], cell, tri->uv1, &tri->c[1]);
        groundPaintVertex(cx, cz, &v[2], cell, tri->uv2, &tri->c[2]);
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
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    GroundCell *cell;

    ox = D_801C8A1C;
    oz = D_801C8A20;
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
        cell = &grid[cx + -cz * 10];
        groundPaintVertex(cx, cz, &v0, cell, quad->uv0, &quad->c[0]);
        groundPaintVertex(cx, cz, &v1, cell, quad->uv1, &quad->c[1]);
        groundPaintVertex(cx, cz, &v2, cell, quad->uv2, &quad->c[2]);
        groundPaintVertex(cx, cz, &v3, cell, quad->uv3, &quad->c[3]);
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
    MATRIX m0 = D_801C88DC;
    MATRIX m1 = D_801C88DC;
    MATRIX m2 = D_801C88DC;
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
    CompMatrix(D_8007ED6C, &out, &out);
    SetRotMatrix(&out);
    SetTransMatrix(&out);
}

void modelCopyPrims(Model *pa, Model *pb) {
    s32 unused[2];
    s32 *a = pa->prims;
    s32 *b = pb->prims;
    s32 n = *a++;

    b++;
    while (n != 0) {
        switch (*(u16 *)a) {
        case 0x24:
        case 0x2C:
            b[1] = a[1];
            break;
        case 0x34:
        case 0x3C:
            b[1] = a[1];
            break;
        }
        a += 2;
        n--;
        b += 2;
    }
}

void commandNextStep(s32 arg) {
    s32 k, r;
    s32 pr;
    MATRIX *m;

    D_801C89F4 = 0;
    k = D_801C89F0;
    D_801C89F0 = k + 1;
    switch (k) {
    case 1:
        D_801C8AB8.vx = D_801C8AB8.vz = 0;
        D_801C8AB8.vy = -0xC8000;
        D_801C8B98 = 0x7000;
        break;
    case 2:
        D_801C8AB8.vx = D_801C8AB8.vz = 0;
        D_801C8AB8.vy = 0xA000;
        break;
    case 3:
        D_801C8A30 = lookupTarget(0);
        if (D_801C8A30 != 0) {
            actorGetPoint(D_801C8A30->actor, 0, &pr, &m);
            D_801C8AA8.vx = m->t[0] - 0x200;
            D_801C8AA8.vy = m->t[1] - 0x400;
            D_801C8AA8.vz = m->t[2] + 0x200;
D_801C8AB8.vx = -((D_801C8A88.vx - m->t[0] - 0x200) << 12) / 40;
D_801C8AC8.vx = D_801C8AB8.vx;
D_801C8AB8.vz = -((D_801C8A88.vz - m->t[2] + 0x200) << 12) / 40;
D_801C8AC8.vz = D_801C8AB8.vz;
D_801C8AC8.vy = 0x39;
D_801C8AC8.vx >>= 3;
D_801C8AD8.vx = 0;
D_801C8AD8.vy = 0;
D_801C8AD8.vz = 0x19;
D_801C8AC8.vz >>= 3;
D_801C8AB8.vy = 0xB00;
            D_801C8A88.vy += (rsin(D_801C8AB8.vy) * 1500) >> 12;
        }
        break;
    case 4:
        r = rsin(D_801C8AB8.vy);
        D_801C8AB8.vy = 0x190000;
        D_801C8AC8.vy = 0x258;
        D_801C8A88.vy += -(r * 1500) >> 12;
        break;
    case 5:
        break;
    }
    D_801C89E8 = 0;
}

const s32 jtbl_801C8934_pad = 0;

void rippleCenterSet(void) {
    BattleChar *p = lookupCaster(0);
    s32 a;
    D_801C8A30 = p;
    if (p != 0) {
        a = p->actor->rot.vy;
        rsin(a);
        rcos(a);
        rcos(a);
        rsin(a);
        D_801C8A88.vx = 0;
        D_801C8A88.vy = 0;
        D_801C8A90 = D_801C8A88;
    }
    D_801C8A98.vx = 0;
    D_801C8A98.vy = -0x800;
    D_801C8A98.vz = 0;
}

void programStart(void) {
    s32 i, j, k;
    Model *t;
    Ground *u;

    D_801C8A3C = resourceFind(0x13, 0);
    if (D_801C8A3C != 0) {
        u = resourceData(D_801C8A3C);
        D_801C8A34 = u;
        u->flags = 1;
        u->h1C = 0x64;
    }
    D_801C8A88.vx = 0;
    D_801C8A88.vy = 0;
    D_801C8A88.vz = 0;
    D_801C8A3C = resourceFind(0xE, 0x676E6972); /* "ring" */
    if (D_801C8A3C != 0) {
        D_801C8A38 = resourceData(D_801C8A3C);
        groundPaintModel(D_801C8A38, D_801C8A34, 2, D_801C8A88.vx, D_801C8A88.vz);
        D_801C8B9C = D_801C8A38;
    }
    D_801C8A3C = resourceFind(0xE, 0x646E6168); /* "hand" */
    if (D_801C8A3C != 0) {
        D_801C8A38 = resourceData(D_801C8A3C);
        groundPaintModel(D_801C8A38, D_801C8A34, 2, D_801C8A88.vx, D_801C8A88.vz);
        D_801C8A3C = resourceFind(0xE, 0x316E6168); /* "han1" */
        if (D_801C8A3C != 0) {
            t = resourceData(D_801C8A3C);
            modelCopyPrims(D_801C8A38, t);
            D_801C8B88[0] = t;
        }
        D_801C8A3C = resourceFind(0xE, 0x673268); /* "h2g" */
        if (D_801C8A3C != 0) {
            t = resourceData(D_801C8A3C);
            modelCopyPrims(D_801C8A38, t);
            D_801C8B88[1] = t;
        }
        D_801C8A3C = resourceFind(0xE, 0x303067); /* "g00" */
        if (D_801C8A3C != 0) {
            t = resourceData(D_801C8A3C);
            modelCopyPrims(D_801C8A38, t);
            D_801C8B88[2] = t;
        }
    }
    D_801C89E8 = 0;
    D_801C8A40[0] = D_801C8A88.vx - 0x800;
    D_801C8A40[2] = D_801C8A88.vx + 0x800;
    D_801C8A40[1] = D_801C8A88.vz + 0x800;
    D_801C8A40[3] = D_801C8A88.vz - 0x800;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 33; j++) {
            for (k = 0; k < 33; k++) {
                D_801C8BB8[i][j][k] = 0;
            }
        }
    }
    D_801C89E8 = 0;
    D_801C89F0 = 0;
    D_801C8B98 = 0;
    rippleCenterSet();
    toolsAddCommands(D_801C8988);
    effectScriptStart();
}

typedef struct { u8 pad0[8]; s16 size, height; } RippleArg;
void commandRipple(void *arg) {
    s32 i, j, x, y;
    RippleArg *a = arg;

    D_801CADC0 = 0xC;
    D_801CADC4 = 0xC;
    D_801C8A04 = a->size;
    D_801C8A0C = a->height;
    for (i = 0; i < D_801C8A04; i++) {
        for (j = 0; j < D_801C8A04; j++) {
            y = D_801CADC0 + (i - D_801C8A08);
            x = D_801CADC4 + (j - D_801C8A08);
            if (y >= 2 && y < 0x20 && x >= 2 && x < 0x20) {
                D_801C8BB8[D_801C89FC][y][x] = D_801C8A0C;
            }
        }
    }
    D_801C8A14 = 1;
}

void commandRippleOff(s32 arg)
{
  s32 var_a0;
  s32 var_a1;
  s32 var_a2;
  s32 var_a3;
  s32 var_t0;
  s32 var_v1;
  s32 *temp;
  var_t0 = 0;
  do
  {
    var_a2 = 0;
    var_a1 = 0;
    loop_2:
    var_a0 = 0;
    var_v1 = var_a1;
    loop_3:
    temp = (void *)((var_v1 + (var_t0 * 0x1104))); temp = (void *)((char *)temp + (s32)(D_801C8BB8));
    *temp = 0;
    var_a0 += 1;
    var_v1 += 4;
    if (var_a0 < 0x21)
    {
      goto loop_3;
    }
    var_a2 += 1;
    var_a1 += 0x84;
    if (var_a2 < 0x21)
    {
      goto loop_2;
    }
    var_t0 += 1;
  }
  while (var_t0 < 2);
  D_801C8A14 = 0;
}

void programFrame(void) {
    SVECTOR rot;
    VECTOR v;

    D_801C89E8 += D_1F800010;
    D_801C89F4 += D_1F800010;
    D_801C8B9C->color = D_801C8A34->color;
    D_801C8B88[0]->color = D_801C8A34->color;
    D_801C8B88[1]->color = D_801C8A34->color;
    D_801C8B88[2]->color = D_801C8A34->color;
    switch (D_801C89F0) {
    case 0:
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = D_801C8A88.vx;
        v.vy = D_801C8A88.vy;
        v.vz = D_801C8A88.vz;
        modelRotateAbout(&v, &rot, &v);
        D_801C8B88[0]->h26 = 0x64;
        modelDraw(D_801C8B88[0], D_8007EE0C);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = D_801C8A88.vx;
        v.vy = D_801C8A88.vy;
        v.vz = D_801C8A88.vz;
        modelRotateAbout(&v, &rot, &v);
        D_801C8B9C->h26 = 0x64;
        modelDrawFlags(0x20, D_801C8B9C, 0, 0, D_8007EE0C, 0, 0, 0, 0, 0x808080);
        break;
    case 1:
        rot.vx = rand() % 40;
        rot.vy = rand() % 40;
        rot.vz = rand() % 40;
        v.vx = D_801C8A88.vx;
        v.vy = D_801C8A88.vy;
        v.vz = D_801C8A88.vz;
        modelRotateAbout(&D_801C8A98, &rot, &v);
        D_801C8B88[0]->h26 = 0x64;
        modelDraw(D_801C8B88[0], D_8007EE0C);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = D_801C8A88.vx;
        v.vy = D_801C8A88.vy;
        v.vz = D_801C8A88.vz;
        modelRotateAbout(&v, &rot, &v);
        D_801C8B9C->h26 = 0x64;
        modelDrawFlags(0x20, D_801C8B9C, 0, 0, D_8007EE0C, 0, 0, 0, 0, 0x808080);
        break;
    case 2:
        if (D_801C8AB8.vy < 0) {
            D_801C8AB8.vy += D_801C8B98 * D_1F800010;
        }
        D_801C8A88.vy += (D_801C8AB8.vy * D_1F800010) >> 12;
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = D_801C8A88.vx;
        v.vy = D_801C8A88.vy + 0x400;
        v.vz = D_801C8A88.vz;
        modelRotateAbout(&D_801C8A98, &rot, &v);
        D_801C8B88[0]->h26 = 0x64;
        modelDrawFlags(0x22, D_801C8B88[0], D_801C8B88[1], D_801C89F4 * 85, D_8007EE0C, 0, 0, 0, 0, 0x808080);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = D_801C8A90.vx;
        v.vy = D_801C8A90.vy;
        v.vz = D_801C8A90.vz;
        modelRotateAbout(&v, &rot, &v);
        D_801C8B9C->h26 = 0x8C;
        modelDrawFlags(0x20, D_801C8B9C, 0, 0, D_8007EE0C, 0, 0, 0, 0, 0x808080);
        break;
    case 3:
        if (D_801C89E8 > 40) {
            D_801C89E8 = 0;
            D_801C8AB8.vy = -D_801C8AB8.vy;
        }
        D_801C8A88.vy += (D_801C8AB8.vy * D_1F800010) >> 12;
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = D_801C8A88.vx;
        v.vy = D_801C8A88.vy + 0x400;
        v.vz = D_801C8A88.vz;
        modelRotateAbout(&D_801C8A98, &rot, &v);
        D_801C8B88[1]->h26 = 0;
        modelDrawFlags(0x22, D_801C8B88[1], D_801C8B88[2], D_801C89F4 * 80, D_8007EE0C, 0, 0, 0, 0, 0x808080);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = D_801C8A90.vx;
        v.vy = D_801C8A90.vy;
        v.vz = D_801C8A90.vz;
        modelRotateAbout(&v, &rot, &v);
        D_801C8B9C->h26 = 0x8C;
        modelDrawFlags(0x20, D_801C8B9C, 0, 0, D_8007EE0C, 0, 0, 0, 0, 0x808080);
        break;
    case 4:
        D_801C8A88.vx += (D_801C8AB8.vx * D_1F800010) >> 12;
        D_801C8A88.vz += (D_801C8AB8.vz * D_1F800010) >> 12;
        D_801C8AB8.vy += D_801C8AC8.vy * D_1F800010;
        rot.vx = D_801C8AD8.vx * D_801C89E8;
        rot.vy = D_801C8AD8.vy * D_801C89E8;
        rot.vz = D_801C8AD8.vz * D_801C89E8;
        v.vx = D_801C8A88.vx;
        v.vy = D_801C8A88.vy + (-(rsin(D_801C8AB8.vy) * 1500) >> 12) + 0x400;
        v.vz = D_801C8A88.vz;
        modelRotateAbout(&D_801C8A98, &rot, &v);
        D_801C8B88[2]->h26 = 0;
        modelDrawFlags(0x20, D_801C8B88[2], 0, 0, D_8007EE0C, 0, 0, 0, 0, 0x808080);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = D_801C8A90.vx;
        v.vy = D_801C8A90.vy;
        v.vz = D_801C8A90.vz;
        modelRotateAbout(&v, &rot, &v);
        D_801C8B9C->h26 = 0x8C;
        modelDrawFlags(0x20, D_801C8B9C, 0, 0, D_8007EE0C, 0, 0, 0, 0, 0x808080);
        break;
    case 5:
        D_801C8A88.vy += (D_801C8AB8.vy * D_1F800010) >> 12;
        if (D_801C8A88.vy > 0) {
            commandNextStep(0);
        }
        rot.vx = D_801C8AD8.vx * D_801C89E8;
        rot.vy = D_801C8AD8.vy * D_801C89E8;
        rot.vz = 0x400;
        v.vx = D_801C8A88.vx;
        v.vy = D_801C8A88.vy + 0x400;
        v.vz = D_801C8A88.vz;
        modelRotateAbout(&D_801C8A98, &rot, &v);
        D_801C8B88[2]->h26 = 0;
        modelDrawFlags(0x20, D_801C8B88[2], 0, 0, D_8007EE0C, 0, 0, 0, 0, 0x808080);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = D_801C8A90.vx;
        v.vy = D_801C8A90.vy;
        v.vz = D_801C8A90.vz;
        modelRotateAbout(&v, &rot, &v);
        D_801C8B9C->h26 = 0x8C;
        modelDrawFlags(0x20, D_801C8B9C, 0, 0, D_8007EE0C, 0, 0, 0, 0, 0x808080);
    case 6:
        D_801C8A88.vy = 0x400;
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0x400;
        v.vx = D_801C8A88.vx;
        v.vy = D_801C8A88.vy;
        v.vz = D_801C8A88.vz;
        modelRotateAbout(&D_801C8A98, &rot, &v);
        D_801C8B88[2]->h26 = 0;
        modelDrawFlags(0x20, D_801C8B88[2], 0, 0, D_8007EE0C, 0, 0, 0, 0, 0x808080);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        v.vx = D_801C8A90.vx;
        v.vy = D_801C8A90.vy;
        v.vz = D_801C8A90.vz;
        modelRotateAbout(&v, &rot, &v);
        D_801C8B9C->h26 = 0x8C;
        modelDrawFlags(0x20, D_801C8B9C, 0, 0, D_8007EE0C, 0, 0, 0, 0, 0x808080);
        break;
    }
    SetRotMatrix(D_8007ED6C);
    SetTransMatrix(D_8007ED6C);
    groundDrawWithHole(D_801C8A34, D_8007EE0C, D_801C8A40);
    rippleStep();
}

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8968);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8988);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C89E8);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C89F0);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C89F4);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C89FC);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A00);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A04);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A08);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A0C);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A14);

u16 D_801C8A18 RODATA = 0;
u16 D_801C8A18_pad RODATA = 0;

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A1C);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A20);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A24);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A30);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A34);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A38);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A3C);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A40);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A88);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A90);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A98);

void programEnd(void) {
    D_801C8A34->flags = 0;
}

VECTOR D_801C8AA8 RODATA = {0};

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8AB8);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8ABC);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8AC8);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8ACC);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8AD8);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8B88);

/* One step of the water ripple simulation. */
void rippleStep(void) {
    s32 x, y, v;
    s32 w;
    s32 *p;

    if (D_801C8A14 != 0) {
        if (D_1F800010 != 0) {
            for (y = 1; y < 32; y++) {
                for (x = 1; x < 32; x++) {
v = D_801C8BB8[D_801C89FC][y - 1][x];
v += D_801C8BB8[D_801C89FC][y + 1][x];
v += D_801C8BB8[D_801C89FC][y][x - 1];
v += D_801C8BB8[D_801C89FC][y][x + 1];
v >>= 1;
v -= D_801C8BB8[D_801C8A00][y][x];
v -= v >> 3;
D_801C8BB8[D_801C8A00][y][x] = v;
                }
            }
            if (D_801C89FC == 0) {
                D_801C8A00 = 0;
                D_801C89FC = 1;
            } else {
                D_801C89FC = 0;
                D_801C8A00 = 1;
            }
        }
        rippleDraw(D_8007EE0C + 0x6E);
        pictureKeep(D_8007EE0C + 0x69);
    }
}

void pictureKeep(u32 *ot) {
    RECT r;
    DISPENV env;
    DR_MOVE *p;
    DR_STP *q;
    GetDispEnv(&env);
    p = (DR_MOVE *)D_1F800014;
    r = env.disp;
    D_1F800014 = (u8 *)(p + 1);
    SetDrawMove(p, &r, 0x1C0, 0x100);
    AddPrim(ot, p);
    q = (DR_STP *)D_1F800014;
    D_1F800014 = (u8 *)(q + 1);
    setlen(q, 2);
    q->code[0] = 0xE6000001;
    q->code[1] = 0;
    AddPrim(ot + 1, q);
}

const s32 D_801C8B8C = 0;

const s32 D_801C8B90 = 0;

const s32 D_801C8B94 = 0;

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8B98);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8B9C);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8BB8);

/* The first argument is never set: the original passes whatever is in v0. */
void rippleDraw(u32 *ot) {
    s32 unused[2];
    s32 u;

    rippleDrawGrid(u, ot);
}

s32 D_801CADC0 RODATA = 0;

s32 D_801CADC4 RODATA = 0;
s32 D_801CADC8[14] RODATA = {0};

/* Draws the water: the screen copy (at 0x1C0, 0x100 in VRAM) as 32x32 tiles of 10x7 pixels. Each corner
 * is moved in depth and shaded by its height in the ripple grid. */
void rippleDrawGrid(s32 a, u32 *ot) {
    SVECTOR v[4];
    MATRIX m = D_801C8968;
    POLY_GT4 *p;
    s32 i, j, row, col, x, y, sx, sy;
    s32 w, h;

    w = 10;
    h = 7;
    m.t[2] = ReadGeomScreen();
    SetRotMatrix(&m);
    SetTransMatrix(&m);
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
            v[0].vz = D_801C8BB8[D_801C8A00][col][row];
            col = j + 1;
            row = i;
            v[1].vz = D_801C8BB8[D_801C8A00][col][row];
            col = j;
            row = i + 1;
            v[2].vz = D_801C8BB8[D_801C8A00][col][row];
            col = j + 1;
            row = i + 1;
            v[3].vz = D_801C8BB8[D_801C8A00][col][row];
            p = (POLY_GT4 *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
            gte_ldv3(&v[0], &v[1], &v[2]);
            gte_rtpt();
            gte_stsxy3_gt3(p);
            gte_ldv0(&v[3]);
            gte_rtps();
            gte_stsxy(&p->x3);
            p->u0 = x & 0x3F;
            p->v0 = y;
            p->u1 = (x & 0x3F) + w;
            p->v1 = y;
            p->u2 = x & 0x3F;
            p->v2 = y + h;
            p->u3 = (x & 0x3F) + w;
            p->v3 = y + h;
            p->r0 = 0x80 - ((v[0].vz << 4) >> 8);
            p->g0 = 0x80 - ((v[0].vz << 4) >> 8);
            p->b0 = 0x80 - ((v[0].vz << 4) >> 8);
            p->r1 = 0x80 - ((v[1].vz << 4) >> 8);
            p->g1 = 0x80 - ((v[1].vz << 4) >> 8);
            p->b1 = 0x80 - ((v[1].vz << 4) >> 8);
            p->r2 = 0x80 - ((v[2].vz << 4) >> 8);
            p->g2 = 0x80 - ((v[2].vz << 4) >> 8);
            p->b2 = 0x80 - ((v[2].vz << 4) >> 8);
            p->r3 = 0x80 - ((v[3].vz << 4) >> 8);
            p->g3 = 0x80 - ((v[3].vz << 4) >> 8);
            p->b3 = 0x80 - ((v[3].vz << 4) >> 8);
            p->tpage = (((x & 0xFFF0) + 0x1C0) & 0x3FF) >> 6 | 0x130;
            setlen(p, 12);
            p->code = 0x3C;
            AddPrim(ot + 4, p);
        }
    }
    pictureKeep(ot + 7);
}
