#include "common.h"

INCLUDE_ASM("asm/ov_eff_objcrash/nonmatchings/objcrash_801C5E04", func_801C5E04);

u16 *func_8003C630_b7(s32, s32 *) asm("func_8003C630");
void func_801C5FC4_b7() asm("func_801C5FC4");
void func_801C5F88(s32 arg0, u8 *arg1)
{
  *func_8003C630_b7(4, func_801C5FC4_b7) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_objcrash/nonmatchings/objcrash_801C5E04", func_801C5FC4);

INCLUDE_ASM("asm/ov_eff_objcrash/nonmatchings/objcrash_801C5E04", func_801C6230);

s32 func_80029C68_b183(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b183() asm("func_8002E5B8");
u8 **func_800309D0_b183(s32) asm("func_800309D0");
s32 func_80041F0C_b183(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b183(s32) asm("func_80041F6C");
extern s32 D_801C8808_b183 asm("D_801C8808");
extern s32 D_801C880C_b183 asm("D_801C880C");

void func_801C62F8(void) {
    s32 temp_v0;

    func_80029C68_b183(&D_801C880C_b183);
    func_8002E5B8_b183();
    temp_v0 = func_80041F0C_b183(0xA, 0x3065696B);
    if (temp_v0 != 0) {
        D_801C8808_b183 = func_80041F6C_b183(temp_v0);
    }
    *(s16 *)((u8 *)(*func_800309D0_b183(0)) + 0x146) = 8;
}

void func_801C6360(void) {
}

s32 func_80029C94_b184(s32 *) asm("func_80029C94");
extern s32 D_801C880C_b184 asm("D_801C880C");

void func_801C6368(void) {
    func_80029C94_b184(&D_801C880C_b184);
}

INCLUDE_ASM("asm/ov_eff_objcrash/nonmatchings/objcrash_801C5E04", func_801C638C);

INCLUDE_ASM("asm/ov_eff_objcrash/nonmatchings/objcrash_801C5E04", func_801C68D8);
