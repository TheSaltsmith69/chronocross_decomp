#include "common.h"

INCLUDE_ASM("asm/ov_eff_ghost1/nonmatchings/ghost1_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_ghost1/nonmatchings/ghost1_801C5E04", func_801C5EB0);

void func_801C5FC0(void) {
}

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b15(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_1C6004_b15() asm("func_801C6004");
void func_801C5FC8(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b15(4, func_801C6610_b13_1C6004_b15) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_ghost1/nonmatchings/ghost1_801C5E04", func_801C6004);

INCLUDE_ASM("asm/ov_eff_ghost1/nonmatchings/ghost1_801C5E04", func_801C6270);
