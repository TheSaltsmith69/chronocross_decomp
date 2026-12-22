#include "common.h"

s32 func_80025080(s32);
s32 func_80025044(s32 a) {
    s32 t, u;
    if (a >= 0) {
        return func_80025080(a & 0xFFF);
    }
    if (a) {
        t = -a;
        u = t & 0xFFF;
        return -func_80025080(u);
    } else {
        t = -a;
        u = t & 0xFFF;
        return -func_80025080(u);
    }
}

INCLUDE_ASM("asm/nonmatchings/lib/libgte/geo_00", func_80025080);
