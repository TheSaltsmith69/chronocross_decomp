#include "common.h"

INCLUDE_ASM("asm/ov_eff_jakotu/nonmatchings/jakotu_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_jakotu/nonmatchings/jakotu_801C5E04", func_801C5E9C);

INCLUDE_ASM("asm/ov_eff_jakotu/nonmatchings/jakotu_801C5E04", func_801C5F4C);

s32 func_800961A4_b143(s32, s32) asm("func_800961A4");
extern s32 D_801C772C_b143 asm("D_801C772C");

void func_801C61E0(void) {
    func_800961A4_b143(D_801C772C_b143, 1);
}

INCLUDE_ASM("asm/ov_eff_jakotu/nonmatchings/jakotu_801C5E04", func_801C6208);

s32 SetRotMatrix_b144(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b144(s32) asm("SetTransMatrix");
s32 func_80020E94_b144(s32, s32, s32) asm("func_80020E94");
s32 func_80094140_b144() asm("func_80094140");
s32 func_80094318_b144(s32) asm("func_80094318");
s32 func_80097918_b144(s32, s32, s32) asm("func_80097918");
s32 func_800AB82C_b144(s32, s32) asm("func_800AB82C");
s32 func_801C63C0_b144(s32, s32) asm("func_801C63C0");
extern s32 D_800A123C_b144 asm("D_800A123C");
extern s32 D_800A1240_b144 asm("D_800A1240");
extern s32 D_800A1274_b144 asm("D_800A1274");

void func_801C6324(s32 arg0, s32 arg1) {
    func_80094140_b144();
    func_80094318_b144(arg0);
    func_80097918_b144(arg0, arg0 + 0x1E4, arg0 + 0x1EC);
    func_800AB82C_b144(arg0, arg1);
    func_80020E94_b144(arg0, D_800A123C_b144, D_800A1240_b144);
    SetRotMatrix_b144(D_800A1274_b144);
    SetTransMatrix_b144(D_800A1274_b144);
    func_801C63C0_b144(arg0, arg1);
}

INCLUDE_ASM("asm/ov_eff_jakotu/nonmatchings/jakotu_801C5E04", func_801C63C0);

INCLUDE_ASM("asm/ov_eff_jakotu/nonmatchings/jakotu_801C5E04", func_801C6660);

INCLUDE_ASM("asm/ov_eff_jakotu/nonmatchings/jakotu_801C5E04", func_801C6990);

INCLUDE_ASM("asm/ov_eff_jakotu/nonmatchings/jakotu_801C5E04", func_801C6DD4);

INCLUDE_ASM("asm/ov_eff_jakotu/nonmatchings/jakotu_801C5E04", func_801C71CC);
