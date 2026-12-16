#include "common.h"

s32 func_8002CEB4_b0_b0(s32, s32) asm("func_8002CEB4");
void func_801CB108_b0_b0(void) asm("func_801CB108");
void func_801CAEC8_b0_b0(s32) asm("func_801CAEC8");
void func_801CB008_b0_b0(s32) asm("func_801CB008");
void func_801CB0C0_b0_b0(s32) asm("func_801CB0C0");
void func_801CB134_b0_b0(void) asm("func_801CB134");
void func_801CB4CC_b0_b0(void) asm("func_801CB4CC");

/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB108_b0_b0();
        break;
    case 0x180:
        func_801CAEC8_b0_b0(arg1);
        break;
    case 0x181:
        func_801CB008_b0_b0(arg1);
        break;
    case 0x182:
        func_801CB0C0_b0_b0(arg1);
        break;
    case 1:
        func_801CB134_b0_b0();
        break;
    case 2:
        func_801CB4CC_b0_b0();
        ret = func_8002CEB4_b0_b0(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b0(mode, arg1);
        break;
    }
    return ret;
}

/* near-twin of func_801C5EB4 (0 immediates changed) */
typedef struct { s32 w[8]; } Slot_g;
extern Slot_g D_801CB260_b1_1CB62C_b701[] asm("D_801CB62C");
/* Store a 32-byte record in slot N. */
void func_801C5EF8(s32 n, Slot_g *src) {
    D_801CB260_b1_1CB62C_b701[n] = *src;
}

extern s32 D_801CB66C_b7 asm("D_801CB66C");
void func_801C5F4C(s32 arg0, s32 arg1)
{
  *(arg0 + (&D_801CB66C_b7)) = arg1;
  arg0 = (arg0 * 2) * 2;
}

extern s32 D_801CB580_b185 asm("D_801CB580");

void func_801C5F64(s32 arg0) {
    D_801CB580_b185 = arg0;
}

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C5F70);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C60B4);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C6374);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C66BC);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C6B60);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C6F58);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C74F0);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C76F8);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C8084);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C8D2C);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C8FF4);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C933C);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C9734);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801C9E14);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801CA6FC);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801CA998);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801CAD5C);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801CAEC8);

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801CB008);

extern s32 D_801CB5FC_b28 asm("D_801CB5FC");
extern s32 D_801CB600_b28 asm("D_801CB600");
extern s32 D_801CB604_b28 asm("D_801CB604");
extern s32 D_801CB74C_b28 asm("D_801CB74C");
extern s32 D_801CB754_b28 asm("D_801CB754");
void func_801CB0C0(u8 *arg0)
{
  s32 temp_a1;
  temp_a1 = *((s16 *) (arg0 + 4));
  D_801CB5FC_b28 = 0x182;
  D_801CB600_b28 = 0;
  D_801CB74C_b28 = -0x5DC;
  D_801CB604_b28 = (s32) temp_a1;
  D_801CB754_b28 = 0x5DC / ((s32) (temp_a1 - 0xF));
}

s32 func_80029C68_b186(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b186() asm("func_8002E5B8");
extern s32 D_801CB598_b186 asm("D_801CB598");

void func_801CB108(void) {
    func_80029C68_b186(&D_801CB598_b186);
    func_8002E5B8_b186();
}

INCLUDE_ASM("asm/ov_eff_octdeth/nonmatchings/octdeth_801C5E04", func_801CB134);

s32 func_80029C94_b187(s32 *) asm("func_80029C94");
u8 **func_8003099C_b187(s32) asm("func_8003099C");
s32 func_8009635C_b187(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801CB598_b187 asm("D_801CB598");
extern u8 **D_801CB738_b187 asm("D_801CB738");

void func_801CB4CC(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b187(0);
    temp_s0 = *temp_v0;
    D_801CB738_b187 = temp_v0;
    func_8009635C_b187(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b187(&D_801CB598_b187);
}
