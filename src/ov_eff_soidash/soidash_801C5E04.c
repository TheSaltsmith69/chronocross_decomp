#include "common.h"

INCLUDE_ASM("asm/ov_eff_soidash/nonmatchings/soidash_801C5E04", func_801C5E04);

s32 func_80029C68_b4(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b4() asm("func_8002E5B8");
u8 *func_8003099C_b4(s32) asm("func_8003099C");
s32 func_80041F0C_b4(s32, s32) asm("func_80041F0C");
s32 func_8009B0D8_b4(s32, s32, u8) asm("func_8009B0D8");
s32 func_800B4058_b4(s32) asm("func_800B4058");
s32 func_800B417C_b4() asm("func_800B417C");
extern s32 D_801C6004_b4 asm("D_801C6004");
void func_801C5F14(void)
{
  s32 var_s0;
  u8 *temp_v0;
  func_80029C68_b4(&D_801C6004_b4);
  func_8002E5B8_b4();
  func_800B4058_b4(1);
  func_800B417C_b4();
  if (func_80041F0C_b4(0x1A, 0x6E69616D) != 0)
  {
    var_s0 = 0;
    for (;;)
    {
      temp_v0 = func_8003099C_b4(var_s0);
      if (temp_v0 == 0)
      {
        break;
      }
      *((s16 *) (temp_v0 + 0xC)) = 0x80;
      func_8009B0D8_b4(*((s32 *) temp_v0), 0x80, *((u8 *) (temp_v0 + 0x1A)));
      var_s0 += 1;
    }

  }
}

void func_801C5FA4(void) {
}

s32 func_80029C94_b202(s32 *) asm("func_80029C94");
s32 func_800B409C_b202() asm("func_800B409C");
extern s32 D_801C6004_b202 asm("D_801C6004");

void func_801C5FAC(void) {
    func_80029C94_b202(&D_801C6004_b202);
    func_800B409C_b202();
}
