#include "spu.h"

s32 SpuSetIRQ(s32 on) {
    u32 i;

    if (on == 0 || on == 3) {
        _spu_RXX->control &= ~SPU_IRQ_ON;
        i = 0;
        while (_spu_RXX->control & SPU_IRQ_ON) {
            if (++i > SPU_TIMEOUT) {
                printfStub(gSpuIrqTimeoutFormat, gSpuWaitIrqOnText);
                return -1;
            }
        }
    }
    if (on == 1 || on == 3) {
        _spu_RXX->control |= SPU_IRQ_ON;
        i = 0;
        while (!(_spu_RXX->control & SPU_IRQ_ON)) {
            if (++i > SPU_TIMEOUT) {
                printfStub(gSpuIrqTimeoutFormat, gSpuWaitIrqOffText);
                return -1;
            }
        }
    }
    return on;
}
__asm__(".word 0");
