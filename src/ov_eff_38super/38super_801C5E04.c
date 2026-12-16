#include "common.h"

INCLUDE_ASM("asm/ov_eff_38super/nonmatchings/38super_801C5E04", func_801C5E04);

s32 func_80095928_b0(s32, s32) asm("func_80095928");
s32 func_80025044_b0(s32) asm("func_80025044");
extern s32 D_8007EE10_b0 asm("D_8007EE10");
extern s16 *D_800A123C_b0 asm("D_800A123C");
void func_801C5F04(s32 arg0)
{
  s32 sp10;
  s32 temp_v0;
  s16 *var_s0;
  s16 *var_s1;
  s32 var_s2;
  func_80095928_b0(arg0, (s32) (&sp10));
  var_s1 = D_800A123C_b0;
  var_s2 = 0;
  if (sp10 != 0)
  {
    do
    {
      var_s2 += 1;
      var_s0 = (void *) (2 + ((s32) var_s1));
      temp_v0 = *var_s1;
      *var_s0 = ((u16) (*var_s0)) + (func_80025044_b0((temp_v0 * 0x10) + (D_8007EE10_b0 * 8)) >> 6);
      var_s1 = (void *) (8 + ((s32) var_s1));
      var_s0 += 8;
    }
    while (var_s2 != sp10);
  }
}

INCLUDE_ASM("asm/ov_eff_38super/nonmatchings/38super_801C5E04", func_801C5F9C);

INCLUDE_ASM("asm/ov_eff_38super/nonmatchings/38super_801C5E04", func_801C6134);

s32 func_80029C68_b85(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b85() asm("func_8002E5B8");
extern s32 D_801C66AC_b85 asm("D_801C66AC");
extern s32 D_801C66DC_b85 asm("D_801C66DC");

void func_801C661C(void) {
    func_80029C68_b85(&D_801C66AC_b85);
    func_8002E5B8_b85();
    *(s16 *)(u8 *)(&D_801C66DC_b85) = 0;
    *(s16 *)((u8 *)(&D_801C66DC_b85) + 2) = -0x6C0;
    *(s16 *)((u8 *)(&D_801C66DC_b85) + 4) = 0;
}

void func_801C6660(void) {
}

s32 func_80029C94_b86(s32 *) asm("func_80029C94");
extern s32 D_801C66AC_b86 asm("D_801C66AC");

void func_801C6668(void) {
    func_80029C94_b86(&D_801C66AC_b86);
}
