#include "common.h"

INCLUDE_ASM("asm/ov_eff_golem/nonmatchings/golem_801C5E04", func_801C5E04);

s32 func_80029C68_b130(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b130() asm("func_8002E5B8");
extern s32 D_801C6184_b130 asm("D_801C6184");

void func_801C5FA8(void) {
    func_80029C68_b130(&D_801C6184_b130);
    func_8002E5B8_b130();
}

void func_801C5FD4(void) {
}

INCLUDE_ASM("asm/ov_eff_golem/nonmatchings/golem_801C5E04", func_801C5FDC);

INCLUDE_ASM("asm/ov_eff_golem/nonmatchings/golem_801C5E04", func_801C6090);

s32 func_80029C94_b131(s32 *) asm("func_80029C94");
extern s32 D_801C6184_b131 asm("D_801C6184");

void func_801C6144(void) {
    func_80029C94_b131(&D_801C6184_b131);
}
