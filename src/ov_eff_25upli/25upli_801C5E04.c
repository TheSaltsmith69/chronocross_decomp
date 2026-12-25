#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C85BC, see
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
    u8 pad8[0xA];
    u16 h12, count;
    u8 pad16[0x6];
    u16 h1C;
    u8 pad1E[0x8];
    u16 h;
} Mesh_cent;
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
    u8 pad0[0x14];
    CVECTOR c14;
    u8 pad18[0x4];
    CVECTOR c1C;
    u8 pad20[0x6];
    s16 h26;
} Mo;

extern MATRIX D_801C8558;
extern u8 D_801C85BC[];
extern s32 D_801C85EC;
extern s32 D_801C85F4;
extern SVECTOR D_801C85F8;
extern s32 D_801C8600;
extern s32 D_801C8604;
extern s32 D_801C8608;
extern s32 D_801C860C;
extern BattleChar *D_801C8628;
extern Mesh_cent *D_801C862C;
extern SVECTOR D_801C8630;
extern SVECTOR D_801C8638;
extern Mesh_cent *D_801C8640;
extern Mesh_cent *D_801C8650[];
extern VECTOR D_801C8660[];
extern VECTOR D_801C86A0;
extern VECTOR D_801C86B0;
extern VECTOR D_801C86C0;
extern VECTOR D_801C86D0;
extern VECTOR D_801C86E0;
extern SVECTOR D_801C86F0[];
extern SVECTOR D_801C8710[];
extern VECTOR D_801C8730[];
extern SVECTOR D_801C8770[];
extern s32 D_801C8790;
extern Mesh_cent *D_801C8794;
void modelSetFlags(Mo *, s32);
void commandNextStep(void);
void groundPiecesMake(void);

void groundPaintModel(Mesh_cent *obj, Mesh_cent *ctx, s32 arg2, s32 arg3, s32 arg4);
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
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case EFC_NEXT_STEP:
        ((void (*)())commandNextStep)((s32)arg1);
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

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8558);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8578);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C857C);

/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C are
 * drawn by their handlers with the object's work area and ctx->+8. */
void groundPaintModel(Mesh_cent *obj, Mesh_cent *ctx, s32 arg2, s32 arg3, s32 arg4) {
    Cmd *c;
    SVECTOR *work;
    s32 n;
    u8 unused[8];

    c = obj->list;
    D_801C8604 = arg3;
    D_801C860C = arg2;
    *(u16 *)&D_801C8600 = obj->h;
    D_801C8608 = arg4;
    work = obj->work;
    n = *(s32 *)c;
    c = (Cmd *)((s32 *)c + 1);
    for (; n != 0; c++, n--) {
        switch (c->type) {
        case 0x24:
            groundPaintFT3(work, c->arg, (Tri *)c->data, (Cell *)*(s32 *)((u8 *)ctx + 8));
            break;
        case 0x2C:
            groundPaintFT4(work, c->arg, (Quad *)c->data, (u8 *)*(s32 *)((u8 *)ctx + 8));
            break;
        case 0x34:
            groundPaintGT3(work, c->arg, (u8 *)c->data, (u8 *)*(s32 *)((u8 *)ctx + 8));
            break;
        case 0x3C:
            groundPaintGT4(work, c->arg, (u8 *)c->data, (u8 *)*(s32 *)((u8 *)ctx + 8));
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
    s32 mode = D_801C860C;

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
    s32 ox = D_801C8604;
    s32 oz = D_801C8608;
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

    ox = D_801C8604;
    oz = D_801C8608;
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
    s32 ox = D_801C8604;
    s32 oz = D_801C8608;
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

    ox = D_801C8604;
    oz = D_801C8608;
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
    for (i = 0; i < mesh->count; i++, v++) {
        sum[0] += v->vx;
        sum[1] += v->vy;
        sum[2] += v->vz;
    }
    sum[0] /= mesh->count;
    sum[1] /= mesh->count;
    sum[2] /= mesh->count;
    out->vx = sum[0];
    out->vy = sum[1];
    out->vz = sum[2];
}

/* Builds the model matrix: move to the origin, rotate by `rot`, move back out by pos + ofs, then
   apply the camera matrix and load the result into the GTE. */
void modelRotateAbout(VECTOR *pos, SVECTOR *rot, VECTOR *ofs) {
    VECTOR v;
    MATRIX m0 = D_801C8558;
    MATRIX m1 = D_801C8558;
    MATRIX m2 = D_801C8558;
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

void commandNextStep(void) {
    s32 a;
    MATRIX *m;
    BattleChar *q;
    s32 i, t, r;

    t = D_801C85F4;
    D_801C85F4 = t + 1;
    switch (t) {
    case 1:
        D_801C86C0.vx = D_801C86C0.vz = 0;
        D_801C86C0.vy = 0xFFF38000;
        D_801C8790 = 0x7000;
        break;
    case 2:
        D_801C86C0.vx = D_801C86C0.vz = 0;
        D_801C86C0.vy = 0xA000;
        break;
    case 3:
        q = lookupTarget(0);
        D_801C8628 = q;
        if (q != 0) {
            actorGetPoint(q->actor, 0, &a, &m);
            D_801C86B0.vx = m->t[0] - 0x200;
            D_801C86B0.vy = m->t[1] - 0x400;
            D_801C86B0.vz = m->t[2] + 0x200;
            D_801C86D0.vx = D_801C86C0.vx = -((D_801C8630.vx - m->t[0] - 0x200) << 12) / 40;
            D_801C86D0.vz = D_801C86C0.vz = -((D_801C8630.vz - m->t[2] + 0x200) << 12) / 40;
            D_801C86D0.vy = 0x39;
            D_801C86D0.vx >>= 3;
            D_801C86E0.vx = 0;
            D_801C86E0.vy = 0;
            D_801C86E0.vz = 0;
            D_801C86C0.vy = 0xB00;
            D_801C86D0.vz >>= 3;
            D_801C8630.vy += (rsin(D_801C86C0.vy) * 1500) >> 12;
        }
        break;
    case 4:
        r = rsin(D_801C86C0.vy);
        D_801C86C0.vy = 0x190000;
        D_801C86D0.vy = 0x258;
        D_801C8630.vy += -(r * 1500) >> 12;
        break;
    case 5:
        for (i = 0; i < 4; i++) {
            D_801C86F0[i] = D_801C8630;
            D_801C8710[i].vx = 0;
            D_801C8710[i].vy = 0;
            D_801C8710[i].vz = 0;
            D_801C8730[i].vy = 0;
            D_801C8730[i].vx = (D_801C8660[i].vx + 0x200) << 7;
            D_801C8730[i].vz = (D_801C8660[i].vz - 0x200) << 7;
            D_801C8770[i].vx = rand() % 20 - 10;
            D_801C8770[i].vy = rand() % 30 - 15;
            D_801C8770[i].vz = rand() % 30 - 15;
        }
        genStart(resourceFind(0xA, 0x6D656B68));
        genStart(resourceFind(0xA, 0x6B617262));
        genStart(resourceFind(0xA, 0x7467696C));
        break;
    }
    D_801C85EC = 0;
}

const s32 jtbl_801C8588_pad = 0;

void groundPiecesMake(void)
{
  Resource *p = 0;
  Actor *m;
  BattleChar *q;
  s32 o;
  s32 i;
  q = lookupCaster(0);
  D_801C8628 = q;
  if (q)
  {
    s32 a;
    s32 x;
    s32 z;
    s32 k;
    s32 t;
    s32 u;
    m = q->actor;
    a = m->rot.vy;
    k = rsin(a);
    t = k;
    u = rcos(a);
    k = -0x320;
    x = ((u + t) * k) >> 12;
    z = ((rcos(a) - rsin(a)) * k) >> 12;
    D_801C8630.vx = x + (m->pos.vx >> 12);
    D_801C8630.vy = m->pos.vy >> 12;
    D_801C8630.vz = z + (m->pos.vz >> 12);
    D_801C8630.vx = (D_801C8630.vx >> 10) << 10;
    D_801C8630.vz = (D_801C8630.vz >> 10) << 10;
    D_801C8630.vx = 0;
    D_801C8630.vy = 0;
    D_801C8630.vx = 0x400;
    D_801C8638 = D_801C8630;
  }
  while ((p = resourceFindNext(p, 0x13, 0)) != 0)
  {
    D_801C862C = resourceData(p);
    D_801C862C->h12 = 1;
    D_801C862C->h1C = 0x64;
  }

  for (i = 0; i < 4; i++)
  {
    while ((p = resourceFindNext(p, 0xE, ((i + 0x31) << 8) + 0x757A0038)) != 0)
    {
      D_801C8650[i] = resourceData(p);
      groundPaintModel(D_801C8650[i], D_801C862C, 2, D_801C8630.vx, D_801C8630.vz);
      meshCenter(D_801C8650[i], &D_801C8660[i]);
    }

  }

  while ((p = resourceFindNext(p, 0xE, 0x757A3538)) != 0)
  {
    D_801C8794 = resourceData(p);
    groundPaintModel(D_801C8794, D_801C862C, 2, D_801C8630.vx, D_801C8630.vz);
  }

  while ((p = resourceFindNext(p, 0xE, 0x33686168)) != 0)
  {
    D_801C8640 = resourceData(p);
    groundPaintModel(D_801C8640, D_801C862C, 1, D_801C8630.vx, D_801C8630.vz);
  }

  p = resourceFind(0xA, 0x30303531);
  if (p)
  {
    genSetPos(p, &D_801C8630);
  }
  p = resourceFind(0xA, 0x30303631);
  if (p)
  {
    genSetPos(p, &D_801C8630);
  }
  D_801C86A0.vx = -0x200;
  D_801C86A0.vy = 0x400;
  D_801C86A0.vz = 0x200;
  D_801C85F8.vx = D_801C8630.vx - 0x400;
  D_801C85F8.vz = D_801C8630.vx;
  D_801C85F8.vy = D_801C8630.vz + 0x400;
  D_801C85F8.pad = D_801C8630.vz;
}

void programStart(void) {
    D_801C85EC = 0;
    D_801C85F4 = 0;
    D_801C8790 = 0;
    D_801C8630.vx = 0;
    D_801C8630.vy = 0;
    D_801C8630.vz = 0;
    groundPiecesMake();
    toolsAddCommands(D_801C85BC);
    effectScriptStart();
}

#define ROT0_h797C { a.vx = 0; a.vy = 0; a.vz = 0; }

#define POS_h797C(v) { p.vx = (v).vx; p.vy = (v).vy; p.vz = (v).vz; }

void programFrame(void) {
    SVECTOR a;
    VECTOR p;
    SVECTOR v;
    s32 i;
    Resource *q;

    D_801C85EC += D_1F800010;
    for (i = 0; i < 4; i++) {
        ((Mo *)D_801C8650[i])->c1C = ((Mo *)D_801C862C)->c14;
    }
    ((Mo *)D_801C8794)->c1C = ((Mo *)D_801C862C)->c14;
    switch (D_801C85F4) {
    case 0:
        for (i = 0; i < 4; i++) {
            ROT0_h797C
            POS_h797C(D_801C8630)
            modelRotateAbout(&p, &a, &p);
            ((Mo *)D_801C8650[i])->h26 = 0x64;
            modelDraw((Model *)((Mo **)D_801C8650)[i], D_8007EE0C);
        }
        ROT0_h797C
        POS_h797C(D_801C8630)
        modelRotateAbout(&p, &a, &p);
        D_801C8794->h = 0x64;
        break;
    case 1:
        a.vx = rand() % 40;
        a.vy = rand() % 40;
        a.vz = rand() % 40;
        POS_h797C(D_801C8630)
        modelRotateAbout(&D_801C86A0, &a, &p);
        for (i = 0; i < 4; i++) {
            ((Mo *)D_801C8650[i])->h26 = 0x64;
            modelDraw((Model *)((Mo **)D_801C8650)[i], D_8007EE0C);
        }
        ROT0_h797C
        POS_h797C(D_801C8630)
        modelRotateAbout(&p, &a, &p);
        D_801C8794->h = 0x64;
        break;
    case 2:
        if (D_801C86C0.vy < 0) {
            D_801C86C0.vy += D_801C8790 * D_1F800010;
        }
        D_801C8630.vy += D_801C86C0.vy * D_1F800010 >> 12;
        ROT0_h797C
        POS_h797C(D_801C8630)
        modelRotateAbout(&D_801C86A0, &a, &p);
        for (i = 0; i < 4; i++) {
            ((Mo *)D_801C8650[i])->h26 = 0x64;
            modelDraw((Model *)((Mo **)D_801C8650)[i], D_8007EE0C);
        }
        ROT0_h797C
        POS_h797C(D_801C8638)
        modelRotateAbout(&p, &a, &p);
        D_801C8794->h = 0x8C;
        modelDrawFlags(0x20, (Model *)D_801C8794, 0, 0, D_8007EE0C, 0, 0, 0, 0, 0x808080);
        break;
    case 3:
        if (D_801C85EC >= 0x29) {
            D_801C85EC = 0;
            D_801C86C0.vy = -D_801C86C0.vy;
        }
        D_801C8630.vy += D_801C86C0.vy * D_1F800010 >> 12;
        ROT0_h797C
        POS_h797C(D_801C8630)
        modelRotateAbout(&D_801C86A0, &a, &p);
        for (i = 0; i < 4; i++) {
            ((Mo *)D_801C8650[i])->h26 = 0;
            modelDraw((Model *)((Mo **)D_801C8650)[i], D_8007EE0C);
        }
        ROT0_h797C
        POS_h797C(D_801C8638)
        modelRotateAbout(&p, &a, &p);
        D_801C8794->h = 0x8C;
        modelDrawFlags(0x20, (Model *)D_801C8794, 0, 0, D_8007EE0C, 0, 0, 0, 0, 0x808080);
        break;
    case 4:
        D_801C8630.vx += D_801C86C0.vx * D_1F800010 >> 12;
        D_801C8630.vz += D_801C86C0.vz * D_1F800010 >> 12;
        D_801C86C0.vy += D_801C86D0.vy * D_1F800010;
        a.vx = D_801C86E0.vx * D_801C85EC;
        a.vy = D_801C86E0.vy * D_801C85EC;
        a.vz = D_801C86E0.vz * D_801C85EC;
        p.vx = D_801C8630.vx;
        p.vy = D_801C8630.vy + (-(rsin(D_801C86C0.vy) * 1500) >> 12);
        p.vz = D_801C8630.vz;
        modelRotateAbout(&D_801C86A0, &a, &p);
        for (i = 0; i < 4; i++) {
            ((Mo *)D_801C8650[i])->h26 = 0;
            modelDraw((Model *)((Mo **)D_801C8650)[i], D_8007EE0C);
        }
        ROT0_h797C
        POS_h797C(D_801C8638)
        modelRotateAbout(&p, &a, &p);
        D_801C8794->h = 0x8C;
        modelDrawFlags(0x20, (Model *)D_801C8794, 0, 0, D_8007EE0C, 0, 0, 0, 0, 0x808080);
        break;
    case 5:
        D_801C8630.vy += D_801C86C0.vy * D_1F800010 >> 12;
        if (D_801C8630.vy > D_801C86B0.vy) {
            ((void (*)())commandNextStep)(0);
        }
        D_801C86C0.vy += D_801C86D0.vy * D_1F800010;
        a.vx = D_801C86E0.vx * D_801C85EC;
        a.vy = D_801C86E0.vy * D_801C85EC;
        a.vz = D_801C86E0.vz * D_801C85EC;
        POS_h797C(D_801C8630)
        modelRotateAbout(&D_801C86A0, &a, &p);
        for (i = 0; i < 4; i++) {
            ((Mo *)D_801C8650[i])->h26 = 0;
            modelDraw((Model *)((Mo **)D_801C8650)[i], D_8007EE0C);
        }
        ROT0_h797C
        POS_h797C(D_801C8638)
        modelRotateAbout(&p, &a, &p);
        D_801C8794->h = 0x8C;
        modelDrawFlags(0x20, (Model *)D_801C8794, 0, 0, D_8007EE0C, 0, 0, 0, 0, 0x808080);
        break;
    case 6:
        for (i = 0; i < 4; i++) {
            D_801C86F0[i].vx += D_801C8730[i].vx * D_1F800010 >> 12;
            D_801C86F0[i].vy += D_801C8730[i].vy * D_1F800010 >> 12;
            D_801C86F0[i].vz += D_801C8730[i].vz * D_1F800010 >> 12;
            if (D_801C86F0[i].vy > 0) {
                q = resourceFind(0xA, 0x306D656B);
                if (q) {
                    D_801C86F0[i].vy = 0;
                    genSetPos(q, &D_801C86F0[i]);
                    genMakeParticle(resourceData(q));
                }
                modelSetFlags((Mo *)((Mo **)D_801C8650)[i], 1);
            }
            D_801C8730[i].vy += D_1F800010 * 0x3000;
            a.vx = D_801C8770[i].vx * D_801C85EC;
            a.vy = D_801C8770[i].vy * D_801C85EC;
            a.vz = D_801C8770[i].vz * D_801C85EC;
            POS_h797C(D_801C86F0[i])
            modelRotateAbout(&D_801C8660[i], &a, &p);
            ((Mo *)D_801C8650[i])->h26 = 0;
            modelDraw((Model *)((Mo **)D_801C8650)[i], D_8007EE0C);
        }
        ROT0_h797C
        POS_h797C(D_801C8638)
        modelRotateAbout(&p, &a, &p);
        D_801C8794->h = 0x8C;
        modelDrawFlags(0x20, (Model *)D_801C8794, 0, 0, D_8007EE0C, 0, 0, 0, 0, 0x808080);
        break;
    }
    v.vx = D_801C8630.vx - 0x200;
    v.vz = D_801C8630.vz + 0x200;
    v.vy = D_801C8630.vy + 0x400;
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
    SetRotMatrix(D_8007ED6C);
    SetTransMatrix(D_8007ED6C);
    groundDrawWithHole((Ground *)D_801C862C, D_8007EE0C, (s16 *)&D_801C85F8);
}

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C85BC);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C85EC);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C85F4);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C85F8);

s32 D_801C8600 RODATA = 0;

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8604);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8608);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C860C);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8628);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C862C);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8630);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8638);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8640);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8650);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8660);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C86A0);

void programEnd(void) {
    D_801C862C->h12 = 0;
}

VECTOR D_801C86B0 RODATA = {0};

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C86C0);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C86C4);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C86D0);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C86D4);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C86E0);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C86F0);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8710);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8730);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8770);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8790);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8794);
