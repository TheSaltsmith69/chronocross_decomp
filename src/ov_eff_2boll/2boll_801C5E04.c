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

typedef struct { u16 type; u16 arg; s32 data; } Cmd_h5E9C;
typedef struct {
    s32 *list;
    u8 *work;
    u8 pad[0x1E];
    u16 h;
} Obj_h5E9C;
extern u16 D_801C8584_h5E9C asm("D_801C8584");
extern s32 D_801C8588_h5E9C asm("D_801C8588");
extern s32 D_801C858C_h5E9C asm("D_801C858C");
extern s32 D_801C8590_h5E9C asm("D_801C8590");
void func_801C6294_h5E9C(u8 *, s32, s32, s32) asm("func_801C6294");
void func_801C6548_h5E9C(u8 *, s32, s32, s32) asm("func_801C6548");
void func_801C6884_h5E9C(u8 *, s32, s32, s32) asm("func_801C6884");
void func_801C6B40_h5E9C(u8 *, s32, s32, s32) asm("func_801C6B40");
/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C are
 * drawn by their handlers with the object's work area and ctx->+8. */
void func_801C5E9C(Obj_h5E9C *obj, u8 *ctx, s32 arg2, s32 arg3, s32 arg4) {
    Cmd_h5E9C *c;
    u8 *work;
    s32 n;
    u8 unused[8];

    c = (Cmd_h5E9C *)obj->list;
    D_801C8588_h5E9C = arg3;
    D_801C8590_h5E9C = arg2;
    D_801C8584_h5E9C = obj->h;
    D_801C858C_h5E9C = arg4;
    work = obj->work;
    n = *(s32 *)c;
    c = (Cmd_h5E9C *)((s32 *)c + 1);
    for (; n != 0; c++, n--) {
        switch (c->type) {
        case 0x24:
            func_801C6294_h5E9C(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x2C:
            func_801C6548_h5E9C(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x34:
            func_801C6884_h5E9C(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x3C:
            func_801C6B40_h5E9C(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h5FEC_h5FDC;
extern s32 D_801C8590_h5FDC asm("D_801C8590");
void func_801C5FDC(s32 a0, s32 a1, SV_h5FEC_h5FDC *a2, u8 *a3, u8 *a4, u8 *a5) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z, uv;
    u8 u, v;
    u16 v2;
    s32 mode = D_801C8590_h5FDC;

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

typedef struct { s16 vx, vy, vz, pad; } SVec_h6294;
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
} Tri_h6294;
typedef struct {
    u16 f0;
    u16 clut;
    u16 f4;
    u16 tpage;
    u8 pad[0x14];
} Cell_h6294;
extern s32 D_801C8588_h6294 asm("D_801C8588");
extern s32 D_801C858C_h6294 asm("D_801C858C");
void func_801C5FDC_h6294(s32, s32, SVec_h6294 *, Cell_h6294 *, u8 *, Tri_h6294 *) asm("func_801C5FDC");
/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void func_801C6294(SVec_h6294 *verts, u16 count, Tri_h6294 *tri, Cell_h6294 *grid) {
    SVec_h6294 v[3];
    u8 unused[0x30];
    s32 ox = D_801C8588_h6294;
    s32 oz = D_801C858C_h6294;
    s32 cx, cz;
    Cell_h6294 *cell;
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
        func_801C5FDC_h6294(cx, cz, &v[0], cell, tri->uv0, tri);
        func_801C5FDC_h6294(cx, cz, &v[1], cell, tri->uv1, tri);
        func_801C5FDC_h6294(cx, cz, &v[2], cell, tri->uv2, tri);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

extern s32 D_801C8588_h6548 asm("D_801C8588");
extern s32 D_801C858C_h6548 asm("D_801C858C");
typedef struct { s16 vx, vy, vz, pad; } SVec_h6548;
typedef struct {
    u8 pad0[6];
    u16 a;
    u8 pad8[2];
    u16 b;
    u8 padC[4];
    u16 idx[4];
} Quad_h6548;
extern s32 D_801C8588_h6548 asm("D_801C8588");
extern s32 D_801C858C_h6548 asm("D_801C858C");
void func_801C5FDC_h6548(s32, s32, SVec_h6548 *, u8 *, u8 *, Quad_h6548 *) asm("func_801C5FDC");
/* Draw `count` quads: fetch the four vertices, shift them by the global offsets, find the grid
 * cell of their centre and draw each corner against that cell. */
void func_801C6548(SVec_h6548 *verts, u16 count, Quad_h6548 *q, u8 *grid) {
    SVec_h6548 v[4];
    u8 unused[48];
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    u8 *cell;
    s32 n;

    ox = D_801C8588_h6548;
    oz = D_801C858C_h6548;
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
        func_801C5FDC_h6548(cx, cz, &v[0], cell, (u8 *)q + 4, q);
        func_801C5FDC_h6548(cx, cz, &v[1], cell, (u8 *)q + 8, q);
        func_801C5FDC_h6548(cx, cz, &v[2], cell, (u8 *)q + 0xC, q);
        func_801C5FDC_h6548(cx, cz, &v[3], cell, (u8 *)q + 0xE, q);
        q->a = *(u16 *)(cell + 2);
        q->b = *(u16 *)(cell + 6);
    }
}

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

typedef struct { u8 p[0x12]; s16 h12; u8 p1[8]; s16 h1C; u8 p2[8]; s16 h26; } Oi_h6E88;
extern s32 D_801C8570_h6E88 asm("D_801C8570");
extern Oi_h6E88 *D_801C85A0_h6E88 asm("D_801C85A0");
extern Oi_h6E88 *D_801C85A4_h6E88 asm("D_801C85A4");
extern s32 D_801C85C4_h6E88[][21][21] asm("D_801C85C4");
extern s32 D_801C8578_h6E88 asm("D_801C8578");
extern s32 func_8004208C_h6E88(s32, s32, s32) asm("func_8004208C");
extern Oi_h6E88 *func_80041F6C_h6E88(s32) asm("func_80041F6C");
extern void func_801C5E9C_h6E88(Oi_h6E88 *, Oi_h6E88 *, s32, s32, s32) asm("func_801C5E9C");
extern void func_8002E5B8_h6E88() asm("func_8002E5B8");
void func_801C6E88(void) {
    s32 e;
    s32 i, j, k;

    D_801C8570_h6E88 = 0;
    e = 0;
    while ((e = func_8004208C_h6E88(e, 0x13, 0)) != 0) {
        D_801C85A0_h6E88 = func_80041F6C_h6E88(e);
        D_801C85A0_h6E88->h12 = 1;
        D_801C85A0_h6E88->h1C = 0x64;
    }
    while ((e = func_8004208C_h6E88(e, 0xE, 0x316C646D)) != 0) {
        D_801C85A4_h6E88 = func_80041F6C_h6E88(e);
        D_801C85A4_h6E88->h26 = 0x64;
        func_801C5E9C_h6E88(D_801C85A4_h6E88, D_801C85A0_h6E88, 1, 0, 0);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 21; j++) {
            for (k = 0; k < 21; k++) {
                D_801C85C4_h6E88[i][j][k] = 0;
            }
        }
    }
    func_8002E5B8_h6E88();
    D_801C8578_h6E88 = 0;
}

typedef struct { s16 x, y, z, w; } S4_h6FC8;
typedef struct { u8 p[2]; s16 h2; s16 h4; s16 h6; s16 h8; s16 hA; } Ob_h6FC8;
extern s32 D_801C85C4_h6FC8[][21][21] asm("D_801C85C4");
extern s32 D_801C857C_h6FC8 asm("D_801C857C");
extern s32 D_801C8578_h6FC8 asm("D_801C8578");
extern s32 func_80041F0C_h6FC8(s32, s32) asm("func_80041F0C");
extern s32 func_80041F6C_h6FC8(s32) asm("func_80041F6C");
extern void func_8003B490_h6FC8(s32, S4_h6FC8 *) asm("func_8003B490");
extern void func_8003B2B0_h6FC8(s32) asm("func_8003B2B0");
extern void func_8003B594_h6FC8(s32) asm("func_8003B594");
extern void func_80043B30_h6FC8(Ob_h6FC8 *) asm("func_80043B30");
void func_801C6FC8(Ob_h6FC8 *p) {
    Ob_h6FC8 *q = p;
    S4_h6FC8 v;
    s32 e;

    if (q->h6 >= -0x2ED) {
        s32 x = (q->h2 + 0x1400) >> 9;
        s32 z = (q->hA + 0x1400) >> 9;
        if (x > 0 && x < 20 && z > 0 && z < 20) {
            D_801C85C4_h6FC8[D_801C857C_h6FC8][x][z] = 0x800;
        }
        if (D_801C8578_h6FC8 == 0) {
            e = func_80041F0C_h6FC8(0xA, '6');
            {
                s32 a = q->h2, b;
                v.x = a;
                v.y = 0;
                b = q->hA;
                v.z = b;
            }
            func_8003B490_h6FC8(e, &v);
            func_8003B2B0_h6FC8(func_80041F6C_h6FC8(e));
            e = func_80041F0C_h6FC8(0xA, 0x3331);
            {
                s32 a = q->h2, b;
                v.x = a;
                v.y = 0;
                b = q->hA;
                v.z = b;
            }
            func_8003B490_h6FC8(e, &v);
            func_8003B594_h6FC8(e);
            e = func_80041F0C_h6FC8(0xA, '3');
            {
                s32 a = q->h2, b;
                v.x = a;
                v.y = -100;
                b = q->hA;
                v.z = b;
            }
            func_8003B490_h6FC8(e, &v);
            func_8003B594_h6FC8(e);
            D_801C8578_h6FC8 = 1;
        }
    }
    func_80043B30_h6FC8(p);
}

extern s32 D_801C85C4_h7160[][21][21] asm("D_801C85C4");
extern s32 D_801C857C_h7160 asm("D_801C857C");
extern void func_80043B30_h7160() asm("func_80043B30");
void func_801C7160(s16 *a0) {
    s32 x, z;
    if (a0[3] >= -0x15D) {
        x = (a0[1] + 0x1400) >> 9;
        z = (a0[5] + 0x1400) >> 9;
        if (x > 0 && x < 20 && z > 0 && z < 20) {
            D_801C85C4_h7160[D_801C857C_h7160][x][z] = 0x80;
        }
    }
    func_80043B30_h7160(a0);
}

typedef struct { s16 x, y, z, w; } S4_h7210;
typedef struct { u8 p[0x84]; s32 w84, w88, w8C; } Mo_h7210;
typedef struct { Mo_h7210 *w0; } Ac_h7210;
typedef struct { u8 p[0x10]; s16 h10; } Sc1_h7210;
extern s32 D_801C85A8_h7210 asm("D_801C85A8");
extern s32 func_80041F0C_h7210(s32, s32) asm("func_80041F0C");
extern s32 func_8003BD34_h7210(s32, s32) asm("func_8003BD34");
extern void func_8003B134_h7210(s32, void *) asm("func_8003B134");
extern void func_801C6FC8_h7210(void) asm("func_801C6FC8");
extern void func_801C7160_h7210(void) asm("func_801C7160");
extern s16 D_1F800010_h7210 asm("D_1F800010");
extern s32 D_8007ED6C_h7210 asm("D_8007ED6C");
extern s32 D_801C8570_h7210 asm("D_801C8570");
extern S4_h7210 D_801C8568_h7210 asm("D_801C8568");
extern void SetRotMatrix_h7210(s32) asm("SetRotMatrix");
extern void SetTransMatrix_h7210(s32) asm("SetTransMatrix");
extern s32 D_801C85A0_h7210 asm("D_801C85A0");
extern s32 D_8007EE0C_h7210 asm("D_8007EE0C");
extern void func_800A3FA4_h7210(s32, s32, S4_h7210 *) asm("func_800A3FA4");
extern s32 D_801C85C4_h7210[][21][21] asm("D_801C85C4");
extern s32 D_801C857C_h7210 asm("D_801C857C");
extern s32 D_801C8580_h7210 asm("D_801C8580");
extern s32 D_801C85A4_h7210 asm("D_801C85A4");
extern void func_801C74B4_h7210(s32, s32) asm("func_801C74B4");
extern s16 D_800A1288_h7210 asm("D_800A1288");
extern Ac_h7210 *func_800309D0_h7210(s32) asm("func_800309D0");
extern Ac_h7210 *D_801C85AC_h7210 asm("D_801C85AC");
void func_801C7210(void) {
    S4_h7210 v = D_801C8568_h7210;
    s32 i, j;
    s32 r = 0;

    D_801C8570_h7210 += D_1F800010_h7210;
    D_801C85A8_h7210 = func_80041F0C_h7210(0xA, 0x32);
    while ((r = func_8003BD34_h7210(r, D_801C85A8_h7210)) != 0) {
        func_8003B134_h7210(r, func_801C6FC8_h7210);
    }
    D_801C85A8_h7210 = func_80041F0C_h7210(0xA, 0x33);
    while ((r = func_8003BD34_h7210(r, D_801C85A8_h7210)) != 0) {
        func_8003B134_h7210(r, func_801C7160_h7210);
    }
    SetRotMatrix_h7210(D_8007ED6C_h7210);
    SetTransMatrix_h7210(D_8007ED6C_h7210);
    func_800A3FA4_h7210(D_801C85A0_h7210, D_8007EE0C_h7210, &v);
    if (D_1F800010_h7210 != 0) {
        for (i = 1; i < 20; i++) {
            for (j = 1; j < 20; j++) {
                s32 t = D_801C85C4_h7210[D_801C857C_h7210][i - 1][j];
                t += D_801C85C4_h7210[D_801C857C_h7210][i + 1][j];
                t += D_801C85C4_h7210[D_801C857C_h7210][i][j - 1];
                t += D_801C85C4_h7210[D_801C857C_h7210][i][j + 1];
                t >>= 1;
                t -= D_801C85C4_h7210[D_801C8580_h7210][i][j];
                t -= t >> 2;
                D_801C85C4_h7210[D_801C8580_h7210][i][j] = t;
            }
        }
        if (D_801C857C_h7210 == 0) {
            D_801C8580_h7210 = 0;
            D_801C857C_h7210 = 1;
        } else {
            D_801C857C_h7210 = 0;
            D_801C8580_h7210 = 1;
        }
    }
    func_801C74B4_h7210(D_801C85A4_h7210, D_8007EE0C_h7210);
}

extern u8 *D_801C85A0_b84 asm("D_801C85A0");

void func_801C74A4(void) {
    *(s16 *)(D_801C85A0_b84 + 0x12) = 0;
}

typedef struct { u16 type; u16 arg; s32 data; } Cmd_h74B4;
typedef struct {
    s32 *list;
    u8 *work;
} Obj_h74B4;
extern u8 D_8006B30C_h74B4 asm("D_8006B30C");
void func_801C7608_h74B4(u8 *, s32, s32, s32) asm("func_801C7608");
void func_801C7960_h74B4(u8 *, s32, s32, s32) asm("func_801C7960");
void func_801C7DCC_h74B4(u8 *, s32, s32, s32) asm("func_801C7DCC");
void func_801C8110_h74B4(u8 *, s32, s32, s32) asm("func_801C8110");
/* Run an object's command list (a count, then 8-byte commands): types 0x34 and 0x3C go to one
 * pair of handlers or the other depending on D_8006B30C. */
void func_801C74B4(Obj_h74B4 *obj, s32 arg1) {
    Cmd_h74B4 *c;
    u8 *work;
    s32 n;
    u8 unused[8];

    c = (Cmd_h74B4 *)obj->list;
    work = obj->work;
    if (D_8006B30C_h74B4 != 0) {
        n = *(s32 *)c;
        c = (Cmd_h74B4 *)((s32 *)c + 1);
        for (; n != 0; c++, n--) {
            switch (c->type) {
            case 0x34:
                func_801C7608_h74B4(work, c->arg, c->data, arg1);
                break;
            case 0x3C:
                func_801C7960_h74B4(work, c->arg, c->data, arg1);
                break;
            }
        }
    } else {
        n = *(s32 *)c;
        c = (Cmd_h74B4 *)((s32 *)c + 1);
        for (; n != 0; c++, n--) {
            switch (c->type) {
            case 0x34:
                func_801C7DCC_h74B4(work, c->arg, c->data, arg1);
                break;
            case 0x3C:
                func_801C8110_h74B4(work, c->arg, c->data, arg1);
                break;
            }
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h75CC_h7608;
typedef struct { u8 r, g, b, cd; } Co_h75CC_h7608;
typedef struct { u32 tag; Co_h75CC_h7608 c0; s16 x0, y0; u32 uv0; Co_h75CC_h7608 c1; s16 x1, y1; u32 uv1; Co_h75CC_h7608 c2; s16 x2, y2; u16 uv2, pad; } Gt3_h75CC_h7608;
typedef struct { Co_h75CC_h7608 c0, c1, c2; u32 uv0, uv1; u16 uv2, i2, i0, i1; } Face_h75CC_h7608;
typedef struct { u16 y, pad; } Ht_h75CC_h7608;
extern Gt3_h75CC_h7608 *D_1F800014_h7608 asm("D_1F800014");
extern s32 D_800A1204_h7608 asm("D_800A1204");
extern s32 D_801C8580_h7608 asm("D_801C8580");
extern Ht_h75CC_h7608 D_801C85C4_h7608[][21][21] asm("D_801C85C4");
void DpqColor_h75CC_h7608(Co_h75CC_h7608 *, s32, Co_h75CC_h7608 *) asm("DpqColor");
void AddPrim_h75CC_h7608(void *, void *) asm("AddPrim");
#define gte_ldv0_h75CC_h7608(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h75CC_h7608() __asm__ volatile ("nop; nop; rtps")
#define gte_stdp_h75CC_h7608(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_nclip_h75CC_h7608() __asm__ volatile ("nop; nop; nclip")
#define gte_avsz3_h75CC_h7608() __asm__ volatile ("nop; nop; avsz3")
#define gte_stopz_h75CC_h7608(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stotz_h75CC_h7608(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_h75CC_h7608(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define HT_h75CC_h7608(v) v.vy = D_801C85C4_h7608[D_801C8580_h7608][(v.vx + 0x1400) >> 9][(v.vz + 0x1400) >> 9].y
/* Draw gouraud textured triangles whose vertices follow the animated height field. */
void func_801C7608(SV_h75CC_h7608 *verts, u16 count, Face_h75CC_h7608 *f, u32 *ot) {
    s32 unused[2];
    SV_h75CC_h7608 v0, v1, v2;
    s32 unused2[12];
    s32 d[6];
    Gt3_h75CC_h7608 *p = D_1F800014_h7608;
    s32 n = count;

    while (n != 0) {
        v0 = verts[f->i0];
        v1 = verts[f->i1];
        v2 = verts[f->i2];
        HT_h75CC_h7608(v0);
        HT_h75CC_h7608(v1);
        HT_h75CC_h7608(v2);
        gte_ldv0_h75CC_h7608(&v0);
        gte_rtps_h75CC_h7608();
        gte_stdp_h75CC_h7608(&d[0]);
        gte_ldv0_h75CC_h7608(&v1);
        gte_rtps_h75CC_h7608();
        gte_stdp_h75CC_h7608(&d[1]);
        gte_ldv0_h75CC_h7608(&v2);
        gte_rtps_h75CC_h7608();
        gte_stdp_h75CC_h7608(&d[2]);
        gte_nclip_h75CC_h7608();
        gte_stopz_h75CC_h7608(&d[3]);
        if (d[3] > 0) {
            gte_stsxy3_gt3_h75CC_h7608(p);
            gte_avsz3_h75CC_h7608();
            ((u8 *)p)[3] = 7;
            gte_stotz_h75CC_h7608(&d[3]);
            d[3] >>= D_800A1204_h7608;
            if ((d[3] >> (14 - D_800A1204_h7608)) == 0) {
                u32 *q;

                *(u32 *)&p->uv0 = *(u32 *)&f->uv0;
                *(u32 *)&p->uv1 = *(u32 *)&f->uv1;
                p->uv2 = f->uv2;
                DpqColor_h75CC_h7608(&f->c0, d[0], &p->c0);
                DpqColor_h75CC_h7608(&f->c1, d[1], &p->c1);
                DpqColor_h75CC_h7608(&f->c2, d[2], &p->c2);
                ((u8 *)p)[3] = 9;
                p->c0.cd = 0x34;
                q = &ot[d[3]];
                AddPrim_h75CC_h7608(q + 200, p);
                p++;
            }
        }
        n--;
        f++;
    }
    D_1F800014_h7608 = p;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h7960;
typedef struct { u8 r, g, b, cd; } Co_h7960;
typedef struct { u16 y, pad; } Ht_h7960;
extern s32 D_800A1204_h7960 asm("D_800A1204");
extern s32 D_801C8580_h7960 asm("D_801C8580");
extern Ht_h7960 D_801C85C4_h7960[][21][21] asm("D_801C85C4");
void DpqColor_h7960(Co_h7960 *, s32, Co_h7960 *) asm("DpqColor");
void AddPrim_h7960(void *, void *) asm("AddPrim");
#define gte_ldv0_h7960(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h7960() __asm__ volatile ("nop; nop; rtps")
#define gte_stdp_h7960(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h7960() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h7960(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_h7960(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define HT_h7960(v) v.vy = D_801C85C4_h7960[D_801C8580_h7960][(v.vx + 0x1400) >> 9][(v.vz + 0x1400) >> 9].y
typedef struct { u32 tag; Co_h7960 c0; s16 x0, y0; u32 uv0; Co_h7960 c1; s16 x1, y1; u32 uv1; Co_h7960 c2; s16 x2, y2; u16 uv2, p2; Co_h7960 c3; s16 x3, y3; u16 uv3, p3; } Gt4_h7960;
typedef struct { Co_h7960 c0, c1, c2, c3; u32 uv0, uv1; u16 uv2, uv3, i0, i1, i2, i3; } Face4_h7960;
#define gte_stsxy_h7960(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stflg_h7960(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
extern Gt4_h7960 *D_1F800014_h7960 asm("D_1F800014");
/* Draw gouraud textured quads whose vertices follow the animated height field. */
void func_801C7960(SV_h7960 *verts, u16 count, Face4_h7960 *f, u32 *ot) {
    SV_h7960 v0, v1, v2, v3;
    s32 unused2[12];
    s32 flag, d0, d1, d2, otz, d3, u1, u2;
    s32 *a, *b;
    Gt4_h7960 *p = D_1F800014_h7960;
    u32 *q;
    s32 n = count;

    while (n != 0) {
        v0 = verts[f->i0];
        v1 = verts[f->i1];
        v2 = verts[f->i2];
        v3 = verts[f->i3];
        HT_h7960(v0);
        HT_h7960(v1);
        HT_h7960(v2);
        HT_h7960(v3);
        gte_ldv0_h7960(&v0);
        gte_rtps_h7960();
        gte_stflg_h7960(&flag);
        if (flag & 0x80000000) {
            goto next;
        }
        gte_stdp_h7960(&d0);
        gte_ldv0_h7960(&v1);
        gte_rtps_h7960();
        gte_stflg_h7960(&flag);
        if (flag & 0x80000000) {
            goto next;
        }
        gte_stdp_h7960(&d1);
        gte_ldv0_h7960(&v2);
        gte_rtps_h7960();
        gte_stflg_h7960(&flag);
        if (flag & 0x80000000) {
            goto next;
        }
        gte_stdp_h7960(&d2);
        *(u32 *)&p->uv0 = *(u32 *)&f->uv0;
        *(u32 *)&p->uv1 = *(u32 *)&f->uv1;
        gte_stsxy3_gt3_h7960(p);
        gte_avsz3_h7960();
        *(u16 *)&p->uv2 = *(u16 *)&f->uv2;
        *(u16 *)&p->uv3 = *(u16 *)&f->uv3;
        ((u8 *)p)[3] = 9;
        gte_stotz_h7960(&otz);
        otz >>= D_800A1204_h7960;
        if ((otz >> (14 - D_800A1204_h7960)) == 0) {
                gte_ldv0_h7960(&v3);
                gte_rtps_h7960();
                gte_stdp_h7960(&d3);
                gte_stsxy_h7960(&p->x3);
                *(u32 *)&p->uv0 = *(u32 *)&f->uv0;
                *(u32 *)&p->uv1 = *(u32 *)&f->uv1;
                *(u32 *)&p->uv2 = *(u32 *)&f->uv2;
                DpqColor_h7960(&f->c0, d0, &p->c0);
                DpqColor_h7960(&f->c1, d1, &p->c1);
                DpqColor_h7960(&f->c2, d2, &p->c2);
                DpqColor_h7960(&f->c3, d3, &p->c3);
                ((u8 *)p)[3] = 12;
                p->c0.cd = 0x3C;
                q = &ot[otz];
                AddPrim_h7960(q + 200, p);
                p++;
a = &u1; /* two unused stack slots, as in the original */
 b = a;
 a = b;
 a = &u2;
 b = a;
 a = b;
        }
next:
        n--;
        f++;
    }
    D_1F800014_h7960 = p;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h7D90_h7DCC;
typedef struct { u8 r, g, b, cd; } Co_h7D90_h7DCC;
typedef struct { u32 tag; Co_h7D90_h7DCC c0; s16 x0, y0; u32 uv0; Co_h7D90_h7DCC c1; s16 x1, y1; u32 uv1; Co_h7D90_h7DCC c2; s16 x2, y2; u16 uv2, pad; } Gt3_h7D90_h7DCC;
typedef struct { Co_h7D90_h7DCC c0, c1, c2; u32 uv0, uv1; u16 uv2, i2, i0, i1; } Face_h7D90_h7DCC;
typedef struct { u16 y, pad; } Ht_h7D90_h7DCC;
extern Gt3_h7D90_h7DCC *D_1F800014_h7DCC asm("D_1F800014");
extern s32 D_800A1204_h7DCC asm("D_800A1204");
extern s32 D_801C8580_h7DCC asm("D_801C8580");
extern Ht_h7D90_h7DCC D_801C85C4_h7DCC[][21][21] asm("D_801C85C4");
void AddPrim_h7D90_h7DCC(void *, void *) asm("AddPrim");
#define gte_ldv0_h7D90_h7DCC(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h7D90_h7DCC() __asm__ volatile ("nop; nop; rtps")
#define gte_stdp_h7D90_h7DCC(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_nclip_h7D90_h7DCC() __asm__ volatile ("nop; nop; nclip")
#define gte_avsz3_h7D90_h7DCC() __asm__ volatile ("nop; nop; avsz3")
#define gte_stopz_h7D90_h7DCC(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stotz_h7D90_h7DCC(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_h7D90_h7DCC(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define HT_h7D90_h7DCC(v) v.vy = D_801C85C4_h7DCC[D_801C8580_h7DCC][(v.vx + 0x1400) >> 9][(v.vz + 0x1400) >> 9].y
/* Draw gouraud textured triangles whose vertices follow the animated height field. */
void func_801C7DCC(SV_h7D90_h7DCC *verts, u16 count, Face_h7D90_h7DCC *f, u32 *ot) {
    s32 unused[2];
    SV_h7D90_h7DCC v0, v1, v2;
    s32 unused2[12];
    s32 d[6];
    Gt3_h7D90_h7DCC *p = D_1F800014_h7DCC;
    s32 n = count;

    while (n != 0) {
        v0 = verts[f->i0];
        v1 = verts[f->i1];
        v2 = verts[f->i2];
        HT_h7D90_h7DCC(v0);
        HT_h7D90_h7DCC(v1);
        HT_h7D90_h7DCC(v2);
        gte_ldv0_h7D90_h7DCC(&v0);
        gte_rtps_h7D90_h7DCC();
        gte_stdp_h7D90_h7DCC(&d[0]);
        gte_ldv0_h7D90_h7DCC(&v1);
        gte_rtps_h7D90_h7DCC();
        gte_stdp_h7D90_h7DCC(&d[1]);
        gte_ldv0_h7D90_h7DCC(&v2);
        gte_rtps_h7D90_h7DCC();
        gte_stdp_h7D90_h7DCC(&d[2]);
        gte_nclip_h7D90_h7DCC();
        gte_stopz_h7D90_h7DCC(&d[3]);
        if (d[3] > 0) {
            gte_stsxy3_gt3_h7D90_h7DCC(p);
            gte_avsz3_h7D90_h7DCC();
            ((u8 *)p)[3] = 7;
            gte_stotz_h7D90_h7DCC(&d[3]);
            d[3] >>= D_800A1204_h7DCC;
            if ((d[3] >> (14 - D_800A1204_h7DCC)) == 0) {
                u32 *q;

                *(u32 *)&p->uv0 = *(u32 *)&f->uv0;
                *(u32 *)&p->uv1 = *(u32 *)&f->uv1;
                p->uv2 = f->uv2;
                *(u32 *)&p->c0 = *(u32 *)&f->c0;
                *(u32 *)&p->c1 = *(u32 *)&f->c1;
                *(u32 *)&p->c2 = *(u32 *)&f->c2;
                ((u8 *)p)[3] = 9;
                p->c0.cd = 0x34;
                q = &ot[d[3]];
                AddPrim_h7D90_h7DCC(q + 200, p);
                p++;
            }
        }
        n--;
        f++;
    }
    D_1F800014_h7DCC = p;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h80D4_h8110;
typedef struct { u8 r, g, b, cd; } Co_h80D4_h8110;
typedef struct { u16 y, pad; } Ht_h80D4_h8110;
extern s32 D_800A1204_h8110 asm("D_800A1204");
extern s32 D_801C8580_h8110 asm("D_801C8580");
extern Ht_h80D4_h8110 D_801C85C4_h8110[][21][21] asm("D_801C85C4");
void AddPrim_h80D4_h8110(void *, void *) asm("AddPrim");
#define gte_ldv0_h80D4_h8110(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h80D4_h8110() __asm__ volatile ("nop; nop; rtps")
#define gte_stdp_h80D4_h8110(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h80D4_h8110() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h80D4_h8110(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_h80D4_h8110(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define HT_h80D4_h8110(v) v.vy = D_801C85C4_h8110[D_801C8580_h8110][(v.vx + 0x1400) >> 9][(v.vz + 0x1400) >> 9].y
typedef struct { u32 tag; Co_h80D4_h8110 c0; s16 x0, y0; u32 uv0; Co_h80D4_h8110 c1; s16 x1, y1; u32 uv1; Co_h80D4_h8110 c2; s16 x2, y2; u16 uv2, p2; Co_h80D4_h8110 c3; s16 x3, y3; u16 uv3, p3; } Gt4_h80D4_h8110;
typedef struct { Co_h80D4_h8110 c0, c1, c2, c3; u32 uv0, uv1; u16 uv2, uv3, i0, i1, i2, i3; } Face4_h80D4_h8110;
#define gte_stsxy_h80D4_h8110(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stflg_h80D4_h8110(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
extern Gt4_h80D4_h8110 *D_1F800014_h8110 asm("D_1F800014");
/* Draw gouraud textured quads whose vertices follow the animated height field. */
void func_801C8110(SV_h80D4_h8110 *verts, u16 count, Face4_h80D4_h8110 *f, u32 *ot) {
    SV_h80D4_h8110 v0, v1, v2, v3;
    s32 unused2[12];
    s32 d[8];
    Gt4_h80D4_h8110 *p = D_1F800014_h8110;
    u32 *q;
    s32 n = count;

    while (n != 0) {
        v0 = verts[f->i0];
        v1 = verts[f->i1];
        v2 = verts[f->i2];
        v3 = verts[f->i3];
        HT_h80D4_h8110(v0);
        HT_h80D4_h8110(v1);
        HT_h80D4_h8110(v2);
        HT_h80D4_h8110(v3);
        gte_ldv0_h80D4_h8110(&v0);
        gte_rtps_h80D4_h8110();
        gte_stflg_h80D4_h8110(&d[0]);
        if (d[0] & 0x80000000) {
            goto next;
        }
        gte_stdp_h80D4_h8110(&d[1]);
        gte_ldv0_h80D4_h8110(&v1);
        gte_rtps_h80D4_h8110();
        gte_stflg_h80D4_h8110(&d[0]);
        if (d[0] & 0x80000000) {
            goto next;
        }
        gte_stdp_h80D4_h8110(&d[2]);
        gte_ldv0_h80D4_h8110(&v2);
        gte_rtps_h80D4_h8110();
        gte_stflg_h80D4_h8110(&d[0]);
        if (d[0] & 0x80000000) {
            goto next;
        }
        gte_stdp_h80D4_h8110(&d[3]);
        *(u32 *)&p->uv0 = *(u32 *)&f->uv0;
        *(u32 *)&p->uv1 = *(u32 *)&f->uv1;
        gte_stsxy3_gt3_h80D4_h8110(p);
        gte_avsz3_h80D4_h8110();
        *(u16 *)&p->uv2 = *(u16 *)&f->uv2;
        *(u16 *)&p->uv3 = *(u16 *)&f->uv3;
        ((u8 *)p)[3] = 9;
        gte_stotz_h80D4_h8110(&d[4]);
        d[4] >>= D_800A1204_h8110;
        if ((d[4] >> (14 - D_800A1204_h8110)) == 0) {
                gte_ldv0_h80D4_h8110(&v3);
                gte_rtps_h80D4_h8110();
                gte_stdp_h80D4_h8110(&d[5]);
                gte_stsxy_h80D4_h8110(&p->x3);
                *(u32 *)&p->uv0 = *(u32 *)&f->uv0;
                *(u32 *)&p->uv1 = *(u32 *)&f->uv1;
                *(u32 *)&p->uv2 = *(u32 *)&f->uv2;
                *(u32 *)&p->c0 = *(u32 *)&f->c0;
                *(u32 *)&p->c1 = *(u32 *)&f->c1;
                *(u32 *)&p->c2 = *(u32 *)&f->c2;
                *(u32 *)&p->c3 = *(u32 *)&f->c3;
                ((u8 *)p)[3] = 12;
                p->c0.cd = 0x3C;
                q = &ot[d[4]];
                AddPrim_h80D4_h8110(q + 200, p);
                p++;
        }
next:
        n--;
        f++;
    }
    D_1F800014_h8110 = p;
}
