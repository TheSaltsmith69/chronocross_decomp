#include "common.h"

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C5ECC);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C5FB8);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C6058);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C6128);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C61B0);

s32 func_80029C94_b190(s32 *) asm("func_80029C94");
s32 func_800961A4_b190(s32, s32) asm("func_800961A4");
extern s32 D_801C7B8C_b190 asm("D_801C7B8C");
extern s32 D_801C7BF8_b190 asm("D_801C7BF8");

void func_801C63E4(void) {
    func_800961A4_b190(D_801C7BF8_b190, 1);
    func_80029C94_b190(&D_801C7B8C_b190);
}

extern s32 D_801C7BE4_b29 asm("D_801C7BE4");
extern s32 D_801C7C0C_b29 asm("D_801C7C0C");
void func_801C6418(u8 *arg0, u8 *arg1)
{
    u8 __repair_frame[8];
  u8 var_a2;
  var_a2 = 0;
  if (D_801C7BE4_b29 == 0x181)
  {
    if ((*((s16 *) (arg0 + 2))) < D_801C7C0C_b29)
    {
      var_a2 = 0xFF;
    }
  }
  else
  {
    var_a2 = 0x80;
  }
  *((s8 *) arg1) = var_a2;
  *((s8 *) (arg1 + 1)) = var_a2;
  *((s8 *) (arg1 + 2)) = var_a2;
}

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C646C);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C64F8);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C6774);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C688C);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C6B50);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C6E80);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C7284);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C767C);
