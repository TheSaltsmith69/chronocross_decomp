#include "common.h"

extern u8 gDmaCallbacks[];
extern volatile u32 *gDmaDicr_r asm("gDmaDicr");
void dmaMemClear_r(void *, s32) asm("dmaMemClear");
void *InterruptCallback_r(s32, void *) asm("InterruptCallback");
void trapIntrDMA(void);
void *setIntrDMA();
void *startIntrDMA(void) {
    dmaMemClear_r(gDmaCallbacks, 8);
    *gDmaDicr_r = 0;
    InterruptCallback_r(3, trapIntrDMA);
    return setIntrDMA;
}

typedef void (*Fn_h8370)(void);
extern volatile u32 *gDmaDicr_h8370 asm("gDmaDicr");
extern Fn_h8370 gDmaCallbacks_h8370[] asm("gDmaCallbacks");
extern volatile u32 *gDmaMadrs_h8370 asm("gDmaMadrs");
extern char gDmaBusErrorFormat_h8370[] asm("gDmaBusErrorFormat");
extern char gDmaMadrFormat_h8370[] asm("gDmaMadrFormat");
extern void printfStub_h8370(char *, ...) asm("printfStub");
void trapIntrDMA(void) {
    s32 i;
    u32 m;

    while ((m = (*gDmaDicr_h8370 >> 24) & 0x7F) != 0) {
        for (i = 0; m != 0 && i < 7; i++, m >>= 1) {
            if (m & 1) {
                *gDmaDicr_h8370 &= (1 << (i + 24)) | 0xFFFFFF;
                if (gDmaCallbacks_h8370[i] != 0) {
                    gDmaCallbacks_h8370[i]();
                }
            }
        }
    }
    if ((*gDmaDicr_h8370 & 0xFF000000) == 0x80000000 || (*gDmaDicr_h8370 & 0x8000)) {
        printfStub_h8370(gDmaBusErrorFormat_h8370, *gDmaDicr_h8370);
        for (i = 0; i < 7; i++) {
            printfStub_h8370(gDmaMadrFormat_h8370, i, gDmaMadrs_h8370[i * 4]);
        }
    }
}

extern void *gDmaCallbacks_h84F0[] asm("gDmaCallbacks");
extern volatile u32 *gDmaDicr_h84F0 asm("gDmaDicr");
void *setIntrDMA(s32 i, void *f) {
    void *old = gDmaCallbacks_h84F0[i];
    if (f != old) {
        if (f != 0) {
            gDmaCallbacks_h84F0[i] = f;
            *gDmaDicr_h84F0 = (*gDmaDicr_h84F0 & 0xFFFFFF) | 0x800000 | (1 << (i + 16));
        } else {
            gDmaCallbacks_h84F0[i] = 0;
            *gDmaDicr_h84F0 = ((*gDmaDicr_h84F0 & 0xFFFFFF) | 0x800000) & ~(1 << (i + 16));
        }
    }
    return old;
}

void dmaMemClear(s32 *p, s32 n) {
    while (--n != -1) {
        *p++ = 0;
    }
}
