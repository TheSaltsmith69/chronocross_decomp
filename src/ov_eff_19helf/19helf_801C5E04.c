#include "common.h"

INCLUDE_ASM("asm/ov_eff_19helf/nonmatchings/19helf_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_19helf/nonmatchings/19helf_801C5E04", func_801C6028);

INCLUDE_ASM("asm/ov_eff_19helf/nonmatchings/19helf_801C5E04", func_801C6190);

s32 func_80029C68_b76(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b76() asm("func_8002E5B8");
extern s32 D_801C637C_b76 asm("D_801C637C");

void func_801C6310(void) {
    func_80029C68_b76(&D_801C637C_b76);
    func_8002E5B8_b76();
}

void func_801C633C(void) {
}

s32 func_80029C94_b77(s32 *) asm("func_80029C94");
extern s32 D_801C637C_b77 asm("D_801C637C");

void func_801C6344(void) {
    func_80029C94_b77(&D_801C637C_b77);
}
