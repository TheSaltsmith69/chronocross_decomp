#include "common.h"

extern void (*gDmaCallbacks[])();
extern volatile u32 *gDmaDicr;
extern volatile u32 *gDmaMadrs;
extern char gDmaBusErrorFormat[];
extern char gDmaMadrFormat[];
extern void printfStub(char *, ...);

void dmaMemClear(s32 *, s32);
void *InterruptCallback(s32, void *);
void trapIntrDMA(void);
void *setIntrDMA();

void *startIntrDMA(void) {
    dmaMemClear((s32 *)gDmaCallbacks, 8);
    *gDmaDicr = 0;
    InterruptCallback(3, trapIntrDMA);
    return setIntrDMA;
}

void trapIntrDMA(void) {
    s32 i;
    u32 m;

    while ((m = (*gDmaDicr >> 24) & 0x7F) != 0) {
        for (i = 0; m != 0 && i < 7; i++, m >>= 1) {
            if (m & 1) {
                *gDmaDicr &= (1 << (i + 24)) | 0xFFFFFF;
                if (gDmaCallbacks[i] != 0) {
                    gDmaCallbacks[i]();
                }
            }
        }
    }
    if ((*gDmaDicr & 0xFF000000) == 0x80000000 || (*gDmaDicr & 0x8000)) {
        printfStub(gDmaBusErrorFormat, *gDmaDicr);
        for (i = 0; i < 7; i++) {
            printfStub(gDmaMadrFormat, i, gDmaMadrs[i * 4]);
        }
    }
}

void *setIntrDMA(s32 i, void *f) {
    void *old = gDmaCallbacks[i];
    if (f != old) {
        if (f != 0) {
            gDmaCallbacks[i] = f;
            *gDmaDicr = (*gDmaDicr & 0xFFFFFF) | 0x800000 | (1 << (i + 16));
        } else {
            gDmaCallbacks[i] = 0;
            *gDmaDicr = ((*gDmaDicr & 0xFFFFFF) | 0x800000) & ~(1 << (i + 16));
        }
    }
    return old;
}

void dmaMemClear(s32 *p, s32 n) {
    while (--n != -1) {
        *p++ = 0;
    }
}
