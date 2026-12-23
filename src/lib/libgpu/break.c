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

#define NX_hDraw(p) (u32 *)((*(p) & 0xFFFFFF) | 0x80000000)
extern s32 _GPU_ResetCallback_hDraw() asm("_GPU_ResetCallback");
extern volatile u32 *D_80063D70_hDraw asm("D_80063D70");
extern volatile u32 *D_80063D60_hDraw asm("D_80063D60");
extern volatile u32 *D_80063D64_hDraw asm("D_80063D64");
extern volatile u32 *D_80063D68_hDraw asm("D_80063D68");
void ContinueDraw(u32 *a, u32 *b) {
    u32 *p, *q;
    _GPU_ResetCallback_hDraw();
    if (a) {
        if (b) {
            p = q = a;
            while ((*NX_hDraw(p) & 0xFFFFFF) != 0xFFFFFF) {
                q = p;
                p = NX_hDraw(p);
            }
            *q = (*q & 0xFF000000) | ((u32)b & 0xFFFFFF);
        }
    } else if (b) {
        a = b;
    } else {
        return;
    }
    *D_80063D70_hDraw = 0x04000002;
    *D_80063D60_hDraw = (u32)a;
    *D_80063D64_hDraw = 0;
    *D_80063D68_hDraw = 0x01000401;
}
