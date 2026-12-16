#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b702(s32, u8 *) asm("func_8002CEB4");
void func_801C5EB0_b0_b702(void) asm("func_801C5EB0");
void func_801C5F98_b0_1C5FC0_b702(void) asm("func_801C5FC0");
void func_801C6248_b0_1C6270_b702(void) asm("func_801C6270");
void func_801C5FA0_b0_1C5FC8_b702(s32, u8 *) asm("func_801C5FC8");
/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, u8 *arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C5FA0_b0_1C5FC8_b702(mode, arg1);
        break;
    case 0:
        func_801C5EB0_b0_b702();
        break;
    case 1:
        func_801C5F98_b0_1C5FC0_b702();
        break;
    case 2:
        func_801C6248_b0_1C6270_b702();
        ret = func_8002CEB4_b0_b702(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b702(mode, arg1);
        break;
    }
    return ret;
}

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
