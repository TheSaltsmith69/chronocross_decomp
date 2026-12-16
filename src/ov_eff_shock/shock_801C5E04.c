#include "common.h"

INCLUDE_ASM("asm/ov_eff_shock/nonmatchings/shock_801C5E04", func_801C5E04);

s32 func_80029C68_b9(s32 *) asm("func_80029C68");
u8 *func_8003099C_b9(s32) asm("func_8003099C");
s32 func_80041F0C_b9(s32, s32) asm("func_80041F0C");
s32 func_8009B0D8_b9(s32, s32, u8) asm("func_8009B0D8");
s32 func_800B4058_b9(s32) asm("func_800B4058");
s32 func_800B417C_b9() asm("func_800B417C");
extern s32 D_801C6234_b9 asm("D_801C6234");
void func_801C5FB0(void)
{
  s32 var_s0;
  u8 *temp_v0;
  func_80029C68_b9(&D_801C6234_b9);
  func_800B4058_b9(1);
  func_800B417C_b9();
  if (func_80041F0C_b9(0x1A, 0x6E69616D) != 0)
  {
    var_s0 = 0;
    for (;;)
    {
      temp_v0 = func_8003099C_b9(var_s0);
      if (temp_v0 == 0)
      {
        break;
      }
      *((s16 *) (temp_v0 + 0xC)) = 0x80;
      func_8009B0D8_b9(*((s32 *) temp_v0), 0x80, *((u8 *) (temp_v0 + 0x1A)));
      var_s0 += 1;
    }

  }
}

void func_801C6038(void) {
}

INCLUDE_ASM("asm/ov_eff_shock/nonmatchings/shock_801C5E04", func_801C6040);

INCLUDE_ASM("asm/ov_eff_shock/nonmatchings/shock_801C5E04", func_801C6108);

s32 func_80029C94_b198(s32 *) asm("func_80029C94");
s32 func_800B409C_b198() asm("func_800B409C");
extern s32 D_801C6234_b198 asm("D_801C6234");

void func_801C61D0(void) {
    func_80029C94_b198(&D_801C6234_b198);
    func_800B409C_b198();
}
