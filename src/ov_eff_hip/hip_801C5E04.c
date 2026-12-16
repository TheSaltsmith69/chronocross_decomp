#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b704(s32, u8 *) asm("func_8002CEB4");
void func_801C5EB0_b0_b704(void) asm("func_801C5EB0");
void func_801C5F98_b0_1C5F38_b704(void) asm("func_801C5F38");
void func_801C6248_b0_1C61E8_b704(void) asm("func_801C61E8");
void func_801C5FA0_b0_1C5F40_b704(s32, u8 *) asm("func_801C5F40");
/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, u8 *arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C5FA0_b0_1C5F40_b704(mode, arg1);
        break;
    case 0:
        func_801C5EB0_b0_b704();
        break;
    case 1:
        func_801C5F98_b0_1C5F38_b704();
        break;
    case 2:
        func_801C6248_b0_1C61E8_b704();
        ret = func_8002CEB4_b0_b704(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b704(mode, arg1);
        break;
    }
    return ret;
}

/* twin of func_801C5F88 */
s32 func_80029C68_b8_b1(s32 *) asm("func_80029C68");
u8 *func_8003099C_b8_b1(s32) asm("func_8003099C");
s32 func_80041F0C_b8_b1(s32, s32) asm("func_80041F0C");
s32 func_8009B0D8_b8_b1(s32, s32, u8) asm("func_8009B0D8");
s32 func_800B4058_b8_b1(s32) asm("func_800B4058");
s32 func_800B417C_b8_b1() asm("func_800B417C");
extern s32 D_801C61C0_b8_1C6224_b1 asm("D_801C6224");
void func_801C5EB0(void)
{
  s32 var_s0;
  u8 *temp_v0;
  func_80029C68_b8_b1(&D_801C61C0_b8_1C6224_b1);
  func_800B4058_b8_b1(1);
  func_800B417C_b8_b1();
  if (func_80041F0C_b8_b1(0x1A, 0x6E69616D) != 0)
  {
    var_s0 = 0;
    for (;;)
    {
      temp_v0 = func_8003099C_b8_b1(var_s0);
      if (temp_v0 == 0)
      {
        break;
      }
      *((s16 *) (temp_v0 + 0xC)) = 0x80;
      func_8009B0D8_b8_b1(*((s32 *) temp_v0), 0x80, *((u8 *) (temp_v0 + 0x1A)));
      var_s0 += 1;
    }

  }
}

void func_801C5F38(void) {
}

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b7(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_1C5F7C_b7() asm("func_801C5F7C");
void func_801C5F40(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b7(4, func_801C6610_b13_1C5F7C_b7) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_hip/nonmatchings/hip_801C5E04", func_801C5F7C);

s32 func_80029C94_b141(s32 *) asm("func_80029C94");
s32 func_800B409C_b141() asm("func_800B409C");
extern s32 D_801C6224_b141 asm("D_801C6224");

void func_801C61E8(void) {
    func_80029C94_b141(&D_801C6224_b141);
    func_800B409C_b141();
}
