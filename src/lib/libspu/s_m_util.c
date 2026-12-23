#include "common.h"

typedef struct { u32 a, n; } Mm_hArea;
extern Mm_hArea *D_8006AE78_hArea asm("D_8006AE78");
s32 _SpuIsInAllocateArea(u32 a) {
    s32 i;
    if (D_8006AE78_hArea == 0) {
        return 0;
    }
    i = 0;
    while (1) {
        if (!(D_8006AE78_hArea[i].a & 0x80000000)) {
            u32 v;
            if (D_8006AE78_hArea[i].a & 0x40000000) {
                break;
            }
            v = D_8006AE78_hArea[i].a & 0xFFFFFFF;
            if (v >= a) {
                return 1;
            }
            if (a < v + D_8006AE78_hArea[i].n) {
                return 1;
            }
        }
        i++;
    }
    return 0;
}

typedef struct { u32 a, n; } Mm_b;
extern Mm_b *D_8006AE78_b asm("D_8006AE78");
extern u32 D_8006AE38_b asm("D_8006AE38");
s32 _SpuIsInAllocateArea_(u32 a) {
    s32 i;
    a <<= D_8006AE38_b;
    if (D_8006AE78_b == 0) {
        return 0;
    }
    i = 0;
    while (1) {
        if (!(D_8006AE78_b[i].a & 0x80000000)) {
            u32 v;
            if (D_8006AE78_b[i].a & 0x40000000) {
                break;
            }
            v = D_8006AE78_b[i].a & 0xFFFFFFF;
            if (v >= a) {
                return 1;
            }
            if (a < v + D_8006AE78_b[i].n) {
                return 1;
            }
        }
        i++;
    }
    return 0;
}

/* one word of padding follows */
__asm__(".word 0");

INCLUDE_ASM("asm/nonmatchings/lib/libspu/s_m_util", func_80029684);
