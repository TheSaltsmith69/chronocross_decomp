#include "ov_result/libmath.h"

/* double to int. */
s32 __fixdfsi(double x) {
    DBL a;
    D64 m;
    s32 exp, over, r, hi;

    a.d = x;
    if ((a.w.hi & 0x7FFFFFFF) == 0 && a.w.lo == 0) {
        goto none;
    }
    exp = (a.w.hi >> 20) & 0x7FF;
    over = exp - 0x41D;
    if (over > 0) {
        func_801EA000(0x22, 0x11);
        return (a.w.hi < 0) ? 0x80000000 : 0x7FFFFFFF;
    }
    m.hi = (a.w.hi & 0xFFFFF) | 0x100000;
    m.lo = a.w.lo;
    m = func_801EABB0(0, m, 10);
    hi = m.hi;
    if ((u32)(exp - 0x3FE) < 0x20 && hi != 0) {
        hi >>= -over;
    } else {
none:
        return 0;
    }
    r = hi;
    if (a.w.hi < 0) {
        r = -r;
    }
    return r;
}
