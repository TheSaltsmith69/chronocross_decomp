#include "common.h"

s32 func_8002CEB4_b3(s32, s32) asm("func_8002CEB4");
void func_801C6534_b3(void) asm("func_801C6534");
void func_801C7A54_b3(void) asm("func_801C7A54");
void func_801C7CF8_b3(void) asm("func_801C7CF8");
void func_801C5ECC_b3(s32) asm("func_801C5ECC");
void func_801C6000_b3(s32) asm("func_801C6000");

/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181 run the effects, anything else goes to the
 * default handler. Modes 0, 1, 0x180 and 0x181 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0x180:
        func_801C5ECC_b3(arg1);
        break;
    case 0x181:
        func_801C6000_b3(arg1);
        break;
    case 0:
        func_801C6534_b3();
        break;
    case 1:
        func_801C7A54_b3();
        break;
    case 2:
        func_801C7CF8_b3();
        ret = func_8002CEB4_b3(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b3(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mtx_m6;
typedef struct {
    s32 y;
    s32 a;
    s32 x;
    s32 b, c, d;
    u8 pad[0x3F8 - 0x18];
} Part_m6;
s32 *func_8003099C_m6(s32) asm("func_8003099C");
void func_80094140_m6(s32) asm("func_80094140");
void func_80094318_m6(s32) asm("func_80094318");
void func_8009789C_m6(s32, s32, Mtx_m6 *) asm("func_8009789C");
void func_801C7770_m6(s32, Mtx_m6 *) asm("func_801C7770");
extern s32 *D_801C7E50_m6 asm("D_801C7E50");
extern Part_m6 D_801C7E84_m6[] asm("D_801C7E84");
extern s32 D_801CCDE4_m6[] asm("D_801CCDE4");

/* Set up the particle group named by the effect's slot: record its count, fetch the
 * camera, build the group matrix, then reset and place each of its particles. */
void func_801C5ECC(u8 *eff) {
    Mtx_m6 m;
    s32 slot;
    s32 cam;
    s32 *p;
    s32 i;

    slot = *(s16 *)(eff + 8);
    D_801CCDE4_m6[slot] = *(s16 *)(eff + 0xA);
    p = func_8003099C_m6(0);
    cam = *p;
    D_801C7E50_m6 = p;
    func_80094140_m6(cam);
    func_80094318_m6(cam);
    func_8009789C_m6(cam, D_801C7E84_m6[slot].y, &m);
    for (i = 0; i < D_801CCDE4_m6[slot]; i++) {
        Part_m6 *pt = &D_801C7E84_m6[slot * 6 + i];
        pt->a = 0;
        pt->x = *(s16 *)(eff + 4);
        pt->b = 0;
        pt->c = 0;
        pt->d = 0;
        pt->y = *(s16 *)(eff + 0xC);
        func_801C7770_m6(slot * 6 + i, &m);
    }
}

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C6000);

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C6254);

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C6534);

void func_801C6674(u8 *arg0)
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

typedef struct { s16 x, y, z, pad; } Vec_d;
typedef struct { Vec_d p; u8 pad8[8]; } Node_d;

/* Squared length of the segment from node N-1 to node N; -1 for the first node. */
s32 func_801C66A8(Node_d *nodes, s32 n) {
    Vec_d d;

    if (n == 0) {
        return -1;
    }
    d.x = nodes[n - 1].p.x - nodes[n].p.x;
    d.y = nodes[n - 1].p.y - nodes[n].p.y;
    d.z = nodes[n - 1].p.z - nodes[n].p.z;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

s32 func_801C6744(u8 *arg0, s32 arg1) {
    s16 v[4];
    u8 *a;

    a = (u8 *)(arg1 * 16 + (s32)arg0);
    arg0 = a + 0x10;
    v[0] = *(u16 *)arg0 - *(u16 *)a;
    v[1] = *(u16 *)(arg0 + 2) - *(u16 *)(a + 2);
    v[2] = *(u16 *)(arg0 + 4) - *(u16 *)(a + 4);
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

s32 func_801C66A8_b33(s32, s32) asm("func_801C66A8");
s32 func_801C67D0(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 == 0) {
        return -1;
    }
    return func_801C66A8_b33(arg0, arg2) >= arg1;
}

/* near-twin of func_801C6530 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_n4;
typedef struct { SVec_n4 p; u8 pad[8]; } Node_n4;
s32 func_801C63C8_n4_1C66A8_b708(Node_n4 *, s32) asm("func_801C66A8");
s32 SquareRoot0_n4_b708(s32) asm("SquareRoot0");
/* Pulls node i to exactly `len` away from node i - 1, along the line between them; -1 for the
   first node (otherwise no return value, as in the original). */
s32 func_801C6810(Node_n4 *nodes, s32 len, s32 i) {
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
    scale = (len << 12) / SquareRoot0_n4_b708(func_801C63C8_n4_1C66A8_b708(nodes, i));
    d.vx = (d.vx * scale) >> 12;
    d.vy = (d.vy * scale) >> 12;
    d.vz = (d.vz * scale) >> 12;
    nodes[i].p.vx = b.vx + d.vx;
    nodes[i].p.vy = b.vy + d.vy;
    nodes[i].p.vz = b.vz + d.vz;
}

/* near-twin of func_801C6678 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_m4;
typedef struct { SVec_m4 p; u8 pad[8]; } Node_m4;
s32 func_801C6464_m4_1C6744_b718(Node_m4 *, s32) asm("func_801C6744");
s32 SquareRoot0_m4_b718(s32) asm("SquareRoot0");
/* Pulls node i to exactly `len` away from node i + 1, along the line between them. */
void func_801C6958(Node_m4 *nodes, s32 len, s32 i) {
    SVec_m4 b;
    SVec_m4 a;
    SVec_m4 d;
    s32 scale;

    a = nodes[i].p;
    b = nodes[i + 1].p;
    d.vx = a.vx - b.vx;
    d.vy = a.vy - b.vy;
    d.vz = a.vz - b.vz;
    scale = (len << 12) / SquareRoot0_m4_b718(func_801C6464_m4_1C6744_b718(nodes, i));
    d.vx = (d.vx * scale) >> 12;
    d.vy = (d.vy * scale) >> 12;
    d.vz = (d.vz * scale) >> 12;
    nodes[i].p.vx = b.vx + d.vx;
    nodes[i].p.vy = b.vy + d.vy;
    nodes[i].p.vz = b.vz + d.vz;
}

/* near-twin of func_801C6744 (1 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_m3;
typedef struct { Vec_m3 p; Vec_m3 v; } Part_m3;
extern s16 D_1F800010_m3_b719 asm("D_1F800010");
extern Vec_m3 D_801CCB3C_m3_1CCE34_b719 asm("D_801CCE34");
void func_801C63A4_m3_1C6810_b719(Part_m3 *, s32, s32) asm("func_801C6810");
/* Particle step: head snaps to ORIGIN, the rest move by their velocity plus gravity, then update. */
void func_801C6A90(Part_m3 *parts, s32 arg1, s32 grav, Vec_m3 *origin) {
    Vec_m3 d;
    s32 i;

    d.x = D_801CCB3C_m3_1CCE34_b719.x - origin->x;
    d.y = D_801CCB3C_m3_1CCE34_b719.y - origin->y;
    d.z = D_801CCB3C_m3_1CCE34_b719.z - origin->z;
    parts->p = *origin;
    for (i = 1; i < 0x3C; i++) {
        parts[i].p.y += grav * D_1F800010_m3_b719;
        parts[i].p.x += parts[i].v.x;
        parts[i].p.y += parts[i].v.y;
        parts[i].p.z += parts[i].v.z;
        func_801C63A4_m3_1C6810_b719(parts, arg1, i);
    }
}

typedef struct { s16 x, y, z, pad; } Vec_h6BB0;
typedef struct { Vec_h6BB0 p; Vec_h6BB0 v; } Part_h6BB0;
extern s16 D_1F800010_h6BB0 asm("D_1F800010");
extern Vec_h6BB0 D_801CCE34_h6BB0 asm("D_801CCE34");
void func_801C6810_h6BB0(Part_h6BB0 *, s32, s32) asm("func_801C6810");
/* Particle step: head snaps to ORIGIN, the rest move by their velocity plus gravity, then update. */
void func_801C6BB0(Part_h6BB0 *parts, s32 arg1, s32 grav, Vec_h6BB0 *origin) {
    Vec_h6BB0 d;
    s32 i;

    d.x = D_801CCE34_h6BB0.x - origin->x;
    d.y = D_801CCE34_h6BB0.y - origin->y;
    d.z = D_801CCE34_h6BB0.z - origin->z;
    parts->p = *origin;
    for (i = 1; i < 0x3B; i++) {
        parts[i].p.y += grav * D_1F800010_h6BB0;
        parts[i].p.x += parts[i].v.x;
        parts[i].p.y += parts[i].v.y;
        parts[i].p.z += parts[i].v.z;
        func_801C6810_h6BB0(parts, arg1, i);
    }
}

/* near-twin of func_801C6864 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_t;
extern Vec_t D_801CCB3C_b1_1CCE34_b702 asm("D_801CCE34");
void func_801C64EC_t_b1_1C6958_b702(Vec_t *, s32, s32) asm("func_801C6958");
/* Particle trail: particles 58..1 follow the one before them, then the head moves to ORIGIN. */
void func_801C6CD0(Vec_t *parts, s32 arg1, s32 arg2, Vec_t *origin) {
    Vec_t d;
    s32 i;

    d.x = D_801CCB3C_b1_1CCE34_b702.x - origin->x;
    d.y = D_801CCB3C_b1_1CCE34_b702.y - origin->y;
    d.z = D_801CCB3C_b1_1CCE34_b702.z - origin->z;
    for (i = 0x3A; i > 0; i--) {
        func_801C64EC_t_b1_1C6958_b702(parts, arg1, i);
    }
    *parts = *origin;
}

typedef struct { s16 vx, vy, vz, pad; } SVec_r6;
typedef struct { u16 vx, vy, vz, pad; } UVec_r6;
typedef struct { SVec_r6 pos; UVec_r6 vel; } RopePt_r6;
void func_801C6958_r6(RopePt_r6 *, s32, s32) asm("func_801C6958");
extern SVec_r6 D_801CCE34_r6 asm("D_801CCE34");
extern s16 D_1F800010_r6 asm("D_1F800010");

/* Step the rope: integrate each point (gravity on Y), let func_801C6958 apply the
 * link constraints, recompute velocities from the move, then pin the end point. */
void func_801C6D88(RopePt_r6 *pts, s32 arg1, s32 gravity, SVec_r6 *anchor) {
    SVec_r6 d;
    SVec_r6 old;
    RopePt_r6 *p;
    s32 i;
    s16 dt;
    s32 dx, dy, vy, dz;
    u16 g;

    d.vx = D_801CCE34_r6.vx - anchor->vx;
    d.vy = D_801CCE34_r6.vy - anchor->vy;
    d.vz = D_801CCE34_r6.vz - anchor->vz;
    for (i = 58; i >= 0; i--) {
        p = &pts[i];
        old = p->pos;
        dy = gravity * D_1F800010_r6;
        g = D_1F800010_r6;
        dx = p->vel.vx * g;
        dz = p->vel.vz * g;
        vy = p->vel.vy * g;
        p->pos.vy += dy;
        p->pos.vx += dx;
        p->pos.vz += dz;
        p->pos.vy += vy;
        func_801C6958_r6(pts, arg1, i);
        dt = D_1F800010_r6;
        if (dt != 0) {
            p->vel.vx = (p->pos.vx - old.vx) / dt >> 1;
            p->vel.vy = (p->pos.vy - old.vy) / dt >> 1;
            p->vel.vz = (p->pos.vz - old.vz) / dt >> 1;
        }
    }
    pts[59].pos = *anchor;
}

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C6F74);

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C7254);

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C7574);

extern u8 D_801C7E84_b25[] asm("D_801C7E84");
void func_801C7770(s32 arg0, u8 *arg1) {
    s32 i;
    u8 *base;
    s32 o;
    u8 *e;

    i = 0;
    base = D_801C7E84_b25;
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

typedef struct { s16 vx, vy, vz, pad; } SVec_w6;
typedef struct { s32 vx, vy, vz, pad; } Vec_w6;
typedef struct { SVec_w6 pos; s32 pad[2]; } Trail_w6;
typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x10];
    SVec_w6 pos;
    s32 vx, vy, vz;
    s32 pad2C;
    s32 active;
    s32 life;
    Trail_w6 trail[60];
} Beam_w6;
void func_80094140_w6(s32) asm("func_80094140");
void func_80094318_w6(s32) asm("func_80094318");
void func_8009789C_w6(s32, s32, Vec_w6 *) asm("func_8009789C");
s32 SquareRoot0(s32);
extern s32 D_801C7DF4;
extern s32 D_801C7E24;
extern s32 D_801C7E34_w6[] asm("D_801C7E34");
extern Beam_w6 D_801C7E84_w6[] asm("D_801C7E84");

/* Launch beam `slot`: start at joint 7 of model D_801C7E24, aim at joint 16 of the
 * slot's model over 700 steps, fill its trail with the start point and set its life. */
void func_801C77CC(s32 slot) {
    SVec_w6 to;
    SVec_w6 from;
    u8 unused[24];
    Vec_w6 v;
    s32 dx, dy, dz;
    s32 dist;
    s32 i;

    func_80094140_w6(D_801C7E34_w6[slot]);
    func_80094318_w6(D_801C7E34_w6[slot]);
    func_8009789C_w6(D_801C7E34_w6[slot], 16, &v);
    to.vx = v.vx;
    to.vy = v.vy;
    to.vz = v.vz;
    func_80094140_w6(D_801C7E24);
    func_80094318_w6(D_801C7E24);
    func_8009789C_w6(D_801C7E24, 7, &v);
    from.vx = v.vx;
    from.vy = v.vy;
    from.vz = v.vz;
    D_801C7E84_w6[slot].vx = ((to.vx - from.vx) << 12) / 700;
    D_801C7E84_w6[slot].vy = ((to.vy - from.vy) << 12) / 700;
    D_801C7E84_w6[slot].vz = ((to.vz - from.vz) << 12) / 700;
    D_801C7E84_w6[slot].pos = from;
    dx = to.vx - from.vx;
    dy = to.vy - from.vy;
    dz = to.vz - from.vz;
    dist = SquareRoot0(dx * dx + dy * dy + dz * dz);
    D_801C7DF4 = dist / 120;
    for (i = 0; i < 60; i++) {
        D_801C7E84_w6[slot].trail[i].pos = from;
    }
    D_801C7E84_w6[slot].f4 = 0;
    D_801C7E84_w6[slot].active = 1;
    D_801C7E84_w6[slot].life = (dist - 100) / 10000;
}

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C7A54);

s32 func_80029C94_b188(s32 *) asm("func_80029C94");
extern s32 D_801C7DA4_b188 asm("D_801C7DA4");

void func_801C7CF8(void) {
    func_80029C94_b188(&D_801C7DA4_b188);
}
