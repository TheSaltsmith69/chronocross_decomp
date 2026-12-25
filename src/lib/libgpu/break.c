#include "gpu.h"

u32 BreakDraw(void) {
    volatile u32 t;

    if (*gGpuDmaChcr1 & GPU_DMA_BUSY) {
        if (((*gGpuDmaChcr1 & 0x700) >> 8) == 4) {
            *gGpuDmaChcr1 &= ~0x01000000;
            t = *gGpuDmaChcr1;
            t = *gGpuDmaMadr1;
            if ((t & 0xFFFFFF) != 0xFFFFFF) {
                return t;
            }
        } else {
            return -1;
        }
    }
    return 0;
}

s32 IsIdleGPU(s32 max) {
    s32 i = 0;
    while (!(*gGpuStatus1 & GPU_READY)) {
        if (max < i++) {
            return -1;
        }
    }
    return 0;
}

#define NX(p) (u32 *)((*(p) & 0xFFFFFF) | 0x80000000)
void ContinueDraw(u32 *a, u32 *b) {
    u32 *p, *q;
    _GPU_ResetCallback();
    if (a) {
        if (b) {
            p = q = a;
            while ((*NX(p) & 0xFFFFFF) != 0xFFFFFF) {
                q = p;
                p = NX(p);
            }
            *q = (*q & 0xFF000000) | ((u32)b & 0xFFFFFF);
        }
    } else if (b) {
        a = b;
    } else {
        return;
    }
    *gGpuStatus1 = 0x04000002;
    *gGpuDmaMadr1 = (u32)a;
    *gGpuDmaBcr1 = 0;
    *gGpuDmaChcr1 = 0x01000401;
}
