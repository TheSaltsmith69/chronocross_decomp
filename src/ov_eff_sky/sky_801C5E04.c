#include "common.h"

INCLUDE_ASM("asm/ov_eff_sky/nonmatchings/sky_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_sky/nonmatchings/sky_801C5E04", func_801C5F44);

INCLUDE_ASM("asm/ov_eff_sky/nonmatchings/sky_801C5E04", func_801C6088);

INCLUDE_ASM("asm/ov_eff_sky/nonmatchings/sky_801C5E04", func_801C6208);

u16 *func_8003C630_b11(s32, s32 *) asm("func_8003C630");
void func_801C6250_b11() asm("func_801C6250");
void func_801C6214(s32 arg0, u8 *arg1)
{
  *func_8003C630_b11(4, func_801C6250_b11) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_sky/nonmatchings/sky_801C5E04", func_801C6250);

s32 func_80029C94_b201(s32 *) asm("func_80029C94");
s32 func_800B409C_b201() asm("func_800B409C");
extern s32 D_801C6508_b201 asm("D_801C6508");

void func_801C64BC(void) {
    func_80029C94_b201(&D_801C6508_b201);
    func_800B409C_b201();
}
