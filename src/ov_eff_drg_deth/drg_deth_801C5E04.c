#include "common.h"

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C5F10);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C5F34);

/* twin of func_800DC308 */
extern s32 D_801C888C;
void func_801C5F44(void) {
    D_801C888C = 1;
}

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C5F54);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C5FC0);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C6120);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C6148);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C6170);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C61D0);

s32 func_80029C94_b113(s32 *) asm("func_80029C94");
u8 **func_8003099C_b113(s32) asm("func_8003099C");
s32 func_8009635C_b113(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801C7F78_b113 asm("D_801C7F78");
extern u8 **D_801C8010_b113 asm("D_801C8010");

void func_801C6288(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b113(0);
    temp_s0 = *temp_v0;
    D_801C8010_b113 = temp_v0;
    func_8009635C_b113(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b113(&D_801C7F78_b113);
}

void func_801C62DC(s32 arg0, u8 *arg1, u8 *arg2) {
    u8 unused[4];

    arg1[0] = arg2[0];
    arg1[1] = arg2[1];
    arg1[2] = arg2[2];
}

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C6308);

s32 func_80097918_b0(s32, s32, s32) asm("func_80097918");
s32 SetRotMatrix_b0(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b0(s32) asm("SetTransMatrix");
s32 func_80020E94_b0(s32, s32, s32) asm("func_80020E94");
s32 func_801C6460_b0(s32, s32) asm("func_801C6460");
extern s32 D_800A123C_b0 asm("D_800A123C");
extern s32 D_800A1240_b0 asm("D_800A1240");
extern s32 D_800A1274_b0 asm("D_800A1274");

void func_801C63E0(s32 arg0, s32 arg1) {
    func_80097918_b0(arg0, arg0 + 0x1E4, arg0 + 0x1EC);
    func_80020E94_b0(arg0, D_800A123C_b0, D_800A1240_b0);
    SetRotMatrix_b0(D_800A1274_b0);
    SetTransMatrix_b0(D_800A1274_b0);
    func_801C6460_b0(arg0, arg1);
}

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C6460);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C673C);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C6A98);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C6CF8);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C7198);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C7458);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C76F4);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C7C50);

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C7D9C);
