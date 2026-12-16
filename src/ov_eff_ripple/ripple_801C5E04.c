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

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", jtbl_801C8934);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", jtbl_801C894C);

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

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C5EF8);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C6038);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C62F0);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C65A4);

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

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C71D4);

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

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C7268);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C74CC);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8AB8);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8ABC);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8AC8);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8ACC);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8AD8);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8B88);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C7580);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8B98);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8B9C);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8BB8);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C7818);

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

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C7984);

extern u8 *D_801C8A34_b191 asm("D_801C8A34");

void func_801C82DC(void) {
    *(s16 *)(D_801C8A34_b191 + 0x12) = 0;
}

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C82EC);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C8474);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C8528);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C854C);
