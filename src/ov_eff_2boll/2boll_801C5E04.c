#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
/* Effect entry: mode 0 and 1 run the start/end hooks; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C6E88();
        break;
    case 1:
        func_801C7210();
        break;
    case 2:
        func_801C74A4();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C5E9C);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C5FDC);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C6294);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C6548);

typedef struct { s16 vx, vy, vz, pad; } SVec_b6;
extern s32 D_801C8588;
extern s32 D_801C858C;
void func_801C5FDC_b6(s32, s32, SVec_b6 *, u8 *, s32 *, s32 *) asm("func_801C5FDC");

/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let func_801C5FDC fit each vertex to that cell. */
void func_801C6884(SVec_b6 *verts, s32 count, u8 *tri, u8 *grid) {
    s32 ox = D_801C8588;
    s32 oz = D_801C858C;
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
            func_801C5FDC_b6(cx, cz, &v[0], cell, (s32 *)(tri + 0xC), (s32 *)tri);
            func_801C5FDC_b6(cx, cz, &v[1], cell, (s32 *)(tri + 0x10), (s32 *)(tri + 4));
            func_801C5FDC_b6(cx, cz, &v[2], cell, (s32 *)(tri + 0x14), (s32 *)(tri + 8));
            count--;
            *(u16 *)(tri + 0xE) = *(u16 *)(cell + 2);
            *(u16 *)(tri + 0x12) = *(u16 *)(cell + 6);
            tri += 0x1C;
        } while (count != 0);
    }
}

/* near-twin of func_801C6DB0 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_h3;
extern s32 D_801C7DF0_h3_1C8588_b712 asm("D_801C8588");
extern s32 D_801C7DF4_h3_1C858C_b712 asm("D_801C858C");
void func_801C624C_h3_1C5FDC_b712(s32, s32, Vec_h3 *, u8 *, u8 *, u8 *) asm("func_801C5FDC");
/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void func_801C6B40(Vec_h3 *verts, u16 count, u8 *quad, u8 *grid) {
    Vec_h3 v0, v1, v2, v3;
    u8 unused[48];
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    u8 *cell;

    ox = D_801C7DF0_h3_1C8588_b712;
    oz = D_801C7DF4_h3_1C858C_b712;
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
        func_801C624C_h3_1C5FDC_b712(cx, cz, &v0, cell, quad + 0x10, quad);
        func_801C624C_h3_1C5FDC_b712(cx, cz, &v1, cell, quad + 0x14, quad + 4);
        func_801C624C_h3_1C5FDC_b712(cx, cz, &v2, cell, quad + 0x18, quad + 8);
        func_801C624C_h3_1C5FDC_b712(cx, cz, &v3, cell, quad + 0x1A, quad + 0xC);
        n--;
        *(u16 *)(quad + 0x12) = *(u16 *)(cell + 2);
        *(u16 *)(quad + 0x16) = *(u16 *)(cell + 6);
        quad += 0x24;
    }
}

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C6E88);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C6FC8);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C7160);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C7210);

extern u8 *D_801C85A0_b84 asm("D_801C85A0");

void func_801C74A4(void) {
    *(s16 *)(D_801C85A0_b84 + 0x12) = 0;
}

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C74B4);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C7608);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C7960);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C7DCC);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C8110);
