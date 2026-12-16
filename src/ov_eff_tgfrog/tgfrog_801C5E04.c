#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b712(s32, u8 *) asm("func_8002CEB4");
void func_801C5EB0_b0_b712(void) asm("func_801C5EB0");
void func_801C5F98_b0_1C5F40_b712(void) asm("func_801C5F40");
void func_801C6248_b0_1C6644_b712(void) asm("func_801C6644");
void func_801C5FA0_b0_1C5F48_b712(s32, u8 *) asm("func_801C5F48");
/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, u8 *arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C5FA0_b0_1C5F48_b712(mode, arg1);
        break;
    case 0:
        func_801C5EB0_b0_b712();
        break;
    case 1:
        func_801C5F98_b0_1C5F40_b712();
        break;
    case 2:
        func_801C6248_b0_1C6644_b712();
        ret = func_8002CEB4_b0_b712(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b712(mode, arg1);
        break;
    }
    return ret;
}

s32 func_80029C68_b215(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b215() asm("func_8002E5B8");
s32 func_80033974_b215(s32, s32) asm("func_80033974");
s32 func_80041AEC_b215(s32) asm("func_80041AEC");
s32 func_80041F0C_b215(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b215(s32) asm("func_80041F6C");
s32 func_80041FD4_b215(s32) asm("func_80041FD4");
s32 func_80042004_b215(s32) asm("func_80042004");
s32 func_80042214_b215(s32) asm("func_80042214");
extern s32 D_801C66B4_b215 asm("D_801C66B4");
extern s32 D_801C66B8_b215 asm("D_801C66B8");

void func_801C5EB0(void) {
    s32 temp_v0;
    s32 temp_v0_2;

    func_80029C68_b215(&D_801C66B8_b215);
    temp_v0 = func_80041F0C_b215(0x25, 0x706D6F63);
    if (temp_v0 != 0) {
        temp_v0_2 = func_80033974_b215(func_80041F6C_b215(temp_v0), 0);
        D_801C66B4_b215 = temp_v0_2;
        func_80041AEC_b215(temp_v0_2);
        func_80042004_b215(D_801C66B4_b215);
        func_80041FD4_b215(D_801C66B4_b215);
        func_80042214_b215(D_801C66B4_b215);
    }
    func_8002E5B8_b215();
}

void func_801C5F40(void) {
}

INCLUDE_ASM("asm/ov_eff_tgfrog/nonmatchings/tgfrog_801C5E04", func_801C5F48);

INCLUDE_ASM("asm/ov_eff_tgfrog/nonmatchings/tgfrog_801C5E04", func_801C60B0);

s32 func_80029C94_b216(s32 *) asm("func_80029C94");
s32 func_8003D504_b216(s32) asm("func_8003D504");
s32 func_80041C0C_b216(s32) asm("func_80041C0C");
extern s32 D_801C66B4_b216 asm("D_801C66B4");
extern s32 D_801C66B8_b216 asm("D_801C66B8");

void func_801C6644(void) {
    if (D_801C66B4_b216 != 0) {
        func_80041C0C_b216(D_801C66B4_b216);
        func_8003D504_b216(D_801C66B4_b216);
        D_801C66B4_b216 = 0;
    }
    func_80029C94_b216(&D_801C66B8_b216);
}
