#include "common.h"

typedef struct { u32 a, n; } Mm_hArea;
extern Mm_hArea *_spu_memList_hArea asm("_spu_memList");
s32 _SpuIsInAllocateArea(u32 a) {
    s32 i;
    if (_spu_memList_hArea == 0) {
        return 0;
    }
    i = 0;
    while (1) {
        if (!(_spu_memList_hArea[i].a & 0x80000000)) {
            u32 v;
            if (_spu_memList_hArea[i].a & 0x40000000) {
                break;
            }
            v = _spu_memList_hArea[i].a & 0xFFFFFFF;
            if (v >= a) {
                return 1;
            }
            if (a < v + _spu_memList_hArea[i].n) {
                return 1;
            }
        }
        i++;
    }
    return 0;
}

typedef struct { u32 a, n; } Mm_b;
extern Mm_b *_spu_memList_b asm("_spu_memList");
extern u32 _spu_mem_mode_plus_b asm("_spu_mem_mode_plus");
s32 _SpuIsInAllocateArea_(u32 a) {
    s32 i;
    a <<= _spu_mem_mode_plus_b;
    if (_spu_memList_b == 0) {
        return 0;
    }
    i = 0;
    while (1) {
        if (!(_spu_memList_b[i].a & 0x80000000)) {
            u32 v;
            if (_spu_memList_b[i].a & 0x40000000) {
                break;
            }
            v = _spu_memList_b[i].a & 0xFFFFFFF;
            if (v >= a) {
                return 1;
            }
            if (a < v + _spu_memList_b[i].n) {
                return 1;
            }
        }
        i++;
    }
    return 0;
}

/* one word of padding follows */
__asm__(".word 0");
