#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b2_b707(s32, s32) asm("func_8002CEB4");
void func_801CAEDC_b0_b2_1C7B2C_b707(void) asm("func_801C7B2C");
void func_801CAE9C_b0_b2_1C7A90_b707(s32) asm("func_801C7A90");
void func_801CAEBC_b0_b2_1C7AA0_b707(s32) asm("func_801C7AA0");
void func_801CB014_b0_b2_1C7BF0_b707(void) asm("func_801C7BF0");
void func_801CB01C_b0_b2_1C7E50_b707(void) asm("func_801C7E50");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CAEDC_b0_b2_1C7B2C_b707();
        break;
    case 0x180:
        func_801CAE9C_b0_b2_1C7A90_b707(arg1);
        break;
    case 0x181:
        func_801CAEBC_b0_b2_1C7AA0_b707(arg1);
        break;
    case 1:
        func_801CB014_b0_b2_1C7BF0_b707();
        break;
    case 2:
        func_801CB01C_b0_b2_1C7E50_b707();
        ret = func_8002CEB4_b0_b2_b707(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b2_b707(mode, arg1);
        break;
    }
    return ret;
}

s32 func_8003D504_b117(u8 *) asm("func_8003D504");

void func_801C5ECC(u8 *arg0) {
    func_8003D504_b117(*(u8 **)(arg0 + 4));
    func_8003D504_b117(arg0);
}

/* near-twin of func_801C7458 (0 immediates changed) */
typedef struct { s16 vx, vy, vz; } SVec3_d6;
s32 rcos_d6_b700(s32) asm("func_80025114");
s32 rsin_d6_b700(s32) asm("func_80025044");
/* Rotate point p about center c by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void func_801C5F00(SVec3_d6 *p, SVec3_d6 *c, s16 angle, s16 axis) {
    SVec3_d6 d;

    d.vx = p->vx - c->vx;
    d.vy = p->vy - c->vy;
    d.vz = p->vz - c->vz;
    switch (axis) {
    case 0:
        p->vy = (d.vy * rcos_d6_b700(angle) - d.vz * rsin_d6_b700(angle)) >> 12;
        p->vz = (d.vy * rsin_d6_b700(angle) + d.vz * rcos_d6_b700(angle)) >> 12;
        p->vx = d.vx;
        break;
    case 1:
        p->vx = (d.vz * rsin_d6_b700(angle) + d.vx * rcos_d6_b700(angle)) >> 12;
        p->vz = (d.vz * rcos_d6_b700(angle) - d.vx * rsin_d6_b700(angle)) >> 12;
        p->vy = d.vy;
        break;
    case 2:
        p->vx = (d.vx * rcos_d6_b700(angle) - d.vy * rsin_d6_b700(angle)) >> 12;
        p->vy = (d.vx * rsin_d6_b700(angle) + d.vy * rcos_d6_b700(angle)) >> 12;
        p->vz = d.vz;
        break;
    }
    p->vx += c->vx;
    p->vy += c->vy;
    p->vz += c->vz;
}

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C619C);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C6658);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C67A0);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C6914);

s32 func_8003D8F4_b1(s32, s32, s32) asm("func_8003D8F4");
s32 func_80094140_b1(s32) asm("func_80094140");
s32 func_80094318_b1(s32) asm("func_80094318");
s32 SetRotMatrix_b1(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b1(s32) asm("SetTransMatrix");
s32 func_801C6A18_b1(s32) asm("func_801C6A18");
s32 func_8003D370_b1(s32, s32) asm("func_8003D370");
s32 func_80020E94_b1(s32, s32, s32) asm("func_80020E94");
extern s32 D_800A123C_b1 asm("D_800A123C");
extern s32 D_800A1240_b1 asm("D_800A1240");
extern s32 D_800A1274_b1 asm("D_800A1274");
extern s32 D_801C93F8_b1 asm("D_801C93F8");
extern s32 D_801C93FC_b1 asm("D_801C93FC");
extern s32 D_801C9400_b1 asm("D_801C9400");
s32 func_801C6938(s32 arg0, s32 arg1)
{
  s32 temp_s1;
  s32 new_var2;
  int new_var;
  temp_s1 = func_8003D8F4_b1(0x10, arg1, 6);
  *((s32 *) (temp_s1 + 4)) = func_8003D8F4_b1(0x1D4C0, arg1, 6);
  func_80094140_b1(arg0);
  func_80094318_b1(arg0);
  new_var = 4;
  func_80020E94_b1(arg0, D_800A123C_b1, D_800A1240_b1);
  SetRotMatrix_b1(D_800A1274_b1);
  SetTransMatrix_b1(D_800A1274_b1);
  D_801C9400_b1 = *((s32 *) (temp_s1 + 4));
  D_801C93F8_b1 = 0;
  D_801C93FC_b1 = temp_s1;
  if (1)
  {
    func_801C6A18_b1(arg0);
    new_var2 = D_801C93F8_b1;
    *((s32 *) temp_s1) = (s32) D_801C93F8_b1;
    func_8003D370_b1(*((s32 *) (temp_s1 + new_var)), new_var2 * 0x30);
  }
  return temp_s1;
}

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C6A18);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C6CD0);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C7000);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C731C);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C7714);

extern s32 D_801C93E8_b118 asm("D_801C93E8");

void func_801C7A90(void) {
    D_801C93E8_b118 = 0x180;
}

s32 func_80096190_b119(s32, s32) asm("func_80096190");
s32 func_800961A4_b119(s32, s32) asm("func_800961A4");
s32 func_80096888_b119(s32, u8 *) asm("func_80096888");
u8 *func_801C6938_b119(s32, s32) asm("func_801C6938");
extern s32 D_801C93E8_b119 asm("D_801C93E8");
extern u8 *D_801C93EC_b119 asm("D_801C93EC");
extern s32 D_801C9414_b119 asm("D_801C9414");
extern u16 D_801C9438_b119 asm("D_801C9438");
extern u16 D_801C943A_b119 asm("D_801C943A");

void func_801C7AA0(u8 *arg0) {
    D_801C93E8_b119 = 0x181;
    D_801C9438_b119 = *(u16 *)(arg0 + 8);
    D_801C943A_b119 = *(u16 *)(arg0 + 0xA);
    func_80096888_b119(D_801C9414_b119, arg0);
    func_80096190_b119(D_801C9414_b119, 0x20);
    D_801C93EC_b119 = func_801C6938_b119(D_801C9414_b119, 1);
    func_800961A4_b119(D_801C9414_b119, 0x20);
    *(s32 *)(D_801C93EC_b119 + 8) = 0x646464;
}

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C7B2C);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C7BF0);

s32 func_80029C94_b120(s32 *) asm("func_80029C94");
s32 func_800961A4_b120(s32, s32) asm("func_800961A4");
s32 func_801C5ECC_b120(s32) asm("func_801C5ECC");
extern s32 D_801C9390_b120 asm("D_801C9390");
extern s32 D_801C93EC_b120 asm("D_801C93EC");
extern s32 D_801C9414_b120 asm("D_801C9414");

void func_801C7E50(void) {
    func_800961A4_b120(D_801C9414_b120, 1);
    if (D_801C93EC_b120 != 0) {
        func_801C5ECC_b120(D_801C93EC_b120);
    }
    func_80029C94_b120(&D_801C9390_b120);
}

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C7EA0);

s32 SetRotMatrix_b121(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b121(s32) asm("SetTransMatrix");
s32 func_80020E94_b121(s32, s32, s32) asm("func_80020E94");
s32 func_80094140_b121() asm("func_80094140");
s32 func_80094318_b121(s32) asm("func_80094318");
s32 func_80097918_b121(s32, s32, s32) asm("func_80097918");
s32 func_800AB82C_b121(s32, s32) asm("func_800AB82C");
s32 func_801C7FEC_b121(s32, s32) asm("func_801C7FEC");
extern s32 D_800A123C_b121 asm("D_800A123C");
extern s32 D_800A1240_b121 asm("D_800A1240");
extern s32 D_800A1274_b121 asm("D_800A1274");

void func_801C7F50(s32 arg0, s32 arg1) {
    func_80094140_b121();
    func_80094318_b121(arg0);
    func_80097918_b121(arg0, arg0 + 0x1E4, arg0 + 0x1EC);
    func_800AB82C_b121(arg0, arg1);
    func_80020E94_b121(arg0, D_800A123C_b121, D_800A1240_b121);
    SetRotMatrix_b121(D_800A1274_b121);
    SetTransMatrix_b121(D_800A1274_b121);
    func_801C7FEC_b121(arg0, arg1);
}

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C7FEC);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C82B0);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C85E0);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C8A24);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C8E1C);
