#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b3_b707(s32, s32) asm("func_8002CEB4");
void func_801C6534_b3_1C6118_b707(void) asm("func_801C6118");
void func_801C7A54_b3_1C7280_b707(void) asm("func_801C7280");
void func_801C7CF8_b3_1C74E8_b707(void) asm("func_801C74E8");
void func_801C5ECC_b3_b707(s32) asm("func_801C5ECC");
void func_801C6000_b3_b707(s32) asm("func_801C6000");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181 run the effects, anything else goes to the
 * default handler. Modes 0, 1, 0x180 and 0x181 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0x180:
        func_801C5ECC_b3_b707(arg1);
        break;
    case 0x181:
        func_801C6000_b3_b707(arg1);
        break;
    case 0:
        func_801C6534_b3_1C6118_b707();
        break;
    case 1:
        func_801C7A54_b3_1C7280_b707();
        break;
    case 2:
        func_801C7CF8_b3_1C74E8_b707();
        ret = func_8002CEB4_b3_b707(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b3_b707(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C5ECC);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C6000);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C6118);

void func_801C6208(u8 *arg0)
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
s32 func_801C623C(Node_d *nodes, s32 n) {
    Vec_d d;

    if (n == 0) {
        return -1;
    }
    d.x = nodes[n - 1].p.x - nodes[n].p.x;
    d.y = nodes[n - 1].p.y - nodes[n].p.y;
    d.z = nodes[n - 1].p.z - nodes[n].p.z;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

/* twin of func_801C6744 */
s32 func_801C62D8(u8 *arg0, s32 arg1) {
    s16 v[4];
    u8 *a;

    a = (u8 *)(arg1 * 16 + (s32)arg0);
    arg0 = a + 0x10;
    v[0] = *(u16 *)arg0 - *(u16 *)a;
    v[1] = *(u16 *)(arg0 + 2) - *(u16 *)(a + 2);
    v[2] = *(u16 *)(arg0 + 4) - *(u16 *)(a + 4);
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

s32 func_801C623C_b30(s32, s32) asm("func_801C623C");
s32 func_801C6364(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 == 0) {
        return -1;
    }
    return func_801C623C_b30(arg0, arg2) >= arg1;
}

/* near-twin of func_801C6530 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_n4;
typedef struct { SVec_n4 p; u8 pad[8]; } Node_n4;
s32 func_801C63C8_n4_1C623C_b701(Node_n4 *, s32) asm("func_801C623C");
s32 SquareRoot0_n4_b701(s32) asm("SquareRoot0");
/* Pulls node i to exactly `len` away from node i - 1, along the line between them; -1 for the
   first node (otherwise no return value, as in the original). */
s32 func_801C63A4(Node_n4 *nodes, s32 len, s32 i) {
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
    scale = (len << 12) / SquareRoot0_n4_b701(func_801C63C8_n4_1C623C_b701(nodes, i));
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
s32 func_801C6464_m4_1C62D8_b703(Node_m4 *, s32) asm("func_801C62D8");
s32 SquareRoot0_m4_b703(s32) asm("SquareRoot0");
/* Pulls node i to exactly `len` away from node i + 1, along the line between them. */
void func_801C64EC(Node_m4 *nodes, s32 len, s32 i) {
    SVec_m4 b;
    SVec_m4 a;
    SVec_m4 d;
    s32 scale;

    a = nodes[i].p;
    b = nodes[i + 1].p;
    d.vx = a.vx - b.vx;
    d.vy = a.vy - b.vy;
    d.vz = a.vz - b.vz;
    scale = (len << 12) / SquareRoot0_m4_b703(func_801C6464_m4_1C62D8_b703(nodes, i));
    d.vx = (d.vx * scale) >> 12;
    d.vy = (d.vy * scale) >> 12;
    d.vz = (d.vz * scale) >> 12;
    nodes[i].p.vx = b.vx + d.vx;
    nodes[i].p.vy = b.vy + d.vy;
    nodes[i].p.vz = b.vz + d.vz;
}

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C6624);

typedef struct { s16 x, y, z, pad; } Vec_m3;
typedef struct { Vec_m3 p; Vec_m3 v; } Part_m3;
extern s16 D_1F800010_m3 asm("D_1F800010");
extern Vec_m3 D_801CCB3C_m3 asm("D_801CCB3C");
void func_801C63A4_m3(Part_m3 *, s32, s32) asm("func_801C63A4");

/* Particle step: head snaps to ORIGIN, the rest move by their velocity plus gravity, then update. */
void func_801C6744(Part_m3 *parts, s32 arg1, s32 grav, Vec_m3 *origin) {
    Vec_m3 d;
    s32 i;

    d.x = D_801CCB3C_m3.x - origin->x;
    d.y = D_801CCB3C_m3.y - origin->y;
    d.z = D_801CCB3C_m3.z - origin->z;
    parts->p = *origin;
    for (i = 1; i < 0x3B; i++) {
        parts[i].p.y += grav * D_1F800010_m3;
        parts[i].p.x += parts[i].v.x;
        parts[i].p.y += parts[i].v.y;
        parts[i].p.z += parts[i].v.z;
        func_801C63A4_m3(parts, arg1, i);
    }
}

typedef struct { s16 x, y, z, pad; } Vec_t;
extern Vec_t D_801CCB3C_b1 asm("D_801CCB3C");
void func_801C64EC_t_b1(Vec_t *, s32, s32) asm("func_801C64EC");

/* Particle trail: particles 58..1 follow the one before them, then the head moves to ORIGIN. */
void func_801C6864(Vec_t *parts, s32 arg1, s32 arg2, Vec_t *origin) {
    Vec_t d;
    s32 i;

    d.x = D_801CCB3C_b1.x - origin->x;
    d.y = D_801CCB3C_b1.y - origin->y;
    d.z = D_801CCB3C_b1.z - origin->z;
    for (i = 0x3A; i > 0; i--) {
        func_801C64EC_t_b1(parts, arg1, i);
    }
    *parts = *origin;
}

typedef struct { s16 x, y, z, pad; } Vec_n3;
typedef struct { Vec_n3 p; Vec_n3 v; } Part_n3;
extern s16 D_1F800010_n3 asm("D_1F800010");
extern Vec_n3 D_801CCB3C_n3 asm("D_801CCB3C");
void func_801C64EC_n3(Part_n3 *, s32, s32) asm("func_801C64EC");

/* Particle step, tail first: each particle moves by its velocity plus gravity, then the head
   snaps to ORIGIN. */
void func_801C691C(Part_n3 *parts, s32 arg1, s32 grav, Vec_n3 *origin) {
    Vec_n3 d;
    s32 i;

    d.x = D_801CCB3C_n3.x - origin->x;
    d.y = D_801CCB3C_n3.y - origin->y;
    d.z = D_801CCB3C_n3.z - origin->z;
    for (i = 0x3A; i >= 0; i--) {
        parts[i].p.y += grav * D_1F800010_n3;
        parts[i].p.x += parts[i].v.x;
        parts[i].p.y += parts[i].v.y;
        parts[i].p.z += parts[i].v.z;
        func_801C64EC_n3(parts, arg1, i);
    }
    parts[0x3B].p = *origin;
}

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C6A44);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C6B58);

extern u8 D_801C7B8C_b19[] asm("D_801C7B8C");
void func_801C6D54(s32 arg0, u8 *arg1) {
    s32 i;
    u8 *base;
    s32 o;
    u8 *e;

    i = 0;
    base = D_801C7B8C_b19;
    o = arg0 * 0x3F8;
    do {
        e = (u8 *)o + (s32)base;
        *(u16 *)(e + 0x38) = *(u16 *)arg1;
        *(u16 *)(e + 0x3A) = *(u16 *)(arg1 + 4);
        *(u16 *)(e + 0x3C) = *(u16 *)(arg1 + 8);
        o += 0x10;
        i++;
    } while (i < 0x3C);
}

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C6DA4);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C702C);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C7280);

s32 func_80029C94_b169(s32 *) asm("func_80029C94");
extern s32 D_801C7ABC_b169 asm("D_801C7ABC");

void func_801C74E8(void) {
    func_80029C94_b169(&D_801C7ABC_b169);
}

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C750C);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C75F4);
