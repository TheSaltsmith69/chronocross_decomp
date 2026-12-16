#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b0_b709(s32, s32) asm("func_8002CEB4");
void func_801CB108_b0_b0_1C622C_b709(void) asm("func_801C622C");
void func_801CAEC8_b0_b0_1C5EF8_b709(s32) asm("func_801C5EF8");
void func_801CB008_b0_b0_1C6038_b709(s32) asm("func_801C6038");
void func_801CB0C0_b0_b0_1C60F0_b709(s32) asm("func_801C60F0");
void func_801CB134_b0_b0_1C633C_b709(void) asm("func_801C633C");
void func_801CB4CC_b0_b0_1C6640_b709(void) asm("func_801C6640");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB108_b0_b0_1C622C_b709();
        break;
    case 0x180:
        func_801CAEC8_b0_b0_1C5EF8_b709(arg1);
        break;
    case 0x181:
        func_801CB008_b0_b0_1C6038_b709(arg1);
        break;
    case 0x182:
        func_801CB0C0_b0_b0_1C60F0_b709(arg1);
        break;
    case 1:
        func_801CB134_b0_b0_1C633C_b709();
        break;
    case 2:
        func_801CB4CC_b0_b0_1C6640_b709();
        ret = func_8002CEB4_b0_b0_b709(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b0_b709(mode, arg1);
        break;
    }
    return ret;
}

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
