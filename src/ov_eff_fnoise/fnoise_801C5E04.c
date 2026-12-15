#include "common.h"

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C5E04);

s32 func_8003D504_b117(u8 *) asm("func_8003D504");

void func_801C5ECC(u8 *arg0) {
    func_8003D504_b117(*(u8 **)(arg0 + 4));
    func_8003D504_b117(arg0);
}

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C5F00);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C619C);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C6658);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C67A0);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C6914);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C6938);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C6A18);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C6CD0);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C7000);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C731C);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C7714);

extern s32 D_801C93E8_b118 asm("D_801C93E8");

void func_801C7A90(void) {
    D_801C93E8_b118 = 0x180;
}

s32 func_80096190_b119(s32, s32) asm("func_80096190");
s32 func_800961A4_b119(s32, s32) asm("func_800961A4");
s32 func_80096888_b119(s32, u8 *) asm("func_80096888");
u8 *func_801C6938_b119(s32, s32) asm("func_801C6938");
extern s32 D_801C93E8_b119 asm("D_801C93E8");
extern u8 *D_801C93EC_b119 asm("D_801C93EC");
extern s32 D_801C9414_b119 asm("D_801C9414");
extern u16 D_801C9438_b119 asm("D_801C9438");
extern u16 D_801C943A_b119 asm("D_801C943A");

void func_801C7AA0(u8 *arg0) {
    D_801C93E8_b119 = 0x181;
    D_801C9438_b119 = *(u16 *)(arg0 + 8);
    D_801C943A_b119 = *(u16 *)(arg0 + 0xA);
    func_80096888_b119(D_801C9414_b119, arg0);
    func_80096190_b119(D_801C9414_b119, 0x20);
    D_801C93EC_b119 = func_801C6938_b119(D_801C9414_b119, 1);
    func_800961A4_b119(D_801C9414_b119, 0x20);
    *(s32 *)(D_801C93EC_b119 + 8) = 0x646464;
}

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C7B2C);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C7BF0);

s32 func_80029C94_b120(s32 *) asm("func_80029C94");
s32 func_800961A4_b120(s32, s32) asm("func_800961A4");
s32 func_801C5ECC_b120(s32) asm("func_801C5ECC");
extern s32 D_801C9390_b120 asm("D_801C9390");
extern s32 D_801C93EC_b120 asm("D_801C93EC");
extern s32 D_801C9414_b120 asm("D_801C9414");

void func_801C7E50(void) {
    func_800961A4_b120(D_801C9414_b120, 1);
    if (D_801C93EC_b120 != 0) {
        func_801C5ECC_b120(D_801C93EC_b120);
    }
    func_80029C94_b120(&D_801C9390_b120);
}

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C7EA0);

s32 SetRotMatrix_b121(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b121(s32) asm("SetTransMatrix");
s32 func_80020E94_b121(s32, s32, s32) asm("func_80020E94");
s32 func_80094140_b121() asm("func_80094140");
s32 func_80094318_b121(s32) asm("func_80094318");
s32 func_80097918_b121(s32, s32, s32) asm("func_80097918");
s32 func_800AB82C_b121(s32, s32) asm("func_800AB82C");
s32 func_801C7FEC_b121(s32, s32) asm("func_801C7FEC");
extern s32 D_800A123C_b121 asm("D_800A123C");
extern s32 D_800A1240_b121 asm("D_800A1240");
extern s32 D_800A1274_b121 asm("D_800A1274");

void func_801C7F50(s32 arg0, s32 arg1) {
    func_80094140_b121();
    func_80094318_b121(arg0);
    func_80097918_b121(arg0, arg0 + 0x1E4, arg0 + 0x1EC);
    func_800AB82C_b121(arg0, arg1);
    func_80020E94_b121(arg0, D_800A123C_b121, D_800A1240_b121);
    SetRotMatrix_b121(D_800A1274_b121);
    SetTransMatrix_b121(D_800A1274_b121);
    func_801C7FEC_b121(arg0, arg1);
}

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C7FEC);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C82B0);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C85E0);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C8A24);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C8E1C);
