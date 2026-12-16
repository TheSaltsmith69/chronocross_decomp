#include "common.h"

INCLUDE_ASM("asm/ov_eff_lasdes3/nonmatchings/lasdes3_801C5E04", func_801C5E04);

u16 *func_8003C630_b10(s32, s32 *) asm("func_8003C630");
void func_801C60C0_b10() asm("func_801C60C0");
void func_801C6084(s32 arg0, u8 *arg1)
{
  *func_8003C630_b10(4, func_801C60C0_b10) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_lasdes3/nonmatchings/lasdes3_801C5E04", func_801C60C0);

INCLUDE_ASM("asm/ov_eff_lasdes3/nonmatchings/lasdes3_801C5E04", func_801C632C);

/* near-twin of func_801C6388 (0 immediates changed) */
typedef struct { s16 x, y, w, h; } Rect_e3;
extern u8 D_801C8C40_e3_1C8DFC_b709[] asm("D_801C8DFC");
extern s32 D_801C8C38_e3_1C8DF4_b709 asm("D_801C8DF4");
extern s32 D_801C8C3C_e3_1C8DF8_b709 asm("D_801C8DF8");
extern u16 D_801C8D38_e3_1C8F3C_b709[] asm("D_801C8F3C");
void func_80029C68_e3_b709(u8 *) asm("func_80029C68");
void func_8002E5B8_e3_b709(void) asm("func_8002E5B8");
s32 func_80041F0C_e3_b709(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_e3_b709(s32) asm("func_80041F6C");
u8 **func_800309D0_e3_b709(s32) asm("func_800309D0");
void StoreImage_e3_b709(Rect_e3 *, u16 *) asm("StoreImage");
/* Effect setup: loads the "kie0"/"kie1" resources and saves the palette row from VRAM. */
void func_801C6414(void) {
    Rect_e3 rect;
    s32 res;

    func_80029C68_e3_b709(D_801C8C40_e3_1C8DFC_b709);
    func_8002E5B8_e3_b709();
    res = func_80041F0C_e3_b709(10, 0x3065696B);
    if (res != 0) {
        D_801C8C38_e3_1C8DF4_b709 = func_80041F6C_e3_b709(res);
    }
    res = func_80041F0C_e3_b709(10, 0x3165696B);
    if (res != 0) {
        D_801C8C3C_e3_1C8DF8_b709 = func_80041F6C_e3_b709(res);
    }
    *(s16 *)(*func_800309D0_e3_b709(0) + 0x146) = 8;
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    StoreImage_e3_b709(&rect, D_801C8D38_e3_1C8F3C_b709);
}

void func_801C64D0(void) {
}

INCLUDE_ASM("asm/ov_eff_lasdes3/nonmatchings/lasdes3_801C5E04", func_801C64D8);

s32 func_80029C94_b166(s32 *) asm("func_80029C94");
extern s32 D_801C8DFC_b166 asm("D_801C8DFC");

void func_801C662C(void) {
    func_80029C94_b166(&D_801C8DFC_b166);
}

INCLUDE_ASM("asm/ov_eff_lasdes3/nonmatchings/lasdes3_801C5E04", func_801C6650);

INCLUDE_ASM("asm/ov_eff_lasdes3/nonmatchings/lasdes3_801C5E04", func_801C6BBC);
