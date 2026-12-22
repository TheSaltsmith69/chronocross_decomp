#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b1_b711(s32, s32) asm("func_8002CEB4");
void func_801C7B6C_b1_1C76F0_b711(void) asm("func_801C76F0");
void func_801C7E8C_b1_1C79C8_b711(void) asm("func_801C79C8");
void func_801C7F9C_b1_1C7A48_b711(void) asm("func_801C7A48");
void func_801C79E8_b1_1C74B4_b711(s32) asm("func_801C74B4");
/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C79E8_b1_1C74B4_b711(arg1);
        break;
    case 0:
        func_801C7B6C_b1_1C76F0_b711();
        break;
    case 1:
        func_801C7E8C_b1_1C79C8_b711();
        break;
    case 2:
        func_801C7F9C_b1_1C7A48_b711();
        ret = func_8002CEB4_b1_b711(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b1_b711(mode, arg1);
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
extern u16 D_801C7B48_h5EAC asm("D_801C7B48");
extern s32 D_801C7B4C_h5EAC asm("D_801C7B4C");
extern s32 D_801C7B50_h5EAC asm("D_801C7B50");
extern s32 D_801C7B54_h5EAC asm("D_801C7B54");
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
    D_801C7B4C_h5EAC = arg3;
    D_801C7B54_h5EAC = arg2;
    D_801C7B48_h5EAC = obj->h;
    D_801C7B50_h5EAC = arg4;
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
extern s32 D_801C7B54_h5FEC asm("D_801C7B54");
void func_801C5FEC(s32 a0, s32 a1, SV_h5FEC_h5FEC *a2, u8 *a3, u8 *a4, u8 *a5) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z, uv;
    u8 u, v;
    u16 v2;
    s32 mode = D_801C7B54_h5FEC;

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
extern s32 D_801C7B4C_h62A4 asm("D_801C7B4C");
extern s32 D_801C7B50_h62A4 asm("D_801C7B50");
void func_801C5FEC_h62A4(s32, s32, SVec_h62A4 *, Cell_h62A4 *, u8 *, Tri_h62A4 *) asm("func_801C5FEC");
/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void func_801C62A4(SVec_h62A4 *verts, u16 count, Tri_h62A4 *tri, Cell_h62A4 *grid) {
    SVec_h62A4 v[3];
    u8 unused[0x30];
    s32 ox = D_801C7B4C_h62A4;
    s32 oz = D_801C7B50_h62A4;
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

extern s32 D_801C7B4C_h6558 asm("D_801C7B4C");
extern s32 D_801C7B50_h6558 asm("D_801C7B50");
typedef struct { s16 vx, vy, vz, pad; } SVec_h6558;
typedef struct {
    u8 pad0[6];
    u16 a;
    u8 pad8[2];
    u16 b;
    u8 padC[4];
    u16 idx[4];
} Quad_h6558;
extern s32 D_801C7B4C_h6558 asm("D_801C7B4C");
extern s32 D_801C7B50_h6558 asm("D_801C7B50");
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

    ox = D_801C7B4C_h6558;
    oz = D_801C7B50_h6558;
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
extern s32 D_801C7B4C_b713 asm("D_801C7B4C");
extern s32 D_801C7B50_b713 asm("D_801C7B50");
void func_801C5FDC_b6_1C5FEC_b713(s32, s32, SVec_b6 *, u8 *, s32 *, s32 *) asm("func_801C5FEC");
/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let func_801C5FEC fit each vertex to that cell. */
void func_801C6894(SVec_b6 *verts, s32 count, u8 *tri, u8 *grid) {
    s32 ox = D_801C7B4C_b713;
    s32 oz = D_801C7B50_b713;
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
            func_801C5FDC_b6_1C5FEC_b713(cx, cz, &v[0], cell, (s32 *)(tri + 0xC), (s32 *)tri);
            func_801C5FDC_b6_1C5FEC_b713(cx, cz, &v[1], cell, (s32 *)(tri + 0x10), (s32 *)(tri + 4));
            func_801C5FDC_b6_1C5FEC_b713(cx, cz, &v[2], cell, (s32 *)(tri + 0x14), (s32 *)(tri + 8));
            count--;
            *(u16 *)(tri + 0xE) = *(u16 *)(cell + 2);
            *(u16 *)(tri + 0x12) = *(u16 *)(cell + 6);
            tri += 0x1C;
        } while (count != 0);
    }
}

/* near-twin of func_801C6DB0 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_h3;
extern s32 D_801C7DF0_h3_1C7B4C_b716 asm("D_801C7B4C");
extern s32 D_801C7DF4_h3_1C7B50_b716 asm("D_801C7B50");
void func_801C624C_h3_1C5FEC_b716(s32, s32, Vec_h3 *, u8 *, u8 *, u8 *) asm("func_801C5FEC");
/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void func_801C6B50(Vec_h3 *verts, u16 count, u8 *quad, u8 *grid) {
    Vec_h3 v0, v1, v2, v3;
    u8 unused[48];
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    u8 *cell;

    ox = D_801C7DF0_h3_1C7B4C_b716;
    oz = D_801C7DF4_h3_1C7B50_b716;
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
        func_801C624C_h3_1C5FEC_b716(cx, cz, &v0, cell, quad + 0x10, quad);
        func_801C624C_h3_1C5FEC_b716(cx, cz, &v1, cell, quad + 0x14, quad + 4);
        func_801C624C_h3_1C5FEC_b716(cx, cz, &v2, cell, quad + 0x18, quad + 8);
        func_801C624C_h3_1C5FEC_b716(cx, cz, &v3, cell, quad + 0x1A, quad + 0xC);
        n--;
        *(u16 *)(quad + 0x12) = *(u16 *)(cell + 2);
        *(u16 *)(quad + 0x16) = *(u16 *)(cell + 6);
        quad += 0x24;
    }
}

/* near-twin of func_801C6E98 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vert_cent;
typedef struct { u8 pad0[4]; Vert_cent *verts; u8 pad8[0xC]; u16 count; } Mesh_cent;
void *memset_c_b0_b704(void *, s32, s32) asm("memset");
/* Centre of a mesh's vertices: the average of their x, y and z. */
void func_801C6E98(Mesh_cent *mesh, s32 *out) {
    s32 sum[4];
    Vert_cent *v;
    s32 i;

    memset_c_b0_b704(sum, 0, sizeof(sum));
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
extern Mat_g4 D_801C79D0_g4_1C7A6C_b727 asm("D_801C7A6C");
extern Mat_g4 *D_8007ED6C_g4_b727 asm("D_8007ED6C");
void func_80026404_g4_b727(Mat_g4 *, Vec3_g4 *) asm("func_80026404");
void RotMatrix_g4_b727(void *, Mat_g4 *) asm("RotMatrix");
void CompMatrix_g4_b727(Mat_g4 *, Mat_g4 *, Mat_g4 *) asm("CompMatrix");
void SetRotMatrix_g4_b727(Mat_g4 *) asm("SetRotMatrix");
void SetTransMatrix_g4_b727(Mat_g4 *) asm("SetTransMatrix");
/* Builds the model matrix: move to the origin, rotate by `rot`, move back out by pos + ofs, then
   apply the camera matrix and load the result into the GTE. */
void func_801C6FA4(Vec3_g4 *pos, void *rot, Vec3_g4 *ofs) {
    Vec3_g4 v;
    Mat_g4 m0 = D_801C79D0_g4_1C7A6C_b727;
    Mat_g4 m1 = D_801C79D0_g4_1C7A6C_b727;
    Mat_g4 m2 = D_801C79D0_g4_1C7A6C_b727;
    Mat_g4 out;

    v.x = -pos->x;
    v.y = -pos->y;
    v.z = -pos->z;
    func_80026404_g4_b727(&m0, &v);
    RotMatrix_g4_b727(rot, &m1);
    v.x = pos->x + ofs->x;
    v.y = pos->y + ofs->y;
    v.z = pos->z + ofs->z;
    func_80026404_g4_b727(&m2, &v);
    CompMatrix_g4_b727(&m1, &m0, &out);
    CompMatrix_g4_b727(&m2, &out, &out);
    CompMatrix_g4_b727(D_8007ED6C_g4_b727, &out, &out);
    SetRotMatrix_g4_b727(&out);
    SetTransMatrix_g4_b727(&out);
}

typedef struct { s32 x, y, z, w; } V4_h7188;
typedef struct { s16 x, y, z, w; } S4_h7188;
typedef struct { u8 p[0x26]; s16 h26; } Mo_h7188;
typedef struct { u16 h0, h2, h4, h6; u8 p8[0x10]; s32 w18, w1C, w20; u8 p1[0x14]; Mo_h7188 *w38; u8 p2[0xC]; s32 w48; } Ob_h7188;
extern void *memset_h7188(void *, s32, s32) asm("memset");
extern u16 D_1F800010_h7188 asm("D_1F800010");
extern s32 func_80041F0C_h7188(s32, s32) asm("func_80041F0C");
extern s32 func_80041F6C_h7188(s32) asm("func_80041F6C");
extern void func_8003B490_h7188(s32, S4_h7188 *) asm("func_8003B490");
extern void func_8003B2B0_h7188(s32) asm("func_8003B2B0");
extern s32 D_801C7D2C_h7188 asm("D_801C7D2C");
extern s32 rand_h7188(void) asm("rand");
extern void func_801C6FA4_h7188(void *, S4_h7188 *, V4_h7188 *) asm("func_801C6FA4");
extern void func_8008EF4C_h7188(Mo_h7188 *, u8 *) asm("func_8008EF4C");
extern u8 D_801C7D4C_h7188[] asm("D_801C7D4C");
extern s32 D_8007EE0C_h7188 asm("D_8007EE0C");
extern void func_80090E44_h7188(Mo_h7188 *, s32) asm("func_80090E44");
extern void func_80033F20_h7188(Ob_h7188 *) asm("func_80033F20");
void func_801C7188(Ob_h7188 *p) {
    S4_h7188 r;
    V4_h7188 v;
    S4_h7188 a, b;

    memset_h7188(&r, 0, 8);
    memset_h7188(&v, 0, 16);
    p->h0 += D_1F800010_h7188;
    if (p->h2 < p->h0) {
        v.x = p->w18 >> 4;
        v.y = p->w1C >> 4;
        v.z = p->w20 >> 4;
        if (p->w48 == 0) {
            D_801C7D2C_h7188 = func_80041F0C_h7188(0xA, 0x6B6F6D73);
            if (D_801C7D2C_h7188 != 0) {
                a.x = v.x;
                a.y = v.y;
                a.z = v.z;
                func_8003B490_h7188(D_801C7D2C_h7188, &a);
                func_8003B2B0_h7188(func_80041F6C_h7188(D_801C7D2C_h7188));
                p->w48 = 1;
            }
            D_801C7D2C_h7188 = func_80041F0C_h7188(0xA, ((rand_h7188() % 3 + '0') << 24) | 0x313068);
            if (D_801C7D2C_h7188 != 0) {
                b.x = v.x;
                b.y = v.y;
                b.z = v.z;
                func_8003B490_h7188(D_801C7D2C_h7188, &b);
                func_8003B2B0_h7188(func_80041F6C_h7188(D_801C7D2C_h7188));
                p->w48 = 1;
            }
        }
        func_801C6FA4_h7188(p->p8, &r, &v);
        p->w38->h26 = 0x32;
        func_8008EF4C_h7188(p->w38, D_801C7D4C_h7188);
        func_80090E44_h7188(p->w38, D_8007EE0C_h7188);
    }
    if (p->h0 > p->h4) {
        func_80033F20_h7188(p);
    }
}

typedef struct { s16 x, y, z, w; } Sv_h7388;
typedef struct { s32 x, y, z, w; } Vc_h7388;
typedef struct { s16 h0, h2, h4, h6; u8 p8[0x10]; Vc_h7388 v18; s16 h28, h2A, h2C, h2E; Sv_h7388 v30; s32 w38, w3C; s16 h40, h42, h44, h46; s32 w48; } Tk_h7388;
extern Tk_h7388 *func_80033D80_h7388(s32, void *) asm("func_80033D80");
extern void func_801C7188_h7388() asm("func_801C7188");
extern void func_801C6E98_h7388(s32, u8 *) asm("func_801C6E98");
void func_801C7388(s32 u, s32 a, Sv_h7388 *r, Vc_h7388 *p, s32 d, s32 e, s32 f, s32 g) {
    Tk_h7388 *t = func_80033D80_h7388(0x4C, func_801C7188_h7388);

    if (t != 0) {
        t->h0 = 0;
        t->h2 = d;
        t->h4 = e;
        t->h6 = f;
        t->w38 = a;
        func_801C6E98_h7388(a, t->p8);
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

void func_801C747C(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3) {
    *arg2 = (s32) (arg0 + 0x1400) >> 9;
    *arg3 = (s32) (arg1 + 0x1400) >> 8;
}

void func_801C7498(s32 arg0, s32 arg1, u8 *arg2) {
    *(s32 *)arg2 = (s32) ((arg0 << 9) - 0x1200);
    *(s32 *)(arg2 + 8) = (s32) ((arg1 << 8) - 0x1500);
}

typedef struct { s16 x, y, z, w; } S4_h74B4;
typedef struct { s32 x, y, z, w; } V4_h74B4;
typedef struct { u8 p[0x26]; s16 h26; u8 p1[0x5C]; s32 w84, w88, w8C; } Mo_h74B4;
typedef struct { Mo_h74B4 *w0; } Ac_h74B4;
typedef struct { s16 h0, h2, h4; } Ev_h74B4;
extern S4_h74B4 D_801C7AB8_h74B4 asm("D_801C7AB8");
extern void memset_h74B4(void *, s32, s32) asm("memset");
extern Ac_h74B4 *func_800309D0_h74B4(s32) asm("func_800309D0");
extern Ac_h74B4 *D_801C7B84_h74B4 asm("D_801C7B84");
extern void func_801C747C_h74B4(s32, s32, s32 *, s32 *) asm("func_801C747C");
extern Ac_h74B4 *func_8003099C_h74B4(s32) asm("func_8003099C");
extern void func_8009789C_h74B4(Mo_h74B4 *, s32, V4_h74B4 *) asm("func_8009789C");
extern s32 D_801C7B40_h74B4 asm("D_801C7B40");
extern s32 D_801C7D48_h74B4 asm("D_801C7D48");
extern s32 func_80041F0C_h74B4(s32, s32) asm("func_80041F0C");
extern Mo_h74B4 *func_80041F6C_h74B4(s32) asm("func_80041F6C");
extern Mo_h74B4 *D_801C7D28_h74B4 asm("D_801C7D28");
extern void func_801C7498_h74B4(s32, s32, V4_h74B4 *) asm("func_801C7498");
extern s32 D_801C7B88_h74B4 asm("D_801C7B88");
extern void func_801C5EAC_h74B4(Mo_h74B4 *, s32, s32, s32, s32) asm("func_801C5EAC");
extern void func_801C7388_h74B4(s32, Mo_h74B4 *, S4_h74B4 *, V4_h74B4 *, s32, s32, s32, s32) asm("func_801C7388");
extern s32 D_801C7B44_h74B4 asm("D_801C7B44");
void func_801C74B4(Ev_h74B4 *e) {
    S4_h74B4 a = D_801C7AB8_h74B4;
    V4_h74B4 b;
    V4_h74B4 c;
    s32 x0, y0, x1, y1;
    s32 d, n, dir, x, z, st, i;

    memset_h74B4(&b, 0, 16);
    D_801C7B84_h74B4 = func_800309D0_h74B4(0);
    func_801C747C_h74B4(D_801C7B84_h74B4->w0->w84 >> 12, D_801C7B84_h74B4->w0->w8C >> 12, &x0, &y0);
    D_801C7B84_h74B4 = func_8003099C_h74B4(0);
    func_8009789C_h74B4(D_801C7B84_h74B4->w0, 8, &c);
    func_801C747C_h74B4(c.x, c.z, &x1, &y1);
    D_801C7B40_h74B4 = 0;
    D_801C7D48_h74B4 = e->h4;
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
        s32 k = func_80041F0C_h74B4(0xE, ((i + 0x30) << 16) + 0x30003062);
        if (k != 0) {
            D_801C7D28_h74B4 = func_80041F6C_h74B4(k);
            D_801C7D28_h74B4->h26 = 0x50;
            func_801C7498_h74B4(x, z >> 12, &b);
            func_801C5EAC_h74B4(D_801C7D28_h74B4, D_801C7B88_h74B4, 2, b.x, b.z);
            b.x <<= 4;
            b.z <<= 4;
            func_801C7388_h74B4(0, D_801C7D28_h74B4, &a, &b, i * 4, D_801C7D48_h74B4, 0, i);
        }
        x += dir;
        z += st;
    }
    D_801C7B44_h74B4 = 0x100;
}

typedef struct { s16 x, y, z, w; } S4_h76F0;
typedef struct { u16 x, y, z, w; } U4_h76F0;
typedef struct { u8 r, g, b; } C3_h76F0;
typedef struct { s32 w0, w4; u32 a : 7; u32 f7 : 1; u32 c : 6; u32 sz : 17; u32 f31 : 1; s32 d[1]; } Nh_h76F0;
typedef struct { u8 p[0x12]; s16 h12; s32 w14; s32 w18; s16 h1C; } Hd_h76F0;
typedef struct { s32 *w0; u8 p[8]; s16 hC; u8 p1[0xC]; u8 b1A; } Ac_h76F0;
extern void func_801C76F0_h76F0(void) asm("func_801C76F0");
extern const S4_h76F0 D_801C7AC0_h76F0 asm("D_801C7AC0");
extern s32 D_801C7B38_h76F0 asm("D_801C7B38");
extern Nh_h76F0 *func_8004208C_h76F0(Nh_h76F0 *, s32, s32) asm("func_8004208C");
extern Hd_h76F0 *func_80041F6C_h76F0(Nh_h76F0 *) asm("func_80041F6C");
extern Hd_h76F0 *D_801C7B88_h76F0 asm("D_801C7B88");
extern Nh_h76F0 *func_80041F0C_h76F0(s32, s32) asm("func_80041F0C");
extern U4_h76F0 *func_80030814_h76F0(s32, s32) asm("func_80030814");
extern C3_h76F0 D_801C7D4C_h76F0 asm("D_801C7D4C");
extern s32 rand_h76F0(void) asm("rand");
extern void func_8008EC94_h76F0(Hd_h76F0 *) asm("func_8008EC94");
extern Nh_h76F0 *func_8003D8F4_h76F0(s32, s32, s32) asm("func_8003D8F4");
extern void memcpy_h76F0(void *, void *, s32) asm("memcpy");
extern void func_8008EBEC_h76F0(void *) asm("func_8008EBEC");
extern void func_80041EB4_h76F0(Nh_h76F0 *, s32) asm("func_80041EB4");
extern void func_800413F8_h76F0(Nh_h76F0 *) asm("func_800413F8");
extern S4_h76F0 D_801C7B00_h76F0[] asm("D_801C7B00");
extern void func_801C5EAC_h76F0(Hd_h76F0 *, Hd_h76F0 *, s32, s32, s32) asm("func_801C5EAC");
extern Ac_h76F0 *func_8003099C_h76F0(s32) asm("func_8003099C");
extern s32 *D_801C7B58_h76F0 asm("D_801C7B58");
extern Ac_h76F0 *D_801C7B84_h76F0 asm("D_801C7B84");
extern void func_80029C68_h76F0(void *) asm("func_80029C68");
extern u8 D_801C7AD0_h76F0[] asm("D_801C7AD0");
extern void func_8002E5B8_h76F0(void) asm("func_8002E5B8");
extern s32 D_801C7B44_h76F0 asm("D_801C7B44");
extern void func_8009B0D8_h76F0(s32 *, s32, u8) asm("func_8009B0D8");
void func_801C76F0_h76F0(void) {
    S4_h76F0 v = D_801C7AC0_h76F0;
    U4_h76F0 c;
    U4_h76F0 *e;
    Nh_h76F0 *r, *d;
    s32 i, n, j;

    D_801C7B38_h76F0 = 0;
    r = 0;
    while ((r = func_8004208C_h76F0(r, 0x13, 0)) != 0) {
        D_801C7B88_h76F0 = func_80041F6C_h76F0(r);
        D_801C7B88_h76F0->h12 = 0;
        D_801C7B88_h76F0->h1C = 100;
    }
    e = func_80030814_h76F0(func_80041F6C_h76F0(func_80041F0C_h76F0(0xA, 0x676E6972))->w14, 0x20);
    c.x = e->y;
    c.y = e->z;
    c.z = e->w;
    D_801C7D4C_h76F0.r = c.x >> 4;
    D_801C7D4C_h76F0.g = c.y >> 4;
    D_801C7D4C_h76F0.b = c.z >> 4;
    for (i = 0; i < 30; i++) {
        r = func_80041F0C_h76F0(2, ((rand_h76F0() % 3 + 0x30) << 24) | 0x303062);
        n = r->sz * 4;
        func_8008EC94_h76F0(func_80041F6C_h76F0(r));
        n += 0xC;
        d = func_8003D8F4_h76F0(n, 1, 6);
        memcpy_h76F0(d, r, n);
        d->f31 = 0;
        d->f7 = 0;
        d->w4 = 0x30003062 + ((i + 0x31) << 16);
        d->w0 = 0;
        func_8008EBEC_h76F0(d->d);
        func_80041EB4_h76F0(d, 0);
        func_800413F8_h76F0(d);
        func_8008EBEC_h76F0(func_80041F6C_h76F0(r));
    }
    for (j = 0; j < 6; j++) {
        func_801C5EAC_h76F0(func_80041F6C_h76F0(func_80041F0C_h76F0(0xE, ((j + 0x30) << 24) + 0x303068)), D_801C7B88_h76F0, 2, D_801C7B00_h76F0[j].x, D_801C7B00_h76F0[j].z);
    }
    D_801C7B84_h76F0 = func_8003099C_h76F0(0);
    D_801C7B58_h76F0 = D_801C7B84_h76F0->w0;
    func_80029C68_h76F0(D_801C7AD0_h76F0);
    func_8002E5B8_h76F0();
    D_801C7B44_h76F0 = 0;
    D_801C7B84_h76F0 = func_8003099C_h76F0(0);
    D_801C7B84_h76F0->hC = 0x80;
    func_8009B0D8_h76F0(D_801C7B84_h76F0->w0, 0x80, D_801C7B84_h76F0->b1A);
}

typedef struct { s16 vx, vy, vz, pad; } SVEC_k;
extern SVEC_k D_801C7AC8_k asm("D_801C7AC8");
extern s32 D_801C7B38_k asm("D_801C7B38");
extern s32 D_801C7B40_k asm("D_801C7B40");
extern s32 D_801C7B44_k asm("D_801C7B44");
extern s32 D_801C7D48_k asm("D_801C7D48");
extern s16 D_1F800010_k asm("D_1F800010");
void func_801C79C8(void) { SVEC_k v; v = D_801C7AC8_k; D_801C7B38_k += D_1F800010_k; if (D_801C7B44_k == 0x100) { D_801C7B40_k += D_1F800010_k; if (D_801C7D48_k < D_801C7B40_k) { D_801C7B44_k = 0; } } }

s32 func_80029C94_b212(s32 *) asm("func_80029C94");
extern s32 D_801C7AD0_b212 asm("D_801C7AD0");

void func_801C7A48(void) {
    func_80029C94_b212(&D_801C7AD0_b212);
}
