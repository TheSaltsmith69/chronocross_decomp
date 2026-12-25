#include "common.h"

extern s32 _spu_mem_mode_plus;
extern u32 *_spu_memList_p asm("_spu_memList");
extern s32 _spu_AllocLastNum_p asm("_spu_AllocLastNum");
extern s32 _spu_AllocBlockNum_p asm("_spu_AllocBlockNum");
s32 SpuInitMalloc(s32 num, u32 *top) {
    if (num > 0) {
        s32 sh = _spu_mem_mode_plus;
        top[0] = 0x40001010;
        _spu_memList_p = top;
        _spu_AllocLastNum_p = 0;
        _spu_AllocBlockNum_p = num;
        top[1] = (0x10000 << sh) - 0x1010;
        return num;
    }
    return 0;
}
