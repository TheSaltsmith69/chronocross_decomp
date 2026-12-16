#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b705(s32, u8 *) asm("func_8002CEB4");
void func_801C5EB0_b0_b705(void) asm("func_801C5EB0");
void func_801C5F98_b0_1C5FC8_b705(void) asm("func_801C5FC8");
void func_801C6248_b0_1C62B0_b705(void) asm("func_801C62B0");
void func_801C5FA0_b0_1C6008_b705(s32, u8 *) asm("func_801C6008");
/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, u8 *arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C5FA0_b0_1C6008_b705(mode, arg1);
        break;
    case 0:
        func_801C5EB0_b0_b705();
        break;
    case 1:
        func_801C5F98_b0_1C5FC8_b705();
        break;
    case 2:
        func_801C6248_b0_1C62B0_b705();
        ret = func_8002CEB4_b0_b705(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b705(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_jigoku/nonmatchings/jigoku_801C5E04", func_801C5EB0);

s32 func_80096888_b145(u8 *) asm("func_80096888");
extern u8 *D_8006B480_b145 asm("D_8006B480");

void func_801C5FC8(void) {
    if ((D_8006B480_b145 != NULL) && (*(u16 *)(D_8006B480_b145 + 0x7E) & 1)) {
        func_80096888_b145(D_8006B480_b145);
    }
}

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b16(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_1C6044_b16() asm("func_801C6044");
void func_801C6008(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b16(4, func_801C6610_b13_1C6044_b16) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_jigoku/nonmatchings/jigoku_801C5E04", func_801C6044);

s32 func_80029C94_b146(s32 *) asm("func_80029C94");
s32 func_800B409C_b146() asm("func_800B409C");
extern s32 D_801C62EC_b146 asm("D_801C62EC");

void func_801C62B0(void) {
    func_80029C94_b146(&D_801C62EC_b146);
    func_800B409C_b146();
}
