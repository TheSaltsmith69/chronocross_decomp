#include "common.h"

INCLUDE_ASM("asm/ov_eff_jigoku/nonmatchings/jigoku_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_jigoku/nonmatchings/jigoku_801C5E04", func_801C5EB0);

s32 func_80096888_b145(u8 *) asm("func_80096888");
extern u8 *D_8006B480_b145 asm("D_8006B480");

void func_801C5FC8(void) {
    if ((D_8006B480_b145 != NULL) && (*(u16 *)(D_8006B480_b145 + 0x7E) & 1)) {
        func_80096888_b145(D_8006B480_b145);
    }
}

INCLUDE_ASM("asm/ov_eff_jigoku/nonmatchings/jigoku_801C5E04", func_801C6008);

INCLUDE_ASM("asm/ov_eff_jigoku/nonmatchings/jigoku_801C5E04", func_801C6044);

s32 func_80029C94_b146(s32 *) asm("func_80029C94");
s32 func_800B409C_b146() asm("func_800B409C");
extern s32 D_801C62EC_b146 asm("D_801C62EC");

void func_801C62B0(void) {
    func_80029C94_b146(&D_801C62EC_b146);
    func_800B409C_b146();
}
