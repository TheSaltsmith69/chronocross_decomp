#include "common.h"

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C5ECC);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C6000);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C6118);

void func_801C6208(u8 *arg0)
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

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C623C);

/* twin of func_801C6744 */
s32 func_801C62D8(u8 *arg0, s32 arg1) {
    s16 v[4];
    u8 *a;

    a = (u8 *)(arg1 * 16 + (s32)arg0);
    arg0 = a + 0x10;
    v[0] = *(u16 *)arg0 - *(u16 *)a;
    v[1] = *(u16 *)(arg0 + 2) - *(u16 *)(a + 2);
    v[2] = *(u16 *)(arg0 + 4) - *(u16 *)(a + 4);
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

s32 func_801C623C_b30(s32, s32) asm("func_801C623C");
s32 func_801C6364(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 == 0) {
        return -1;
    }
    return func_801C623C_b30(arg0, arg2) >= arg1;
}

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C63A4);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C64EC);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C6624);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C6744);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C6864);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C691C);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C6A44);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C6B58);

extern u8 D_801C7B8C_b19[] asm("D_801C7B8C");
void func_801C6D54(s32 arg0, u8 *arg1) {
    s32 i;
    u8 *base;
    s32 o;
    u8 *e;

    i = 0;
    base = D_801C7B8C_b19;
    o = arg0 * 0x3F8;
    do {
        e = (u8 *)o + (s32)base;
        *(u16 *)(e + 0x38) = *(u16 *)arg1;
        *(u16 *)(e + 0x3A) = *(u16 *)(arg1 + 4);
        *(u16 *)(e + 0x3C) = *(u16 *)(arg1 + 8);
        o += 0x10;
        i++;
    } while (i < 0x3C);
}

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C6DA4);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C702C);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C7280);

s32 func_80029C94_b169(s32 *) asm("func_80029C94");
extern s32 D_801C7ABC_b169 asm("D_801C7ABC");

void func_801C74E8(void) {
    func_80029C94_b169(&D_801C7ABC_b169);
}

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C750C);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C75F4);
