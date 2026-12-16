#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b1_b702(s32, s32) asm("func_8002CEB4");
void func_801CB49C_b0_b1_1C60BC_b702(void) asm("func_801C60BC");
void func_801CB178_b0_b1_1C5F10_b702(s32) asm("func_801C5F10");
void func_801CB19C_b0_b1_1C5FB0_b702(s32) asm("func_801C5FB0");
void func_801CB1C0_b0_b1_1C6010_b702(s32) asm("func_801C6010");
void func_801CB1E0_b0_b1_1C6030_b702(s32) asm("func_801C6030");
void func_801CB624_b0_b1_1C63C8_b702(void) asm("func_801C63C8");
void func_801CB8A0_b0_b1_1C656C_b702(void) asm("func_801C656C");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182/0x183 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 0x183, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB49C_b0_b1_1C60BC_b702();
        break;
    case 0x180:
        func_801CB178_b0_b1_1C5F10_b702(arg1);
        break;
    case 0x181:
        func_801CB19C_b0_b1_1C5FB0_b702(arg1);
        break;
    case 0x182:
        func_801CB1C0_b0_b1_1C6010_b702(arg1);
        break;
    case 0x183:
        func_801CB1E0_b0_b1_1C6030_b702(arg1);
        break;
    case 1:
        func_801CB624_b0_b1_1C63C8_b702();
        break;
    case 2:
        func_801CB8A0_b0_b1_1C656C_b702();
        ret = func_8002CEB4_b0_b1_b702(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b1_b702(mode, arg1);
        break;
    }
    return ret;
}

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
