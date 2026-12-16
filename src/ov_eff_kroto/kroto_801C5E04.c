#include "common.h"

INCLUDE_ASM("asm/ov_eff_kroto/nonmatchings/kroto_801C5E04", func_801C5E04);

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b11(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_1C5FD0_b11() asm("func_801C5FD0");
void func_801C5F94(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b11(4, func_801C6610_b13_1C5FD0_b11) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_kroto/nonmatchings/kroto_801C5E04", func_801C5FD0);

INCLUDE_ASM("asm/ov_eff_kroto/nonmatchings/kroto_801C5E04", func_801C623C);

s32 func_80029C68_b155(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b155() asm("func_8002E5B8");
u8 **func_800309D0_b155(s32) asm("func_800309D0");
s32 func_80041F0C_b155(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b155(s32) asm("func_80041F6C");
extern s32 D_801C8950_b155 asm("D_801C8950");
extern s32 D_801C8954_b155 asm("D_801C8954");
extern s32 D_801C8958_b155 asm("D_801C8958");

void func_801C6360(void) {
    s32 temp_v0;
    s32 temp_v0_2;

    func_80029C68_b155(&D_801C8958_b155);
    func_8002E5B8_b155();
    temp_v0 = func_80041F0C_b155(0xA, 0x3065696B);
    if (temp_v0 != 0) {
        D_801C8950_b155 = func_80041F6C_b155(temp_v0);
    }
    temp_v0_2 = func_80041F0C_b155(0xA, 0x3165696B);
    if (temp_v0_2 != 0) {
        D_801C8954_b155 = func_80041F6C_b155(temp_v0_2);
    }
    *(s16 *)((u8 *)(*func_800309D0_b155(0)) + 0x146) = 8;
}

void func_801C63F0(void) {
}

s32 func_80029C94_b156(s32 *) asm("func_80029C94");
extern s32 D_801C8958_b156 asm("D_801C8958");

void func_801C63F8(void) {
    func_80029C94_b156(&D_801C8958_b156);
}

INCLUDE_ASM("asm/ov_eff_kroto/nonmatchings/kroto_801C5E04", func_801C641C);

INCLUDE_ASM("asm/ov_eff_kroto/nonmatchings/kroto_801C5E04", func_801C6968);
