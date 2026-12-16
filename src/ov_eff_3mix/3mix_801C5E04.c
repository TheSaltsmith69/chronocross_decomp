#include "common.h"

INCLUDE_ASM("asm/ov_eff_3mix/nonmatchings/3mix_801C5E04", func_801C5E04);

/* twin of func_801C5F14 */
s32 func_80029C68_b4_b19(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b4_b19() asm("func_8002E5B8");
u8 *func_8003099C_b4_b19(s32) asm("func_8003099C");
s32 func_80041F0C_b4_b19(s32, s32) asm("func_80041F0C");
s32 func_8009B0D8_b4_b19(s32, s32, u8) asm("func_8009B0D8");
s32 func_800B4058_b4_b19(s32) asm("func_800B4058");
s32 func_800B417C_b4_b19() asm("func_800B417C");
extern s32 D_801C6004_b4_1C6734_b19 asm("D_801C6734");
void func_801C60F8(void)
{
  s32 var_s0;
  u8 *temp_v0;
  func_80029C68_b4_b19(&D_801C6004_b4_1C6734_b19);
  func_8002E5B8_b4_b19();
  func_800B4058_b4_b19(1);
  func_800B417C_b4_b19();
  if (func_80041F0C_b4_b19(0x1A, 0x6E69616D) != 0)
  {
    var_s0 = 0;
    for (;;)
    {
      temp_v0 = func_8003099C_b4_b19(var_s0);
      if (temp_v0 == 0)
      {
        break;
      }
      *((s16 *) (temp_v0 + 0xC)) = 0x80;
      func_8009B0D8_b4_b19(*((s32 *) temp_v0), 0x80, *((u8 *) (temp_v0 + 0x1A)));
      var_s0 += 1;
    }

  }
}

void func_801C6188(void) {
}

INCLUDE_ASM("asm/ov_eff_3mix/nonmatchings/3mix_801C5E04", func_801C6190);

INCLUDE_ASM("asm/ov_eff_3mix/nonmatchings/3mix_801C5E04", func_801C64C4);

s32 func_80029C94_b87(s32 *) asm("func_80029C94");
s32 func_800B409C_b87() asm("func_800B409C");
extern s32 D_801C6734_b87 asm("D_801C6734");

void func_801C6678(void) {
    func_80029C94_b87(&D_801C6734_b87);
    func_800B409C_b87();
}
