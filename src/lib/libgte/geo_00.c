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

extern s16 D_80064598[];
/* Sine of an angle from 0 to 0xFFF, from a quarter-wave table. */
s32 func_80025080(s32 a) {
    if (a <= 0x800) {
        if (a <= 0x400) {
            return D_80064598[a];
        }
        return D_80064598[0x800 - a];
    }
    if (a <= 0xC00) {
        return -D_80064598[a - 0x800];
    }
    return -D_80064598[0x1000 - a];
}
