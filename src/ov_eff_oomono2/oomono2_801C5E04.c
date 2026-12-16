#include "common.h"

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C5ECC);

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C6000);

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C6254);

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C6534);

void func_801C6674(u8 *arg0)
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

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C66A8);

s32 func_801C6744(u8 *arg0, s32 arg1) {
    s16 v[4];
    u8 *a;

    a = (u8 *)(arg1 * 16 + (s32)arg0);
    arg0 = a + 0x10;
    v[0] = *(u16 *)arg0 - *(u16 *)a;
    v[1] = *(u16 *)(arg0 + 2) - *(u16 *)(a + 2);
    v[2] = *(u16 *)(arg0 + 4) - *(u16 *)(a + 4);
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

s32 func_801C66A8_b33(s32, s32) asm("func_801C66A8");
s32 func_801C67D0(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 == 0) {
        return -1;
    }
    return func_801C66A8_b33(arg0, arg2) >= arg1;
}

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C6810);

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C6958);

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C6A90);

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C6BB0);

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C6CD0);

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C6D88);

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C6F74);

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C7254);

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C7574);

extern u8 D_801C7E84_b25[] asm("D_801C7E84");
void func_801C7770(s32 arg0, u8 *arg1) {
    s32 i;
    u8 *base;
    s32 o;
    u8 *e;

    i = 0;
    base = D_801C7E84_b25;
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

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C77CC);

INCLUDE_ASM("asm/ov_eff_oomono2/nonmatchings/oomono2_801C5E04", func_801C7A54);

s32 func_80029C94_b188(s32 *) asm("func_80029C94");
extern s32 D_801C7DA4_b188 asm("D_801C7DA4");

void func_801C7CF8(void) {
    func_80029C94_b188(&D_801C7DA4_b188);
}
