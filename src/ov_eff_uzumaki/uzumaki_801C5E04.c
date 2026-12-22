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

typedef struct { u8 pad[0x84]; s32 x84, x88, x8C; u8 pad2[0x14]; u16 xA4, xA6, xA8; } Obj_h6500;
typedef struct { s16 x0, x2, x4, x6, x8, xA, xC, xE; s32 x10, x14, x18; s16 x1C, x1E, x20, x22; u16 x24, x26, x28, x2A; Obj_h6500 **x2C; } Tmr_h6500;
extern s16 D_1F800010_h6500 asm("D_1F800010");
extern void func_80033F20_h6500(Tmr_h6500 *) asm("func_80033F20");
extern s32 func_80025114_h6500(s32) asm("func_80025114");
extern s32 func_80025044_h6500(s32) asm("func_80025044");
void func_801C6500(Tmr_h6500 *a0) {
    Obj_h6500 *o;
    s32 i;

    if (D_1F800010_h6500 != 0) {
        o = *a0->x2C;
        a0->x0 += D_1F800010_h6500;
        if (a0->x2 < a0->x0) {
            func_80033F20_h6500(a0);
        }
        for (i = 0; i != D_1F800010_h6500; i++) {
            a0->x8 += a0->xA >> 4;
            a0->xA += a0->xC;
            o->x88 -= a0->x14;
            a0->x14 += a0->x10;
            o->xA4 += a0->x24;
            o->xA6 += a0->x26;
            o->xA8 += a0->x28;
        }
        o->x84 = a0->x18 * func_80025114_h6500(a0->x8);
        o->x84 += a0->x1C << 12;
        o->x8C = a0->x18 * func_80025044_h6500(a0->x8);
        o->x8C += a0->x20 << 12;
    }
}

s32 func_80029C94_b226(s32 *) asm("func_80029C94");
s32 func_800B409C_b226() asm("func_800B409C");
extern s32 D_801C673C_b226 asm("D_801C673C");

void func_801C6680(void) {
    func_80029C94_b226(&D_801C673C_b226);
    func_800B409C_b226();
}
