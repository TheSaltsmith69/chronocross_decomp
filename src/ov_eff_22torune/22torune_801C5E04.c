#include "common.h"

INCLUDE_ASM("asm/ov_eff_22torune/nonmatchings/22torune_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_22torune/nonmatchings/22torune_801C5E04", func_801C5F54);

INCLUDE_ASM("asm/ov_eff_22torune/nonmatchings/22torune_801C5E04", func_801C6180);

INCLUDE_ASM("asm/ov_eff_22torune/nonmatchings/22torune_801C5E04", func_801C62C0);

typedef struct { s16 vx, vy, vz, pad; } SVec_t4;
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
} Tri_t4;
typedef struct {
    u16 f0;
    u16 clut;
    u16 f4;
    u16 tpage;
    u8 pad[0x14];
} Cell_t4;
extern s32 D_801C72F4;
extern s32 D_801C72F8;
void func_801C62C0_t4(s32, s32, SVec_t4 *, Cell_t4 *, u8 *, Tri_t4 *) asm("func_801C62C0");

/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void func_801C6578(SVec_t4 *verts, u16 count, Tri_t4 *tri, Cell_t4 *grid) {
    SVec_t4 v[3];
    u8 unused[0x30];
    s32 ox = D_801C72F4;
    s32 oz = D_801C72F8;
    s32 cx, cz;
    Cell_t4 *cell;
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
        func_801C62C0_t4(cx, cz, &v[0], cell, tri->uv0, tri);
        func_801C62C0_t4(cx, cz, &v[1], cell, tri->uv1, tri);
        func_801C62C0_t4(cx, cz, &v[2], cell, tri->uv2, tri);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

INCLUDE_ASM("asm/ov_eff_22torune/nonmatchings/22torune_801C5E04", func_801C682C);

/* near-twin of func_801C6884 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_b6;
extern s32 D_801C72F4_b721 asm("D_801C72F4");
extern s32 D_801C72F8_b721 asm("D_801C72F8");
void func_801C5FDC_b6_1C62C0_b721(s32, s32, SVec_b6 *, u8 *, s32 *, s32 *) asm("func_801C62C0");
/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let func_801C62C0 fit each vertex to that cell. */
void func_801C6B68(SVec_b6 *verts, s32 count, u8 *tri, u8 *grid) {
    s32 ox = D_801C72F4_b721;
    s32 oz = D_801C72F8_b721;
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
            func_801C5FDC_b6_1C62C0_b721(cx, cz, &v[0], cell, (s32 *)(tri + 0xC), (s32 *)tri);
            func_801C5FDC_b6_1C62C0_b721(cx, cz, &v[1], cell, (s32 *)(tri + 0x10), (s32 *)(tri + 4));
            func_801C5FDC_b6_1C62C0_b721(cx, cz, &v[2], cell, (s32 *)(tri + 0x14), (s32 *)(tri + 8));
            count--;
            *(u16 *)(tri + 0xE) = *(u16 *)(cell + 2);
            *(u16 *)(tri + 0x12) = *(u16 *)(cell + 6);
            tri += 0x1C;
        } while (count != 0);
    }
}

/* near-twin of func_801C6DB0 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_h3;
extern s32 D_801C7DF0_h3_1C72F4_b720 asm("D_801C72F4");
extern s32 D_801C7DF4_h3_1C72F8_b720 asm("D_801C72F8");
void func_801C624C_h3_1C62C0_b720(s32, s32, Vec_h3 *, u8 *, u8 *, u8 *) asm("func_801C62C0");
/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void func_801C6E24(Vec_h3 *verts, u16 count, u8 *quad, u8 *grid) {
    Vec_h3 v0, v1, v2, v3;
    u8 unused[48];
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    u8 *cell;

    ox = D_801C7DF0_h3_1C72F4_b720;
    oz = D_801C7DF4_h3_1C72F8_b720;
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
        func_801C624C_h3_1C62C0_b720(cx, cz, &v0, cell, quad + 0x10, quad);
        func_801C624C_h3_1C62C0_b720(cx, cz, &v1, cell, quad + 0x14, quad + 4);
        func_801C624C_h3_1C62C0_b720(cx, cz, &v2, cell, quad + 0x18, quad + 8);
        func_801C624C_h3_1C62C0_b720(cx, cz, &v3, cell, quad + 0x1A, quad + 0xC);
        n--;
        *(u16 *)(quad + 0x12) = *(u16 *)(cell + 2);
        *(u16 *)(quad + 0x16) = *(u16 *)(cell + 6);
        quad += 0x24;
    }
}

s32 func_80041F0C_b78(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b78(s32) asm("func_80041F6C");
s32 func_801C6180_b78(s32, s32, s32, s32, s32) asm("func_801C6180");

void func_801C716C(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_v0;

    temp_s0 = func_80041F0C_b78(0x13, 0);
    temp_v0 = func_80041F0C_b78(0xE, arg0);
    if (temp_v0 != 0) {
        temp_s0_2 = func_80041F6C_b78(temp_v0);
        func_801C6180_b78(temp_s0_2, func_80041F6C_b78(temp_s0), 2, arg1, arg2);
    }
}

s32 func_80029C68_b79(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b79() asm("func_8002E5B8");
extern s32 D_801C72C0_b79 asm("D_801C72C0");

void func_801C71F4(void) {
    func_80029C68_b79(&D_801C72C0_b79);
    func_8002E5B8_b79();
}

INCLUDE_ASM("asm/ov_eff_22torune/nonmatchings/22torune_801C5E04", func_801C7220);

s32 func_80029C94_b80(s32 *) asm("func_80029C94");
extern s32 D_801C72C0_b80 asm("D_801C72C0");

void func_801C7230(void) {
    func_80029C94_b80(&D_801C72C0_b80);
}

INCLUDE_ASM("asm/ov_eff_22torune/nonmatchings/22torune_801C5E04", func_801C7254);
