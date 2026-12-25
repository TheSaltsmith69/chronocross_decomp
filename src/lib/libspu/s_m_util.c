#include "spu.h"

s32 _SpuIsInAllocateArea(u32 a) {
    s32 i;
    if (_spu_memList == 0) {
        return 0;
    }
    i = 0;
    while (1) {
        if (!(_spu_memList[i].addr & SPU_MEM_FREE)) {
            u32 v;
            if (_spu_memList[i].addr & SPU_MEM_LAST) {
                break;
            }
            v = _spu_memList[i].addr & SPU_MEM_ADDR;
            if (v >= a) {
                return 1;
            }
            if (a < v + _spu_memList[i].size) {
                return 1;
            }
        }
        i++;
    }
    return 0;
}

s32 _SpuIsInAllocateArea_(u32 a) {
    s32 i;
    a <<= _spu_mem_mode_plus;
    if (_spu_memList == 0) {
        return 0;
    }
    i = 0;
    while (1) {
        if (!(_spu_memList[i].addr & SPU_MEM_FREE)) {
            u32 v;
            if (_spu_memList[i].addr & SPU_MEM_LAST) {
                break;
            }
            v = _spu_memList[i].addr & SPU_MEM_ADDR;
            if (v >= a) {
                return 1;
            }
            if (a < v + _spu_memList[i].size) {
                return 1;
            }
        }
        i++;
    }
    return 0;
}

/* one word of padding follows */
__asm__(".word 0");
