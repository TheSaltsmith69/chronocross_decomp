#include "common.h"

typedef struct { u8 p[4]; u16 h4; u8 p1[2]; s16 h8, hA, hC, hE, h10, h12, h14, h16, h18; } Ms_h5E04;
typedef struct { u8 p[0x7E]; u16 h7E; u8 p0[4]; s32 w84, w88, w8C; u8 p1[0x14]; s16 hA4, hA6, hA8, hAA, hAC, hAE; } Mo_h5E04;
typedef struct { Mo_h5E04 *w0; s16 h4, h6, h8, hA; } Ob_h5E04;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } Mx_h5E04;
typedef struct { s16 x, y, z, w; } Sv_h5E04;
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE; Ob_h5E04 *w10; } Tk_h5E04;
typedef struct { s32 w0, w4, w8; u8 p[0x10]; s32 w1C; } Ps_h5E04;
typedef struct { u8 p[0x30]; s16 h30, h32, h34, h36, h38, h3A, h3C, h3E, h40, h42, h44, h46, h48, h4A, h4C; } Bx_h5E04;
extern Ob_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C79FC_h5E04(Tk_h5E04 *) asm("func_801C79FC");
extern void func_80031AC0_h5E04(Mx_h5E04 *, s32, s32) asm("func_80031AC0");
extern s32 func_80041F0C_h5E04(s32, s32) asm("func_80041F0C");
extern void *func_80041F6C_h5E04(s32) asm("func_80041F6C");
extern Ps_h5E04 *func_8003B2B0_h5E04(void *) asm("func_8003B2B0");
extern void func_801C70F8_h5E04(s32, s32, s32) asm("func_801C70F8");
extern void func_801C73AC_h5E04(void) asm("func_801C73AC");
extern void func_801C7500_h5E04(void) asm("func_801C7500");
extern void func_801C7C38_h5E04(void) asm("func_801C7C38");
extern s32 func_8002CEB4_h5E04(s32, Ms_h5E04 *) asm("func_8002CEB4");
s32 func_801C5E04(s32 msg, Ms_h5E04 *a) {
    Ms_h5E04 *m = a;
    s32 res;
    Mx_h5E04 e, e2;
    Sv_h5E04 v, w;
    Ob_h5E04 *o, *o2;
    Mo_h5E04 *q, *q2;
    Tk_h5E04 *t;
    s32 i, j, n;
    Ps_h5E04 *s;
    Bx_h5E04 *b;

    switch (msg) {
    case 0x103:
        i = 0;
        while ((o = func_800309D0_h5E04(i++)) != 0) {
            t = func_8003C630_h5E04(0x14, func_801C79FC_h5E04);
            t->h0 = 0;
            t->h2 = m->h4;
            t->w10 = o;
            q = o->w0;
            q->h7E |= 0x200;
            t->h4 = q->hAE;
            t->h6 = 0x1000;
            t->h8 = q->w84 >> 12;
            t->hA = q->w88 >> 12;
            t->hC = q->w8C >> 12;
            func_801C79FC_h5E04(t);
        }
        break;
    case 0x102:
        func_80031AC0_h5E04(&e2, 3, 0);
        func_80031AC0_h5E04(&e, 4, 0);
        v.x = 0;
        v.y = 0;
        v.z = 0;
        w.x = e.t[0];
        w.y = e.t[1];
        w.z = e.t[2];
        j = 0;
        while ((o2 = func_800309D0_h5E04(j++)) != 0) {
            q2 = o2->w0;
            q2->hA6 = 0xC00;
            q2->hAE = 0x1000;
            q2->w84 = o2->h4 << 12;
            q2->w88 = o2->h6 << 12;
            q2->w8C = o2->h8 << 12;
            q2->h7E |= 0x200;
        }
        break;
    case 0x101:
        break;
    case 0x100:
        n = func_80041F0C_h5E04(0xA, 0x30616E61);
        if (n != 0) {
            s = func_8003B2B0_h5E04(func_80041F6C_h5E04(n));
            b = func_80041F6C_h5E04(s->w1C);
            s->w0 += ((b->h30 - b->h38) / 2) << 16;
            s->w8 -= ((b->h44 - b->h4C) / 2) << 16;
            s->w0 &= 0xFC000000;
            s->w8 &= 0xFC000000;
            func_801C70F8_h5E04(0x61766832, s->w0 >> 16, s->w8 >> 16);
            func_801C70F8_h5E04(0x62766832, s->w0 >> 16, s->w8 >> 16);
            func_801C70F8_h5E04(0x63766832, s->w0 >> 16, s->w8 >> 16);
        }
        break;
    case 0:
        func_801C73AC_h5E04();
        break;
    case 1:
        func_801C7500_h5E04();
        break;
    case 2:
        func_801C7C38_h5E04();
        res = func_8002CEB4_h5E04(2, a);
        break;
    default:
        res = func_8002CEB4_h5E04(msg, a);
        break;
    }
    return res;
}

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

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_h7180;
typedef struct { s16 x, y, z, w; } Sv_h7180;
typedef struct { s32 x, y, z, w; } V4_h7180;
typedef struct { u8 p[0x14]; s32 w14; } Oa_h7180;
typedef struct { s32 w0, w4, w8; Oa_h7180 *wC; u8 p[0x42]; s16 h52; } Ob_h7180;
typedef struct { u8 b0, b1, b2, b3; } Op_h7180;
typedef struct { s32 w0; Sv_h7180 *w4; u8 p[0xC]; u16 h14; } Ms_h7180;
extern Op_h7180 *func_80030814_h7180(s32, s32) asm("func_80030814");
extern Kz_h7180 *func_80031AC0_h7180(void *, s32, s32) asm("func_80031AC0");
extern Ms_h7180 *D_801C7DE4_h7180 asm("D_801C7DE4");
extern void Square0_h7180(V4_h7180 *, V4_h7180 *) asm("Square0");
extern s32 SquareRoot0_h7180(s32) asm("SquareRoot0");
void func_801C7180(Ob_h7180 *o) {
    u8 buf[0x20];
    Sv_h7180 v;
    V4_h7180 a, b;
    Op_h7180 *p;
    Kz_h7180 *k;
    Ms_h7180 *m;
    Sv_h7180 *s;
    s32 i, d;
    u16 r;

    p = func_80030814_h7180(o->wC->w14, 0x39);
    if (p != 0) {
        k = func_80031AC0_h7180(buf, p->b2, p->b3);
        if (k != 0) {
            k->h7E &= ~0x200;
            k->x84 = o->w0 >> 4;
            k->y84 = o->w4 >> 4;
            k->z84 = o->w8 >> 4;
            k->hAE = o->h52;
        }
        v.x = o->w0 >> 16;
        v.y = o->w4 >> 16;
        v.z = o->w8 >> 16;
        r = *(s16 *)((u8 *)k + 0x1F6) / 6;
        m = D_801C7DE4_h7180;
        if (r > 0x800) {
            r = 0x800;
        }
        for (i = 0; i != m->h14; i++) {
            s = &m->w4[i];
            a.x = s->x - v.x;
            a.z = s->z - v.z;
            Square0_h7180(&a, &b);
            d = r - SquareRoot0_h7180(b.x + b.z);
            if (d > 0) {
                d = v.y * d / r;
                if (s->y < d) {
                    s->y = d;
                }
            }
        }
    }
}

s32 func_80043B30_b91() asm("func_80043B30");
extern u8 *D_801C7DFC_b91 asm("D_801C7DFC");

void func_801C734C(u8 *arg0) {
    func_80043B30_b91();
    *(u16 *)(arg0 + 0x68) = (u16) *(u16 *)(D_801C7DFC_b91 + 0x68);
    *(u16 *)(arg0 + 0x6A) = (u16) *(u16 *)(D_801C7DFC_b91 + 0x6A);
    *(u16 *)(arg0 + 0x6C) = (u16) *(u16 *)(D_801C7DFC_b91 + 0x6C);
    *(s32 *)(arg0 + 0x74) = (s32) *(s32 *)(D_801C7DFC_b91 + 0x74);
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_h73AC;
typedef struct { Kz_h73AC *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h73AC;
typedef struct { s32 w0, w4, w8; } El_h73AC;
typedef struct { u8 p[0x12]; u16 h12; s32 w14; } Tg_h73AC;
typedef struct { s16 h0, h2; u16 h4, h6; } Op_h73AC;
extern El_h73AC *func_80041F0C_h73AC(s32, s32) asm("func_80041F0C");
extern Tg_h73AC *func_80041F6C_h73AC(El_h73AC *) asm("func_80041F6C");
extern s32 D_801C7D68_h73AC[] asm("D_801C7D68");
extern void func_80029C68_h73AC(void *) asm("func_80029C68");
extern void func_8002E5B8_h73AC() asm("func_8002E5B8");
extern void func_801C70F8_h73AC(s32, s32, s32) asm("func_801C70F8");
extern Tg_h73AC *D_801C7DE4_h73AC asm("D_801C7DE4");
extern Tg_h73AC *D_801C7DE8_h73AC asm("D_801C7DE8");
extern Tg_h73AC *D_801C7DE0_h73AC asm("D_801C7DE0");
extern Tg_h73AC *func_8003B2B0_h73AC(Tg_h73AC *) asm("func_8003B2B0");
extern void func_8003B134_h73AC(Tg_h73AC *, void *) asm("func_8003B134");
extern void func_801C734C_h73AC() asm("func_801C734C");
extern void *func_8003BD34_h73AC(s32, El_h73AC *) asm("func_8003BD34");
extern void *D_801C7DFC_h73AC asm("D_801C7DFC");
extern void func_801C7180_h73AC() asm("func_801C7180");
extern Op_h73AC *func_80030814_h73AC(s32, s32) asm("func_80030814");
void func_801C73AC(void) {
    Op_h73AC *o;
    u32 f;

    func_80029C68_h73AC(D_801C7D68_h73AC);
    func_8002E5B8_h73AC();
    func_801C70F8_h73AC(0x69727573, 0, 0);
    func_801C70F8_h73AC(0x32727573, 0, 0);
    D_801C7DE4_h73AC = func_80041F6C_h73AC(func_80041F0C_h73AC(0xE, 0x69727573));
    D_801C7DE8_h73AC = func_80041F6C_h73AC(func_80041F0C_h73AC(0xE, 0x32727573));
    D_801C7DE0_h73AC = func_80041F6C_h73AC(func_80041F0C_h73AC(0x13, 0));
    D_801C7DE0_h73AC->h12 |= 1;
    func_8003B134_h73AC(func_8003B2B0_h73AC(func_80041F6C_h73AC(func_80041F0C_h73AC(0xA, 0x616B7579))), func_801C734C_h73AC);
    D_801C7DFC_h73AC = func_8003BD34_h73AC(0, func_80041F0C_h73AC(0xA, 0x676E6972));
    f = (u32)func_801C7180_h73AC;
    o = func_80030814_h73AC(func_80041F6C_h73AC(func_80041F0C_h73AC(0xA, 0x656C6F68))->w14, 0x48);
    if (o != 0) {
        o->h4 = f;
        o->h6 = f >> 16;
    }
}

typedef struct { s16 x, y, z, w; } Sv_h7500;
typedef struct { s16 x, y, w, h; } Rc_h7500;
typedef struct { u8 r0, g0, b0, c0, r1, g1, b1, c1, r2, g2, b2, c2; u16 p[5]; u16 i2, i0, i1; } G3_h7500;
typedef struct { s32 w0; Sv_h7500 *w4; s32 w8; G3_h7500 *wC; u8 p[4]; u16 h14, h16; } Ms_h7500;
extern s32 D_8007ED6C_h7500 asm("D_8007ED6C");
extern Rc_h7500 D_801C7D34_h7500 asm("D_801C7D34");
extern void SetRotMatrix_h7500(s32) asm("SetRotMatrix");
extern void SetTransMatrix_h7500(s32) asm("SetTransMatrix");
extern s32 D_801C7DE0_h7500 asm("D_801C7DE0");
extern s32 D_8007EE0C_h7500 asm("D_8007EE0C");
extern void func_800A3FA4_h7500(s32, s32, Rc_h7500 *) asm("func_800A3FA4");
extern Ms_h7500 *D_801C7DE4_h7500 asm("D_801C7DE4");
extern Ms_h7500 *D_801C7DE8_h7500 asm("D_801C7DE8");
void func_801C7500(void) {
    Rc_h7500 r = D_801C7D34_h7500;
    Ms_h7500 *m;
    G3_h7500 *d, *s;
    Sv_h7500 *v;
    s32 i, x;

    SetRotMatrix_h7500(D_8007ED6C_h7500);
    SetTransMatrix_h7500(D_8007ED6C_h7500);
    func_800A3FA4_h7500(D_801C7DE0_h7500, D_8007EE0C_h7500, &r);
    m = D_801C7DE4_h7500;
    d = m->wC;
    s = D_801C7DE8_h7500->wC;
    for (i = 0; i != m->h16; i++, d++, s++) {
        v = &m->w4[d->i0];
        x = s->r0 - (v->y >> 2);
        if (x < 0) {
            x = 0;
        }
        d->r0 = x;
        x = s->g0 - (v->y >> 2);
        if (x < 0) {
            x = 0;
        }
        d->g0 = x;
        x = s->b0 - (v->y >> 2);
        if (x < 0) {
            x = 0;
        }
        d->b0 = x;
        v = &m->w4[d->i1];
        x = s->r1 - (v->y >> 2);
        if (x < 0) {
            x = 0;
        }
        d->r1 = x;
        x = s->g1 - (v->y >> 2);
        if (x < 0) {
            x = 0;
        }
        d->g1 = x;
        x = s->b1 - (v->y >> 2);
        if (x < 0) {
            x = 0;
        }
        d->b1 = x;
        v = &m->w4[d->i2];
        x = s->r2 - (v->y >> 2);
        if (x < 0) {
            x = 0;
        }
        d->r2 = x;
        x = s->g2 - (v->y >> 2);
        if (x < 0) {
            x = 0;
        }
        d->g2 = x;
        x = s->b2 - (v->y >> 2);
        if (x < 0) {
            x = 0;
        }
        d->b2 = x;
    }
}

u8 *func_8003C630_b28(s32, s32 *) asm("func_8003C630");
void func_801C7780_b28() asm("func_801C7780");

void func_801C7738(s32 arg0, u8 *arg1) {
    u8 *temp_v0;

    temp_v0 = func_8003C630_b28(4, func_801C7780_b28);
    *(u16 *)temp_v0 = (u16) *(u16 *)(arg1 + 4);
    *(u16 *)(temp_v0 + 2) = (u16) *(u16 *)(arg1 + 4);
}

typedef struct { s16 x, y, w, h; } Rc_h7780;
typedef struct { u8 t0, t1, t2, len, r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } F4_h7780;
typedef struct { u8 t0, t1, t2, len, r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } Fl_h7780;
typedef struct { u8 t0, t1, t2, len; u32 w4, w8; } Dm_h7780;
typedef struct { s32 w[6]; } Mv_h7780;
typedef struct { Rc_h7780 a, b; s32 c; } De_h7780;
typedef struct { s16 h0, h2; } Ev_h7780;
extern u8 *D_1F800014_h7780 asm("D_1F800014");
extern s16 D_1F800010_h7780 asm("D_1F800010");
extern void GetDispEnv_h7780(De_h7780 *) asm("GetDispEnv");
extern s32 D_8007EE0C_h7780 asm("D_8007EE0C");
extern void func_80033F20_h7780(Ev_h7780 *) asm("func_80033F20");
extern void func_80011574_h7780(void *) asm("func_80011574");
extern void func_80011554_h7780(void *) asm("func_80011554");
extern u16 GetTPage_h7780(s32, s32, s32, s32) asm("GetTPage");
extern void AddPrim_h7780(s32, void *) asm("AddPrim");
extern void SetDrawMove_h7780(void *, Rc_h7780 *, s32, s32) asm("SetDrawMove");
void func_801C7780(Ev_h7780 *e) {
    De_h7780 d;
    Rc_h7780 r;
    s32 ot = D_8007EE0C_h7780;
    s32 i, m;

    GetDispEnv_h7780(&d);
    e->h0 -= D_1F800010_h7780;
    if (e->h0 < 0) {
        func_80033F20_h7780(e);
        return;
    }
    m = (e->h2 - e->h0) * d.a.h / e->h2;
    for (i = 4; i >= 0; i--) {
        F4_h7780 *p;
        Fl_h7780 *q;
        Dm_h7780 *t;
        Mv_h7780 *s;
        p = (F4_h7780 *)D_1F800014_h7780;
        D_1F800014_h7780 = (u8 *)(p + 1);
        func_80011574_h7780(p);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->code |= 2;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0x40;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = m;
        p->u3 = 0x40;
        p->v3 = m;
        p->x0 = i << 6;
        p->y0 = 0;
        p->x1 = (i + 1) << 6;
        p->y1 = 0;
        p->x2 = i << 6;
        p->y2 = m;
        p->x3 = (i + 1) << 6;
        p->y3 = m;
        p->tpage = GetTPage_h7780(2, 2, 0x1C0, 0x100);
        AddPrim_h7780(ot, p);
        q = (Fl_h7780 *)D_1F800014_h7780;
        D_1F800014_h7780 = (u8 *)(q + 1);
        func_80011554_h7780(q);
        q->r0 = 0xFF;
        q->g0 = 0xFF;
        q->b0 = 0xFF;
        q->x0 = i << 6;
        q->y0 = 0;
        q->x1 = (i + 1) << 6;
        q->y1 = 0;
        q->x2 = i << 6;
        q->y2 = m;
        q->x3 = (i + 1) << 6;
        q->y3 = m;
        AddPrim_h7780(ot, q);
        t = (Dm_h7780 *)D_1F800014_h7780;
        D_1F800014_h7780 = (u8 *)(t + 1);
        t->len = 2;
        t->w4 = 0xE6000000;
        t->w8 = 0;
        AddPrim_h7780(ot, t);
        r = d.a;
        r.w = 0x40;
        r.x += i << 6;
        s = (Mv_h7780 *)D_1F800014_h7780;
        D_1F800014_h7780 = (u8 *)(s + 1);
        SetDrawMove_h7780(s, &r, 0x1C0, d.a.h);
        AddPrim_h7780(ot, s);
        t = (Dm_h7780 *)D_1F800014_h7780;
        D_1F800014_h7780 = (u8 *)(t + 1);
        t->len = 2;
        t->w4 = 0xE6000001;
        t->w8 = 0;
        AddPrim_h7780(ot, t);
    }
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_h79FC;
typedef struct { s16 x, y, z, w; } Sv_h79FC;
typedef struct { Kz_h79FC *m; Sv_h79FC v; } Av_h79FC;
typedef struct { s16 h0, h2, h4, h6; s32 w8, wC; Av_h79FC *w10; } Tk_h79FC;
typedef struct { s32 w0; Sv_h79FC *w4; u8 p[0xC]; u16 h14; } Ms_h79FC;
extern s16 D_1F800010_h79FC asm("D_1F800010");
extern void func_80033F20_h79FC(Tk_h79FC *) asm("func_80033F20");
extern Ms_h79FC *D_801C7DE4_h79FC asm("D_801C7DE4");
void func_801C79FC(Tk_h79FC *t) {
    Sv_h79FC u, v;
    s32 unused[8];
    Kz_h79FC *k;
    s16 r;
    s32 i;
    Av_h79FC *w;
    Ms_h79FC *m;
    Sv_h79FC *p;

    if (D_1F800010_h79FC != 0) {
        w = t->w10;
        k = w->m;
        if (t->h2 != 0) {
            r = t->h4 + (t->h6 - t->h4) * t->h0 / t->h2;
        }
        v.x = k->x84 >> 12;
        v.y = k->y84 >> 12;
        v.z = k->z84 >> 12;
        {
            Sv_h79FC *a = &v, *b = &w->v;

            u.x = a->x + (b->x - a->x) * t->h0 / t->h2;
            u.y = a->y + (b->y - a->y) * t->h0 / t->h2;
            u.z = a->z + (b->z - a->z) * t->h0 / t->h2;
        }
        t->h0 += D_1F800010_h79FC;
        if (t->h2 < t->h0) {
            u = w->v;
            r = t->h6;
            func_80033F20_h79FC(t);
        }
        k->hAE = r;
        k->x84 = u.x << 12;
        k->y84 = u.y << 12;
        k->z84 = u.z << 12;
        m = D_801C7DE4_h79FC;
        for (i = 0; i != m->h14; i++) {
            p = &m->w4[i];
            p->y = p->y * 0x6E / 128;
        }
    }
}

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
