#include "common.h"

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C5EAC);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C5FEC);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C62A4);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C6558);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C6894);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C6B50);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C6E98);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C6FA4);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C7188);

s32 func_80029C68_b127(s32 *) asm("func_80029C68");
s32 func_8002B41C_b127() asm("func_8002B41C");
s32 func_8002E5B8_b127() asm("func_8002E5B8");
u8 *func_8003099C_b127(s32) asm("func_8003099C");
s32 func_8009B0D8_b127(s32, s32, u8) asm("func_8009B0D8");
extern s32 D_801C7A2C_b127 asm("D_801C7A2C");
extern s32 D_801C7A5C_b127 asm("D_801C7A5C");
extern s32 D_801C7A68_b127 asm("D_801C7A68");
extern u8 *D_801C7ABC_b127 asm("D_801C7ABC");

void func_801C71D0(void) {
    u8 *temp_v0;

    D_801C7A5C_b127 = 0;
    func_80029C68_b127(&D_801C7A2C_b127);
    func_8002E5B8_b127();
    D_801C7A68_b127 = 0;
    temp_v0 = func_8003099C_b127(0);
    D_801C7ABC_b127 = temp_v0;
    *(s16 *)(temp_v0 + 0xC) = 0x80;
    func_8009B0D8_b127(*(s32 *)temp_v0, 0x80, *(u8 *)(temp_v0 + 0x1A));
    func_8002B41C_b127();
}

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C723C);

s32 func_80029C94_b128(s32 *) asm("func_80029C94");
extern s32 D_801C7A2C_b128 asm("D_801C7A2C");

void func_801C7344(void) {
    func_80029C94_b128(&D_801C7A2C_b128);
}

s32 func_80025044_b129(s32) asm("func_80025044");
s32 func_80025114_b129(s32) asm("func_80025114");
extern s32 D_801C7A6C_b129 asm("D_801C7A6C");
extern s32 D_801C7A74_b129 asm("D_801C7A74");
extern s32 D_801C7A7C_b129 asm("D_801C7A7C");

void func_801C7368(u8 *arg0, u8 *arg1) {
    s32 temp_s3;
    s32 temp_s4;

    *(u16 *)arg1 = (u16) *(u16 *)arg0;
    temp_s4 = D_801C7A7C_b129;
    temp_s3 = D_801C7A6C_b129;
    *(s16 *)(arg1 + 2) = (s16) ((u16) *(s16 *)(arg0 + 2) + ((s32) (func_80025044_b129(temp_s3 + (*(s16 *)(arg0 + 2) << temp_s4)) * D_801C7A74_b129) >> 0xC));
    *(s16 *)(arg1 + 4) = (s16) (*(u16 *)(arg0 + 4) + ((s32) (func_80025114_b129(temp_s3 + (*(s16 *)(arg0 + 2) << temp_s4)) * D_801C7A74_b129) >> 0xC));
}

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C742C);

s32 func_80094140_b6(s32) asm("func_80094140");
s32 SetRotMatrix_b6(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b6(s32) asm("SetTransMatrix");
s32 func_80094318_b6(s32) asm("func_80094318");
s32 func_8009CDDC_b6(s32, s32) asm("func_8009CDDC");
s32 func_801C742C_b6(s32, s32, s32) asm("func_801C742C");
extern s32 D_800A123C_b6 asm("D_800A123C");
extern s32 D_800A1240_b6 asm("D_800A1240");
extern s32 D_800A1274_b6 asm("D_800A1274");

void func_801C7940(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s2;

    temp_s0 = D_800A123C_b6;
    temp_s2 = D_800A1240_b6;
    func_80094140_b6(arg0);
    func_80094318_b6(arg0);
    func_801C742C_b6(arg0, temp_s0, temp_s2);
    SetRotMatrix_b6(D_800A1274_b6);
    SetTransMatrix_b6(D_800A1274_b6);
    func_8009CDDC_b6(arg0, arg1);
}
