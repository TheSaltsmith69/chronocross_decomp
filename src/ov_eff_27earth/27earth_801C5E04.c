#include "common.h"

s32 func_8002CEB4(s32, s32);
void func_801C5E9C(void);
void func_801C6260(void);
void func_801C6274(void);

/* Effect entry: mode 0 and 1 run the start/end hooks; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C5E9C();
        break;
    case 1:
        func_801C6260();
        break;
    case 2:
        func_801C6274();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_27earth/nonmatchings/27earth_801C5E04", func_801C5E9C);

INCLUDE_ASM("asm/ov_eff_27earth/nonmatchings/27earth_801C5E04", func_801C5EF4);

INCLUDE_ASM("asm/ov_eff_27earth/nonmatchings/27earth_801C5E04", func_801C6000);

/* twin of func_801C7288 */
u8 *func_80030814_b21_b18(s32, s32) asm("func_80030814");
u8 *func_80041F6C_b21_b18() asm("func_80041F6C");
void func_801C60D4(s32 arg0, const u8 *arg1)
{
  u8 *temp_v0;
  temp_v0 = func_80030814_b21_b18(*((s32 *) (((u8 *) func_80041F6C_b21_b18(arg0, arg1)) + 0x14)), 0xA);
  *((u16 *) (temp_v0 + 2)) = (u16) (*((u16 *) arg1));
  *((u16 *) (temp_v0 + 4)) = (u16) (*((u16 *) (arg1 + 2)));
  *((u16 *) (temp_v0 + 6)) = (u16) (*((u16 *) (arg1 + 4)));
}

u8 *func_80030814_b83(s32, s32) asm("func_80030814");
u8 *func_80041F6C_b83() asm("func_80041F6C");

void func_801C6128(void) {
    *(s8 *)((u8 *)(func_80030814_b83(*(s32 *)((u8 *)(func_80041F6C_b83()) + 0x14), 0x39)) + 2) = 0;
}

INCLUDE_ASM("asm/ov_eff_27earth/nonmatchings/27earth_801C5E04", func_801C6158);

extern s32 D_801C627C_c asm("D_801C627C"); extern s16 D_1F800010_c asm("D_1F800010");
void func_801C6260(void) { D_801C627C_c = D_1F800010_c; }

void func_801C6274(void) {
}
