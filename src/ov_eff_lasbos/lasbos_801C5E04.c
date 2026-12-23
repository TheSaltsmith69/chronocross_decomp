#include "common.h"

typedef struct { u8 p[4]; s16 h4, h6, h8, hA, hC, hE, h10, h12, h14, h16, h18; } Ev_h5E04;
typedef struct { u8 p[0x84]; s32 x, y, z; u8 p1[0x14]; s16 hA4, hA6, hA8; } Md_h5E04;
typedef struct { Md_h5E04 *m; } Ob_h5E04;
typedef struct { s16 t, dur, h4, h6, ang, vel, acc, hE; s32 w10, w14, w18; s16 cx, cy, cz, h22, rx, ry, rz, h2A; Ob_h5E04 *o; } Orb_h5E04;
typedef struct { u8 p[0x12]; u16 h12; } Mo_h5E04;
typedef struct { u8 pad[0x94]; s32 x94; s32 x98; s16 x9C, x9E; } Tk_h5E04;
typedef struct Nd_h5E04 { struct Nd_h5E04 *next; u32 w4; } Nd_h5E04;
typedef struct { u32 w0, w4; u32 f0 : 6, f6 : 1, f7 : 1, f8 : 6, f14 : 18; } Hd_h5E04;
typedef struct { s16 x, y, z, w; } Sv_h5E04;
extern Ob_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern void *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C7B7C_h5E04(Orb_h5E04 *) asm("func_801C7B7C");
extern void func_801C7848_h5E04(Orb_h5E04 *) asm("func_801C7848");
extern void func_801C64B4_h5E04() asm("func_801C64B4");
extern void func_801C7548_h5E04() asm("func_801C7548");
extern s32 func_80027684_h5E04(s32, s32) asm("func_80027684");
extern s32 SquareRoot0_h5E04(s32) asm("SquareRoot0");
extern void func_8009635C_h5E04(Md_h5E04 *, s32, s32) asm("func_8009635C");
extern Mo_h5E04 *D_801C7F10_h5E04 asm("D_801C7F10");
extern Tk_h5E04 *D_801C7FF4_h5E04 asm("D_801C7FF4");
extern s32 D_801C8008_h5E04 asm("D_801C8008");
extern s32 D_801C7FF8_h5E04 asm("D_801C7FF8");
extern s32 D_801C7F14_h5E04 asm("D_801C7F14");
extern Nd_h5E04 *D_801C7FF0_h5E04 asm("D_801C7FF0");
extern Hd_h5E04 *D_800DDEE8_h5E04 asm("D_800DDEE8");
extern void func_8002C9C0_h5E04(void *) asm("func_8002C9C0");
extern void func_80033F20_h5E04(Tk_h5E04 *) asm("func_80033F20");
extern s32 func_80041F0C_h5E04(s32, s32) asm("func_80041F0C");
extern void func_8003B8C8_h5E04(s32) asm("func_8003B8C8");
extern Mo_h5E04 *func_80041F6C_h5E04(s32) asm("func_80041F6C");
extern Tk_h5E04 *func_8003B2B0_h5E04(Mo_h5E04 *) asm("func_8003B2B0");
extern void func_8003B134_h5E04(Tk_h5E04 *, void *) asm("func_8003B134");
extern s32 func_8003BD34_h5E04(s32, s32) asm("func_8003BD34");
extern void func_801C75C4_h5E04(s32, s32, s32) asm("func_801C75C4");
extern s32 func_80048B44_h5E04(s32, s32) asm("func_80048B44");
extern void func_8004582C_h5E04(s32) asm("func_8004582C");
extern void func_80048E6C_h5E04(s32, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_80048E6C");
extern void func_80041C0C_h5E04(Hd_h5E04 *) asm("func_80041C0C");
extern void func_8003D504_h5E04() asm("func_8003D504");
extern s32 func_80044924_h5E04(s32) asm("func_80044924");
extern Hd_h5E04 *func_8003D070_h5E04(s32, Hd_h5E04 *) asm("func_8003D070");
extern void func_80045F14_h5E04(s32, Hd_h5E04 *, s32) asm("func_80045F14");
extern void func_80041AEC_h5E04(Hd_h5E04 *) asm("func_80041AEC");
extern void func_80042004_h5E04(Hd_h5E04 *) asm("func_80042004");
extern void func_80041FD4_h5E04(Hd_h5E04 *) asm("func_80041FD4");
extern void func_80042214_h5E04(Hd_h5E04 *) asm("func_80042214");
extern u32 func_8003DC64_h5E04(Hd_h5E04 *) asm("func_8003DC64");
extern void func_8003F884_h5E04(Hd_h5E04 *, s32) asm("func_8003F884");
extern void func_80041F94_h5E04(Hd_h5E04 *) asm("func_80041F94");
extern void func_80041EB4_h5E04(Hd_h5E04 *, s32) asm("func_80041EB4");
extern void func_801C764C_h5E04(void) asm("func_801C764C");
extern void func_801C7D30_h5E04(void) asm("func_801C7D30");
extern void func_801C7DB8_h5E04(void) asm("func_801C7DB8");
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    s32 unused[8];
    Sv_h5E04 pos;
    Ev_h5E04 *q = a;
    s32 i;

    switch (mode) {
    case 0x106: {
        Ob_h5E04 *o;
        Orb_h5E04 *w;
        Md_h5E04 *m;

        i = 0;
        pos.x = 0;
        pos.y = 0;
        pos.z = 0;
        while ((o = func_800309D0_h5E04(i++)) != 0) {
            w = func_8003C630_h5E04(0x30, func_801C7B7C_h5E04);
            w->t = 0;
            w->dur = q->h4;
            w->o = o;
            w->h4 = 0x1000;
            w->h6 = 0x200;
            m = o->m;
            w->cx = pos.x;
            w->cy = pos.y;
            w->cz = pos.z;
            w->ang = func_80027684_h5E04((m->z >> 12) - pos.z, (m->x >> 12) - pos.x);
            w->w18 = SquareRoot0_h5E04((m->z >> 12) * (m->z >> 12) + (m->x >> 12) * (m->x >> 12));
            w->vel = -q->h8;
            w->vel = -q->h18 * i;
            w->acc = -q->hA;
            w->w10 = q->hC;
            w->w14 = q->hE;
            w->rx = q->h10;
            w->ry = q->h12;
            w->rz = q->h14;
            func_8009635C_h5E04(m, 8, q->h16);
            func_801C7B7C_h5E04(w);
        }
        break;
    }
    case 0x107: {
        Ob_h5E04 *o;
        Orb_h5E04 *w;
        Md_h5E04 *m;
        s32 j = 0;

        while ((o = func_800309D0_h5E04(j++)) != 0) {
            w = func_8003C630_h5E04(0x30, func_801C7848_h5E04);
            w->t = 0;
            w->dur = q->h4;
            w->o = o;
            w->h4 = 0x200;
            w->h6 = 0x1000;
            m = o->m;
            w->cx = m->x >> 12;
            w->cy = m->y >> 12;
            w->cz = m->z >> 12;
            w->rx = m->hA4;
            w->ry = m->hA6;
            w->rz = m->hA8;
            func_801C7848_h5E04(w);
        }
        break;
    }
    case 0x105:
        if (D_801C7F10_h5E04 != 0) {
            D_801C7F10_h5E04 = 0;
        }
        func_8002C9C0_h5E04(func_801C7548_h5E04);
        if (D_801C7FF4_h5E04 != 0) {
            func_80033F20_h5E04(D_801C7FF4_h5E04);
            D_801C7FF4_h5E04 = 0;
        }
        break;
    case 0x104:
        if (D_801C7FF4_h5E04 != 0) {
            D_801C7FF4_h5E04->x98 = D_801C8008_h5E04;
            D_801C7FF4_h5E04->x9E = 0;
            D_801C7FF4_h5E04->x9C = 0;
            D_801C7FF4_h5E04->x94 |= 2;
        } else {
            s32 e = func_80041F0C_h5E04(0xA, 0x616B7579);
            Tk_h5E04 *t;

            func_8003B8C8_h5E04(e);
            t = func_8003B2B0_h5E04(func_80041F6C_h5E04(e));
            func_8003B134_h5E04(t, func_801C7548_h5E04);
            D_801C7FF4_h5E04 = t;
            D_801C7FF8_h5E04 = func_8003BD34_h5E04(0, func_80041F0C_h5E04(0xA, 0x676E6972));
        }
        {
            Mo_h5E04 *m = func_80041F6C_h5E04(func_80041F0C_h5E04(0x13, 0));
            D_801C7F10_h5E04 = m;
            m->h12 |= 1;
        }
        func_801C75C4_h5E04(0x72616E61, 0, 0);
        break;
    case 0x103: {
        Orb_h5E04 *w = func_8003C630_h5E04(4, func_801C64B4_h5E04);
        w->t = 0;
        w->dur = a->h4;
        break;
    }
    case 0x100:
        D_801C7F14_h5E04 = func_80048B44_h5E04(0x20, 0);
        func_8004582C_h5E04(0xB);
        func_80048E6C_h5E04(a->h8 * 3 + 2, D_801C7F14_h5E04, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 0x101: {
        Mo_h5E04 *m = D_801C7F10_h5E04;
        if (m != 0) {
            D_801C7F10_h5E04 = 0;
            m->h12 &= 0xFFFE;
        }
        func_8002C9C0_h5E04(func_801C7548_h5E04);
        if (D_801C7FF4_h5E04 != 0) {
            func_80033F20_h5E04(D_801C7FF4_h5E04);
            D_801C7FF4_h5E04 = 0;
        }
        func_80041C0C_h5E04(D_800DDEE8_h5E04);
        func_8003D504_h5E04(D_800DDEE8_h5E04);
        D_801C7FF0_h5E04 = (Nd_h5E04 *)((u8 *)D_800DDEE8_h5E04 - 8);
        D_801C7FF0_h5E04 = D_801C7FF0_h5E04->next;
        func_8004582C_h5E04(0xB);
        func_8003D070_h5E04(func_80044924_h5E04(a->h8 * 3 + 3), D_800DDEE8_h5E04);
        func_80045F14_h5E04(a->h8 * 3 + 3, D_800DDEE8_h5E04, 0);
        break;
    }
    case 0x102: {
        Hd_h5E04 *h;
        u32 n;

        func_80041AEC_h5E04(D_800DDEE8_h5E04);
        func_80042004_h5E04(D_800DDEE8_h5E04);
        func_80041FD4_h5E04(D_800DDEE8_h5E04);
        func_80042214_h5E04(D_800DDEE8_h5E04);
        h = (Hd_h5E04 *)((((D_801C7FF0_h5E04->w4 & 0x1FFFFF) << 2) | 0x80000000) + 8);
        n = func_8003DC64_h5E04(h);
        if (n >= 0x11) {
            h = func_8003D070_h5E04(n, h);
            func_8003F884_h5E04(h, 0xC);
            func_80041F94_h5E04(h);
            h->w4 = 0x6C6C6966;
            h->f0 = 7;
            h->f7 = 1;
            func_80041EB4_h5E04(h, 0);
            h->f8 = D_800DDEE8_h5E04->f0;
        }
        if (D_801C7F14_h5E04 != 0) {
            func_8003D504_h5E04(D_801C7F14_h5E04);
        }
        break;
    }
    case 0:
        func_801C764C_h5E04();
        break;
    case 1:
        func_801C7D30_h5E04();
        break;
    case 2:
        func_801C7DB8_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

typedef struct { u8 pad[0x94]; s32 x94; s32 x98; s16 x9C, x9E; } S64B4_h64B4;
extern S64B4_h64B4 *D_801C7FF4_h64B4 asm("D_801C7FF4");
extern s32 D_801C8008_h64B4 asm("D_801C8008");
extern s16 D_1F800010_h64B4 asm("D_1F800010");
extern void func_80033F20_h64B4() asm("func_80033F20");
void func_801C64B4(s16 *a0) {
    s32 s;
    if (a0[1] != 0) {
        s = (a0[0] << 12) / a0[1];
    }
    a0[0] += D_1F800010_h64B4;
    if (a0[1] < a0[0]) {
        s = 0x1000;
        func_80033F20_h64B4(a0);
    }
    if (D_801C7FF4_h64B4 != 0) {
        D_801C7FF4_h64B4->x98 = D_801C8008_h64B4;
        D_801C7FF4_h64B4->x9E = 0;
        D_801C7FF4_h64B4->x9C = s;
        D_801C7FF4_h64B4->x94 |= 2;
    }
}

typedef struct { u16 type; u16 arg; s32 data; } Cmd_h655C;
typedef struct {
    s32 *list;
    u8 *work;
    u8 pad[0x1E];
    u16 h;
} Obj_h655C;
extern u16 D_801C800C_h655C asm("D_801C800C");
extern s32 D_801C8010_h655C asm("D_801C8010");
extern s32 D_801C8014_h655C asm("D_801C8014");
extern s32 D_801C8018_h655C asm("D_801C8018");
void func_801C6954_h655C(u8 *, s32, s32, s32) asm("func_801C6954");
void func_801C6C08_h655C(u8 *, s32, s32, s32) asm("func_801C6C08");
void func_801C6F44_h655C(u8 *, s32, s32, s32) asm("func_801C6F44");
void func_801C7200_h655C(u8 *, s32, s32, s32) asm("func_801C7200");
/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C are
 * drawn by their handlers with the object's work area and ctx->+8. */
void func_801C655C(Obj_h655C *obj, u8 *ctx, s32 arg2, s32 arg3, s32 arg4) {
    Cmd_h655C *c;
    u8 *work;
    s32 n;
    u8 unused[8];

    c = (Cmd_h655C *)obj->list;
    D_801C8010_h655C = arg3;
    D_801C8018_h655C = arg2;
    D_801C800C_h655C = obj->h;
    D_801C8014_h655C = arg4;
    work = obj->work;
    n = *(s32 *)c;
    c = (Cmd_h655C *)((s32 *)c + 1);
    for (; n != 0; c++, n--) {
        switch (c->type) {
        case 0x24:
            func_801C6954_h655C(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x2C:
            func_801C6C08_h655C(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x34:
            func_801C6F44_h655C(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        case 0x3C:
            func_801C7200_h655C(work, c->arg, c->data, *(s32 *)(ctx + 8));
            break;
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h5FEC_h669C;
extern s32 D_801C8018_h669C asm("D_801C8018");
void func_801C669C(s32 a0, s32 a1, SV_h5FEC_h669C *a2, u8 *a3, u8 *a4, u8 *a5) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z, uv;
    u8 u, v;
    u16 v2;
    s32 mode = D_801C8018_h669C;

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

typedef struct { s16 vx, vy, vz, pad; } SVec_h6954;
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
} Tri_h6954;
typedef struct {
    u16 f0;
    u16 clut;
    u16 f4;
    u16 tpage;
    u8 pad[0x14];
} Cell_h6954;
extern s32 D_801C8010_h6954 asm("D_801C8010");
extern s32 D_801C8014_h6954 asm("D_801C8014");
void func_801C669C_h6954(s32, s32, SVec_h6954 *, Cell_h6954 *, u8 *, Tri_h6954 *) asm("func_801C669C");
/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void func_801C6954(SVec_h6954 *verts, u16 count, Tri_h6954 *tri, Cell_h6954 *grid) {
    SVec_h6954 v[3];
    u8 unused[0x30];
    s32 ox = D_801C8010_h6954;
    s32 oz = D_801C8014_h6954;
    s32 cx, cz;
    Cell_h6954 *cell;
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
        func_801C669C_h6954(cx, cz, &v[0], cell, tri->uv0, tri);
        func_801C669C_h6954(cx, cz, &v[1], cell, tri->uv1, tri);
        func_801C669C_h6954(cx, cz, &v[2], cell, tri->uv2, tri);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

extern s32 D_801C8010_h6C08 asm("D_801C8010");
extern s32 D_801C8014_h6C08 asm("D_801C8014");
typedef struct { s16 vx, vy, vz, pad; } SVec_h6C08;
typedef struct {
    u8 pad0[6];
    u16 a;
    u8 pad8[2];
    u16 b;
    u8 padC[4];
    u16 idx[4];
} Quad_h6C08;
extern s32 D_801C8010_h6C08 asm("D_801C8010");
extern s32 D_801C8014_h6C08 asm("D_801C8014");
void func_801C669C_h6C08(s32, s32, SVec_h6C08 *, u8 *, u8 *, Quad_h6C08 *) asm("func_801C669C");
/* Draw `count` quads: fetch the four vertices, shift them by the global offsets, find the grid
 * cell of their centre and draw each corner against that cell. */
void func_801C6C08(SVec_h6C08 *verts, u16 count, Quad_h6C08 *q, u8 *grid) {
    SVec_h6C08 v[4];
    u8 unused[48];
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    u8 *cell;
    s32 n;

    ox = D_801C8010_h6C08;
    oz = D_801C8014_h6C08;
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
        func_801C669C_h6C08(cx, cz, &v[0], cell, (u8 *)q + 4, q);
        func_801C669C_h6C08(cx, cz, &v[1], cell, (u8 *)q + 8, q);
        func_801C669C_h6C08(cx, cz, &v[2], cell, (u8 *)q + 0xC, q);
        func_801C669C_h6C08(cx, cz, &v[3], cell, (u8 *)q + 0xE, q);
        q->a = *(u16 *)(cell + 2);
        q->b = *(u16 *)(cell + 6);
    }
}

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

typedef struct { s16 x, y, z, w; } S4_h764C;
typedef struct { s32 w0; S4_h764C *w4; u8 p[0xA]; u16 h12, h14; } Mo_h764C;
extern u8 D_8006B43E_h764C asm("D_8006B43E");
extern void func_80029C68_h764C(void *) asm("func_80029C68");
extern u8 D_801C7F18_h764C[] asm("D_801C7F18");
extern void func_8002E5B8_h764C(void) asm("func_8002E5B8");
extern void func_801C75C4_h764C(s32, s32, s32) asm("func_801C75C4");
extern s32 func_80041F0C_h764C(s32, s32) asm("func_80041F0C");
extern Mo_h764C *func_80041F6C_h764C(s32) asm("func_80041F6C");
extern Mo_h764C *D_801C7FFC_h764C asm("D_801C7FFC");
extern s32 D_801C8008_h764C asm("D_801C8008");
extern Mo_h764C *D_801C8000_h764C asm("D_801C8000");
extern s32 func_80027684_h764C(s32, s32) asm("func_80027684");
extern s32 SquareRoot0_h764C(s32) asm("SquareRoot0");
extern s32 func_80025114_h764C(s32) asm("func_80025114");
extern s32 func_80025044_h764C(s32) asm("func_80025044");
extern Mo_h764C *D_801C7F10_h764C asm("D_801C7F10");
extern s32 D_801C7FF4_h764C asm("D_801C7FF4");
extern void func_8003B8C8_h764C(s32) asm("func_8003B8C8");
extern s32 func_8003B2B0_h764C(Mo_h764C *) asm("func_8003B2B0");
extern void func_8003B134_h764C(s32, void *) asm("func_8003B134");
extern void func_801C7548_h764C() asm("func_801C7548");
extern s32 D_801C7FF8_h764C asm("D_801C7FF8");
extern s32 func_8003BD34_h764C(s32, s32) asm("func_8003BD34");
void func_801C764C(void) {
    s32 unused[8];
    s32 i, e, r;
    Mo_h764C *m;

    D_8006B43E_h764C = 0;
    func_80029C68_h764C(D_801C7F18_h764C);
    func_8002E5B8_h764C();
    func_801C75C4_h764C(0x72616E61, 0, 0);
    D_801C7FFC_h764C = func_80041F6C_h764C(func_80041F0C_h764C(0xE, 0x72616E61));
    e = func_80041F0C_h764C(0xE, 0x32616E61);
    D_801C8008_h764C = e;
    m = func_80041F6C_h764C(e);
    D_801C8000_h764C = m;
    for (i = 0; i != m->h14; i++) {
        S4_h764C *v = &m->w4[i];
        r = func_80027684_h764C(v->z, v->x);
        if (SquareRoot0_h764C(v->z * v->z + v->x * v->x) < 0x1000) {
            s32 t, u;
            t = func_80025114_h764C(r) << 12;
            v->x = t / 4096;
            u = func_80025044_h764C(r) << 12;
            v->z = u / 4096;
        }
    }
    {
        Mo_h764C *q = func_80041F6C_h764C(func_80041F0C_h764C(0x13, 0));
        D_801C7F10_h764C = q;
        q->h12 |= 1;
    }
    if (D_801C7FF4_h764C == 0) {
        e = func_80041F0C_h764C(0xA, 0x616B7579);
        func_8003B8C8_h764C(e);
        e = func_8003B2B0_h764C(func_80041F6C_h764C(e));
        func_8003B134_h764C(e, func_801C7548_h764C);
        D_801C7FF4_h764C = e;
    }
    D_801C7FF8_h764C = func_8003BD34_h764C(0, func_80041F0C_h764C(0xA, 0x676E6972));
}

typedef struct { s16 vx, vy, vz, pad; } SV_h7848;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h7848;
typedef struct { u8 pad[0x84]; s32 x, y, z; u8 pad2[0xA4 - 0x90]; s16 rx, ry, rz; } Obj_h7848;
typedef struct { Obj_h7848 *obj; SV_h7848 dst; } Lk_h7848;
typedef struct { s16 t, dur; u8 pad[0x20]; SV_h7848 rot; Lk_h7848 *lk; } Wk_h7848;
extern s16 D_1F800010_h7848 asm("D_1F800010");
s32 func_80027684_h7848(s32, s32) asm("func_80027684");
void func_80031AC0_h7848() asm("func_80031AC0");
void func_80033F20_h7848() asm("func_80033F20");
void func_801C7848(Wk_h7848 *wk) {
    SV_h7848 cur, pos, rot;
    Mx_h7848 m1, m0;
    SV_h7848 a, b;
    Obj_h7848 *obj;
    Lk_h7848 *lk;
    SV_h7848 *q, *r;

    if (D_1F800010_h7848 != 0) {
        lk = wk->lk;
        obj = lk->obj;
        func_80031AC0_h7848(&m0, 3, 0);
        func_80031AC0_h7848(&m1, 4, 0);
        a.vx = m0.t[0];
        a.vy = m0.t[1];
        a.vz = m0.t[2];
        b.vx = m1.t[0];
        b.vy = m1.t[1];
        b.vz = m1.t[2];
        rot.vy = -func_80027684_h7848(a.vz - (obj->z >> 12), a.vx - (obj->x >> 12)) - 0x400;
        rot.vx = 0;
        rot.vz = 0;
        if (wk->dur != 0) {
        q = &wk->rot;
        r = &rot;
        cur.vx = q->vx + (r->vx - q->vx) * wk->t / wk->dur;
        cur.vy = q->vy + (r->vy - q->vy) * wk->t / wk->dur;
        cur.vz = q->vz + (r->vz - q->vz) * wk->t / wk->dur;
        cur.vx = obj->x >> 12;
        cur.vy = obj->y >> 12;
        cur.vz = obj->z >> 12;
        q = &cur;
        r = &lk->dst;
        pos.vx = q->vx + (r->vx - q->vx) * wk->t / wk->dur;
        pos.vy = q->vy + (r->vy - q->vy) * wk->t / wk->dur;
        pos.vz = q->vz + (r->vz - q->vz) * wk->t / wk->dur;
        }
        wk->t += D_1F800010_h7848;
        if (wk->t > wk->dur) {
            cur = rot;
            pos = lk->dst;
            func_80033F20_h7848(wk);
        }
        obj->x = pos.vx << 12;
        obj->y = pos.vy << 12;
        obj->z = pos.vz << 12;
        obj->ry = cur.vy;
        obj->rx = obj->rz = 0;
    }
}

typedef struct {
    s16 t;
    s16 dur;
    s16 pad4[2];
    s16 ang;
    s16 angVel;
    s16 angAcc;
    s16 padE;
    s32 accel;
    s32 vel;
    s32 radius;
    s16 cx;
    s16 pad1E;
    s16 cz;
    s16 pad22;
    s16 rot[3];
    s16 pad2A;
    u8 **model;
} Orbit_h7B7C;
void func_80033F20_h7B7C(Orbit_h7B7C *) asm("func_80033F20");
s32 rcos_h7B7C(s32) asm("func_80025114");
s32 rsin_h7B7C(s32) asm("func_80025044");
extern s16 D_1F800010_h7B7C asm("D_1F800010");
/* Orbit task: shrink the radius over the task's lifetime, spin and sink the model for
 * each elapsed tick, then place it on the circle around (cx, cz).
 * Note: with dur == 0 and the task still alive, the original uses r unset (stale $s2). */
void func_801C7B7C(Orbit_h7B7C *o) {
    u8 *m;
    s32 r;
    s32 i;
    s16 n;

    if (D_1F800010_h7B7C != 0) {
        m = *o->model;
        if (o->dur != 0) {
            r = o->radius - o->radius * o->t / o->dur;
        }
        o->t += D_1F800010_h7B7C;
        if (o->dur < o->t) {
            r = 0;
            func_80033F20_h7B7C(o);
        }
        n = D_1F800010_h7B7C;
        for (i = 0; i != n; i++) {
            o->ang += o->angVel >> 4;
            o->angVel += o->angAcc;
            *(s32 *)(m + 0x88) -= o->vel << 6;
            o->vel += o->accel;
            *(s16 *)(m + 0xA4) += o->rot[0];
            *(s16 *)(m + 0xA6) += o->rot[1];
            *(s16 *)(m + 0xA8) += o->rot[2];
        }
        *(s32 *)(m + 0x84) = r * rcos_h7B7C(o->ang);
        *(s32 *)(m + 0x84) += o->cx << 12;
        *(s32 *)(m + 0x8C) = r * rsin_h7B7C(o->ang);
        *(s32 *)(m + 0x8C) += o->cz << 12;
    }
}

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
