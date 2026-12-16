#include "common.h"

INCLUDE_ASM("asm/ov_eff_uzumaki/nonmatchings/uzumaki_801C5E04", func_801C5E04);

s32 func_80029C68_b13(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b13() asm("func_8002E5B8");
u8 *func_8003099C_b13(s32) asm("func_8003099C");
s32 func_80041F0C_b13(s32, s32) asm("func_80041F0C");
s32 func_8009B0D8_b13(s32, s32, u8) asm("func_8009B0D8");
s32 func_800B4058_b13(s32) asm("func_800B4058");
s32 func_800B417C_b13() asm("func_800B417C");
extern s32 D_801C673C_b13 asm("D_801C673C");
void func_801C6120(void)
{
  s32 var_s0;
  u8 *temp_v0;
  func_80029C68_b13(&D_801C673C_b13);
  func_8002E5B8_b13();
  func_800B4058_b13(1);
  func_800B417C_b13();
  if (func_80041F0C_b13(0x1A, 0x6E69616D) != 0)
  {
    var_s0 = 0;
    for (;;)
    {
      temp_v0 = func_8003099C_b13(var_s0);
      if (temp_v0 == 0)
      {
        break;
      }
      *((s16 *) (temp_v0 + 0xC)) = 0x80;
      func_8009B0D8_b13(*((s32 *) temp_v0), 0x80, *((u8 *) (temp_v0 + 0x1A)));
      var_s0 += 1;
    }

  }
}

void func_801C61B0(void) {
}

INCLUDE_ASM("asm/ov_eff_uzumaki/nonmatchings/uzumaki_801C5E04", func_801C61B8);

INCLUDE_ASM("asm/ov_eff_uzumaki/nonmatchings/uzumaki_801C5E04", func_801C6500);

s32 func_80029C94_b226(s32 *) asm("func_80029C94");
s32 func_800B409C_b226() asm("func_800B409C");
extern s32 D_801C673C_b226 asm("D_801C673C");

void func_801C6680(void) {
    func_80029C94_b226(&D_801C673C_b226);
    func_800B409C_b226();
}
