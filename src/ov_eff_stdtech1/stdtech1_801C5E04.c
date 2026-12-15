#include "common.h"

INCLUDE_ASM("asm/ov_eff_stdtech1/nonmatchings/stdtech1_801C5E04", func_801C5E04);

s32 func_80029C68_b207(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b207() asm("func_8002E5B8");
s32 func_800B4058_b207(s32) asm("func_800B4058");
s32 func_800B417C_b207() asm("func_800B417C");
extern s32 D_801C5F44_b207 asm("D_801C5F44");

void func_801C5EAC(void) {
    func_80029C68_b207(&D_801C5F44_b207);
    func_8002E5B8_b207();
    func_800B4058_b207(1);
    func_800B417C_b207();
}

void func_801C5EE8(void) {
}

s32 func_80029C94_b208(s32 *) asm("func_80029C94");
s32 func_800B409C_b208() asm("func_800B409C");
extern s32 D_801C5F44_b208 asm("D_801C5F44");

void func_801C5EF0(void) {
    func_80029C94_b208(&D_801C5F44_b208);
    func_800B409C_b208();
}
