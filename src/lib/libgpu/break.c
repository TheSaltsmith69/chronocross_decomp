#include "common.h"

extern volatile u32 *D_80063D68_hDraw asm("D_80063D68");
extern volatile u32 *D_80063D60_hDraw asm("D_80063D60");
u32 BreakDraw(void) {
    volatile u32 t;

    if (*D_80063D68_hDraw & 0x01000000) {
        if (((*D_80063D68_hDraw & 0x700) >> 8) == 4) {
            *D_80063D68_hDraw &= ~0x01000000;
            t = *D_80063D68_hDraw;
            t = *D_80063D60_hDraw;
            if ((t & 0xFFFFFF) != 0xFFFFFF) {
                return t;
            }
        } else {
            return -1;
        }
    }
    return 0;
}

extern volatile u32 *D_80063D70_g asm("D_80063D70");
s32 IsIdleGPU(s32 max) {
    s32 i = 0;
    while (!(*D_80063D70_g & 0x04000000)) {
        if (max < i++) {
            return -1;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/lib/libgpu/break", ContinueDraw);
