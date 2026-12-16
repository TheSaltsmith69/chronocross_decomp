#include "common.h"

s32 func_8002CEB4_b0_b2(s32, s32) asm("func_8002CEB4");
void func_801CAEDC_b0_b2(void) asm("func_801CAEDC");
void func_801CAE9C_b0_b2(s32) asm("func_801CAE9C");
void func_801CAEBC_b0_b2(s32) asm("func_801CAEBC");
void func_801CB014_b0_b2(void) asm("func_801CB014");
void func_801CB01C_b0_b2(void) asm("func_801CB01C");

/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CAEDC_b0_b2();
        break;
    case 0x180:
        func_801CAE9C_b0_b2(arg1);
        break;
    case 0x181:
        func_801CAEBC_b0_b2(arg1);
        break;
    case 1:
        func_801CB014_b0_b2();
        break;
    case 2:
        func_801CB01C_b0_b2();
        ret = func_8002CEB4_b0_b2(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b2(mode, arg1);
        break;
    }
    return ret;
}

/* near-twin of func_801C5EB4 (0 immediates changed) */
typedef struct { s32 w[8]; } Slot_g;
extern Slot_g D_801CB260_b1_1CB120_b700[] asm("D_801CB120");
/* Store a 32-byte record in slot N. */
void func_801C5ECC(s32 n, Slot_g *src) {
    D_801CB260_b1_1CB120_b700[n] = *src;
}

extern s32 D_801CB160_b34[] asm("D_801CB160");
void func_801C5F20(s32 arg0, s32 arg1) {
    D_801CB160_b34[arg0] = arg1;
}

extern s32 D_801CB094_b222 asm("D_801CB094");

void func_801C5F38(s32 arg0) {
    D_801CB094_b222 = arg0;
}

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801C5F44);

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801C6088);

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801C6348);

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801C6690);

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801C6B34);

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801C6F2C);

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801C74C4);

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801C76CC);

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801C8058);

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801C8D00);

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801C8FC8);

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801C9310);

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801C9708);

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801C9DE8);

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801CA6D0);

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801CA96C);

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801CAD30);

/* twin of func_8003DD14 */
void f_3D504_t_0BA100(void) asm("func_800BA100");
void func_801CAE9C(void) {
    f_3D504_t_0BA100();
}

/* twin of func_8003DD14 */
void f_3D504_t_0BA14C(void) asm("func_800BA14C");
void func_801CAEBC(void) {
    f_3D504_t_0BA14C();
}

INCLUDE_ASM("asm/ov_eff_tumaru/nonmatchings/tumaru_801C5E04", func_801CAEDC);

void func_801CB014(void) {
}

s32 func_80029C94_b223(s32 *) asm("func_80029C94");
extern s32 D_801CB0AC_b223 asm("D_801CB0AC");

void func_801CB01C(void) {
    func_80029C94_b223(&D_801CB0AC_b223);
}
