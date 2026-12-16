#include "common.h"

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801C5F10);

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

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801CB178);

INCLUDE_ASM("asm/ov_eff_hensin/nonmatchings/hensin_801C5E04", func_801CB19C);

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
