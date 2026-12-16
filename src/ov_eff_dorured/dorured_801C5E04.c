#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
void func_801C5F94_r3_b700(s32, u8 *) asm("func_801C5F94");
u8 **func_800309D0_r3_b700(s32) asm("func_800309D0");
s16 *func_8003C630_r3_b700(s32, void *) asm("func_8003C630");
void func_801C623C_r3_b700(void) asm("func_801C623C");
void func_8009635C_r3_b700(u8 *, s32, s32) asm("func_8009635C");
void func_801C6360_r3_1C635C_b700(void) asm("func_801C635C");
void func_801C63F0_r3_1C63EC_b700(void) asm("func_801C63EC");
void func_801C63F8_r3_1C63F4_b700(void) asm("func_801C63F4");
s32 func_8002CEB4_r3_b700(s32, u8 *) asm("func_8002CEB4");
/* Effect entry point: dispatches setup/update/teardown and script commands. */
s32 func_801C5E04(s32 mode, u8 *arg1) {
    s32 ret;
    u8 **h;
    u8 **h2;
    s16 *t;
    u8 *o;

    switch (mode) {
    case 0x101:
        func_801C5F94_r3_b700(mode, arg1);
        break;
    case 0x100:
        h = func_800309D0_r3_b700(0);
        t = func_8003C630_r3_b700(0x14, func_801C623C_r3_b700);
        t[0] = 0;
        t[1] = *(u16 *)(arg1 + 4);
        *(u8 ***)(t + 6) = h;
        t[2] = *(u16 *)(arg1 + 8);
        t[3] = *(u16 *)(arg1 + 0xA);
        t[4] = *(u16 *)(arg1 + 0xC);
        t[5] = arg1[0xE];
        t[8] = arg1[0xF];
        break;
    case 0x59:
        h2 = func_800309D0_r3_b700(*(s16 *)(arg1 + 0xA));
        if (h2 != NULL) {
            o = *h2;
            *(u16 *)(o + 0x22) = *(u16 *)(arg1 + 0xC);
            *(u16 *)(o + 0x2A) = *(u16 *)(arg1 + 0xE) + 0x40;
            func_8009635C_r3_b700(*h2, *(s16 *)(arg1 + 8), 0x20);
        }
        break;
    case 0:
        func_801C6360_r3_1C635C_b700();
        break;
    case 1:
        func_801C63F0_r3_1C63EC_b700();
        break;
    case 2:
        func_801C63F8_r3_1C63F4_b700();
        ret = func_8002CEB4_r3_b700(2, arg1);
        break;
    default:
        ret = func_8002CEB4_r3_b700(mode, arg1);
        break;
    }
    return ret;
}

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b10(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_1C5FD0_b10() asm("func_801C5FD0");
void func_801C5F94(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b10(4, func_801C6610_b13_1C5FD0_b10) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_dorured/nonmatchings/dorured_801C5E04", func_801C5FD0);

INCLUDE_ASM("asm/ov_eff_dorured/nonmatchings/dorured_801C5E04", func_801C623C);

s32 func_80029C68_b111(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b111() asm("func_8002E5B8");
u8 **func_800309D0_b111(s32) asm("func_800309D0");
s32 func_80041F0C_b111(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b111(s32) asm("func_80041F6C");
extern s32 D_801C892C_b111 asm("D_801C892C");
extern s32 D_801C8930_b111 asm("D_801C8930");
extern s32 D_801C8934_b111 asm("D_801C8934");

void func_801C635C(void) {
    s32 temp_v0;
    s32 temp_v0_2;

    func_80029C68_b111(&D_801C8934_b111);
    func_8002E5B8_b111();
    temp_v0 = func_80041F0C_b111(0xA, 0x3065696B);
    if (temp_v0 != 0) {
        D_801C892C_b111 = func_80041F6C_b111(temp_v0);
    }
    temp_v0_2 = func_80041F0C_b111(0xA, 0x3165696B);
    if (temp_v0_2 != 0) {
        D_801C8930_b111 = func_80041F6C_b111(temp_v0_2);
    }
    *(s16 *)((u8 *)(*func_800309D0_b111(0)) + 0x146) = 8;
}

void func_801C63EC(void) {
}

s32 func_80029C94_b112(s32 *) asm("func_80029C94");
extern s32 D_801C8934_b112 asm("D_801C8934");

void func_801C63F4(void) {
    func_80029C94_b112(&D_801C8934_b112);
}

INCLUDE_ASM("asm/ov_eff_dorured/nonmatchings/dorured_801C5E04", func_801C6418);

INCLUDE_ASM("asm/ov_eff_dorured/nonmatchings/dorured_801C5E04", func_801C6964);
