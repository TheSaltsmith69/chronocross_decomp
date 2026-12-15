#include "common.h"

INCLUDE_ASM("asm/ov_eff_stdmag0/nonmatchings/stdmag0_801C5E04", func_801C5E04);

s32 func_80029C68_b204(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b204() asm("func_8002E5B8");
extern s32 D_801C5F2C_b204 asm("D_801C5F2C");

void func_801C5EAC(void) {
    func_80029C68_b204(&D_801C5F2C_b204);
    func_8002E5B8_b204();
}

void func_801C5ED8(void) {
}

s32 func_80029C94_b205(s32 *) asm("func_80029C94");
extern s32 D_801C5F2C_b205 asm("D_801C5F2C");

void func_801C5EE0(void) {
    func_80029C94_b205(&D_801C5F2C_b205);
}
