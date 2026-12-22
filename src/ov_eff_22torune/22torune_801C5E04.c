#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h5E04;
typedef struct { Kz_h5E04 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h5E04;
typedef struct { s32 x, y, z; u8 p[0x10]; Ac_h5E04 *w1C; } Ob_h5E04;
typedef struct { u8 p[0x1A]; s16 h1A, h1C; } Gl_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C71F4_h5E04() asm("func_801C71F4");
extern void func_801C7220_h5E04() asm("func_801C7220");
extern void func_801C7230_h5E04() asm("func_801C7230");
extern Gl_h5E04 *D_8006AEE8_h5E04 asm("D_8006AEE8");
extern s32 func_80041F0C_h5E04(s32, s32) asm("func_80041F0C");
extern void *func_80041F6C_h5E04(s32) asm("func_80041F6C");
extern Ac_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern void func_8009635C_h5E04(Kz_h5E04 *, s32, s32) asm("func_8009635C");
extern Ob_h5E04 *func_8003B2B0_h5E04(void *) asm("func_8003B2B0");
extern void func_8003B134_h5E04(Ob_h5E04 *, void *) asm("func_8003B134");
extern void func_8003B12C_h5E04(Ob_h5E04 *, void *) asm("func_8003B12C");
extern void func_801C5F54_h5E04() asm("func_801C5F54");
extern u8 D_8003BD2C_h5E04[] asm("D_8003BD2C");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    s32 e;

    switch (mode) {
    case 0x100:
        e = func_80041F0C_h5E04(0xA, 0x706D756A);
        if (e != 0) {
            void *w = func_80041F6C_h5E04(e);
            Ac_h5E04 *ac = func_800309D0_h5E04(D_8006AEE8_h5E04->h1C);
            Kz_h5E04 *k = ac->m;
            Ob_h5E04 *o;

            func_8009635C_h5E04(k, 8, 0x20);
            o = func_8003B2B0_h5E04(w);
            o->x = k->x84 << 4;
            o->y = k->y84 << 4;
            o->z = k->z84 << 4;
            o->w1C = ac;
            func_8003B134_h5E04(o, func_801C5F54_h5E04);
            func_8003B12C_h5E04(o, D_8003BD2C_h5E04);
        }
        break;
    case 0:
        func_801C71F4_h5E04();
        break;
    case 1:
        func_801C7220_h5E04();
        break;
    case 2:
        func_801C7230_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

typedef struct { s16 x, y, z, w; } S4_h5F54;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h5F54;
typedef struct { u8 p[0x12]; s16 h12; u8 p0[0x18]; s32 w2C; u8 p1[0x54]; s32 w84, w88, w8C; u8 p2[0x14]; S4_h5F54 vA4; S4_h5F54 vAC; u8 p3[4]; s32 wB8; u8 p4[0x20]; s32 wDC; } Mo_h5F54;
typedef struct { Mo_h5F54 *w0; u8 p[8]; s16 hC; } Ac_h5F54;
typedef struct { s32 x, y, z; u8 p[0x10]; Ac_h5F54 *w1C; u8 p1[0x30]; S4_h5F54 v50; u8 p2[4]; S4_h5F54 v5C; } Tk_h5F54;
extern u8 func_8003B9A8_h5F54(Tk_h5F54 *) asm("func_8003B9A8");
extern void func_80031AC0_h5F54(Mt_h5F54 *, s32, s32) asm("func_80031AC0");
extern s32 func_80027684_h5F54(s32, s32) asm("func_80027684");
extern void func_8009B0D8_h5F54(Mo_h5F54 *, s32, s32) asm("func_8009B0D8");
extern s32 func_80041F0C_h5F54(s32, s32) asm("func_80041F0C");
extern s32 func_80041F6C_h5F54(s32) asm("func_80041F6C");
extern s32 *func_8003B2B0_h5F54(s32) asm("func_8003B2B0");
extern void func_80043B30_h5F54(Tk_h5F54 *) asm("func_80043B30");
void func_801C5F54(Tk_h5F54 *p) {
    Mt_h5F54 a, b;
    S4_h5F54 c, d;
    s32 e;
    Ac_h5F54 *q = p->w1C;
    Mo_h5F54 *m = q->w0;

    m->w84 = p->x >> 4;
    m->w88 = p->y >> 4;
    m->w8C = p->z >> 4;
    m->vA4.x = p->v5C.x;
    m->vA4.y = p->v5C.y;
    m->vA4.z = p->v5C.z;
    m->vAC.x = p->v50.x;
    m->vAC.y = p->v50.y;
    m->vAC.z = p->v50.z;
    if (func_8003B9A8_h5F54(p) != 0) {
        func_80031AC0_h5F54(&b, 3, 0);
        func_80031AC0_h5F54(&a, 4, 0);
        c.x = b.t[0];
        c.y = b.t[1];
        c.z = b.t[2];
        d.x = a.t[0];
        d.y = a.t[1];
        d.z = a.t[2];
        m = q->w0;
        m->vA4.y = -func_80027684_h5F54(c.z - (m->w8C >> 12), c.x - (m->w84 >> 12)) - 0x400;
        m->vA4.x = 0;
        m->vA4.z = 0;
        m->vAC.x = 0x1000;
        m->vAC.y = 0x1000;
        m->vAC.z = 0x1000;
        m->w88 = 0;
        func_8009B0D8_h5F54(q->w0, q->hC = 0x80, 7);
        e = func_80041F0C_h5F54(0xA, 0x31746968);
        if (e != 0) {
            s32 *t = func_8003B2B0_h5F54(func_80041F6C_h5F54(e));
            t[0] = m->w84 << 4;
            t[1] = m->w88 << 4;
            t[2] = m->w8C << 4;
        }
        e = func_80041F0C_h5F54(0xA, 0x32746968);
        if (e != 0) {
            s32 *t = func_8003B2B0_h5F54(func_80041F6C_h5F54(e));
            t[0] = m->w84 << 4;
            t[1] = m->w88 << 4;
            t[2] = m->w8C << 4;
        }
    }
    func_80043B30_h5F54(p);
}

typedef struct { u16 type; u16 arg; s32 data; } Cmd_h6180;
typedef struct {
    s32 *list;
    u8 *work;
    u8 pad[0x1E];
    u16 h;
} Obj_h6180;
extern u16 D_801C72F0_h6180 asm("D_801C72F0");
extern s32 D_801C72F4_h6180 asm("D_801C72F4");
extern s32 D_801C72F8_h6180 asm("D_801C72F8");
extern s32 D_801C72FC_h6180 asm("D_801C72FC");
void func_801C6578_h6180(u8 *, s32, s32, s32) asm("func_801C6578");
void func_801C682C_h6180(u8 *, s32, s32, s32) asm("func_801C682C");
void func_801C6B68_h6180(u8 *, s32, s32, s32) asm("func_801C6B68");
void func_801C6E24_h6180(u8 *, s32, s32, s32) asm("func_801C6E24");
/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C are
 * drawn by their handlers with the object's work area and ctx->+8. */
void func_801C6180(Obj_h6180 *obj, u8 *ctx, s32 arg2, s32 arg3, s32 arg4) {
    Cmd_h6180 *c;
    u8 *work;
    s32 n;
    u8 unused[8];

    c = (Cmd_h6180 *)obj->list;
    D_801C72F4_h6180 = arg3;
    D_801C72FC_h6180 = arg2;
    D_801C72F0_h6180 = obj->h;
    D_801C72F8_h6180 = arg4;
    work = obj->work;
    n = *(s32 *)c;
    c = (Cmd_h6180 *)((s32 *)c + 1);
    for (; n != 0; c++, n--) {
        switch (c->type) {
        case 0x24:
            func_801C6578_h6180(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x2C:
            func_801C682C_h6180(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x34:
            func_801C6B68_h6180(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x3C:
            func_801C6E24_h6180(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h5FEC_h62C0;
extern s32 D_801C72FC_h62C0 asm("D_801C72FC");
void func_801C62C0(s32 a0, s32 a1, SV_h5FEC_h62C0 *a2, u8 *a3, u8 *a4, u8 *a5) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z, uv;
    u8 u, v;
    u16 v2;
    s32 mode = D_801C72FC_h62C0;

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

extern s32 D_801C72F4_h682C asm("D_801C72F4");
extern s32 D_801C72F8_h682C asm("D_801C72F8");
typedef struct { s16 vx, vy, vz, pad; } SVec_h682C;
typedef struct {
    u8 pad0[6];
    u16 a;
    u8 pad8[2];
    u16 b;
    u8 padC[4];
    u16 idx[4];
} Quad_h682C;
extern s32 D_801C72F4_h682C asm("D_801C72F4");
extern s32 D_801C72F8_h682C asm("D_801C72F8");
void func_801C62C0_h682C(s32, s32, SVec_h682C *, u8 *, u8 *, Quad_h682C *) asm("func_801C62C0");
/* Draw `count` quads: fetch the four vertices, shift them by the global offsets, find the grid
 * cell of their centre and draw each corner against that cell. */
void func_801C682C(SVec_h682C *verts, u16 count, Quad_h682C *q, u8 *grid) {
    SVec_h682C v[4];
    u8 unused[48];
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    u8 *cell;
    s32 n;

    ox = D_801C72F4_h682C;
    oz = D_801C72F8_h682C;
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
        func_801C62C0_h682C(cx, cz, &v[0], cell, (u8 *)q + 4, q);
        func_801C62C0_h682C(cx, cz, &v[1], cell, (u8 *)q + 8, q);
        func_801C62C0_h682C(cx, cz, &v[2], cell, (u8 *)q + 0xC, q);
        func_801C62C0_h682C(cx, cz, &v[3], cell, (u8 *)q + 0xE, q);
        q->a = *(u16 *)(cell + 2);
        q->b = *(u16 *)(cell + 6);
    }
}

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

void func_801C7220(void) {
    u8 unused[16];
}

s32 func_80029C94_b80(s32 *) asm("func_80029C94");
extern s32 D_801C72C0_b80 asm("D_801C72C0");

void func_801C7230(void) {
    func_80029C94_b80(&D_801C72C0_b80);
}

extern s32 func_800309D0_h7254() asm("func_800309D0");
s32 func_801C7254(s32 a0) {
    s32 r;
    if (a0 != 13) {
        if (a0 >= 14) {
            if (a0 < 22) {
                a0 -= 13;
                goto call;
            }
        }
    }
    a0 = 0;
call:
    r = func_800309D0_h7254(a0);
    if (r == 0) {
        r = func_800309D0_h7254(0);
    }
    return r;
}
