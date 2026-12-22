#include "common.h"

INCLUDE_ASM("asm/ov_eff_k_monk/nonmatchings/k_monk_801C5E04", func_801C5E04);

typedef struct { s32 x0; u8 pad[8]; s16 xC; u8 pad2[0xC]; u8 x1A; } S602C_h602C;
extern S602C_h602C *D_801C6178_h602C asm("D_801C6178");
extern u8 D_801C6104_h602C[] asm("D_801C6104");
extern S602C_h602C *func_8003099C_h602C() asm("func_8003099C");
extern void func_80029C68_h602C() asm("func_80029C68");
extern void func_8002E5B8_h602C() asm("func_8002E5B8");
extern void func_8009B0D8_h602C() asm("func_8009B0D8");
void func_801C602C(void) {
    s32 i;
    func_80029C68_h602C(D_801C6104_h602C);
    func_8002E5B8_h602C();
    i = 0;
    while ((D_801C6178_h602C = func_8003099C_h602C(i)) != 0) {
        i++;
        D_801C6178_h602C->xC = 0x80;
        func_8009B0D8_h602C(D_801C6178_h602C->x0, 0x80, D_801C6178_h602C->x1A);
    }
}

void func_801C60A4(void) {
}

s32 func_80029C94_b147(s32 *) asm("func_80029C94");
extern s32 D_801C6104_b147 asm("D_801C6104");

void func_801C60AC(void) {
    func_80029C94_b147(&D_801C6104_b147);
}
