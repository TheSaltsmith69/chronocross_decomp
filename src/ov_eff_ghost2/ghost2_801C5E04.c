#include "common.h"

s32 func_8002CEB4_b2(s32, s32) asm("func_8002CEB4");
void func_801CAEA8_b2(void) asm("func_801CAEA8");
void func_801CAFCC_b2(void) asm("func_801CAFCC");
void func_801CB138_b2(void) asm("func_801CB138");
void func_801CAE84_b2(s32) asm("func_801CAE84");

/* Effect entry: mode 0/1/2 run hooks, 0x180 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x180 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CAEA8_b2();
        break;
    case 0x180:
        func_801CAE84_b2(arg1);
        break;
    case 1:
        func_801CAFCC_b2();
        break;
    case 2:
        func_801CB138_b2();
        ret = func_8002CEB4_b2(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b2(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s32 w[8]; } Slot_g;
extern Slot_g D_801CB260_b1[] asm("D_801CB260");

/* Store a 32-byte record in slot N. */
void func_801C5EB4(s32 n, Slot_g *src) {
    D_801CB260_b1[n] = *src;
}

/* twin of func_801C5F4C */
extern s32 D_801CB66C_b7_1CB2A0_b5 asm("D_801CB2A0");
void func_801C5F08(s32 arg0, s32 arg1)
{
  *(arg0 + (&D_801CB66C_b7_1CB2A0_b5)) = arg1;
  arg0 = (arg0 * 2) * 2;
}

extern s32 D_801CB1D0_b125 asm("D_801CB1D0");

void func_801C5F20(s32 arg0) {
    D_801CB1D0_b125 = arg0;
}

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C5F2C);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C6070);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C6330);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C6678);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C6B1C);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C6F14);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C74AC);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C76B4);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C8040);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C8CE8);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C8FB0);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C92F8);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C96F0);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801C9DD0);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801CA6B8);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801CA954);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801CAD18);

extern s32 D_801CB22C_b0 asm("D_801CB22C");
extern s32 D_801CB230_b0 asm("D_801CB230");
extern s32 D_801CB234_b0 asm("D_801CB234");

/* Mode 0x180 handler: remember the mode and the effect's s16 at +4, clear the counter. */
void func_801CAE84(u8 *arg) {
    s32 v;

    D_801CB22C_b0 = 0x180;
    v = *(s16 *)(arg + 4);
    D_801CB230_b0 = 0;
    D_801CB234_b0 = v;
}

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801CAEA8);

INCLUDE_ASM("asm/ov_eff_ghost2/nonmatchings/ghost2_801C5E04", func_801CAFCC);

s32 func_80029C94_b126(s32 *) asm("func_80029C94");
s32 func_800B409C_b126() asm("func_800B409C");
extern s32 D_801CB1E8_b126 asm("D_801CB1E8");

void func_801CB138(void) {
    func_80029C94_b126(&D_801CB1E8_b126);
    func_800B409C_b126();
}
