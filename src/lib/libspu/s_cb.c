#include "spu.h"

/* What interrupt 9 (the SPU) calls. */
void _SpuCallback(void *f) {
    InterruptCallback(9, f);
}
