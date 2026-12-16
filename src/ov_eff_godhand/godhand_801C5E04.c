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

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C5EAC);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C5FEC);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C62A4);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C6558);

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

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C7188);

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

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C723C);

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

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C742C);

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
