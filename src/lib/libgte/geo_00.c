#include "common.h"

s32 sin_1(s32);
s32 rsin(s32 a) {
    s32 t, u;
    if (a >= 0) {
        return sin_1(a & 0xFFF);
    }
    if (a) {
        t = -a;
        u = t & 0xFFF;
        return -sin_1(u);
    } else {
        t = -a;
        u = t & 0xFFF;
        return -sin_1(u);
    }
}

extern s16 gSinTable[];
/* Sine of an angle from 0 to 0xFFF, from a quarter-wave table. */
s32 sin_1(s32 a) {
    if (a <= 0x800) {
        if (a <= 0x400) {
            return gSinTable[a];
        }
        return gSinTable[0x800 - a];
    }
    if (a <= 0xC00) {
        return -gSinTable[a - 0x800];
    }
    return -gSinTable[0x1000 - a];
}
