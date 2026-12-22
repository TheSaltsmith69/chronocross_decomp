#include "common.h"

INCLUDE_ASM("asm/ov_eff_42hevi/nonmatchings/42hevi_801C5E04", func_801C5E04);

typedef struct { u16 type; u16 arg; s32 data; } Cmd_h610C;
typedef struct {
    s32 *list;
    u8 *work;
    u8 pad[0x1E];
    u16 h;
} Obj_h610C;
extern u16 D_801C7DEC_h610C asm("D_801C7DEC");
extern s32 D_801C7DF0_h610C asm("D_801C7DF0");
extern s32 D_801C7DF4_h610C asm("D_801C7DF4");
extern s32 D_801C7DF8_h610C asm("D_801C7DF8");
void func_801C6504_h610C(u8 *, s32, s32, s32) asm("func_801C6504");
void func_801C67B8_h610C(u8 *, s32, s32, s32) asm("func_801C67B8");
void func_801C6AF4_h610C(u8 *, s32, s32, s32) asm("func_801C6AF4");
void func_801C6DB0_h610C(u8 *, s32, s32, s32) asm("func_801C6DB0");
/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C are
 * drawn by their handlers with the object's work area and ctx->+8. */
void func_801C610C(Obj_h610C *obj, u8 *ctx, s32 arg2, s32 arg3, s32 arg4) {
    Cmd_h610C *c;
    u8 *work;
    s32 n;
    u8 unused[8];

    c = (Cmd_h610C *)obj->list;
    D_801C7DF0_h610C = arg3;
    D_801C7DF8_h610C = arg2;
    D_801C7DEC_h610C = obj->h;
    D_801C7DF4_h610C = arg4;
    work = obj->work;
    n = *(s32 *)c;
    c = (Cmd_h610C *)((s32 *)c + 1);
    for (; n != 0; c++, n--) {
        switch (c->type) {
        case 0x24:
            func_801C6504_h610C(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x2C:
            func_801C67B8_h610C(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x34:
            func_801C6AF4_h610C(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x3C:
            func_801C6DB0_h610C(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h5FEC_h624C;
extern s32 D_801C7DF8_h624C asm("D_801C7DF8");
void func_801C624C(s32 a0, s32 a1, SV_h5FEC_h624C *a2, u8 *a3, u8 *a4, u8 *a5) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z, uv;
    u8 u, v;
    u16 v2;
    s32 mode = D_801C7DF8_h624C;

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

typedef struct { s16 vx, vy, vz, pad; } SVec_h6504;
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
} Tri_h6504;
typedef struct {
    u16 f0;
    u16 clut;
    u16 f4;
    u16 tpage;
    u8 pad[0x14];
} Cell_h6504;
extern s32 D_801C7DF0_h6504 asm("D_801C7DF0");
extern s32 D_801C7DF4_h6504 asm("D_801C7DF4");
void func_801C624C_h6504(s32, s32, SVec_h6504 *, Cell_h6504 *, u8 *, Tri_h6504 *) asm("func_801C624C");
/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void func_801C6504(SVec_h6504 *verts, u16 count, Tri_h6504 *tri, Cell_h6504 *grid) {
    SVec_h6504 v[3];
    u8 unused[0x30];
    s32 ox = D_801C7DF0_h6504;
    s32 oz = D_801C7DF4_h6504;
    s32 cx, cz;
    Cell_h6504 *cell;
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
        func_801C624C_h6504(cx, cz, &v[0], cell, tri->uv0, tri);
        func_801C624C_h6504(cx, cz, &v[1], cell, tri->uv1, tri);
        func_801C624C_h6504(cx, cz, &v[2], cell, tri->uv2, tri);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

extern s32 D_801C7DF0_h67B8 asm("D_801C7DF0");
extern s32 D_801C7DF4_h67B8 asm("D_801C7DF4");
typedef struct { s16 vx, vy, vz, pad; } SVec_h67B8;
typedef struct {
    u8 pad0[6];
    u16 a;
    u8 pad8[2];
    u16 b;
    u8 padC[4];
    u16 idx[4];
} Quad_h67B8;
extern s32 D_801C7DF0_h67B8 asm("D_801C7DF0");
extern s32 D_801C7DF4_h67B8 asm("D_801C7DF4");
void func_801C624C_h67B8(s32, s32, SVec_h67B8 *, u8 *, u8 *, Quad_h67B8 *) asm("func_801C624C");
/* Draw `count` quads: fetch the four vertices, shift them by the global offsets, find the grid
 * cell of their centre and draw each corner against that cell. */
void func_801C67B8(SVec_h67B8 *verts, u16 count, Quad_h67B8 *q, u8 *grid) {
    SVec_h67B8 v[4];
    u8 unused[48];
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    u8 *cell;
    s32 n;

    ox = D_801C7DF0_h67B8;
    oz = D_801C7DF4_h67B8;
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
        func_801C624C_h67B8(cx, cz, &v[0], cell, (u8 *)q + 4, q);
        func_801C624C_h67B8(cx, cz, &v[1], cell, (u8 *)q + 8, q);
        func_801C624C_h67B8(cx, cz, &v[2], cell, (u8 *)q + 0xC, q);
        func_801C624C_h67B8(cx, cz, &v[3], cell, (u8 *)q + 0xE, q);
        q->a = *(u16 *)(cell + 2);
        q->b = *(u16 *)(cell + 6);
    }
}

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

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h7C38;
typedef struct { Kz_h7C38 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h7C38;
typedef struct { s16 x, y, z, w; } Sv_h7C38;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h7C38;
typedef struct { u8 p[0x12]; u16 h12; } Q_h7C38;
extern u8 D_801C7D68_h7C38[] asm("D_801C7D68");
extern Q_h7C38 *D_801C7DE0_h7C38 asm("D_801C7DE0");
extern void func_80029C94_h7C38(void *) asm("func_80029C94");
extern void func_8002C9C0_h7C38(void *) asm("func_8002C9C0");
extern void func_801C734C_h7C38() asm("func_801C734C");
extern void func_80031AC0_h7C38(Mt_h7C38 *, s32, s32) asm("func_80031AC0");
extern Ac_h7C38 *func_800309D0_h7C38(s32) asm("func_800309D0");
void func_801C7C38(void) {
    Mt_h7C38 b;
    Mt_h7C38 a;
    Sv_h7C38 s;
    Sv_h7C38 v;
    s32 i;
    Ac_h7C38 *ac;
    Kz_h7C38 *k;

    func_80029C94_h7C38(D_801C7D68_h7C38);
    D_801C7DE0_h7C38->h12 &= 0xFFFE;
    func_8002C9C0_h7C38(func_801C734C_h7C38);
    func_80031AC0_h7C38(&a, 3, 0);
    func_80031AC0_h7C38(&b, 4, 0);
    s.x = 0;
    s.y = 0;
    s.z = 0;
    v.x = b.t[0];
    v.y = b.t[1];
    v.z = b.t[2];
    i = 0;
    while ((ac = func_800309D0_h7C38(i++)) != 0) {
        k = ac->m;
        k->hAE = 0x1000;
        k->x84 = ac->h4 << 12;
        k->y84 = ac->h6 << 12;
        k->z84 = ac->h8 << 12;
        k->h7E |= 0x200;
    }
}
