#include "common.h"

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C5ECC);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C6000);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C62AC);

void func_801C6394(u8 *arg0)
{
  s32 var_v1;
  u8 *var_a0;
  var_v1 = 0;
  do
  {
    *((s16 *) ((char *) (arg0) + var_v1 * 0x10)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 2)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 4)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 8)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 0xA)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 0xC)) = 0;
    var_v1 += 1;
  }
  while (var_v1 < 0x3C);
}

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C63C8);

s32 func_801C6464(u8 *arg0, s32 arg1) {
    s16 v[4];
    u8 *a;

    a = (u8 *)(arg1 * 16 + (s32)arg0);
    arg0 = a + 0x10;
    v[0] = *(u16 *)arg0 - *(u16 *)a;
    v[1] = *(u16 *)(arg0 + 2) - *(u16 *)(a + 2);
    v[2] = *(u16 *)(arg0 + 4) - *(u16 *)(a + 4);
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

s32 func_801C63C8_b32(s32, s32) asm("func_801C63C8");
s32 func_801C64F0(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 == 0) {
        return -1;
    }
    return func_801C63C8_b32(arg0, arg2) >= arg1;
}

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C6530);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C6678);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C67B0);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C68D0);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C69F0);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C6AA8);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C6C94);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C6E80);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C71A0);

extern u8 D_801C7A1C_b23[] asm("D_801C7A1C");
void func_801C739C(s32 arg0, u8 *arg1) {
    s32 i;
    u8 *base;
    s32 o;
    u8 *e;

    i = 0;
    base = D_801C7A1C_b23;
    o = arg0 * 0x3F8;
    do {
        e = (u8 *)o + (s32)base;
        *(u16 *)(e + 0x38) = *(u16 *)arg1;
        *(u16 *)(e + 0x3A) = *(u16 *)(arg1 + 4);
        *(u16 *)(e + 0x3C) = *(u16 *)(arg1 + 8);
        *(s16 *)(e + 0x40) = 0;
        *(s16 *)(e + 0x42) = 0;
        *(s16 *)(e + 0x44) = 0;
        o += 0x10;
        i++;
    } while (i < 0x3C);
}

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C73F8);

INCLUDE_ASM("asm/ov_eff_monfish/nonmatchings/monfish_801C5E04", func_801C7680);

s32 func_80029C94_b176(s32 *) asm("func_80029C94");
extern s32 D_801C793C_b176 asm("D_801C793C");

void func_801C78A8(void) {
    func_80029C94_b176(&D_801C793C_b176);
}
