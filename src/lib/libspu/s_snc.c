#include "common.h"

extern u8 *D_8006AE10_hlock asm("D_8006AE10");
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
    *(u16 *)(D_8006AE10_hlock + 0x1AA) = (*(u16 *)(D_8006AE10_hlock + 0x1AA) & 0xC0FF) | ((clock & 0x3F) << 8);
    return n;
}
