#include "spu.h"

/* What DMA channel 4 (the SPU) calls when it is ready. */
void _SpuDataCallback(void *f) {
    DMACallback(4, f);
}
