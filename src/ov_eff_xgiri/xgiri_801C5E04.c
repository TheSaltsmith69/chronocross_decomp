#include "common.h"

INCLUDE_ASM("asm/ov_eff_xgiri/nonmatchings/xgiri_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_xgiri/nonmatchings/xgiri_801C5E04", func_801C5EFC);

s32 func_80029C68_b10(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b10() asm("func_8002E5B8");
u8 *func_8003099C_b10(s32) asm("func_8003099C");
s32 func_80041F0C_b10(s32, s32) asm("func_80041F0C");
s32 func_8009B0D8_b10(s32, s32, u8) asm("func_8009B0D8");
s32 func_800B4058_b10(s32) asm("func_800B4058");
s32 func_800B417C_b10() asm("func_800B417C");
extern s32 D_801C6334_b10 asm("D_801C6334");
void func_801C5FB0(void)
{
  s32 var_s0;
  u8 *temp_v0;
  func_80029C68_b10(&D_801C6334_b10);
  func_8002E5B8_b10();
  func_800B4058_b10(1);
  func_800B417C_b10();
  if (func_80041F0C_b10(0x1A, 0x6E69616D) != 0)
  {
    var_s0 = 0;
    for (;;)
    {
      temp_v0 = func_8003099C_b10(var_s0);
      if (temp_v0 == 0)
      {
        break;
      }
      *((s16 *) (temp_v0 + 0xC)) = 0x80;
      func_8009B0D8_b10(*((s32 *) temp_v0), 0x80, *((u8 *) (temp_v0 + 0x1A)));
      var_s0 += 1;
    }

  }
}

void func_801C6040(void) {
}

u16 *func_8003C630_b9(s32, s32 *) asm("func_8003C630");
void func_801C6084_b9() asm("func_801C6084");
void func_801C6048(s32 arg0, u8 *arg1)
{
  *func_8003C630_b9(4, func_801C6084_b9) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_xgiri/nonmatchings/xgiri_801C5E04", func_801C6084);

s32 func_80029C94_b228(s32 *) asm("func_80029C94");
s32 func_800B409C_b228() asm("func_800B409C");
extern s32 D_801C6334_b228 asm("D_801C6334");

void func_801C62F0(void) {
    func_80029C94_b228(&D_801C6334_b228);
    func_800B409C_b228();
}
