#include "common.h"

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C64B4);

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C655C);

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C669C);

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C6954);

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C6C08);

/* near-twin of func_801C6884 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_b6;
extern s32 D_801C8010_b724 asm("D_801C8010");
extern s32 D_801C8014_b724 asm("D_801C8014");
void func_801C5FDC_b6_1C669C_b724(s32, s32, SVec_b6 *, u8 *, s32 *, s32 *) asm("func_801C669C");
/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let func_801C669C fit each vertex to that cell. */
void func_801C6F44(SVec_b6 *verts, s32 count, u8 *tri, u8 *grid) {
    s32 ox = D_801C8010_b724;
    s32 oz = D_801C8014_b724;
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
            func_801C5FDC_b6_1C669C_b724(cx, cz, &v[0], cell, (s32 *)(tri + 0xC), (s32 *)tri);
            func_801C5FDC_b6_1C669C_b724(cx, cz, &v[1], cell, (s32 *)(tri + 0x10), (s32 *)(tri + 4));
            func_801C5FDC_b6_1C669C_b724(cx, cz, &v[2], cell, (s32 *)(tri + 0x14), (s32 *)(tri + 8));
            count--;
            *(u16 *)(tri + 0xE) = *(u16 *)(cell + 2);
            *(u16 *)(tri + 0x12) = *(u16 *)(cell + 6);
            tri += 0x1C;
        } while (count != 0);
    }
}

/* near-twin of func_801C6DB0 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_h3;
extern s32 D_801C7DF0_h3_1C8010_b722 asm("D_801C8010");
extern s32 D_801C7DF4_h3_1C8014_b722 asm("D_801C8014");
void func_801C624C_h3_1C669C_b722(s32, s32, Vec_h3 *, u8 *, u8 *, u8 *) asm("func_801C669C");
/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void func_801C7200(Vec_h3 *verts, u16 count, u8 *quad, u8 *grid) {
    Vec_h3 v0, v1, v2, v3;
    u8 unused[48];
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    u8 *cell;

    ox = D_801C7DF0_h3_1C8010_b722;
    oz = D_801C7DF4_h3_1C8014_b722;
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
        func_801C624C_h3_1C669C_b722(cx, cz, &v0, cell, quad + 0x10, quad);
        func_801C624C_h3_1C669C_b722(cx, cz, &v1, cell, quad + 0x14, quad + 4);
        func_801C624C_h3_1C669C_b722(cx, cz, &v2, cell, quad + 0x18, quad + 8);
        func_801C624C_h3_1C669C_b722(cx, cz, &v3, cell, quad + 0x1A, quad + 0xC);
        n--;
        *(u16 *)(quad + 0x12) = *(u16 *)(cell + 2);
        *(u16 *)(quad + 0x16) = *(u16 *)(cell + 6);
        quad += 0x24;
    }
}

s32 func_8003B9A8_b159() asm("func_8003B9A8");
s32 func_80043B30_b159(u8 *) asm("func_80043B30");
extern u8 *D_801C7FF8_b159 asm("D_801C7FF8");

void func_801C7548(u8 *arg0) {
    if (!(func_8003B9A8_b159() & 0xFF)) {
        func_80043B30_b159(arg0);
        *(u16 *)(arg0 + 0x68) = (u16) *(u16 *)(D_801C7FF8_b159 + 0x68);
        *(u16 *)(arg0 + 0x6A) = (u16) *(u16 *)(D_801C7FF8_b159 + 0x6A);
        *(u16 *)(arg0 + 0x6C) = (u16) *(u16 *)(D_801C7FF8_b159 + 0x6C);
        *(s32 *)(arg0 + 0x74) = (s32) *(s32 *)(D_801C7FF8_b159 + 0x74);
        return;
    }
    func_80043B30_b159(arg0);
}

s32 func_80041F0C_b160(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b160(s32) asm("func_80041F6C");
s32 func_801C655C_b160(s32, s32, s32, s32, s32) asm("func_801C655C");

void func_801C75C4(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_v0;

    temp_s0 = func_80041F0C_b160(0x13, 0);
    temp_v0 = func_80041F0C_b160(0xE, arg0);
    if (temp_v0 != 0) {
        temp_s0_2 = func_80041F6C_b160(temp_v0);
        func_801C655C_b160(temp_s0_2, func_80041F6C_b160(temp_s0), 2, arg1, arg2);
    }
}

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C764C);

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C7848);

INCLUDE_ASM("asm/ov_eff_lasbos/nonmatchings/lasbos_801C5E04", func_801C7B7C);

typedef struct { s16 vx, vy, vz, pad; } SVEC_l;
extern void *D_801C7F10_l asm("D_801C7F10");
extern void *D_8007ED6C_l asm("D_8007ED6C");
extern void *D_8007EE0C_l asm("D_8007EE0C");
extern SVEC_l D_801C7E14_l asm("D_801C7E14");
void SetRotMatrix_l(void *) asm("SetRotMatrix");
void SetTransMatrix_l(void *) asm("SetTransMatrix");
void func_800A3FA4_l(void *, void *, SVEC_l *) asm("func_800A3FA4");
void func_801C7D30(void) { SVEC_l v; if (D_801C7F10_l != NULL) { v = D_801C7E14_l; SetRotMatrix_l(D_8007ED6C_l); SetTransMatrix_l(D_8007ED6C_l); func_800A3FA4_l(D_801C7F10_l, D_8007EE0C_l, &v); } }

s32 func_80029C94_b161(s32 *) asm("func_80029C94");
s32 func_8002C9C0_b161(s32 *) asm("func_8002C9C0");
extern s8 D_8006B43E_b161 asm("D_8006B43E");
extern u8 *D_801C7F10_b161 asm("D_801C7F10");
extern s32 D_801C7F18_b161 asm("D_801C7F18");
void func_801C7548_b161() asm("func_801C7548");

void func_801C7DB8(void) {
    func_80029C94_b161(&D_801C7F18_b161);
    if (D_801C7F10_b161 != NULL) {
        *(u16 *)(D_801C7F10_b161 + 0x12) = (u16) (*(u16 *)(D_801C7F10_b161 + 0x12) & 0xFFFE);
    }
    func_8002C9C0_b161(func_801C7548_b161);
    D_8006B43E_b161 = 1;
}
