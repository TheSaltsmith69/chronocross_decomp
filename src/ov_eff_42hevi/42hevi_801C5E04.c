#include "common.h"

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C610C);

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C624C);

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C6504);

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C67B8);

/* near-twin of func_801C6884 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_b6;
extern s32 D_801C7DF0_b720 asm("D_801C7DF0");
extern s32 D_801C7DF4_b720 asm("D_801C7DF4");
void func_801C5FDC_b6_1C624C_b720(s32, s32, SVec_b6 *, u8 *, s32 *, s32 *) asm("func_801C624C");
/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let func_801C624C fit each vertex to that cell. */
void func_801C6AF4(SVec_b6 *verts, s32 count, u8 *tri, u8 *grid) {
    s32 ox = D_801C7DF0_b720;
    s32 oz = D_801C7DF4_b720;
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
            func_801C5FDC_b6_1C624C_b720(cx, cz, &v[0], cell, (s32 *)(tri + 0xC), (s32 *)tri);
            func_801C5FDC_b6_1C624C_b720(cx, cz, &v[1], cell, (s32 *)(tri + 0x10), (s32 *)(tri + 4));
            func_801C5FDC_b6_1C624C_b720(cx, cz, &v[2], cell, (s32 *)(tri + 0x14), (s32 *)(tri + 8));
            count--;
            *(u16 *)(tri + 0xE) = *(u16 *)(cell + 2);
            *(u16 *)(tri + 0x12) = *(u16 *)(cell + 6);
            tri += 0x1C;
        } while (count != 0);
    }
}

typedef struct { s16 x, y, z, pad; } Vec_h3;
extern s32 D_801C7DF0_h3 asm("D_801C7DF0");
extern s32 D_801C7DF4_h3 asm("D_801C7DF4");
void func_801C624C_h3(s32, s32, Vec_h3 *, u8 *, u8 *, u8 *) asm("func_801C624C");

/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void func_801C6DB0(Vec_h3 *verts, u16 count, u8 *quad, u8 *grid) {
    Vec_h3 v0, v1, v2, v3;
    u8 unused[48];
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    u8 *cell;

    ox = D_801C7DF0_h3;
    oz = D_801C7DF4_h3;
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
        func_801C624C_h3(cx, cz, &v0, cell, quad + 0x10, quad);
        func_801C624C_h3(cx, cz, &v1, cell, quad + 0x14, quad + 4);
        func_801C624C_h3(cx, cz, &v2, cell, quad + 0x18, quad + 8);
        func_801C624C_h3(cx, cz, &v3, cell, quad + 0x1A, quad + 0xC);
        n--;
        *(u16 *)(quad + 0x12) = *(u16 *)(cell + 2);
        *(u16 *)(quad + 0x16) = *(u16 *)(cell + 6);
        quad += 0x24;
    }
}

s32 func_80041F0C_b90(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b90(s32) asm("func_80041F6C");
s32 func_801C610C_b90(s32, s32, s32, s32, s32) asm("func_801C610C");

void func_801C70F8(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_v0;

    temp_s0 = func_80041F0C_b90(0x13, 0);
    temp_v0 = func_80041F0C_b90(0xE, arg0);
    if (temp_v0 != 0) {
        temp_s0_2 = func_80041F6C_b90(temp_v0);
        func_801C610C_b90(temp_s0_2, func_80041F6C_b90(temp_s0), 2, arg1, arg2);
    }
}

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C7180);

s32 func_80043B30_b91() asm("func_80043B30");
extern u8 *D_801C7DFC_b91 asm("D_801C7DFC");

void func_801C734C(u8 *arg0) {
    func_80043B30_b91();
    *(u16 *)(arg0 + 0x68) = (u16) *(u16 *)(D_801C7DFC_b91 + 0x68);
    *(u16 *)(arg0 + 0x6A) = (u16) *(u16 *)(D_801C7DFC_b91 + 0x6A);
    *(u16 *)(arg0 + 0x6C) = (u16) *(u16 *)(D_801C7DFC_b91 + 0x6C);
    *(s32 *)(arg0 + 0x74) = (s32) *(s32 *)(D_801C7DFC_b91 + 0x74);
}

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C73AC);

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C7500);

u8 *func_8003C630_b28(s32, s32 *) asm("func_8003C630");
void func_801C7780_b28() asm("func_801C7780");

void func_801C7738(s32 arg0, u8 *arg1) {
    u8 *temp_v0;

    temp_v0 = func_8003C630_b28(4, func_801C7780_b28);
    *(u16 *)temp_v0 = (u16) *(u16 *)(arg1 + 4);
    *(u16 *)(temp_v0 + 2) = (u16) *(u16 *)(arg1 + 4);
}

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C7780);

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C79FC);

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C7C38);
