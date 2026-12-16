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

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C5ECC);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C6000);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C62AC);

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

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C67B0);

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

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C6C94);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C6E80);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C71A0);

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

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C73F8);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C7680);

s32 func_80029C94_b176(s32 *) asm("func_80029C94");
extern s32 D_801C793C_b176 asm("D_801C793C");

void func_801C78A8(void) {
    func_80029C94_b176(&D_801C793C_b176);
}
