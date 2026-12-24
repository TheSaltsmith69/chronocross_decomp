#include "common.h"

s32 func_8002CEB4_ripple(s32, s32) asm("func_8002CEB4");
void func_801C7580_ripple(void) asm("func_801C7580");
void func_801C7268_ripple(s32) asm("func_801C7268");
void func_801C7818_ripple(s32) asm("func_801C7818");
void func_801C791C_ripple(s32) asm("func_801C791C");
void func_801C7984_ripple(void) asm("func_801C7984");
void func_801C82DC_ripple(void) asm("func_801C82DC");

/* Effect entry: modes 0/1 and 0x180-0x182 run hooks, 2 runs a hook then the default handler,
 * anything else goes to the default handler. The hook modes return `ret` unset (the original
 * returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C7580_ripple();
        break;
    case 0x182:
        func_801C7268_ripple(arg1);
        break;
    case 0x180:
        func_801C7818_ripple(arg1);
        break;
    case 0x181:
        func_801C791C_ripple(arg1);
        break;
    case 1:
        func_801C7984_ripple();
        break;
    case 2:
        func_801C82DC_ripple();
        ret = func_8002CEB4_ripple(2, arg1);
        break;
    default:
        ret = func_8002CEB4_ripple(mode, arg1);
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

typedef struct { u16 type; u16 arg; s32 data; } Cmd_h5EF8;
typedef struct {
    s32 *list;
    u8 *work;
    u8 pad[0x1E];
    u16 h;
} Obj_h5EF8;
extern u16 D_801C8A18_h5EF8 asm("D_801C8A18");
extern s32 D_801C8A1C_h5EF8 asm("D_801C8A1C");
extern s32 D_801C8A20_h5EF8 asm("D_801C8A20");
extern s32 D_801C8A24_h5EF8 asm("D_801C8A24");
void func_801C62F0_h5EF8(u8 *, s32, s32, s32) asm("func_801C62F0");
void func_801C65A4_h5EF8(u8 *, s32, s32, s32) asm("func_801C65A4");
void func_801C68E0_h5EF8(u8 *, s32, s32, s32) asm("func_801C68E0");
void func_801C6B9C_h5EF8(u8 *, s32, s32, s32) asm("func_801C6B9C");
/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C are
 * drawn by their handlers with the object's work area and ctx->+8. */
void func_801C5EF8(Obj_h5EF8 *obj, u8 *ctx, s32 arg2, s32 arg3, s32 arg4) {
    Cmd_h5EF8 *c;
    u8 *work;
    s32 n;
    u8 unused[8];

    c = (Cmd_h5EF8 *)obj->list;
    D_801C8A1C_h5EF8 = arg3;
    D_801C8A24_h5EF8 = arg2;
    D_801C8A18_h5EF8 = obj->h;
    D_801C8A20_h5EF8 = arg4;
    work = obj->work;
    n = *(s32 *)c;
    c = (Cmd_h5EF8 *)((s32 *)c + 1);
    for (; n != 0; c++, n--) {
        switch (c->type) {
        case 0x24:
            func_801C62F0_h5EF8(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x2C:
            func_801C65A4_h5EF8(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x34:
            func_801C68E0_h5EF8(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x3C:
            func_801C6B9C_h5EF8(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h5FEC_h6038;
extern s32 D_801C8A24_h6038 asm("D_801C8A24");
void func_801C6038(s32 a0, s32 a1, SV_h5FEC_h6038 *a2, u8 *a3, u8 *a4, u8 *a5) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z, uv;
    u8 u, v;
    u16 v2;
    s32 mode = D_801C8A24_h6038;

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

typedef struct { s16 vx, vy, vz, pad; } SVec_h62F0;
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
} Tri_h62F0;
typedef struct {
    u16 f0;
    u16 clut;
    u16 f4;
    u16 tpage;
    u8 pad[0x14];
} Cell_h62F0;
extern s32 D_801C8A1C_h62F0 asm("D_801C8A1C");
extern s32 D_801C8A20_h62F0 asm("D_801C8A20");
void func_801C6038_h62F0(s32, s32, SVec_h62F0 *, Cell_h62F0 *, u8 *, Tri_h62F0 *) asm("func_801C6038");
/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void func_801C62F0(SVec_h62F0 *verts, u16 count, Tri_h62F0 *tri, Cell_h62F0 *grid) {
    SVec_h62F0 v[3];
    u8 unused[0x30];
    s32 ox = D_801C8A1C_h62F0;
    s32 oz = D_801C8A20_h62F0;
    s32 cx, cz;
    Cell_h62F0 *cell;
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
        func_801C6038_h62F0(cx, cz, &v[0], cell, tri->uv0, tri);
        func_801C6038_h62F0(cx, cz, &v[1], cell, tri->uv1, tri);
        func_801C6038_h62F0(cx, cz, &v[2], cell, tri->uv2, tri);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

extern s32 D_801C8A1C_h65A4 asm("D_801C8A1C");
extern s32 D_801C8A20_h65A4 asm("D_801C8A20");
typedef struct { s16 vx, vy, vz, pad; } SVec_h65A4;
typedef struct {
    u8 pad0[6];
    u16 a;
    u8 pad8[2];
    u16 b;
    u8 padC[4];
    u16 idx[4];
} Quad_h65A4;
extern s32 D_801C8A1C_h65A4 asm("D_801C8A1C");
extern s32 D_801C8A20_h65A4 asm("D_801C8A20");
void func_801C6038_h65A4(s32, s32, SVec_h65A4 *, u8 *, u8 *, Quad_h65A4 *) asm("func_801C6038");
/* Draw `count` quads: fetch the four vertices, shift them by the global offsets, find the grid
 * cell of their centre and draw each corner against that cell. */
void func_801C65A4(SVec_h65A4 *verts, u16 count, Quad_h65A4 *q, u8 *grid) {
    SVec_h65A4 v[4];
    u8 unused[48];
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    u8 *cell;
    s32 n;

    ox = D_801C8A1C_h65A4;
    oz = D_801C8A20_h65A4;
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
        func_801C6038_h65A4(cx, cz, &v[0], cell, (u8 *)q + 4, q);
        func_801C6038_h65A4(cx, cz, &v[1], cell, (u8 *)q + 8, q);
        func_801C6038_h65A4(cx, cz, &v[2], cell, (u8 *)q + 0xC, q);
        func_801C6038_h65A4(cx, cz, &v[3], cell, (u8 *)q + 0xE, q);
        q->a = *(u16 *)(cell + 2);
        q->b = *(u16 *)(cell + 6);
    }
}

/* near-twin of func_801C6884 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_b6;
extern s32 D_801C8A1C_b717 asm("D_801C8A1C");
extern s32 D_801C8A20_b717 asm("D_801C8A20");
void func_801C5FDC_b6_1C6038_b717(s32, s32, SVec_b6 *, u8 *, s32 *, s32 *) asm("func_801C6038");
/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let func_801C6038 fit each vertex to that cell. */
void func_801C68E0(SVec_b6 *verts, s32 count, u8 *tri, u8 *grid) {
    s32 ox = D_801C8A1C_b717;
    s32 oz = D_801C8A20_b717;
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
            func_801C5FDC_b6_1C6038_b717(cx, cz, &v[0], cell, (s32 *)(tri + 0xC), (s32 *)tri);
            func_801C5FDC_b6_1C6038_b717(cx, cz, &v[1], cell, (s32 *)(tri + 0x10), (s32 *)(tri + 4));
            func_801C5FDC_b6_1C6038_b717(cx, cz, &v[2], cell, (s32 *)(tri + 0x14), (s32 *)(tri + 8));
            count--;
            *(u16 *)(tri + 0xE) = *(u16 *)(cell + 2);
            *(u16 *)(tri + 0x12) = *(u16 *)(cell + 6);
            tri += 0x1C;
        } while (count != 0);
    }
}

/* near-twin of func_801C6DB0 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_h3;
extern s32 D_801C7DF0_h3_1C8A1C_b719 asm("D_801C8A1C");
extern s32 D_801C7DF4_h3_1C8A20_b719 asm("D_801C8A20");
void func_801C624C_h3_1C6038_b719(s32, s32, Vec_h3 *, u8 *, u8 *, u8 *) asm("func_801C6038");
/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void func_801C6B9C(Vec_h3 *verts, u16 count, u8 *quad, u8 *grid) {
    Vec_h3 v0, v1, v2, v3;
    u8 unused[48];
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    u8 *cell;

    ox = D_801C7DF0_h3_1C8A1C_b719;
    oz = D_801C7DF4_h3_1C8A20_b719;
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
        func_801C624C_h3_1C6038_b719(cx, cz, &v0, cell, quad + 0x10, quad);
        func_801C624C_h3_1C6038_b719(cx, cz, &v1, cell, quad + 0x14, quad + 4);
        func_801C624C_h3_1C6038_b719(cx, cz, &v2, cell, quad + 0x18, quad + 8);
        func_801C624C_h3_1C6038_b719(cx, cz, &v3, cell, quad + 0x1A, quad + 0xC);
        n--;
        *(u16 *)(quad + 0x12) = *(u16 *)(cell + 2);
        *(u16 *)(quad + 0x16) = *(u16 *)(cell + 6);
        quad += 0x24;
    }
}

/* near-twin of func_801C6E98 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vert_cent;
typedef struct { u8 pad0[4]; Vert_cent *verts; u8 pad8[0xC]; u16 count; } Mesh_cent;
void *memset_c_b0_b705(void *, s32, s32) asm("memset");
/* Centre of a mesh's vertices: the average of their x, y and z. */
void func_801C6EE4(Mesh_cent *mesh, s32 *out) {
    s32 sum[4];
    Vert_cent *v;
    s32 i;

    memset_c_b0_b705(sum, 0, sizeof(sum));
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
extern Mat_g4 D_801C79D0_g4_1C88DC_b729 asm("D_801C88DC");
extern Mat_g4 *D_8007ED6C_g4_b729 asm("D_8007ED6C");
void func_80026404_g4_b729(Mat_g4 *, Vec3_g4 *) asm("func_80026404");
void RotMatrix_g4_b729(void *, Mat_g4 *) asm("RotMatrix");
void CompMatrix_g4_b729(Mat_g4 *, Mat_g4 *, Mat_g4 *) asm("CompMatrix");
void SetRotMatrix_g4_b729(Mat_g4 *) asm("SetRotMatrix");
void SetTransMatrix_g4_b729(Mat_g4 *) asm("SetTransMatrix");
/* Builds the model matrix: move to the origin, rotate by `rot`, move back out by pos + ofs, then
   apply the camera matrix and load the result into the GTE. */
void func_801C6FF0(Vec3_g4 *pos, void *rot, Vec3_g4 *ofs) {
    Vec3_g4 v;
    Mat_g4 m0 = D_801C79D0_g4_1C88DC_b729;
    Mat_g4 m1 = D_801C79D0_g4_1C88DC_b729;
    Mat_g4 m2 = D_801C79D0_g4_1C88DC_b729;
    Mat_g4 out;

    v.x = -pos->x;
    v.y = -pos->y;
    v.z = -pos->z;
    func_80026404_g4_b729(&m0, &v);
    RotMatrix_g4_b729(rot, &m1);
    v.x = pos->x + ofs->x;
    v.y = pos->y + ofs->y;
    v.z = pos->z + ofs->z;
    func_80026404_g4_b729(&m2, &v);
    CompMatrix_g4_b729(&m1, &m0, &out);
    CompMatrix_g4_b729(&m2, &out, &out);
    CompMatrix_g4_b729(D_8007ED6C_g4_b729, &out, &out);
    SetRotMatrix_g4_b729(&out);
    SetTransMatrix_g4_b729(&out);
}

void func_801C71D4(s32 **pa, s32 **pb) {
    s32 unused[2];
    s32 *a = *pa;
    s32 *b = *pb;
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

typedef struct { s32 x, y, z, w; } Vc_h7268;
typedef struct { s16 x, y, z, w; } Sv_h7268;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } Mx_h7268;
typedef struct { s32 w0; } Ob_h7268;
extern s32 D_801C89F0_h7268 asm("D_801C89F0");
extern s32 D_801C89F4_h7268 asm("D_801C89F4");
extern Vc_h7268 D_801C8AB8_h7268 asm("D_801C8AB8");
extern Vc_h7268 D_801C8AC8_h7268 asm("D_801C8AC8");
extern Vc_h7268 D_801C8AD8_h7268 asm("D_801C8AD8");
extern Vc_h7268 D_801C8AA8_h7268 asm("D_801C8AA8");
extern s32 D_801C8B98_h7268 asm("D_801C8B98");
extern Ob_h7268 *D_801C8A30_h7268 asm("D_801C8A30");
extern Sv_h7268 D_801C8A88_h7268 asm("D_801C8A88");
extern s32 D_801C89E8_h7268 asm("D_801C89E8");
extern Ob_h7268 *func_800309D0_h7268(s32) asm("func_800309D0");
extern void func_80097854_h7268(s32, s32, s32 *, Mx_h7268 **) asm("func_80097854");
extern s32 func_80025044_h7268(s32) asm("func_80025044");
void func_801C7268(void) {
    s32 k, r;
    s32 pr;
    Mx_h7268 *m;

    D_801C89F4_h7268 = 0;
    k = D_801C89F0_h7268;
    D_801C89F0_h7268 = k + 1;
    switch (k) {
    case 1:
        D_801C8AB8_h7268.x = D_801C8AB8_h7268.z = 0;
        D_801C8AB8_h7268.y = -0xC8000;
        D_801C8B98_h7268 = 0x7000;
        break;
    case 2:
        D_801C8AB8_h7268.x = D_801C8AB8_h7268.z = 0;
        D_801C8AB8_h7268.y = 0xA000;
        break;
    case 3:
        D_801C8A30_h7268 = func_800309D0_h7268(0);
        if (D_801C8A30_h7268 != 0) {
            func_80097854_h7268(D_801C8A30_h7268->w0, 0, &pr, &m);
            D_801C8AA8_h7268.x = m->t[0] - 0x200;
            D_801C8AA8_h7268.y = m->t[1] - 0x400;
            D_801C8AA8_h7268.z = m->t[2] + 0x200;
D_801C8AB8_h7268.x = -((D_801C8A88_h7268.x - m->t[0] - 0x200) << 12) / 40;
D_801C8AC8_h7268.x = D_801C8AB8_h7268.x;
D_801C8AB8_h7268.z = -((D_801C8A88_h7268.z - m->t[2] + 0x200) << 12) / 40;
D_801C8AC8_h7268.z = D_801C8AB8_h7268.z;
D_801C8AC8_h7268.y = 0x39;
D_801C8AC8_h7268.x >>= 3;
D_801C8AD8_h7268.x = 0;
D_801C8AD8_h7268.y = 0;
D_801C8AD8_h7268.z = 0x19;
D_801C8AC8_h7268.z >>= 3;
D_801C8AB8_h7268.y = 0xB00;
            D_801C8A88_h7268.y += (func_80025044_h7268(D_801C8AB8_h7268.y) * 1500) >> 12;
        }
        break;
    case 4:
        r = func_80025044_h7268(D_801C8AB8_h7268.y);
        D_801C8AB8_h7268.y = 0x190000;
        D_801C8AC8_h7268.y = 0x258;
        D_801C8A88_h7268.y += -(r * 1500) >> 12;
        break;
    case 5:
        break;
    }
    D_801C89E8_h7268 = 0;
}

const s32 jtbl_801C8934_pad = 0;

typedef struct { s16 x, y, z, w; } H74CC_h74CC;
typedef struct { s32 x, y, z; } V74CC_h74CC;
typedef struct { u8 pad[0xA6]; s16 xA6; } S74CC_h74CC;
extern S74CC_h74CC **D_801C8A30_h74CC asm("D_801C8A30");
extern S74CC_h74CC **func_8003099C_h74CC() asm("func_8003099C");
extern H74CC_h74CC D_801C8A88_h74CC asm("D_801C8A88");
extern H74CC_h74CC D_801C8A90_h74CC asm("D_801C8A90");
extern V74CC_h74CC D_801C8A98_h74CC asm("D_801C8A98");
extern s32 func_80025044_h74CC() asm("func_80025044");
extern s32 func_80025114_h74CC() asm("func_80025114");
void func_801C74CC(void) {
    S74CC_h74CC **p = func_8003099C_h74CC(0);
    s32 a;
    D_801C8A30_h74CC = p;
    if (p != 0) {
        a = (*p)->xA6;
        func_80025044_h74CC(a);
        func_80025114_h74CC(a);
        func_80025114_h74CC(a);
        func_80025044_h74CC(a);
        D_801C8A88_h74CC.x = 0;
        D_801C8A88_h74CC.y = 0;
        D_801C8A90_h74CC = D_801C8A88_h74CC;
    }
    D_801C8A98_h74CC.x = 0;
    D_801C8A98_h74CC.y = -0x800;
    D_801C8A98_h74CC.z = 0;
}

extern s32 D_801C8A3C_h7580 asm("D_801C8A3C");
extern s32 D_801C8A34_h7580 asm("D_801C8A34");
extern s32 D_801C8A38_h7580 asm("D_801C8A38");
extern s16 D_801C8A88_h7580[] asm("D_801C8A88");
extern s32 D_801C8B9C_h7580 asm("D_801C8B9C");
extern s32 D_801C8B88_h7580 asm("D_801C8B88");
extern s32 D_801C8B8C_h7580 asm("D_801C8B8C");
extern s32 D_801C8B90_h7580 asm("D_801C8B90");
extern s32 D_801C8BB8_h7580[2][33][33] asm("D_801C8BB8");
extern s32 D_801C89E8_h7580 asm("D_801C89E8");
extern s32 D_801C89F0_h7580 asm("D_801C89F0");
extern s32 D_801C8B98_h7580 asm("D_801C8B98");
extern s16 D_801C8A40_h7580[] asm("D_801C8A40");
extern u8 D_801C8988_h7580[] asm("D_801C8988");
extern s32 func_80041F0C_h7580(s32, s32) asm("func_80041F0C");
extern s32 func_80041F6C_h7580(s32) asm("func_80041F6C");
extern void func_801C5EF8_h7580(s32, s32, s32, s32, s32) asm("func_801C5EF8");
extern void func_801C71D4_h7580(s32, s32) asm("func_801C71D4");
extern void func_801C74CC_h7580(void) asm("func_801C74CC");
extern void func_80029C68_h7580(u8 *) asm("func_80029C68");
extern void func_8002E5B8_h7580(void) asm("func_8002E5B8");
void func_801C7580(void) {
    s32 i, j, k, t, u;

    D_801C8A3C_h7580 = func_80041F0C_h7580(0x13, 0);
    if (D_801C8A3C_h7580 != 0) {
        u = func_80041F6C_h7580(D_801C8A3C_h7580);
        D_801C8A34_h7580 = u;
        *(s16 *)(u + 0x12) = 1;
        *(s16 *)(u + 0x1C) = 0x64;
    }
    D_801C8A88_h7580[0] = 0;
    D_801C8A88_h7580[1] = 0;
    D_801C8A88_h7580[2] = 0;
    D_801C8A3C_h7580 = func_80041F0C_h7580(0xE, 0x676E6972);
    if (D_801C8A3C_h7580 != 0) {
        D_801C8A38_h7580 = func_80041F6C_h7580(D_801C8A3C_h7580);
        func_801C5EF8_h7580(D_801C8A38_h7580, D_801C8A34_h7580, 2, D_801C8A88_h7580[0], D_801C8A88_h7580[2]);
        D_801C8B9C_h7580 = D_801C8A38_h7580;
    }
    D_801C8A3C_h7580 = func_80041F0C_h7580(0xE, 0x646E6168);
    if (D_801C8A3C_h7580 != 0) {
        D_801C8A38_h7580 = func_80041F6C_h7580(D_801C8A3C_h7580);
        func_801C5EF8_h7580(D_801C8A38_h7580, D_801C8A34_h7580, 2, D_801C8A88_h7580[0], D_801C8A88_h7580[2]);
        D_801C8A3C_h7580 = func_80041F0C_h7580(0xE, 0x316E6168);
        if (D_801C8A3C_h7580 != 0) {
            t = func_80041F6C_h7580(D_801C8A3C_h7580);
            func_801C71D4_h7580(D_801C8A38_h7580, t);
            D_801C8B88_h7580 = t;
        }
        D_801C8A3C_h7580 = func_80041F0C_h7580(0xE, 0x673268);
        if (D_801C8A3C_h7580 != 0) {
            t = func_80041F6C_h7580(D_801C8A3C_h7580);
            func_801C71D4_h7580(D_801C8A38_h7580, t);
            D_801C8B8C_h7580 = t;
        }
        D_801C8A3C_h7580 = func_80041F0C_h7580(0xE, 0x303067);
        if (D_801C8A3C_h7580 != 0) {
            t = func_80041F6C_h7580(D_801C8A3C_h7580);
            func_801C71D4_h7580(D_801C8A38_h7580, t);
            D_801C8B90_h7580 = t;
        }
    }
    D_801C89E8_h7580 = 0;
    D_801C8A40_h7580[0] = D_801C8A88_h7580[0] - 0x800;
    D_801C8A40_h7580[2] = D_801C8A88_h7580[0] + 0x800;
    D_801C8A40_h7580[1] = D_801C8A88_h7580[2] + 0x800;
    D_801C8A40_h7580[3] = D_801C8A88_h7580[2] - 0x800;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 33; j++) {
            for (k = 0; k < 33; k++) {
                D_801C8BB8_h7580[i][j][k] = 0;
            }
        }
    }
    D_801C89E8_h7580 = 0;
    D_801C89F0_h7580 = 0;
    D_801C8B98_h7580 = 0;
    func_801C74CC_h7580();
    func_80029C68_h7580(D_801C8988_h7580);
    func_8002E5B8_h7580();
}

typedef struct { u8 p[8]; s16 h8, hA; } Ms_h7818;
extern s32 D_801CADC0_h7818 asm("D_801CADC0");
extern s32 D_801CADC4_h7818 asm("D_801CADC4");
extern s32 D_801C8A04_h7818 asm("D_801C8A04");
extern s32 D_801C8A0C_h7818 asm("D_801C8A0C");
extern s32 D_801C8A08_h7818 asm("D_801C8A08");
extern s32 D_801C89FC_h7818 asm("D_801C89FC");
extern s32 D_801C8BB8_h7818[][33][33] asm("D_801C8BB8");
extern s32 D_801C8A14_h7818 asm("D_801C8A14");
void func_801C7818(Ms_h7818 *a) {
    s32 i, j, x, y;

    D_801CADC0_h7818 = 0xC;
    D_801CADC4_h7818 = 0xC;
    D_801C8A04_h7818 = a->h8;
    D_801C8A0C_h7818 = a->hA;
    for (i = 0; i < D_801C8A04_h7818; i++) {
        for (j = 0; j < D_801C8A04_h7818; j++) {
            y = D_801CADC0_h7818 + (i - D_801C8A08_h7818);
            x = D_801CADC4_h7818 + (j - D_801C8A08_h7818);
            if (y >= 2 && y < 0x20 && x >= 2 && x < 0x20) {
                D_801C8BB8_h7818[D_801C89FC_h7818][y][x] = D_801C8A0C_h7818;
            }
        }
    }
    D_801C8A14_h7818 = 1;
}

extern s32 D_801C8A14_b26 asm("D_801C8A14");
extern s32 D_801C8BB8_b26 asm("D_801C8BB8");
void func_801C791C(void)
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
    temp = (void *)((var_v1 + (var_t0 * 0x1104))); temp = (void *)((char *)temp + (s32)((&D_801C8BB8_b26)));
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
  D_801C8A14_b26 = 0;
}

typedef struct { u8 r, g, b, c; } Cv_h7984;
typedef struct { u8 p[0x14]; Cv_h7984 c14; u8 p1[4]; Cv_h7984 c1C; u8 p2[6]; u16 h26; } Mo_h7984;
typedef struct { s16 x, y, z, w; } Sv_h7984;
typedef struct { s32 x, y, z, w; } Vc_h7984;
typedef struct { s32 x, y, z; } Vc3_h7984;
extern void func_801C6FF0_h7984(Vc3_h7984 *, Sv_h7984 *, Vc3_h7984 *) asm("func_801C6FF0");
extern void func_80090E44_h7984(Mo_h7984 *, s32) asm("func_80090E44");
extern void func_8001C4A0_h7984(s32, Mo_h7984 *, Mo_h7984 *, s16, s32, s32, s32, s32, s32, s32) asm("func_8001C4A0");
extern void func_801C7268_h7984(s32) asm("func_801C7268");
extern s32 func_80025044_h7984(s32) asm("func_80025044");
extern void func_800A3FA4_h7984(Mo_h7984 *, s32, s16 *) asm("func_800A3FA4");
extern void func_801C82EC_h7984(void) asm("func_801C82EC");
extern void SetRotMatrix_h7984(s32) asm("SetRotMatrix");
extern void SetTransMatrix_h7984(s32) asm("SetTransMatrix");
extern s32 rand_h7984(void) asm("rand");
extern Mo_h7984 *D_801C8B9C_h7984 asm("D_801C8B9C");
extern Mo_h7984 *D_801C8A34_h7984 asm("D_801C8A34");
extern Mo_h7984 *D_801C8B88_h7984[] asm("D_801C8B88");
extern s32 D_801C89E8_h7984 asm("D_801C89E8");
extern s32 D_801C89F4_h7984 asm("D_801C89F4");
extern u32 D_801C89F0_h7984 asm("D_801C89F0");
extern Sv_h7984 D_801C8A88_h7984 asm("D_801C8A88");
extern Sv_h7984 D_801C8A90_h7984 asm("D_801C8A90");
extern Vc3_h7984 D_801C8A98_h7984 asm("D_801C8A98");
extern Vc_h7984 D_801C8AB8_h7984 asm("D_801C8AB8");
extern Vc_h7984 D_801C8AC8_h7984 asm("D_801C8AC8");
extern Vc_h7984 D_801C8AD8_h7984 asm("D_801C8AD8");
extern s32 D_801C8B98_h7984 asm("D_801C8B98");
extern s32 D_8007EE0C_h7984 asm("D_8007EE0C");
extern s32 D_8007ED6C_h7984 asm("D_8007ED6C");
extern s16 D_801C8A40_h7984[] asm("D_801C8A40");
extern s16 D_1F800010_h7984 asm("D_1F800010");
void func_801C7984(void) {
    Sv_h7984 rot;
    Vc3_h7984 v;

    D_801C89E8_h7984 += D_1F800010_h7984;
    D_801C89F4_h7984 += D_1F800010_h7984;
    D_801C8B9C_h7984->c1C = D_801C8A34_h7984->c14;
    D_801C8B88_h7984[0]->c1C = D_801C8A34_h7984->c14;
    D_801C8B88_h7984[1]->c1C = D_801C8A34_h7984->c14;
    D_801C8B88_h7984[2]->c1C = D_801C8A34_h7984->c14;
    switch (D_801C89F0_h7984) {
    case 0:
        rot.x = 0;
        rot.y = 0;
        rot.z = 0;
        v.x = D_801C8A88_h7984.x;
        v.y = D_801C8A88_h7984.y;
        v.z = D_801C8A88_h7984.z;
        func_801C6FF0_h7984(&v, &rot, &v);
        D_801C8B88_h7984[0]->h26 = 0x64;
        func_80090E44_h7984(D_801C8B88_h7984[0], D_8007EE0C_h7984);
        rot.x = 0;
        rot.y = 0;
        rot.z = 0;
        v.x = D_801C8A88_h7984.x;
        v.y = D_801C8A88_h7984.y;
        v.z = D_801C8A88_h7984.z;
        func_801C6FF0_h7984(&v, &rot, &v);
        D_801C8B9C_h7984->h26 = 0x64;
        func_8001C4A0_h7984(0x20, D_801C8B9C_h7984, 0, 0, D_8007EE0C_h7984, 0, 0, 0, 0, 0x808080);
        break;
    case 1:
        rot.x = rand_h7984() % 40;
        rot.y = rand_h7984() % 40;
        rot.z = rand_h7984() % 40;
        v.x = D_801C8A88_h7984.x;
        v.y = D_801C8A88_h7984.y;
        v.z = D_801C8A88_h7984.z;
        func_801C6FF0_h7984(&D_801C8A98_h7984, &rot, &v);
        D_801C8B88_h7984[0]->h26 = 0x64;
        func_80090E44_h7984(D_801C8B88_h7984[0], D_8007EE0C_h7984);
        rot.x = 0;
        rot.y = 0;
        rot.z = 0;
        v.x = D_801C8A88_h7984.x;
        v.y = D_801C8A88_h7984.y;
        v.z = D_801C8A88_h7984.z;
        func_801C6FF0_h7984(&v, &rot, &v);
        D_801C8B9C_h7984->h26 = 0x64;
        func_8001C4A0_h7984(0x20, D_801C8B9C_h7984, 0, 0, D_8007EE0C_h7984, 0, 0, 0, 0, 0x808080);
        break;
    case 2:
        if (D_801C8AB8_h7984.y < 0) {
            D_801C8AB8_h7984.y += D_801C8B98_h7984 * D_1F800010_h7984;
        }
        D_801C8A88_h7984.y += (D_801C8AB8_h7984.y * D_1F800010_h7984) >> 12;
        rot.x = 0;
        rot.y = 0;
        rot.z = 0;
        v.x = D_801C8A88_h7984.x;
        v.y = D_801C8A88_h7984.y + 0x400;
        v.z = D_801C8A88_h7984.z;
        func_801C6FF0_h7984(&D_801C8A98_h7984, &rot, &v);
        D_801C8B88_h7984[0]->h26 = 0x64;
        func_8001C4A0_h7984(0x22, D_801C8B88_h7984[0], D_801C8B88_h7984[1], D_801C89F4_h7984 * 85, D_8007EE0C_h7984, 0, 0, 0, 0, 0x808080);
        rot.x = 0;
        rot.y = 0;
        rot.z = 0;
        v.x = D_801C8A90_h7984.x;
        v.y = D_801C8A90_h7984.y;
        v.z = D_801C8A90_h7984.z;
        func_801C6FF0_h7984(&v, &rot, &v);
        D_801C8B9C_h7984->h26 = 0x8C;
        func_8001C4A0_h7984(0x20, D_801C8B9C_h7984, 0, 0, D_8007EE0C_h7984, 0, 0, 0, 0, 0x808080);
        break;
    case 3:
        if (D_801C89E8_h7984 > 40) {
            D_801C89E8_h7984 = 0;
            D_801C8AB8_h7984.y = -D_801C8AB8_h7984.y;
        }
        D_801C8A88_h7984.y += (D_801C8AB8_h7984.y * D_1F800010_h7984) >> 12;
        rot.x = 0;
        rot.y = 0;
        rot.z = 0;
        v.x = D_801C8A88_h7984.x;
        v.y = D_801C8A88_h7984.y + 0x400;
        v.z = D_801C8A88_h7984.z;
        func_801C6FF0_h7984(&D_801C8A98_h7984, &rot, &v);
        D_801C8B88_h7984[1]->h26 = 0;
        func_8001C4A0_h7984(0x22, D_801C8B88_h7984[1], D_801C8B88_h7984[2], D_801C89F4_h7984 * 80, D_8007EE0C_h7984, 0, 0, 0, 0, 0x808080);
        rot.x = 0;
        rot.y = 0;
        rot.z = 0;
        v.x = D_801C8A90_h7984.x;
        v.y = D_801C8A90_h7984.y;
        v.z = D_801C8A90_h7984.z;
        func_801C6FF0_h7984(&v, &rot, &v);
        D_801C8B9C_h7984->h26 = 0x8C;
        func_8001C4A0_h7984(0x20, D_801C8B9C_h7984, 0, 0, D_8007EE0C_h7984, 0, 0, 0, 0, 0x808080);
        break;
    case 4:
        D_801C8A88_h7984.x += (D_801C8AB8_h7984.x * D_1F800010_h7984) >> 12;
        D_801C8A88_h7984.z += (D_801C8AB8_h7984.z * D_1F800010_h7984) >> 12;
        D_801C8AB8_h7984.y += D_801C8AC8_h7984.y * D_1F800010_h7984;
        rot.x = D_801C8AD8_h7984.x * D_801C89E8_h7984;
        rot.y = D_801C8AD8_h7984.y * D_801C89E8_h7984;
        rot.z = D_801C8AD8_h7984.z * D_801C89E8_h7984;
        v.x = D_801C8A88_h7984.x;
        v.y = D_801C8A88_h7984.y + (-(func_80025044_h7984(D_801C8AB8_h7984.y) * 1500) >> 12) + 0x400;
        v.z = D_801C8A88_h7984.z;
        func_801C6FF0_h7984(&D_801C8A98_h7984, &rot, &v);
        D_801C8B88_h7984[2]->h26 = 0;
        func_8001C4A0_h7984(0x20, D_801C8B88_h7984[2], 0, 0, D_8007EE0C_h7984, 0, 0, 0, 0, 0x808080);
        rot.x = 0;
        rot.y = 0;
        rot.z = 0;
        v.x = D_801C8A90_h7984.x;
        v.y = D_801C8A90_h7984.y;
        v.z = D_801C8A90_h7984.z;
        func_801C6FF0_h7984(&v, &rot, &v);
        D_801C8B9C_h7984->h26 = 0x8C;
        func_8001C4A0_h7984(0x20, D_801C8B9C_h7984, 0, 0, D_8007EE0C_h7984, 0, 0, 0, 0, 0x808080);
        break;
    case 5:
        D_801C8A88_h7984.y += (D_801C8AB8_h7984.y * D_1F800010_h7984) >> 12;
        if (D_801C8A88_h7984.y > 0) {
            func_801C7268_h7984(0);
        }
        rot.x = D_801C8AD8_h7984.x * D_801C89E8_h7984;
        rot.y = D_801C8AD8_h7984.y * D_801C89E8_h7984;
        rot.z = 0x400;
        v.x = D_801C8A88_h7984.x;
        v.y = D_801C8A88_h7984.y + 0x400;
        v.z = D_801C8A88_h7984.z;
        func_801C6FF0_h7984(&D_801C8A98_h7984, &rot, &v);
        D_801C8B88_h7984[2]->h26 = 0;
        func_8001C4A0_h7984(0x20, D_801C8B88_h7984[2], 0, 0, D_8007EE0C_h7984, 0, 0, 0, 0, 0x808080);
        rot.x = 0;
        rot.y = 0;
        rot.z = 0;
        v.x = D_801C8A90_h7984.x;
        v.y = D_801C8A90_h7984.y;
        v.z = D_801C8A90_h7984.z;
        func_801C6FF0_h7984(&v, &rot, &v);
        D_801C8B9C_h7984->h26 = 0x8C;
        func_8001C4A0_h7984(0x20, D_801C8B9C_h7984, 0, 0, D_8007EE0C_h7984, 0, 0, 0, 0, 0x808080);
    case 6:
        D_801C8A88_h7984.y = 0x400;
        rot.x = 0;
        rot.y = 0;
        rot.z = 0x400;
        v.x = D_801C8A88_h7984.x;
        v.y = D_801C8A88_h7984.y;
        v.z = D_801C8A88_h7984.z;
        func_801C6FF0_h7984(&D_801C8A98_h7984, &rot, &v);
        D_801C8B88_h7984[2]->h26 = 0;
        func_8001C4A0_h7984(0x20, D_801C8B88_h7984[2], 0, 0, D_8007EE0C_h7984, 0, 0, 0, 0, 0x808080);
        rot.x = 0;
        rot.y = 0;
        rot.z = 0;
        v.x = D_801C8A90_h7984.x;
        v.y = D_801C8A90_h7984.y;
        v.z = D_801C8A90_h7984.z;
        func_801C6FF0_h7984(&v, &rot, &v);
        D_801C8B9C_h7984->h26 = 0x8C;
        func_8001C4A0_h7984(0x20, D_801C8B9C_h7984, 0, 0, D_8007EE0C_h7984, 0, 0, 0, 0, 0x808080);
        break;
    }
    SetRotMatrix_h7984(D_8007ED6C_h7984);
    SetTransMatrix_h7984(D_8007ED6C_h7984);
    func_800A3FA4_h7984(D_801C8A34_h7984, D_8007EE0C_h7984, D_801C8A40_h7984);
    func_801C82EC_h7984();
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

const s32 D_801C8A18 = 0;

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

extern u8 *D_801C8A34_b191 asm("D_801C8A34");

void func_801C82DC(void) {
    *(s16 *)(D_801C8A34_b191 + 0x12) = 0;
}

const s32 D_801C8AA8[4] = {0};

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8AB8);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8ABC);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8AC8);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8ACC);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8AD8);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8B88);

extern s32 D_801C8A14_h82EC asm("D_801C8A14");
extern s16 D_1F800010_h82EC asm("D_1F800010");
extern s32 D_801C89FC_h82EC asm("D_801C89FC");
extern s32 D_801C8A00_h82EC asm("D_801C8A00");
extern s32 D_801C8BB8_h82EC[2][33][33] asm("D_801C8BB8");
extern s32 D_8007EE0C_h82EC asm("D_8007EE0C");
extern void func_801C8528_h82EC(s32) asm("func_801C8528");
extern void func_801C8474_h82EC(s32) asm("func_801C8474");
/* One step of the water ripple simulation. */
void func_801C82EC(void) {
    s32 x, y, v;
    s32 w;
    s32 *p;

    if (D_801C8A14_h82EC != 0) {
        if (D_1F800010_h82EC != 0) {
            for (y = 1; y < 32; y++) {
                for (x = 1; x < 32; x++) {
v = D_801C8BB8_h82EC[D_801C89FC_h82EC][y - 1][x];
v += D_801C8BB8_h82EC[D_801C89FC_h82EC][y + 1][x];
v += D_801C8BB8_h82EC[D_801C89FC_h82EC][y][x - 1];
v += D_801C8BB8_h82EC[D_801C89FC_h82EC][y][x + 1];
v >>= 1;
v -= D_801C8BB8_h82EC[D_801C8A00_h82EC][y][x];
v -= v >> 3;
D_801C8BB8_h82EC[D_801C8A00_h82EC][y][x] = v;
                }
            }
            if (D_801C89FC_h82EC == 0) {
                D_801C8A00_h82EC = 0;
                D_801C89FC_h82EC = 1;
            } else {
                D_801C89FC_h82EC = 0;
                D_801C8A00_h82EC = 1;
            }
        }
        func_801C8528_h82EC(D_8007EE0C_h82EC + 0x1B8);
        func_801C8474_h82EC(D_8007EE0C_h82EC + 0x1A4);
    }
}

typedef struct { s16 x, y, w, h; } R8474_h8474;
typedef struct { R8474_h8474 disp, screen; u8 pad[4]; } E8474_h8474;
typedef struct { u8 t[3]; u8 len; u32 c[2]; } P8474_h8474;
extern u8 *D_1F800014_h8474 asm("D_1F800014");
extern void GetDispEnv_h8474() asm("GetDispEnv");
extern void SetDrawMove_h8474() asm("SetDrawMove");
extern void AddPrim_h8474() asm("AddPrim");
void func_801C8474(u32 *a0) {
    R8474_h8474 r;
    E8474_h8474 env;
    u8 *p;
    P8474_h8474 *q;
    GetDispEnv_h8474(&env);
    p = D_1F800014_h8474;
    r = env.disp;
    D_1F800014_h8474 = p + 0x18;
    SetDrawMove_h8474(p, &r, 0x1C0, 0x100);
    AddPrim_h8474(a0, p);
    q = (P8474_h8474 *)D_1F800014_h8474;
    D_1F800014_h8474 = (u8 *)(q + 1);
    q->len = 2;
    q->c[0] = 0xE6000001;
    q->c[1] = 0;
    AddPrim_h8474(a0 + 1, q);
}

const s32 D_801C8B8C = 0;

const s32 D_801C8B90 = 0;

const s32 D_801C8B94 = 0;

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8B98);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8B9C);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8BB8);

s32 func_801C854C_h8528(s32, s32) asm("func_801C854C");
/* The first argument is never set: the original passes whatever is in v0. */
void func_801C8528(s32 a) {
    s32 unused[2];
    s32 u;

    func_801C854C_h8528(u, a);
}

const s32 D_801CADC0 = 0;

const s32 D_801CADC4[15] = {0};

#define gte_ldv3_h854C(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h854C() __asm__ volatile ("nop; nop; rtpt")
#define gte_stsxy3_gt3_h854C(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define gte_ldv0_h854C(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h854C() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h854C(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 vx, vy, vz, pad; } Sv_h854C;
typedef struct { s32 m[5]; s32 t[3]; } Mx_h854C;
typedef struct { u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; u8 r1, g1, b1, p1; s16 x1, y1; u8 u1, v1; u16 tpage; u8 r2, g2, b2, p2; s16 x2, y2; u8 u2, v2; u16 pad2; u8 r3, g3, b3, p3; s16 x3, y3; u8 u3, v3; u16 pad3; } Gt4b_h854C;
typedef struct { u8 t[3]; u8 len; Gt4b_h854C p; } Gt4_h854C;
extern Mx_h854C D_801C8968_h854C asm("D_801C8968");
extern s32 D_801C8A00_h854C asm("D_801C8A00");
extern s32 D_801C8BB8_h854C[2][33][33] asm("D_801C8BB8");
extern u8 *D_1F800014_h854C asm("D_1F800014");
extern s32 func_80026734_h854C(void) asm("func_80026734");
extern void SetRotMatrix_h854C(Mx_h854C *) asm("SetRotMatrix");
extern void SetTransMatrix_h854C(Mx_h854C *) asm("SetTransMatrix");
extern void AddPrim_h854C(s32 *, void *) asm("AddPrim");
extern void func_801C8474_h854C(s32 *) asm("func_801C8474");
/* Draws the water: the screen copy (at 0x1C0, 0x100 in VRAM) as 32x32 tiles of 10x7 pixels. Each corner
 * is moved in depth and shaded by its height in the ripple grid. */
void func_801C854C(s32 a, s32 *ot) {
    Sv_h854C v[4];
    Mx_h854C m = D_801C8968_h854C;
    Gt4_h854C *p;
    s32 i, j, row, col, x, y, sx, sy;
    s32 w, h;

    w = 10;
    h = 7;
    m.t[2] = func_80026734_h854C();
    SetRotMatrix_h854C(&m);
    SetTransMatrix_h854C(&m);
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
            v[0].vz = D_801C8BB8_h854C[D_801C8A00_h854C][col][row];
            col = j + 1;
            row = i;
            v[1].vz = D_801C8BB8_h854C[D_801C8A00_h854C][col][row];
            col = j;
            row = i + 1;
            v[2].vz = D_801C8BB8_h854C[D_801C8A00_h854C][col][row];
            col = j + 1;
            row = i + 1;
            v[3].vz = D_801C8BB8_h854C[D_801C8A00_h854C][col][row];
            p = (Gt4_h854C *)D_1F800014_h854C;
            D_1F800014_h854C = (u8 *)(p + 1);
            gte_ldv3_h854C(&v[0], &v[1], &v[2]);
            gte_rtpt_h854C();
            gte_stsxy3_gt3_h854C(p);
            gte_ldv0_h854C(&v[3]);
            gte_rtps_h854C();
            gte_stsxy_h854C(&p->p.x3);
            p->p.u0 = x & 0x3F;
            p->p.v0 = y;
            p->p.u1 = (x & 0x3F) + w;
            p->p.v1 = y;
            p->p.u2 = x & 0x3F;
            p->p.v2 = y + h;
            p->p.u3 = (x & 0x3F) + w;
            p->p.v3 = y + h;
            p->p.r0 = 0x80 - ((v[0].vz << 4) >> 8);
            p->p.g0 = 0x80 - ((v[0].vz << 4) >> 8);
            p->p.b0 = 0x80 - ((v[0].vz << 4) >> 8);
            p->p.r1 = 0x80 - ((v[1].vz << 4) >> 8);
            p->p.g1 = 0x80 - ((v[1].vz << 4) >> 8);
            p->p.b1 = 0x80 - ((v[1].vz << 4) >> 8);
            p->p.r2 = 0x80 - ((v[2].vz << 4) >> 8);
            p->p.g2 = 0x80 - ((v[2].vz << 4) >> 8);
            p->p.b2 = 0x80 - ((v[2].vz << 4) >> 8);
            p->p.r3 = 0x80 - ((v[3].vz << 4) >> 8);
            p->p.g3 = 0x80 - ((v[3].vz << 4) >> 8);
            p->p.b3 = 0x80 - ((v[3].vz << 4) >> 8);
            p->p.tpage = (((x & 0xFFF0) + 0x1C0) & 0x3FF) >> 6 | 0x130;
            p->len = 12;
            p->p.code = 0x3C;
            AddPrim_h854C(ot + 4, p);
        }
    }
    func_801C8474_h854C(ot + 7);
}
