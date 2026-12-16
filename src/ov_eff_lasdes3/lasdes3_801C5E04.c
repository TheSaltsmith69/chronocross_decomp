#include "common.h"

INCLUDE_ASM("asm/ov_eff_lasdes3/nonmatchings/lasdes3_801C5E04", func_801C5E04);

u16 *func_8003C630_b10(s32, s32 *) asm("func_8003C630");
void func_801C60C0_b10() asm("func_801C60C0");
void func_801C6084(s32 arg0, u8 *arg1)
{
  *func_8003C630_b10(4, func_801C60C0_b10) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_lasdes3/nonmatchings/lasdes3_801C5E04", func_801C60C0);

INCLUDE_ASM("asm/ov_eff_lasdes3/nonmatchings/lasdes3_801C5E04", func_801C632C);

INCLUDE_ASM("asm/ov_eff_lasdes3/nonmatchings/lasdes3_801C5E04", func_801C6414);

void func_801C64D0(void) {
}

INCLUDE_ASM("asm/ov_eff_lasdes3/nonmatchings/lasdes3_801C5E04", func_801C64D8);

s32 func_80029C94_b166(s32 *) asm("func_80029C94");
extern s32 D_801C8DFC_b166 asm("D_801C8DFC");

void func_801C662C(void) {
    func_80029C94_b166(&D_801C8DFC_b166);
}

INCLUDE_ASM("asm/ov_eff_lasdes3/nonmatchings/lasdes3_801C5E04", func_801C6650);

INCLUDE_ASM("asm/ov_eff_lasdes3/nonmatchings/lasdes3_801C5E04", func_801C6BBC);
