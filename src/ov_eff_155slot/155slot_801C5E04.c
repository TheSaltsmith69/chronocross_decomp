#include "common.h"

s32 func_8002CEB4_e_b0(s32, s32) asm("func_8002CEB4");
void func_801C62A0_e_b0(void) asm("func_801C62A0");
void func_801C6368_e_b0(void) asm("func_801C6368");
void func_801C6448_e_b0(void) asm("func_801C6448");
void func_8003B660_e_b0(s32) asm("func_8003B660");
void func_8003AFE4_e_b0(s32) asm("func_8003AFE4");
extern u8 D_801C64E8_b0 asm("D_801C64E8");

/* Effect entry: mode 0/1/2 run hooks, 0x100 sets the flag, 0x101 releases the "dr@0".."dr@2" and
 * "dra0".."dra2" resources; anything else goes to the default handler. */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0x101:
        func_8003B660_e_b0(0x30407264);
        func_8003B660_e_b0(0x31407264);
        func_8003B660_e_b0(0x32407264);
        func_8003AFE4_e_b0(0x30617264);
        func_8003AFE4_e_b0(0x31617264);
        func_8003AFE4_e_b0(0x32617264);
        break;
    case 0x100:
        D_801C64E8_b0 = 1;
        break;
    case 0:
        func_801C62A0_e_b0();
        break;
    case 1:
        func_801C6368_e_b0();
        break;
    case 2:
        func_801C6448_e_b0();
        ret = func_8002CEB4_e_b0(2, arg1);
        break;
    default:
        ret = func_8002CEB4_e_b0(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_155slot/nonmatchings/155slot_801C5E04", func_801C5F04);

INCLUDE_ASM("asm/ov_eff_155slot/nonmatchings/155slot_801C5E04", func_801C60E8);

INCLUDE_ASM("asm/ov_eff_155slot/nonmatchings/155slot_801C5E04", func_801C6178);

INCLUDE_ASM("asm/ov_eff_155slot/nonmatchings/155slot_801C5E04", func_801C62A0);

INCLUDE_ASM("asm/ov_eff_155slot/nonmatchings/155slot_801C5E04", func_801C6368);

s32 func_80029C94_b75(s32 *) asm("func_80029C94");
s32 func_8002C9C0_b75(s32 *) asm("func_8002C9C0");
u8 *func_8003099C_b75(s32, s32 *) asm("func_8003099C");
extern s32 D_801C6578_b75 asm("D_801C6578");
extern s32 D_801C65C0_b75 asm("D_801C65C0");
void func_801C60E8_b75() asm("func_801C60E8");
void func_801C6178_b75() asm("func_801C6178");

void func_801C6448(void) {
    s16 temp_s0;

    func_80029C94_b75(&D_801C6578_b75);
    func_8002C9C0_b75(func_801C60E8_b75);
    func_8002C9C0_b75(func_801C6178_b75);
    temp_s0 = *(u8 *)(u8 *)(&D_801C65C0_b75) | (*(u8 *)((u8 *)(&D_801C65C0_b75) + 1) * 8) | (*(u8 *)((u8 *)(&D_801C65C0_b75) + 2) << 6);
    *(s16 *)((u8 *)(func_8003099C_b75(0, &D_801C65C0_b75)) + 0x2A) = temp_s0;
}
