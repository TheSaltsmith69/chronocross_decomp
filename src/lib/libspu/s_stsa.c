#include "common.h"

extern volatile u16 _spu_tsa_p asm("_spu_tsa");
extern s32 _spu_mem_mode_plus;
s32 _spu_FsetRXXa_p(s32, u32) asm("_spu_FsetRXXa");
u32 SpuSetTransferStartAddr(u32 addr) {
    if (addr - 0x1010 > 0x7EFE8) {
        return 0;
    }
    _spu_tsa_p = _spu_FsetRXXa_p(-1, addr);
    return _spu_tsa_p << _spu_mem_mode_plus;
}
