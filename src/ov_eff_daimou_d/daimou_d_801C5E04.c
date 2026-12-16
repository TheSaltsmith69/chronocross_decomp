#include "common.h"

INCLUDE_ASM("asm/ov_eff_daimou_d/nonmatchings/daimou_d_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_daimou_d/nonmatchings/daimou_d_801C5E04", func_801C5EB4);

INCLUDE_ASM("asm/ov_eff_daimou_d/nonmatchings/daimou_d_801C5E04", func_801C5FE8);

INCLUDE_ASM("asm/ov_eff_daimou_d/nonmatchings/daimou_d_801C5E04", func_801C6030);

s32 func_80029C94_b107(s32 *) asm("func_80029C94");
u8 **func_8003099C_b107(s32) asm("func_8003099C");
s32 func_8009635C_b107(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801C686C_b107 asm("D_801C686C");
extern u8 **D_801C68B4_b107 asm("D_801C68B4");

void func_801C61B0(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b107(0);
    temp_s0 = *temp_v0;
    D_801C68B4_b107 = temp_v0;
    func_8009635C_b107(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b107(&D_801C686C_b107);
}

INCLUDE_ASM("asm/ov_eff_daimou_d/nonmatchings/daimou_d_801C5E04", func_801C6204);

INCLUDE_ASM("asm/ov_eff_daimou_d/nonmatchings/daimou_d_801C5E04", func_801C6288);

void func_801C67A4(s32 arg0, u8 *arg1, u8 *arg2) {
    u8 unused[4];

    arg1[0] = arg2[0];
    arg1[1] = arg2[1];
    arg1[2] = arg2[2];
}

INCLUDE_ASM("asm/ov_eff_daimou_d/nonmatchings/daimou_d_801C5E04", func_801C67D0);
