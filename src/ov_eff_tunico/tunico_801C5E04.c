#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b714(s32, u8 *) asm("func_8002CEB4");
void func_801C5EB0_b0_1C5F88_b714(void) asm("func_801C5F88");
void func_801C5F98_b0_1C61FC_b714(void) asm("func_801C61FC");
void func_801C6248_b0_1C6830_b714(void) asm("func_801C6830");
void func_801C5FA0_b0_1C6204_b714(s32, u8 *) asm("func_801C6204");
/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, u8 *arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C5FA0_b0_1C6204_b714(mode, arg1);
        break;
    case 0:
        func_801C5EB0_b0_1C5F88_b714();
        break;
    case 1:
        func_801C5F98_b0_1C61FC_b714();
        break;
    case 2:
        func_801C6248_b0_1C6830_b714();
        ret = func_8002CEB4_b0_b714(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b714(mode, arg1);
        break;
    }
    return ret;
}

u8 *func_800A9E48_b2() asm("func_800A9E48");
extern s8 D_8006B479_b2 asm("D_8006B479");
extern s32 D_801C68C8_b2 asm("D_801C68C8");
extern u8 D_801C6910_b2[] asm("D_801C6910");
u8 *func_801C5EB0(s32 arg0)
{
  D_8006B479_b2 = 1;
  if (arg0 < 0)
  {
    return func_800A9E48_b2();
  }
  if (arg0 >= D_801C68C8_b2) {
        return 0;
    }
return (arg0 * 0x30) + (D_801C6910_b2);
}

u8 *func_800A9E24_b6() asm("func_800A9E24");
extern s8 D_8006B479_b6 asm("D_8006B479");
extern s32 D_801C68CC_b6 asm("D_801C68CC");
extern u8 D_801C6C10_b6[] asm("D_801C6C10");
u8 *func_801C5F1C(s32 arg0)
{
  D_8006B479_b6 = 1;
  if (arg0 < 0)
  {
    return func_800A9E24_b6();
  }
  if (arg0 >= D_801C68CC_b6) {
        return 0;
    }
return (arg0 * 0x30) + (D_801C6C10_b6);
}

INCLUDE_ASM("asm/ov_eff_tunico/nonmatchings/tunico_801C5E04", func_801C5F88);

void func_801C61FC(void) {
}

/* twin of func_801C5EE4 */
s32 func_8002A228_b4_b20(s32) asm("func_8002A228");
u8 *func_8003C630_b4_b20(s32, s32 *) asm("func_8003C630");
s32 func_80041F6C_b4_b20(s32) asm("func_80041F6C");
s32 func_8004227C_b4_b20(s32, s32, s32) asm("func_8004227C");
extern u8 *D_8006AF4C_b4_b20 asm("D_8006AF4C");
void func_801C5F7C_b4_1C629C_b20() asm("func_801C629C");
void func_801C6204(s32 arg0, u8 *arg1)
{
  s32 temp_s1;
  u8 *temp_v0;
  temp_s1 = func_8004227C_b4_b20(0x14, 0, (*((s32 *) (D_8006AF4C_b4_b20 + 8))) & 0x3F);
  temp_v0 = func_8003C630_b4_b20(0x14, func_801C5F7C_b4_1C629C_b20);
  *((s16 *) temp_v0) = 0;
  *((u16 *) (temp_v0 + 2)) = (u16) (*((u16 *) (arg1 + 4)));
  *((s32 *) (temp_v0 + 0xC)) = func_80041F6C_b4_b20(temp_s1);
  *((u16 *) (temp_v0 + 0x10)) = (u16) (*((u16 *) (arg1 + 8)));
  *((u16 *) (temp_v0 + 0x12)) = (u16) (*((u16 *) (arg1 + 0xA)));
  func_8002A228_b4_b20(0x70617274);
}

INCLUDE_ASM("asm/ov_eff_tunico/nonmatchings/tunico_801C5E04", func_801C629C);

s32 func_80029C94_b224(s32 *) asm("func_80029C94");
s32 func_800308F8_b224(s32) asm("func_800308F8");
s32 func_80030904_b224(s32) asm("func_80030904");
s32 func_8003D504_b224(s32) asm("func_8003D504");
s32 func_80041C0C_b224(s32) asm("func_80041C0C");
extern s32 D_801C68C4_b224 asm("D_801C68C4");
extern s32 D_801C68D0_b224 asm("D_801C68D0");
extern s32 D_801C6F10_b224 asm("D_801C6F10");
extern s32 D_801C6F14_b224 asm("D_801C6F14");

void func_801C6830(void) {
    func_80029C94_b224(&D_801C68D0_b224);
    if (D_801C68C4_b224 != 0) {
        func_80041C0C_b224(D_801C68C4_b224);
        func_8003D504_b224(D_801C68C4_b224);
        D_801C68C4_b224 = 0;
    }
    func_800308F8_b224(D_801C6F14_b224);
    func_80030904_b224(D_801C6F10_b224);
}
