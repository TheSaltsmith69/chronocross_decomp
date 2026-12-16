#include "common.h"

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C5E04);

s32 func_8001AAB8_b163() asm("func_8001AAB8");
s32 func_80033F20_b163(s32) asm("func_80033F20");

void func_801C63B0(s32 arg0) {
    if (func_8001AAB8_b163() != 0) {
        func_80033F20_b163(arg0);
    }
}

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C63E4);

/* near-twin of func_8002E284 (0 immediates changed) */
u8 *f_3C630_a_b5(s32, void *) asm("func_8003C630");
void func_801C63E4_b5(void) asm("func_801C63E4");
void func_801C6518(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *p = f_3C630_a_b5(0x10, func_801C63E4_b5);
    *(u16 *)(p + 4) = 0;
    p[0xC] = arg0;
    p[0xD] = arg1;
    p[0xE] = arg2;
    *(u16 *)(p + 6) = arg4;
}

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C6580);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C66C4);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C6818);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C6898);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C6920);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C69C0);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C6B0C);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C6C30);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C6DF8);

s32 func_801C72A8(u8 *arg0) {
    s32 var_v0;
    s32 var_v1;

    var_v0 = *(s32 *)(arg0 + 0x10);
    if (var_v0 <= 0) {
        var_v1 = 0;
        if (var_v0 != 0) {
            do {
                var_v0 = *(s32 *)var_v0; /* m2c-fix */
                var_v1 += 1;
            } while (var_v0 != 0);
        }
        var_v0 = var_v1;
    }
    return var_v0;
}

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C72DC);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C7408);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C78BC);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C79EC);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C7C64);

s32 func_80029C94_b165(s32 *) asm("func_80029C94");
u8 **func_80030934_b165(s32) asm("func_80030934");
s32 func_8003D504_b165(s32) asm("func_8003D504");
extern s8 D_8006B43E_b165 asm("D_8006B43E");
extern u8 D_8006B440_b165 asm("D_8006B440");
extern s32 D_801CA6B4_b165 asm("D_801CA6B4");
extern s32 D_801CA8E4_b165 asm("D_801CA8E4");
extern u8 D_801CA8E8_b165 asm("D_801CA8E8");

void func_801C8128(void) {
    s32 temp_a0;
    s32 var_s0;
    u8 *temp_v1;
    u8 **temp_v0;

    var_s0 = 0;
loop_1:
    temp_a0 = var_s0;
    var_s0 += 1;
    temp_v0 = func_80030934_b165(temp_a0);
    if (temp_v0 != NULL) {
        temp_v1 = *temp_v0;
        *(u16 *)(temp_v1 + 0x7E) = (u16) (*(u16 *)(temp_v1 + 0x7E) & 0xFFFE);
        goto loop_1;
    }
    func_80029C94_b165(&D_801CA6B4_b165);
    if (D_801CA8E4_b165 != 0) {
        func_8003D504_b165(D_801CA8E4_b165);
        D_801CA8E4_b165 = 0;
    }
    D_8006B43E_b165 = 1;
    D_8006B440_b165 = D_801CA8E8_b165;
}

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C81BC);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C8708);
