#include "common.h"

INCLUDE_RODATA("asm/nonmatchings/lib/libcd/bios", D_80062668);

INCLUDE_RODATA("asm/nonmatchings/lib/libcd/bios", D_80062678);

INCLUDE_ASM("asm/nonmatchings/lib/libcd/bios", func_80023744);

INCLUDE_ASM("asm/nonmatchings/lib/libcd/bios", CD_sync);

INCLUDE_ASM("asm/nonmatchings/lib/libcd/bios", CD_ready);

INCLUDE_ASM("asm/nonmatchings/lib/libcd/bios", CD_cw);

extern s8 *D_80064544_b7 asm("D_80064544");
extern u8 *D_80064548_b7 asm("D_80064548");
extern u8 *D_8006454C_b7 asm("D_8006454C");
extern u8 *D_80064550_b7 asm("D_80064550");

s32 CD_vol(u8 *arg0) {
    *D_80064544_b7 = 2;
    *D_8006454C_b7 = *(u8 *)arg0;
    *D_80064550_b7 = *(u8 *)(arg0 + 1);
    *D_80064544_b7 = 3;
    *D_80064548_b7 = *(u8 *)(arg0 + 2);
    *D_8006454C_b7 = *(u8 *)(arg0 + 3);
    *D_80064550_b7 = 0x20;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/lib/libcd/bios", CD_flush);

INCLUDE_ASM("asm/nonmatchings/lib/libcd/bios", CD_initvol);

s32 InterruptCallback_b8(s32, s32 *) asm("InterruptCallback");
s32 ResetCallback_b8() asm("ResetCallback");
extern s32 D_80064280_b8 asm("D_80064280");
extern s32 D_80064284_b8 asm("D_80064284");
extern s32 D_8006428C_b8 asm("D_8006428C");
extern s32 D_80064290_b8 asm("D_80064290");
void func_80024DD4_b8() asm("func_80024DD4");

void CD_initintr(void) {
    D_80064284_b8 = 0;
    D_80064280_b8 = 0;
    D_80064290_b8 = 0;
    D_8006428C_b8 = 0;
    ResetCallback_b8();
    InterruptCallback_b8(2, func_80024DD4_b8);
}

INCLUDE_ASM("asm/nonmatchings/lib/libcd/bios", CD_init);

INCLUDE_ASM("asm/nonmatchings/lib/libcd/bios", CD_datasync);

INCLUDE_ASM("asm/nonmatchings/lib/libcd/bios", CD_getsector);

INCLUDE_ASM("asm/nonmatchings/lib/libcd/bios", CD_getsector2);

extern s32 D_80064528_b9 asm("D_80064528");

void CD_set_test_parmnum(s32 arg0) {
    D_80064528_b9 = arg0;
}

INCLUDE_ASM("asm/nonmatchings/lib/libcd/bios", func_80024DD4);
