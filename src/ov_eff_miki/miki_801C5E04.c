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
        func_801C6ED4();
        break;
    case 2:
        func_801C6F68();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_miki/nonmatchings/miki_801C5E04", func_801C5E9C);

INCLUDE_ASM("asm/ov_eff_miki/nonmatchings/miki_801C5E04", func_801C5FDC);

INCLUDE_ASM("asm/ov_eff_miki/nonmatchings/miki_801C5E04", func_801C6294);

INCLUDE_ASM("asm/ov_eff_miki/nonmatchings/miki_801C5E04", func_801C6548);

INCLUDE_ASM("asm/ov_eff_miki/nonmatchings/miki_801C5E04", func_801C6884);

INCLUDE_ASM("asm/ov_eff_miki/nonmatchings/miki_801C5E04", func_801C6B40);

s32 func_8002E5B8_b172() asm("func_8002E5B8");
u8 *func_8003099C_b172(s32) asm("func_8003099C");
s32 func_8009B0D8_b172(s32, s32, u8) asm("func_8009B0D8");
extern s32 D_801C6F70_b172 asm("D_801C6F70");
extern u8 *D_801C6F90_b172 asm("D_801C6F90");

void func_801C6E88(void) {
    u8 *temp_v0;

    D_801C6F70_b172 = 0;
    func_8002E5B8_b172();
    temp_v0 = func_8003099C_b172(0);
    D_801C6F90_b172 = temp_v0;
    *(s16 *)(temp_v0 + 0xC) = 0x80;
    func_8009B0D8_b172(*(s32 *)temp_v0, 0x80, *(u8 *)(temp_v0 + 0x1A));
}

INCLUDE_ASM("asm/ov_eff_miki/nonmatchings/miki_801C5E04", func_801C6ED4);

void func_801C6F68(void) {
}
