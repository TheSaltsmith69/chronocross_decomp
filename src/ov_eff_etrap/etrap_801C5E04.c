#include "common.h"

INCLUDE_ASM("asm/ov_eff_etrap/nonmatchings/etrap_801C5E04", func_801C5E04);

/* twin of func_801C5EAC */
u8 *func_800A9E48_b1_b0() asm("func_800A9E48");
extern s8 D_8006B479_b1_b0 asm("D_8006B479");
extern s32 D_801C620C_b1_1C6184_b0 asm("D_801C6184");
extern u8 D_801C625C_b1_1C61D4_b0[] asm("D_801C61D4");
u8 *func_801C5EAC(s32 arg0)
{
  D_8006B479_b1_b0 = 1;
  if (arg0 < 0)
  {
    return func_800A9E48_b1_b0();
  }
  if (arg0 >= D_801C620C_b1_1C6184_b0) {
        return 0;
    }
return (arg0 * 0x30) + (D_801C625C_b1_1C61D4_b0);
}

/* twin of func_801C5EAC */
u8 *func_800A9E48_b1_0A9E24_b6() asm("func_800A9E24");
extern s8 D_8006B479_b1_b6 asm("D_8006B479");
extern s32 D_801C620C_b1_1C6188_b6 asm("D_801C6188");
extern u8 D_801C625C_b1_1C64D4_b6[] asm("D_801C64D4");
u8 *func_801C5F18(s32 arg0)
{
  D_8006B479_b1_b6 = 1;
  if (arg0 < 0)
  {
    return func_800A9E48_b1_0A9E24_b6();
  }
  if (arg0 >= D_801C620C_b1_1C6188_b6) {
        return 0;
    }
return (arg0 * 0x30) + (D_801C625C_b1_1C64D4_b6);
}

INCLUDE_ASM("asm/ov_eff_etrap/nonmatchings/etrap_801C5E04", func_801C5F84);

void func_801C6110(void) {
}

s32 func_80029C94_b116(s32 *) asm("func_80029C94");
s32 func_800308F8_b116(s32) asm("func_800308F8");
s32 func_80030904_b116(s32) asm("func_80030904");
extern s32 D_801C618C_b116 asm("D_801C618C");
extern s32 D_801C67D4_b116 asm("D_801C67D4");
extern s32 D_801C67D8_b116 asm("D_801C67D8");

void func_801C6118(void) {
    func_80029C94_b116(&D_801C618C_b116);
    func_800308F8_b116(D_801C67D8_b116);
    func_80030904_b116(D_801C67D4_b116);
}
