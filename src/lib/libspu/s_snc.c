#include "common.h"

extern u8 *_spu_RXX_hlock asm("_spu_RXX");
s32 SpuSetNoiseClock(s32 arg0) {
    s32 clock = 0;
    s32 n;
    if (arg0 >= 0) {
        clock = arg0;
        n = clock;
        if (n >= 0x40) {
            clock = 0x3F;
        }
    }
    n = clock;
    *(u16 *)(_spu_RXX_hlock + 0x1AA) = (*(u16 *)(_spu_RXX_hlock + 0x1AA) & 0xC0FF) | ((clock & 0x3F) << 8);
    return n;
}
