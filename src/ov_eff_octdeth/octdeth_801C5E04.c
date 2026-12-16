#include "common.h"

s32 func_8002CEB4_b0_b0(s32, s32) asm("func_8002CEB4");
void func_801CB108_b0_b0(void) asm("func_801CB108");
void func_801CAEC8_b0_b0(s32) asm("func_801CAEC8");
void func_801CB008_b0_b0(s32) asm("func_801CB008");
void func_801CB0C0_b0_b0(s32) asm("func_801CB0C0");
void func_801CB134_b0_b0(void) asm("func_801CB134");
void func_801CB4CC_b0_b0(void) asm("func_801CB4CC");

/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB108_b0_b0();
        break;
    case 0x180:
        func_801CAEC8_b0_b0(arg1);
        break;
    case 0x181:
        func_801CB008_b0_b0(arg1);
        break;
    case 0x182:
        func_801CB0C0_b0_b0(arg1);
        break;
    case 1:
        func_801CB134_b0_b0();
        break;
    case 2:
        func_801CB4CC_b0_b0();
        ret = func_8002CEB4_b0_b0(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b0(mode, arg1);
        break;
    }
    return ret;
}

/* near-twin of func_801C5EB4 (0 immediates changed) */
typedef struct { s32 w[8]; } Slot_g;
extern Slot_g D_801CB260_b1_1CB62C_b701[] asm("D_801CB62C");
/* Store a 32-byte record in slot N. */
void func_801C5EF8(s32 n, Slot_g *src) {
    D_801CB260_b1_1CB62C_b701[n] = *src;
}

extern s32 D_801CB66C_b7 asm("D_801CB66C");
void func_801C5F4C(s32 arg0, s32 arg1)
{
  *(arg0 + (&D_801CB66C_b7)) = arg1;
  arg0 = (arg0 * 2) * 2;
}

extern s32 D_801CB580_b185 asm("D_801CB580");

void func_801C5F64(s32 arg0) {
    D_801CB580_b185 = arg0;
}

/* near-twin of func_801C5F88 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_f;
typedef struct { s32 vx, vy, vz, pad; } Vec_f;
extern SVec_f D_801CB8D4_f_1CB520_b704 asm("D_801CB520");
extern Vec_f D_801CB8DC_f_1CB528_b704 asm("D_801CB528");
extern SVec_f D_801CBA94_f_1CB674_b704 asm("D_801CB674");
extern s32 D_800A123C_f_b704 asm("D_800A123C");
extern s32 D_800A1240_f_b704 asm("D_800A1240");
extern void *D_800A1274_f_b704 asm("D_800A1274");
void *memset_f_b704(void *, s32, s32) asm("memset");
void func_80094140_f_b704(u8 *) asm("func_80094140");
void func_80094318_f_b704(u8 *) asm("func_80094318");
void func_80097918_f_b704(u8 *, u8 *, u8 *) asm("func_80097918");
void func_800AB82C_f_b704(u8 *, s32) asm("func_800AB82C");
void func_80020E94_f_b704(u8 *, s32, s32) asm("func_80020E94");
void SetRotMatrix_f_b704(void *) asm("SetRotMatrix");
void SetTransMatrix_f_b704(void *) asm("SetTransMatrix");
void func_801C60CC_f_1C60B4_b704(u8 *, s32) asm("func_801C60B4");
/* Per-frame update of the effect object: refresh its model and matrices, load the camera
 * matrix into the GTE, draw, and publish the object's position (in whole units). */
void func_801C5F70(u8 *obj, s32 arg1) {
    SVec_f a;
    SVec_f b;
    Vec_f c;
    Vec_f d;

    a = D_801CB8D4_f_1CB520_b704;
    memset_f_b704(&b, 0, sizeof(b));
    c = D_801CB8DC_f_1CB528_b704;
    memset_f_b704(&d, 0, sizeof(d));
    func_80094140_f_b704(obj);
    func_80094318_f_b704(obj);
    func_80097918_f_b704(obj, obj + 0x1E4, obj + 0x1EC);
    func_800AB82C_f_b704(obj, arg1);
    func_80020E94_f_b704(obj, D_800A123C_f_b704, D_800A1240_f_b704);
    SetRotMatrix_f_b704(D_800A1274_f_b704);
    SetTransMatrix_f_b704(D_800A1274_f_b704);
    func_801C60CC_f_1C60B4_b704(obj, arg1);
    D_801CBA94_f_1CB674_b704.vx = *(s32 *)(obj + 0x84) >> 12;
    D_801CBA94_f_1CB674_b704.vy = *(s32 *)(obj + 0x88) >> 12;
    D_801CBA94_f_1CB674_b704.vz = *(s32 *)(obj + 0x8C) >> 12;
}

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C60B4);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C6374);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C66BC);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C6B60);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C6F58);

/* near-twin of func_801C74C4 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_r4;
void LoadAverageShort12_r4_b724(SVec_r4 *, SVec_r4 *, s32, s32, SVec_r4 *) asm("LoadAverageShort12");
/* Clips edge p0-p1 at height y: if the edge crosses y, interpolates the point, its colour and its
   texture coordinates there and returns 1; otherwise returns 0. The d != 0 test is redundant
   (equal heights already returned), as in the original. */
s32 func_801C74F0(SVec_r4 *p0, SVec_r4 *p1, s8 *c0, s8 *c1, u16 uv0, u16 uv1, s32 y,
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
        LoadAverageShort12_r4_b724(p0, p1, t0, t1, outp);
        u = ((u32)u0 * t0 + (u32)u1 * t1) >> 12;
        outc[0] = (c0[0] * t0 + c1[0] * t1) >> 12;
        v = ((u32)v0 * t0 + (u32)v1 * t1) >> 12;
        outc[1] = (c0[1] * t0 + c1[1] * t1) >> 12;
        outc[2] = (c0[2] * t0 + c1[2] * t1) >> 12;
    }
    *outuv = (u << 8) | v;
    return 1;
}

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C76F8);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C8084);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C8D2C);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C8FF4);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C933C);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C9734);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C9E14);

/* near-twin of func_801C7458 (0 immediates changed) */
typedef struct { s16 vx, vy, vz; } SVec3_d6;
s32 rcos_d6_b706(s32) asm("func_80025114");
s32 rsin_d6_b706(s32) asm("func_80025044");
/* Rotate point p about center c by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void func_801CA6FC(SVec3_d6 *p, SVec3_d6 *c, s16 angle, s16 axis) {
    SVec3_d6 d;

    d.vx = p->vx - c->vx;
    d.vy = p->vy - c->vy;
    d.vz = p->vz - c->vz;
    switch (axis) {
    case 0:
        p->vy = (d.vy * rcos_d6_b706(angle) - d.vz * rsin_d6_b706(angle)) >> 12;
        p->vz = (d.vy * rsin_d6_b706(angle) + d.vz * rcos_d6_b706(angle)) >> 12;
        p->vx = d.vx;
        break;
    case 1:
        p->vx = (d.vz * rsin_d6_b706(angle) + d.vx * rcos_d6_b706(angle)) >> 12;
        p->vz = (d.vz * rcos_d6_b706(angle) - d.vx * rsin_d6_b706(angle)) >> 12;
        p->vy = d.vy;
        break;
    case 2:
        p->vx = (d.vx * rcos_d6_b706(angle) - d.vy * rsin_d6_b706(angle)) >> 12;
        p->vy = (d.vx * rsin_d6_b706(angle) + d.vy * rcos_d6_b706(angle)) >> 12;
        p->vz = d.vz;
        break;
    }
    p->vx += c->vx;
    p->vy += c->vy;
    p->vz += c->vz;
}

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801CA998);

typedef struct { s16 vx, vy, vz, pad; } SVec_o6;
typedef struct { s16 a, b; } Pair_o6;
typedef struct {
    SVec_o6 pos;
    SVec_o6 pos2;
    s32 dx, dy, dz;
    s32 pad1C;
    Pair_o6 uv;
    u16 attr;
    u16 clut;
    s32 timer;
    s32 delay;
} Spark_o6;
s32 rand(void);
Spark_o6 *func_80033D80_o6(s32, void (*)()) asm("func_80033D80");
void func_801CA998();
extern s32 D_801CB590;
extern s32 D_801CB594;
extern u16 D_801CB60C;
extern u16 D_801CB60E;
extern SVec_o6 D_801CB67C_o6[2] asm("D_801CB67C");
extern Pair_o6 D_801CB6AC_o6 asm("D_801CB6AC");

/* Spawn one spark task (once the effect is past stage 1) with a random X/Z drift. */
void func_801CAD5C(void) {
    Spark_o6 *s;

    if (D_801CB590 >= 2) {
        s = func_80033D80_o6(0x30, func_801CA998);
        if (s != NULL) {
            s->timer = 0;
            s->pos = D_801CB67C_o6[0];
            s->pos2 = D_801CB67C_o6[1];
            s->uv.a = D_801CB6AC_o6.a;
            s->uv.b = D_801CB6AC_o6.b;
            s->attr = (D_801CB60C & 0xFF9F) | 0x20;
            s->clut = D_801CB60E;
            s->dx = (rand() % 3 - 1) * 3;
            s->dy = -1;
            s->dz = (rand() % 3 - 1) * 3;
            if (D_801CB594 != 0) {
                s->timer = 10;
                s->delay = 0;
            } else {
                s->timer = 0;
                s->delay = 10;
            }
        }
    }
}

/* near-twin of func_801C5EF8 (0 immediates changed) */
typedef struct { s16 x, y, w, h; } Rect_j3;
extern s32 D_801C7BF8_j3_1CB5FC_b726 asm("D_801CB5FC");
extern s32 D_801C7BFC_j3_1CB600_b726 asm("D_801CB600");
extern s32 D_801C7C00_j3_1CB604_b726 asm("D_801CB604");
extern u8 **D_801C7C14_j3_1CB738_b726 asm("D_801CB738");
extern s32 D_801C7E20_j3_1CB73C_b726[2] asm("D_801CB73C");
extern s32 D_801C7E28_j3_1CB744_b726[2] asm("D_801CB744");
extern s32 D_801C7E70_j3_1CB758_b726 asm("D_801CB758");
extern s32 D_801C7E74_j3_1CB75C_b726 asm("D_801CB75C");
u8 **func_8003099C_j3_b726(s32) asm("func_8003099C");
void func_8009635C_j3_b726(u8 *, s32, s32) asm("func_8009635C");
void func_800961A4_j3_b726(u8 *, s32) asm("func_800961A4");
s32 func_8003D8F4_j3_b726(s32, s32, s32) asm("func_8003D8F4");
void StoreImage_j3_b726(Rect_j3 *, s32) asm("StoreImage");
void DrawSync_j3_b726(s32) asm("DrawSync");
/* Effect setup: grabs the target actor, then saves its two palette rows from VRAM. */
void func_801CAEC8(u8 *arg0) {
    Rect_j3 rect;
    u8 **h;
    u8 *obj;
    u16 clut;
    s32 i;
    s32 t;

    t = *(s16 *)(arg0 + 4);
    D_801C7BF8_j3_1CB5FC_b726 = 0x180;
    D_801C7BFC_j3_1CB600_b726 = 0;
    D_801C7C00_j3_1CB604_b726 = t;
    h = func_8003099C_j3_b726(0);
    obj = *h;
    D_801C7C14_j3_1CB738_b726 = h;
    *(s16 *)(obj + 0x22) = 0;
    func_8009635C_j3_b726(obj, 0x80, 0x1E);
    func_800961A4_j3_b726(obj, 1);
    clut = *(u16 *)(obj + 0x76);
    rect.w = 0x100;
    D_801C7E70_j3_1CB758_b726 = (clut & 0x3F) << 4;
    D_801C7E74_j3_1CB75C_b726 = clut >> 6;
    rect.x = D_801C7E70_j3_1CB758_b726;
    rect.y = D_801C7E74_j3_1CB75C_b726;
    rect.h = 1;
    for (i = 0; i < 2; i++) {
        D_801C7E20_j3_1CB73C_b726[i] = func_8003D8F4_j3_b726(0x200, 0, 6);
        D_801C7E28_j3_1CB744_b726[i] = func_8003D8F4_j3_b726(0x200, 0, 6);
        StoreImage_j3_b726(&rect, D_801C7E20_j3_1CB73C_b726[i]);
        DrawSync_j3_b726(0);
        rect.y++;
    }
}

/* near-twin of func_801C6038 (0 immediates changed) */
typedef struct { s16 x, y, w, h; } Rect_k3;
extern s32 D_801C7E20_k3_1CB73C_b727[2] asm("D_801CB73C");
extern s32 D_801C7E28_k3_1CB744_b727[2] asm("D_801CB744");
extern u16 D_801C7E70_k3_1CB758_b727 asm("D_801CB758");
extern u16 D_801C7E74_k3_1CB75C_b727 asm("D_801CB75C");
void LoadImage_k3_b727(Rect_k3 *, s32) asm("LoadImage");
void DrawSync_k3_b727(s32) asm("DrawSync");
void func_8003D504_k3_b727(s32) asm("func_8003D504");
/* Uploads two palette rows to VRAM, then frees the source buffers. */
void func_801CB008(void) {
    Rect_k3 rect;

    rect.w = 0x100;
    rect.h = 1;
    rect.x = D_801C7E70_k3_1CB758_b727;
    rect.y = D_801C7E74_k3_1CB75C_b727;
    LoadImage_k3_b727(&rect, D_801C7E20_k3_1CB73C_b727[0]);
    DrawSync_k3_b727(0);
    rect.y++;
    LoadImage_k3_b727(&rect, D_801C7E20_k3_1CB73C_b727[1]);
    DrawSync_k3_b727(0);
    func_8003D504_k3_b727(D_801C7E20_k3_1CB73C_b727[0]);
    func_8003D504_k3_b727(D_801C7E20_k3_1CB73C_b727[1]);
    func_8003D504_k3_b727(D_801C7E28_k3_1CB744_b727[0]);
    func_8003D504_k3_b727(D_801C7E28_k3_1CB744_b727[1]);
}

extern s32 D_801CB5FC_b28 asm("D_801CB5FC");
extern s32 D_801CB600_b28 asm("D_801CB600");
extern s32 D_801CB604_b28 asm("D_801CB604");
extern s32 D_801CB74C_b28 asm("D_801CB74C");
extern s32 D_801CB754_b28 asm("D_801CB754");
void func_801CB0C0(u8 *arg0)
{
  s32 temp_a1;
  temp_a1 = *((s16 *) (arg0 + 4));
  D_801CB5FC_b28 = 0x182;
  D_801CB600_b28 = 0;
  D_801CB74C_b28 = -0x5DC;
  D_801CB604_b28 = (s32) temp_a1;
  D_801CB754_b28 = 0x5DC / ((s32) (temp_a1 - 0xF));
}

s32 func_80029C68_b186(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b186() asm("func_8002E5B8");
extern s32 D_801CB598_b186 asm("D_801CB598");

void func_801CB108(void) {
    func_80029C68_b186(&D_801CB598_b186);
    func_8002E5B8_b186();
}

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801CB134);

s32 func_80029C94_b187(s32 *) asm("func_80029C94");
u8 **func_8003099C_b187(s32) asm("func_8003099C");
s32 func_8009635C_b187(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801CB598_b187 asm("D_801CB598");
extern u8 **D_801CB738_b187 asm("D_801CB738");

void func_801CB4CC(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b187(0);
    temp_s0 = *temp_v0;
    D_801CB738_b187 = temp_v0;
    func_8009635C_b187(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b187(&D_801CB598_b187);
}
