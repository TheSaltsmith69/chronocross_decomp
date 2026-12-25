#include "spu.h"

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
    ((SpuRegs *)_spu_RXX)->control = (((SpuRegs *)_spu_RXX)->control & 0xC0FF) | ((clock & 0x3F) << 8);
    return n;
}
