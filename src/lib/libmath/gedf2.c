#include "ov_result/libmath.h"

/* 0 if x >= y, else -1. */
s32 __gedf2(double x, double y) {
    DBL a, b;
    s32 ea, eb, ma, mb;

    a.d = x;
    b.d = y;
    if (a.w.hi == b.w.hi && a.w.lo == b.w.lo) {
        return 0;
    }
    if ((a.w.hi & 0x7FFFFFFF) == 0 && a.w.lo == 0 && (b.w.hi & 0x7FFFFFFF) == 0 && b.w.lo == 0) goto zero;
    if ((a.w.hi & 0x80000000) != (b.w.hi & 0x80000000)) {
        if ((a.w.hi & 0x80000000) != 0) {
            return -1;
        }
        return 0;
    }
    ea = (a.w.hi >> 20) & 0x7FF;
    eb = (b.w.hi >> 20) & 0x7FF;
    if (ea > eb) goto hit;
    if (ea == eb) {
        ma = (a.w.hi & 0xFFFFF) | 0x100000;
        mb = (b.w.hi & 0xFFFFF) | 0x100000;
        if (ma > mb) goto hit;
        if (ma == mb && a.w.lo >= b.w.lo) {
    hit:
            if (a.w.hi < 0) {
                return -1;
            }
zero:
            return 0;
        }
    }
    if (a.w.hi < 0) {
        return 0;
    }
    return -1;
}
