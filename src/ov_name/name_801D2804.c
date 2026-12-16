#include "common.h"

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D2804);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D2848);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D2900);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D2C74);

s32 VSync_b57(s32) asm("VSync");
extern s32 D_801D6210_b57 asm("D_801D6210");
extern s32 D_801D6214_b57 asm("D_801D6214");

void func_801D2D68(void) {
    D_801D6210_b57 = VSync_b57(1) - D_801D6214_b57;
}

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D2D98);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D3024);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D3134);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D3278);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D32BC);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D3378);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D349C);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D34D0);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D3C94);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D3DC8);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D3F40);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D4294);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D451C);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D4588);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D4784);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D495C);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D4B58);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D4CC4);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D4D6C);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D4EA8);

s32 func_801D6328_b0(s32, s32, s32, s32, s32) asm("func_801D6328");

void func_801D5010(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_801D6328_b0(arg0, arg1, arg2, 0x808080, arg3);
}

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D5038);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D5208);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D5250);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D5264);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D531C);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D5418);

s32 func_801D5B64_b1(s32, s32, s32, s16, s32, s32, s32, s32, s32) asm("func_801D5B64");
extern s32 D_801D6414_b1 asm("D_801D6414");

void func_801D55FC(s32 arg0, s32 arg1, s16 arg2, s32 arg3) {
    func_801D5B64_b1(arg0, arg1, 0x1000, arg2, 0, 0, D_801D6414_b1, arg3, 0x707070);
}

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D5648);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D57F8);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D597C);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D5B64);

INCLUDE_ASM("asm/ov_name/nonmatchings/name_801D2804", func_801D5D98);

s32 func_8004A18C_b7(s32, s32, s32, s32) asm("func_8004A18C");
void func_801D5E30(s32 arg0) {
    func_8004A18C_b7(arg0, 0x40, 0x80, 0x7F);
}

s32 func_8004A18C_b8(s32, s32, s32, s32) asm("func_8004A18C");
void func_801D5E58(s32 arg0, s32 arg1) {
    func_8004A18C_b8(arg0, arg1, 0x80, 0x7F);
}
