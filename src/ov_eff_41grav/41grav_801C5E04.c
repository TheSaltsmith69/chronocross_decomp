#include "common.h"

INCLUDE_ASM("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", func_801C5F10);

s32 *func_800309D0_b89(s32) asm("func_800309D0");
s32 func_800961A4_b89(s32, s32) asm("func_800961A4");
s32 func_8009635C_b89(s32, s32, s32) asm("func_8009635C");
extern s32 D_801C6794_b89 asm("D_801C6794");
extern s32 *D_801C67A0_b89 asm("D_801C67A0");
extern s32 D_801C67BC_b89 asm("D_801C67BC");

void func_801C5FF4(u8 *arg0) {
    s32 temp_s0;
    s32 *temp_v0;

    temp_v0 = func_800309D0_b89(0);
    temp_s0 = *temp_v0;
    D_801C67A0_b89 = temp_v0;
    func_800961A4_b89(temp_s0, 0x200);
    D_801C6794_b89 = 0x181;
    D_801C67BC_b89 = (s32) *(s16 *)(arg0 + 8);
    func_8009635C_b89(temp_s0, 6, 0xA);
}

INCLUDE_ASM("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", func_801C6064);

INCLUDE_ASM("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", func_801C60A8);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66CC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66D4);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66DC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66E4);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66E8);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66F8);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66FC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", jtbl_801C6704);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C6718);

INCLUDE_ASM("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", func_801C6150);

INCLUDE_ASM("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", func_801C61EC);

INCLUDE_ASM("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", func_801C6638);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C6794);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67A0);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67AC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67BC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67CC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67DC);
