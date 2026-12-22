#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b2_b706(s32, s32) asm("func_8002CEB4");
void func_801CAEA8_b2_1C6F78_b706(void) asm("func_801C6F78");
void func_801CAFCC_b2_1C7164_b706(void) asm("func_801C7164");
void func_801CB138_b2_1C7408_b706(void) asm("func_801C7408");
void func_801CAE84_b2_1C6EA0_b706(s32) asm("func_801C6EA0");
/* Effect entry: mode 0/1/2 run hooks, 0x180 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x180 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CAEA8_b2_1C6F78_b706();
        break;
    case 0x180:
        func_801CAE84_b2_1C6EA0_b706(arg1);
        break;
    case 1:
        func_801CAFCC_b2_1C7164_b706();
        break;
    case 2:
        func_801CB138_b2_1C7408_b706();
        ret = func_8002CEB4_b2_b706(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b2_b706(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { u16 type; u16 arg; s32 data; } Cmd_h5EB4;
typedef struct {
    s32 *list;
    u8 *work;
    u8 pad[0x1E];
    u16 h;
} Obj_h5EB4;
extern u16 D_801C8594_h5EB4 asm("D_801C8594");
extern s32 D_801C8598_h5EB4 asm("D_801C8598");
extern s32 D_801C859C_h5EB4 asm("D_801C859C");
extern s32 D_801C85A0_h5EB4 asm("D_801C85A0");
void func_801C62AC_h5EB4(u8 *, s32, s32, s32) asm("func_801C62AC");
void func_801C6560_h5EB4(u8 *, s32, s32, s32) asm("func_801C6560");
void func_801C689C_h5EB4(u8 *, s32, s32, s32) asm("func_801C689C");
void func_801C6B58_h5EB4(u8 *, s32, s32, s32) asm("func_801C6B58");
/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C are
 * drawn by their handlers with the object's work area and ctx->+8. */
void func_801C5EB4(Obj_h5EB4 *obj, u8 *ctx, s32 arg2, s32 arg3, s32 arg4) {
    Cmd_h5EB4 *c;
    u8 *work;
    s32 n;
    u8 unused[8];

    c = (Cmd_h5EB4 *)obj->list;
    D_801C8598_h5EB4 = arg3;
    D_801C85A0_h5EB4 = arg2;
    D_801C8594_h5EB4 = obj->h;
    D_801C859C_h5EB4 = arg4;
    work = obj->work;
    n = *(s32 *)c;
    c = (Cmd_h5EB4 *)((s32 *)c + 1);
    for (; n != 0; c++, n--) {
        switch (c->type) {
        case 0x24:
            func_801C62AC_h5EB4(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x2C:
            func_801C6560_h5EB4(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x34:
            func_801C689C_h5EB4(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x3C:
            func_801C6B58_h5EB4(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h5FEC_h5FF4;
extern s32 D_801C85A0_h5FF4 asm("D_801C85A0");
void func_801C5FF4(s32 a0, s32 a1, SV_h5FEC_h5FF4 *a2, u8 *a3, u8 *a4, u8 *a5) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z, uv;
    u8 u, v;
    u16 v2;
    s32 mode = D_801C85A0_h5FF4;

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

typedef struct { s16 vx, vy, vz, pad; } SVec_h62AC;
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
} Tri_h62AC;
typedef struct {
    u16 f0;
    u16 clut;
    u16 f4;
    u16 tpage;
    u8 pad[0x14];
} Cell_h62AC;
extern s32 D_801C8598_h62AC asm("D_801C8598");
extern s32 D_801C859C_h62AC asm("D_801C859C");
void func_801C5FF4_h62AC(s32, s32, SVec_h62AC *, Cell_h62AC *, u8 *, Tri_h62AC *) asm("func_801C5FF4");
/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void func_801C62AC(SVec_h62AC *verts, u16 count, Tri_h62AC *tri, Cell_h62AC *grid) {
    SVec_h62AC v[3];
    u8 unused[0x30];
    s32 ox = D_801C8598_h62AC;
    s32 oz = D_801C859C_h62AC;
    s32 cx, cz;
    Cell_h62AC *cell;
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
        func_801C5FF4_h62AC(cx, cz, &v[0], cell, tri->uv0, tri);
        func_801C5FF4_h62AC(cx, cz, &v[1], cell, tri->uv1, tri);
        func_801C5FF4_h62AC(cx, cz, &v[2], cell, tri->uv2, tri);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

extern s32 D_801C8598_h6560 asm("D_801C8598");
extern s32 D_801C859C_h6560 asm("D_801C859C");
typedef struct { s16 vx, vy, vz, pad; } SVec_h6560;
typedef struct {
    u8 pad0[6];
    u16 a;
    u8 pad8[2];
    u16 b;
    u8 padC[4];
    u16 idx[4];
} Quad_h6560;
extern s32 D_801C8598_h6560 asm("D_801C8598");
extern s32 D_801C859C_h6560 asm("D_801C859C");
void func_801C5FF4_h6560(s32, s32, SVec_h6560 *, u8 *, u8 *, Quad_h6560 *) asm("func_801C5FF4");
/* Draw `count` quads: fetch the four vertices, shift them by the global offsets, find the grid
 * cell of their centre and draw each corner against that cell. */
void func_801C6560(SVec_h6560 *verts, u16 count, Quad_h6560 *q, u8 *grid) {
    SVec_h6560 v[4];
    u8 unused[48];
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    u8 *cell;
    s32 n;

    ox = D_801C8598_h6560;
    oz = D_801C859C_h6560;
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
        func_801C5FF4_h6560(cx, cz, &v[0], cell, (u8 *)q + 4, q);
        func_801C5FF4_h6560(cx, cz, &v[1], cell, (u8 *)q + 8, q);
        func_801C5FF4_h6560(cx, cz, &v[2], cell, (u8 *)q + 0xC, q);
        func_801C5FF4_h6560(cx, cz, &v[3], cell, (u8 *)q + 0xE, q);
        q->a = *(u16 *)(cell + 2);
        q->b = *(u16 *)(cell + 6);
    }
}

/* near-twin of func_801C6884 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_b6;
extern s32 D_801C8598_b715 asm("D_801C8598");
extern s32 D_801C859C_b715 asm("D_801C859C");
void func_801C5FDC_b6_1C5FF4_b715(s32, s32, SVec_b6 *, u8 *, s32 *, s32 *) asm("func_801C5FF4");
/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let func_801C5FF4 fit each vertex to that cell. */
void func_801C689C(SVec_b6 *verts, s32 count, u8 *tri, u8 *grid) {
    s32 ox = D_801C8598_b715;
    s32 oz = D_801C859C_b715;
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
            func_801C5FDC_b6_1C5FF4_b715(cx, cz, &v[0], cell, (s32 *)(tri + 0xC), (s32 *)tri);
            func_801C5FDC_b6_1C5FF4_b715(cx, cz, &v[1], cell, (s32 *)(tri + 0x10), (s32 *)(tri + 4));
            func_801C5FDC_b6_1C5FF4_b715(cx, cz, &v[2], cell, (s32 *)(tri + 0x14), (s32 *)(tri + 8));
            count--;
            *(u16 *)(tri + 0xE) = *(u16 *)(cell + 2);
            *(u16 *)(tri + 0x12) = *(u16 *)(cell + 6);
            tri += 0x1C;
        } while (count != 0);
    }
}

/* near-twin of func_801C6DB0 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_h3;
extern s32 D_801C7DF0_h3_1C8598_b718 asm("D_801C8598");
extern s32 D_801C7DF4_h3_1C859C_b718 asm("D_801C859C");
void func_801C624C_h3_1C5FF4_b718(s32, s32, Vec_h3 *, u8 *, u8 *, u8 *) asm("func_801C5FF4");
/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void func_801C6B58(Vec_h3 *verts, u16 count, u8 *quad, u8 *grid) {
    Vec_h3 v0, v1, v2, v3;
    u8 unused[48];
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    u8 *cell;

    ox = D_801C7DF0_h3_1C8598_b718;
    oz = D_801C7DF4_h3_1C859C_b718;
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
        func_801C624C_h3_1C5FF4_b718(cx, cz, &v0, cell, quad + 0x10, quad);
        func_801C624C_h3_1C5FF4_b718(cx, cz, &v1, cell, quad + 0x14, quad + 4);
        func_801C624C_h3_1C5FF4_b718(cx, cz, &v2, cell, quad + 0x18, quad + 8);
        func_801C624C_h3_1C5FF4_b718(cx, cz, &v3, cell, quad + 0x1A, quad + 0xC);
        n--;
        *(u16 *)(quad + 0x12) = *(u16 *)(cell + 2);
        *(u16 *)(quad + 0x16) = *(u16 *)(cell + 6);
        quad += 0x24;
    }
}

typedef struct { u8 p[8]; s16 h8, hA; } Tk_h6EA0;
extern s16 D_801C85D4_h6EA0 asm("D_801C85D4");
extern s16 D_801C85D6_h6EA0 asm("D_801C85D6");
extern s32 D_801C858C_h6EA0 asm("D_801C858C");
extern s32 D_801C85E4_h6EA0[][21][21] asm("D_801C85E4");
/* Fill a square of the height map around the hit point. */
void func_801C6EA0(Tk_h6EA0 *a) {
    Tk_h6EA0 *t = a;
    s32 n = t->hA;
    s32 i, j, x, y;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            y = D_801C85D4_h6EA0 + i - n / 2;
            x = D_801C85D6_h6EA0 + j - n / 2;
            if (y > 0 && y < 0x14 && x > 0 && x < 0x14) {
                D_801C85E4_h6EA0[D_801C858C_h6EA0][y][x] = t->h8;
            }
        }
    }
}

typedef struct { u8 p[0x12]; s16 h12; u8 p1[8]; s16 h1C; u8 p2[8]; s16 h26; u8 p3[0x5C]; s32 w84, w88, w8C; } Mo_h6F78;
typedef struct { Mo_h6F78 *w0; u8 p[8]; s16 hC; u8 p1[0xC]; u8 b1A; } Ac_h6F78;
extern s16 D_800A1288_h6F78 asm("D_800A1288");
extern Ac_h6F78 *func_800309D0_h6F78(s32) asm("func_800309D0");
extern Ac_h6F78 *D_801C85AC_h6F78 asm("D_801C85AC");
extern void func_800961A4_h6F78(Mo_h6F78 *, s32) asm("func_800961A4");
extern Ac_h6F78 *func_8003099C_h6F78(s32) asm("func_8003099C");
extern s32 D_801C8580_h6F78 asm("D_801C8580");
extern s16 D_801C85D4_h6F78 asm("D_801C85D4");
extern s16 D_801C85D6_h6F78 asm("D_801C85D6");
extern s32 func_8004208C_h6F78(s32, s32, s32) asm("func_8004208C");
extern Mo_h6F78 *func_80041F6C_h6F78(s32) asm("func_80041F6C");
extern Mo_h6F78 *D_801C85B0_h6F78 asm("D_801C85B0");
extern Mo_h6F78 *D_801C85B4_h6F78 asm("D_801C85B4");
extern void func_801C5EB4_h6F78(Mo_h6F78 *, Mo_h6F78 *, s32, s32, s32) asm("func_801C5EB4");
extern s32 D_801C85E4_h6F78[][21][21] asm("D_801C85E4");
extern void func_80029C68_h6F78(void *) asm("func_80029C68");
extern u8 D_801C8550_h6F78[] asm("D_801C8550");
extern void func_8002E5B8_h6F78(void) asm("func_8002E5B8");
extern void func_8009B0D8_h6F78(Mo_h6F78 *, s32, s32) asm("func_8009B0D8");
void func_801C6F78(void) {
    s32 e;
    s32 i, j, k;
    Mo_h6F78 *m;

    D_800A1288_h6F78 = 0;
    for (i = 0; (D_801C85AC_h6F78 = func_800309D0_h6F78(i)) != 0; i++) {
        func_800961A4_h6F78(D_801C85AC_h6F78->w0, 0x200);
    }
    m = (D_801C85AC_h6F78 = func_8003099C_h6F78(0))->w0;
    D_801C8580_h6F78 = 0;
    D_801C85D4_h6F78 = ((m->w84 >> 12) + 0x1400) >> 9;
    D_801C85D6_h6F78 = ((m->w8C >> 12) + 0x1400) >> 9;
    e = 0;
    while ((e = func_8004208C_h6F78(e, 0x13, 0)) != 0) {
        D_801C85B0_h6F78 = func_80041F6C_h6F78(e);
        D_801C85B0_h6F78->h12 = 1;
        D_801C85B0_h6F78->h1C = 100;
    }
    while ((e = func_8004208C_h6F78(e, 0xE, 0x316C646D)) != 0) {
        D_801C85B4_h6F78 = func_80041F6C_h6F78(e);
        D_801C85B4_h6F78->h26 = 100;
        func_801C5EB4_h6F78(D_801C85B4_h6F78, D_801C85B0_h6F78, 1, 0, 0);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 21; j++) {
            for (k = 0; k < 21; k++) {
                D_801C85E4_h6F78[i][j][k] = 0;
            }
        }
    }
    func_80029C68_h6F78(D_801C8550_h6F78);
    func_8002E5B8_h6F78();
    D_801C85AC_h6F78 = func_8003099C_h6F78(0);
    D_801C85AC_h6F78->hC = 0x80;
    func_8009B0D8_h6F78(D_801C85AC_h6F78->w0, 0x80, D_801C85AC_h6F78->b1A);
}

typedef struct { s16 x, y, z, w; } S4_h7164;
typedef struct { u8 p[0x84]; s32 w84, w88, w8C; } Mo_h7164;
typedef struct { Mo_h7164 *w0; } Ac_h7164;
typedef struct { u8 p[0x10]; s16 h10; } Sc1_h7164;
extern s16 D_1F800010_h7164 asm("D_1F800010");
extern s32 D_8007ED6C_h7164 asm("D_8007ED6C");
extern s32 D_801C8580_h7164 asm("D_801C8580");
extern S4_h7164 D_801C8548_h7164 asm("D_801C8548");
extern void SetRotMatrix_h7164(s32) asm("SetRotMatrix");
extern void SetTransMatrix_h7164(s32) asm("SetTransMatrix");
extern s32 D_801C85B0_h7164 asm("D_801C85B0");
extern s32 D_8007EE0C_h7164 asm("D_8007EE0C");
extern void func_800A3FA4_h7164(s32, s32, S4_h7164 *) asm("func_800A3FA4");
extern s32 D_801C85E4_h7164[][21][21] asm("D_801C85E4");
extern s32 D_801C858C_h7164 asm("D_801C858C");
extern s32 D_801C8590_h7164 asm("D_801C8590");
extern s32 D_801C85B4_h7164 asm("D_801C85B4");
extern void func_801C7478_h7164(s32, s32) asm("func_801C7478");
extern s16 D_800A1288_h7164 asm("D_800A1288");
extern Ac_h7164 *func_800309D0_h7164(s32) asm("func_800309D0");
extern Ac_h7164 *D_801C85AC_h7164 asm("D_801C85AC");
void func_801C7164(void) {
    S4_h7164 v = D_801C8548_h7164;
    s32 i, j;

    D_801C8580_h7164 += D_1F800010_h7164;
    SetRotMatrix_h7164(D_8007ED6C_h7164);
    SetTransMatrix_h7164(D_8007ED6C_h7164);
    func_800A3FA4_h7164(D_801C85B0_h7164, D_8007EE0C_h7164, &v);
    if (D_1F800010_h7164 != 0) {
        for (i = 1; i < 20; i++) {
            for (j = 1; j < 20; j++) {
                s32 t = D_801C85E4_h7164[D_801C858C_h7164][i - 1][j];
                t += D_801C85E4_h7164[D_801C858C_h7164][i + 1][j];
                t += D_801C85E4_h7164[D_801C858C_h7164][i][j - 1];
                t += D_801C85E4_h7164[D_801C858C_h7164][i][j + 1];
                t >>= 1;
                t -= D_801C85E4_h7164[D_801C8590_h7164][i][j];
                t -= t >> 4;
                D_801C85E4_h7164[D_801C8590_h7164][i][j] = t;
            }
        }
        if (D_801C858C_h7164 == 0) {
            D_801C8590_h7164 = 0;
            D_801C858C_h7164 = 1;
        } else {
            D_801C858C_h7164 = 0;
            D_801C8590_h7164 = 1;
        }
    }
    func_801C7478_h7164(D_801C85B4_h7164, D_8007EE0C_h7164);
    if (D_800A1288_h7164 == 0) {
        for (i = 0;; i++) {
            Ac_h7164 *a = func_800309D0_h7164(i);
            Mo_h7164 *m;
            s32 x, z;
            D_801C85AC_h7164 = a;
            if (a == 0) {
                break;
            }
            m = a->w0;
            x = ((m->w84 >> 12) + 0x1400) >> 9;
            z = ((m->w8C >> 12) + 0x1400) >> 9;
            m->w88 = D_801C85E4_h7164[D_801C858C_h7164][x][z] << 12;
        }
    }
}

typedef struct { u8 pad[0x88]; s32 x88; } S7408_h7408;
extern S7408_h7408 **D_801C85AC_h7408 asm("D_801C85AC");
extern s16 *D_801C85B0_h7408 asm("D_801C85B0");
extern u8 D_801C8550_h7408[] asm("D_801C8550");
extern S7408_h7408 **func_800309D0_h7408() asm("func_800309D0");
extern void func_80096190_h7408() asm("func_80096190");
extern void func_80029C94_h7408() asm("func_80029C94");
void func_801C7408(void) {
    s32 i = 0;
    S7408_h7408 *q;
    D_801C85B0_h7408[9] = 0;
    while ((D_801C85AC_h7408 = func_800309D0_h7408(i)) != 0) {
        i++;
        q = *D_801C85AC_h7408;
        q->x88 = 0;
        func_80096190_h7408(q, 0x200);
    }
    func_80029C94_h7408(D_801C8550_h7408);
}

typedef struct { u16 type; u16 arg; s32 data; } Cmd_p;
typedef struct {
    s32 *list;
    u8 *work;
} Obj_p;
extern u8 D_8006B30C_p asm("D_8006B30C");
void func_801C75CC_p(u8 *, s32, s32, s32) asm("func_801C75CC");
void func_801C7924_p(u8 *, s32, s32, s32) asm("func_801C7924");
void func_801C7D90_p(u8 *, s32, s32, s32) asm("func_801C7D90");
void func_801C80D4_p(u8 *, s32, s32, s32) asm("func_801C80D4");

/* Run an object's command list (a count, then 8-byte commands): types 0x34 and 0x3C go to one
 * pair of handlers or the other depending on D_8006B30C. */
void func_801C7478(Obj_p *obj, s32 arg1) {
    Cmd_p *c;
    u8 *work;
    s32 n;
    u8 unused[8];

    c = (Cmd_p *)obj->list;
    work = obj->work;
    if (D_8006B30C_p != 0) {
        n = *(s32 *)c;
        c = (Cmd_p *)((s32 *)c + 1);
        for (; n != 0; c++, n--) {
            switch (c->type) {
            case 0x34:
                func_801C75CC_p(work, c->arg, c->data, arg1);
                break;
            case 0x3C:
                func_801C7924_p(work, c->arg, c->data, arg1);
                break;
            }
        }
    } else {
        n = *(s32 *)c;
        c = (Cmd_p *)((s32 *)c + 1);
        for (; n != 0; c++, n--) {
            switch (c->type) {
            case 0x34:
                func_801C7D90_p(work, c->arg, c->data, arg1);
                break;
            case 0x3C:
                func_801C80D4_p(work, c->arg, c->data, arg1);
                break;
            }
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h75CC;
typedef struct { s32 vx, vy, vz, pad; } VV_h75CC;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h75CC;
typedef struct { u8 r, g, b, cd; } Co_h75CC;
typedef struct { u32 addr : 24; u32 len : 8; } Tag_h75CC;
typedef struct { u32 tag; Co_h75CC c0; s16 x0, y0; u32 uv0; Co_h75CC c1; s16 x1, y1; u32 uv1; Co_h75CC c2; s16 x2, y2; u16 uv2, pad; } Gt3_h75CC;
typedef struct { Co_h75CC c0, c1, c2; u32 uv0, uv1; u16 uv2, i2, i0, i1; } Face_h75CC;
typedef struct { u16 y, pad; } Ht_h75CC;
typedef struct { s16 vx, vy; } Dv_h75CC;
typedef struct { u8 pad[0x320]; u32 ot[1]; } Ot_h75CC;
extern Gt3_h75CC *D_1F800014_h75CC asm("D_1F800014");
extern s32 D_800A1204_h75CC asm("D_800A1204");
extern s32 D_801C8590_h75CC asm("D_801C8590");
extern Ht_h75CC D_801C85E4_h75CC[][21][21] asm("D_801C85E4");
void DpqColor_h75CC(Co_h75CC *, s32, Co_h75CC *) asm("DpqColor");
void AddPrim_h75CC(void *, void *) asm("AddPrim");
#define gte_ldv0_h75CC(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h75CC() __asm__ volatile ("nop; nop; rtps")
#define gte_stdp_h75CC(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_nclip_h75CC() __asm__ volatile ("nop; nop; nclip")
#define gte_avsz3_h75CC() __asm__ volatile ("nop; nop; avsz3")
#define gte_stopz_h75CC(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stotz_h75CC(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_h75CC(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define HT_h75CC(v) v.vy = D_801C85E4_h75CC[D_801C8590_h75CC][(v.vx + 0x1400) >> 9][(v.vz + 0x1400) >> 9].y
/* Draw gouraud textured triangles whose vertices follow the animated height field. */
void func_801C75CC(SV_h75CC *verts, u16 count, Face_h75CC *f, u32 *ot) {
    s32 unused[2];
    SV_h75CC v0, v1, v2;
    s32 unused2[12];
    s32 d[6];
    Gt3_h75CC *p = D_1F800014_h75CC;
    s32 n = count;

    while (n != 0) {
        v0 = verts[f->i0];
        v1 = verts[f->i1];
        v2 = verts[f->i2];
        HT_h75CC(v0);
        HT_h75CC(v1);
        HT_h75CC(v2);
        gte_ldv0_h75CC(&v0);
        gte_rtps_h75CC();
        gte_stdp_h75CC(&d[0]);
        gte_ldv0_h75CC(&v1);
        gte_rtps_h75CC();
        gte_stdp_h75CC(&d[1]);
        gte_ldv0_h75CC(&v2);
        gte_rtps_h75CC();
        gte_stdp_h75CC(&d[2]);
        gte_nclip_h75CC();
        gte_stopz_h75CC(&d[3]);
        if (d[3] > 0) {
            gte_stsxy3_gt3_h75CC(p);
            gte_avsz3_h75CC();
            ((u8 *)p)[3] = 7;
            gte_stotz_h75CC(&d[3]);
            d[3] >>= D_800A1204_h75CC;
            if ((d[3] >> (14 - D_800A1204_h75CC)) == 0) {
                u32 *q;

                *(u32 *)&p->uv0 = *(u32 *)&f->uv0;
                *(u32 *)&p->uv1 = *(u32 *)&f->uv1;
                p->uv2 = f->uv2;
                DpqColor_h75CC(&f->c0, d[0], &p->c0);
                DpqColor_h75CC(&f->c1, d[1], &p->c1);
                DpqColor_h75CC(&f->c2, d[2], &p->c2);
                ((u8 *)p)[3] = 9;
                p->c0.cd = 0x34;
                q = &ot[d[3]];
                AddPrim_h75CC(q + 200, p);
                p++;
            }
        }
        n--;
        f++;
    }
    D_1F800014_h75CC = p;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h7924;
typedef struct { s32 vx, vy, vz, pad; } VV_h7924;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h7924;
typedef struct { u8 r, g, b, cd; } Co_h7924;
typedef struct { u32 addr : 24; u32 len : 8; } Tag_h7924;
typedef struct { u32 tag; Co_h7924 c0; s16 x0, y0; u32 uv0; Co_h7924 c1; s16 x1, y1; u32 uv1; Co_h7924 c2; s16 x2, y2; u16 uv2, pad; } Gt3_h7924;
typedef struct { Co_h7924 c0, c1, c2; u32 uv0, uv1; u16 uv2, i2, i0, i1; } Face_h7924;
typedef struct { u16 y, pad; } Ht_h7924;
extern s32 D_800A1204_h7924 asm("D_800A1204");
extern s32 D_801C8590_h7924 asm("D_801C8590");
extern Ht_h7924 D_801C85E4_h7924[][21][21] asm("D_801C85E4");
void DpqColor_h7924(Co_h7924 *, s32, Co_h7924 *) asm("DpqColor");
void AddPrim_h7924(void *, void *) asm("AddPrim");
#define gte_ldv0_h7924(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h7924() __asm__ volatile ("nop; nop; rtps")
#define gte_stdp_h7924(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_nclip_h7924() __asm__ volatile ("nop; nop; nclip")
#define gte_avsz3_h7924() __asm__ volatile ("nop; nop; avsz3")
#define gte_stopz_h7924(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stotz_h7924(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_h7924(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define HT_h7924(v) v.vy = D_801C85E4_h7924[D_801C8590_h7924][(v.vx + 0x1400) >> 9][(v.vz + 0x1400) >> 9].y
typedef struct { u32 tag; Co_h7924 c0; s16 x0, y0; u32 uv0; Co_h7924 c1; s16 x1, y1; u32 uv1; Co_h7924 c2; s16 x2, y2; u16 uv2, p2; Co_h7924 c3; s16 x3, y3; u16 uv3, p3; } Gt4_h7924;
typedef struct { Co_h7924 c0, c1, c2, c3; u32 uv0, uv1; u16 uv2, uv3, i0, i1, i2, i3; } Face4_h7924;
#define gte_stsxy_h7924(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stflg_h7924(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
extern Gt4_h7924 *D_1F800014_h7924 asm("D_1F800014");
/* Draw gouraud textured quads whose vertices follow the animated height field. */
void func_801C7924(SV_h7924 *verts, u16 count, Face4_h7924 *f, u32 *ot) {
    SV_h7924 v0, v1, v2, v3;
    s32 unused2[12];
    s32 flag, d0, d1, d2, otz, d3, u1, u2;
    s32 *a, *b;
    Gt4_h7924 *p = D_1F800014_h7924;
    u32 *q;
    s32 n = count;

    while (n != 0) {
        v0 = verts[f->i0];
        v1 = verts[f->i1];
        v2 = verts[f->i2];
        v3 = verts[f->i3];
        HT_h7924(v0);
        HT_h7924(v1);
        HT_h7924(v2);
        HT_h7924(v3);
        gte_ldv0_h7924(&v0);
        gte_rtps_h7924();
        gte_stflg_h7924(&flag);
        if (flag & 0x80000000) {
            goto next;
        }
        gte_stdp_h7924(&d0);
        gte_ldv0_h7924(&v1);
        gte_rtps_h7924();
        gte_stflg_h7924(&flag);
        if (flag & 0x80000000) {
            goto next;
        }
        gte_stdp_h7924(&d1);
        gte_ldv0_h7924(&v2);
        gte_rtps_h7924();
        gte_stflg_h7924(&flag);
        if (flag & 0x80000000) {
            goto next;
        }
        gte_stdp_h7924(&d2);
        *(u32 *)&p->uv0 = *(u32 *)&f->uv0;
        *(u32 *)&p->uv1 = *(u32 *)&f->uv1;
        gte_stsxy3_gt3_h7924(p);
        gte_avsz3_h7924();
        *(u16 *)&p->uv2 = *(u16 *)&f->uv2;
        *(u16 *)&p->uv3 = *(u16 *)&f->uv3;
        ((u8 *)p)[3] = 9;
        gte_stotz_h7924(&otz);
        otz >>= D_800A1204_h7924;
        if ((otz >> (14 - D_800A1204_h7924)) == 0) {
                gte_ldv0_h7924(&v3);
                gte_rtps_h7924();
                gte_stdp_h7924(&d3);
                gte_stsxy_h7924(&p->x3);
                *(u32 *)&p->uv0 = *(u32 *)&f->uv0;
                *(u32 *)&p->uv1 = *(u32 *)&f->uv1;
                *(u32 *)&p->uv2 = *(u32 *)&f->uv2;
                DpqColor_h7924(&f->c0, d0, &p->c0);
                DpqColor_h7924(&f->c1, d1, &p->c1);
                DpqColor_h7924(&f->c2, d2, &p->c2);
                DpqColor_h7924(&f->c3, d3, &p->c3);
                ((u8 *)p)[3] = 12;
                p->c0.cd = 0x3C;
                q = &ot[otz];
                AddPrim_h7924(q + 200, p);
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
    D_1F800014_h7924 = p;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h7D90;
typedef struct { s32 vx, vy, vz, pad; } VV_h7D90;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h7D90;
typedef struct { u8 r, g, b, cd; } Co_h7D90;
typedef struct { u32 addr : 24; u32 len : 8; } Tag_h7D90;
typedef struct { u32 tag; Co_h7D90 c0; s16 x0, y0; u32 uv0; Co_h7D90 c1; s16 x1, y1; u32 uv1; Co_h7D90 c2; s16 x2, y2; u16 uv2, pad; } Gt3_h7D90;
typedef struct { Co_h7D90 c0, c1, c2; u32 uv0, uv1; u16 uv2, i2, i0, i1; } Face_h7D90;
typedef struct { u16 y, pad; } Ht_h7D90;
typedef struct { s16 vx, vy; } Dv_h7D90;
typedef struct { u8 pad[0x320]; u32 ot[1]; } Ot_h7D90;
extern Gt3_h7D90 *D_1F800014_h7D90 asm("D_1F800014");
extern s32 D_800A1204_h7D90 asm("D_800A1204");
extern s32 D_801C8590_h7D90 asm("D_801C8590");
extern Ht_h7D90 D_801C85E4_h7D90[][21][21] asm("D_801C85E4");
void DpqColor_h7D90(Co_h7D90 *, s32, Co_h7D90 *) asm("DpqColor");
void AddPrim_h7D90(void *, void *) asm("AddPrim");
#define gte_ldv0_h7D90(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h7D90() __asm__ volatile ("nop; nop; rtps")
#define gte_stdp_h7D90(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_nclip_h7D90() __asm__ volatile ("nop; nop; nclip")
#define gte_avsz3_h7D90() __asm__ volatile ("nop; nop; avsz3")
#define gte_stopz_h7D90(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stotz_h7D90(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_h7D90(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define HT_h7D90(v) v.vy = D_801C85E4_h7D90[D_801C8590_h7D90][(v.vx + 0x1400) >> 9][(v.vz + 0x1400) >> 9].y
/* Draw gouraud textured triangles whose vertices follow the animated height field. */
void func_801C7D90(SV_h7D90 *verts, u16 count, Face_h7D90 *f, u32 *ot) {
    s32 unused[2];
    SV_h7D90 v0, v1, v2;
    s32 unused2[12];
    s32 d[6];
    Gt3_h7D90 *p = D_1F800014_h7D90;
    s32 n = count;

    while (n != 0) {
        v0 = verts[f->i0];
        v1 = verts[f->i1];
        v2 = verts[f->i2];
        HT_h7D90(v0);
        HT_h7D90(v1);
        HT_h7D90(v2);
        gte_ldv0_h7D90(&v0);
        gte_rtps_h7D90();
        gte_stdp_h7D90(&d[0]);
        gte_ldv0_h7D90(&v1);
        gte_rtps_h7D90();
        gte_stdp_h7D90(&d[1]);
        gte_ldv0_h7D90(&v2);
        gte_rtps_h7D90();
        gte_stdp_h7D90(&d[2]);
        gte_nclip_h7D90();
        gte_stopz_h7D90(&d[3]);
        if (d[3] > 0) {
            gte_stsxy3_gt3_h7D90(p);
            gte_avsz3_h7D90();
            ((u8 *)p)[3] = 7;
            gte_stotz_h7D90(&d[3]);
            d[3] >>= D_800A1204_h7D90;
            if ((d[3] >> (14 - D_800A1204_h7D90)) == 0) {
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
                AddPrim_h7D90(q + 200, p);
                p++;
            }
        }
        n--;
        f++;
    }
    D_1F800014_h7D90 = p;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h80D4;
typedef struct { s32 vx, vy, vz, pad; } VV_h80D4;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h80D4;
typedef struct { u8 r, g, b, cd; } Co_h80D4;
typedef struct { u32 addr : 24; u32 len : 8; } Tag_h80D4;
typedef struct { u32 tag; Co_h80D4 c0; s16 x0, y0; u32 uv0; Co_h80D4 c1; s16 x1, y1; u32 uv1; Co_h80D4 c2; s16 x2, y2; u16 uv2, pad; } Gt3_h80D4;
typedef struct { Co_h80D4 c0, c1, c2; u32 uv0, uv1; u16 uv2, i2, i0, i1; } Face_h80D4;
typedef struct { u16 y, pad; } Ht_h80D4;
extern s32 D_800A1204_h80D4 asm("D_800A1204");
extern s32 D_801C8590_h80D4 asm("D_801C8590");
extern Ht_h80D4 D_801C85E4_h80D4[][21][21] asm("D_801C85E4");
void DpqColor_h80D4(Co_h80D4 *, s32, Co_h80D4 *) asm("DpqColor");
void AddPrim_h80D4(void *, void *) asm("AddPrim");
#define gte_ldv0_h80D4(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h80D4() __asm__ volatile ("nop; nop; rtps")
#define gte_stdp_h80D4(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_nclip_h80D4() __asm__ volatile ("nop; nop; nclip")
#define gte_avsz3_h80D4() __asm__ volatile ("nop; nop; avsz3")
#define gte_stopz_h80D4(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stotz_h80D4(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_h80D4(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define HT_h80D4(v) v.vy = D_801C85E4_h80D4[D_801C8590_h80D4][(v.vx + 0x1400) >> 9][(v.vz + 0x1400) >> 9].y
typedef struct { u32 tag; Co_h80D4 c0; s16 x0, y0; u32 uv0; Co_h80D4 c1; s16 x1, y1; u32 uv1; Co_h80D4 c2; s16 x2, y2; u16 uv2, p2; Co_h80D4 c3; s16 x3, y3; u16 uv3, p3; } Gt4_h80D4;
typedef struct { Co_h80D4 c0, c1, c2, c3; u32 uv0, uv1; u16 uv2, uv3, i0, i1, i2, i3; } Face4_h80D4;
#define gte_stsxy_h80D4(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stflg_h80D4(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
extern Gt4_h80D4 *D_1F800014_h80D4 asm("D_1F800014");
/* Draw gouraud textured quads whose vertices follow the animated height field. */
void func_801C80D4(SV_h80D4 *verts, u16 count, Face4_h80D4 *f, u32 *ot) {
    SV_h80D4 v0, v1, v2, v3;
    s32 unused2[12];
    s32 d[8];
    Gt4_h80D4 *p = D_1F800014_h80D4;
    u32 *q;
    s32 n = count;

    while (n != 0) {
        v0 = verts[f->i0];
        v1 = verts[f->i1];
        v2 = verts[f->i2];
        v3 = verts[f->i3];
        HT_h80D4(v0);
        HT_h80D4(v1);
        HT_h80D4(v2);
        HT_h80D4(v3);
        gte_ldv0_h80D4(&v0);
        gte_rtps_h80D4();
        gte_stflg_h80D4(&d[0]);
        if (d[0] & 0x80000000) {
            goto next;
        }
        gte_stdp_h80D4(&d[1]);
        gte_ldv0_h80D4(&v1);
        gte_rtps_h80D4();
        gte_stflg_h80D4(&d[0]);
        if (d[0] & 0x80000000) {
            goto next;
        }
        gte_stdp_h80D4(&d[2]);
        gte_ldv0_h80D4(&v2);
        gte_rtps_h80D4();
        gte_stflg_h80D4(&d[0]);
        if (d[0] & 0x80000000) {
            goto next;
        }
        gte_stdp_h80D4(&d[3]);
        *(u32 *)&p->uv0 = *(u32 *)&f->uv0;
        *(u32 *)&p->uv1 = *(u32 *)&f->uv1;
        gte_stsxy3_gt3_h80D4(p);
        gte_avsz3_h80D4();
        *(u16 *)&p->uv2 = *(u16 *)&f->uv2;
        *(u16 *)&p->uv3 = *(u16 *)&f->uv3;
        ((u8 *)p)[3] = 9;
        gte_stotz_h80D4(&d[4]);
        d[4] >>= D_800A1204_h80D4;
        if ((d[4] >> (14 - D_800A1204_h80D4)) == 0) {
                gte_ldv0_h80D4(&v3);
                gte_rtps_h80D4();
                gte_stdp_h80D4(&d[5]);
                gte_stsxy_h80D4(&p->x3);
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
                AddPrim_h80D4(q + 200, p);
                p++;
        }
next:
        n--;
        f++;
    }
    D_1F800014_h80D4 = p;
}
