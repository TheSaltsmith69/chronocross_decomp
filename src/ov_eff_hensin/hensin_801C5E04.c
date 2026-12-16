#include "common.h"

s32 func_8002CEB4_b0_b1(s32, s32) asm("func_8002CEB4");
void func_801CB49C_b0_b1(void) asm("func_801CB49C");
void func_801CB178_b0_b1(s32) asm("func_801CB178");
void func_801CB19C_b0_b1(s32) asm("func_801CB19C");
void func_801CB1C0_b0_b1(s32) asm("func_801CB1C0");
void func_801CB1E0_b0_b1(s32) asm("func_801CB1E0");
void func_801CB624_b0_b1(void) asm("func_801CB624");
void func_801CB8A0_b0_b1(void) asm("func_801CB8A0");

/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182/0x183 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 0x183, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB49C_b0_b1();
        break;
    case 0x180:
        func_801CB178_b0_b1(arg1);
        break;
    case 0x181:
        func_801CB19C_b0_b1(arg1);
        break;
    case 0x182:
        func_801CB1C0_b0_b1(arg1);
        break;
    case 0x183:
        func_801CB1E0_b0_b1(arg1);
        break;
    case 1:
        func_801CB624_b0_b1();
        break;
    case 2:
        func_801CB8A0_b0_b1();
        ret = func_8002CEB4_b0_b1(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b1(mode, arg1);
        break;
    }
    return ret;
}

/* near-twin of func_801C5EB4 (0 immediates changed) */
typedef struct { s32 w[8]; } Slot_g;
extern Slot_g D_801CB260_b1_1CBA4C_b703[] asm("D_801CBA4C");
/* Store a 32-byte record in slot N. */
void func_801C5F10(s32 n, Slot_g *src) {
    D_801CB260_b1_1CBA4C_b703[n] = *src;
}

/* twin of func_801C5F4C */
extern s32 D_801CB66C_b7_1CBA8C_b9 asm("D_801CBA8C");
void func_801C5F64(s32 arg0, s32 arg1)
{
  *(arg0 + (&D_801CB66C_b7_1CBA8C_b9)) = arg1;
  arg0 = (arg0 * 2) * 2;
}

extern s32 D_801CB970_b135 asm("D_801CB970");

void func_801C5F7C(s32 arg0) {
    D_801CB970_b135 = arg0;
}

typedef struct { s16 vx, vy, vz, pad; } SVec_f;
typedef struct { s32 vx, vy, vz, pad; } Vec_f;
extern SVec_f D_801CB8D4_f asm("D_801CB8D4");
extern Vec_f D_801CB8DC_f asm("D_801CB8DC");
extern SVec_f D_801CBA94_f asm("D_801CBA94");
extern s32 D_800A123C_f asm("D_800A123C");
extern s32 D_800A1240_f asm("D_800A1240");
extern void *D_800A1274_f asm("D_800A1274");
void *memset_f(void *, s32, s32) asm("memset");
void func_80094140_f(u8 *) asm("func_80094140");
void func_80094318_f(u8 *) asm("func_80094318");
void func_80097918_f(u8 *, u8 *, u8 *) asm("func_80097918");
void func_800AB82C_f(u8 *, s32) asm("func_800AB82C");
void func_80020E94_f(u8 *, s32, s32) asm("func_80020E94");
void SetRotMatrix_f(void *) asm("SetRotMatrix");
void SetTransMatrix_f(void *) asm("SetTransMatrix");
void func_801C60CC_f(u8 *, s32) asm("func_801C60CC");

/* Per-frame update of the effect object: refresh its model and matrices, load the camera
 * matrix into the GTE, draw, and publish the object's position (in whole units). */
void func_801C5F88(u8 *obj, s32 arg1) {
    SVec_f a;
    SVec_f b;
    Vec_f c;
    Vec_f d;

    a = D_801CB8D4_f;
    memset_f(&b, 0, sizeof(b));
    c = D_801CB8DC_f;
    memset_f(&d, 0, sizeof(d));
    func_80094140_f(obj);
    func_80094318_f(obj);
    func_80097918_f(obj, obj + 0x1E4, obj + 0x1EC);
    func_800AB82C_f(obj, arg1);
    func_80020E94_f(obj, D_800A123C_f, D_800A1240_f);
    SetRotMatrix_f(D_800A1274_f);
    SetTransMatrix_f(D_800A1274_f);
    func_801C60CC_f(obj, arg1);
    D_801CBA94_f.vx = *(s32 *)(obj + 0x84) >> 12;
    D_801CBA94_f.vy = *(s32 *)(obj + 0x88) >> 12;
    D_801CBA94_f.vz = *(s32 *)(obj + 0x8C) >> 12;
}

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C60CC);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C638C);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C66D4);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C6B78);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C6F70);

/* near-twin of func_801C74C4 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_r4;
void LoadAverageShort12_r4_b725(SVec_r4 *, SVec_r4 *, s32, s32, SVec_r4 *) asm("LoadAverageShort12");
/* Clips edge p0-p1 at height y: if the edge crosses y, interpolates the point, its colour and its
   texture coordinates there and returns 1; otherwise returns 0. The d != 0 test is redundant
   (equal heights already returned), as in the original. */
s32 func_801C7508(SVec_r4 *p0, SVec_r4 *p1, s8 *c0, s8 *c1, u16 uv0, u16 uv1, s32 y,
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
        LoadAverageShort12_r4_b725(p0, p1, t0, t1, outp);
        u = ((u32)u0 * t0 + (u32)u1 * t1) >> 12;
        outc[0] = (c0[0] * t0 + c1[0] * t1) >> 12;
        v = ((u32)v0 * t0 + (u32)v1 * t1) >> 12;
        outc[1] = (c0[1] * t0 + c1[1] * t1) >> 12;
        outc[2] = (c0[2] * t0 + c1[2] * t1) >> 12;
    }
    *outuv = (u << 8) | v;
    return 1;
}

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C7710);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C809C);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C8D44);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C900C);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C9354);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C974C);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C9E2C);

/* near-twin of func_801C7458 (0 immediates changed) */
typedef struct { s16 vx, vy, vz; } SVec3_d6;
s32 rcos_d6_b707(s32) asm("func_80025114");
s32 rsin_d6_b707(s32) asm("func_80025044");
/* Rotate point p about center c by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void func_801CA714(SVec3_d6 *p, SVec3_d6 *c, s16 angle, s16 axis) {
    SVec3_d6 d;

    d.vx = p->vx - c->vx;
    d.vy = p->vy - c->vy;
    d.vz = p->vz - c->vz;
    switch (axis) {
    case 0:
        p->vy = (d.vy * rcos_d6_b707(angle) - d.vz * rsin_d6_b707(angle)) >> 12;
        p->vz = (d.vy * rsin_d6_b707(angle) + d.vz * rcos_d6_b707(angle)) >> 12;
        p->vx = d.vx;
        break;
    case 1:
        p->vx = (d.vz * rsin_d6_b707(angle) + d.vx * rcos_d6_b707(angle)) >> 12;
        p->vz = (d.vz * rcos_d6_b707(angle) - d.vx * rsin_d6_b707(angle)) >> 12;
        p->vy = d.vy;
        break;
    case 2:
        p->vx = (d.vx * rcos_d6_b707(angle) - d.vy * rsin_d6_b707(angle)) >> 12;
        p->vy = (d.vx * rsin_d6_b707(angle) + d.vy * rcos_d6_b707(angle)) >> 12;
        p->vz = d.vz;
        break;
    }
    p->vx += c->vx;
    p->vy += c->vy;
    p->vz += c->vz;
}

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801CA9B0);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801CAD74);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801CAEE0);

s32 func_8003D504_b136(s32) asm("func_8003D504");
s32 func_80095578_b136(s32) asm("func_80095578");
extern s32 D_801CBA24_b136 asm("D_801CBA24");
extern s32 D_801CBB98_b136 asm("D_801CBB98");
extern s32 D_801CBB9C_b136 asm("D_801CBB9C");

void func_801CB128(void) {
    if (D_801CBA24_b136 != 0) {
        func_80095578_b136(D_801CBB98_b136);
        func_8003D504_b136(D_801CBB9C_b136);
    }
    D_801CBA24_b136 = 0;
}

/* near-twin of func_801CAE84 (0 immediates changed) */
extern s32 D_801CB22C_b0_1CBA14_b704 asm("D_801CBA14");
extern s32 D_801CB230_b0_1CBA18_b704 asm("D_801CBA18");
extern s32 D_801CB234_b0_1CBA1C_b704 asm("D_801CBA1C");
/* Mode 0x180 handler: remember the mode and the effect's s16 at +4, clear the counter. */
void func_801CB178(u8 *arg) {
    s32 v;

    D_801CB22C_b0_1CBA14_b704 = 0x180;
    v = *(s16 *)(arg + 4);
    D_801CB230_b0_1CBA18_b704 = 0;
    D_801CB234_b0_1CBA1C_b704 = v;
}

/* near-twin of func_801CAE84 (1 immediates changed) */
extern s32 D_801CB22C_b0_1CBA14_b705 asm("D_801CBA14");
extern s32 D_801CB230_b0_1CBA18_b705 asm("D_801CBA18");
extern s32 D_801CB234_b0_1CBA1C_b705 asm("D_801CBA1C");
/* Mode 0x180 handler: remember the mode and the effect's s16 at +4, clear the counter. */
void func_801CB19C(u8 *arg) {
    s32 v;

    D_801CB22C_b0_1CBA14_b705 = 0x181;
    v = *(s16 *)(arg + 4);
    D_801CB230_b0_1CBA18_b705 = 0;
    D_801CB234_b0_1CBA1C_b705 = v;
}

/* twin of func_8003DD14 */
void f_3D504_t_0BA100(void) asm("func_800BA100");
void func_801CB1C0(void) {
    f_3D504_t_0BA100();
}

s32 func_800961A4_b137(s32, s32) asm("func_800961A4");
s32 func_800BA14C_b137() asm("func_800BA14C");
s32 func_801CB128_b137() asm("func_801CB128");
extern s32 D_801CBA14_b137 asm("D_801CBA14");
extern s32 D_801CBB5C_b137 asm("D_801CBB5C");

void func_801CB1E0(void) {
    func_801CB128_b137();
    func_800961A4_b137(D_801CBB5C_b137, 1);
    func_800BA14C_b137();
    D_801CBA14_b137 = 0;
}

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801CB21C);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801CB49C);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801CB624);

s32 func_80029C94_b138(s32 *) asm("func_80029C94");
extern s32 D_800A125C_b138 asm("D_800A125C");
extern s32 D_800D9B1C_b138 asm("D_800D9B1C");
extern s32 D_801CB988_b138 asm("D_801CB988");

void func_801CB8A0(void) {
    D_800D9B1C_b138 = D_800A125C_b138;
    func_80029C94_b138(&D_801CB988_b138);
}
