#include "spu.h"

s32 SpuInitMalloc(s32 num, SpuMemBlock *top) {
    if (num > 0) {
        s32 sh = _spu_mem_mode_plus;
        top[0].addr = SPU_MEM_LAST | 0x1010;
        _spu_memList = top;
        _spu_AllocLastNum = 0;
        _spu_AllocBlockNum = num;
        top[0].size = (0x10000 << sh) - 0x1010;
        return num;
    }
    return 0;
}
