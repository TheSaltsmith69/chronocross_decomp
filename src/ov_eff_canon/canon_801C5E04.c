#include "common.h"

s32 func_8002CEB4_b0(s32, u8 *) asm("func_8002CEB4");
void func_801C5EB0_b0(void) asm("func_801C5EB0");
void func_801C5F98_b0(void) asm("func_801C5F98");
void func_801C6248_b0(void) asm("func_801C6248");
void func_801C5FA0_b0(s32, u8 *) asm("func_801C5FA0");

/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, u8 *arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C5FA0_b0(mode, arg1);
        break;
    case 0:
        func_801C5EB0_b0();
        break;
    case 1:
        func_801C5F98_b0();
        break;
    case 2:
        func_801C6248_b0();
        ret = func_8002CEB4_b0(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_canon/nonmatchings/canon_801C5E04", func_801C5EB0);

void func_801C5F98(void) {
}

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b13(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_1C5FDC_b13() asm("func_801C5FDC");
void func_801C5FA0(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b13(4, func_801C6610_b13_1C5FDC_b13) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_canon/nonmatchings/canon_801C5E04", func_801C5FDC);

s32 func_80029C94_b105(s32 *) asm("func_80029C94");
s32 func_800B409C_b105() asm("func_800B409C");
extern s32 D_801C6284_b105 asm("D_801C6284");

void func_801C6248(void) {
    func_80029C94_b105(&D_801C6284_b105);
    func_800B409C_b105();
}
