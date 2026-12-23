#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C7204_h5E04() asm("func_801C7204");
extern void func_801C798C_h5E04() asm("func_801C798C");
extern void func_801C8048_h5E04() asm("func_801C8048");
extern void func_801C7538_h5E04(Ev_h5E04 *) asm("func_801C7538");
extern void func_801C7764_h5E04(Ev_h5E04 *) asm("func_801C7764");
extern void func_801C77B4_h5E04(Ev_h5E04 *) asm("func_801C77B4");
extern void func_801C77EC_h5E04(Ev_h5E04 *) asm("func_801C77EC");
extern void func_801C77C0_h5E04(Ev_h5E04 *) asm("func_801C77C0");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;

    switch (mode) {
    case 0x180:
        func_801C7538_h5E04(a);
        break;
    case 0x181:
        func_801C7764_h5E04(a);
        break;
    case 0x182:
        func_801C77B4_h5E04(a);
        break;
    case 0x183:
        func_801C77EC_h5E04(a);
        break;
    case 0x184:
        func_801C77C0_h5E04(a);
        break;
    case 0:
        func_801C7204_h5E04();
        break;
    case 1:
        func_801C798C_h5E04(a);
        break;
    case 2:
        func_801C8048_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

/* near-twin of func_801C6E98 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vert_cent;
typedef struct { u8 pad0[4]; Vert_cent *verts; u8 pad8[0xC]; u16 count; } Mesh_cent;
void *memset_c_b0_b700(void *, s32, s32) asm("memset");
/* Centre of a mesh's vertices: the average of their x, y and z. */
void func_801C5F28(Mesh_cent *mesh, s32 *out) {
    s32 sum[4];
    Vert_cent *v;
    s32 i;

    memset_c_b0_b700(sum, 0, sizeof(sum));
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
extern Mat_g4 D_801C79D0_g4_1C8A48_b700 asm("D_801C8A48");
extern Mat_g4 *D_8007ED6C_g4_b700 asm("D_8007ED6C");
void func_80026404_g4_b700(Mat_g4 *, Vec3_g4 *) asm("func_80026404");
void RotMatrix_g4_b700(void *, Mat_g4 *) asm("RotMatrix");
void CompMatrix_g4_b700(Mat_g4 *, Mat_g4 *, Mat_g4 *) asm("CompMatrix");
void SetRotMatrix_g4_b700(Mat_g4 *) asm("SetRotMatrix");
void SetTransMatrix_g4_b700(Mat_g4 *) asm("SetTransMatrix");
/* Builds the model matrix: move to the origin, rotate by `rot`, move back out by pos + ofs, then
   apply the camera matrix and load the result into the GTE. */
void func_801C6034(Vec3_g4 *pos, void *rot, Vec3_g4 *ofs) {
    Vec3_g4 v;
    Mat_g4 m0 = D_801C79D0_g4_1C8A48_b700;
    Mat_g4 m1 = D_801C79D0_g4_1C8A48_b700;
    Mat_g4 m2 = D_801C79D0_g4_1C8A48_b700;
    Mat_g4 out;

    v.x = -pos->x;
    v.y = -pos->y;
    v.z = -pos->z;
    func_80026404_g4_b700(&m0, &v);
    RotMatrix_g4_b700(rot, &m1);
    v.x = pos->x + ofs->x;
    v.y = pos->y + ofs->y;
    v.z = pos->z + ofs->z;
    func_80026404_g4_b700(&m2, &v);
    CompMatrix_g4_b700(&m1, &m0, &out);
    CompMatrix_g4_b700(&m2, &out, &out);
    CompMatrix_g4_b700(D_8007ED6C_g4_b700, &out, &out);
    SetRotMatrix_g4_b700(&out);
    SetTransMatrix_g4_b700(&out);
}

typedef struct { u16 type; u16 arg; s32 data; } Cmd_h6218;
typedef struct {
    s32 *list;
    u8 *work;
    u8 pad[0x1E];
    u16 h;
} Obj_h6218;
extern u16 D_801C8BB8_h6218 asm("D_801C8BB8");
extern s32 D_801C8BBC_h6218 asm("D_801C8BBC");
extern s32 D_801C8BC0_h6218 asm("D_801C8BC0");
extern s32 D_801C8BC4_h6218 asm("D_801C8BC4");
void func_801C6610_h6218(u8 *, s32, s32, s32) asm("func_801C6610");
void func_801C68C4_h6218(u8 *, s32, s32, s32) asm("func_801C68C4");
void func_801C6C00_h6218(u8 *, s32, s32, s32) asm("func_801C6C00");
void func_801C6EBC_h6218(u8 *, s32, s32, s32) asm("func_801C6EBC");
/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C are
 * drawn by their handlers with the object's work area and ctx->+8. */
void func_801C6218(Obj_h6218 *obj, u8 *ctx, s32 arg2, s32 arg3, s32 arg4) {
    Cmd_h6218 *c;
    u8 *work;
    s32 n;
    u8 unused[8];

    c = (Cmd_h6218 *)obj->list;
    D_801C8BBC_h6218 = arg3;
    D_801C8BC4_h6218 = arg2;
    D_801C8BB8_h6218 = obj->h;
    D_801C8BC0_h6218 = arg4;
    work = obj->work;
    n = *(s32 *)c;
    c = (Cmd_h6218 *)((s32 *)c + 1);
    for (; n != 0; c++, n--) {
        switch (c->type) {
        case 0x24:
            func_801C6610_h6218(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x2C:
            func_801C68C4_h6218(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x34:
            func_801C6C00_h6218(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x3C:
            func_801C6EBC_h6218(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h5FEC_h6358;
extern s32 D_801C8BC4_h6358 asm("D_801C8BC4");
void func_801C6358(s32 a0, s32 a1, SV_h5FEC_h6358 *a2, u8 *a3, u8 *a4, u8 *a5) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z, uv;
    u8 u, v;
    u16 v2;
    s32 mode = D_801C8BC4_h6358;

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

typedef struct { s16 vx, vy, vz, pad; } SVec_h6610;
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
} Tri_h6610;
typedef struct {
    u16 f0;
    u16 clut;
    u16 f4;
    u16 tpage;
    u8 pad[0x14];
} Cell_h6610;
extern s32 D_801C8BBC_h6610 asm("D_801C8BBC");
extern s32 D_801C8BC0_h6610 asm("D_801C8BC0");
void func_801C6358_h6610(s32, s32, SVec_h6610 *, Cell_h6610 *, u8 *, Tri_h6610 *) asm("func_801C6358");
/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void func_801C6610(SVec_h6610 *verts, u16 count, Tri_h6610 *tri, Cell_h6610 *grid) {
    SVec_h6610 v[3];
    u8 unused[0x30];
    s32 ox = D_801C8BBC_h6610;
    s32 oz = D_801C8BC0_h6610;
    s32 cx, cz;
    Cell_h6610 *cell;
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
        func_801C6358_h6610(cx, cz, &v[0], cell, tri->uv0, tri);
        func_801C6358_h6610(cx, cz, &v[1], cell, tri->uv1, tri);
        func_801C6358_h6610(cx, cz, &v[2], cell, tri->uv2, tri);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

extern s32 D_801C8BBC_h68C4 asm("D_801C8BBC");
extern s32 D_801C8BC0_h68C4 asm("D_801C8BC0");
typedef struct { s16 vx, vy, vz, pad; } SVec_h68C4;
typedef struct {
    u8 pad0[6];
    u16 a;
    u8 pad8[2];
    u16 b;
    u8 padC[4];
    u16 idx[4];
} Quad_h68C4;
extern s32 D_801C8BBC_h68C4 asm("D_801C8BBC");
extern s32 D_801C8BC0_h68C4 asm("D_801C8BC0");
void func_801C6358_h68C4(s32, s32, SVec_h68C4 *, u8 *, u8 *, Quad_h68C4 *) asm("func_801C6358");
/* Draw `count` quads: fetch the four vertices, shift them by the global offsets, find the grid
 * cell of their centre and draw each corner against that cell. */
void func_801C68C4(SVec_h68C4 *verts, u16 count, Quad_h68C4 *q, u8 *grid) {
    SVec_h68C4 v[4];
    u8 unused[48];
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    u8 *cell;
    s32 n;

    ox = D_801C8BBC_h68C4;
    oz = D_801C8BC0_h68C4;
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
        func_801C6358_h68C4(cx, cz, &v[0], cell, (u8 *)q + 4, q);
        func_801C6358_h68C4(cx, cz, &v[1], cell, (u8 *)q + 8, q);
        func_801C6358_h68C4(cx, cz, &v[2], cell, (u8 *)q + 0xC, q);
        func_801C6358_h68C4(cx, cz, &v[3], cell, (u8 *)q + 0xE, q);
        q->a = *(u16 *)(cell + 2);
        q->b = *(u16 *)(cell + 6);
    }
}

/* near-twin of func_801C6884 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_b6;
extern s32 D_801C8BBC_b723 asm("D_801C8BBC");
extern s32 D_801C8BC0_b723 asm("D_801C8BC0");
void func_801C5FDC_b6_1C6358_b723(s32, s32, SVec_b6 *, u8 *, s32 *, s32 *) asm("func_801C6358");
/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let func_801C6358 fit each vertex to that cell. */
void func_801C6C00(SVec_b6 *verts, s32 count, u8 *tri, u8 *grid) {
    s32 ox = D_801C8BBC_b723;
    s32 oz = D_801C8BC0_b723;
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
            func_801C5FDC_b6_1C6358_b723(cx, cz, &v[0], cell, (s32 *)(tri + 0xC), (s32 *)tri);
            func_801C5FDC_b6_1C6358_b723(cx, cz, &v[1], cell, (s32 *)(tri + 0x10), (s32 *)(tri + 4));
            func_801C5FDC_b6_1C6358_b723(cx, cz, &v[2], cell, (s32 *)(tri + 0x14), (s32 *)(tri + 8));
            count--;
            *(u16 *)(tri + 0xE) = *(u16 *)(cell + 2);
            *(u16 *)(tri + 0x12) = *(u16 *)(cell + 6);
            tri += 0x1C;
        } while (count != 0);
    }
}

/* near-twin of func_801C6DB0 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_h3;
extern s32 D_801C7DF0_h3_1C8BBC_b721 asm("D_801C8BBC");
extern s32 D_801C7DF4_h3_1C8BC0_b721 asm("D_801C8BC0");
void func_801C624C_h3_1C6358_b721(s32, s32, Vec_h3 *, u8 *, u8 *, u8 *) asm("func_801C6358");
/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void func_801C6EBC(Vec_h3 *verts, u16 count, u8 *quad, u8 *grid) {
    Vec_h3 v0, v1, v2, v3;
    u8 unused[48];
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    u8 *cell;

    ox = D_801C7DF0_h3_1C8BBC_b721;
    oz = D_801C7DF4_h3_1C8BC0_b721;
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
        func_801C624C_h3_1C6358_b721(cx, cz, &v0, cell, quad + 0x10, quad);
        func_801C624C_h3_1C6358_b721(cx, cz, &v1, cell, quad + 0x14, quad + 4);
        func_801C624C_h3_1C6358_b721(cx, cz, &v2, cell, quad + 0x18, quad + 8);
        func_801C624C_h3_1C6358_b721(cx, cz, &v3, cell, quad + 0x1A, quad + 0xC);
        n--;
        *(u16 *)(quad + 0x12) = *(u16 *)(cell + 2);
        *(u16 *)(quad + 0x16) = *(u16 *)(cell + 6);
        quad += 0x24;
    }
}

typedef struct { u8 p[0x12]; u16 h12; u8 p1[6]; u16 h1A; u8 p2[6]; u16 h22; u8 p3[0x60]; s32 w84, w88, w8C; u8 p4[0x14]; s16 hA4, hA6, hA8; } Nd_h7204;
extern void func_801C7204_h7204(void) asm("func_801C7204");
extern s32 D_801C8B78_h7204 asm("D_801C8B78");
extern void func_800BA164_h7204(s32) asm("func_800BA164");
extern s32 func_8004208C_h7204(s32, s32, s32) asm("func_8004208C");
extern Nd_h7204 *func_80041F6C_h7204(s32) asm("func_80041F6C");
extern Nd_h7204 *D_801C8BF4_h7204 asm("D_801C8BF4");
extern Nd_h7204 *D_801C8BE8_h7204 asm("D_801C8BE8");
extern s32 D_801C8BF8_h7204 asm("D_801C8BF8");
extern Nd_h7204 *D_801C8BFC_h7204 asm("D_801C8BFC");
extern Nd_h7204 *D_801C8C18_h7204[] asm("D_801C8C18");
extern s32 D_801C8B6C_h7204 asm("D_801C8B6C");
extern s32 D_801C8B70_h7204 asm("D_801C8B70");
extern void func_801C6218_h7204(Nd_h7204 *, Nd_h7204 *, s32, s32, s32) asm("func_801C6218");
extern s32 D_801C8FD8_h7204[] asm("D_801C8FD8");
extern s32 **D_801C8BF0_h7204 asm("D_801C8BF0");
extern s32 **func_80030934_h7204(s32) asm("func_80030934");
extern void func_800961A4_h7204(s32 *, s32) asm("func_800961A4");
extern void func_8009635C_h7204(Nd_h7204 *, s32, s32) asm("func_8009635C");
extern void func_800961E4_h7204(Nd_h7204 *, s32, s32, s32, s32) asm("func_800961E4");
extern void func_80096238_h7204(Nd_h7204 *, s32, s32) asm("func_80096238");
extern void func_80096120_h7204(Nd_h7204 *) asm("func_80096120");
extern s32 D_801C8B8C_h7204 asm("D_801C8B8C");
extern void func_8004582C_h7204(s32) asm("func_8004582C");
extern s32 func_80044924_h7204(s32) asm("func_80044924");
extern s32 func_8003D8F4_h7204(s32, s32, s32) asm("func_8003D8F4");
extern s32 D_801C8FE8_h7204 asm("D_801C8FE8");
extern void func_80045F14_h7204(s32, s32, s32) asm("func_80045F14");
extern s32 D_801C8BB0_h7204 asm("D_801C8BB0");
extern void func_80096190_h7204(Nd_h7204 *, s32) asm("func_80096190");
extern s32 D_801C8BA8_h7204 asm("D_801C8BA8");
extern s32 D_801C8BAC_h7204 asm("D_801C8BAC");
extern void func_8002A228_h7204(s32) asm("func_8002A228");
extern u8 D_801C8ADC_h7204[] asm("D_801C8ADC");
extern void func_80029C68_h7204(void *) asm("func_80029C68");
extern void func_8002B41C_h7204(void) asm("func_8002B41C");
void func_801C7204_h7204(void) {
    s32 pad[6];
    s32 p, i, c, d, h;

    D_801C8B78_h7204 = 0;
    func_800BA164_h7204(1);
    p = 0;
    while ((p = func_8004208C_h7204(p, 0x13, 0)) != 0) {
        D_801C8BF4_h7204 = func_80041F6C_h7204(p);
        D_801C8BF4_h7204->h12 = 0;
    }
    while ((p = func_8004208C_h7204(p, 0x14, 0x61726173)) != 0) {
        D_801C8BE8_h7204 = func_80041F6C_h7204(p);
        D_801C8BE8_h7204->w84 = 0;
        D_801C8BE8_h7204->w88 = 0;
        D_801C8BE8_h7204->w8C = 0;
        D_801C8BE8_h7204->hA4 = 0;
        D_801C8BE8_h7204->hA6 = 0;
        D_801C8BE8_h7204->hA8 = 0;
        func_8009635C_h7204(D_801C8BE8_h7204, 0, 0);
        func_800961E4_h7204(D_801C8BE8_h7204, 1, 0, 0x1C0, 0x100);
        func_80096238_h7204(D_801C8BE8_h7204, 0x100, 0xEE);
        func_80096120_h7204(D_801C8BE8_h7204);
        D_801C8B8C_h7204 = 0;
        D_801C8BE8_h7204->h22 = 0;
    }
    while ((D_801C8BF8_h7204 = func_8004208C_h7204(D_801C8BF8_h7204, 0xE, 0x65736162)) != 0) {
        D_801C8BFC_h7204 = func_80041F6C_h7204(D_801C8BF8_h7204);
        D_801C8BFC_h7204->h1A = 0;
    }
    for (i = 0; i < 0x12; i++) {
        c = i / 10;
        h = (c + 0x30) << 8;
        d = ((i - c * 10 + 0x30) << 16) + 0x6D;
        while ((D_801C8BF8_h7204 = func_8004208C_h7204(D_801C8BF8_h7204, 0xE, h + d)) != 0) {
            D_801C8C18_h7204[i] = func_80041F6C_h7204(D_801C8BF8_h7204);
        }
    }
    for (i = 0; i < 4; i++) {
        while ((D_801C8BF8_h7204 = func_8004208C_h7204(D_801C8BF8_h7204, 0xE, ((i + 0x30) << 24) + 0x686168)) != 0) {
            func_801C6218_h7204(func_80041F6C_h7204(D_801C8BF8_h7204), D_801C8BF4_h7204, 1, D_801C8B6C_h7204, D_801C8B70_h7204);
        }
    }
    for (i = 3; i >= 0; i--) D_801C8FD8_h7204[i] = 0;
    i = 0;
    while ((D_801C8BF0_h7204 = func_80030934_h7204(i)) != 0) {
        func_800961A4_h7204(*D_801C8BF0_h7204, 0x400);
        i++;
    }
    func_8004582C_h7204(0xB);
    D_801C8FE8_h7204 = func_8003D8F4_h7204(func_80044924_h7204(0x2C), 0, 6);
    func_80045F14_h7204(0x2C, D_801C8FE8_h7204, 0);
    D_801C8BB0_h7204 = 0;
    func_80096190_h7204(D_801C8BE8_h7204, 1);
    D_801C8BA8_h7204 = 0;
    D_801C8BAC_h7204 = 0;
    func_8002A228_h7204(0x74696E69);
    func_80029C68_h7204(D_801C8ADC_h7204);
    func_8002B41C_h7204();
}

typedef struct { s32 x, y, z, w; } V4_h7538;
typedef struct { s16 x, y, z, w; } S4_h7538;
typedef struct { u8 p[0x26]; s16 h26; } Mo_h7538;
typedef struct { u8 p[8]; s16 h8, hA; } Ev_h7538;
extern s16 D_801C8BC8_h7538[] asm("D_801C8BC8");
extern s32 D_801C8B6C_h7538 asm("D_801C8B6C");
extern s32 D_801C8B70_h7538 asm("D_801C8B70");
extern Mo_h7538 *D_801C8C18_h7538[] asm("D_801C8C18");
extern V4_h7538 D_801C8C68_h7538[] asm("D_801C8C68");
extern void func_801C5F28_h7538(Mo_h7538 *, V4_h7538 *) asm("func_801C5F28");
extern S4_h7538 D_801C8DA8_h7538[] asm("D_801C8DA8");
extern s32 SquareRoot0_h7538(s32) asm("SquareRoot0");
extern s32 D_801C8E48_h7538[] asm("D_801C8E48");
extern V4_h7538 D_801C8E98_h7538[] asm("D_801C8E98");
extern s32 rand_h7538(void) asm("rand");
extern Mo_h7538 *D_801C8BFC_h7538 asm("D_801C8BFC");
extern s32 D_801C8BF4_h7538 asm("D_801C8BF4");
extern void func_801C6218_h7538(Mo_h7538 *, s32, s32, s32, s32) asm("func_801C6218");
void func_801C7538(Ev_h7538 *e) {
    V4_h7538 v;
    s32 i = 0;
    s32 x, z;

    x = e->h8 * 1024;
    D_801C8BC8_h7538[0] = x - 0x800;
    z = e->hA * 1024;
    D_801C8BC8_h7538[2] = x + 0x800;
    D_801C8BC8_h7538[1] = z + 0x800;
    D_801C8BC8_h7538[3] = z - 0x800;
    D_801C8B6C_h7538 = e->h8 * 1024;
    D_801C8B70_h7538 = e->hA * 1024;
    v.y = 0;
    v.x = D_801C8B6C_h7538;
    v.z = D_801C8B70_h7538;
    do {
        func_801C5F28_h7538(D_801C8C18_h7538[i], &D_801C8C68_h7538[i]);
        (D_801C8C18_h7538[i])->h26 = 0;
        D_801C8DA8_h7538[i].x = 0;
        D_801C8DA8_h7538[i].y = 0;
        D_801C8DA8_h7538[i].z = 0;
        D_801C8E48_h7538[i] = SquareRoot0_h7538(D_801C8C68_h7538[i].x * D_801C8C68_h7538[i].x + D_801C8C68_h7538[i].y * D_801C8C68_h7538[i].y + D_801C8C68_h7538[i].z * D_801C8C68_h7538[i].z) >> 4;
        D_801C8E98_h7538[i].x = -(D_801C8C68_h7538[i].x >> 2);
        D_801C8E98_h7538[i].y = rand_h7538() % 20 + 10;
        D_801C8E98_h7538[i].z = -(D_801C8C68_h7538[i].z >> 2);
        i++;
    } while (i < 18);
    func_801C6218_h7538(D_801C8BFC_h7538, D_801C8BF4_h7538, 1, D_801C8B6C_h7538, D_801C8B70_h7538);
    for (i = 0; i < 18; i++) {
        func_801C6218_h7538(D_801C8C18_h7538[i], D_801C8BF4_h7538, 1, D_801C8B6C_h7538, D_801C8B70_h7538);
    }
}

extern s32 D_801C8B80_b24 asm("D_801C8B80");
extern s32 D_801C8B84_b24 asm("D_801C8B84");
extern s32 D_801C8BD0_b24 asm("D_801C8BD0");
extern s32 D_801C8BD4_b24 asm("D_801C8BD4");
extern s32 D_801C8BD8_b24 asm("D_801C8BD8");
extern s32 D_801C8BDC_b24 asm("D_801C8BDC");
void func_801C7764(u8 *arg0) {
    u8 unused[16];

    D_801C8B80_b24 = 1;
    D_801C8B84_b24 = 1;
    D_801C8BD0_b24 = *(s16 *)(arg0 + 8);
    D_801C8BD4_b24 = *(s16 *)(arg0 + 0xA);
    D_801C8BD8_b24 = *(s16 *)(arg0 + 0xC);
    D_801C8BDC_b24 = *(s16 *)(arg0 + 0xE);
}

extern s32 D_801C8B84_b192 asm("D_801C8B84");

void func_801C77B4(void) {
    D_801C8B84_b192 = 0;
}

s32 func_80096190_b193(s32, s32) asm("func_80096190");
extern s32 D_801C8B80_b193 asm("D_801C8B80");
extern s32 D_801C8BE8_b193 asm("D_801C8BE8");

void func_801C77C0(void) {
    func_80096190_b193(D_801C8BE8_b193, 1);
    D_801C8B80_b193 = 0;
}

s32 func_8003D8F4_b2(s32, s32, s32) asm("func_8003D8F4");
s32 func_80044924_b2(s32) asm("func_80044924");
s32 func_80045F14_b2(s32, s32, s32) asm("func_80045F14");
extern s32 D_801C8B88_b2 asm("D_801C8B88");
extern s32 D_801C8B90_b2 asm("D_801C8B90");
extern s32 D_801C8FD8_b2[] asm("D_801C8FD8");
void func_801C77EC(void)
{
  s32 temp_v0;
  temp_v0 = func_8003D8F4_b2(func_80044924_b2(D_801C8B90_b2 + 0x2D), 0, 6);
  D_801C8FD8_b2[D_801C8B90_b2] = temp_v0;
  func_80045F14_b2(D_801C8B90_b2 + 0x2D, temp_v0, 0);
  D_801C8B88_b2 = 1;
}

typedef struct { s16 x, y, z, w; } Sv_h785C;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h785C;
typedef struct { s32 x, y, z, w; } Vc_h785C;
typedef struct { s32 x, y, z; u8 p[0x52]; s16 h5E; u8 p1[0x28]; u32 w88; } Ob_h785C;
extern s32 D_801C8BE8_h785C asm("D_801C8BE8");
extern Vc_h785C D_801C8ACC_h785C asm("D_801C8ACC");
extern void func_80097854_h785C(s32, s32, Sv_h785C **, Mt_h785C **) asm("func_80097854");
extern void ApplyMatrix_h785C(Mt_h785C *, Sv_h785C *, Vc_h785C *) asm("ApplyMatrix");
extern s32 func_80027684_h785C(s32, s32) asm("func_80027684");
extern void func_80043B30_h785C(Ob_h785C *) asm("func_80043B30");
/* Pin the object to bone 1, 500 units above it, facing along the bone. */
void func_801C785C(Ob_h785C *o) {
    Vc_h785C v;
    Sv_h785C s;
    Vc_h785C c = D_801C8ACC_h785C;
    Vc_h785C unused;
    Sv_h785C *p;
    Mt_h785C *m;

    func_80097854_h785C(D_801C8BE8_h785C, 1, &p, &m);
    s = *p;
    s.y -= 0x1F4;
    ApplyMatrix_h785C(m, &s, &v);
    o->h5E = -func_80027684_h785C(m->m[2][2], m->m[2][0]) + 0x800;
    o->w88 |= 0x200000;
    o->w88 |= 0x400000;
    o->x = (m->t[0] + v.x) << 16;
    o->y = (m->t[1] + v.y) << 16;
    o->z = (m->t[2] + v.z) << 16;
    func_80043B30_h785C(o);
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h798C;
typedef struct { s16 x, y, z, w; } Sv_h798C;
typedef struct { s32 x, y, z, w; } Vc_h798C;
typedef struct { u8 p[0x84]; s32 x, y, z; u8 p1[0x14]; s16 hA4, hA6, hA8; } Md_h798C;
typedef struct { u8 p[0x12]; s16 h12; u8 p1[8]; s16 h1C; u8 p2[8]; s16 h26; } Mo_h798C;
extern Mt_h798C D_801C8A48_h798C asm("D_801C8A48");
extern s16 D_1F800010_h798C asm("D_1F800010");
extern s32 D_801C8B78_h798C asm("D_801C8B78");
extern s32 D_801C8BB0_h798C asm("D_801C8BB0");
extern s32 func_80044EE0_h798C(s32) asm("func_80044EE0");
extern u8 *D_801C8FE8_h798C asm("D_801C8FE8");
extern void func_8004AC00_h798C(u8 *, s32) asm("func_8004AC00");
extern void func_8003D504_h798C(u8 *) asm("func_8003D504");
extern void func_801C77EC_h798C(s32) asm("func_801C77EC");
extern s32 D_801C8B88_h798C asm("D_801C8B88");
extern s32 D_801C8B90_h798C asm("D_801C8B90");
extern s32 D_801C8B94_h798C[] asm("D_801C8B94");
extern void func_8002E5B8_h798C(void) asm("func_8002E5B8");
extern void func_8002B434_h798C(void) asm("func_8002B434");
extern void func_800961A4_h798C(Md_h798C *, s32) asm("func_800961A4");
extern Md_h798C *D_801C8BE8_h798C asm("D_801C8BE8");
extern s32 D_801C8BAC_h798C asm("D_801C8BAC");
extern s32 D_801C8B80_h798C asm("D_801C8B80");
extern s32 func_8009B658_h798C(Md_h798C *, s32) asm("func_8009B658");
extern s32 D_801C8B8C_h798C asm("D_801C8B8C");
extern s32 D_801C8BA8_h798C asm("D_801C8BA8");
extern void func_8004A4AC_h798C(s32) asm("func_8004A4AC");
extern void func_8004A518_h798C(s32) asm("func_8004A518");
extern void func_80097800_h798C(Md_h798C *) asm("func_80097800");
extern void func_800977C4_h798C(Md_h798C *, u8 *) asm("func_800977C4");
extern void func_8009635C_h798C(Md_h798C *, s32, s32) asm("func_8009635C");
extern void func_80096888_h798C(Md_h798C *) asm("func_80096888");
extern u8 *D_801C8FD8_h798C[] asm("D_801C8FD8");
extern void func_800BA24C_h798C(void) asm("func_800BA24C");
extern s32 D_801C8B6C_h798C asm("D_801C8B6C");
extern s32 D_801C8B70_h798C asm("D_801C8B70");
extern Mt_h798C *D_8007ED6C_h798C asm("D_8007ED6C");
extern Mt_h798C *D_800A1274_h798C asm("D_800A1274");
extern s32 D_800A1258_h798C asm("D_800A1258");
extern void func_80096354_h798C(Md_h798C *, s32) asm("func_80096354");
extern void func_80094140_h798C(Md_h798C *) asm("func_80094140");
extern void func_80094318_h798C(Md_h798C *) asm("func_80094318");
extern u8 D_8006B30C_h798C asm("D_8006B30C");
extern u8 *D_8007EE0C_h798C asm("D_8007EE0C");
extern void func_800B61EC_h798C(Md_h798C *, u8 *) asm("func_800B61EC");
extern void func_80094118_h798C(Md_h798C *, u8 *) asm("func_80094118");
extern Mo_h798C *D_801C8BF4_h798C asm("D_801C8BF4");
extern Mo_h798C *D_801C8BFC_h798C asm("D_801C8BFC");
extern void *memset_h798C(void *, s32, s32) asm("memset");
extern void SetRotMatrix_h798C(Mt_h798C *) asm("SetRotMatrix");
extern void SetTransMatrix_h798C(Mt_h798C *) asm("SetTransMatrix");
extern void func_800A3FA4_h798C(Mo_h798C *, u8 *, u8 *) asm("func_800A3FA4");
extern u8 D_801C8BC8_h798C[] asm("D_801C8BC8");
extern void func_801C6034_h798C(Vc_h798C *, Sv_h798C *, Vc_h798C *) asm("func_801C6034");
extern void func_801C80B8_h798C(Mo_h798C *, u8 *) asm("func_801C80B8");
extern void func_80090E44_h798C(Mo_h798C *, u8 *) asm("func_80090E44");
extern s32 D_801C8E48_h798C[] asm("D_801C8E48");
extern Vc_h798C D_801C8E98_h798C[] asm("D_801C8E98");
extern Sv_h798C D_801C8DA8_h798C[] asm("D_801C8DA8");
extern Mo_h798C *D_801C8C18_h798C[] asm("D_801C8C18");
extern Vc_h798C D_801C8C68_h798C[] asm("D_801C8C68");
void func_801C798C(void) {
    Mt_h798C m0 = D_801C8A48_h798C;
    Mt_h798C m1 = D_801C8A48_h798C;
    Mt_h798C m2;
    Sv_h798C r;
    Vc_h798C a, b, c;
    s32 i;

    D_801C8B78_h798C += D_1F800010_h798C;
    if (D_801C8BB0_h798C == 0 && func_80044EE0_h798C(1) == 0 && D_801C8B78_h798C > 0x50) {
        D_801C8BB0_h798C = 1;
        func_8004AC00_h798C(D_801C8FE8_h798C, 1);
        func_8003D504_h798C(D_801C8FE8_h798C);
        func_801C77EC_h798C(0);
    }
    if (D_801C8B88_h798C != 0 && func_80044EE0_h798C(1) == 0) {
        if (D_801C8B90_h798C == 0) {
            func_8002E5B8_h798C();
            func_8002B434_h798C();
            func_800961A4_h798C(D_801C8BE8_h798C, 1);
            D_801C8BAC_h798C = 1;
            D_801C8B80_h798C = 1;
        }
        D_801C8B88_h798C = 0;
        D_801C8B94_h798C[D_801C8B90_h798C] = 1;
        D_801C8B90_h798C++;
    }
    if (func_8009B658_h798C(D_801C8BE8_h798C, 0) != 0 && D_801C8BAC_h798C != 0) {
        if (D_801C8B8C_h798C < 3) {
            if (D_801C8B94_h798C[D_801C8B8C_h798C] == 0) {
                func_8004A4AC_h798C(2);
                D_1F800010_h798C = 0;
                D_801C8BA8_h798C = 1;
            } else {
                if (D_801C8BA8_h798C != 0) {
                    func_8004A518_h798C(2);
                    D_801C8BA8_h798C = 0;
                }
                func_80097800_h798C(D_801C8BE8_h798C);
                func_800977C4_h798C(D_801C8BE8_h798C, D_801C8FD8_h798C[D_801C8B8C_h798C]);
                func_8009635C_h798C(D_801C8BE8_h798C, 0x80, 1);
                if (D_801C8B8C_h798C == 0) {
                    func_80096888_h798C(D_801C8BE8_h798C);
                }
                func_800961A4_h798C(D_801C8BE8_h798C, 1);
                if (D_801C8B8C_h798C > 0) {
                    func_8003D504_h798C(D_801C8FD8_h798C[D_801C8B8C_h798C - 1]);
                    D_801C8FD8_h798C[D_801C8B8C_h798C - 1] = 0;
                }
                D_801C8B8C_h798C++;
            }
        } else if (D_801C8FD8_h798C[2] != 0) {
            func_80097800_h798C(D_801C8BE8_h798C);
            func_8009635C_h798C(D_801C8BE8_h798C, 0, 0);
            for (i = 0; i < 0x573C; i++) {
                D_801C8FD8_h798C[2][i] = 1;
            }
            func_80096888_h798C(D_801C8BE8_h798C);
            func_8003D504_h798C(D_801C8FD8_h798C[2]);
            D_801C8FD8_h798C[2] = 0;
            func_800BA24C_h798C();
        }
    }
    D_801C8BE8_h798C->x = D_801C8B6C_h798C << 12;
    D_801C8BE8_h798C->z = D_801C8B70_h798C << 12;
    D_801C8BE8_h798C->hA6 = 0x400;
    D_800A1274_h798C = D_8007ED6C_h798C;
    func_80096354_h798C(D_801C8BE8_h798C, (D_1F800010_h798C << 22) >> 16);
    func_80096888_h798C(D_801C8BE8_h798C);
    D_800A1258_h798C = 0;
    func_800961A4_h798C(D_801C8BE8_h798C, 0x200);
    func_80094140_h798C(D_801C8BE8_h798C);
    func_80094318_h798C(D_801C8BE8_h798C);
    if (D_8006B30C_h798C != 0) {
        func_800B61EC_h798C(D_801C8BE8_h798C, D_8007EE0C_h798C);
    } else {
        func_80094118_h798C(D_801C8BE8_h798C, D_8007EE0C_h798C);
    }
    if (D_801C8B80_h798C == 1) {
        memset_h798C(&r, 0, sizeof(r));
        memset_h798C(&a, 0, sizeof(a));
        b.x = D_801C8B6C_h798C;
        b.y = 0;
        b.z = D_801C8B70_h798C;
        D_801C8BF4_h798C->h12 = 1;
        D_801C8BF4_h798C->h1C = 0x64;
        SetRotMatrix_h798C(D_8007ED6C_h798C);
        SetTransMatrix_h798C(D_8007ED6C_h798C);
        func_800A3FA4_h798C(D_801C8BF4_h798C, D_8007EE0C_h798C, D_801C8BC8_h798C);
        D_801C8BF4_h798C->h12 = 1;
        D_801C8BFC_h798C->h26 = 0x64;
        func_801C6034_h798C(&a, &r, &b);
        if (D_8006B30C_h798C != 0) {
            func_801C80B8_h798C(D_801C8BFC_h798C, D_8007EE0C_h798C + 0xC8);
        } else {
            func_80090E44_h798C(D_801C8BFC_h798C, D_8007EE0C_h798C + 0xC8);
        }
        for (i = 0; i < 0x12; i++) {
            c = b;
            if (D_801C8B78_h798C > D_801C8E48_h798C[i]) {
                c.y += D_801C8E98_h798C[i].y * (D_801C8B78_h798C - D_801C8E48_h798C[i]);
                D_801C8DA8_h798C[i].x += 0x1E;
                D_801C8DA8_h798C[i].y += 0x50;
                D_801C8DA8_h798C[i].z += 0x46;
                D_801C8C18_h798C[i]->h26 = 0x64;
            }
            func_801C6034_h798C(&D_801C8C68_h798C[i], &D_801C8DA8_h798C[i], &c);
            if (m2.t[1] < 0x708) {
                if (D_8006B30C_h798C != 0) {
                    func_801C80B8_h798C(D_801C8C18_h798C[i], D_8007EE0C_h798C + 0xC8);
                } else {
                    func_80090E44_h798C(D_801C8C18_h798C[i], D_8007EE0C_h798C + 0xC8);
                }
            }
        }
    } else {
        D_801C8BF4_h798C->h12 = 0;
    }
}

s32 func_80029C94_b27(s32 *) asm("func_80029C94");
s32 func_8003D504_b27(s32) asm("func_8003D504");
extern s32 D_801C8ADC_b27 asm("D_801C8ADC");
extern u8 *D_801C8BF4_b27 asm("D_801C8BF4");
extern s32 D_801C8FD8_b27 asm("D_801C8FD8");
void func_801C8048(void)
{
  s32 temp_a0;
  s32 var_s1;
  s32 *var_s0;
  var_s1 = 0;
  *((s16 *) (D_801C8BF4_b27 + 0x12)) = 0;
  var_s0 = &D_801C8FD8_b27;
  do
  {
    temp_a0 = *var_s0;
    if (temp_a0 != 0)
    {
      func_8003D504_b27(temp_a0);
    }
    var_s1 += 1;
    var_s0 += 1;
  }
  while (var_s1 < 3);
  func_80029C94_b27(&D_801C8ADC_b27);
}

typedef struct { u16 h0, h2; s32 w4; } Pk_h80B8;
typedef struct { s32 *w0; s32 w4; } Pt_h80B8;
extern void func_801C81C8_h80B8(s32, s32, s32, s32) asm("func_801C81C8");
extern void func_801C837C_h80B8(s32, s32, s32, s32) asm("func_801C837C");
extern void func_801C8588_h80B8(s32, s32, s32, s32) asm("func_801C8588");
extern void func_801C87B0_h80B8(s32, s32, s32, s32) asm("func_801C87B0");
/* Draw the packet list by primitive type. */
void func_801C80B8(Pt_h80B8 *a, s32 b) {
    Pk_h80B8 *s = (Pk_h80B8 *)a->w0;
    s32 t = a->w4;
    s32 n = *(s32 *)s;
    s32 unused[2];

    s = (Pk_h80B8 *)((s32 *)s + 1);
    while (n != 0) {
        switch (s->h0) {
        case 0x24:
            func_801C81C8_h80B8(t, s->h2, s->w4, b);
            break;
        case 0x2C:
            func_801C837C_h80B8(t, s->h2, s->w4, b);
            break;
        case 0x34:
            func_801C8588_h80B8(t, s->h2, s->w4, b);
            break;
        case 0x3C:
            func_801C87B0_h80B8(t, s->h2, s->w4, b);
            break;
        }
        s++;
        n--;
    }
}

#define gte_ldv3_h81C8(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h81C8() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h81C8(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stsxy3_g3_h81C8(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h81C8() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h81C8(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stdp_h81C8(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
typedef struct { u8 r, g, b, c; } Col_h81C8;
typedef struct { s16 x, y, z, w; } Sv_h81C8;
extern u8 *D_1F800014_h81C8 asm("D_1F800014");
extern s32 D_800A1204_h81C8 asm("D_800A1204");
extern void AddPrim_h81C8(s32 *, void *) asm("AddPrim");
extern void DpqColor_h81C8(Col_h81C8 *, s32, Col_h81C8 *) asm("DpqColor");
typedef struct { Col_h81C8 c; u32 uv0, uv1; u16 uv2; u16 v0, v1, v2; } Fc_h81C8;
typedef struct { u8 p[3]; u8 len; Col_h81C8 c0; s32 x0; u32 uv0; s32 x1; u32 uv1; s32 x2; u16 uv2, p2; } Pk_h81C8;
void func_801C81C8(Sv_h81C8 *v, u16 n, Fc_h81C8 *f, s32 *ot) {
    s32 pad[18];
    s32 flg, otz, dp;
    Pk_h81C8 *p = (Pk_h81C8 *)D_1F800014_h81C8;
    s32 i;

    for (i = n; i != 0; i--, f++) {
        gte_ldv3_h81C8(&v[f->v1], &v[f->v2], &v[f->v0]);
        gte_rtpt_h81C8();
        gte_stflg_h81C8(&flg);
        if (flg < 0) continue;
        gte_stsxy3_g3_h81C8(p);
        gte_avsz3_h81C8();
        p->len = 7;
        gte_stotz_h81C8(&otz);
        otz >>= D_800A1204_h81C8;
        if (otz >> (0xE - D_800A1204_h81C8)) continue;
        p->uv0 = f->uv0;
        p->uv1 = f->uv1;
        p->uv2 = f->uv2;
        gte_stdp_h81C8(&dp);
        DpqColor_h81C8(&f->c, dp, &p->c0);
        p->len = 7;
        p->c0.c = 0x24;
        AddPrim_h81C8(&ot[otz], p);
        p++;
    }
    D_1F800014_h81C8 = (u8 *)p;
}

#define gte_ldv3_h837C(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h837C() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h837C(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stsxy3_g3_h837C(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h837C() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h837C(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_ldv0_h837C(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h837C() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h837C(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stdp_h837C(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
typedef struct { u8 r, g, b, c; } Col_h837C;
typedef struct { s16 x, y, z, w; } Sv_h837C;
extern u8 *D_1F800014_h837C asm("D_1F800014");
extern s32 D_800A1204_h837C asm("D_800A1204");
extern void AddPrim_h837C(s32 *, void *) asm("AddPrim");
extern void DpqColor_h837C(Col_h837C *, s32, Col_h837C *) asm("DpqColor");
typedef struct { Col_h837C c; u32 uv0, uv1, uv2; u16 v0, v1, v2, v3; } Fc_h837C;
typedef struct { u8 p[3]; u8 len; Col_h837C c0; s32 x0; u32 uv0; s32 x1; u32 uv1; s32 x2; u32 uv2; s32 x3; u16 uv3, p3; } Pk_h837C;
void func_801C837C(Sv_h837C *v, u16 n, Fc_h837C *f, s32 *ot) {
    s32 pad[18];
    s32 flg, otz, dp;
    Pk_h837C *p = (Pk_h837C *)D_1F800014_h837C;
    s32 i;

    for (i = n; i != 0; i--, f++) {
        gte_ldv3_h837C(&v[f->v0], &v[f->v1], &v[f->v2]);
        gte_rtpt_h837C();
        *(u32 *)&p->uv0 = f->uv0;
        *(u32 *)&p->uv1 = f->uv1;
        gte_stflg_h837C(&flg);
        if (flg < 0) continue;
        gte_stsxy3_g3_h837C(p);
        gte_avsz3_h837C();
        *(u16 *)&p->uv2 = ((u16 *)&f->uv2)[0];
        p->uv3 = ((u16 *)&f->uv2)[1];
        p->len = 9;
        gte_stotz_h837C(&otz);
        otz >>= D_800A1204_h837C;
        if (otz >> (0xE - D_800A1204_h837C)) continue;
        gte_ldv0_h837C(&v[f->v3]);
        gte_rtps_h837C();
        gte_stsxy_h837C(&p->x3);
        *(u32 *)&p->uv0 = f->uv0;
        *(u32 *)&p->uv1 = f->uv1;
        *(u32 *)&p->uv2 = f->uv2;
        gte_stdp_h837C(&dp);
        DpqColor_h837C(&f->c, dp, &p->c0);
        p->len = 9;
        p->c0.c = 0x2C;
        AddPrim_h837C(&ot[otz], p);
        p++;
    }
    D_1F800014_h837C = (u8 *)p;
}

#define gte_ldv0_h8588(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h8588() __asm__ volatile ("nop; nop; rtps")
#define gte_stdp_h8588(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_stflg_h8588(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h8588() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h8588(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_h8588(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h8588() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h8588(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { u8 r, g, b, c; } Col_h8588;
typedef struct { u8 u, v; u16 c; } Uv_h8588;
typedef struct { s16 x, y, z, w; } Sv_h8588;
extern u8 *D_1F800014_h8588 asm("D_1F800014");
extern s32 D_800A1204_h8588 asm("D_800A1204");
extern void AddPrim_h8588(s32 *, void *) asm("AddPrim");
extern void DpqColor_h8588(Col_h8588 *, s32, Col_h8588 *) asm("DpqColor");
typedef struct { Col_h8588 c0, c1, c2; u32 uv0, uv1; u16 uv2; u16 v0, v1, v2; } Fc_h8588;
typedef struct { u8 p[3]; u8 len; Col_h8588 c0; s32 x0; Uv_h8588 uv0; Col_h8588 c1; s32 x1; Uv_h8588 uv1; Col_h8588 c2; s32 x2; Uv_h8588 uv2; } Pk_h8588;
void func_801C8588(Sv_h8588 *v, u16 n, Fc_h8588 *f, s32 *ot) {
    s32 pad[18];
    s32 dp0, dp1, dp2, flg, otz;
    Pk_h8588 *p = (Pk_h8588 *)D_1F800014_h8588;
    s32 i;

    for (i = n; i != 0; i--, f++) {
        gte_ldv0_h8588(&v[f->v1]);
        gte_rtps_h8588();
        gte_stdp_h8588(&dp0);
        gte_ldv0_h8588(&v[f->v2]);
        gte_rtps_h8588();
        gte_stdp_h8588(&dp1);
        gte_ldv0_h8588(&v[f->v0]);
        gte_rtps_h8588();
        gte_stdp_h8588(&dp2);
        gte_stflg_h8588(&flg);
        gte_nclip_h8588();
        gte_stopz_h8588(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_gt3_h8588(p);
        gte_avsz3_h8588();
        p->len = 7;
        gte_stotz_h8588(&otz);
        otz >>= D_800A1204_h8588;
        if (otz >> (0xE - D_800A1204_h8588)) continue;
        *(u32 *)&p->uv0 = f->uv0;
        *(u32 *)&p->uv1 = f->uv1;
        *(u16 *)&p->uv2 = f->uv2;
        DpqColor_h8588(&f->c0, dp0, &p->c0);
        DpqColor_h8588(&f->c1, dp1, &p->c1);
        DpqColor_h8588(&f->c2, dp2, &p->c2);
        p->len = 9;
        p->c0.c = 0x34;
        AddPrim_h8588(&ot[otz], p);
        p++;
    }
    D_1F800014_h8588 = (u8 *)p;
}

#define gte_ldv0_h87B0(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h87B0() __asm__ volatile ("nop; nop; rtps")
#define gte_stdp_h87B0(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_stflg_h87B0(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h87B0() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h87B0(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_h87B0(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h87B0() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h87B0(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy_h87B0(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
typedef struct { u8 r, g, b, c; } Col_h87B0;
typedef struct { u8 u, v; u16 c; } Uv_h87B0;
typedef struct { s16 x, y, z, w; } Sv_h87B0;
extern u8 *D_1F800014_h87B0 asm("D_1F800014");
extern s32 D_800A1204_h87B0 asm("D_800A1204");
extern void AddPrim_h87B0(s32 *, void *) asm("AddPrim");
extern void DpqColor_h87B0(Col_h87B0 *, s32, Col_h87B0 *) asm("DpqColor");
typedef struct { Col_h87B0 c0, c1, c2, c3; u32 uv0, uv1, uv2; u16 v0, v1, v2, v3; } Fc_h87B0;
typedef struct { s32 pad[18], dp0, dp1, dp2, flg, otz, dp3, pad2[2]; } Wk_h87B0;
typedef struct { u8 p[3]; u8 len; Col_h87B0 c0; s32 x0; Uv_h87B0 uv0; Col_h87B0 c1; s32 x1; Uv_h87B0 uv1; Col_h87B0 c2; s32 x2; Uv_h87B0 uv2; Col_h87B0 c3; s32 x3; u16 uv3, p3; } Pk_h87B0;
void func_801C87B0(Sv_h87B0 *v, u16 n, Fc_h87B0 *f, s32 *ot) {
    s32 pad[18];
    s32 dp0, dp1, dp2, flg, otz, dp3;
    Pk_h87B0 *p = (Pk_h87B0 *)D_1F800014_h87B0;
    s32 i, x;

    for (i = n; i != 0; i--, f++) {
        gte_ldv0_h87B0(&v[f->v0]);
        gte_rtps_h87B0();
        gte_stdp_h87B0(&dp0);
        gte_ldv0_h87B0(&v[f->v1]);
        gte_rtps_h87B0();
        gte_stdp_h87B0(&dp1);
        gte_ldv0_h87B0(&v[f->v2]);
        gte_rtps_h87B0();
        gte_stdp_h87B0(&dp2);
        *(u32 *)&p->uv0 = f->uv0;
        *(u32 *)&p->uv1 = f->uv1;
        gte_stflg_h87B0(&flg);
        gte_nclip_h87B0();
        gte_stopz_h87B0(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_gt3_h87B0(p);
        gte_avsz3_h87B0();
        *(u16 *)&p->uv2 = ((u16 *)&f->uv2)[0];
        p->uv3 = ((u16 *)&f->uv2)[1];
        p->len = 9;
        gte_stotz_h87B0(&otz);
        otz >>= D_800A1204_h87B0;
        if (otz >> (0xE - D_800A1204_h87B0)) continue;
        gte_ldv0_h87B0(&v[f->v3]);
        gte_rtps_h87B0();
        gte_stdp_h87B0(&dp3);
        gte_stsxy_h87B0(&p->x3);
        __asm__ ("" : "=m"(x)); /* FAKE: unused stack slot */
        *(u32 *)&p->uv0 = f->uv0;
        *(u32 *)&p->uv1 = f->uv1;
        *(u32 *)&p->uv2 = f->uv2;
        DpqColor_h87B0(&f->c0, dp0, &p->c0);
        DpqColor_h87B0(&f->c1, dp1, &p->c1);
        DpqColor_h87B0(&f->c2, dp2, &p->c2);
        DpqColor_h87B0(&f->c3, dp3, &p->c3);
        p->len = 0xC;
        p->c0.c = 0x3C;
        AddPrim_h87B0(&ot[otz], p);
        p++;
    }
    D_1F800014_h87B0 = (u8 *)p;
}
