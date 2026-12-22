#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b1_b703(s32, s32) asm("func_8002CEB4");
void func_801C7B6C_b1_1C71D0_b703(void) asm("func_801C71D0");
void func_801C7E8C_b1_1C723C_b703(void) asm("func_801C723C");
void func_801C7F9C_b1_1C7344_b703(void) asm("func_801C7344");
void func_801C79E8_b1_1C7188_b703(s32) asm("func_801C7188");
/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C79E8_b1_1C7188_b703(arg1);
        break;
    case 0:
        func_801C7B6C_b1_1C71D0_b703();
        break;
    case 1:
        func_801C7E8C_b1_1C723C_b703();
        break;
    case 2:
        func_801C7F9C_b1_1C7344_b703();
        ret = func_8002CEB4_b1_b703(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b1_b703(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { u16 type; u16 arg; s32 data; } Cmd_h5EAC;
typedef struct {
    s32 *list;
    u8 *work;
    u8 pad[0x1E];
    u16 h;
} Obj_h5EAC;
extern u16 D_801C7A80_h5EAC asm("D_801C7A80");
extern s32 D_801C7A84_h5EAC asm("D_801C7A84");
extern s32 D_801C7A88_h5EAC asm("D_801C7A88");
extern s32 D_801C7A8C_h5EAC asm("D_801C7A8C");
void func_801C62A4_h5EAC(u8 *, s32, s32, s32) asm("func_801C62A4");
void func_801C6558_h5EAC(u8 *, s32, s32, s32) asm("func_801C6558");
void func_801C6894_h5EAC(u8 *, s32, s32, s32) asm("func_801C6894");
void func_801C6B50_h5EAC(u8 *, s32, s32, s32) asm("func_801C6B50");
/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C are
 * drawn by their handlers with the object's work area and ctx->+8. */
void func_801C5EAC(Obj_h5EAC *obj, u8 *ctx, s32 arg2, s32 arg3, s32 arg4) {
    Cmd_h5EAC *c;
    u8 *work;
    s32 n;
    u8 unused[8];

    c = (Cmd_h5EAC *)obj->list;
    D_801C7A84_h5EAC = arg3;
    D_801C7A8C_h5EAC = arg2;
    D_801C7A80_h5EAC = obj->h;
    D_801C7A88_h5EAC = arg4;
    work = obj->work;
    n = *(s32 *)c;
    c = (Cmd_h5EAC *)((s32 *)c + 1);
    for (; n != 0; c++, n--) {
        switch (c->type) {
        case 0x24:
            func_801C62A4_h5EAC(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x2C:
            func_801C6558_h5EAC(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x34:
            func_801C6894_h5EAC(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x3C:
            func_801C6B50_h5EAC(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h5FEC_h5FEC;
extern s32 D_801C7A8C_h5FEC asm("D_801C7A8C");
void func_801C5FEC(s32 a0, s32 a1, SV_h5FEC_h5FEC *a2, u8 *a3, u8 *a4, u8 *a5) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z, uv;
    u8 u, v;
    u16 v2;
    s32 mode = D_801C7A8C_h5FEC;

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

typedef struct { s16 vx, vy, vz, pad; } SVec_h62A4;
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
} Tri_h62A4;
typedef struct {
    u16 f0;
    u16 clut;
    u16 f4;
    u16 tpage;
    u8 pad[0x14];
} Cell_h62A4;
extern s32 D_801C7A84_h62A4 asm("D_801C7A84");
extern s32 D_801C7A88_h62A4 asm("D_801C7A88");
void func_801C5FEC_h62A4(s32, s32, SVec_h62A4 *, Cell_h62A4 *, u8 *, Tri_h62A4 *) asm("func_801C5FEC");
/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void func_801C62A4(SVec_h62A4 *verts, u16 count, Tri_h62A4 *tri, Cell_h62A4 *grid) {
    SVec_h62A4 v[3];
    u8 unused[0x30];
    s32 ox = D_801C7A84_h62A4;
    s32 oz = D_801C7A88_h62A4;
    s32 cx, cz;
    Cell_h62A4 *cell;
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
        func_801C5FEC_h62A4(cx, cz, &v[0], cell, tri->uv0, tri);
        func_801C5FEC_h62A4(cx, cz, &v[1], cell, tri->uv1, tri);
        func_801C5FEC_h62A4(cx, cz, &v[2], cell, tri->uv2, tri);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

extern s32 D_801C7A84_h6558 asm("D_801C7A84");
extern s32 D_801C7A88_h6558 asm("D_801C7A88");
typedef struct { s16 vx, vy, vz, pad; } SVec_h6558;
typedef struct {
    u8 pad0[6];
    u16 a;
    u8 pad8[2];
    u16 b;
    u8 padC[4];
    u16 idx[4];
} Quad_h6558;
extern s32 D_801C7A84_h6558 asm("D_801C7A84");
extern s32 D_801C7A88_h6558 asm("D_801C7A88");
void func_801C5FEC_h6558(s32, s32, SVec_h6558 *, u8 *, u8 *, Quad_h6558 *) asm("func_801C5FEC");
/* Draw `count` quads: fetch the four vertices, shift them by the global offsets, find the grid
 * cell of their centre and draw each corner against that cell. */
void func_801C6558(SVec_h6558 *verts, u16 count, Quad_h6558 *q, u8 *grid) {
    SVec_h6558 v[4];
    u8 unused[48];
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    u8 *cell;
    s32 n;

    ox = D_801C7A84_h6558;
    oz = D_801C7A88_h6558;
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
        func_801C5FEC_h6558(cx, cz, &v[0], cell, (u8 *)q + 4, q);
        func_801C5FEC_h6558(cx, cz, &v[1], cell, (u8 *)q + 8, q);
        func_801C5FEC_h6558(cx, cz, &v[2], cell, (u8 *)q + 0xC, q);
        func_801C5FEC_h6558(cx, cz, &v[3], cell, (u8 *)q + 0xE, q);
        q->a = *(u16 *)(cell + 2);
        q->b = *(u16 *)(cell + 6);
    }
}

/* near-twin of func_801C6884 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_b6;
extern s32 D_801C7A84_b712 asm("D_801C7A84");
extern s32 D_801C7A88_b712 asm("D_801C7A88");
void func_801C5FDC_b6_1C5FEC_b712(s32, s32, SVec_b6 *, u8 *, s32 *, s32 *) asm("func_801C5FEC");
/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let func_801C5FEC fit each vertex to that cell. */
void func_801C6894(SVec_b6 *verts, s32 count, u8 *tri, u8 *grid) {
    s32 ox = D_801C7A84_b712;
    s32 oz = D_801C7A88_b712;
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
            func_801C5FDC_b6_1C5FEC_b712(cx, cz, &v[0], cell, (s32 *)(tri + 0xC), (s32 *)tri);
            func_801C5FDC_b6_1C5FEC_b712(cx, cz, &v[1], cell, (s32 *)(tri + 0x10), (s32 *)(tri + 4));
            func_801C5FDC_b6_1C5FEC_b712(cx, cz, &v[2], cell, (s32 *)(tri + 0x14), (s32 *)(tri + 8));
            count--;
            *(u16 *)(tri + 0xE) = *(u16 *)(cell + 2);
            *(u16 *)(tri + 0x12) = *(u16 *)(cell + 6);
            tri += 0x1C;
        } while (count != 0);
    }
}

/* near-twin of func_801C6DB0 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_h3;
extern s32 D_801C7DF0_h3_1C7A84_b715 asm("D_801C7A84");
extern s32 D_801C7DF4_h3_1C7A88_b715 asm("D_801C7A88");
void func_801C624C_h3_1C5FEC_b715(s32, s32, Vec_h3 *, u8 *, u8 *, u8 *) asm("func_801C5FEC");
/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void func_801C6B50(Vec_h3 *verts, u16 count, u8 *quad, u8 *grid) {
    Vec_h3 v0, v1, v2, v3;
    u8 unused[48];
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    u8 *cell;

    ox = D_801C7DF0_h3_1C7A84_b715;
    oz = D_801C7DF4_h3_1C7A88_b715;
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
        func_801C624C_h3_1C5FEC_b715(cx, cz, &v0, cell, quad + 0x10, quad);
        func_801C624C_h3_1C5FEC_b715(cx, cz, &v1, cell, quad + 0x14, quad + 4);
        func_801C624C_h3_1C5FEC_b715(cx, cz, &v2, cell, quad + 0x18, quad + 8);
        func_801C624C_h3_1C5FEC_b715(cx, cz, &v3, cell, quad + 0x1A, quad + 0xC);
        n--;
        *(u16 *)(quad + 0x12) = *(u16 *)(cell + 2);
        *(u16 *)(quad + 0x16) = *(u16 *)(cell + 6);
        quad += 0x24;
    }
}

/* near-twin of func_801C6E98 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vert_cent;
typedef struct { u8 pad0[4]; Vert_cent *verts; u8 pad8[0xC]; u16 count; } Mesh_cent;
void *memset_c_b0_b703(void *, s32, s32) asm("memset");
/* Centre of a mesh's vertices: the average of their x, y and z. */
void func_801C6E98(Mesh_cent *mesh, s32 *out) {
    s32 sum[4];
    Vert_cent *v;
    s32 i;

    memset_c_b0_b703(sum, 0, sizeof(sum));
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

typedef struct { s16 m[3][3]; s32 t[3]; } Mat_g4;
typedef struct { s32 x, y, z; } Vec3_g4;
extern Mat_g4 D_801C79D0_g4 asm("D_801C79D0");
extern Mat_g4 *D_8007ED6C_g4 asm("D_8007ED6C");
void func_80026404_g4(Mat_g4 *, Vec3_g4 *) asm("func_80026404");
void RotMatrix_g4(void *, Mat_g4 *) asm("RotMatrix");
void CompMatrix_g4(Mat_g4 *, Mat_g4 *, Mat_g4 *) asm("CompMatrix");
void SetRotMatrix_g4(Mat_g4 *) asm("SetRotMatrix");
void SetTransMatrix_g4(Mat_g4 *) asm("SetTransMatrix");

/* Builds the model matrix: move to the origin, rotate by `rot`, move back out by pos + ofs, then
   apply the camera matrix and load the result into the GTE. */
void func_801C6FA4(Vec3_g4 *pos, void *rot, Vec3_g4 *ofs) {
    Vec3_g4 v;
    Mat_g4 m0 = D_801C79D0_g4;
    Mat_g4 m1 = D_801C79D0_g4;
    Mat_g4 m2 = D_801C79D0_g4;
    Mat_g4 out;

    v.x = -pos->x;
    v.y = -pos->y;
    v.z = -pos->z;
    func_80026404_g4(&m0, &v);
    RotMatrix_g4(rot, &m1);
    v.x = pos->x + ofs->x;
    v.y = pos->y + ofs->y;
    v.z = pos->z + ofs->z;
    func_80026404_g4(&m2, &v);
    CompMatrix_g4(&m1, &m0, &out);
    CompMatrix_g4(&m2, &out, &out);
    CompMatrix_g4(D_8007ED6C_g4, &out, &out);
    SetRotMatrix_g4(&out);
    SetTransMatrix_g4(&out);
}

extern s32 D_801C7A68_h7188 asm("D_801C7A68");
extern s32 D_801C7A64_h7188 asm("D_801C7A64");
extern s32 D_801C7A7C_h7188 asm("D_801C7A7C");
extern s32 D_801C7A74_h7188 asm("D_801C7A74");
extern s32 D_801C7A78_h7188 asm("D_801C7A78");
extern s32 D_801C7C80_h7188 asm("D_801C7C80");
void func_801C7188(s16 *a0) {
    D_801C7A68_h7188 = 0x100;
    D_801C7A64_h7188 = 0;
    D_801C7A7C_h7188 = a0[7];
    D_801C7A74_h7188 = a0[6];
    D_801C7A78_h7188 = a0[8];
    D_801C7C80_h7188 = a0[2];
}

s32 func_80029C68_b127(s32 *) asm("func_80029C68");
s32 func_8002B41C_b127() asm("func_8002B41C");
s32 func_8002E5B8_b127() asm("func_8002E5B8");
u8 *func_8003099C_b127(s32) asm("func_8003099C");
s32 func_8009B0D8_b127(s32, s32, u8) asm("func_8009B0D8");
extern s32 D_801C7A2C_b127 asm("D_801C7A2C");
extern s32 D_801C7A5C_b127 asm("D_801C7A5C");
extern s32 D_801C7A68_b127 asm("D_801C7A68");
extern u8 *D_801C7ABC_b127 asm("D_801C7ABC");

void func_801C71D0(void) {
    u8 *temp_v0;

    D_801C7A5C_b127 = 0;
    func_80029C68_b127(&D_801C7A2C_b127);
    func_8002E5B8_b127();
    D_801C7A68_b127 = 0;
    temp_v0 = func_8003099C_b127(0);
    D_801C7ABC_b127 = temp_v0;
    *(s16 *)(temp_v0 + 0xC) = 0x80;
    func_8009B0D8_b127(*(s32 *)temp_v0, 0x80, *(u8 *)(temp_v0 + 0x1A));
    func_8002B41C_b127();
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h723C;
typedef struct { Kz_h723C *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h723C;
extern s16 D_1F800010_h723C asm("D_1F800010");
extern Ac_h723C *D_801C7ABC_h723C asm("D_801C7ABC");
extern s32 D_801C7A5C_h723C asm("D_801C7A5C");
extern s32 D_801C7A68_h723C asm("D_801C7A68");
extern s32 D_801C7A64_h723C asm("D_801C7A64");
extern s32 D_801C7A6C_h723C asm("D_801C7A6C");
extern s32 D_801C7C80_h723C asm("D_801C7C80");
extern s32 D_8007EE0C_h723C asm("D_8007EE0C");
extern Ac_h723C *func_800309D0_h723C(s32) asm("func_800309D0");
extern void func_80096888_h723C(Kz_h723C *) asm("func_80096888");
extern void func_80094140_h723C(Kz_h723C *) asm("func_80094140");
extern void func_80094318_h723C(Kz_h723C *) asm("func_80094318");
extern void func_801C7940_h723C(Kz_h723C *, s32) asm("func_801C7940");
extern void func_80096190_h723C(Kz_h723C *, s32) asm("func_80096190");
extern void func_800961A4_h723C(Kz_h723C *, s32) asm("func_800961A4");
void func_801C723C(void) {
    Kz_h723C *k;

    D_801C7ABC_h723C = func_800309D0_h723C(0);
    D_801C7A5C_h723C += D_1F800010_h723C;
    k = D_801C7ABC_h723C->m;
    if (D_801C7A68_h723C == 0x100) {
        D_801C7A64_h723C += D_1F800010_h723C;
        D_801C7A6C_h723C += D_1F800010_h723C << 6;
        func_80096888_h723C(k);
        func_80094140_h723C(k);
        func_80094318_h723C(k);
        func_801C7940_h723C(k, D_8007EE0C_h723C);
        func_80096888_h723C(k);
        func_80094140_h723C(k);
        func_80094318_h723C(k);
        func_80096190_h723C(k, 1);
        if (D_801C7A64_h723C > D_801C7C80_h723C) {
            D_801C7A68_h723C = 0;
        }
    } else {
        func_800961A4_h723C(k, 1);
    }
}

s32 func_80029C94_b128(s32 *) asm("func_80029C94");
extern s32 D_801C7A2C_b128 asm("D_801C7A2C");

void func_801C7344(void) {
    func_80029C94_b128(&D_801C7A2C_b128);
}

s32 func_80025044_b129(s32) asm("func_80025044");
s32 func_80025114_b129(s32) asm("func_80025114");
extern s32 D_801C7A6C_b129 asm("D_801C7A6C");
extern s32 D_801C7A74_b129 asm("D_801C7A74");
extern s32 D_801C7A7C_b129 asm("D_801C7A7C");

void func_801C7368(u8 *arg0, u8 *arg1) {
    s32 temp_s3;
    s32 temp_s4;

    *(u16 *)arg1 = (u16) *(u16 *)arg0;
    temp_s4 = D_801C7A7C_b129;
    temp_s3 = D_801C7A6C_b129;
    *(s16 *)(arg1 + 2) = (s16) ((u16) *(s16 *)(arg0 + 2) + ((s32) (func_80025044_b129(temp_s3 + (*(s16 *)(arg0 + 2) << temp_s4)) * D_801C7A74_b129) >> 0xC));
    *(s16 *)(arg1 + 4) = (s16) (*(u16 *)(arg0 + 4) + ((s32) (func_80025114_b129(temp_s3 + (*(s16 *)(arg0 + 2) << temp_s4)) * D_801C7A74_b129) >> 0xC));
}

typedef struct { s16 vx, vy, vz, pad; } SV_h63D8_h742C;
typedef struct { u8 r, g, b, cd; } CV_h63D8_h742C;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h63D8_h742C;
typedef struct { u8 pad[0x24]; Mx_h63D8_h742C m; u8 pad2[0x6C - 0x44]; } Bone_h63D8_h742C;
typedef struct { s32 *hdr; u8 pad[0xB0]; Bone_h63D8_h742C *bones; } Obj_h63D8_h742C;
#define gte_ldv0_h63D8_h742C(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtv0_h63D8_h742C() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 3, 0")
#define gte_rt_h63D8_h742C() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")
#define gte_stsv_h63D8_h742C(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_SetRotMatrix_h63D8_h742C(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix_h63D8_h742C(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
void SetRotMatrix_h63D8_h742C(Mx_h63D8_h742C *) asm("SetRotMatrix");
void SetTransMatrix_h63D8_h742C(Mx_h63D8_h742C *) asm("SetTransMatrix");
void func_801C7368_h742C(SV_h63D8_h742C *, SV_h63D8_h742C *) asm("func_801C7368");
void LoadAverageShort12_h63D8_h742C(SV_h63D8_h742C *, SV_h63D8_h742C *, s32, s32, SV_h63D8_h742C *) asm("LoadAverageShort12");
/* Skin a model's vertices and normals: one-bone runs first, then two-bone weighted runs. */
void func_801C742C(Obj_h63D8_h742C *obj, SV_h63D8_h742C *out, CV_h63D8_h742C *outn) {
    s32 unused[2];
    CV_h63D8_h742C cv;
    SV_h63D8_h742C sv, va, vb;
    s32 unused2[4];
    Mx_h63D8_h742C m0, m1;
    s32 *tbl;
    s32 n, cnt;
    s32 *w, *e;
    CV_h63D8_h742C *nrm;
    SV_h63D8_h742C *v;
    Bone_h63D8_h742C *bones;

    tbl = (s32 *)obj->hdr[1];
    n = *tbl++;
    bones = obj->bones;
    while (--n != -1) {
        e = (s32 *)*tbl++;
        nrm = (CV_h63D8_h742C *)e[2];
        cnt = e[3];
        v = (SV_h63D8_h742C *)e[4];
        w = e + 5;
        while (--cnt != -1) {
            s32 num, b;

            num = *w++;
            b = num >> 16;
            num &= 0xFFFF;
            SetRotMatrix_h63D8_h742C(&bones[b].m);
            SetTransMatrix_h63D8_h742C(&bones[b].m);
            do {
                cv = *nrm;
                sv.vx = (s8)cv.r << 5;
                sv.vy = (s8)cv.g << 5;
                sv.vz = (s8)cv.b << 5;
                gte_ldv0_h63D8_h742C(&sv);
                gte_rtv0_h63D8_h742C();
                gte_stsv_h63D8_h742C(&sv);
                nrm += 1;
                cv.r = (u16)sv.vx >> 5;
                cv.g = (u16)sv.vy >> 5;
                cv.b = (u16)sv.vz >> 5;
                *outn++ = cv;
                gte_ldv0_h63D8_h742C(v);
                gte_rt_h63D8_h742C();
                v++;
                gte_stsv_h63D8_h742C(out);
                func_801C7368_h742C(out, out);
                out++;
            } while (--num);
        }
        cnt = *w++;
        v = (SV_h63D8_h742C *)*w++;
        while (--cnt != -1) {
            s32 num, b1, b0, w1, w0;

            num = *w++;
            b1 = *w++;
            b0 = *w++;
            w1 = b1 >> 16;
            b1 &= 0xFFFF;
            w0 = b0 >> 16;
            b0 &= 0xFFFF;
            m0 = bones[b0].m;
            m1 = bones[b1].m;
            do {
                gte_SetRotMatrix_h63D8_h742C(&m0);
                gte_SetTransMatrix_h63D8_h742C(&m0);
                cv = *nrm;
                sv.vx = (s8)cv.r << 5;
                sv.vy = (s8)cv.g << 5;
                sv.vz = (s8)cv.b << 5;
                gte_ldv0_h63D8_h742C(&sv);
                gte_rtv0_h63D8_h742C();
                gte_stsv_h63D8_h742C(&sv);
                nrm += 2;
                cv.r = (u16)sv.vx >> 5;
                cv.g = (u16)sv.vy >> 5;
                cv.b = (u16)sv.vz >> 5;
                *outn++ = cv;
                gte_ldv0_h63D8_h742C(v);
                gte_rt_h63D8_h742C();
                v++;
                gte_stsv_h63D8_h742C(&va);
                gte_SetRotMatrix_h63D8_h742C(&m1);
                gte_SetTransMatrix_h63D8_h742C(&m1);
                gte_ldv0_h63D8_h742C(v);
                gte_rt_h63D8_h742C();
                v++;
                gte_stsv_h63D8_h742C(&vb);
                LoadAverageShort12_h63D8_h742C(&va, &vb, w0, w1, out);
                func_801C7368_h742C(out, out);
                out++;
            } while (--num);
        }
    }
}

s32 func_80094140_b6(s32) asm("func_80094140");
s32 SetRotMatrix_b6(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b6(s32) asm("SetTransMatrix");
s32 func_80094318_b6(s32) asm("func_80094318");
s32 func_8009CDDC_b6(s32, s32) asm("func_8009CDDC");
s32 func_801C742C_b6(s32, s32, s32) asm("func_801C742C");
extern s32 D_800A123C_b6 asm("D_800A123C");
extern s32 D_800A1240_b6 asm("D_800A1240");
extern s32 D_800A1274_b6 asm("D_800A1274");

void func_801C7940(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s2;

    temp_s0 = D_800A123C_b6;
    temp_s2 = D_800A1240_b6;
    func_80094140_b6(arg0);
    func_80094318_b6(arg0);
    func_801C742C_b6(arg0, temp_s0, temp_s2);
    SetRotMatrix_b6(D_800A1274_b6);
    SetTransMatrix_b6(D_800A1274_b6);
    func_8009CDDC_b6(arg0, arg1);
}
