#include "common.h"

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C5EF8);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C5F98);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C5FD4);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C6100);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C61D0);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C6370);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C65B8);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C663C);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C6848);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C6A54);

s32 func_80094140_b5(s32) asm("func_80094140");
s32 SetRotMatrix_b5(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b5(s32) asm("SetTransMatrix");
s32 func_80094318_b5(s32) asm("func_80094318");
s32 func_8009CDDC_b5(s32, s32) asm("func_8009CDDC");
s32 func_800B63B4_b5(s32, s32) asm("func_800B63B4");
s32 func_801C6A54_b5(s32, s32, s32) asm("func_801C6A54");
extern u8 D_8006B30C_b5 asm("D_8006B30C");
extern s32 D_800A123C_b5 asm("D_800A123C");
extern s32 D_800A1240_b5 asm("D_800A1240");
extern s32 D_800A1274_b5 asm("D_800A1274");

void func_801C6F74(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s1;

    temp_s0 = D_800A123C_b5;
    temp_s1 = D_800A1240_b5;
    func_80094140_b5(arg0);
    func_80094318_b5(arg0);
    func_801C6A54_b5(arg0, temp_s0, temp_s1);
    SetRotMatrix_b5(D_800A1274_b5);
    SetTransMatrix_b5(D_800A1274_b5);
    if (D_8006B30C_b5 == 0) {
        func_8009CDDC_b5(arg0, arg1);
        return;
    }
    func_800B63B4_b5(arg0, arg1);
}

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C7024);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C722C);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C7338);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C76A0);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C7AB8);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C7E14);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C8230);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C8770);
