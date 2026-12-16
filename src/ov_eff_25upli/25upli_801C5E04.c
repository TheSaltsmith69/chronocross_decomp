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

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", jtbl_801C8588);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", jtbl_801C85A0);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C85BC);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C85EC);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C85F4);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C85F8);

INCLUDE_ASM("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", func_801C5EAC);

INCLUDE_ASM("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", func_801C5FEC);

INCLUDE_ASM("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", func_801C62A4);

INCLUDE_ASM("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", func_801C6558);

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

INCLUDE_ASM("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", func_801C7188);

INCLUDE_ASM("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", func_801C75B0);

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

INCLUDE_ASM("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", func_801C797C);

extern u8 *D_801C862C_b82 asm("D_801C862C");

void func_801C8548(void) {
    *(s16 *)(D_801C862C_b82 + 0x12) = 0;
}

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
