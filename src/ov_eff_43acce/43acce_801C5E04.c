#include "common.h"

INCLUDE_ASM("asm/ov_eff_43acce/nonmatchings/43acce_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_43acce/nonmatchings/43acce_801C5E04", func_801C5F10);

INCLUDE_ASM("asm/ov_eff_43acce/nonmatchings/43acce_801C5E04", func_801C5FB0);

extern s32 D_801C6678_b92 asm("D_801C6678");
extern s32 D_801C6688_b92 asm("D_801C6688");

void func_801C6010(u8 *arg0) {
    D_801C6678_b92 = 0x182;
    D_801C6688_b92 = (s32) -*(s16 *)(arg0 + 8);
}

INCLUDE_ASM("asm/ov_eff_43acce/nonmatchings/43acce_801C5E04", func_801C6030);

s32 func_80029C68_b93(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b93() asm("func_8002E5B8");
s32 func_801C6158_b93() asm("func_801C6158");
extern s32 D_801C65F8_b93 asm("D_801C65F8");
extern s32 D_801C6670_b93 asm("D_801C6670");

void func_801C60BC(void) {
    D_801C6670_b93 = 0;
    func_801C6158_b93();
    func_80029C68_b93(&D_801C65F8_b93);
    func_8002E5B8_b93();
}

INCLUDE_ASM("asm/ov_eff_43acce/nonmatchings/43acce_801C5E04", func_801C60F4);

INCLUDE_ASM("asm/ov_eff_43acce/nonmatchings/43acce_801C5E04", func_801C6158);

INCLUDE_ASM("asm/ov_eff_43acce/nonmatchings/43acce_801C5E04", func_801C6244);

INCLUDE_ASM("asm/ov_eff_43acce/nonmatchings/43acce_801C5E04", func_801C63C8);

s32 func_80029C94_b94(s32 *, u8 *) asm("func_80029C94");
u8 **func_800309D0_b94(s32) asm("func_800309D0");
extern s32 D_801C65F8_b94 asm("D_801C65F8");
extern u8 **D_801C6684_b94 asm("D_801C6684");

void func_801C656C(void) {
    u8 *temp_a1;
    u8 **temp_v0;

    temp_v0 = func_800309D0_b94(0);
    temp_a1 = *temp_v0;
    D_801C6684_b94 = temp_v0;
    *(s32 *)(temp_a1 + 0x88) = 0;
    func_80029C94_b94(&D_801C65F8_b94, temp_a1);
}
