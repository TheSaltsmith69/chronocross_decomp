#include "common.h"

/* What DMA channel 4 (the SPU) calls when it is ready. */
s32 DMACallback(s32, void *);
void _SpuDataCallback(void *f) {
    DMACallback(4, f);
}
