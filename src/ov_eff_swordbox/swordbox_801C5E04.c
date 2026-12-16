#include "common.h"

INCLUDE_ASM("asm/ov_eff_swordbox/nonmatchings/swordbox_801C5E04", func_801C5E04);

extern s16 D_801C6914_b3[] asm("D_801C6914");
void func_801C5ECC(u8 *arg0) {
    s32 t;

    t = *(s16 *)(arg0 + 2);
    D_801C6914_b3[0] = t;
    t = *(s16 *)(arg0 + 6);
    D_801C6914_b3[1] = t;
    t = *(s16 *)(arg0 + 0xA);
    D_801C6914_b3[2] = t;
}

INCLUDE_ASM("asm/ov_eff_swordbox/nonmatchings/swordbox_801C5E04", func_801C5EF0);

void func_801C5FC0(void) {
}

u8 **func_800309D0_b8(s32) asm("func_800309D0");
u8 *func_8003C630_b8(s32, s32 *) asm("func_8003C630");
void func_801C6040_b8() asm("func_801C6040");
void func_801C5FC8(s32 arg0, u8 *arg1)
{
  u8 *temp_v0;
  u8 *temp_v0_2;
  temp_v0 = func_8003C630_b8(0x14, func_801C6040_b8);
  *((s16 *) temp_v0) = 0;
  *((u16 *) (temp_v0 + 2)) = (u16) (*((u16 *) (arg1 + 4)));
  temp_v0_2 = *func_800309D0_b8(0);
  *((u8 **) (temp_v0 + 0xC)) = temp_v0_2;
  *((s16 *) (temp_v0 + 0x10)) = (s16) (-((s16) (*((u16 *) (temp_v0_2 + 0x1C2)))));
  *((u16 *) (temp_v0 + 0x12)) = (u16) (*((u16 *) (arg1 + 8)));
}

INCLUDE_ASM("asm/ov_eff_swordbox/nonmatchings/swordbox_801C5E04", func_801C6040);

u16 *func_8003C630_b13(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13() asm("func_801C6610");
void func_801C65D4(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13(4, func_801C6610_b13) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_swordbox/nonmatchings/swordbox_801C5E04", func_801C6610);

s32 func_80029C94_b209(s32 *) asm("func_80029C94");
s32 func_800B409C_b209() asm("func_800B409C");
extern s32 D_801C68CC_b209 asm("D_801C68CC");

void func_801C687C(void) {
    func_80029C94_b209(&D_801C68CC_b209);
    func_800B409C_b209();
}
