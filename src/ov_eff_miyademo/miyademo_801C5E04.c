#include "common.h"

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", jtbl_801C68E4);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6978);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6984);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6988);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6994);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6998);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C69A4);

INCLUDE_ASM("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", func_801C62A8);

INCLUDE_ASM("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", func_801C64AC);

s32 func_801C64AC_b174(u8 *) asm("func_801C64AC");
extern u8 *D_8006B490_b174 asm("D_8006B490");

void func_801C6554(u8 *arg0) {
    u8 *var_s0;

    var_s0 = D_8006B490_b174;
    if (var_s0 != NULL) {
        do {
            if ((((u32) *(u32 *)(var_s0 + 8) >> 8) & 0x3F) == (*(s32 *)(arg0 + 8) & 0x3F)) {
                func_801C64AC_b174(var_s0);
            }
            var_s0 = *(u8 **)var_s0;
        } while (var_s0 != NULL);
    }
}

INCLUDE_ASM("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", func_801C65BC);

s32 func_8002A040_b175(s32) asm("func_8002A040");
s32 func_8002B434_b175(s32) asm("func_8002B434");
extern s32 D_8006AF34_b175 asm("D_8006AF34");
extern s32 D_8007EE28_b175 asm("D_8007EE28");
extern s32 D_801C6A6C_b175 asm("D_801C6A6C");

void func_801C6728(void) {
    if (!(func_8002A040_b175(0) & 0xFF) && (D_8006AF34_b175 == 1) && (D_8007EE28_b175 != D_801C6A6C_b175)) {
        func_8002B434_b175(D_8007EE28_b175);
    }
}

INCLUDE_ASM("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", func_801C6784);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C69C8);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A10);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A20);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A40);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A48);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A50);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A54);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A58);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A5C);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A60);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A68);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A6C);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A70);
