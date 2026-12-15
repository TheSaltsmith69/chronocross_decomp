#include "common.h"

s32 _SpuInit_b11(s32) asm("_SpuInit");

void SsUtReverbOff(void) {
    _SpuInit_b11(0);
}
