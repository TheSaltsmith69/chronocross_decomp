#include "common.h"

/* near-twin of func_801C5E04 (1 immediates changed) */
s32 func_8002CEB4_b1_b700(s32, s32) asm("func_8002CEB4");
void func_801C7B6C_b1_1C7920_b700(void) asm("func_801C7920");
void func_801C7E8C_b1_1C797C_b700(void) asm("func_801C797C");
void func_801C7F9C_b1_1C8548_b700(void) asm("func_801C8548");
void func_801C79E8_b1_1C7188_b700(s32) asm("func_801C7188");
/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0x180:
        func_801C79E8_b1_1C7188_b700(arg1);
        break;
    case 0:
        func_801C7B6C_b1_1C7920_b700();
        break;
    case 1:
        func_801C7E8C_b1_1C797C_b700();
        break;
    case 2:
        func_801C7F9C_b1_1C8548_b700();
        ret = func_8002CEB4_b1_b700(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b1_b700(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8558);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8578);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C857C);

typedef struct { u16 type; u16 arg; s32 data; } Cmd_h5EAC;
typedef struct {
    s32 *list;
    u8 *work;
    u8 pad[0x1E];
    u16 h;
} Obj_h5EAC;
extern u16 D_801C8600_h5EAC asm("D_801C8600");
extern s32 D_801C8604_h5EAC asm("D_801C8604");
extern s32 D_801C8608_h5EAC asm("D_801C8608");
extern s32 D_801C860C_h5EAC asm("D_801C860C");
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
    D_801C8604_h5EAC = arg3;
    D_801C860C_h5EAC = arg2;
    D_801C8600_h5EAC = obj->h;
    D_801C8608_h5EAC = arg4;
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
extern s32 D_801C860C_h5FEC asm("D_801C860C");
void func_801C5FEC(s32 a0, s32 a1, SV_h5FEC_h5FEC *a2, u8 *a3, u8 *a4, u8 *a5) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z, uv;
    u8 u, v;
    u16 v2;
    s32 mode = D_801C860C_h5FEC;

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
extern s32 D_801C8604_h62A4 asm("D_801C8604");
extern s32 D_801C8608_h62A4 asm("D_801C8608");
void func_801C5FEC_h62A4(s32, s32, SVec_h62A4 *, Cell_h62A4 *, u8 *, Tri_h62A4 *) asm("func_801C5FEC");
/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void func_801C62A4(SVec_h62A4 *verts, u16 count, Tri_h62A4 *tri, Cell_h62A4 *grid) {
    SVec_h62A4 v[3];
    u8 unused[0x30];
    s32 ox = D_801C8604_h62A4;
    s32 oz = D_801C8608_h62A4;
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

extern s32 D_801C8604_h6558 asm("D_801C8604");
extern s32 D_801C8608_h6558 asm("D_801C8608");
typedef struct { s16 vx, vy, vz, pad; } SVec_h6558;
typedef struct {
    u8 pad0[6];
    u16 a;
    u8 pad8[2];
    u16 b;
    u8 padC[4];
    u16 idx[4];
} Quad_h6558;
extern s32 D_801C8604_h6558 asm("D_801C8604");
extern s32 D_801C8608_h6558 asm("D_801C8608");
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

    ox = D_801C8604_h6558;
    oz = D_801C8608_h6558;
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
extern s32 D_801C8604_b711 asm("D_801C8604");
extern s32 D_801C8608_b711 asm("D_801C8608");
void func_801C5FDC_b6_1C5FEC_b711(s32, s32, SVec_b6 *, u8 *, s32 *, s32 *) asm("func_801C5FEC");
/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let func_801C5FEC fit each vertex to that cell. */
void func_801C6894(SVec_b6 *verts, s32 count, u8 *tri, u8 *grid) {
    s32 ox = D_801C8604_b711;
    s32 oz = D_801C8608_b711;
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
            func_801C5FDC_b6_1C5FEC_b711(cx, cz, &v[0], cell, (s32 *)(tri + 0xC), (s32 *)tri);
            func_801C5FDC_b6_1C5FEC_b711(cx, cz, &v[1], cell, (s32 *)(tri + 0x10), (s32 *)(tri + 4));
            func_801C5FDC_b6_1C5FEC_b711(cx, cz, &v[2], cell, (s32 *)(tri + 0x14), (s32 *)(tri + 8));
            count--;
            *(u16 *)(tri + 0xE) = *(u16 *)(cell + 2);
            *(u16 *)(tri + 0x12) = *(u16 *)(cell + 6);
            tri += 0x1C;
        } while (count != 0);
    }
}

/* near-twin of func_801C6DB0 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_h3;
extern s32 D_801C7DF0_h3_1C8604_b714 asm("D_801C8604");
extern s32 D_801C7DF4_h3_1C8608_b714 asm("D_801C8608");
void func_801C624C_h3_1C5FEC_b714(s32, s32, Vec_h3 *, u8 *, u8 *, u8 *) asm("func_801C5FEC");
/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void func_801C6B50(Vec_h3 *verts, u16 count, u8 *quad, u8 *grid) {
    Vec_h3 v0, v1, v2, v3;
    u8 unused[48];
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    u8 *cell;

    ox = D_801C7DF0_h3_1C8604_b714;
    oz = D_801C7DF4_h3_1C8608_b714;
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
        func_801C624C_h3_1C5FEC_b714(cx, cz, &v0, cell, quad + 0x10, quad);
        func_801C624C_h3_1C5FEC_b714(cx, cz, &v1, cell, quad + 0x14, quad + 4);
        func_801C624C_h3_1C5FEC_b714(cx, cz, &v2, cell, quad + 0x18, quad + 8);
        func_801C624C_h3_1C5FEC_b714(cx, cz, &v3, cell, quad + 0x1A, quad + 0xC);
        n--;
        *(u16 *)(quad + 0x12) = *(u16 *)(cell + 2);
        *(u16 *)(quad + 0x16) = *(u16 *)(cell + 6);
        quad += 0x24;
    }
}

/* near-twin of func_801C6E98 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vert_cent;
typedef struct { u8 pad0[4]; Vert_cent *verts; u8 pad8[0xC]; u16 count; } Mesh_cent;
void *memset_c_b0_b702(void *, s32, s32) asm("memset");
/* Centre of a mesh's vertices: the average of their x, y and z. */
void func_801C6E98(Mesh_cent *mesh, s32 *out) {
    s32 sum[4];
    Vert_cent *v;
    s32 i;

    memset_c_b0_b702(sum, 0, sizeof(sum));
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
extern Mat_g4 D_801C79D0_g4_1C8558_b726 asm("D_801C8558");
extern Mat_g4 *D_8007ED6C_g4_b726 asm("D_8007ED6C");
void func_80026404_g4_b726(Mat_g4 *, Vec3_g4 *) asm("func_80026404");
void RotMatrix_g4_b726(void *, Mat_g4 *) asm("RotMatrix");
void CompMatrix_g4_b726(Mat_g4 *, Mat_g4 *, Mat_g4 *) asm("CompMatrix");
void SetRotMatrix_g4_b726(Mat_g4 *) asm("SetRotMatrix");
void SetTransMatrix_g4_b726(Mat_g4 *) asm("SetTransMatrix");
/* Builds the model matrix: move to the origin, rotate by `rot`, move back out by pos + ofs, then
   apply the camera matrix and load the result into the GTE. */
void func_801C6FA4(Vec3_g4 *pos, void *rot, Vec3_g4 *ofs) {
    Vec3_g4 v;
    Mat_g4 m0 = D_801C79D0_g4_1C8558_b726;
    Mat_g4 m1 = D_801C79D0_g4_1C8558_b726;
    Mat_g4 m2 = D_801C79D0_g4_1C8558_b726;
    Mat_g4 out;

    v.x = -pos->x;
    v.y = -pos->y;
    v.z = -pos->z;
    func_80026404_g4_b726(&m0, &v);
    RotMatrix_g4_b726(rot, &m1);
    v.x = pos->x + ofs->x;
    v.y = pos->y + ofs->y;
    v.z = pos->z + ofs->z;
    func_80026404_g4_b726(&m2, &v);
    CompMatrix_g4_b726(&m1, &m0, &out);
    CompMatrix_g4_b726(&m2, &out, &out);
    CompMatrix_g4_b726(D_8007ED6C_g4_b726, &out, &out);
    SetRotMatrix_g4_b726(&out);
    SetTransMatrix_g4_b726(&out);
}

typedef struct { s16 x, y, z, w; } Hv_h7188;
typedef struct { s32 x, y, z, w; } Vc_h7188;
typedef struct { u8 p[0x14]; s32 w14, w18, w1C; } Mx_h7188;
extern void func_801C7188_h7188(void) asm("func_801C7188");
extern s32 D_801C85F4_h7188 asm("D_801C85F4");
extern Vc_h7188 D_801C86C0_h7188 asm("D_801C86C0");
extern Vc_h7188 D_801C86D0_h7188 asm("D_801C86D0");
extern Vc_h7188 D_801C86B0_h7188 asm("D_801C86B0");
extern Vc_h7188 D_801C86E0_h7188 asm("D_801C86E0");
extern s32 D_801C8790_h7188 asm("D_801C8790");
extern s32 *func_800309D0_h7188(s32) asm("func_800309D0");
extern s32 *D_801C8628_h7188 asm("D_801C8628");
extern void func_80097854_h7188(s32, s32, s32 *, Mx_h7188 **) asm("func_80097854");
extern Hv_h7188 D_801C8630_h7188 asm("D_801C8630");
extern s32 func_80025044_h7188(s32) asm("func_80025044");
extern Hv_h7188 D_801C86F0_h7188[] asm("D_801C86F0");
extern Hv_h7188 D_801C8710_h7188[] asm("D_801C8710");
extern Vc_h7188 D_801C8730_h7188[] asm("D_801C8730");
extern Vc_h7188 D_801C8660_h7188[] asm("D_801C8660");
extern Hv_h7188 D_801C8770_h7188[] asm("D_801C8770");
extern s32 rand_h7188(void) asm("rand");
extern s32 func_80041F0C_h7188(s32, s32) asm("func_80041F0C");
extern void func_8003B594_h7188(s32) asm("func_8003B594");
extern s32 D_801C85EC_h7188 asm("D_801C85EC");
void func_801C7188_h7188(void) {
    s32 a;
    Mx_h7188 *m;
    s32 *q;
    s32 i, t, r;

    t = D_801C85F4_h7188;
    D_801C85F4_h7188 = t + 1;
    switch (t) {
    case 1:
        D_801C86C0_h7188.x = D_801C86C0_h7188.z = 0;
        D_801C86C0_h7188.y = 0xFFF38000;
        D_801C8790_h7188 = 0x7000;
        break;
    case 2:
        D_801C86C0_h7188.x = D_801C86C0_h7188.z = 0;
        D_801C86C0_h7188.y = 0xA000;
        break;
    case 3:
        q = func_800309D0_h7188(0);
        D_801C8628_h7188 = q;
        if (q != 0) {
            func_80097854_h7188(*q, 0, &a, &m);
            D_801C86B0_h7188.x = m->w14 - 0x200;
            D_801C86B0_h7188.y = m->w18 - 0x400;
            D_801C86B0_h7188.z = m->w1C + 0x200;
            D_801C86D0_h7188.x = D_801C86C0_h7188.x = -((D_801C8630_h7188.x - m->w14 - 0x200) << 12) / 40;
            D_801C86D0_h7188.z = D_801C86C0_h7188.z = -((D_801C8630_h7188.z - m->w1C + 0x200) << 12) / 40;
            D_801C86D0_h7188.y = 0x39;
            D_801C86D0_h7188.x >>= 3;
            D_801C86E0_h7188.x = 0;
            D_801C86E0_h7188.y = 0;
            D_801C86E0_h7188.z = 0;
            D_801C86C0_h7188.y = 0xB00;
            D_801C86D0_h7188.z >>= 3;
            D_801C8630_h7188.y += (func_80025044_h7188(D_801C86C0_h7188.y) * 1500) >> 12;
        }
        break;
    case 4:
        r = func_80025044_h7188(D_801C86C0_h7188.y);
        D_801C86C0_h7188.y = 0x190000;
        D_801C86D0_h7188.y = 0x258;
        D_801C8630_h7188.y += -(r * 1500) >> 12;
        break;
    case 5:
        for (i = 0; i < 4; i++) {
            D_801C86F0_h7188[i] = D_801C8630_h7188;
            D_801C8710_h7188[i].x = 0;
            D_801C8710_h7188[i].y = 0;
            D_801C8710_h7188[i].z = 0;
            D_801C8730_h7188[i].y = 0;
            D_801C8730_h7188[i].x = (D_801C8660_h7188[i].x + 0x200) << 7;
            D_801C8730_h7188[i].z = (D_801C8660_h7188[i].z - 0x200) << 7;
            D_801C8770_h7188[i].x = rand_h7188() % 20 - 10;
            D_801C8770_h7188[i].y = rand_h7188() % 30 - 15;
            D_801C8770_h7188[i].z = rand_h7188() % 30 - 15;
        }
        func_8003B594_h7188(func_80041F0C_h7188(0xA, 0x6D656B68));
        func_8003B594_h7188(func_80041F0C_h7188(0xA, 0x6B617262));
        func_8003B594_h7188(func_80041F0C_h7188(0xA, 0x7467696C));
        break;
    }
    D_801C85EC_h7188 = 0;
}

const s32 jtbl_801C8588_pad = 0;

typedef struct { s16 x, y, z, w; } S4_hq9;
typedef struct { s32 x, y, z, w; } V4_hq9;
typedef struct { u8 p[0x2A]; s16 h2A; u8 p1[0x58]; V4_hq9 t84; u8 p2[0x10]; S4_hq9 sA4; s16 hAC, hAE, hB0; } Mo_hq9;
typedef struct { u8 p[0x12]; u16 h12; u8 p1[8]; u16 h1C; } Nd_hq9;
extern void func_801C75B0_h75B0(void) asm("func_801C75B0");
extern Mo_hq9 **func_8003099C_hq9(s32) asm("func_8003099C");
extern Mo_hq9 **D_801C8628_hq9 asm("D_801C8628");
extern s32 func_80025044_hq9(s32) asm("func_80025044");
extern s32 func_80025114_hq9(s32) asm("func_80025114");
extern S4_hq9 D_801C8630_hq9 asm("D_801C8630");
extern S4_hq9 D_801C8638_hq9 asm("D_801C8638");
extern s32 func_8004208C_hq9(s32, s32, s32) asm("func_8004208C");
extern Nd_hq9 *func_80041F6C_hq9(s32) asm("func_80041F6C");
extern Nd_hq9 *D_801C862C_hq9 asm("D_801C862C");
extern Nd_hq9 *D_801C8650_hq9[] asm("D_801C8650");
extern void func_801C5EAC_hq9(Nd_hq9 *, Nd_hq9 *, s32, s32, s32) asm("func_801C5EAC");
extern V4_hq9 D_801C8660_hq9[] asm("D_801C8660");
extern void func_801C6E98_hq9(Nd_hq9 *, V4_hq9 *) asm("func_801C6E98");
extern Nd_hq9 *D_801C8794_hq9 asm("D_801C8794");
extern Nd_hq9 *D_801C8640_hq9 asm("D_801C8640");
extern s32 func_80041F0C_hq9(s32, s32) asm("func_80041F0C");
extern void func_8003B490_hq9(s32, S4_hq9 *) asm("func_8003B490");
extern V4_hq9 D_801C86A0_hq9 asm("D_801C86A0");
extern S4_hq9 D_801C85F8_hq9 asm("D_801C85F8");
void func_801C75B0_h75B0(void)
{
  s32 p = 0;
  Mo_hq9 *m;
  Mo_hq9 **q;
  s32 o;
  s32 i;
  q = func_8003099C_hq9(0);
  D_801C8628_hq9 = q;
  if (q)
  {
    s32 a;
    s32 x;
    s32 z;
    s32 k;
    s32 t;
    s32 u;
    m = *q;
    a = m->sA4.y;
    k = func_80025044_hq9(a);
    t = k;
    u = func_80025114_hq9(a);
    k = -0x320;
    x = ((u + t) * k) >> 12;
    z = ((func_80025114_hq9(a) - func_80025044_hq9(a)) * k) >> 12;
    D_801C8630_hq9.x = x + (m->t84.x >> 12);
    D_801C8630_hq9.y = m->t84.y >> 12;
    D_801C8630_hq9.z = z + (m->t84.z >> 12);
    D_801C8630_hq9.x = (D_801C8630_hq9.x >> 10) << 10;
    D_801C8630_hq9.z = (D_801C8630_hq9.z >> 10) << 10;
    D_801C8630_hq9.x = 0;
    D_801C8630_hq9.y = 0;
    D_801C8630_hq9.x = 0x400;
    D_801C8638_hq9 = D_801C8630_hq9;
  }
  while ((p = func_8004208C_hq9(p, 0x13, 0)) != 0)
  {
    D_801C862C_hq9 = func_80041F6C_hq9(p);
    D_801C862C_hq9->h12 = 1;
    D_801C862C_hq9->h1C = 0x64;
  }

  for (i = 0; i < 4; i++)
  {
    while ((p = func_8004208C_hq9(p, 0xE, ((i + 0x31) << 8) + 0x757A0038)) != 0)
    {
      D_801C8650_hq9[i] = func_80041F6C_hq9(p);
      func_801C5EAC_hq9(D_801C8650_hq9[i], D_801C862C_hq9, 2, D_801C8630_hq9.x, D_801C8630_hq9.z);
      func_801C6E98_hq9(D_801C8650_hq9[i], &D_801C8660_hq9[i]);
    }

  }

  while ((p = func_8004208C_hq9(p, 0xE, 0x757A3538)) != 0)
  {
    D_801C8794_hq9 = func_80041F6C_hq9(p);
    func_801C5EAC_hq9(D_801C8794_hq9, D_801C862C_hq9, 2, D_801C8630_hq9.x, D_801C8630_hq9.z);
  }

  while ((p = func_8004208C_hq9(p, 0xE, 0x33686168)) != 0)
  {
    D_801C8640_hq9 = func_80041F6C_hq9(p);
    func_801C5EAC_hq9(D_801C8640_hq9, D_801C862C_hq9, 1, D_801C8630_hq9.x, D_801C8630_hq9.z);
  }

  p = func_80041F0C_hq9(0xA, 0x30303531);
  if (p)
  {
    func_8003B490_hq9(p, &D_801C8630_hq9);
  }
  p = func_80041F0C_hq9(0xA, 0x30303631);
  if (p)
  {
    func_8003B490_hq9(p, &D_801C8630_hq9);
  }
  D_801C86A0_hq9.x = -0x200;
  D_801C86A0_hq9.y = 0x400;
  D_801C86A0_hq9.z = 0x200;
  D_801C85F8_hq9.x = D_801C8630_hq9.x - 0x400;
  D_801C85F8_hq9.z = D_801C8630_hq9.x;
  D_801C85F8_hq9.y = D_801C8630_hq9.z + 0x400;
  D_801C85F8_hq9.w = D_801C8630_hq9.z;
}

s32 func_80029C68_b81(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b81() asm("func_8002E5B8");
s32 func_801C75B0_b81() asm("func_801C75B0");
extern s32 D_801C85BC_b81 asm("D_801C85BC");
extern s32 D_801C85EC_b81 asm("D_801C85EC");
extern s32 D_801C85F4_b81 asm("D_801C85F4");
extern s32 D_801C8630_b81 asm("D_801C8630");
extern s32 D_801C8790_b81 asm("D_801C8790");

void func_801C7920(void) {
    D_801C85EC_b81 = 0;
    D_801C85F4_b81 = 0;
    D_801C8790_b81 = 0;
    *(s16 *)(u8 *)(&D_801C8630_b81) = 0;
    *(s16 *)((u8 *)(&D_801C8630_b81) + 2) = 0;
    *(s16 *)((u8 *)(&D_801C8630_b81) + 4) = 0;
    func_801C75B0_b81();
    func_80029C68_b81(&D_801C85BC_b81);
    func_8002E5B8_b81();
}

typedef struct { s16 x, y, z, w; } Sv_h797C;
typedef struct { s32 x, y, z, w; } Vc_h797C;
typedef struct { u8 r, g, b, c; } Cv_h797C;
typedef struct { u8 p[0x14]; Cv_h797C c14; u8 p1[4]; Cv_h797C c1C; u8 p2[6]; s16 h26; } Mo_h797C;
#define ROT0_h797C { a.x = 0; a.y = 0; a.z = 0; }
#define POS_h797C(v) { p.x = (v).x; p.y = (v).y; p.z = (v).z; }
extern s32 D_801C85EC_h797C asm("D_801C85EC");
extern s32 D_801C85F4_h797C asm("D_801C85F4");
extern s16 D_1F800010_h797C asm("D_1F800010");
extern Mo_h797C *D_801C862C_h797C asm("D_801C862C");
extern Mo_h797C *D_801C8650_h797C[] asm("D_801C8650");
extern Mo_h797C *D_801C8794_h797C asm("D_801C8794");
extern s32 D_801C8790_h797C asm("D_801C8790");
extern Sv_h797C D_801C8630_h797C asm("D_801C8630");
extern Sv_h797C D_801C8638_h797C asm("D_801C8638");
extern Vc_h797C D_801C86A0_h797C asm("D_801C86A0");
extern Vc_h797C D_801C86C0_h797C asm("D_801C86C0");
extern Vc_h797C D_801C86D0_h797C asm("D_801C86D0");
extern Vc_h797C D_801C86B0_h797C asm("D_801C86B0");
extern Vc_h797C D_801C86E0_h797C asm("D_801C86E0");
extern Sv_h797C D_801C86F0_h797C[] asm("D_801C86F0");
extern Vc_h797C D_801C8730_h797C[] asm("D_801C8730");
extern Sv_h797C D_801C8770_h797C[] asm("D_801C8770");
extern Vc_h797C D_801C8660_h797C[] asm("D_801C8660");
extern Sv_h797C D_801C85F8_h797C asm("D_801C85F8");
extern s32 D_8007EE0C_h797C asm("D_8007EE0C");
extern s32 D_8007ED6C_h797C asm("D_8007ED6C");
extern s32 rand_h797C(void) asm("rand");
extern void func_801C6FA4_h797C(Vc_h797C *, Sv_h797C *, Vc_h797C *) asm("func_801C6FA4");
extern void func_80090E44_h797C(Mo_h797C *, s32) asm("func_80090E44");
extern void func_801C7188_h797C(s32) asm("func_801C7188");
extern s32 func_80025044_h797C(s32) asm("func_80025044");
extern s32 func_80041F0C_h797C(s32, s32) asm("func_80041F0C");
extern void func_8003B490_h797C(s32, Sv_h797C *) asm("func_8003B490");
extern s32 func_80041F6C_h797C(s32) asm("func_80041F6C");
extern void func_8003B2B0_h797C(s32) asm("func_8003B2B0");
extern void func_8008EF24_h797C(Mo_h797C *, s32) asm("func_8008EF24");
extern void func_8001C4A0_h797C(s32, Mo_h797C *, Mo_h797C *, s16, s32, s32, s32, Sv_h797C *, s32, s32) asm("func_8001C4A0");
extern void SetRotMatrix_h797C(s32) asm("SetRotMatrix");
extern void SetTransMatrix_h797C(s32) asm("SetTransMatrix");
extern void func_800A3FA4_h797C(Mo_h797C *, s32, Sv_h797C *) asm("func_800A3FA4");
void func_801C797C(void) {
    Sv_h797C a;
    Vc_h797C p;
    Sv_h797C v;
    s32 i;
    s32 q;

    D_801C85EC_h797C += D_1F800010_h797C;
    for (i = 0; i < 4; i++) {
        D_801C8650_h797C[i]->c1C = D_801C862C_h797C->c14;
    }
    D_801C8794_h797C->c1C = D_801C862C_h797C->c14;
    switch (D_801C85F4_h797C) {
    case 0:
        for (i = 0; i < 4; i++) {
            ROT0_h797C
            POS_h797C(D_801C8630_h797C)
            func_801C6FA4_h797C(&p, &a, &p);
            D_801C8650_h797C[i]->h26 = 0x64;
            func_80090E44_h797C(D_801C8650_h797C[i], D_8007EE0C_h797C);
        }
        ROT0_h797C
        POS_h797C(D_801C8630_h797C)
        func_801C6FA4_h797C(&p, &a, &p);
        D_801C8794_h797C->h26 = 0x64;
        break;
    case 1:
        a.x = rand_h797C() % 40;
        a.y = rand_h797C() % 40;
        a.z = rand_h797C() % 40;
        POS_h797C(D_801C8630_h797C)
        func_801C6FA4_h797C(&D_801C86A0_h797C, &a, &p);
        for (i = 0; i < 4; i++) {
            D_801C8650_h797C[i]->h26 = 0x64;
            func_80090E44_h797C(D_801C8650_h797C[i], D_8007EE0C_h797C);
        }
        ROT0_h797C
        POS_h797C(D_801C8630_h797C)
        func_801C6FA4_h797C(&p, &a, &p);
        D_801C8794_h797C->h26 = 0x64;
        break;
    case 2:
        if (D_801C86C0_h797C.y < 0) {
            D_801C86C0_h797C.y += D_801C8790_h797C * D_1F800010_h797C;
        }
        D_801C8630_h797C.y += D_801C86C0_h797C.y * D_1F800010_h797C >> 12;
        ROT0_h797C
        POS_h797C(D_801C8630_h797C)
        func_801C6FA4_h797C(&D_801C86A0_h797C, &a, &p);
        for (i = 0; i < 4; i++) {
            D_801C8650_h797C[i]->h26 = 0x64;
            func_80090E44_h797C(D_801C8650_h797C[i], D_8007EE0C_h797C);
        }
        ROT0_h797C
        POS_h797C(D_801C8638_h797C)
        func_801C6FA4_h797C(&p, &a, &p);
        D_801C8794_h797C->h26 = 0x8C;
        func_8001C4A0_h797C(0x20, D_801C8794_h797C, 0, 0, D_8007EE0C_h797C, 0, 0, 0, 0, 0x808080);
        break;
    case 3:
        if (D_801C85EC_h797C >= 0x29) {
            D_801C85EC_h797C = 0;
            D_801C86C0_h797C.y = -D_801C86C0_h797C.y;
        }
        D_801C8630_h797C.y += D_801C86C0_h797C.y * D_1F800010_h797C >> 12;
        ROT0_h797C
        POS_h797C(D_801C8630_h797C)
        func_801C6FA4_h797C(&D_801C86A0_h797C, &a, &p);
        for (i = 0; i < 4; i++) {
            D_801C8650_h797C[i]->h26 = 0;
            func_80090E44_h797C(D_801C8650_h797C[i], D_8007EE0C_h797C);
        }
        ROT0_h797C
        POS_h797C(D_801C8638_h797C)
        func_801C6FA4_h797C(&p, &a, &p);
        D_801C8794_h797C->h26 = 0x8C;
        func_8001C4A0_h797C(0x20, D_801C8794_h797C, 0, 0, D_8007EE0C_h797C, 0, 0, 0, 0, 0x808080);
        break;
    case 4:
        D_801C8630_h797C.x += D_801C86C0_h797C.x * D_1F800010_h797C >> 12;
        D_801C8630_h797C.z += D_801C86C0_h797C.z * D_1F800010_h797C >> 12;
        D_801C86C0_h797C.y += D_801C86D0_h797C.y * D_1F800010_h797C;
        a.x = D_801C86E0_h797C.x * D_801C85EC_h797C;
        a.y = D_801C86E0_h797C.y * D_801C85EC_h797C;
        a.z = D_801C86E0_h797C.z * D_801C85EC_h797C;
        p.x = D_801C8630_h797C.x;
        p.y = D_801C8630_h797C.y + (-(func_80025044_h797C(D_801C86C0_h797C.y) * 1500) >> 12);
        p.z = D_801C8630_h797C.z;
        func_801C6FA4_h797C(&D_801C86A0_h797C, &a, &p);
        for (i = 0; i < 4; i++) {
            D_801C8650_h797C[i]->h26 = 0;
            func_80090E44_h797C(D_801C8650_h797C[i], D_8007EE0C_h797C);
        }
        ROT0_h797C
        POS_h797C(D_801C8638_h797C)
        func_801C6FA4_h797C(&p, &a, &p);
        D_801C8794_h797C->h26 = 0x8C;
        func_8001C4A0_h797C(0x20, D_801C8794_h797C, 0, 0, D_8007EE0C_h797C, 0, 0, 0, 0, 0x808080);
        break;
    case 5:
        D_801C8630_h797C.y += D_801C86C0_h797C.y * D_1F800010_h797C >> 12;
        if (D_801C8630_h797C.y > D_801C86B0_h797C.y) {
            func_801C7188_h797C(0);
        }
        D_801C86C0_h797C.y += D_801C86D0_h797C.y * D_1F800010_h797C;
        a.x = D_801C86E0_h797C.x * D_801C85EC_h797C;
        a.y = D_801C86E0_h797C.y * D_801C85EC_h797C;
        a.z = D_801C86E0_h797C.z * D_801C85EC_h797C;
        POS_h797C(D_801C8630_h797C)
        func_801C6FA4_h797C(&D_801C86A0_h797C, &a, &p);
        for (i = 0; i < 4; i++) {
            D_801C8650_h797C[i]->h26 = 0;
            func_80090E44_h797C(D_801C8650_h797C[i], D_8007EE0C_h797C);
        }
        ROT0_h797C
        POS_h797C(D_801C8638_h797C)
        func_801C6FA4_h797C(&p, &a, &p);
        D_801C8794_h797C->h26 = 0x8C;
        func_8001C4A0_h797C(0x20, D_801C8794_h797C, 0, 0, D_8007EE0C_h797C, 0, 0, 0, 0, 0x808080);
        break;
    case 6:
        for (i = 0; i < 4; i++) {
            D_801C86F0_h797C[i].x += D_801C8730_h797C[i].x * D_1F800010_h797C >> 12;
            D_801C86F0_h797C[i].y += D_801C8730_h797C[i].y * D_1F800010_h797C >> 12;
            D_801C86F0_h797C[i].z += D_801C8730_h797C[i].z * D_1F800010_h797C >> 12;
            if (D_801C86F0_h797C[i].y > 0) {
                q = func_80041F0C_h797C(0xA, 0x306D656B);
                if (q) {
                    D_801C86F0_h797C[i].y = 0;
                    func_8003B490_h797C(q, &D_801C86F0_h797C[i]);
                    func_8003B2B0_h797C(func_80041F6C_h797C(q));
                }
                func_8008EF24_h797C(D_801C8650_h797C[i], 1);
            }
            D_801C8730_h797C[i].y += D_1F800010_h797C * 0x3000;
            a.x = D_801C8770_h797C[i].x * D_801C85EC_h797C;
            a.y = D_801C8770_h797C[i].y * D_801C85EC_h797C;
            a.z = D_801C8770_h797C[i].z * D_801C85EC_h797C;
            POS_h797C(D_801C86F0_h797C[i])
            func_801C6FA4_h797C(&D_801C8660_h797C[i], &a, &p);
            D_801C8650_h797C[i]->h26 = 0;
            func_80090E44_h797C(D_801C8650_h797C[i], D_8007EE0C_h797C);
        }
        ROT0_h797C
        POS_h797C(D_801C8638_h797C)
        func_801C6FA4_h797C(&p, &a, &p);
        D_801C8794_h797C->h26 = 0x8C;
        func_8001C4A0_h797C(0x20, D_801C8794_h797C, 0, 0, D_8007EE0C_h797C, 0, 0, 0, 0, 0x808080);
        break;
    }
    v.x = D_801C8630_h797C.x - 0x200;
    v.z = D_801C8630_h797C.z + 0x200;
    v.y = D_801C8630_h797C.y + 0x400;
    {
        s32 q = func_80041F0C_h797C(0xA, 0x336D656B);

        if (q) {
            func_8003B490_h797C(q, &v);
        }
    }
    {
        s32 q = func_80041F0C_h797C(0xA, 0x616E6F6B);

        if (q) {
            func_8003B490_h797C(q, &v);
        }
    }
    {
        s32 q = func_80041F0C_h797C(0xA, 0x31306773);

        if (q) {
            func_8003B490_h797C(q, &v);
        }
    }
    {
        s32 q = func_80041F0C_h797C(0xA, 0x6F726F62);

        if (q) {
            func_8003B490_h797C(q, &v);
        }
    }
    SetRotMatrix_h797C(D_8007ED6C_h797C);
    SetTransMatrix_h797C(D_8007ED6C_h797C);
    func_800A3FA4_h797C(D_801C862C_h797C, D_8007EE0C_h797C, &D_801C85F8_h797C);
}

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C85BC);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C85EC);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C85F4);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C85F8);

const s32 D_801C8600 = 0;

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

extern u8 *D_801C862C_b82 asm("D_801C862C");

void func_801C8548(void) {
    *(s16 *)(D_801C862C_b82 + 0x12) = 0;
}

const s32 D_801C86B0[4] = {0};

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
