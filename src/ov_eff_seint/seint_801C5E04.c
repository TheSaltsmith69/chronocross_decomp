#include "common.h"

INCLUDE_ASM("asm/ov_eff_seint/nonmatchings/seint_801C5E04", func_801C5E04);

u8 *func_800A9E48_b11() asm("func_800A9E48");
extern s8 D_8006B479_b11 asm("D_8006B479");
extern s32 D_801C64E4_b11 asm("D_801C64E4");
extern u8 D_801C653C_b11[] asm("D_801C653C");
u8 *func_801C6024(s32 arg0)
{
  D_8006B479_b11 = 1;
  if (arg0 < 0)
  {
    return func_800A9E48_b11();
  }
  if (arg0 >= D_801C64E4_b11) {
        return 0;
    }
return (arg0 * 0x30) + (D_801C653C_b11);
}

u8 *func_800A9E24_b12() asm("func_800A9E24");
extern s8 D_8006B479_b12 asm("D_8006B479");
extern s32 D_801C64E8_b12 asm("D_801C64E8");
extern u8 D_801C683C_b12[] asm("D_801C683C");
u8 *func_801C6090(s32 arg0)
{
  D_8006B479_b12 = 1;
  if (arg0 < 0)
  {
    return func_800A9E24_b12();
  }
  if (arg0 >= D_801C64E8_b12) {
        return 0;
    }
return (arg0 * 0x30) + (D_801C683C_b12);
}

INCLUDE_ASM("asm/ov_eff_seint/nonmatchings/seint_801C5E04", func_801C60FC);

void func_801C6438(void) {
}

s32 func_80029C94_b194(s32 *) asm("func_80029C94");
s32 func_800308F8_b194(s32) asm("func_800308F8");
s32 func_80030904_b194(s32) asm("func_80030904");
s32 func_8003D504_b194(s32) asm("func_8003D504");
s32 func_80041C0C_b194(s32) asm("func_80041C0C");
s32 func_800994B4_b194(s32) asm("func_800994B4");
extern s32 D_801C64F0_b194 asm("D_801C64F0");
extern s32 D_801C64F4_b194 asm("D_801C64F4");
extern s32 D_801C6E3C_b194 asm("D_801C6E3C");
extern s32 D_801C6E40_b194 asm("D_801C6E40");
extern s32 D_801C6E44_b194 asm("D_801C6E44");

void func_801C6440(void) {
    func_80029C94_b194(&D_801C64F4_b194);
    func_800994B4_b194(D_801C6E3C_b194);
    func_800308F8_b194(D_801C6E44_b194);
    func_80030904_b194(D_801C6E40_b194);
    if (D_801C64F0_b194 != 0) {
        func_80041C0C_b194(D_801C64F0_b194);
        func_8003D504_b194(D_801C64F0_b194);
        D_801C64F0_b194 = 0;
    }
}
