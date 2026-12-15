#include "common.h"

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C5EF8);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C5F4C);

extern s32 D_801CB580_b185 asm("D_801CB580");

void func_801C5F64(s32 arg0) {
    D_801CB580_b185 = arg0;
}

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C5F70);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C60B4);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C6374);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C66BC);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C6B60);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C6F58);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C74F0);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C76F8);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C8084);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C8D2C);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C8FF4);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C933C);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C9734);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C9E14);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801CA6FC);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801CA998);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801CAD5C);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801CAEC8);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801CB008);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801CB0C0);

s32 func_80029C68_b186(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b186() asm("func_8002E5B8");
extern s32 D_801CB598_b186 asm("D_801CB598");

void func_801CB108(void) {
    func_80029C68_b186(&D_801CB598_b186);
    func_8002E5B8_b186();
}

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801CB134);

s32 func_80029C94_b187(s32 *) asm("func_80029C94");
u8 **func_8003099C_b187(s32) asm("func_8003099C");
s32 func_8009635C_b187(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801CB598_b187 asm("D_801CB598");
extern u8 **D_801CB738_b187 asm("D_801CB738");

void func_801CB4CC(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b187(0);
    temp_s0 = *temp_v0;
    D_801CB738_b187 = temp_v0;
    func_8009635C_b187(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b187(&D_801CB598_b187);
}
