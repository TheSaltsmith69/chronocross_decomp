#include "common.h"

s32 func_8002CEB4_b1(s32, s32) asm("func_8002CEB4");
void func_801C7B6C_b1(void) asm("func_801C7B6C");
void func_801C7E8C_b1(void) asm("func_801C7E8C");
void func_801C7F9C_b1(void) asm("func_801C7F9C");
void func_801C79E8_b1(s32) asm("func_801C79E8");

/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C79E8_b1(arg1);
        break;
    case 0:
        func_801C7B6C_b1();
        break;
    case 1:
        func_801C7E8C_b1();
        break;
    case 2:
        func_801C7F9C_b1();
        ret = func_8002CEB4_b1(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b1(mode, arg1);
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
extern u16 D_801C80BC_h5EAC asm("D_801C80BC");
extern s32 D_801C80C0_h5EAC asm("D_801C80C0");
extern s32 D_801C80C4_h5EAC asm("D_801C80C4");
extern s32 D_801C80C8_h5EAC asm("D_801C80C8");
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
    D_801C80C0_h5EAC = arg3;
    D_801C80C8_h5EAC = arg2;
    D_801C80BC_h5EAC = obj->h;
    D_801C80C4_h5EAC = arg4;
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

typedef struct { s16 vx, vy, vz, pad; } SV_h5FEC;
typedef struct { u8 u, v; u8 p[2]; u16 w; } UV_h5FEC;
extern s32 D_801C80C8_h5FEC asm("D_801C80C8");
void func_801C5FEC(s32 a0, s32 a1, SV_h5FEC *a2, u8 *a3, u8 *a4, u8 *a5) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z, uv;
    u8 u, v;
    u16 v2;
    s32 mode = D_801C80C8_h5FEC;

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
extern s32 D_801C80C0_h62A4 asm("D_801C80C0");
extern s32 D_801C80C4_h62A4 asm("D_801C80C4");
void func_801C5FEC_h62A4(s32, s32, SVec_h62A4 *, Cell_h62A4 *, u8 *, Tri_h62A4 *) asm("func_801C5FEC");
/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void func_801C62A4(SVec_h62A4 *verts, u16 count, Tri_h62A4 *tri, Cell_h62A4 *grid) {
    SVec_h62A4 v[3];
    u8 unused[0x30];
    s32 ox = D_801C80C0_h62A4;
    s32 oz = D_801C80C4_h62A4;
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

extern s32 D_801C80C0_h6558 asm("D_801C80C0");
extern s32 D_801C80C4_h6558 asm("D_801C80C4");
typedef struct { s16 vx, vy, vz, pad; } SVec_h6558;
typedef struct {
    u8 pad0[6];
    u16 a;
    u8 pad8[2];
    u16 b;
    u8 padC[4];
    u16 idx[4];
} Quad_h6558;
extern s32 D_801C80C0_h6558 asm("D_801C80C0");
extern s32 D_801C80C4_h6558 asm("D_801C80C4");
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

    ox = D_801C80C0_h6558;
    oz = D_801C80C4_h6558;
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
extern s32 D_801C80C0_b714 asm("D_801C80C0");
extern s32 D_801C80C4_b714 asm("D_801C80C4");
void func_801C5FDC_b6_1C5FEC_b714(s32, s32, SVec_b6 *, u8 *, s32 *, s32 *) asm("func_801C5FEC");
/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let func_801C5FEC fit each vertex to that cell. */
void func_801C6894(SVec_b6 *verts, s32 count, u8 *tri, u8 *grid) {
    s32 ox = D_801C80C0_b714;
    s32 oz = D_801C80C4_b714;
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
            func_801C5FDC_b6_1C5FEC_b714(cx, cz, &v[0], cell, (s32 *)(tri + 0xC), (s32 *)tri);
            func_801C5FDC_b6_1C5FEC_b714(cx, cz, &v[1], cell, (s32 *)(tri + 0x10), (s32 *)(tri + 4));
            func_801C5FDC_b6_1C5FEC_b714(cx, cz, &v[2], cell, (s32 *)(tri + 0x14), (s32 *)(tri + 8));
            count--;
            *(u16 *)(tri + 0xE) = *(u16 *)(cell + 2);
            *(u16 *)(tri + 0x12) = *(u16 *)(cell + 6);
            tri += 0x1C;
        } while (count != 0);
    }
}

/* near-twin of func_801C6DB0 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_h3;
extern s32 D_801C7DF0_h3_1C80C0_b717 asm("D_801C80C0");
extern s32 D_801C7DF4_h3_1C80C4_b717 asm("D_801C80C4");
void func_801C624C_h3_1C5FEC_b717(s32, s32, Vec_h3 *, u8 *, u8 *, u8 *) asm("func_801C5FEC");
/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void func_801C6B50(Vec_h3 *verts, u16 count, u8 *quad, u8 *grid) {
    Vec_h3 v0, v1, v2, v3;
    u8 unused[48];
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    u8 *cell;

    ox = D_801C7DF0_h3_1C80C0_b717;
    oz = D_801C7DF4_h3_1C80C4_b717;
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
        func_801C624C_h3_1C5FEC_b717(cx, cz, &v0, cell, quad + 0x10, quad);
        func_801C624C_h3_1C5FEC_b717(cx, cz, &v1, cell, quad + 0x14, quad + 4);
        func_801C624C_h3_1C5FEC_b717(cx, cz, &v2, cell, quad + 0x18, quad + 8);
        func_801C624C_h3_1C5FEC_b717(cx, cz, &v3, cell, quad + 0x1A, quad + 0xC);
        n--;
        *(u16 *)(quad + 0x12) = *(u16 *)(cell + 2);
        *(u16 *)(quad + 0x16) = *(u16 *)(cell + 6);
        quad += 0x24;
    }
}

typedef struct { s16 x, y, z, pad; } Vert_cent;
typedef struct { u8 pad0[4]; Vert_cent *verts; u8 pad8[0xC]; u16 count; } Mesh_cent;
void *memset_c_b0(void *, s32, s32) asm("memset");

/* Centre of a mesh's vertices: the average of their x, y and z. */
void func_801C6E98(Mesh_cent *mesh, s32 *out) {
    s32 sum[4];
    Vert_cent *v;
    s32 i;

    memset_c_b0(sum, 0, sizeof(sum));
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
extern Mat_g4 D_801C79D0_g4_1C7FC0_b728 asm("D_801C7FC0");
extern Mat_g4 *D_8007ED6C_g4_b728 asm("D_8007ED6C");
void func_80026404_g4_b728(Mat_g4 *, Vec3_g4 *) asm("func_80026404");
void RotMatrix_g4_b728(void *, Mat_g4 *) asm("RotMatrix");
void CompMatrix_g4_b728(Mat_g4 *, Mat_g4 *, Mat_g4 *) asm("CompMatrix");
void SetRotMatrix_g4_b728(Mat_g4 *) asm("SetRotMatrix");
void SetTransMatrix_g4_b728(Mat_g4 *) asm("SetTransMatrix");
/* Builds the model matrix: move to the origin, rotate by `rot`, move back out by pos + ofs, then
   apply the camera matrix and load the result into the GTE. */
void func_801C6FA4(Vec3_g4 *pos, void *rot, Vec3_g4 *ofs) {
    Vec3_g4 v;
    Mat_g4 m0 = D_801C79D0_g4_1C7FC0_b728;
    Mat_g4 m1 = D_801C79D0_g4_1C7FC0_b728;
    Mat_g4 m2 = D_801C79D0_g4_1C7FC0_b728;
    Mat_g4 out;

    v.x = -pos->x;
    v.y = -pos->y;
    v.z = -pos->z;
    func_80026404_g4_b728(&m0, &v);
    RotMatrix_g4_b728(rot, &m1);
    v.x = pos->x + ofs->x;
    v.y = pos->y + ofs->y;
    v.z = pos->z + ofs->z;
    func_80026404_g4_b728(&m2, &v);
    CompMatrix_g4_b728(&m1, &m0, &out);
    CompMatrix_g4_b728(&m2, &out, &out);
    CompMatrix_g4_b728(D_8007ED6C_g4_b728, &out, &out);
    SetRotMatrix_g4_b728(&out);
    SetTransMatrix_g4_b728(&out);
}

typedef struct { s32 x, y, z, w; } V4_h7188;
typedef struct { s16 x, y, z, w; } S4_h7188;
typedef struct { u8 p[0x26]; s16 h26; } Mo_h7188;
typedef struct { u16 h0, h2, h4, h6; u8 p8[0x10]; V4_h7188 v18; u8 p1[8]; s16 h30, h32, h34, h36; Mo_h7188 *w38; s32 w3C; } Ob_h7188;
extern void func_801C7188_h7188(Ob_h7188 *) asm("func_801C7188");
extern void *memset_h7188(void *, s32, s32) asm("memset");
extern u16 D_1F800010_h7188 asm("D_1F800010");
extern V4_h7188 D_801C800C_h7188 asm("D_801C800C");
extern S4_h7188 D_801C801C_h7188 asm("D_801C801C");
extern s32 rand_h7188(void) asm("rand");
extern void func_801C6FA4_h7188(void *, S4_h7188 *, V4_h7188 *) asm("func_801C6FA4");
extern s32 D_8007EE0C_h7188 asm("D_8007EE0C");
extern void func_80090E44_h7188(Mo_h7188 *, s32) asm("func_80090E44");
extern void func_80033F20_h7188(Ob_h7188 *) asm("func_80033F20");
extern s32 D_801C82A0_h7188 asm("D_801C82A0");
extern s32 D_801C80FC_h7188 asm("D_801C80FC");
extern s32 func_80041F0C_h7188(s32, s32) asm("func_80041F0C");
extern Mo_h7188 *func_80041F6C_h7188(s32) asm("func_80041F6C");
extern void func_801C5EAC_h7188(Mo_h7188 *, s32, s32, s32, s32) asm("func_801C5EAC");
extern void func_801C78DC_h7188(s32, Mo_h7188 *, S4_h7188 *, V4_h7188 *, s32, s32, s32, s32) asm("func_801C78DC");
void func_801C7188_h7188(Ob_h7188 *p) {
    S4_h7188 r;
    V4_h7188 v;
    s32 i, d;

    memset_h7188(&r, 0, 8);
    v = D_801C800C_h7188;
    p->h0 += D_1F800010_h7188;
    if (p->h2 < p->h0) {
        if (p->h0 < p->h6) {
            d = (s16)D_1F800010_h7188;
            p->v18.x += p->h30 * d;
            p->v18.y += p->h32 * d;
            p->v18.z += p->h34 * d;
            p->h32 += d * 32;
            v.x = p->v18.x >> 4;
            v.y = p->v18.y >> 4;
            v.z = p->v18.z >> 4;
        } else if (p->h0 < p->h6 + 0x14) {
            v.x = (p->v18.x >> 4) + rand_h7188() % 10;
            v.y = (p->v18.y >> 4) + rand_h7188() % 30;
            v.z = (p->v18.z >> 4) + rand_h7188() % 10;
        } else {
            v.x = p->v18.x >> 4;
            v.y = p->v18.y >> 4;
            v.z = p->v18.z >> 4;
        }
    } else {
        v.x = p->v18.x >> 4;
        v.y = p->v18.y >> 4;
        v.z = p->v18.z >> 4;
    }
    func_801C6FA4_h7188(p->p8, &r, &v);
    func_80090E44_h7188(p->w38, D_8007EE0C_h7188);
    if (p->h0 > p->h4) {
        for (i = 0; i < 5; i++) {
            S4_h7188 q = D_801C801C_h7188;
            Mo_h7188 *m;
            s32 k = ((i + '0') << 24) + 0x3062;
            D_801C82A0_h7188 = func_80041F0C_h7188(0xE, ((p->w3C + '0') << 16) + k);
            q.x = 0x18 - rand_h7188() % 48;
            q.y = 0xF - rand_h7188() % 30;
            q.z = 0x1E - rand_h7188() % 60;
            if (D_801C82A0_h7188 != 0) {
                m = func_80041F6C_h7188(D_801C82A0_h7188);
                func_801C5EAC_h7188(m, D_801C80FC_h7188, 2, p->v18.x >> 4, 0);
                func_801C78DC_h7188(1, m, &q, &p->v18, 0, 0x78, rand_h7188() % 16, p->w3C);
            }
        }
        func_80033F20_h7188(p);
    }
}

typedef struct { s16 x, y, z, w; } S4_h75BC;
typedef struct { s32 x, y, z, w; } V4_h75BC;
typedef struct { u16 h0, h2, h4, h6; u8 m8[0x10]; s32 w18, w1C, w20, w24; S4_h75BC r28; S4_h75BC s30; s32 w38, w3C; s16 h40[3]; } Ob_h75BC;
extern void func_801C75BC_h75BC(Ob_h75BC *) asm("func_801C75BC");
extern s16 D_1F800010_h75BC asm("D_1F800010");
extern const V4_h75BC D_801C800C_h75BC asm("D_801C800C");
extern void func_801C6FA4_h75BC(void *, S4_h75BC *, V4_h75BC *) asm("func_801C6FA4");
extern s32 D_8007EE0C_h75BC asm("D_8007EE0C");
extern void func_80090E44_h75BC(s32, s32) asm("func_80090E44");
extern void func_8008EF4C_h75BC(s32, u8 *) asm("func_8008EF4C");
extern void func_8008EF24_h75BC(s32, s32) asm("func_8008EF24");
extern void func_8008EF68_h75BC(s32, s32) asm("func_8008EF68");
extern void func_80033F20_h75BC(Ob_h75BC *) asm("func_80033F20");
void func_801C75BC_h75BC(Ob_h75BC *o) {
    S4_h75BC r = {0};
    V4_h75BC t = D_801C800C_h75BC;
    u8 c[4];

    r = o->r28;
    t.x = o->w18 >> 4;
    t.y = o->w1C >> 4;
    t.z = o->w20 >> 4;
    func_801C6FA4_h75BC(o->m8, &r, &t);
    if (o->h0 >= o->h2) {
        if (o->h0 < o->h6 + 0x28) {
            if (o->h0 < o->h6) {
                o->r28.x += o->s30.x * D_1F800010_h75BC;
                o->r28.y += o->s30.y * D_1F800010_h75BC;
                o->r28.z += o->s30.z * D_1F800010_h75BC;
                o->w1C -= D_1F800010_h75BC * 200;
            } else {
                o->w1C += D_1F800010_h75BC * 100;
            }
            func_80090E44_h75BC(o->w38, D_8007EE0C_h75BC);
        } else {
            if (o->h40[0] > 0) o->h40[0] -= D_1F800010_h75BC * 13;
            else o->h40[0] = 0;
            if (o->h40[1] > 0) o->h40[1] -= D_1F800010_h75BC * 13;
            else o->h40[1] = 0;
            if (o->h40[2] > 0) o->h40[2] -= D_1F800010_h75BC * 13;
            else o->h40[2] = 0;
            c[0] = (u16)o->h40[0] >> 4;
            c[1] = (u16)o->h40[1] >> 4;
            c[2] = (u16)o->h40[2] >> 4;
            func_8008EF4C_h75BC(o->w38, c);
            func_8008EF24_h75BC(o->w38, 2);
            func_8008EF68_h75BC(o->w38, 1);
            func_80090E44_h75BC(o->w38, D_8007EE0C_h75BC);
            func_8008EF4C_h75BC(o->w38, c);
            func_8008EF68_h75BC(o->w38, 2);
            func_80090E44_h75BC(o->w38, D_8007EE0C_h75BC);
        }
    }
    o->h0 += D_1F800010_h75BC;
    if (o->h4 < o->h0) func_80033F20_h75BC(o);
}

typedef struct { s16 x, y, z, w; } Sv_h78DC;
typedef struct { s32 x, y, z, w; } Vc_h78DC;
typedef struct { s16 h0, h2, h4, h6; u8 p8[0x10]; Vc_h78DC v18; s16 h28, h2A, h2C, h2E; Sv_h78DC v30; s32 w38, w3C; s16 h40, h42, h44, h46; s32 w48; } Tk_h78DC;
extern Tk_h78DC *func_80033D80_h78DC(s32, void *) asm("func_80033D80");
extern void func_801C7188_h78DC() asm("func_801C7188");
extern void func_801C75BC_h78DC() asm("func_801C75BC");
extern void func_801C6E98_h78DC(s32, u8 *) asm("func_801C6E98");
void func_801C78DC(s32 u, s32 a, Sv_h78DC *r, Vc_h78DC *p, s32 d, s32 e, s32 f, s32 g) {
    Tk_h78DC *t;

    if (u == 0) {
        t = func_80033D80_h78DC(0x4C, func_801C7188_h78DC);
    } else {
        t = func_80033D80_h78DC(0x4C, func_801C75BC_h78DC);
    }
    if (t != 0) {
        t->h0 = 0;
        t->h2 = d;
        t->h4 = e;
        t->h6 = f;
        t->w38 = a;
        func_801C6E98_h78DC(a, t->p8);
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

typedef struct { s32 x, y, z, w; } V4_h79E8;
typedef struct { s16 x, y, z, w; } S4_h79E8;
typedef struct { u8 p[0x26]; s16 h26; } Mo_h79E8;
typedef struct { u8 p[4]; s16 h4; } Ev_h79E8;
extern S4_h79E8 D_801C8024_h79E8 asm("D_801C8024");
extern void *memset_h79E8(void *, s32, s32) asm("memset");
extern s32 D_801C80B4_h79E8 asm("D_801C80B4");
extern s32 D_801C82BC_h79E8 asm("D_801C82BC");
extern Mo_h79E8 *D_801C829C_h79E8 asm("D_801C829C");
extern s32 D_801C80FC_h79E8 asm("D_801C80FC");
extern s32 D_801C808C_h79E8[] asm("D_801C808C");
extern s32 D_801C806C_h79E8[] asm("D_801C806C");
extern s32 func_80041F0C_h79E8(s32, s32) asm("func_80041F0C");
extern Mo_h79E8 *func_80041F6C_h79E8(s32) asm("func_80041F6C");
extern void func_801C5EAC_h79E8(Mo_h79E8 *, s32, s32, s32, s32) asm("func_801C5EAC");
extern void func_801C78DC_h79E8(s32, Mo_h79E8 *, S4_h79E8 *, V4_h79E8 *, s32, s32, s32, s32) asm("func_801C78DC");
extern s32 D_801C80B8_h79E8 asm("D_801C80B8");
void func_801C79E8(Ev_h79E8 *e) {
    S4_h79E8 r = D_801C8024_h79E8;
    V4_h79E8 v;
    s32 i;

    memset_h79E8(&v, 0, 16);
    D_801C80B4_h79E8 = 0;
    D_801C82BC_h79E8 = e->h4;
    for (i = 0; i < 8; i++) {
        s32 t;
        s32 k;
        if (i == 0) {
            k = 0x65736162;
        } else {
            k = ((i + '0') << 24) + 0x736162;
        }
        t = func_80041F0C_h79E8(0xE, k);
         if (t != 0) {
            Mo_h79E8 *m = func_80041F6C_h79E8(t);
            D_801C829C_h79E8 = m;
            m->h26 = 0x50;
            func_801C5EAC_h79E8(m, D_801C80FC_h79E8, 2, v.x >> 4, 0);
            func_801C78DC_h79E8(0, D_801C829C_h79E8, &r, &v, D_801C806C_h79E8[i], D_801C82BC_h79E8, D_801C808C_h79E8[i], i);
            v.x -= 0x2000;
        }
    }
    D_801C80B8_h79E8 = 0x100;
}

typedef struct { s16 x, y, z, w; } S4_h7B6C;
typedef struct { s32 x, y, z, w; } V4_h7B6C;
typedef struct { s32 w0; u32 w4, w8; s32 wC; s16 h10, h12; s32 w14, w18; s16 h1C; } Nd_h7B6C;
typedef struct { s32 w0, w4, w8; u16 hC; u8 p[0xC]; u8 b1A; } Ac_h7B6C;
extern void func_801C7B6C_h7B6C(void) asm("func_801C7B6C");
extern const S4_h7B6C D_801C802C_h7B6C asm("D_801C802C");
extern s32 D_801C80AC_h7B6C asm("D_801C80AC");
extern Nd_h7B6C *func_8004208C_h7B6C(Nd_h7B6C *, s32, s32) asm("func_8004208C");
extern void *func_80041F6C_h7B6C(Nd_h7B6C *) asm("func_80041F6C");
extern Nd_h7B6C *D_801C80FC_h7B6C asm("D_801C80FC");
extern void *memset_h7B6C(void *, s32, s32) asm("memset");
extern void memcpy_h7B6C(void *, void *, s32) asm("memcpy");
extern Nd_h7B6C *func_80041F0C_h7B6C(s32, s32) asm("func_80041F0C");
extern void func_8008EC94_h7B6C(void *) asm("func_8008EC94");
extern Nd_h7B6C *func_8003D8F4_h7B6C(s32, s32, s32) asm("func_8003D8F4");
extern void func_8008EBEC_h7B6C(void *) asm("func_8008EBEC");
extern void func_80041EB4_h7B6C(Nd_h7B6C *, s32) asm("func_80041EB4");
extern void func_800413F8_h7B6C(Nd_h7B6C *) asm("func_800413F8");
extern Ac_h7B6C *func_8003099C_h7B6C() asm("func_8003099C");
extern Ac_h7B6C *D_801C80F8_h7B6C asm("D_801C80F8");
extern s32 D_801C80CC_h7B6C asm("D_801C80CC");
extern s32 D_801C80B8_h7B6C asm("D_801C80B8");
extern u8 D_801C803C_h7B6C[] asm("D_801C803C");
extern void func_80029C68_h7B6C(void *) asm("func_80029C68");
extern void func_8002E5B8_h7B6C() asm("func_8002E5B8");
extern void func_8009B0D8_h7B6C(s32, s32, s32) asm("func_8009B0D8");
extern void func_8002B41C_h7B6C(void) asm("func_8002B41C");
void func_801C7B6C_h7B6C(void) {
    S4_h7B6C v = D_801C802C_h7B6C;
    V4_h7B6C z;
    Nd_h7B6C *p, *q;
    Ac_h7B6C *k;
    s32 i, j, u;
    u32 sz, t;

    D_801C80AC_h7B6C = 0;
    p = 0;
    while ((p = func_8004208C_h7B6C(p, 0x13, 0)) != 0) {
        D_801C80FC_h7B6C = func_80041F6C_h7B6C(p);
        D_801C80FC_h7B6C->h12 = 1;
        D_801C80FC_h7B6C->h1C = 0x64;
    }
    memset_h7B6C(&z, 0, 0x10);
    p = func_80041F0C_h7B6C(2, 0x65736162);
    {
        u32 n = ((p->w8 >> 14) & 0x1FFFF) * 4;
        func_8008EC94_h7B6C(func_80041F6C_h7B6C(p));
        sz = n + 0xC;
    }
    for (i = 0; i < 7; i++) {
        q = func_8003D8F4_h7B6C(sz, 1, 6);
        memcpy_h7B6C(q, p, sz);
        t = q->w8 & 0x7FFFFFFF;
        q->w4 = ((i + 0x31) << 24) + 0x736162;
        q->w0 = 0;
        t &= ~0x80;
        q->w8 = t;
        func_8008EBEC_h7B6C(&q->wC);
        func_80041EB4_h7B6C(q, 0);
        func_800413F8_h7B6C(q);
    }
    func_8008EBEC_h7B6C(func_80041F6C_h7B6C(p));
    for (j = 0; j < 5; j++) {
        p = func_80041F0C_h7B6C(2, ((j + 0x30) << 24) + 0x303062);
        {
            u32 n = ((p->w8 >> 14) & 0x1FFFF) * 4;
            func_8008EC94_h7B6C(func_80041F6C_h7B6C(p));
            sz = n + 0xC;
        }
        u = ((j + 0x30) << 24) + 0x3062;
        for (i = 0; i < 7; i++) {
            q = func_8003D8F4_h7B6C(sz, 1, 6);
            memcpy_h7B6C(q, p, sz);
q->w0 = 0;
q->w4 = ((i + 0x31) << 16) + u;
q->w8 = q->w8 & 0x7FFFFFFF;
q->w8 = q->w8 & ~0x80;
            func_8008EBEC_h7B6C(&q->wC);
            func_80041EB4_h7B6C(q, 0);
            func_800413F8_h7B6C(q);
        }
        func_8008EBEC_h7B6C(func_80041F6C_h7B6C(p));
    }
    D_801C80F8_h7B6C = func_8003099C_h7B6C(0);
    D_801C80CC_h7B6C = D_801C80F8_h7B6C->w0;
    func_80029C68_h7B6C(D_801C803C_h7B6C);
    func_8002E5B8_h7B6C();
    D_801C80B8_h7B6C = 0;
    D_801C80F8_h7B6C = k = func_8003099C_h7B6C(0);
    k->hC = 0x80;
    func_8009B0D8_h7B6C(k->w0, 0x80, k->b1A);
    func_8002B41C_h7B6C();
}

typedef struct { s16 x, y, w, h; } Rc_h7E8C;
typedef struct { u8 p[0x12]; s16 h12; } Q_h7E8C;
extern s16 D_1F800010_h7E8C asm("D_1F800010");
extern Rc_h7E8C D_801C8034_h7E8C asm("D_801C8034");
extern s32 D_801C80AC_h7E8C asm("D_801C80AC");
extern s32 D_801C80B8_h7E8C asm("D_801C80B8");
extern s32 D_801C80B4_h7E8C asm("D_801C80B4");
extern s32 D_801C82BC_h7E8C asm("D_801C82BC");
extern Q_h7E8C *D_801C80FC_h7E8C asm("D_801C80FC");
extern void *D_8007ED6C_h7E8C asm("D_8007ED6C");
extern s32 D_8007EE0C_h7E8C asm("D_8007EE0C");
extern void SetRotMatrix_h7E8C(void *) asm("SetRotMatrix");
extern void SetTransMatrix_h7E8C(void *) asm("SetTransMatrix");
extern void func_800A3FA4_h7E8C(Q_h7E8C *, s32, Rc_h7E8C *) asm("func_800A3FA4");
void func_801C7E8C(void) {
    Rc_h7E8C r = D_801C8034_h7E8C;

    D_801C80AC_h7E8C += D_1F800010_h7E8C;
    if (D_801C80B8_h7E8C == 0x100) {
        D_801C80B4_h7E8C += D_1F800010_h7E8C;
        D_801C80FC_h7E8C->h12 = 1;
        SetRotMatrix_h7E8C(D_8007ED6C_h7E8C);
        SetTransMatrix_h7E8C(D_8007ED6C_h7E8C);
        func_800A3FA4_h7E8C(D_801C80FC_h7E8C, D_8007EE0C_h7E8C, &r);
        if (D_801C80B4_h7E8C > D_801C82BC_h7E8C) {
            D_801C80B8_h7E8C = 0;
        }
    } else {
        D_801C80FC_h7E8C->h12 = 0;
    }
}

s32 func_80029C94_b227(s32 *) asm("func_80029C94");
extern s32 D_801C803C_b227 asm("D_801C803C");

void func_801C7F9C(void) {
    func_80029C94_b227(&D_801C803C_b227);
}
