#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
/* Effect entry: mode 0 and 1 run the start/end hooks; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C7894();
        break;
    case 1:
        func_801C7BC8();
        break;
    case 2:
        func_801C850C();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { u16 type; u16 arg; s32 data; } Cmd_b;
typedef struct {
    s32 *list;
    u8 *work;
    u8 pad[0x1E];
    u16 h;
} Obj_b;
extern u16 D_801C85E0;
extern s32 D_801C85E4;
extern s32 D_801C85E8;
extern s32 D_801C85EC;
void func_801C6294_b(u8 *, s32, s32, s32) asm("func_801C6294");
void func_801C6548_b(u8 *, s32, s32, s32) asm("func_801C6548");
void func_801C6884_b(u8 *, s32, s32, s32) asm("func_801C6884");
void func_801C6B40_b(u8 *, s32, s32, s32) asm("func_801C6B40");

/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C are
 * drawn by their handlers with the object's work area and ctx->+8. */
void func_801C5E9C(Obj_b *obj, u8 *ctx, s32 arg2, s32 arg3, s32 arg4) {
    Cmd_b *c;
    u8 *work;
    s32 n;
    u8 unused[8];

    c = (Cmd_b *)obj->list;
    D_801C85E4 = arg3;
    D_801C85EC = arg2;
    D_801C85E0 = obj->h;
    D_801C85E8 = arg4;
    work = obj->work;
    n = *(s32 *)c;
    c = (Cmd_b *)((s32 *)c + 1);
    for (; n != 0; c++, n--) {
        switch (c->type) {
        case 0x24:
            func_801C6294_b(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x2C:
            func_801C6548_b(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x34:
            func_801C6884_b(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x3C:
            func_801C6B40_b(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h5FEC_h5FDC;
extern s32 D_801C85EC_h5FDC asm("D_801C85EC");
void func_801C5FDC(s32 a0, s32 a1, SV_h5FEC_h5FDC *a2, u8 *a3, u8 *a4, u8 *a5) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z, uv;
    u8 u, v;
    u16 v2;
    s32 mode = D_801C85EC_h5FDC;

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
    u0 = (((a3[0+8] - a3[0]) * dy) >> 12) + a3[0];
    v0 = (((a3[1+8] - a3[1]) * dy) >> 12) + a3[1];
    u1 = (((a3[4+6] - a3[4]) * dy) >> 12) + a3[4];
    v1 = (((a3[5+6] - a3[5]) * dy) >> 12) + a3[5];
    r0 = (((a3[12+8] - a3[12]) * dy) >> 12) + a3[12];
    g0 = (((a3[13+8] - a3[13]) * dy) >> 12) + a3[13];
    b0 = (((a3[14+8] - a3[14]) * dy) >> 12) + a3[14];
    r1 = (((a3[16+8] - a3[16]) * dy) >> 12) + a3[16];
    g1 = (((a3[17+8] - a3[17]) * dy) >> 12) + a3[17];
    b1 = (((a3[18+8] - a3[18]) * dy) >> 12) + a3[18];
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

typedef struct { s16 vx, vy, vz, pad; } SVec_h6294;
typedef struct {
    s32 f0;
    u8 uv0[2];
    u16 clut;
    u8 uv1[2];
    u16 tpage;
    u8 uv2[2];
    u16 i2;
    u16 i0;
    u16 i1;
} Tri_h6294;
typedef struct {
    u16 f0;
    u16 clut;
    u16 f4;
    u16 tpage;
    u8 pad[0x14];
} Cell_h6294;
extern s32 D_801C85E4_h6294 asm("D_801C85E4");
extern s32 D_801C85E8_h6294 asm("D_801C85E8");
void func_801C5FDC_h6294(s32, s32, SVec_h6294 *, Cell_h6294 *, u8 *, Tri_h6294 *) asm("func_801C5FDC");
/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void func_801C6294(SVec_h6294 *verts, u16 count, Tri_h6294 *tri, Cell_h6294 *grid) {
    SVec_h6294 v[3];
    u8 unused[0x30];
    s32 ox = D_801C85E4_h6294;
    s32 oz = D_801C85E8_h6294;
    s32 cx, cz;
    Cell_h6294 *cell;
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
        func_801C5FDC_h6294(cx, cz, &v[0], cell, tri->uv0, tri);
        func_801C5FDC_h6294(cx, cz, &v[1], cell, tri->uv1, tri);
        func_801C5FDC_h6294(cx, cz, &v[2], cell, tri->uv2, tri);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SVec_d;
typedef struct {
    u8 pad0[6];
    u16 a;
    u8 pad8[2];
    u16 b;
    u8 padC[4];
    u16 idx[4];
} Quad_d;
extern s32 D_801C85E4;
extern s32 D_801C85E8;
void func_801C5FDC_d(s32, s32, SVec_d *, u8 *, u8 *, Quad_d *) asm("func_801C5FDC");

/* Draw `count` quads: fetch the four vertices, shift them by the global offsets, find the grid
 * cell of their centre and draw each corner against that cell. */
void func_801C6548(SVec_d *verts, u16 count, Quad_d *q, u8 *grid) {
    SVec_d v[4];
    u8 unused[48];
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    u8 *cell;
    s32 n;

    ox = D_801C85E4;
    oz = D_801C85E8;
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
        cell = grid + (cx + -cz * 10) * 28;
        func_801C5FDC_d(cx, cz, &v[0], cell, (u8 *)q + 4, q);
        func_801C5FDC_d(cx, cz, &v[1], cell, (u8 *)q + 8, q);
        func_801C5FDC_d(cx, cz, &v[2], cell, (u8 *)q + 0xC, q);
        func_801C5FDC_d(cx, cz, &v[3], cell, (u8 *)q + 0xE, q);
        q->a = *(u16 *)(cell + 2);
        q->b = *(u16 *)(cell + 6);
    }
}

/* near-twin of func_801C6884 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_b6;
extern s32 D_801C85E4_b709 asm("D_801C85E4");
extern s32 D_801C85E8_b709 asm("D_801C85E8");
void func_801C5FDC_b6_b709(s32, s32, SVec_b6 *, u8 *, s32 *, s32 *) asm("func_801C5FDC");
/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let func_801C5FDC fit each vertex to that cell. */
void func_801C6884(SVec_b6 *verts, s32 count, u8 *tri, u8 *grid) {
    s32 ox = D_801C85E4_b709;
    s32 oz = D_801C85E8_b709;
    SVec_b6 v[3];
    u8 unused[48];
    s32 cx, cz;
    u8 *cell;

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
            cell = grid + (cx + -cz * 10) * 0x1C;
            func_801C5FDC_b6_b709(cx, cz, &v[0], cell, (s32 *)(tri + 0xC), (s32 *)tri);
            func_801C5FDC_b6_b709(cx, cz, &v[1], cell, (s32 *)(tri + 0x10), (s32 *)(tri + 4));
            func_801C5FDC_b6_b709(cx, cz, &v[2], cell, (s32 *)(tri + 0x14), (s32 *)(tri + 8));
            count--;
            *(u16 *)(tri + 0xE) = *(u16 *)(cell + 2);
            *(u16 *)(tri + 0x12) = *(u16 *)(cell + 6);
            tri += 0x1C;
        } while (count != 0);
    }
}

/* near-twin of func_801C6DB0 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_h3;
extern s32 D_801C7DF0_h3_1C85E4_b711 asm("D_801C85E4");
extern s32 D_801C7DF4_h3_1C85E8_b711 asm("D_801C85E8");
void func_801C624C_h3_1C5FDC_b711(s32, s32, Vec_h3 *, u8 *, u8 *, u8 *) asm("func_801C5FDC");
/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void func_801C6B40(Vec_h3 *verts, u16 count, u8 *quad, u8 *grid) {
    Vec_h3 v0, v1, v2, v3;
    u8 unused[48];
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    u8 *cell;

    ox = D_801C7DF0_h3_1C85E4_b711;
    oz = D_801C7DF4_h3_1C85E8_b711;
    n = count;
    while (n != 0) {
        v0 = verts[*(u16 *)(quad + 0x1C)];
        v1 = verts[*(u16 *)(quad + 0x1E)];
        v2 = verts[*(u16 *)(quad + 0x20)];
        v3 = verts[*(u16 *)(quad + 0x22)];
        v0.x += 0x1400;
        v0.z -= 0x1400;
        v1.x += 0x1400;
        v1.z -= 0x1400;
        v2.x += 0x1400;
        v2.z -= 0x1400;
        v3.x += 0x1400;
        v3.z -= 0x1400;
        v0.x += ox;
        v0.z += oz;
        v1.x += ox;
        v1.z += oz;
        v2.x += ox;
        v2.z += oz;
        v3.x += ox;
        v3.z += oz;
        cx = (v0.x + v1.x + v2.x + v3.x) / 4096;
        cz = (v0.z + v1.z + v2.z + v3.z) / 4096;
        cell = grid + (cx + -cz * 10) * 0x1C;
        func_801C624C_h3_1C5FDC_b711(cx, cz, &v0, cell, quad + 0x10, quad);
        func_801C624C_h3_1C5FDC_b711(cx, cz, &v1, cell, quad + 0x14, quad + 4);
        func_801C624C_h3_1C5FDC_b711(cx, cz, &v2, cell, quad + 0x18, quad + 8);
        func_801C624C_h3_1C5FDC_b711(cx, cz, &v3, cell, quad + 0x1A, quad + 0xC);
        n--;
        *(u16 *)(quad + 0x12) = *(u16 *)(cell + 2);
        *(u16 *)(quad + 0x16) = *(u16 *)(cell + 6);
        quad += 0x24;
    }
}

/* near-twin of func_801C6E98 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vert_cent;
typedef struct { u8 pad0[4]; Vert_cent *verts; u8 pad8[0xC]; u16 count; } Mesh_cent;
void *memset_c_b0_b701(void *, s32, s32) asm("memset");
/* Centre of a mesh's vertices: the average of their x, y and z. */
void func_801C6E88(Mesh_cent *mesh, s32 *out) {
    s32 sum[4];
    Vert_cent *v;
    s32 i;

    memset_c_b0_b701(sum, 0, sizeof(sum));
    v = mesh->verts;
    for (i = 0; i < mesh->count; i++, v++) {
        sum[0] += v->x;
        sum[1] += v->y;
        sum[2] += v->z;
    }
    sum[0] /= mesh->count;
    sum[1] /= mesh->count;
    sum[2] /= mesh->count;
    out[0] = sum[0];
    out[1] = sum[1];
    out[2] = sum[2];
}

/* near-twin of func_801C6FA4 (0 immediates changed) */
typedef struct { s16 m[3][3]; s32 t[3]; } Mat_g4;
typedef struct { s32 x, y, z; } Vec3_g4;
extern Mat_g4 D_801C79D0_g4_1C85A8_b725 asm("D_801C85A8");
extern Mat_g4 *D_8007ED6C_g4_b725 asm("D_8007ED6C");
void func_80026404_g4_b725(Mat_g4 *, Vec3_g4 *) asm("func_80026404");
void RotMatrix_g4_b725(void *, Mat_g4 *) asm("RotMatrix");
void CompMatrix_g4_b725(Mat_g4 *, Mat_g4 *, Mat_g4 *) asm("CompMatrix");
void SetRotMatrix_g4_b725(Mat_g4 *) asm("SetRotMatrix");
void SetTransMatrix_g4_b725(Mat_g4 *) asm("SetTransMatrix");
/* Builds the model matrix: move to the origin, rotate by `rot`, move back out by pos + ofs, then
   apply the camera matrix and load the result into the GTE. */
void func_801C6F94(Vec3_g4 *pos, void *rot, Vec3_g4 *ofs) {
    Vec3_g4 v;
    Mat_g4 m0 = D_801C79D0_g4_1C85A8_b725;
    Mat_g4 m1 = D_801C79D0_g4_1C85A8_b725;
    Mat_g4 m2 = D_801C79D0_g4_1C85A8_b725;
    Mat_g4 out;

    v.x = -pos->x;
    v.y = -pos->y;
    v.z = -pos->z;
    func_80026404_g4_b725(&m0, &v);
    RotMatrix_g4_b725(rot, &m1);
    v.x = pos->x + ofs->x;
    v.y = pos->y + ofs->y;
    v.z = pos->z + ofs->z;
    func_80026404_g4_b725(&m2, &v);
    CompMatrix_g4_b725(&m1, &m0, &out);
    CompMatrix_g4_b725(&m2, &out, &out);
    CompMatrix_g4_b725(D_8007ED6C_g4_b725, &out, &out);
    SetRotMatrix_g4_b725(&out);
    SetTransMatrix_g4_b725(&out);
}

typedef struct { s16 x, y, z, w; } Sv_h7178;
typedef struct { s32 x, y, z, w; } Vc_h7178;
typedef struct { u8 p[0x12]; s16 h12; u8 p1[8]; s16 h1C; u8 p2[8]; s16 h26; } Mo_h7178;
extern s32 func_8004208C_h7178(s32, s32, s32) asm("func_8004208C");
extern Mo_h7178 *func_80041F6C_h7178(s32) asm("func_80041F6C");
extern Mo_h7178 *D_801C860C_h7178 asm("D_801C860C");
extern Mo_h7178 *D_801C8620_h7178[] asm("D_801C8620");
extern Mo_h7178 *D_801C8650_h7178[] asm("D_801C8650");
extern Mo_h7178 *D_801C8678_h7178 asm("D_801C8678");
extern Mo_h7178 *D_801C8610_h7178 asm("D_801C8610");
extern Mo_h7178 *D_801C867C_h7178 asm("D_801C867C");
extern Mo_h7178 *D_801C89C0_h7178 asm("D_801C89C0");
extern Sv_h7178 D_801C88B8_h7178 asm("D_801C88B8");
extern void func_801C5E9C_h7178(Mo_h7178 *, Mo_h7178 *, s32, s32, s32) asm("func_801C5E9C");
extern void func_801C6E88_h7178(Mo_h7178 *, Vc_h7178 *) asm("func_801C6E88");
extern Vc_h7178 D_801C8680_h7178[] asm("D_801C8680");
extern Vc_h7178 D_801C8720_h7178[] asm("D_801C8720");
extern Sv_h7178 D_801C87C0_h7178[] asm("D_801C87C0");
extern Sv_h7178 D_801C8810_h7178[] asm("D_801C8810");
extern s32 D_801C8890_h7178[] asm("D_801C8890");
extern s32 D_801C8860_h7178[] asm("D_801C8860");
extern s32 rand_h7178(void) asm("rand");
void func_801C7178(void) {
    s32 e, i;

    e = 0;
    while ((e = func_8004208C_h7178(e, 0x13, 0)) != 0) {
        D_801C860C_h7178 = func_80041F6C_h7178(e);
        D_801C860C_h7178->h12 = 1;
        D_801C860C_h7178->h1C = 0x64;
    }
    for (i = 0; i < 10; i++) {
        while ((e = func_8004208C_h7178(e, 0xE, ((i + 0x30) << 16) + 0x306D)) != 0) {
            D_801C8620_h7178[i] = func_80041F6C_h7178(e);
            D_801C8620_h7178[i]->h26 = 0x64;
            func_801C5E9C_h7178(D_801C8620_h7178[i], D_801C860C_h7178, 1, D_801C88B8_h7178.x, D_801C88B8_h7178.z);
            func_801C6E88_h7178(D_801C8620_h7178[i], &D_801C8680_h7178[i]);
            D_801C87C0_h7178[i].x = rand_h7178() % 200 - 100;
            D_801C87C0_h7178[i].y = rand_h7178() % 200 - 100;
            D_801C87C0_h7178[i].z = rand_h7178() % 200 - 100;
            D_801C8810_h7178[i].x = rand_h7178() % 100 - 50;
            D_801C8810_h7178[i].y = rand_h7178() % 100 - 50;
            D_801C8810_h7178[i].z = rand_h7178() % 100 - 50;
            D_801C8890_h7178[i] = -rand_h7178() % 100 - 50;
            D_801C8860_h7178[i] = 0;
        }
    }
    while ((e = func_8004208C_h7178(e, 0xE, 0x756B6177)) != 0) {
        D_801C8678_h7178 = func_80041F6C_h7178(e);
        D_801C8678_h7178->h26 = 0x64;
        func_801C5E9C_h7178(D_801C8678_h7178, D_801C860C_h7178, 1, D_801C88B8_h7178.x, D_801C88B8_h7178.z);
    }
    while ((e = func_8004208C_h7178(e, 0xE, 0x65686168)) != 0) {
        D_801C8610_h7178 = func_80041F6C_h7178(e);
        func_801C5E9C_h7178(D_801C8610_h7178, D_801C860C_h7178, 1, D_801C88B8_h7178.x, D_801C88B8_h7178.z);
    }
    while ((e = func_8004208C_h7178(e, 0xE, 0x30306D68)) != 0) {
        D_801C8610_h7178 = func_80041F6C_h7178(e);
        func_801C5E9C_h7178(D_801C8610_h7178, D_801C860C_h7178, 1, D_801C88B8_h7178.x, D_801C88B8_h7178.z);
    }
    while ((e = func_8004208C_h7178(e, 0xE, 0x31306D68)) != 0) {
        D_801C8610_h7178 = func_80041F6C_h7178(e);
        func_801C5E9C_h7178(D_801C8610_h7178, D_801C860C_h7178, 1, D_801C88B8_h7178.x, D_801C88B8_h7178.z);
    }
    while ((e = func_8004208C_h7178(e, 0xE, 0x61306D68)) != 0) {
        D_801C8610_h7178 = func_80041F6C_h7178(e);
        func_801C5E9C_h7178(D_801C8610_h7178, D_801C860C_h7178, 1, D_801C88B8_h7178.x, D_801C88B8_h7178.z);
    }
    while ((e = func_8004208C_h7178(e, 0xE, 0x62306D68)) != 0) {
        D_801C8610_h7178 = func_80041F6C_h7178(e);
        func_801C5E9C_h7178(D_801C8610_h7178, D_801C860C_h7178, 1, D_801C88B8_h7178.x, D_801C88B8_h7178.z);
    }
    while ((e = func_8004208C_h7178(e, 0xE, 0x61316D68)) != 0) {
        D_801C8610_h7178 = func_80041F6C_h7178(e);
        func_801C5E9C_h7178(D_801C8610_h7178, D_801C860C_h7178, 1, D_801C88B8_h7178.x, D_801C88B8_h7178.z);
    }
    while ((e = func_8004208C_h7178(e, 0xE, 0x62316D68)) != 0) {
        D_801C8610_h7178 = func_80041F6C_h7178(e);
        func_801C5E9C_h7178(D_801C8610_h7178, D_801C860C_h7178, 1, D_801C88B8_h7178.x, D_801C88B8_h7178.z);
    }
    for (i = 0; i < 10; i++) {
        while ((e = func_8004208C_h7178(e, 0xE, ((i + 0x30) << 16) + 0x316D)) != 0) {
            D_801C8650_h7178[i] = func_80041F6C_h7178(e);
            D_801C8650_h7178[i]->h26 = 0x64;
            func_801C5E9C_h7178(D_801C8650_h7178[i], D_801C860C_h7178, 2, D_801C88B8_h7178.x, D_801C88B8_h7178.z);
            func_801C6E88_h7178(D_801C8650_h7178[i], &D_801C8720_h7178[i]);
        }
    }
    while ((e = func_8004208C_h7178(e, 0xE, 0x316B6177)) != 0) {
        D_801C867C_h7178 = func_80041F6C_h7178(e);
        D_801C867C_h7178->h26 = 0x64;
        func_801C5E9C_h7178(D_801C867C_h7178, D_801C860C_h7178, 2, D_801C88B8_h7178.x, D_801C88B8_h7178.z);
    }
    while ((e = func_8004208C_h7178(e, 0x1A, 0x64616564)) != 0) {
        D_801C89C0_h7178 = func_80041F6C_h7178(e);
    }
}

typedef struct { s16 x, y, z, w; } S4_h7894;
typedef struct { s32 x, y, z, w; } V4_h7894;
typedef struct { u8 p[0x2A]; s16 h2A; u8 p1[0x58]; V4_h7894 t84; u8 p2[0x10]; S4_h7894 sA4; s16 hAC, hAE, hB0; } Mo_h7894;
extern void func_801C7894_h7894(void) asm("func_801C7894");
extern Mo_h7894 **func_800309D0_h7894(s32) asm("func_800309D0");
extern Mo_h7894 **D_801C8608_h7894 asm("D_801C8608");
extern Mo_h7894 *D_801C85F0_h7894[] asm("D_801C85F0");
extern volatile s32 D_801C85D8_h7894 asm("D_801C85D8");
extern s32 D_801C85D0_h7894 asm("D_801C85D0");
extern s32 D_801C85DC_h7894 asm("D_801C85DC");
extern V4_h7894 D_801C88D0_h7894[] asm("D_801C88D0");
extern S4_h7894 D_801C8930_h7894[] asm("D_801C8930");
extern S4_h7894 D_801C8960_h7894[] asm("D_801C8960");
extern s32 D_801C8990_h7894[] asm("D_801C8990");
extern S4_h7894 D_801C88B8_h7894 asm("D_801C88B8");
extern void func_8002B070_h7894(S4_h7894 *, s32, S4_h7894 *, S4_h7894 *, S4_h7894 *) asm("func_8002B070");
extern void func_801C7178_h7894(void) asm("func_801C7178");
extern s32 D_801C88C0_h7894 asm("D_801C88C0");
extern s32 func_80041F0C_h7894(s32, s32) asm("func_80041F0C");
extern void func_8003B490_h7894(s32, S4_h7894 *) asm("func_8003B490");
extern void func_8002E5B8_h7894(void) asm("func_8002E5B8");
void func_801C7894_h7894(void) {
    S4_h7894 a, c;
    S4_h7894 v[10];
    s32 i;
    Mo_h7894 *m, **q;

    D_801C85D0_h7894 = 0;
    D_801C85DC_h7894 = 0;
    D_801C85D8_h7894 = 0;
    i = 0;
    while ((D_801C8608_h7894 = func_800309D0_h7894(i)) != 0) {
        q = func_800309D0_h7894(i);
        m = *q;
        D_801C8608_h7894 = q;
        D_801C85F0_h7894[D_801C85D8_h7894] = m;
        D_801C85D8_h7894++;
        v[i].x = m->t84.x >> 12;
        v[i].y = m->t84.y >> 12;
        v[i].z = m->t84.z >> 12;
        D_801C88D0_h7894[i] = m->t84;
        D_801C8930_h7894[i] = m->sA4;
        D_801C8960_h7894[i].x = (D_801C88B8_h7894.x - v[i].x) >> 8;
        D_801C8960_h7894[i].z = (D_801C88B8_h7894.z - v[i].z) >> 8;
        D_801C8990_h7894[i] = 0;
        i++;
    }
    if (i) {
        func_8002B070_h7894(v, i, &D_801C88B8_h7894, &a, &c);
        D_801C88B8_h7894.x = (D_801C88B8_h7894.x >> 10) << 10;
        D_801C88B8_h7894.z = (D_801C88B8_h7894.z >> 10) << 10;
        D_801C88B8_h7894.x += 0x400;
        D_801C88B8_h7894.z += 0x400;
    } else {
        D_801C88B8_h7894.x = 0;
        D_801C88B8_h7894.z = 0;
    }
    func_801C7178_h7894();
    D_801C88C0_h7894 = func_80041F0C_h7894(0xA, 0x31);
    func_8003B490_h7894(D_801C88C0_h7894, &D_801C88B8_h7894);
    D_801C88C0_h7894 = func_80041F0C_h7894(0xA, 0x32);
    func_8003B490_h7894(D_801C88C0_h7894, &D_801C88B8_h7894);
    D_801C88C0_h7894 = func_80041F0C_h7894(0xA, 0x33);
    func_8003B490_h7894(D_801C88C0_h7894, &D_801C88B8_h7894);
    D_801C88C0_h7894 = func_80041F0C_h7894(0xA, 0x34);
    func_8003B490_h7894(D_801C88C0_h7894, &D_801C88B8_h7894);
    D_801C88C0_h7894 = func_80041F0C_h7894(0xA, 0x35);
    func_8003B490_h7894(D_801C88C0_h7894, &D_801C88B8_h7894);
    D_801C88C0_h7894 = func_80041F0C_h7894(0xA, 0x36);
    func_8003B490_h7894(D_801C88C0_h7894, &D_801C88B8_h7894);
    a = D_801C88B8_h7894;
    a.y = -0x1388;
    D_801C88C0_h7894 = func_80041F0C_h7894(0xA, 0x37);
    func_8003B490_h7894(D_801C88C0_h7894, &a);
    D_801C88C0_h7894 = func_80041F0C_h7894(0xA, 0x38);
    func_8003B490_h7894(D_801C88C0_h7894, &a);
    func_8002E5B8_h7894();
}

typedef struct { s16 x, y, z, w; } Sv_h7BC8;
typedef struct { s16 x0, y0, x1, y1; } Rc_h7BC8;
typedef struct { s32 x, y, z, w; } Vc_h7BC8;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h7BC8;
typedef struct { u8 r, g, b, c; } Cv_h7BC8;
typedef struct { u8 p[0x12]; s16 h12; Cv_h7BC8 c14; u8 p1[4]; Cv_h7BC8 c1C; } Mo_h7BC8;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[0x60]; s32 x, y, z; u8 p2[0x14]; Sv_h7BC8 rA4; } Md_h7BC8;
extern Mo_h7BC8 *D_801C860C_h7BC8 asm("D_801C860C");
extern Mo_h7BC8 *D_801C8678_h7BC8 asm("D_801C8678");
extern Mo_h7BC8 *D_801C867C_h7BC8 asm("D_801C867C");
extern Mo_h7BC8 *D_801C8650_h7BC8[] asm("D_801C8650");
extern Mo_h7BC8 *D_801C8620_h7BC8[] asm("D_801C8620");
extern s32 D_801C85D0_h7BC8 asm("D_801C85D0");
extern s16 D_1F800010_h7BC8 asm("D_1F800010");
extern Rc_h7BC8 D_801C85C8_h7BC8 asm("D_801C85C8");
extern Sv_h7BC8 D_801C88B8_h7BC8 asm("D_801C88B8");
extern s32 D_801C85DC_h7BC8 asm("D_801C85DC");
extern void func_801C6F94_h7BC8(Vc_h7BC8 *, Sv_h7BC8 *, Vc_h7BC8 *) asm("func_801C6F94");
extern void func_8001C4A0_h7BC8(s32, Mo_h7BC8 *, Mo_h7BC8 *, s16, s32, s32, s32, Sv_h7BC8 *, s32, s32) asm("func_8001C4A0");
extern s32 D_8007EE0C_h7BC8 asm("D_8007EE0C");
extern Mt_h7BC8 *D_8007ED6C_h7BC8 asm("D_8007ED6C");
extern void SetRotMatrix_h7BC8(Mt_h7BC8 *) asm("SetRotMatrix");
extern void SetTransMatrix_h7BC8(Mt_h7BC8 *) asm("SetTransMatrix");
extern void func_800A3FA4_h7BC8(Mo_h7BC8 *, s32, Rc_h7BC8 *) asm("func_800A3FA4");
extern Md_h7BC8 **D_801C8608_h7BC8 asm("D_801C8608");
extern Md_h7BC8 **func_800309D0_h7BC8(s32) asm("func_800309D0");
extern void func_8009635C_h7BC8(Md_h7BC8 *, s32, s32) asm("func_8009635C");
extern void func_80090E44_h7BC8(Mo_h7BC8 *, s32) asm("func_80090E44");
extern Vc_h7BC8 D_801C8680_h7BC8[] asm("D_801C8680");
extern Sv_h7BC8 D_801C87C0_h7BC8[] asm("D_801C87C0");
extern Sv_h7BC8 D_801C8810_h7BC8[] asm("D_801C8810");
extern s32 D_801C8860_h7BC8[] asm("D_801C8860");
extern s32 D_801C8890_h7BC8[] asm("D_801C8890");
extern s32 D_801C85D8_h7BC8 asm("D_801C85D8");
extern Md_h7BC8 *D_801C85F0_h7BC8[] asm("D_801C85F0");
extern Sv_h7BC8 D_801C8960_h7BC8[] asm("D_801C8960");
extern Vc_h7BC8 D_801C88D0_h7BC8[] asm("D_801C88D0");
extern Sv_h7BC8 D_801C8930_h7BC8[] asm("D_801C8930");
extern s32 D_801C88C0_h7BC8 asm("D_801C88C0");
extern s32 func_80041F0C_h7BC8(s32, s32) asm("func_80041F0C");
extern void func_8003B490_h7BC8(s32, Sv_h7BC8 *) asm("func_8003B490");
extern void func_8003B594_h7BC8(s32) asm("func_8003B594");
extern s32 D_801C89C0_h7BC8 asm("D_801C89C0");
extern void func_8009B098_h7BC8(Md_h7BC8 *, s32) asm("func_8009B098");
extern void func_8009B0D8_h7BC8(Md_h7BC8 *, s32, s32) asm("func_8009B0D8");
extern void *memset_h7BC8(void *, s32, s32) asm("memset");
void func_801C7BC8(void) {
    Rc_h7BC8 r = D_801C85C8_h7BC8;
    s32 i, t, n;
    Md_h7BC8 **q, *m;

    r.x0 = D_801C88B8_h7BC8.x - 0x800;
    r.y0 = D_801C88B8_h7BC8.z + 0x800;
    r.x1 = D_801C88B8_h7BC8.x + 0x800;
    r.y1 = D_801C88B8_h7BC8.z - 0x800;
    D_801C85D0_h7BC8 += D_1F800010_h7BC8;
    t = D_801C85D0_h7BC8 * 16;
    for (i = 0; i < 10; i++) {
        D_801C8620_h7BC8[i]->c1C = D_801C860C_h7BC8->c14;
        D_801C8650_h7BC8[i]->c1C = D_801C860C_h7BC8->c14;
        D_801C8678_h7BC8->c1C = D_801C860C_h7BC8->c14;
        D_801C867C_h7BC8->c1C = D_801C860C_h7BC8->c14;
    }
    switch (D_801C85DC_h7BC8) {
    case 0: {
        Sv_h7BC8 c, a;
        Vc_h7BC8 p;

        memset_h7BC8(&c, 0, sizeof(c));
        for (i = 0; i < 10; i++) {
            a.x = D_801C87C0_h7BC8[i].x * t >> 11;
            a.y = D_801C87C0_h7BC8[i].y * t >> 11;
            a.z = D_801C87C0_h7BC8[i].z * t >> 11;
            p.x = D_801C88B8_h7BC8.x;
            p.y = D_801C88B8_h7BC8.y;
            p.z = D_801C88B8_h7BC8.z;
            func_801C6F94_h7BC8(&D_801C8680_h7BC8[i], &a, &p);
            func_8001C4A0_h7BC8(0x102, D_801C8620_h7BC8[i], D_801C8650_h7BC8[i], t * 2, D_8007EE0C_h7BC8, 0, 0, &c, 0, 0x808080);
        }
        a.x = 0;
        a.y = 0;
        a.z = 0;
        p.x = D_801C88B8_h7BC8.x;
        p.y = D_801C88B8_h7BC8.y;
        p.z = D_801C88B8_h7BC8.z;
        func_801C6F94_h7BC8(&p, &a, &p);
        func_8001C4A0_h7BC8(0x102, D_801C8678_h7BC8, D_801C867C_h7BC8, t * 2, D_8007EE0C_h7BC8, 0, 0, &c, 0, 0x808080);
        SetRotMatrix_h7BC8(D_8007ED6C_h7BC8);
        SetTransMatrix_h7BC8(D_8007ED6C_h7BC8);
        func_800A3FA4_h7BC8(D_801C860C_h7BC8, D_8007EE0C_h7BC8, &r);
        if (t >= 0x800) {
            D_801C85D0_h7BC8 = 0;
            D_801C85DC_h7BC8++;
            for (i = 0; (D_801C8608_h7BC8 = func_800309D0_h7BC8(i)) != 0; i++) {
                q = func_800309D0_h7BC8(i);
                m = *q;
                D_801C8608_h7BC8 = q;
                func_8009635C_h7BC8(m, 6, 0);
            }
        }
        break;
    }
    case 1: {
        Sv_h7BC8 a;
        Vc_h7BC8 p;

        for (i = 0; i < 10; i++) {
            D_801C87C0_h7BC8[i].x += D_801C8810_h7BC8[i].x * D_1F800010_h7BC8;
            D_801C87C0_h7BC8[i].y += D_801C8810_h7BC8[i].y * D_1F800010_h7BC8;
            D_801C87C0_h7BC8[i].z += D_801C8810_h7BC8[i].z * D_1F800010_h7BC8;
            a = D_801C87C0_h7BC8[i];
            D_801C8860_h7BC8[i] += D_801C8890_h7BC8[i] * D_1F800010_h7BC8;
            p.x = D_801C88B8_h7BC8.x;
            p.y = D_801C8860_h7BC8[i];
            p.z = D_801C88B8_h7BC8.z;
            func_801C6F94_h7BC8(&D_801C8680_h7BC8[i], &a, &p);
            func_80090E44_h7BC8(D_801C8650_h7BC8[i], D_8007EE0C_h7BC8);
        }
        for (i = 0; i < D_801C85D8_h7BC8; i++) {
            D_801C85F0_h7BC8[i]->y += (D_801C8890_h7BC8[i] << 12) * D_1F800010_h7BC8;
            D_801C85F0_h7BC8[i]->x += D_801C8960_h7BC8[i].x * D_1F800010_h7BC8;
            D_801C85F0_h7BC8[i]->z += D_801C8960_h7BC8[i].z * D_1F800010_h7BC8;
            D_801C85F0_h7BC8[i]->rA4.x += D_801C8810_h7BC8[i].x * D_1F800010_h7BC8;
            D_801C85F0_h7BC8[i]->rA4.y += D_801C8810_h7BC8[i].y * D_1F800010_h7BC8;
            D_801C85F0_h7BC8[i]->rA4.z += D_801C8810_h7BC8[i].z * D_1F800010_h7BC8;
        }
        a.x = 0;
        a.y = 0;
        a.z = 0;
        p.x = D_801C88B8_h7BC8.x;
        p.y = D_801C88B8_h7BC8.y;
        p.z = D_801C88B8_h7BC8.z;
        func_801C6F94_h7BC8(&p, &a, &p);
        func_80090E44_h7BC8(D_801C867C_h7BC8, D_8007EE0C_h7BC8);
        SetRotMatrix_h7BC8(D_8007ED6C_h7BC8);
        SetTransMatrix_h7BC8(D_8007ED6C_h7BC8);
        func_800A3FA4_h7BC8(D_801C860C_h7BC8, D_8007EE0C_h7BC8, &r);
        if (t >= 0x800) {
            D_801C85D0_h7BC8 = 0;
            D_801C85DC_h7BC8++;
        }
        break;
    }
    case 2:
        for (i = 0; i < D_801C85D8_h7BC8; i++) {
            D_801C85F0_h7BC8[i]->y = i * 0x320000 - 0x20D0000;
            D_801C85F0_h7BC8[i]->x = D_801C88D0_h7BC8[i].x;
            D_801C85F0_h7BC8[i]->z = D_801C88D0_h7BC8[i].z;
            D_801C85F0_h7BC8[i]->rA4 = D_801C8930_h7BC8[i];
        }
        D_801C860C_h7BC8->h12 = 0;
        if (t >= 0x7E8) {
            D_801C85D0_h7BC8 = 0;
            D_801C85DC_h7BC8++;
            for (i = 0; (D_801C8608_h7BC8 = func_800309D0_h7BC8(i)) != 0; i++) {
                q = func_800309D0_h7BC8(i);
                m = *q;
                D_801C8608_h7BC8 = q;
                func_8009635C_h7BC8(m, 8, 0);
            }
        }
        break;
    case 3:
        for (i = 0; i < D_801C85D8_h7BC8; i++) {
            if (D_801C85F0_h7BC8[i]->y < 0) {
                D_801C85F0_h7BC8[i]->y += (D_801C85D0_h7BC8 * 25 << 12) * D_1F800010_h7BC8;
                if (D_801C85F0_h7BC8[i]->y >= 0) {
                    Sv_h7BC8 s;
                    Vc_h7BC8 pad;

                    D_801C85F0_h7BC8[i]->y = 0;
                    D_801C88C0_h7BC8 = func_80041F0C_h7BC8(0xA, ((i + 0x30) << 24) + 0x30306B);
                    s.x = D_801C88D0_h7BC8[i].x >> 12;
                    s.y = D_801C88D0_h7BC8[i].y >> 12;
                    s.z = D_801C88D0_h7BC8[i].z >> 12;
                    func_8003B490_h7BC8(D_801C88C0_h7BC8, &s);
                    func_8003B594_h7BC8(D_801C88C0_h7BC8);
                    D_801C85F0_h7BC8[i]->h22 = 0;
                    func_8009B098_h7BC8(D_801C85F0_h7BC8[i], D_801C89C0_h7BC8);
                    func_8009B0D8_h7BC8(D_801C85F0_h7BC8[i], 0x80, 7);
                }
            }
        }
        break;
    }
}

typedef struct { s32 x, y, z, w; } V850C_h850C;
typedef struct { s16 x, y, z, w; } H850C_h850C;
typedef struct { u8 pad[0x84]; V850C_h850C v; u8 pad2[0x10]; H850C_h850C h; } S850C_h850C;
extern s32 D_801C85D8_h850C asm("D_801C85D8");
extern S850C_h850C *D_801C85F0_h850C[] asm("D_801C85F0");
extern V850C_h850C D_801C88D0_h850C[] asm("D_801C88D0");
extern H850C_h850C D_801C8930_h850C[] asm("D_801C8930");
void func_801C850C(void) {
    s32 i;
    for (i = 0; i < D_801C85D8_h850C; i++) {
        D_801C85F0_h850C[i]->v = D_801C88D0_h850C[i];
        D_801C85F0_h850C[i]->h = D_801C8930_h850C[i];
    }
}
