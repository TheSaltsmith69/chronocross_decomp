#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b1_b706(s32, s32) asm("func_8002CEB4");
void func_801CB49C_b0_b1_1C6170_b706(void) asm("func_801C6170");
void func_801CB178_b0_b1_1C5F10_b706(s32) asm("func_801C5F10");
void func_801CB19C_b0_b1_1C5F34_b706(s32) asm("func_801C5F34");
void func_801CB1C0_b0_b1_1C5F44_b706(s32) asm("func_801C5F44");
void func_801CB1E0_b0_b1_1C5F54_b706(s32) asm("func_801C5F54");
void func_801CB624_b0_b1_1C61D0_b706(void) asm("func_801C61D0");
void func_801CB8A0_b0_b1_1C6288_b706(void) asm("func_801C6288");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182/0x183 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 0x183, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB49C_b0_b1_1C6170_b706();
        break;
    case 0x180:
        func_801CB178_b0_b1_1C5F10_b706(arg1);
        break;
    case 0x181:
        func_801CB19C_b0_b1_1C5F34_b706(arg1);
        break;
    case 0x182:
        func_801CB1C0_b0_b1_1C5F44_b706(arg1);
        break;
    case 0x183:
        func_801CB1E0_b0_b1_1C5F54_b706(arg1);
        break;
    case 1:
        func_801CB624_b0_b1_1C61D0_b706();
        break;
    case 2:
        func_801CB8A0_b0_b1_1C6288_b706();
        ret = func_8002CEB4_b0_b1_b706(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b1_b706(mode, arg1);
        break;
    }
    return ret;
}

/* near-twin of func_801CAE84 (0 immediates changed) */
extern s32 D_801CB22C_b0_1C7FF4_b702 asm("D_801C7FF4");
extern s32 D_801CB230_b0_1C7FF8_b702 asm("D_801C7FF8");
extern s32 D_801CB234_b0_1C7FFC_b702 asm("D_801C7FFC");
/* Mode 0x180 handler: remember the mode and the effect's s16 at +4, clear the counter. */
void func_801C5F10(u8 *arg) {
    s32 v;

    D_801CB22C_b0_1C7FF4_b702 = 0x180;
    v = *(s16 *)(arg + 4);
    D_801CB230_b0_1C7FF8_b702 = 0;
    D_801CB234_b0_1C7FFC_b702 = v;
}

void func_801C5F34(void)
{
  volatile unsigned int new_var;
 ; do { } while (0);
}

/* twin of func_800DC308 */
extern s32 D_801C888C;
void func_801C5F44(void) {
    D_801C888C = 1;
}

typedef struct { s32 x0, x4, x8; u8 pad[0x10]; s16 x1C, x1E; } S5F54_h5F54;
extern S5F54_h5F54 D_801C801C_h5F54[] asm("D_801C801C");
void func_801C5F54(s16 *a0) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (D_801C801C_h5F54[i].x4 == 0) {
            D_801C801C_h5F54[i].x4 = a0[2];
            D_801C801C_h5F54[i].x0 = 0;
            D_801C801C_h5F54[i].x1C = a0[4];
            D_801C801C_h5F54[i].x1E = a0[5];
            D_801C801C_h5F54[i].x8 = a0[6] * a0[6];
            return;
        }
    }
}

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C5FC0);

extern s32 D_801C801C_b3 asm("D_801C801C");
void func_801C6120(void)
{
  s32 var_v1;
  u8 *var_v0;
  var_v1 = 4;
  var_v0 = &D_801C801C_b3;
  var_v0 = var_v0 + 0x80;
  do
  {
    *((s32 *) (var_v0 + 4)) = 0;
    var_v1 -= 1;
    var_v0 -= 0x20;
  }
  while (var_v1 >= 0);
}

extern u8 D_801C80BC[];

/* Clear the 2000-byte work buffer, walking it from the end. */
void func_801C6148(void) {
    s32 i = 1999;
    u8 *p = D_801C80BC + i;

    do {
        *p = 0;
        i--;
        p--;
    } while (i >= 0);
}

extern s32 *D_801C8010_h6170 asm("D_801C8010");
extern u8 D_801C7F78_h6170[] asm("D_801C7F78");
extern s32 D_801C888C_h6170 asm("D_801C888C");
extern s32 *func_8003099C_h6170() asm("func_8003099C");
extern void func_800961A4_h6170() asm("func_800961A4");
extern void func_80029C68_h6170() asm("func_80029C68");
extern void func_8002E5B8_h6170() asm("func_8002E5B8");
extern void func_801C6148_h6170() asm("func_801C6148");
extern void func_801C6120_h6170() asm("func_801C6120");
void func_801C6170(void) {
    s32 *p = func_8003099C_h6170(0);
    s32 q = *p;
    D_801C8010_h6170 = p;
    func_800961A4_h6170(q, 1);
    func_801C6148_h6170();
    func_801C6120_h6170();
    D_801C888C_h6170 = 0;
    func_80029C68_h6170(D_801C7F78_h6170);
    func_8002E5B8_h6170();
}

extern s32 D_801C7FF0_h61D0 asm("D_801C7FF0");
extern s16 D_1F800010_h61D0 asm("D_1F800010");
extern s32 *D_801C8010_h61D0 asm("D_801C8010");
extern s32 D_800A1258_h61D0 asm("D_800A1258");
extern s32 D_800A1274_h61D0 asm("D_800A1274");
extern s32 D_8007ED6C_h61D0 asm("D_8007ED6C");
extern s32 D_8007EE0C_h61D0 asm("D_8007EE0C");
extern void func_801C5FC0_h61D0() asm("func_801C5FC0");
extern s32 *func_8003099C_h61D0() asm("func_8003099C");
extern void func_800961A4_h61D0() asm("func_800961A4");
extern void func_80096888_h61D0() asm("func_80096888");
extern void func_80094140_h61D0() asm("func_80094140");
extern void func_80094318_h61D0() asm("func_80094318");
extern void func_801C63E0_h61D0() asm("func_801C63E0");
extern void func_80096190_h61D0() asm("func_80096190");
void func_801C61D0(void) {
    s32 *p;
    s32 q;
    s32 i;
    s32 pad[2];
    D_801C7FF0_h61D0 += D_1F800010_h61D0;
    func_801C5FC0_h61D0();
    p = func_8003099C_h61D0(0);
    q = *p;
    D_801C8010_h61D0 = p;
    func_800961A4_h61D0(q, 1);
    D_800A1258_h61D0 = 0;
    D_800A1274_h61D0 = D_8007ED6C_h61D0;
    func_80096888_h61D0(q);
    func_80094140_h61D0(q);
    func_80094318_h61D0(q);
    func_801C63E0_h61D0(q, D_8007EE0C_h61D0);
    func_80096190_h61D0(q, 1);
    i = 5;
    do {
        i--;
    } while (i >= 0);
}

s32 func_80029C94_b113(s32 *) asm("func_80029C94");
u8 **func_8003099C_b113(s32) asm("func_8003099C");
s32 func_8009635C_b113(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801C7F78_b113 asm("D_801C7F78");
extern u8 **D_801C8010_b113 asm("D_801C8010");

void func_801C6288(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b113(0);
    temp_s0 = *temp_v0;
    D_801C8010_b113 = temp_v0;
    func_8009635C_b113(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b113(&D_801C7F78_b113);
}

void func_801C62DC(s32 arg0, u8 *arg1, u8 *arg2) {
    u8 unused[4];

    arg1[0] = arg2[0];
    arg1[1] = arg2[1];
    arg1[2] = arg2[2];
}

typedef struct { s16 x, y, z, w; } H6308_h6308;
typedef struct { s32 x0, x4, x8, xC, x10, x14, x18, x1C; } E6308_h6308;
extern E6308_h6308 D_801C801C_h6308[] asm("D_801C801C");
extern s32 D_801C888C_h6308 asm("D_801C888C");
s32 func_801C6308(s16 *a0) {
    H6308_h6308 v;
    s32 i;
    if (D_801C888C_h6308 != 0) {
        return 1;
    }
    for (i = 0; i < 5; i++) {
        if (D_801C801C_h6308[i].x4 != 0) {
            v.x = a0[0] - D_801C801C_h6308[i].xC;
            v.y = a0[1] - D_801C801C_h6308[i].x10;
            v.z = a0[2] - D_801C801C_h6308[i].x14;
            if (v.x * v.x + v.y * v.y + v.z * v.z < D_801C801C_h6308[i].x8) {
                return 1;
            }
        }
    }
    return 0;
}

s32 func_80097918_b0(s32, s32, s32) asm("func_80097918");
s32 SetRotMatrix_b0(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b0(s32) asm("SetTransMatrix");
s32 func_80020E94_b0(s32, s32, s32) asm("func_80020E94");
s32 func_801C6460_b0(s32, s32) asm("func_801C6460");
extern s32 D_800A123C_b0 asm("D_800A123C");
extern s32 D_800A1240_b0 asm("D_800A1240");
extern s32 D_800A1274_b0 asm("D_800A1274");

void func_801C63E0(s32 arg0, s32 arg1) {
    func_80097918_b0(arg0, arg0 + 0x1E4, arg0 + 0x1EC);
    func_80020E94_b0(arg0, D_800A123C_b0, D_800A1240_b0);
    SetRotMatrix_b0(D_800A1274_b0);
    SetTransMatrix_b0(D_800A1274_b0);
    func_801C6460_b0(arg0, arg1);
}

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C6460);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C673C);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C6A98);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C6CF8);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C7198);

typedef struct { s16 vx, vy, vz; } SVec3_d6;
s32 rcos_d6(s32) asm("func_80025114");
s32 rsin_d6(s32) asm("func_80025044");

/* Rotate point p about center c by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void func_801C7458(SVec3_d6 *p, SVec3_d6 *c, s16 angle, s16 axis) {
    SVec3_d6 d;

    d.vx = p->vx - c->vx;
    d.vy = p->vy - c->vy;
    d.vz = p->vz - c->vz;
    switch (axis) {
    case 0:
        p->vy = (d.vy * rcos_d6(angle) - d.vz * rsin_d6(angle)) >> 12;
        p->vz = (d.vy * rsin_d6(angle) + d.vz * rcos_d6(angle)) >> 12;
        p->vx = d.vx;
        break;
    case 1:
        p->vx = (d.vz * rsin_d6(angle) + d.vx * rcos_d6(angle)) >> 12;
        p->vz = (d.vz * rcos_d6(angle) - d.vx * rsin_d6(angle)) >> 12;
        p->vy = d.vy;
        break;
    case 2:
        p->vx = (d.vx * rcos_d6(angle) - d.vy * rsin_d6(angle)) >> 12;
        p->vy = (d.vx * rsin_d6(angle) + d.vy * rcos_d6(angle)) >> 12;
        p->vz = d.vz;
        break;
    }
    p->vx += c->vx;
    p->vy += c->vy;
    p->vz += c->vz;
}

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C76F4);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C7C50);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C7D9C);
