#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b0_b708(s32, s32) asm("func_8002CEB4");
void func_801CB108_b0_b0_1C5F98_b708(void) asm("func_801C5F98");
void func_801CAEC8_b0_b0_1C5EF8_b708(s32) asm("func_801C5EF8");
void func_801CB008_b0_b0_1C5F50_b708(s32) asm("func_801C5F50");
void func_801CB0C0_b0_b0_1C5F74_b708(s32) asm("func_801C5F74");
void func_801CB134_b0_b0_1C608C_b708(void) asm("func_801C608C");
void func_801CB4CC_b0_b0_1C6220_b708(void) asm("func_801C6220");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB108_b0_b0_1C5F98_b708();
        break;
    case 0x180:
        func_801CAEC8_b0_b0_1C5EF8_b708(arg1);
        break;
    case 0x181:
        func_801CB008_b0_b0_1C5F50_b708(arg1);
        break;
    case 0x182:
        func_801CB0C0_b0_b0_1C5F74_b708(arg1);
        break;
    case 1:
        func_801CB134_b0_b0_1C608C_b708();
        break;
    case 2:
        func_801CB4CC_b0_b0_1C6220_b708();
        ret = func_8002CEB4_b0_b0_b708(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b0_b708(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C5EF8);

extern s32 D_801C7A0C_b122 asm("D_801C7A0C");
extern s32 D_801C7A14_b122 asm("D_801C7A14");
extern s32 D_801C7A1C_b122 asm("D_801C7A1C");

void func_801C5F50(u8 *arg0) {
    D_801C7A0C_b122 = 0;
    D_801C7A1C_b122 = 1;
    D_801C7A14_b122 = (s32) *(s16 *)(arg0 + 8);
}

extern s32 D_801C7A10_b123 asm("D_801C7A10");
extern s32 D_801C7A18_b123 asm("D_801C7A18");
extern s32 D_801C7A1C_b123 asm("D_801C7A1C");

void func_801C5F74(u8 *arg0) {
    D_801C7A10_b123 = 0;
    D_801C7A1C_b123 = 2;
    D_801C7A18_b123 = (s32) *(s16 *)(arg0 + 8);
}

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C5F98);

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C608C);

s32 func_80029C94_b124(s32 *) asm("func_80029C94");
u8 **func_8003099C_b124(s32) asm("func_8003099C");
s32 func_8009635C_b124(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801C7774_b124 asm("D_801C7774");
extern u8 **D_801C77EC_b124 asm("D_801C77EC");

void func_801C6220(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b124(0);
    temp_s0 = *temp_v0;
    D_801C77EC_b124 = temp_v0;
    func_8009635C_b124(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b124(&D_801C7774_b124);
}

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C6274);

/* twin of func_801C6370 */
s32 SetRotMatrix_b16_b22(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b16_b22(s32) asm("SetTransMatrix");
s32 func_80020E94_b16_b22(s32, s32, s32) asm("func_80020E94");
s32 func_80097918_b16_b22(s32, s32, s32) asm("func_80097918");
s32 func_800AB82C_b16_b22(s32, s32) asm("func_800AB82C");
s32 func_801C63FC_b16_1C63D8_b22(s32, s32) asm("func_801C63D8");
extern s32 D_800A123C_b16_b22 asm("D_800A123C");
extern s32 D_800A1240_b16_b22 asm("D_800A1240");
extern s32 D_800A1274_b16_b22 asm("D_800A1274");
void func_801C634C(s32 arg0, s32 arg1)
{
  func_80097918_b16_b22(arg0, arg0 + 0x1E4, arg0 + 0x1EC);
  func_800AB82C_b16_b22(arg0, arg1);
  func_80020E94_b16_b22(arg0, D_800A123C_b16_b22, D_800A1240_b16_b22);
  SetRotMatrix_b16_b22(D_800A1274_b16_b22);
  SetTransMatrix_b16_b22(D_800A1274_b16_b22);
  func_801C63FC_b16_1C63D8_b22(arg0, arg1);
}

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C63D8);

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C6690);

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C69C0);

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C6E1C);

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C7214);
