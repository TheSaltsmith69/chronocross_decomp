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

INCLUDE_ASM("asm/ov_eff_11boru/nonmatchings/11boru_801C5E04", func_801C5FDC);

INCLUDE_ASM("asm/ov_eff_11boru/nonmatchings/11boru_801C5E04", func_801C6294);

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

INCLUDE_ASM("asm/ov_eff_11boru/nonmatchings/11boru_801C5E04", func_801C7178);

INCLUDE_ASM("asm/ov_eff_11boru/nonmatchings/11boru_801C5E04", func_801C7894);

INCLUDE_ASM("asm/ov_eff_11boru/nonmatchings/11boru_801C5E04", func_801C7BC8);

INCLUDE_ASM("asm/ov_eff_11boru/nonmatchings/11boru_801C5E04", func_801C850C);
