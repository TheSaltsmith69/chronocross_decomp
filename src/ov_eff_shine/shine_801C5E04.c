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

typedef struct { u8 r, g, b, a; } C2C334_h6018;
extern s16 D_1F800010_h6018 asm("D_1F800010");
void f_33F20_h6018(void *) asm("func_80033F20");
typedef struct { s16 cur; s16 total; C2C334_h6018 from; C2C334_h6018 to; u8 **obj; } F2CD70_h6018;
void func_801C6018(F2CD70_h6018 *arg0) {
    C2C334_h6018 c;
    u8 *o;
    if (D_1F800010_h6018 != 0) {
        o = *arg0->obj;
        if (arg0->total != 0) {
            c.r = arg0->from.r + (arg0->to.r - arg0->from.r) * arg0->cur / arg0->total;
            c.g = arg0->from.g + (arg0->to.g - arg0->from.g) * arg0->cur / arg0->total;
            c.b = arg0->from.b + (arg0->to.b - arg0->from.b) * arg0->cur / arg0->total;
        }
        arg0->cur += D_1F800010_h6018;
        if (arg0->total < arg0->cur) {
            c = arg0->to;
            f_33F20_h6018(arg0);
        }
        o[0x2C] = c.r;
        o[0x2D] = c.g;
        o[0x2E] = c.b;
    }
}

s32 func_80029C94_b197(s32 *) asm("func_80029C94");
s32 func_800B409C_b197() asm("func_800B409C");
extern s32 D_801C61C0_b197 asm("D_801C61C0");

void func_801C615C(void) {
    func_80029C94_b197(&D_801C61C0_b197);
    func_800B409C_b197();
}
