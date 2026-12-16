#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b2_b706(s32, s32) asm("func_8002CEB4");
void func_801CAEA8_b2_1C6F78_b706(void) asm("func_801C6F78");
void func_801CAFCC_b2_1C7164_b706(void) asm("func_801C7164");
void func_801CB138_b2_1C7408_b706(void) asm("func_801C7408");
void func_801CAE84_b2_1C6EA0_b706(s32) asm("func_801C6EA0");
/* Effect entry: mode 0/1/2 run hooks, 0x180 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x180 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CAEA8_b2_1C6F78_b706();
        break;
    case 0x180:
        func_801CAE84_b2_1C6EA0_b706(arg1);
        break;
    case 1:
        func_801CAFCC_b2_1C7164_b706();
        break;
    case 2:
        func_801CB138_b2_1C7408_b706();
        ret = func_8002CEB4_b2_b706(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b2_b706(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C5EB4);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C5FF4);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C62AC);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C6560);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C689C);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C6B58);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C6EA0);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C6F78);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C7164);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C7408);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C7478);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C75CC);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C7924);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C7D90);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C80D4);
