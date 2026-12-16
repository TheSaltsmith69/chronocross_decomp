#include "common.h"

INCLUDE_ASM("asm/ov_eff_45infe/nonmatchings/45infe_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_45infe/nonmatchings/45infe_801C5E04", func_801C5EF8);

INCLUDE_ASM("asm/ov_eff_45infe/nonmatchings/45infe_801C5E04", func_801C5F54);

INCLUDE_ASM("asm/ov_eff_45infe/nonmatchings/45infe_801C5E04", func_801C6000);

INCLUDE_ASM("asm/ov_eff_45infe/nonmatchings/45infe_801C5E04", func_801C60F4);

INCLUDE_ASM("asm/ov_eff_45infe/nonmatchings/45infe_801C5E04", func_801C6190);

s32 func_80029C94_b99(s32 *) asm("func_80029C94");
extern s32 D_801C69B4_b99 asm("D_801C69B4");

void func_801C626C(void) {
    func_80029C94_b99(&D_801C69B4_b99);
}

INCLUDE_ASM("asm/ov_eff_45infe/nonmatchings/45infe_801C5E04", func_801C6290);

INCLUDE_ASM("asm/ov_eff_45infe/nonmatchings/45infe_801C5E04", func_801C63D8);

s32 func_80094140_b3(s32) asm("func_80094140");
s32 SetRotMatrix_b3(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b3(s32) asm("SetTransMatrix");
s32 func_80094318_b3(s32) asm("func_80094318");
s32 func_8009CDDC_b3(s32, s32) asm("func_8009CDDC");
s32 func_801C63D8_b3(s32, s32, s32) asm("func_801C63D8");
extern s32 D_800A123C_b3 asm("D_800A123C");
extern s32 D_800A1240_b3 asm("D_800A1240");
extern s32 D_800A1274_b3 asm("D_800A1274");

void func_801C68EC(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s2;

    temp_s0 = D_800A123C_b3;
    temp_s2 = D_800A1240_b3;
    func_80094140_b3(arg0);
    func_80094318_b3(arg0);
    func_801C63D8_b3(arg0, temp_s0, temp_s2);
    SetRotMatrix_b3(D_800A1274_b3);
    SetTransMatrix_b3(D_800A1274_b3);
    func_8009CDDC_b3(arg0, arg1);
}
