#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
/* Effect entry: mode 0/1/2 run hooks, 0x100/0x101 do nothing, anything else goes to the default
 * handler. Modes 0, 1, 0x100 and 0x101 return `ret` unset (the original returns $s0). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C5EAC();
        break;
    case 1:
        func_801C5F3C();
        break;
    case 2:
        func_801C5F44();
        ret = func_8002CEB4(2, arg1);
        break;
    case 0x100:
    case 0x101:
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

s32 func_80029C68_b0(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b0() asm("func_8002E5B8");
u8 *func_8003099C_b0(s32) asm("func_8003099C");
s32 func_80041F0C_b0(s32, s32) asm("func_80041F0C");
s32 func_8009B0D8_b0(s32, s32, u8) asm("func_8009B0D8");
s32 func_800B4058_b0(s32) asm("func_800B4058");
s32 func_800B417C_b0() asm("func_800B417C");
extern s32 D_801C5F98_b0 asm("D_801C5F98");
void func_801C5EAC(void)
{
  s32 var_s0;
  u8 *temp_v0;
  func_80029C68_b0(&D_801C5F98_b0);
  func_8002E5B8_b0();
  func_800B4058_b0(1);
  func_800B417C_b0();
  if (func_80041F0C_b0(0x1A, 0x6E69616D) != 0)
  {
    var_s0 = 0;
    for (;;)
    {
      temp_v0 = func_8003099C_b0(var_s0);
      if (temp_v0 == 0)
      {
        break;
      }
      *((s16 *) (temp_v0 + 0xC)) = 0x80;
      func_8009B0D8_b0(*((s32 *) temp_v0), 0x80, *((u8 *) (temp_v0 + 0x1A)));
      var_s0 += 1;
    }

  }
}

void func_801C5F3C(void) {
}

s32 func_80029C94_b206(s32 *) asm("func_80029C94");
s32 func_800B409C_b206() asm("func_800B409C");
extern s32 D_801C5F98_b206 asm("D_801C5F98");

void func_801C5F44(void) {
    func_80029C94_b206(&D_801C5F98_b206);
    func_800B409C_b206();
}
