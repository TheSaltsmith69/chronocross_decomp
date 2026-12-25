#include "spu.h"

s32 SpuSetIRQAddr(u32 addr) {
    if (addr > 0x7FFF8) {
        return 0;
    }
    return _spu_FsetRXXa(SPU_REG_IRQ_ADDR, addr);
}
