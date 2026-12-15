#include "common.h"

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C5EF8);

extern s32 D_801C7A0C_b122 asm("D_801C7A0C");
extern s32 D_801C7A14_b122 asm("D_801C7A14");
extern s32 D_801C7A1C_b122 asm("D_801C7A1C");

void func_801C5F50(u8 *arg0) {
    D_801C7A0C_b122 = 0;
    D_801C7A1C_b122 = 1;
    D_801C7A14_b122 = (s32) *(s16 *)(arg0 + 8);
}

extern s32 D_801C7A10_b123 asm("D_801C7A10");
extern s32 D_801C7A18_b123 asm("D_801C7A18");
extern s32 D_801C7A1C_b123 asm("D_801C7A1C");

void func_801C5F74(u8 *arg0) {
    D_801C7A10_b123 = 0;
    D_801C7A1C_b123 = 2;
    D_801C7A18_b123 = (s32) *(s16 *)(arg0 + 8);
}

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C5F98);

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C608C);

s32 func_80029C94_b124(s32 *) asm("func_80029C94");
u8 **func_8003099C_b124(s32) asm("func_8003099C");
s32 func_8009635C_b124(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801C7774_b124 asm("D_801C7774");
extern u8 **D_801C77EC_b124 asm("D_801C77EC");

void func_801C6220(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b124(0);
    temp_s0 = *temp_v0;
    D_801C77EC_b124 = temp_v0;
    func_8009635C_b124(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b124(&D_801C7774_b124);
}

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C6274);

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C634C);

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C63D8);

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C6690);

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C69C0);

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C6E1C);

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C7214);
