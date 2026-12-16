#include "common.h"

s32 func_8002CEB4_b0_b1(s32, s32) asm("func_8002CEB4");
void func_801CB49C_b0_b1(void) asm("func_801CB49C");
void func_801CB178_b0_b1(s32) asm("func_801CB178");
void func_801CB19C_b0_b1(s32) asm("func_801CB19C");
void func_801CB1C0_b0_b1(s32) asm("func_801CB1C0");
void func_801CB1E0_b0_b1(s32) asm("func_801CB1E0");
void func_801CB624_b0_b1(void) asm("func_801CB624");
void func_801CB8A0_b0_b1(void) asm("func_801CB8A0");

/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182/0x183 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 0x183, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB49C_b0_b1();
        break;
    case 0x180:
        func_801CB178_b0_b1(arg1);
        break;
    case 0x181:
        func_801CB19C_b0_b1(arg1);
        break;
    case 0x182:
        func_801CB1C0_b0_b1(arg1);
        break;
    case 0x183:
        func_801CB1E0_b0_b1(arg1);
        break;
    case 1:
        func_801CB624_b0_b1();
        break;
    case 2:
        func_801CB8A0_b0_b1();
        ret = func_8002CEB4_b0_b1(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b1(mode, arg1);
        break;
    }
    return ret;
}

/* near-twin of func_801C5EB4 (0 immediates changed) */
typedef struct { s32 w[8]; } Slot_g;
extern Slot_g D_801CB260_b1_1CBA4C_b703[] asm("D_801CBA4C");
/* Store a 32-byte record in slot N. */
void func_801C5F10(s32 n, Slot_g *src) {
    D_801CB260_b1_1CBA4C_b703[n] = *src;
}

/* twin of func_801C5F4C */
extern s32 D_801CB66C_b7_1CBA8C_b9 asm("D_801CBA8C");
void func_801C5F64(s32 arg0, s32 arg1)
{
  *(arg0 + (&D_801CB66C_b7_1CBA8C_b9)) = arg1;
  arg0 = (arg0 * 2) * 2;
}

extern s32 D_801CB970_b135 asm("D_801CB970");

void func_801C5F7C(s32 arg0) {
    D_801CB970_b135 = arg0;
}

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C5F88);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C60CC);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C638C);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C66D4);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C6B78);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C6F70);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C7508);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C7710);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C809C);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C8D44);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C900C);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C9354);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C974C);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C9E2C);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801CA714);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801CA9B0);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801CAD74);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801CAEE0);

s32 func_8003D504_b136(s32) asm("func_8003D504");
s32 func_80095578_b136(s32) asm("func_80095578");
extern s32 D_801CBA24_b136 asm("D_801CBA24");
extern s32 D_801CBB98_b136 asm("D_801CBB98");
extern s32 D_801CBB9C_b136 asm("D_801CBB9C");

void func_801CB128(void) {
    if (D_801CBA24_b136 != 0) {
        func_80095578_b136(D_801CBB98_b136);
        func_8003D504_b136(D_801CBB9C_b136);
    }
    D_801CBA24_b136 = 0;
}

/* near-twin of func_801CAE84 (0 immediates changed) */
extern s32 D_801CB22C_b0_1CBA14_b704 asm("D_801CBA14");
extern s32 D_801CB230_b0_1CBA18_b704 asm("D_801CBA18");
extern s32 D_801CB234_b0_1CBA1C_b704 asm("D_801CBA1C");
/* Mode 0x180 handler: remember the mode and the effect's s16 at +4, clear the counter. */
void func_801CB178(u8 *arg) {
    s32 v;

    D_801CB22C_b0_1CBA14_b704 = 0x180;
    v = *(s16 *)(arg + 4);
    D_801CB230_b0_1CBA18_b704 = 0;
    D_801CB234_b0_1CBA1C_b704 = v;
}

/* near-twin of func_801CAE84 (1 immediates changed) */
extern s32 D_801CB22C_b0_1CBA14_b705 asm("D_801CBA14");
extern s32 D_801CB230_b0_1CBA18_b705 asm("D_801CBA18");
extern s32 D_801CB234_b0_1CBA1C_b705 asm("D_801CBA1C");
/* Mode 0x180 handler: remember the mode and the effect's s16 at +4, clear the counter. */
void func_801CB19C(u8 *arg) {
    s32 v;

    D_801CB22C_b0_1CBA14_b705 = 0x181;
    v = *(s16 *)(arg + 4);
    D_801CB230_b0_1CBA18_b705 = 0;
    D_801CB234_b0_1CBA1C_b705 = v;
}

/* twin of func_8003DD14 */
void f_3D504_t_0BA100(void) asm("func_800BA100");
void func_801CB1C0(void) {
    f_3D504_t_0BA100();
}

s32 func_800961A4_b137(s32, s32) asm("func_800961A4");
s32 func_800BA14C_b137() asm("func_800BA14C");
s32 func_801CB128_b137() asm("func_801CB128");
extern s32 D_801CBA14_b137 asm("D_801CBA14");
extern s32 D_801CBB5C_b137 asm("D_801CBB5C");

void func_801CB1E0(void) {
    func_801CB128_b137();
    func_800961A4_b137(D_801CBB5C_b137, 1);
    func_800BA14C_b137();
    D_801CBA14_b137 = 0;
}

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801CB21C);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801CB49C);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801CB624);

s32 func_80029C94_b138(s32 *) asm("func_80029C94");
extern s32 D_800A125C_b138 asm("D_800A125C");
extern s32 D_800D9B1C_b138 asm("D_800D9B1C");
extern s32 D_801CB988_b138 asm("D_801CB988");

void func_801CB8A0(void) {
    D_800D9B1C_b138 = D_800A125C_b138;
    func_80029C94_b138(&D_801CB988_b138);
}
