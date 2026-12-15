#include "common.h"

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C5EF8);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C6038);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C60F0);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C622C);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C627C);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C633C);

s32 func_80029C94_b154(s32 *) asm("func_80029C94");
u8 **func_8003099C_b154(s32) asm("func_8003099C");
s32 func_8009635C_b154(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801C7B94_b154 asm("D_801C7B94");
extern u8 **D_801C7C14_b154 asm("D_801C7C14");

void func_801C6640(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b154(0);
    temp_s0 = *temp_v0;
    D_801C7C14_b154 = temp_v0;
    func_8009635C_b154(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b154(&D_801C7B94_b154);
}

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C6694);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C67EC);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C6814);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C68E0);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C6BB4);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C6EE4);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C7280);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C772C);
