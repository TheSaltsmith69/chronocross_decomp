#include "common.h"

void func_801C5F94_r3(s32, u8 *) asm("func_801C5F94");
u8 **func_800309D0_r3(s32) asm("func_800309D0");
s16 *func_8003C630_r3(s32, void *) asm("func_8003C630");
void func_801C623C_r3(void) asm("func_801C623C");
void func_8009635C_r3(u8 *, s32, s32) asm("func_8009635C");
void func_801C6360_r3(void) asm("func_801C6360");
void func_801C63F0_r3(void) asm("func_801C63F0");
void func_801C63F8_r3(void) asm("func_801C63F8");
s32 func_8002CEB4_r3(s32, u8 *) asm("func_8002CEB4");

/* Effect entry point: dispatches setup/update/teardown and script commands. */
s32 func_801C5E04(s32 mode, u8 *arg1) {
    s32 ret;
    u8 **h;
    u8 **h2;
    s16 *t;
    u8 *o;

    switch (mode) {
    case 0x101:
        func_801C5F94_r3(mode, arg1);
        break;
    case 0x100:
        h = func_800309D0_r3(0);
        t = func_8003C630_r3(0x14, func_801C623C_r3);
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
        h2 = func_800309D0_r3(*(s16 *)(arg1 + 0xA));
        if (h2 != NULL) {
            o = *h2;
            *(u16 *)(o + 0x22) = *(u16 *)(arg1 + 0xC);
            *(u16 *)(o + 0x2A) = *(u16 *)(arg1 + 0xE) + 0x40;
            func_8009635C_r3(*h2, *(s16 *)(arg1 + 8), 0x20);
        }
        break;
    case 0:
        func_801C6360_r3();
        break;
    case 1:
        func_801C63F0_r3();
        break;
    case 2:
        func_801C63F8_r3();
        ret = func_8002CEB4_r3(2, arg1);
        break;
    default:
        ret = func_8002CEB4_r3(mode, arg1);
        break;
    }
    return ret;
}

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
