#include "common.h"

INCLUDE_ASM("asm/ov_eff_lasdes1/nonmatchings/lasdes1_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_lasdes1/nonmatchings/lasdes1_801C5E04", func_801C5F48);

INCLUDE_ASM("asm/ov_eff_lasdes1/nonmatchings/lasdes1_801C5E04", func_801C5F84);

INCLUDE_ASM("asm/ov_eff_lasdes1/nonmatchings/lasdes1_801C5E04", func_801C61F0);

INCLUDE_ASM("asm/ov_eff_lasdes1/nonmatchings/lasdes1_801C5E04", func_801C6380);

INCLUDE_ASM("asm/ov_eff_lasdes1/nonmatchings/lasdes1_801C5E04", func_801C659C);

INCLUDE_ASM("asm/ov_eff_lasdes1/nonmatchings/lasdes1_801C5E04", func_801C6728);

s32 func_80029C94_b162(s32 *) asm("func_80029C94");
s32 func_8003D504_b162(s32) asm("func_8003D504");
extern s32 D_801C8000_b162 asm("D_801C8000");
extern s32 D_801C8004_b162 asm("D_801C8004");
extern u8 *D_801C8008_b162 asm("D_801C8008");
extern s32 D_801C8018_b162 asm("D_801C8018");

void func_801C6880(void) {
    if (D_801C8000_b162 != 0) {
        func_8003D504_b162(D_801C8000_b162);
    }
    if (D_801C8004_b162 != 0) {
        func_8003D504_b162(D_801C8004_b162);
    }
    func_80029C94_b162(&D_801C8018_b162);
    *(u16 *)(D_801C8008_b162 + 0x7E) = (u16) (*(u16 *)(D_801C8008_b162 + 0x7E) & 0xFFFE);
}

INCLUDE_ASM("asm/ov_eff_lasdes1/nonmatchings/lasdes1_801C5E04", func_801C68F0);
