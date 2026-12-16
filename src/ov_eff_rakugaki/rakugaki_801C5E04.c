#include "common.h"

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C5ECC);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C5FB8);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C6058);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C6128);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C61B0);

s32 func_80029C94_b190(s32 *) asm("func_80029C94");
s32 func_800961A4_b190(s32, s32) asm("func_800961A4");
extern s32 D_801C7B8C_b190 asm("D_801C7B8C");
extern s32 D_801C7BF8_b190 asm("D_801C7BF8");

void func_801C63E4(void) {
    func_800961A4_b190(D_801C7BF8_b190, 1);
    func_80029C94_b190(&D_801C7B8C_b190);
}

extern s32 D_801C7BE4_b29 asm("D_801C7BE4");
extern s32 D_801C7C0C_b29 asm("D_801C7C0C");
void func_801C6418(u8 *arg0, u8 *arg1)
{
    u8 __repair_frame[8];
  u8 var_a2;
  var_a2 = 0;
  if (D_801C7BE4_b29 == 0x181)
  {
    if ((*((s16 *) (arg0 + 2))) < D_801C7C0C_b29)
    {
      var_a2 = 0xFF;
    }
  }
  else
  {
    var_a2 = 0x80;
  }
  *((s8 *) arg1) = var_a2;
  *((s8 *) (arg1 + 1)) = var_a2;
  *((s8 *) (arg1 + 2)) = var_a2;
}

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C646C);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C64F8);

s32 func_80094140_b1(s32) asm("func_80094140");
s32 func_80094318_b1(s32) asm("func_80094318");
s32 func_80097918_b1(s32, s32, s32) asm("func_80097918");
s32 func_801C64F8_b1(s32, s32, s32, s32) asm("func_801C64F8");
s32 SetRotMatrix_b1(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b1(s32) asm("SetTransMatrix");
s32 func_801C688C_b1(s32, s32) asm("func_801C688C");
s32 func_80020E94_b1(s32, s32, s32) asm("func_80020E94");
s32 func_800AB82C_b1(s32, s32) asm("func_800AB82C");
extern s32 D_800A123C_b1 asm("D_800A123C");
extern s32 D_800A1240_b1 asm("D_800A1240");
extern s32 D_800A1274_b1 asm("D_800A1274");
extern s32 D_801C7C18_b1 asm("D_801C7C18");
extern s32 D_801C7C20_b1 asm("D_801C7C20");
extern s32 D_801C7C28_b1 asm("D_801C7C28");

void func_801C6774(s32 arg0, s32 arg1) {
    s32 temp_s1;

    func_80094140_b1(arg0);
    func_80094318_b1(arg0);
    func_80097918_b1(arg0, arg0 + 0x1E4, arg0 + 0x1EC);
    func_800AB82C_b1(arg0, arg1);
    temp_s1 = D_800A123C_b1;
    func_80020E94_b1(arg0, temp_s1, D_800A1240_b1);
    func_801C64F8_b1(arg0, temp_s1, (s32) &D_801C7C18_b1, (s32) &D_801C7C20_b1);
    *(s16 *)(u8 *)(&D_801C7C28_b1) = (s16) (*(u16 *)(u8 *)(&D_801C7C20_b1) - *(u16 *)(u8 *)(&D_801C7C18_b1));
    *(s16 *)((u8 *)(&D_801C7C28_b1) + 2) = (s16) (*(u16 *)((u8 *)(&D_801C7C20_b1) + 2) - *(u16 *)((u8 *)(&D_801C7C18_b1) + 2));
    *(s16 *)((u8 *)(&D_801C7C28_b1) + 4) = (s16) (*(u16 *)((u8 *)(&D_801C7C20_b1) + 4) - *(u16 *)((u8 *)(&D_801C7C18_b1) + 4));
    SetRotMatrix_b1(D_800A1274_b1);
    SetTransMatrix_b1(D_800A1274_b1);
    func_801C688C_b1(arg0, arg1);
}

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C688C);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C6B50);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C6E80);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C7284);

INCLUDE_ASM("asm/ov_eff_rakugaki/nonmatchings/rakugaki_801C5E04", func_801C767C);
