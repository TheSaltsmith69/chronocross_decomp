#include "common.h"

extern volatile u32 *gGpuDmaChcr1_hDraw asm("gGpuDmaChcr1");
extern volatile u32 *gGpuDmaMadr1_hDraw asm("gGpuDmaMadr1");
u32 BreakDraw(void) {
    volatile u32 t;

    if (*gGpuDmaChcr1_hDraw & 0x01000000) {
        if (((*gGpuDmaChcr1_hDraw & 0x700) >> 8) == 4) {
            *gGpuDmaChcr1_hDraw &= ~0x01000000;
            t = *gGpuDmaChcr1_hDraw;
            t = *gGpuDmaMadr1_hDraw;
            if ((t & 0xFFFFFF) != 0xFFFFFF) {
                return t;
            }
        } else {
            return -1;
        }
    }
    return 0;
}

extern volatile u32 *gGpuStatus1_g asm("gGpuStatus1");
s32 IsIdleGPU(s32 max) {
    s32 i = 0;
    while (!(*gGpuStatus1_g & 0x04000000)) {
        if (max < i++) {
            return -1;
        }
    }
    return 0;
}

#define NX_hDraw(p) (u32 *)((*(p) & 0xFFFFFF) | 0x80000000)
extern s32 _GPU_ResetCallback_hDraw() asm("_GPU_ResetCallback");
extern volatile u32 *gGpuStatus1_hDraw asm("gGpuStatus1");
extern volatile u32 *gGpuDmaMadr1_hDraw asm("gGpuDmaMadr1");
extern volatile u32 *gGpuDmaBcr1_hDraw asm("gGpuDmaBcr1");
extern volatile u32 *gGpuDmaChcr1_hDraw asm("gGpuDmaChcr1");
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
    *gGpuStatus1_hDraw = 0x04000002;
    *gGpuDmaMadr1_hDraw = (u32)a;
    *gGpuDmaBcr1_hDraw = 0;
    *gGpuDmaChcr1_hDraw = 0x01000401;
}
