#include "common.h"

s32 func_8002CEB4_b2(s32, s32) asm("func_8002CEB4");
void func_801CAEA8_b2(void) asm("func_801CAEA8");
void func_801CAFCC_b2(void) asm("func_801CAFCC");
void func_801CB138_b2(void) asm("func_801CB138");
void func_801CAE84_b2(s32) asm("func_801CAE84");

/* Effect entry: mode 0/1/2 run hooks, 0x180 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x180 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CAEA8_b2();
        break;
    case 0x180:
        func_801CAE84_b2(arg1);
        break;
    case 1:
        func_801CAFCC_b2();
        break;
    case 2:
        func_801CB138_b2();
        ret = func_8002CEB4_b2(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b2(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s32 w[8]; } Slot_g;
extern Slot_g D_801CB260_b1[] asm("D_801CB260");

/* Store a 32-byte record in slot N. */
void func_801C5EB4(s32 n, Slot_g *src) {
    D_801CB260_b1[n] = *src;
}

/* twin of func_801C5F4C */
extern s32 D_801CB66C_b7_1CB2A0_b5 asm("D_801CB2A0");
void func_801C5F08(s32 arg0, s32 arg1)
{
  *(arg0 + (&D_801CB66C_b7_1CB2A0_b5)) = arg1;
  arg0 = (arg0 * 2) * 2;
}

extern s32 D_801CB1D0_b125 asm("D_801CB1D0");

void func_801C5F20(s32 arg0) {
    D_801CB1D0_b125 = arg0;
}

/* near-twin of func_801C5F88 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_f;
typedef struct { s32 vx, vy, vz, pad; } Vec_f;
extern SVec_f D_801CB8D4_f_1CB164_b702 asm("D_801CB164");
extern Vec_f D_801CB8DC_f_1CB16C_b702 asm("D_801CB16C");
extern SVec_f D_801CBA94_f_1CB2A8_b702 asm("D_801CB2A8");
extern s32 D_800A123C_f_b702 asm("D_800A123C");
extern s32 D_800A1240_f_b702 asm("D_800A1240");
extern void *D_800A1274_f_b702 asm("D_800A1274");
void *memset_f_b702(void *, s32, s32) asm("memset");
void func_80094140_f_b702(u8 *) asm("func_80094140");
void func_80094318_f_b702(u8 *) asm("func_80094318");
void func_80097918_f_b702(u8 *, u8 *, u8 *) asm("func_80097918");
void func_800AB82C_f_b702(u8 *, s32) asm("func_800AB82C");
void func_80020E94_f_b702(u8 *, s32, s32) asm("func_80020E94");
void SetRotMatrix_f_b702(void *) asm("SetRotMatrix");
void SetTransMatrix_f_b702(void *) asm("SetTransMatrix");
void func_801C60CC_f_1C6070_b702(u8 *, s32) asm("func_801C6070");
/* Per-frame update of the effect object: refresh its model and matrices, load the camera
 * matrix into the GTE, draw, and publish the object's position (in whole units). */
void func_801C5F2C(u8 *obj, s32 arg1) {
    SVec_f a;
    SVec_f b;
    Vec_f c;
    Vec_f d;

    a = D_801CB8D4_f_1CB164_b702;
    memset_f_b702(&b, 0, sizeof(b));
    c = D_801CB8DC_f_1CB16C_b702;
    memset_f_b702(&d, 0, sizeof(d));
    func_80094140_f_b702(obj);
    func_80094318_f_b702(obj);
    func_80097918_f_b702(obj, obj + 0x1E4, obj + 0x1EC);
    func_800AB82C_f_b702(obj, arg1);
    func_80020E94_f_b702(obj, D_800A123C_f_b702, D_800A1240_f_b702);
    SetRotMatrix_f_b702(D_800A1274_f_b702);
    SetTransMatrix_f_b702(D_800A1274_f_b702);
    func_801C60CC_f_1C6070_b702(obj, arg1);
    D_801CBA94_f_1CB2A8_b702.vx = *(s32 *)(obj + 0x84) >> 12;
    D_801CBA94_f_1CB2A8_b702.vy = *(s32 *)(obj + 0x88) >> 12;
    D_801CBA94_f_1CB2A8_b702.vz = *(s32 *)(obj + 0x8C) >> 12;
}

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C6070);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C6330);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C6678);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C6B1C);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C6F14);

/* near-twin of func_801C74C4 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_r4;
void LoadAverageShort12_r4_b723(SVec_r4 *, SVec_r4 *, s32, s32, SVec_r4 *) asm("LoadAverageShort12");
/* Clips edge p0-p1 at height y: if the edge crosses y, interpolates the point, its colour and its
   texture coordinates there and returns 1; otherwise returns 0. The d != 0 test is redundant
   (equal heights already returned), as in the original. */
s32 func_801C74AC(SVec_r4 *p0, SVec_r4 *p1, s8 *c0, s8 *c1, u16 uv0, u16 uv1, s32 y,
                  SVec_r4 *outp, s8 *outc, u16 *outuv) {
    s32 d;
    s16 dy;
    s32 t0, t1;
    u8 u0, u1, v0, v1;
    u8 u, v;

    if (p0->vy < y && p1->vy < y) {
        return 0;
    }
    if (p0->vy > y && p1->vy > y) {
        return 0;
    }
    if (p0->vy == p1->vy) {
        return 0;
    }
    d = p1->vy - p0->vy;
    dy = y - p0->vy;
    if (d != 0) {
        t0 = (dy << 12) / d;
        u0 = uv0 >> 8;
        u1 = uv1 >> 8;
        v0 = uv0;
        v1 = uv1;
        t0 = 0x1000 - t0;
        t1 = 0x1000 - t0;
        LoadAverageShort12_r4_b723(p0, p1, t0, t1, outp);
        u = ((u32)u0 * t0 + (u32)u1 * t1) >> 12;
        outc[0] = (c0[0] * t0 + c1[0] * t1) >> 12;
        v = ((u32)v0 * t0 + (u32)v1 * t1) >> 12;
        outc[1] = (c0[1] * t0 + c1[1] * t1) >> 12;
        outc[2] = (c0[2] * t0 + c1[2] * t1) >> 12;
    }
    *outuv = (u << 8) | v;
    return 1;
}

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C76B4);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C8040);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C8CE8);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C8FB0);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C92F8);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C96F0);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C9DD0);

/* near-twin of func_801C7458 (0 immediates changed) */
typedef struct { s16 vx, vy, vz; } SVec3_d6;
s32 rcos_d6_b704(s32) asm("func_80025114");
s32 rsin_d6_b704(s32) asm("func_80025044");
/* Rotate point p about center c by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void func_801CA6B8(SVec3_d6 *p, SVec3_d6 *c, s16 angle, s16 axis) {
    SVec3_d6 d;

    d.vx = p->vx - c->vx;
    d.vy = p->vy - c->vy;
    d.vz = p->vz - c->vz;
    switch (axis) {
    case 0:
        p->vy = (d.vy * rcos_d6_b704(angle) - d.vz * rsin_d6_b704(angle)) >> 12;
        p->vz = (d.vy * rsin_d6_b704(angle) + d.vz * rcos_d6_b704(angle)) >> 12;
        p->vx = d.vx;
        break;
    case 1:
        p->vx = (d.vz * rsin_d6_b704(angle) + d.vx * rcos_d6_b704(angle)) >> 12;
        p->vz = (d.vz * rcos_d6_b704(angle) - d.vx * rsin_d6_b704(angle)) >> 12;
        p->vy = d.vy;
        break;
    case 2:
        p->vx = (d.vx * rcos_d6_b704(angle) - d.vy * rsin_d6_b704(angle)) >> 12;
        p->vy = (d.vx * rsin_d6_b704(angle) + d.vy * rcos_d6_b704(angle)) >> 12;
        p->vz = d.vz;
        break;
    }
    p->vx += c->vx;
    p->vy += c->vy;
    p->vz += c->vz;
}

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801CA954);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801CAD18);

extern s32 D_801CB22C_b0 asm("D_801CB22C");
extern s32 D_801CB230_b0 asm("D_801CB230");
extern s32 D_801CB234_b0 asm("D_801CB234");

/* Mode 0x180 handler: remember the mode and the effect's s16 at +4, clear the counter. */
void func_801CAE84(u8 *arg) {
    s32 v;

    D_801CB22C_b0 = 0x180;
    v = *(s16 *)(arg + 4);
    D_801CB230_b0 = 0;
    D_801CB234_b0 = v;
}

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801CAEA8);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801CAFCC);

s32 func_80029C94_b126(s32 *) asm("func_80029C94");
s32 func_800B409C_b126() asm("func_800B409C");
extern s32 D_801CB1E8_b126 asm("D_801CB1E8");

void func_801CB138(void) {
    func_80029C94_b126(&D_801CB1E8_b126);
    func_800B409C_b126();
}
