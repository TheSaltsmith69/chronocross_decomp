#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b3_b708(s32, s32) asm("func_8002CEB4");
void func_801C6534_b3_1C62AC_b708(void) asm("func_801C62AC");
void func_801C7A54_b3_1C7680_b708(void) asm("func_801C7680");
void func_801C7CF8_b3_1C78A8_b708(void) asm("func_801C78A8");
void func_801C5ECC_b3_b708(s32) asm("func_801C5ECC");
void func_801C6000_b3_b708(s32) asm("func_801C6000");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181 run the effects, anything else goes to the
 * default handler. Modes 0, 1, 0x180 and 0x181 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0x180:
        func_801C5ECC_b3_b708(arg1);
        break;
    case 0x181:
        func_801C6000_b3_b708(arg1);
        break;
    case 0:
        func_801C6534_b3_1C62AC_b708();
        break;
    case 1:
        func_801C7A54_b3_1C7680_b708();
        break;
    case 2:
        func_801C7CF8_b3_1C78A8_b708();
        ret = func_8002CEB4_b3_b708(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b3_b708(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mtx_h5ECC;
typedef struct {
    s32 y;
    s32 a;
    s32 x;
    s32 b, c, d;
    u8 pad[0x3F8 - 0x18];
} Part_h5ECC;
s32 *func_8003099C_h5ECC(s32) asm("func_8003099C");
void func_80094140_h5ECC(s32) asm("func_80094140");
void func_80094318_h5ECC(s32) asm("func_80094318");
void func_8009789C_h5ECC(s32, s32, Mtx_h5ECC *) asm("func_8009789C");
void func_801C739C_h5ECC(s32, Mtx_h5ECC *) asm("func_801C739C");
extern s32 *D_801C79E8_h5ECC asm("D_801C79E8");
extern Part_h5ECC D_801C7A1C_h5ECC[] asm("D_801C7A1C");
extern s32 D_801CC97C_h5ECC[] asm("D_801CC97C");
/* Set up the particle group named by the effect's slot: record its count, fetch the
 * camera, build the group matrix, then reset and place each of its particles. */
void func_801C5ECC(u8 *eff) {
    Mtx_h5ECC m;
    s32 slot;
    s32 cam;
    s32 *p;
    s32 i;

    slot = *(s16 *)(eff + 8);
    D_801CC97C_h5ECC[slot] = *(s16 *)(eff + 0xA);
    p = func_8003099C_h5ECC(0);
    cam = *p;
    D_801C79E8_h5ECC = p;
    func_80094140_h5ECC(cam);
    func_80094318_h5ECC(cam);
    func_8009789C_h5ECC(cam, D_801C7A1C_h5ECC[slot].y, &m);
    for (i = 0; i < D_801CC97C_h5ECC[slot]; i++) {
        Part_h5ECC *pt = &D_801C7A1C_h5ECC[slot * 6 + i];
        pt->a = 0;
        pt->x = *(s16 *)(eff + 4);
        pt->b = 0;
        pt->c = 0;
        pt->d = 0;
        pt->y = *(s16 *)(eff + 0xC);
        func_801C739C_h5ECC(slot * 6 + i, &m);
    }
}

typedef struct { u8 p[4]; u16 h4; u8 p1[2]; s16 h8, hA, hC, hE, h10, h12; } Ms_h6000;
typedef struct { s16 x, y, z, w; } Sv_h6000;
typedef struct { s32 x, y, z, w; } Vc_h6000;
typedef struct { s32 f0, f4, f8, fC, f10, f14; u8 p[0x20]; Sv_h6000 pos; u8 p1[0x3B8]; } Bm_h6000;
typedef struct { s32 w0; } Ob_h6000;
extern s32 D_801CC97C_h6000[] asm("D_801CC97C");
extern Bm_h6000 D_801C7A1C_h6000[] asm("D_801C7A1C");
extern s32 D_801C7A0C_h6000 asm("D_801C7A0C");
extern s32 D_801C7A10_h6000 asm("D_801C7A10");
extern Ob_h6000 *D_801C79E8_h6000 asm("D_801C79E8");
extern Vc_h6000 D_801CC9DC_h6000 asm("D_801CC9DC");
extern Ob_h6000 *func_800309D0_h6000(s32) asm("func_800309D0");
extern Ob_h6000 *func_8003099C_h6000(s32) asm("func_8003099C");
extern void func_8009789C_h6000(s32, s32, Vc_h6000 *) asm("func_8009789C");
extern s32 SquareRoot0_h6000(s32) asm("SquareRoot0");
extern s32 rand_h6000(void) asm("rand");
void func_801C6000(Ms_h6000 *a) {
    Vc_h6000 v;
    Vc_h6000 d;
    Sv_h6000 s;
    Vc_h6000 w;
    s32 k, i, n;

    n = a->h8;
    for (i = 0; i < D_801CC97C_h6000[n]; i++) {
        k = n * 6 + i;
        if (a->hC > 0) {
            D_801C7A1C_h6000[k].fC = a->hC;
        }
        D_801C7A1C_h6000[k].f10 = a->hA - rand_h6000() % 20;
        D_801C7A1C_h6000[k].f0 = a->h10;
do {
do {
do {
        D_801C7A1C_h6000[k].f14 = a->hE;
} while (0);
} while (0);
} while (0);
    }
    D_801C7A0C_h6000 = 0;
    D_801C7A10_h6000 = *(s16 *)&a->h4;
    if (a->hE == 1) {
        D_801C79E8_h6000 = func_800309D0_h6000(0);
        func_8009789C_h6000(D_801C79E8_h6000->w0, 0x10, &v);
        s = D_801C7A1C_h6000[0].pos;
        D_801CC9DC_h6000.x = v.x - s.x;
        D_801CC9DC_h6000.y = v.y - s.y;
        D_801CC9DC_h6000.z = v.z - s.z;
        D_801CC9DC_h6000.x /= D_801C7A10_h6000;
        D_801CC9DC_h6000.y /= D_801C7A10_h6000;
        D_801CC9DC_h6000.z /= D_801C7A10_h6000;
        D_801C79E8_h6000 = func_8003099C_h6000(0);
        func_8009789C_h6000(D_801C79E8_h6000->w0, a->h10, &w);
        d.x = v.x - w.x;
        d.y = v.y - w.y;
        d.z = v.z - w.z;
        D_801C7A1C_h6000[0].fC = (SquareRoot0_h6000(d.x * d.x + d.y * d.y + d.z * d.z) + 400) / 60;
    }
}

typedef struct { s32 x0; u8 pad[8]; s16 xC; u8 pad2[0xC]; u8 x1A; } O62AC_h62AC;
extern O62AC_h62AC *D_801C79E8_h62AC asm("D_801C79E8");
extern O62AC_h62AC *func_8003099C_h62AC() asm("func_8003099C");
extern O62AC_h62AC *func_800309D0_h62AC() asm("func_800309D0");
extern s32 D_801C7984_h62AC asm("D_801C7984");
extern s32 D_801C79BC_h62AC asm("D_801C79BC");
extern s32 D_801C79CC_h62AC[] asm("D_801C79CC");
extern s32 D_801C79E4_h62AC asm("D_801C79E4");
extern s32 D_801CC97C_h62AC[] asm("D_801CC97C");
extern u8 D_801C793C_h62AC[] asm("D_801C793C");
extern void func_80029C68_h62AC() asm("func_80029C68");
extern void func_8002E5B8_h62AC() asm("func_8002E5B8");
extern void func_8009B0D8_h62AC() asm("func_8009B0D8");
extern void func_801C750C_h62AC() asm("func_801C750C");
void func_801C62AC(void) {
    s32 i;
    O62AC_h62AC *p, *q;
    D_801C7984_h62AC = 0;
    p = func_8003099C_h62AC(0);
    D_801C79E8_h62AC = p;
    D_801C79BC_h62AC = p->x0;
    i = 0;
    while ((D_801C79E8_h62AC = func_800309D0_h62AC(i)) != 0) {
        D_801C79CC_h62AC[i] = D_801C79E8_h62AC->x0;
        i++;
    }
    D_801C79E4_h62AC = i;
    for (i = 0x13; i >= 0; i--) {
        D_801CC97C_h62AC[i] = 0;
    }
    func_80029C68_h62AC(D_801C793C_h62AC);
    func_8002E5B8_h62AC();
    q = func_8003099C_h62AC(0);
    D_801C79E8_h62AC = q;
    q->xC = 0x80;
    func_8009B0D8_h62AC(q->x0, 0x80, q->x1A);
}

void func_801C6394(u8 *arg0)
{
  s32 var_v1;
  u8 *var_a0;
  var_v1 = 0;
  do
  {
    *((s16 *) ((char *) (arg0) + var_v1 * 0x10)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 2)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 4)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 8)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 0xA)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 0xC)) = 0;
    var_v1 += 1;
  }
  while (var_v1 < 0x3C);
}

/* near-twin of func_801C66A8 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_d;
typedef struct { Vec_d p; u8 pad8[8]; } Node_d;
/* Squared length of the segment from node N-1 to node N; -1 for the first node. */
s32 func_801C63C8(Node_d *nodes, s32 n) {
    Vec_d d;

    if (n == 0) {
        return -1;
    }
    d.x = nodes[n - 1].p.x - nodes[n].p.x;
    d.y = nodes[n - 1].p.y - nodes[n].p.y;
    d.z = nodes[n - 1].p.z - nodes[n].p.z;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

s32 func_801C6464(u8 *arg0, s32 arg1) {
    s16 v[4];
    u8 *a;

    a = (u8 *)(arg1 * 16 + (s32)arg0);
    arg0 = a + 0x10;
    v[0] = *(u16 *)arg0 - *(u16 *)a;
    v[1] = *(u16 *)(arg0 + 2) - *(u16 *)(a + 2);
    v[2] = *(u16 *)(arg0 + 4) - *(u16 *)(a + 4);
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

s32 func_801C63C8_b32(s32, s32) asm("func_801C63C8");
s32 func_801C64F0(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 == 0) {
        return -1;
    }
    return func_801C63C8_b32(arg0, arg2) >= arg1;
}

typedef struct { s16 vx, vy, vz, pad; } SVec_n4;
typedef struct { SVec_n4 p; u8 pad[8]; } Node_n4;
s32 func_801C63C8_n4(Node_n4 *, s32) asm("func_801C63C8");
s32 SquareRoot0_n4(s32) asm("SquareRoot0");

/* Pulls node i to exactly `len` away from node i - 1, along the line between them; -1 for the
   first node (otherwise no return value, as in the original). */
s32 func_801C6530(Node_n4 *nodes, s32 len, s32 i) {
    SVec_n4 b;
    SVec_n4 a;
    SVec_n4 d;
    s32 scale;

    if (i == 0) {
        return -1;
    }
    a = nodes[i].p;
    b = nodes[i - 1].p;
    d.vx = a.vx - b.vx;
    d.vy = a.vy - b.vy;
    d.vz = a.vz - b.vz;
    scale = (len << 12) / SquareRoot0_n4(func_801C63C8_n4(nodes, i));
    d.vx = (d.vx * scale) >> 12;
    d.vy = (d.vy * scale) >> 12;
    d.vz = (d.vz * scale) >> 12;
    nodes[i].p.vx = b.vx + d.vx;
    nodes[i].p.vy = b.vy + d.vy;
    nodes[i].p.vz = b.vz + d.vz;
}

typedef struct { s16 vx, vy, vz, pad; } SVec_m4;
typedef struct { SVec_m4 p; u8 pad[8]; } Node_m4;
s32 func_801C6464_m4(Node_m4 *, s32) asm("func_801C6464");
s32 SquareRoot0_m4(s32) asm("SquareRoot0");

/* Pulls node i to exactly `len` away from node i + 1, along the line between them. */
void func_801C6678(Node_m4 *nodes, s32 len, s32 i) {
    SVec_m4 b;
    SVec_m4 a;
    SVec_m4 d;
    s32 scale;

    a = nodes[i].p;
    b = nodes[i + 1].p;
    d.vx = a.vx - b.vx;
    d.vy = a.vy - b.vy;
    d.vz = a.vz - b.vz;
    scale = (len << 12) / SquareRoot0_m4(func_801C6464_m4(nodes, i));
    d.vx = (d.vx * scale) >> 12;
    d.vy = (d.vy * scale) >> 12;
    d.vz = (d.vz * scale) >> 12;
    nodes[i].p.vx = b.vx + d.vx;
    nodes[i].p.vy = b.vy + d.vy;
    nodes[i].p.vz = b.vz + d.vz;
}

typedef struct { s16 x, y, z, pad; } Vec_h67B0;
typedef struct { Vec_h67B0 p; Vec_h67B0 v; } Part_h67B0;
extern s16 D_1F800010_h67B0 asm("D_1F800010");
extern Vec_h67B0 D_801CCB3C_h67B0 asm("D_801CC9CC");
void func_801C63A4_h67B0(Part_h67B0 *, s32, s32) asm("func_801C6530");
/* Particle step: head snaps to ORIGIN, the rest move by their velocity plus gravity, then update. */
void func_801C67B0(Part_h67B0 *parts, s32 arg1, s32 grav, Vec_h67B0 *origin) {
    Vec_h67B0 d;
    s32 i;

    d.x = D_801CCB3C_h67B0.x - origin->x;
    d.y = D_801CCB3C_h67B0.y - origin->y;
    d.z = D_801CCB3C_h67B0.z - origin->z;
    parts->p = *origin;
    for (i = 1; i < 0x3C; i++) {
        parts[i].p.y += grav * D_1F800010_h67B0;
        parts[i].p.x += parts[i].v.x;
        parts[i].p.y += parts[i].v.y;
        parts[i].p.z += parts[i].v.z;
        func_801C63A4_h67B0(parts, arg1, i);
    }
}

/* near-twin of func_801C6744 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_m3;
typedef struct { Vec_m3 p; Vec_m3 v; } Part_m3;
extern s16 D_1F800010_m3_b716 asm("D_1F800010");
extern Vec_m3 D_801CCB3C_m3_1CC9CC_b716 asm("D_801CC9CC");
void func_801C63A4_m3_1C6530_b716(Part_m3 *, s32, s32) asm("func_801C6530");
/* Particle step: head snaps to ORIGIN, the rest move by their velocity plus gravity, then update. */
void func_801C68D0(Part_m3 *parts, s32 arg1, s32 grav, Vec_m3 *origin) {
    Vec_m3 d;
    s32 i;

    d.x = D_801CCB3C_m3_1CC9CC_b716.x - origin->x;
    d.y = D_801CCB3C_m3_1CC9CC_b716.y - origin->y;
    d.z = D_801CCB3C_m3_1CC9CC_b716.z - origin->z;
    parts->p = *origin;
    for (i = 1; i < 0x3B; i++) {
        parts[i].p.y += grav * D_1F800010_m3_b716;
        parts[i].p.x += parts[i].v.x;
        parts[i].p.y += parts[i].v.y;
        parts[i].p.z += parts[i].v.z;
        func_801C63A4_m3_1C6530_b716(parts, arg1, i);
    }
}

/* near-twin of func_801C6864 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_t;
extern Vec_t D_801CCB3C_b1_1CC9CC_b701 asm("D_801CC9CC");
void func_801C64EC_t_b1_1C6678_b701(Vec_t *, s32, s32) asm("func_801C6678");
/* Particle trail: particles 58..1 follow the one before them, then the head moves to ORIGIN. */
void func_801C69F0(Vec_t *parts, s32 arg1, s32 arg2, Vec_t *origin) {
    Vec_t d;
    s32 i;

    d.x = D_801CCB3C_b1_1CC9CC_b701.x - origin->x;
    d.y = D_801CCB3C_b1_1CC9CC_b701.y - origin->y;
    d.z = D_801CCB3C_b1_1CC9CC_b701.z - origin->z;
    for (i = 0x3A; i > 0; i--) {
        func_801C64EC_t_b1_1C6678_b701(parts, arg1, i);
    }
    *parts = *origin;
}

/* near-twin of func_801C6D88 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_r6;
typedef struct { u16 vx, vy, vz, pad; } UVec_r6;
typedef struct { SVec_r6 pos; UVec_r6 vel; } RopePt_r6;
void func_801C6958_r6_1C6678_b702(RopePt_r6 *, s32, s32) asm("func_801C6678");
extern SVec_r6 D_801CCE34_r6_1CC9CC_b702 asm("D_801CC9CC");
extern s16 D_1F800010_r6_b702 asm("D_1F800010");
/* Step the rope: integrate each point (gravity on Y), let func_801C6678 apply the
 * link constraints, recompute velocities from the move, then pin the end point. */
void func_801C6AA8(RopePt_r6 *pts, s32 arg1, s32 gravity, SVec_r6 *anchor) {
    SVec_r6 d;
    SVec_r6 old;
    RopePt_r6 *p;
    s32 i;
    s16 dt;
    s32 dx, dy, vy, dz;
    u16 g;

    d.vx = D_801CCE34_r6_1CC9CC_b702.vx - anchor->vx;
    d.vy = D_801CCE34_r6_1CC9CC_b702.vy - anchor->vy;
    d.vz = D_801CCE34_r6_1CC9CC_b702.vz - anchor->vz;
    for (i = 58; i >= 0; i--) {
        p = &pts[i];
        old = p->pos;
        dy = gravity * D_1F800010_r6_b702;
        g = D_1F800010_r6_b702;
        dx = p->vel.vx * g;
        dz = p->vel.vz * g;
        vy = p->vel.vy * g;
        p->pos.vy += dy;
        p->pos.vx += dx;
        p->pos.vz += dz;
        p->pos.vy += vy;
        func_801C6958_r6_1C6678_b702(pts, arg1, i);
        dt = D_1F800010_r6_b702;
        if (dt != 0) {
            p->vel.vx = (p->pos.vx - old.vx) / dt >> 1;
            p->vel.vy = (p->pos.vy - old.vy) / dt >> 1;
            p->vel.vz = (p->pos.vz - old.vz) / dt >> 1;
        }
    }
    pts[59].pos = *anchor;
}

typedef struct { s16 vx, vy, vz, pad; } SVec_h6C94;
typedef struct { u16 vx, vy, vz, pad; } UVec_h6C94;
typedef struct { SVec_h6C94 pos; UVec_h6C94 vel; } RopePt_h6C94;
void func_801C6678_h6C94(RopePt_h6C94 *, s32, s32) asm("func_801C6678");
extern SVec_h6C94 D_801CC9CC_h6C94 asm("D_801CC9CC");
extern s16 D_1F800010_h6C94 asm("D_1F800010");
/* Step the rope: integrate each point (gravity on Y), let func_801C6678 apply the
 * link constraints, recompute velocities from the move, then pin the end point. */
void func_801C6C94(RopePt_h6C94 *pts, s32 arg1, s32 gravity, SVec_h6C94 *anchor) {
    SVec_h6C94 d;
    SVec_h6C94 old;
    RopePt_h6C94 *p;
    s32 i;
    s16 dt;
    s32 dx, dy, vy, dz;
    u16 g;

    d.vx = D_801CC9CC_h6C94.vx - anchor->vx;
    d.vy = D_801CC9CC_h6C94.vy - anchor->vy;
    d.vz = D_801CC9CC_h6C94.vz - anchor->vz;
    for (i = 58; i >= 0; i--) {
        p = &pts[i];
        old = p->pos;
        dy = gravity * D_1F800010_h6C94;
        g = D_1F800010_h6C94;
        dx = p->vel.vx * g;
        dz = p->vel.vz * g;
        vy = p->vel.vy * g;
        p->pos.vy += dy;
        p->pos.vx += dx;
        p->pos.vz += dz;
        p->pos.vy += vy;
        func_801C6678_h6C94(pts, arg1, i);
        dt = D_1F800010_h6C94;
        if (dt != 0) {
            p->vel.vx = (p->pos.vx - old.vx) / dt >> 1;
            p->vel.vy = (p->pos.vy - old.vy) / dt >> 1;
            p->vel.vz = (p->pos.vz - old.vz) / dt >> 1;
        }
    }
    pts[59].pos = *anchor;
}

typedef struct { s16 x, y, z, w; } S4_h6E80;
typedef struct { s32 x, y, z, w; } V4_h6E80;
typedef struct { S4_h6E80 p, v; } El_h6E80;
extern void func_801C6E80_h6E80(El_h6E80 *, s32, s32, S4_h6E80 *) asm("func_801C6E80");
extern s16 D_1F800010_h6E80 asm("D_1F800010");
extern s32 D_801C7A0C_h6E80 asm("D_801C7A0C");
extern s32 D_801C7A10_h6E80 asm("D_801C7A10");
extern V4_h6E80 D_801CC9DC_h6E80 asm("D_801CC9DC");
extern s32 **func_800309D0_h6E80(s32) asm("func_800309D0");
extern s32 **D_801C79E8_h6E80 asm("D_801C79E8");
extern void func_8009789C_h6E80(s32 *, s32, V4_h6E80 *) asm("func_8009789C");
extern void func_801C6530_h6E80(El_h6E80 *, s32, s32) asm("func_801C6530");
extern void func_801C6678_h6E80(El_h6E80 *, s32, s32) asm("func_801C6678");
void func_801C6E80_h6E80(El_h6E80 *e, s32 a, s32 g, S4_h6E80 *t) {
    V4_h6E80 v;
    S4_h6E80 o;
    s32 i;
    s32 **q;
    s32 *w;

    e[0x3B].p = *t;
    if (D_801C7A0C_h6E80 < D_801C7A10_h6E80) {
        e[0].p.y += D_801CC9DC_h6E80.y * D_1F800010_h6E80;
        e[0].p.x += D_801CC9DC_h6E80.x * D_1F800010_h6E80;
        e[0].p.z += D_801CC9DC_h6E80.z * D_1F800010_h6E80;
    } else {
        q = func_800309D0_h6E80(0);
        w = *q;
        D_801C79E8_h6E80 = q;
        func_8009789C_h6E80(w, 0x10, &v);
        e[0].p.x = v.x;
        e[0].p.y = v.y;
        e[0].p.z = v.z;
    }
    for (i = 1; i < 0x3A; i++) {
        o = e[i].p;
        e[i].p.y += g * D_1F800010_h6E80;
        e[i].p.x += e[i].v.x * D_1F800010_h6E80;
        e[i].p.y += e[i].v.y * D_1F800010_h6E80;
        e[i].p.z += e[i].v.z * D_1F800010_h6E80;
        func_801C6530_h6E80(e, a, i);
        if (D_1F800010_h6E80 != 0) {
            e[i].v.x = (e[i].p.x - o.x) / D_1F800010_h6E80 >> 1;
            e[i].v.y = (e[i].p.y - o.y) / D_1F800010_h6E80 >> 1;
            e[i].v.z = (e[i].p.z - o.z) / D_1F800010_h6E80 >> 1;
        }
    }
    for (i = 0x3A; i > 0; i--) {
        o = e[i].p;
        e[i].p.y += g * D_1F800010_h6E80;
        e[i].p.x += e[i].v.x * D_1F800010_h6E80;
        e[i].p.y += e[i].v.y * D_1F800010_h6E80;
        e[i].p.z += e[i].v.z * D_1F800010_h6E80;
        func_801C6678_h6E80(e, a, i);
    }
}

typedef struct { s16 x, y, z, w; s32 q[2]; } Pt_h71A0;
typedef struct { u8 p[3]; u8 len; u8 r0, g0, b0, code; s32 xy0; u8 r1, g1, b1, p1; s32 xy1; } Ln_h71A0;
typedef struct { u8 p[3]; u8 len; u32 c; } Dm_h71A0;
extern s32 rand_h71A0(void) asm("rand");
extern void *D_8007ED6C_h71A0 asm("D_8007ED6C");
extern void SetRotMatrix_h71A0(void *) asm("SetRotMatrix");
extern void SetTransMatrix_h71A0(void *) asm("SetTransMatrix");
extern s32 RotTransPers_h71A0(Pt_h71A0 *, s32 *, s32 *, s32 *) asm("RotTransPers");
extern s32 D_800A1204_h71A0 asm("D_800A1204");
extern void func_80011474_h71A0(void *, s32) asm("func_80011474");
extern void AddPrim_h71A0(s32 *, void *) asm("AddPrim");
typedef struct { u8 p[0x14]; u8 *w14; } Sp_h71A0;
#define D_1F800014 (sp->w14)
void func_801C71A0(Pt_h71A0 *a, s32 *ot) {
    s32 p, flag;
    s32 dir, cnt, i, mx;
    Sp_h71A0 *sp;
    u32 v, old, z;
    Ln_h71A0 *l;
    Dm_h71A0 *d;

    cnt = 0;
    dir = 1;
    v = (rand_h71A0() % 10) * 10 + 0x300;
    SetRotMatrix_h71A0(D_8007ED6C_h71A0);
    SetTransMatrix_h71A0(D_8007ED6C_h71A0);
    mx = 12;
    i = 0;
    sp = (Sp_h71A0 *)0x1F800000;
    for (; i < 0x3B; i++, cnt++) {
        old = v;
        if (dir) {
            v -= 0x15;
        } else {
            v += 0x15;
        }
        if (cnt > mx) {
            if (dir == 0) {
                dir = 1;
            } else {
                dir = 0;
            }
            cnt = 0;
        }
        l = (Ln_h71A0 *)D_1F800014;
        D_1F800014 = (u8 *)(l + 1);
        z = (u32)(RotTransPers_h71A0(&a[i], &l->xy0, &p, &flag) + RotTransPers_h71A0(&a[i + 1], &l->xy1, &p, &flag)) >> 1;
        z >>= D_800A1204_h71A0;
        l->len = 4;
        l->code = 0x50;
        l->r0 = old >> 4;
        l->g0 = old >> 4;
        l->b0 = old >> 4;
        l->r1 = v >> 4;
        l->g1 = v >> 4;
        l->b1 = v >> 4;
        func_80011474_h71A0(l, 3);
        AddPrim_h71A0(&ot[z], l);
        d = (Dm_h71A0 *)D_1F800014;
        D_1F800014 = (u8 *)(d + 1);
        d->len = 1;
        d->c = 0xE1000220;
        AddPrim_h71A0(&ot[z], d);
    }
}

extern u8 D_801C7A1C_b23[] asm("D_801C7A1C");
void func_801C739C(s32 arg0, u8 *arg1) {
    s32 i;
    u8 *base;
    s32 o;
    u8 *e;

    i = 0;
    base = D_801C7A1C_b23;
    o = arg0 * 0x3F8;
    do {
        e = (u8 *)o + (s32)base;
        *(u16 *)(e + 0x38) = *(u16 *)arg1;
        *(u16 *)(e + 0x3A) = *(u16 *)(arg1 + 4);
        *(u16 *)(e + 0x3C) = *(u16 *)(arg1 + 8);
        *(s16 *)(e + 0x40) = 0;
        *(s16 *)(e + 0x42) = 0;
        *(s16 *)(e + 0x44) = 0;
        o += 0x10;
        i++;
    } while (i < 0x3C);
}

typedef struct { s16 vx, vy, vz, pad; } SVec_h73F8;
typedef struct { s32 vx, vy, vz, pad; } Vec_h73F8;
typedef struct { SVec_h73F8 pos; s32 pad[2]; } Trail_h73F8;
typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x10];
    SVec_h73F8 pos;
    s32 vx, vy, vz;
    s32 pad2C;
    s32 active;
    s32 life;
    Trail_h73F8 trail[60];
} Beam_h73F8;
void func_80094140_h73F8(s32) asm("func_80094140");
void func_80094318_h73F8(s32) asm("func_80094318");
void func_8009789C_h73F8(s32, s32, Vec_h73F8 *) asm("func_8009789C");
s32 SquareRoot0_h73F8(s32) asm("SquareRoot0");
extern s32 D_801C798C_h73F8 asm("D_801C798C");
extern s32 D_801C79BC_h73F8 asm("D_801C79BC");
extern s32 D_801C79CC_h73F8[] asm("D_801C79CC");
extern Beam_h73F8 D_801C7A1C_h73F8[] asm("D_801C7A1C");
/* Launch beam `slot`: start at joint 7 of model D_801C79BC_h73F8, aim at joint 16 of the
 * slot's model over 700 steps, fill its trail with the start point and set its life. */
void func_801C73F8(s32 slot) {
    SVec_h73F8 to;
    SVec_h73F8 from;
    u8 unused[24];
    Vec_h73F8 v;
    s32 dx, dy, dz;
    s32 dist;
    s32 i;

    func_80094140_h73F8(D_801C79CC_h73F8[slot]);
    func_80094318_h73F8(D_801C79CC_h73F8[slot]);
    func_8009789C_h73F8(D_801C79CC_h73F8[slot], 16, &v);
    to.vx = v.vx;
    to.vy = v.vy;
    to.vz = v.vz;
    func_80094140_h73F8(D_801C79BC_h73F8);
    func_80094318_h73F8(D_801C79BC_h73F8);
    func_8009789C_h73F8(D_801C79BC_h73F8, 7, &v);
    from.vx = v.vx;
    from.vy = v.vy;
    from.vz = v.vz;
    D_801C7A1C_h73F8[slot].vx = ((to.vx - from.vx) << 12) / 700;
    D_801C7A1C_h73F8[slot].vy = ((to.vy - from.vy) << 12) / 700;
    D_801C7A1C_h73F8[slot].vz = ((to.vz - from.vz) << 12) / 700;
    D_801C7A1C_h73F8[slot].pos = from;
    dx = to.vx - from.vx;
    dy = to.vy - from.vy;
    dz = to.vz - from.vz;
    dist = SquareRoot0_h73F8(dx * dx + dy * dy + dz * dz);
    D_801C798C_h73F8 = dist / 120;
    for (i = 0; i < 60; i++) {
        D_801C7A1C_h73F8[slot].trail[i].pos = from;
    }
    D_801C7A1C_h73F8[slot].f4 = 0;
    D_801C7A1C_h73F8[slot].active = 1;
    D_801C7A1C_h73F8[slot].life = (dist - 100) / 10000;
}

typedef struct { s16 x, y, z, w; } S4_h7680;
typedef struct { s32 x, y, z, w; } V4_h7680;
typedef struct { s32 w0, w4, w8, wC, w10, w14; u8 p[0x20]; V4_h7680 v38; u8 p1[0x3B0]; } El_h7680;
extern s16 D_1F800010_h7680 asm("D_1F800010");
extern s32 D_801C7984_h7680 asm("D_801C7984");
extern s32 D_801CC97C_h7680[] asm("D_801CC97C");
extern El_h7680 D_801C7A1C_h7680[] asm("D_801C7A1C");
extern s32 D_801C79BC_h7680 asm("D_801C79BC");
extern void func_80094140_h7680(s32) asm("func_80094140");
extern void func_80094318_h7680(s32) asm("func_80094318");
extern void func_8009789C_h7680(s32, s32, V4_h7680 *) asm("func_8009789C");
extern V4_h7680 D_801C79AC_h7680 asm("D_801C79AC");
extern s32 D_8007EE0C_h7680 asm("D_8007EE0C");
extern void func_801C6AA8_h7680(V4_h7680 *, s32, s32, S4_h7680 *) asm("func_801C6AA8");
extern void func_801C6E80_h7680(V4_h7680 *, s32, s32, S4_h7680 *) asm("func_801C6E80");
extern void func_801C71A0_h7680(V4_h7680 *, s32) asm("func_801C71A0");
extern s32 D_801C7A0C_h7680 asm("D_801C7A0C");
void func_801C7680(void) {
    S4_h7680 s;
    s32 unused[4];
    V4_h7680 v;
    s32 i, j, k;

    D_801C7984_h7680 += D_1F800010_h7680;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < D_801CC97C_h7680[i]; j++) {
            k = i * 6 + j;
            D_801C7A1C_h7680[k].w4 += D_1F800010_h7680;
            if (D_801C7A1C_h7680[k].w8 < D_801C7A1C_h7680[k].w4) {
                D_801CC97C_h7680[i] = 0;
            }
            func_80094140_h7680(D_801C79BC_h7680);
            func_80094318_h7680(D_801C79BC_h7680);
            func_8009789C_h7680(D_801C79BC_h7680, D_801C7A1C_h7680[k].w0, &v);
            s.x = v.x;
            s.y = v.y;
            s.z = v.z;
            switch (D_801C7A1C_h7680[k].w14) {
            case 0:
                func_801C6AA8_h7680(&D_801C7A1C_h7680[k].v38, D_801C7A1C_h7680[k].wC, D_801C7A1C_h7680[k].w10, &s);
                break;
            case 1:
                D_801C7A0C_h7680 += D_1F800010_h7680;
                func_801C6E80_h7680(&D_801C7A1C_h7680[k].v38, D_801C7A1C_h7680[k].wC, D_801C7A1C_h7680[k].w10, &s);
                break;
            }
            func_801C71A0_h7680(&D_801C7A1C_h7680[k].v38, D_8007EE0C_h7680);
        }
    }
    if (D_1F800010_h7680 != 0) {
        D_801C79AC_h7680 = v;
    }
}

s32 func_80029C94_b176(s32 *) asm("func_80029C94");
extern s32 D_801C793C_b176 asm("D_801C793C");

void func_801C78A8(void) {
    func_80029C94_b176(&D_801C793C_b176);
}
