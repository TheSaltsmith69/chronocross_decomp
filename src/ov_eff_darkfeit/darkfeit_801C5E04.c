#include "common.h"

INCLUDE_ASM("asm/ov_eff_darkfeit/nonmatchings/darkfeit_801C5E04", func_801C5E04);

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b17(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_1C604C_b17() asm("func_801C604C");
void func_801C6010(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b17(4, func_801C6610_b13_1C604C_b17) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_darkfeit/nonmatchings/darkfeit_801C5E04", func_801C604C);

INCLUDE_ASM("asm/ov_eff_darkfeit/nonmatchings/darkfeit_801C5E04", func_801C62B8);

INCLUDE_ASM("asm/ov_eff_darkfeit/nonmatchings/darkfeit_801C5E04", func_801C6388);

void func_801C6444(void) {
}

INCLUDE_ASM("asm/ov_eff_darkfeit/nonmatchings/darkfeit_801C5E04", func_801C644C);

s32 func_80029C94_b108(s32 *) asm("func_80029C94");
extern s32 D_801C8C40_b108 asm("D_801C8C40");

void func_801C65A0(void) {
    func_80029C94_b108(&D_801C8C40_b108);
}

INCLUDE_ASM("asm/ov_eff_darkfeit/nonmatchings/darkfeit_801C5E04", func_801C65C4);

INCLUDE_ASM("asm/ov_eff_darkfeit/nonmatchings/darkfeit_801C5E04", func_801C6B30);
