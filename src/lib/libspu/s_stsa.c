#include "spu.h"

extern volatile u16 _spu_tsaV asm("_spu_tsa");

u32 SpuSetTransferStartAddr(u32 addr) {
    if (addr - 0x1010 > 0x7EFE8) {
        return 0;
    }
    _spu_tsaV = _spu_FsetRXXa(-1, addr);
    return _spu_tsaV << _spu_mem_mode_plus;
}
