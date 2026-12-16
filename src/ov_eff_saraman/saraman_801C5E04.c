#include "common.h"

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C5E04);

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

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C6218);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C6358);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C6610);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C68C4);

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

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C7204);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C7538);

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

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C785C);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C798C);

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

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C80B8);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C81C8);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C837C);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C8588);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C87B0);
