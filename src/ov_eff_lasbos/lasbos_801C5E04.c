#include "effect.h"

typedef struct {
    s16 t, dur, h4, h6, ang, vel, acc, hE;
    s32 w10, w14, w18;
    s16 cx, cy, cz, h22;
    SVECTOR rot;
    BattleChar *o;
} Wk;
typedef struct {
    s32 w0;
    SVECTOR *w4;
    u8 pad8[0xA];
    u16 h12, h14;
} Mo;
typedef struct {
    u8 pad0[0x94];
    s32 x94, x98;
    s16 x9C, x9E;
} Tk;
typedef struct Nd {
    struct Nd *next;
    u32 w4;
} Nd;
typedef struct {
    u32 w0, w4;
    u32 f0 : 6;
    u32 f6 : 1;
    u32 f7 : 1;
    u32 f8 : 6;
    u32 f14 : 18;
} Hd;
typedef struct {
    u16 type, arg;
    s32 data;
} Cmd;
typedef struct {
    Cmd *list;
    SVECTOR *work;
    u8 pad8[0x1E];
    u16 h;
} Obj;
typedef struct {
    s32 f0;
    u8 uv0[2];
    u16 clut;
    u8 uv1[2];
    u16 tpage;
    u8 uv2[2];
    u16 i2, i0, i1;
} Tri;
typedef struct {
    u16 f0, clut, f4, tpage;
    u8 pad8[0x14];
} Cell;
typedef struct {
    u8 pad0[0x6];
    u16 a;
    u8 pad8[0x2];
    u16 b;
    u8 padC[0x4];
    u16 idx[4];
} Quad;

extern SVECTOR D_801C7E14;
extern Mo *D_801C7F10;
extern s32 D_801C7F14;
extern u8 D_801C7F18[];
extern Nd *D_801C7FF0;
extern Tk *D_801C7FF4;
extern Particle *D_801C7FF8;
extern Mo *D_801C7FFC;
extern Mo *D_801C8000;
extern s32 D_801C8008;
extern u16 D_801C800C;
extern s32 D_801C8010;
extern s32 D_801C8014;
extern s32 D_801C8018;

void func_801C64B4(s16 *a0);
void func_801C655C(Obj *obj, u8 *ctx, s32 arg2, s32 arg3, s32 arg4);
void func_801C669C(s32 a0, s32 a1, SVECTOR *a2, Cell *a3, u8 *a4, u8 *a5);
void func_801C6954(SVECTOR *verts, u16 count, Tri *tri, Cell *grid);
void func_801C6C08(SVECTOR *verts, u16 count, Quad *q, u8 *grid);
void func_801C6F44(SVECTOR *verts, s32 count, u8 *tri, u8 *grid);
void func_801C7200(SVECTOR *verts, u16 count, u8 *quad, u8 *grid);
void func_801C7548(Particle *arg0);
void func_801C75C4(s32 arg0, s32 arg1, s32 arg2);
void func_801C764C(void);
void func_801C7848(Wk *wk);
void func_801C7B7C(Wk *o);
void func_801C7D30(void);
void func_801C7DB8(void);

s32 func_801C5E04(s32 mode, EffectMsg *a) {
    s32 ret;
    s32 unused[8];
    SVECTOR pos;
    EffectMsg *q = a;
    s32 i;

    switch (mode) {
    case 0x106: {
        BattleChar *o;
        Wk *w;
        Actor *m;

        i = 0;
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = 0;
        while ((o = func_800309D0(i++)) != 0) {
            w = func_8003C630(0x30, func_801C7B7C);
            w->t = 0;
            w->dur = q->h[2];
            w->o = o;
            w->h4 = 0x1000;
            w->h6 = 0x200;
            m = o->actor;
            w->cx = pos.vx;
            w->cy = pos.vy;
            w->cz = pos.vz;
            w->ang = func_80027684((m->pos.vz >> 12) - pos.vz, (m->pos.vx >> 12) - pos.vx);
            w->w18 = SquareRoot0((m->pos.vz >> 12) * (m->pos.vz >> 12) + (m->pos.vx >> 12) * (m->pos.vx >> 12));
            w->vel = -q->h[4];
            w->vel = -q->h[12] * i;
            w->acc = -q->h[5];
            w->w10 = q->h[6];
            w->w14 = q->h[7];
            w->rot.vx = q->h[8];
            w->rot.vy = q->h[9];
            w->rot.vz = q->h[10];
            actorStartMotion(m, 8, q->h[11]);
            func_801C7B7C(w);
        }
        break;
    }
    case 0x107: {
        BattleChar *o;
        Wk *w;
        Actor *m;
        s32 j = 0;

        while ((o = func_800309D0(j++)) != 0) {
            w = func_8003C630(0x30, func_801C7848);
            w->t = 0;
            w->dur = q->h[2];
            w->o = o;
            w->h4 = 0x200;
            w->h6 = 0x1000;
            m = o->actor;
            w->cx = m->pos.vx >> 12;
            w->cy = m->pos.vy >> 12;
            w->cz = m->pos.vz >> 12;
            w->rot.vx = m->rot.vx;
            w->rot.vy = m->rot.vy;
            w->rot.vz = m->rot.vz;
            func_801C7848(w);
        }
        break;
    }
    case 0x105:
        if (D_801C7F10 != 0) {
            D_801C7F10 = 0;
        }
        func_8002C9C0(func_801C7548);
        if (D_801C7FF4 != 0) {
            func_80033F20(D_801C7FF4);
            D_801C7FF4 = 0;
        }
        break;
    case 0x104:
        if (D_801C7FF4 != 0) {
            D_801C7FF4->x98 = D_801C8008;
            D_801C7FF4->x9E = 0;
            D_801C7FF4->x9C = 0;
            D_801C7FF4->x94 |= 2;
        } else {
            Resource *e = func_80041F0C(0xA, 0x616B7579);
            Tk *t;

            func_8003B8C8(e);
            t = func_8003B2B0(func_80041F6C(e));
            func_8003B134(t, func_801C7548);
            D_801C7FF4 = t;
            D_801C7FF8 = func_8003BD34(0, func_80041F0C(0xA, 0x676E6972));
        }
        {
            Mo *m = func_80041F6C(func_80041F0C(0x13, 0));
            D_801C7F10 = m;
            m->h12 |= 1;
        }
        func_801C75C4(0x72616E61, 0, 0);
        break;
    case 0x103: {
        Wk *w = func_8003C630(4, func_801C64B4);
        w->t = 0;
        w->dur = a->h[2];
        break;
    }
    case 0x100:
        D_801C7F14 = (s32)func_80048B44(0x20, 0);
        func_8004582C(0xB);
        func_80048E6C(a->h[4] * 3 + 2, (SectorBuffer *)D_801C7F14, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 0x101: {
        Mo *m = D_801C7F10;
        if (m != 0) {
            D_801C7F10 = 0;
            m->h12 &= 0xFFFE;
        }
        func_8002C9C0(func_801C7548);
        if (D_801C7FF4 != 0) {
            func_80033F20(D_801C7FF4);
            D_801C7FF4 = 0;
        }
        func_80041C0C(D_800DDEE8);
        func_8003D504(D_800DDEE8);
        D_801C7FF0 = (Nd *)((u8 *)D_800DDEE8 - 8);
        D_801C7FF0 = D_801C7FF0->next;
        func_8004582C(0xB);
        func_8003D070(func_80044924(a->h[4] * 3 + 3), D_800DDEE8);
        func_80045F14(a->h[4] * 3 + 3, D_800DDEE8, 0);
        break;
    }
    case 0x102: {
        Hd *h;
        u32 n;

        func_80041AEC(D_800DDEE8);
        func_80042004(D_800DDEE8);
        func_80041FD4(D_800DDEE8);
        func_80042214(D_800DDEE8);
        h = (Hd *)((((D_801C7FF0->w4 & 0x1FFFFF) << 2) | 0x80000000) + 8);
        n = func_8003DC64(h);
        if (n >= 0x11) {
            h = (Hd *)func_8003D070(n, h);
            func_8003F884(h, 0xC);
            func_80041F94((Resource *)h);
            h->w4 = 0x6C6C6966;
            h->f0 = 7;
            h->f7 = 1;
            func_80041EB4((Resource *)h, 0);
            h->f8 = ((Hd *)D_800DDEE8)->f0;
        }
        if (D_801C7F14 != 0) {
            func_8003D504((void *)D_801C7F14);
        }
        break;
    }
    case 0:
        func_801C764C();
        break;
    case 1:
        func_801C7D30();
        break;
    case 2:
        func_801C7DB8();
        ret = func_8002CEB4(2, a);
        break;
    default:
        ret = func_8002CEB4(mode, a);
        break;
    }
    return ret;
}

void func_801C64B4(s16 *a0) {
    s32 s;
    if (a0[1] != 0) {
        s = (a0[0] << 12) / a0[1];
    }
    a0[0] += D_1F800010;
    if (a0[1] < a0[0]) {
        s = 0x1000;
        func_80033F20(a0);
    }
    if (D_801C7FF4 != 0) {
        D_801C7FF4->x98 = D_801C8008;
        D_801C7FF4->x9E = 0;
        D_801C7FF4->x9C = s;
        D_801C7FF4->x94 |= 2;
    }
}

/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C are
 * drawn by their handlers with the object's work area and ctx->+8. */
void func_801C655C(Obj *obj, u8 *ctx, s32 arg2, s32 arg3, s32 arg4) {
    Cmd *c;
    SVECTOR *work;
    s32 n;
    u8 unused[8];

    c = obj->list;
    D_801C8010 = arg3;
    D_801C8018 = arg2;
    D_801C800C = obj->h;
    D_801C8014 = arg4;
    work = obj->work;
    n = *(s32 *)c;
    c = (Cmd *)((s32 *)c + 1);
    for (; n != 0; c++, n--) {
        switch (c->type) {
        case 0x24:
            func_801C6954(work, c->arg, (Tri *)c->data, (Cell *)*(s32 *)(ctx + 8));
            break;
        case 0x2C:
            func_801C6C08(work, c->arg, (Quad *)c->data, (u8 *)*(s32 *)(ctx + 8));
            break;
        case 0x34:
            func_801C6F44(work, c->arg, (u8 *)c->data, (u8 *)*(s32 *)(ctx + 8));
            break;
        case 0x3C:
            func_801C7200(work, c->arg, (u8 *)c->data, (u8 *)*(s32 *)(ctx + 8));
            break;
        }
    }
}

void func_801C669C(s32 a0, s32 a1, SVECTOR *a2, Cell *a3, u8 *a4, u8 *a5) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z, uv;
    u8 u, v;
    u16 v2;
    s32 mode = D_801C8018;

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
    u0 = (((((u8 *)a3)[0+8] - ((u8 *)a3)[0]) * dy) >> 12) + ((u8 *)a3)[0];
    v0 = (((((u8 *)a3)[1+8] - ((u8 *)a3)[1]) * dy) >> 12) + ((u8 *)a3)[1];
    u1 = (((((u8 *)a3)[4+6] - ((u8 *)a3)[4]) * dy) >> 12) + ((u8 *)a3)[4];
    v1 = (((((u8 *)a3)[5+6] - ((u8 *)a3)[5]) * dy) >> 12) + ((u8 *)a3)[5];
    r0 = (((((u8 *)a3)[12+8] - ((u8 *)a3)[12]) * dy) >> 12) + ((u8 *)a3)[12];
    g0 = (((((u8 *)a3)[13+8] - ((u8 *)a3)[13]) * dy) >> 12) + ((u8 *)a3)[13];
    b0 = (((((u8 *)a3)[14+8] - ((u8 *)a3)[14]) * dy) >> 12) + ((u8 *)a3)[14];
    r1 = (((((u8 *)a3)[16+8] - ((u8 *)a3)[16]) * dy) >> 12) + ((u8 *)a3)[16];
    g1 = (((((u8 *)a3)[17+8] - ((u8 *)a3)[17]) * dy) >> 12) + ((u8 *)a3)[17];
    b1 = (((((u8 *)a3)[18+8] - ((u8 *)a3)[18]) * dy) >> 12) + ((u8 *)a3)[18];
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

/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void func_801C6954(SVECTOR *verts, u16 count, Tri *tri, Cell *grid) {
    SVECTOR v[3];
    u8 unused[0x30];
    s32 ox = D_801C8010;
    s32 oz = D_801C8014;
    s32 cx, cz;
    Cell *cell;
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
        func_801C669C(cx, cz, &v[0], cell, tri->uv0, (u8 *)tri);
        func_801C669C(cx, cz, &v[1], cell, tri->uv1, (u8 *)tri);
        func_801C669C(cx, cz, &v[2], cell, tri->uv2, (u8 *)tri);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

/* Draw `count` quads: fetch the four vertices, shift them by the global offsets, find the grid
 * cell of their centre and draw each corner against that cell. */
void func_801C6C08(SVECTOR *verts, u16 count, Quad *q, u8 *grid) {
    SVECTOR v[4];
    u8 unused[48];
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    Cell *cell;
    s32 n;

    ox = D_801C8010;
    oz = D_801C8014;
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
        cell = (Cell *)(grid + (cx + -cz * 10) * 28);
        func_801C669C(cx, cz, &v[0], cell, (u8 *)q + 4, (u8 *)q);
        func_801C669C(cx, cz, &v[1], cell, (u8 *)q + 8, (u8 *)q);
        func_801C669C(cx, cz, &v[2], cell, (u8 *)q + 0xC, (u8 *)q);
        func_801C669C(cx, cz, &v[3], cell, (u8 *)q + 0xE, (u8 *)q);
        q->a = cell->clut;
        q->b = cell->tpage;
    }
}

/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let func_801C669C fit each vertex to that cell. */
void func_801C6F44(SVECTOR *verts, s32 count, u8 *tri, u8 *grid) {
    s32 ox = D_801C8010;
    s32 oz = D_801C8014;
    SVECTOR v[3];
    u8 unused[48];
    s32 cx, cz;
    Cell *cell;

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
            cell = (Cell *)(grid + (cx + -cz * 10) * 0x1C);
            func_801C669C(cx, cz, &v[0], cell, (u8 *)(s32 *)(tri + 0xC), (u8 *)(s32 *)tri);
            func_801C669C(cx, cz, &v[1], cell, (u8 *)(s32 *)(tri + 0x10), (u8 *)(s32 *)(tri + 4));
            func_801C669C(cx, cz, &v[2], cell, (u8 *)(s32 *)(tri + 0x14), (u8 *)(s32 *)(tri + 8));
            count--;
            *(u16 *)(tri + 0xE) = cell->clut;
            *(u16 *)(tri + 0x12) = cell->tpage;
            tri += 0x1C;
        } while (count != 0);
    }
}

/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void func_801C7200(SVECTOR *verts, u16 count, u8 *quad, u8 *grid) {
    SVECTOR v0, v1, v2, v3;
    u8 unused[48];
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    Cell *cell;

    ox = D_801C8010;
    oz = D_801C8014;
    n = count;
    while (n != 0) {
        v0 = verts[*(u16 *)(quad + 0x1C)];
        v1 = verts[*(u16 *)(quad + 0x1E)];
        v2 = verts[*(u16 *)(quad + 0x20)];
        v3 = verts[*(u16 *)(quad + 0x22)];
        v0.vx += 0x1400;
        v0.vz -= 0x1400;
        v1.vx += 0x1400;
        v1.vz -= 0x1400;
        v2.vx += 0x1400;
        v2.vz -= 0x1400;
        v3.vx += 0x1400;
        v3.vz -= 0x1400;
        v0.vx += ox;
        v0.vz += oz;
        v1.vx += ox;
        v1.vz += oz;
        v2.vx += ox;
        v2.vz += oz;
        v3.vx += ox;
        v3.vz += oz;
        cx = (v0.vx + v1.vx + v2.vx + v3.vx) / 4096;
        cz = (v0.vz + v1.vz + v2.vz + v3.vz) / 4096;
        cell = (Cell *)(grid + (cx + -cz * 10) * 0x1C);
        func_801C669C(cx, cz, &v0, cell, quad + 0x10, quad);
        func_801C669C(cx, cz, &v1, cell, quad + 0x14, quad + 4);
        func_801C669C(cx, cz, &v2, cell, quad + 0x18, quad + 8);
        func_801C669C(cx, cz, &v3, cell, quad + 0x1A, quad + 0xC);
        n--;
        *(u16 *)(quad + 0x12) = cell->clut;
        *(u16 *)(quad + 0x16) = cell->tpage;
        quad += 0x24;
    }
}

void func_801C7548(Particle *arg0) {
    if (!(func_8003B9A8(arg0) & 0xFF)) {
        func_80043B30(arg0);
        *(u16 *)((u8 *)arg0 + 0x68) = (u16) *(u16 *)((u8 *)D_801C7FF8 + 0x68);
        *(u16 *)((u8 *)arg0 + 0x6A) = (u16) *(u16 *)((u8 *)D_801C7FF8 + 0x6A);
        *(u16 *)((u8 *)arg0 + 0x6C) = (u16) *(u16 *)((u8 *)D_801C7FF8 + 0x6C);
        *(s32 *)((u8 *)arg0 + 0x74) = (s32) *(s32 *)((u8 *)D_801C7FF8 + 0x74);
        return;
    }
    func_80043B30(arg0);
}

void func_801C75C4(s32 arg0, s32 arg1, s32 arg2) {
    Resource *temp_s0;
    Obj *temp_s0_2;
    Resource *temp_v0;

    temp_s0 = func_80041F0C(0x13, 0);
    temp_v0 = func_80041F0C(0xE, arg0);
    if (temp_v0 != 0) {
        temp_s0_2 = func_80041F6C(temp_v0);
        func_801C655C(temp_s0_2, func_80041F6C(temp_s0), 2, arg1, arg2);
    }
}

void func_801C764C(void) {
    s32 unused[8];
    s32 i, e, r;
    Mo *m;

    D_8006B43E = 0;
    func_80029C68(D_801C7F18);
    func_8002E5B8();
    func_801C75C4(0x72616E61, 0, 0);
    D_801C7FFC = func_80041F6C(func_80041F0C(0xE, 0x72616E61));
    e = (s32)func_80041F0C(0xE, 0x32616E61);
    D_801C8008 = e;
    m = func_80041F6C((Resource *)e);
    D_801C8000 = m;
    for (i = 0; i != m->h14; i++) {
        SVECTOR *v = &m->w4[i];
        r = func_80027684(v->vz, v->vx);
        if (SquareRoot0(v->vz * v->vz + v->vx * v->vx) < 0x1000) {
            s32 t, u;
            t = func_80025114(r) << 12;
            v->vx = t / 4096;
            u = func_80025044(r) << 12;
            v->vz = u / 4096;
        }
    }
    {
        Mo *q = func_80041F6C(func_80041F0C(0x13, 0));
        D_801C7F10 = q;
        q->h12 |= 1;
    }
    if (D_801C7FF4 == 0) {
        e = (s32)func_80041F0C(0xA, 0x616B7579);
        func_8003B8C8((Resource *)e);
        e = (s32)func_8003B2B0(func_80041F6C((Resource *)e));
        func_8003B134((void *)e, func_801C7548);
        D_801C7FF4 = (Tk *)e;
    }
    D_801C7FF8 = func_8003BD34(0, func_80041F0C(0xA, 0x676E6972));
}

void func_801C7848(Wk *wk) {
    SVECTOR cur, pos, rot;
    MATRIX m1, m0;
    SVECTOR a, b;
    Actor *obj;
    BattleChar *lk;
    SVECTOR *q, *r;

    if (D_1F800010 != 0) {
        lk = wk->o;
        obj = lk->actor;
        func_80031AC0(&m0, 3, 0);
        func_80031AC0(&m1, 4, 0);
        a.vx = m0.t[0];
        a.vy = m0.t[1];
        a.vz = m0.t[2];
        b.vx = m1.t[0];
        b.vy = m1.t[1];
        b.vz = m1.t[2];
        rot.vy = -func_80027684(a.vz - (obj->pos.vz >> 12), a.vx - (obj->pos.vx >> 12)) - 0x400;
        rot.vx = 0;
        rot.vz = 0;
        if (wk->dur != 0) {
        q = &wk->rot;
        r = &rot;
        cur.vx = q->vx + (r->vx - q->vx) * wk->t / wk->dur;
        cur.vy = q->vy + (r->vy - q->vy) * wk->t / wk->dur;
        cur.vz = q->vz + (r->vz - q->vz) * wk->t / wk->dur;
        cur.vx = obj->pos.vx >> 12;
        cur.vy = obj->pos.vy >> 12;
        cur.vz = obj->pos.vz >> 12;
        q = &cur;
        r = &lk->pos;
        pos.vx = q->vx + (r->vx - q->vx) * wk->t / wk->dur;
        pos.vy = q->vy + (r->vy - q->vy) * wk->t / wk->dur;
        pos.vz = q->vz + (r->vz - q->vz) * wk->t / wk->dur;
        }
        wk->t += D_1F800010;
        if (wk->t > wk->dur) {
            cur = rot;
            pos = lk->pos;
            func_80033F20(wk);
        }
        obj->pos.vx = pos.vx << 12;
        obj->pos.vy = pos.vy << 12;
        obj->pos.vz = pos.vz << 12;
        obj->rot.vy = cur.vy;
        obj->rot.vx = obj->rot.vz = 0;
    }
}

/* Orbit task: shrink the radius over the task's lifetime, spin and sink the model for
 * each elapsed tick, then place it on the circle around (cx, cz).
 * Note: with dur == 0 and the task still alive, the original uses r unset (stale $s2). */
void func_801C7B7C(Wk *o) {
    Actor *m;
    s32 r;
    s32 i;
    s16 n;

    if (D_1F800010 != 0) {
        m = o->o->actor;
        if (o->dur != 0) {
            r = o->w18 - o->w18 * o->t / o->dur;
        }
        o->t += D_1F800010;
        if (o->dur < o->t) {
            r = 0;
            func_80033F20(o);
        }
        n = D_1F800010;
        for (i = 0; i != n; i++) {
            o->ang += o->vel >> 4;
            o->vel += o->acc;
            m->pos.vy -= o->w14 << 6;
            o->w14 += o->w10;
            m->rot.vx += o->rot.vx;
            m->rot.vy += o->rot.vy;
            m->rot.vz += o->rot.vz;
        }
        m->pos.vx = r * func_80025114(o->ang);
        m->pos.vx += o->cx << 12;
        m->pos.vz = r * func_80025044(o->ang);
        m->pos.vz += o->cz << 12;
    }
}

void func_801C7D30(void) { SVECTOR v; if (D_801C7F10 != NULL) { v = D_801C7E14; SetRotMatrix(D_8007ED6C); SetTransMatrix(D_8007ED6C); groundDrawWithHole((Ground *)D_801C7F10, D_8007EE0C, (s16 *)&v); } }

void func_801C7DB8(void) {
    func_80029C94(D_801C7F18);
    if (D_801C7F10 != NULL) {
        D_801C7F10->h12 = (u16) (D_801C7F10->h12 & 0xFFFE);
    }
    func_8002C9C0(func_801C7548);
    D_8006B43E = 1;
}
