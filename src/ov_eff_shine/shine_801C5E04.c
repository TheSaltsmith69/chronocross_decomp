#include "common.h"

INCLUDE_ASM("asm/ov_eff_shine/nonmatchings/shine_801C5E04", func_801C5E04);

s32 func_80029C68_b8(s32 *) asm("func_80029C68");
u8 *func_8003099C_b8(s32) asm("func_8003099C");
s32 func_80041F0C_b8(s32, s32) asm("func_80041F0C");
s32 func_8009B0D8_b8(s32, s32, u8) asm("func_8009B0D8");
s32 func_800B4058_b8(s32) asm("func_800B4058");
s32 func_800B417C_b8() asm("func_800B417C");
extern s32 D_801C61C0_b8 asm("D_801C61C0");
void func_801C5F88(void)
{
  s32 var_s0;
  u8 *temp_v0;
  func_80029C68_b8(&D_801C61C0_b8);
  func_800B4058_b8(1);
  func_800B417C_b8();
  if (func_80041F0C_b8(0x1A, 0x6E69616D) != 0)
  {
    var_s0 = 0;
    for (;;)
    {
      temp_v0 = func_8003099C_b8(var_s0);
      if (temp_v0 == 0)
      {
        break;
      }
      *((s16 *) (temp_v0 + 0xC)) = 0x80;
      func_8009B0D8_b8(*((s32 *) temp_v0), 0x80, *((u8 *) (temp_v0 + 0x1A)));
      var_s0 += 1;
    }

  }
}

void func_801C6010(void) {
}

INCLUDE_ASM("asm/ov_eff_shine/nonmatchings/shine_801C5E04", func_801C6018);

s32 func_80029C94_b197(s32 *) asm("func_80029C94");
s32 func_800B409C_b197() asm("func_800B409C");
extern s32 D_801C61C0_b197 asm("D_801C61C0");

void func_801C615C(void) {
    func_80029C94_b197(&D_801C61C0_b197);
    func_800B409C_b197();
}
