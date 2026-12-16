#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
/* Effect entry: mode 0 and 1 run the start/end hooks; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C6E88();
        break;
    case 1:
        func_801C7210();
        break;
    case 2:
        func_801C74A4();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C5E9C);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C5FDC);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C6294);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C6548);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C6884);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C6B40);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C6E88);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C6FC8);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C7160);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C7210);

extern u8 *D_801C85A0_b84 asm("D_801C85A0");

void func_801C74A4(void) {
    *(s16 *)(D_801C85A0_b84 + 0x12) = 0;
}

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C74B4);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C7608);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C7960);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C7DCC);

INCLUDE_ASM("asm/ov_eff_2boll/nonmatchings/2boll_801C5E04", func_801C8110);
