#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b0_b710(s32, s32) asm("func_8002CEB4");
void func_801CB108_b0_b0_1C5F98_b710(void) asm("func_801C5F98");
void func_801CAEC8_b0_b0_1C5EF8_b710(s32) asm("func_801C5EF8");
void func_801CB008_b0_b0_1C5F50_b710(s32) asm("func_801C5F50");
void func_801CB0C0_b0_b0_1C5F74_b710(s32) asm("func_801C5F74");
void func_801CB134_b0_b0_1C60B0_b710(void) asm("func_801C60B0");
void func_801CB4CC_b0_b0_1C6244_b710(void) asm("func_801C6244");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB108_b0_b0_1C5F98_b710();
        break;
    case 0x180:
        func_801CAEC8_b0_b0_1C5EF8_b710(arg1);
        break;
    case 0x181:
        func_801CB008_b0_b0_1C5F50_b710(arg1);
        break;
    case 0x182:
        func_801CB0C0_b0_b0_1C5F74_b710(arg1);
        break;
    case 1:
        func_801CB134_b0_b0_1C60B0_b710();
        break;
    case 2:
        func_801CB4CC_b0_b0_1C6244_b710();
        ret = func_8002CEB4_b0_b0_b710(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b0_b710(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_mushi/nonmatchings/mushi_801C5E04", func_801C5EF8);

extern s32 D_801C7A3C_b177 asm("D_801C7A3C");
extern s32 D_801C7A44_b177 asm("D_801C7A44");
extern s32 D_801C7A4C_b177 asm("D_801C7A4C");

void func_801C5F50(u8 *arg0) {
    D_801C7A3C_b177 = 0;
    D_801C7A4C_b177 = 1;
    D_801C7A44_b177 = (s32) *(s16 *)(arg0 + 8);
}

extern s32 D_801C7A40_b178 asm("D_801C7A40");
extern s32 D_801C7A48_b178 asm("D_801C7A48");
extern s32 D_801C7A4C_b178 asm("D_801C7A4C");

void func_801C5F74(u8 *arg0) {
    D_801C7A40_b178 = 0;
    D_801C7A4C_b178 = 2;
    D_801C7A48_b178 = (s32) *(s16 *)(arg0 + 8);
}

INCLUDE_ASM("asm/ov_eff_mushi/nonmatchings/mushi_801C5E04", func_801C5F98);

INCLUDE_ASM("asm/ov_eff_mushi/nonmatchings/mushi_801C5E04", func_801C60B0);

s32 func_80029C94_b179(s32 *) asm("func_80029C94");
u8 **func_8003099C_b179(s32) asm("func_8003099C");
s32 func_8009635C_b179(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801C77A4_b179 asm("D_801C77A4");
extern u8 **D_801C781C_b179 asm("D_801C781C");

void func_801C6244(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b179(0);
    temp_s0 = *temp_v0;
    D_801C781C_b179 = temp_v0;
    func_8009635C_b179(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b179(&D_801C77A4_b179);
}

INCLUDE_ASM("asm/ov_eff_mushi/nonmatchings/mushi_801C5E04", func_801C6298);

s32 SetRotMatrix_b16(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b16(s32) asm("SetTransMatrix");
s32 func_80020E94_b16(s32, s32, s32) asm("func_80020E94");
s32 func_80097918_b16(s32, s32, s32) asm("func_80097918");
s32 func_800AB82C_b16(s32, s32) asm("func_800AB82C");
s32 func_801C63FC_b16(s32, s32) asm("func_801C63FC");
extern s32 D_800A123C_b16 asm("D_800A123C");
extern s32 D_800A1240_b16 asm("D_800A1240");
extern s32 D_800A1274_b16 asm("D_800A1274");
void func_801C6370(s32 arg0, s32 arg1)
{
  func_80097918_b16(arg0, arg0 + 0x1E4, arg0 + 0x1EC);
  func_800AB82C_b16(arg0, arg1);
  func_80020E94_b16(arg0, D_800A123C_b16, D_800A1240_b16);
  SetRotMatrix_b16(D_800A1274_b16);
  SetTransMatrix_b16(D_800A1274_b16);
  func_801C63FC_b16(arg0, arg1);
}

INCLUDE_ASM("asm/ov_eff_mushi/nonmatchings/mushi_801C5E04", func_801C63FC);

INCLUDE_ASM("asm/ov_eff_mushi/nonmatchings/mushi_801C5E04", func_801C66B4);

INCLUDE_ASM("asm/ov_eff_mushi/nonmatchings/mushi_801C5E04", func_801C69E4);

INCLUDE_ASM("asm/ov_eff_mushi/nonmatchings/mushi_801C5E04", func_801C6E44);

INCLUDE_ASM("asm/ov_eff_mushi/nonmatchings/mushi_801C5E04", func_801C723C);
