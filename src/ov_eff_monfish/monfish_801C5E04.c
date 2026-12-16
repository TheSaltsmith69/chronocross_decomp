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

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C6530);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C6678);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C67B0);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C68D0);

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

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C6AA8);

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
