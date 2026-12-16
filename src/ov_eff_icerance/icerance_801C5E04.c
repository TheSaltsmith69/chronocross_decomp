#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
/* Effect entry: mode 0 and 1 run the start/end hooks; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C5F28();
        break;
    case 1:
        func_801C5F94();
        break;
    case 2:
        func_801C5F9C();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_icerance/nonmatchings/icerance_801C5E04", func_801C5E9C);

INCLUDE_ASM("asm/ov_eff_icerance/nonmatchings/icerance_801C5E04", func_801C5F28);

void func_801C5F94(void) {
}

s32 func_80029C94_b142(s32 *) asm("func_80029C94");
extern s32 D_801C5FD8_b142 asm("D_801C5FD8");

void func_801C5F9C(void) {
    func_80029C94_b142(&D_801C5FD8_b142);
}
