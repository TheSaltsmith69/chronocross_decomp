#include "common.h"

extern s16 D_800693E8[];
/* Angle of (x, y), 0x1000 to a full turn (libgte ratan2). */
s32 func_80027684(s32 y, s32 x) {
    s32 nx = 0;
    s32 ny = 0;
    s32 v;

    if (x < 0) {
        nx = 1;
        x = -x;
    }
    if (y < 0) {
        ny = 1;
        y = -y;
    }
    if (x == 0 && y == 0) {
        return 0;
    }
    if (y < x) {
        if (y & 0x7FE00000) {
            y = y / (x >> 10);
        } else {
            y = (y << 10) / x;
        }
        v = D_800693E8[y];
    } else {
        if (x & 0x7FE00000) {
            y = x / (y >> 10);
        } else {
            y = (x << 10) / y;
        }
        v = 0x400 - D_800693E8[y];
    }
    if (nx) {
        v = 0x800 - v;
    }
    if (ny) {
        v = -v;
    }
    return v;
}
