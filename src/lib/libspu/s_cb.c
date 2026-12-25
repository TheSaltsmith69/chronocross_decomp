#include "common.h"

/* What interrupt 9 (the SPU) calls. */
s32 InterruptCallback(s32, void *);
void _SpuCallback(void *f) {
    InterruptCallback(9, f);
}
