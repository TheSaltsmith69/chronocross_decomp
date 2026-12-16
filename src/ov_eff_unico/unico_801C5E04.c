#include "common.h"

INCLUDE_ASM("asm/ov_eff_unico/nonmatchings/unico_801C5E04", func_801C5E04);

u8 *func_800A9E48_b1() asm("func_800A9E48");
extern s8 D_8006B479_b1 asm("D_8006B479");
extern s32 D_801C620C_b1 asm("D_801C620C");
extern u8 D_801C625C_b1[] asm("D_801C625C");
u8 *func_801C5EAC(s32 arg0)
{
  D_8006B479_b1 = 1;
  if (arg0 < 0)
  {
    return func_800A9E48_b1();
  }
  if (arg0 >= D_801C620C_b1) {
        return 0;
    }
return (arg0 * 0x30) + (D_801C625C_b1);
}

u8 *func_800A9E24_b5() asm("func_800A9E24");
extern s8 D_8006B479_b5 asm("D_8006B479");
extern s32 D_801C6210_b5 asm("D_801C6210");
extern u8 D_801C655C_b5[] asm("D_801C655C");
u8 *func_801C5F18(s32 arg0)
{
  D_8006B479_b5 = 1;
  if (arg0 < 0)
  {
    return func_800A9E24_b5();
  }
  if (arg0 >= D_801C6210_b5) {
        return 0;
    }
return (arg0 * 0x30) + (D_801C655C_b5);
}

INCLUDE_ASM("asm/ov_eff_unico/nonmatchings/unico_801C5E04", func_801C5F84);

void func_801C6198(void) {
}

s32 func_80029C94_b225(s32 *) asm("func_80029C94");
s32 func_800308F8_b225(s32) asm("func_800308F8");
s32 func_80030904_b225(s32) asm("func_80030904");
extern s32 D_801C6214_b225 asm("D_801C6214");
extern s32 D_801C685C_b225 asm("D_801C685C");
extern s32 D_801C6860_b225 asm("D_801C6860");

void func_801C61A0(void) {
    func_80029C94_b225(&D_801C6214_b225);
    func_800308F8_b225(D_801C6860_b225);
    func_80030904_b225(D_801C685C_b225);
}
