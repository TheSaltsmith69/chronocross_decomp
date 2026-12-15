#include "common.h"

INCLUDE_ASM("asm/ov_eff_hip/nonmatchings/hip_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_hip/nonmatchings/hip_801C5E04", func_801C5EB0);

void func_801C5F38(void) {
}

INCLUDE_ASM("asm/ov_eff_hip/nonmatchings/hip_801C5E04", func_801C5F40);

INCLUDE_ASM("asm/ov_eff_hip/nonmatchings/hip_801C5E04", func_801C5F7C);

s32 func_80029C94_b141(s32 *) asm("func_80029C94");
s32 func_800B409C_b141() asm("func_800B409C");
extern s32 D_801C6224_b141 asm("D_801C6224");

void func_801C61E8(void) {
    func_80029C94_b141(&D_801C6224_b141);
    func_800B409C_b141();
}
