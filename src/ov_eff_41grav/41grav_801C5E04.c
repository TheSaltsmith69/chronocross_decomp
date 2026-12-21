#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b1_b701(s32, s32) asm("func_8002CEB4");
void func_801CB49C_b0_b1_1C6150_b701(void) asm("func_801C6150");
void func_801CB178_b0_b1_1C5F10_b701(s32) asm("func_801C5F10");
void func_801CB19C_b0_b1_1C5FF4_b701(s32) asm("func_801C5FF4");
void func_801CB1C0_b0_b1_1C6064_b701(s32) asm("func_801C6064");
void func_801CB1E0_b0_b1_1C60A8_b701(s32) asm("func_801C60A8");
void func_801CB624_b0_b1_1C61EC_b701(void) asm("func_801C61EC");
void func_801CB8A0_b0_b1_1C6638_b701(void) asm("func_801C6638");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182/0x183 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 0x183, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB49C_b0_b1_1C6150_b701();
        break;
    case 0x180:
        func_801CB178_b0_b1_1C5F10_b701(arg1);
        break;
    case 0x181:
        func_801CB19C_b0_b1_1C5FF4_b701(arg1);
        break;
    case 0x182:
        func_801CB1C0_b0_b1_1C6064_b701(arg1);
        break;
    case 0x183:
        func_801CB1E0_b0_b1_1C60A8_b701(arg1);
        break;
    case 1:
        func_801CB624_b0_b1_1C61EC_b701();
        break;
    case 2:
        func_801CB8A0_b0_b1_1C6638_b701();
        ret = func_8002CEB4_b0_b1_b701(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b1_b701(mode, arg1);
        break;
    }
    return ret;
}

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

typedef struct { s32 a, b, c, d; } V16_g;
typedef struct { s16 x, y, z, w; } SV_g;
extern void *D_801C67A0_g asm("D_801C67A0");
extern V16_g D_801C67CC_g asm("D_801C67CC");
extern SV_g D_801C67DC_g asm("D_801C67DC");
extern u8 D_801C6718_g asm("D_801C6718");
u8 **func_800309D0_g(s32) asm("func_800309D0");
void func_800961A4_g(u8 *, s32) asm("func_800961A4");
void func_80029C94_g(void *) asm("func_80029C94");
void func_801C6638(void) { u8 **o = func_800309D0_g(0); u8 *p = *o; D_801C67A0_g = o; *(V16_g *)(p + 0x84) = D_801C67CC_g; *(SV_g *)(p + 0xA4) = D_801C67DC_g; func_800961A4_g(p, 1); func_80029C94_g(&D_801C6718_g); }

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C6794);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67A0);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67AC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67BC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67CC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67DC);
