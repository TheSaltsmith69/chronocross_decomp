#include "common.h"

INCLUDE_ASM("asm/nonmatchings/lib/libapi/counter", SetRCnt);

INCLUDE_ASM("asm/nonmatchings/lib/libapi/counter", GetRCnt);

extern u8 *D_8006C14C_c asm("D_8006C14C"); extern s32 D_8006C154_c[] asm("D_8006C154");
s32 func_8004B9B8(s32 arg0) { s32 i = arg0 & 0xFFFF; *(s32 *)(D_8006C14C_c + 4) |= D_8006C154_c[i]; return i < 3; }

extern u8 *D_8006C14C_c asm("D_8006C14C"); extern s32 D_8006C154_c[] asm("D_8006C154");
s32 func_8004B9E8(s32 arg0) { *(s32 *)(D_8006C14C_c + 4) &= ~D_8006C154_c[arg0 & 0xFFFF]; return 1; }

INCLUDE_ASM("asm/nonmatchings/lib/libapi/counter", ResetRCnt);
