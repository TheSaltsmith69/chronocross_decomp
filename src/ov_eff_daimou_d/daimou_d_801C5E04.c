#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b2_b701(s32, s32) asm("func_8002CEB4");
void func_801CAEA8_b2_1C5FE8_b701(void) asm("func_801C5FE8");
void func_801CAFCC_b2_1C6030_b701(void) asm("func_801C6030");
void func_801CB138_b2_1C61B0_b701(void) asm("func_801C61B0");
void func_801CAE84_b2_1C5EB4_b701(s32) asm("func_801C5EB4");
/* Effect entry: mode 0/1/2 run hooks, 0x180 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x180 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CAEA8_b2_1C5FE8_b701();
        break;
    case 0x180:
        func_801CAE84_b2_1C5EB4_b701(arg1);
        break;
    case 1:
        func_801CAFCC_b2_1C6030_b701();
        break;
    case 2:
        func_801CB138_b2_1C61B0_b701();
        ret = func_8002CEB4_b2_b701(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b2_b701(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_daimou_d/nonmatchings/daimou_d_801C5E04", func_801C5EB4);

extern s32 *D_801C68B4_h5FE8 asm("D_801C68B4");
extern u8 D_801C686C_h5FE8[] asm("D_801C686C");
extern s32 *func_8003099C_h5FE8() asm("func_8003099C");
extern void func_800961A4_h5FE8() asm("func_800961A4");
extern void func_80029C68_h5FE8() asm("func_80029C68");
extern void func_8002E5B8_h5FE8() asm("func_8002E5B8");
void func_801C5FE8(void) {
    s32 *p = func_8003099C_h5FE8(0);
    s32 q = *p;
    D_801C68B4_h5FE8 = p;
    func_800961A4_h5FE8(q, 1);
    func_80029C68_h5FE8(D_801C686C_h5FE8);
    func_8002E5B8_h5FE8();
}

INCLUDE_ASM("asm/ov_eff_daimou_d/nonmatchings/daimou_d_801C5E04", func_801C6030);

s32 func_80029C94_b107(s32 *) asm("func_80029C94");
u8 **func_8003099C_b107(s32) asm("func_8003099C");
s32 func_8009635C_b107(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801C686C_b107 asm("D_801C686C");
extern u8 **D_801C68B4_b107 asm("D_801C68B4");

void func_801C61B0(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b107(0);
    temp_s0 = *temp_v0;
    D_801C68B4_b107 = temp_v0;
    func_8009635C_b107(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b107(&D_801C686C_b107);
}

INCLUDE_ASM("asm/ov_eff_daimou_d/nonmatchings/daimou_d_801C5E04", func_801C6204);

INCLUDE_ASM("asm/ov_eff_daimou_d/nonmatchings/daimou_d_801C5E04", func_801C6288);

void func_801C67A4(s32 arg0, u8 *arg1, u8 *arg2) {
    u8 unused[4];

    arg1[0] = arg2[0];
    arg1[1] = arg2[1];
    arg1[2] = arg2[2];
}

s32 func_80097918_b2(s32, s32, s32) asm("func_80097918");
s32 SetRotMatrix_b2(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b2(s32) asm("SetTransMatrix");
s32 func_8009CDDC_b2(s32, s32) asm("func_8009CDDC");
s32 func_801C6288_b2(s32, s32, s32) asm("func_801C6288");
extern s32 D_800A123C_b2 asm("D_800A123C");
extern s32 D_800A1240_b2 asm("D_800A1240");
extern s32 D_800A1274_b2 asm("D_800A1274");

void func_801C67D0(s32 arg0, s32 arg1) {
    func_80097918_b2(arg0, arg0 + 0x1E4, arg0 + 0x1EC);
    func_801C6288_b2(arg0, D_800A123C_b2, D_800A1240_b2);
    SetRotMatrix_b2(D_800A1274_b2);
    SetTransMatrix_b2(D_800A1274_b2);
    func_8009CDDC_b2(arg0, arg1);
}
