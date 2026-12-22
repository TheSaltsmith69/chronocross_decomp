#include "libmath.h"

/* Double-precision maths routines (Sony libmath), part 4: gcc 2.7.2-cdk. */

/* Compare two unsigned 64-bit values: 1, -1 or 0. */
s32 func_801EAA80(D64 a, D64 b) {
    if (a.hi > b.hi) return 1;
    if (a.hi < b.hi) return -1;
    if (a.lo > b.lo) return 1;
    if (a.lo < b.lo) return -1;
    return 0;
}

/* 1 if x > y, else 0. */
s32 func_801EAAD0(double x, double y) {
    DBL a, b;
    s32 ea, eb, ma, mb;

    s32 zero = 0; /* FAKE: compares against a register, not a literal 0 */

    a.d = x;
    b.d = y;
    if (a.w.hi == b.w.hi && a.w.lo == b.w.lo) {
        return 0;
    }
    if ((a.w.hi & 0x7FFFFFFF) == 0 && a.w.lo == 0 && (b.w.hi & 0x7FFFFFFF) == 0 && b.w.lo == 0) {
        return 0;
    }
    if ((a.w.hi & 0x80000000) != (b.w.hi & 0x80000000)) {
        if (a.w.hi & 0x80000000) {
            return 0;
        }
        return 1;
    }
    ea = (a.w.hi >> 20) & 0x7FF;
    eb = (b.w.hi >> 20) & 0x7FF;
    if (ea > eb) goto hit;
    if (ea == eb) {
        ma = (a.w.hi & 0xFFFFF) | 0x100000;
        mb = (b.w.hi & 0xFFFFF) | 0x100000;
        if (ma > mb) goto hit;
        if (ma == mb && a.w.lo > b.w.lo) {
    hit:
            if (a.w.hi & 0x80000000) {
                return 0;
            }
            return 1;
        }
    }
    if (a.w.hi < zero) {
        return 1;
    }
    return 0;
}
__asm__(".word 0, 0, 0"); /* padding between the library's objects */

/* Shift a 64-bit value n places left, or right keeping the sign. */
D64 func_801EABB0(s32 right, D64 x, s32 n) {
    s32 i;

    if (right == 0) {
        for (i = 0; i < n; i++) {
            x.hi <<= 1;
            if (x.lo & 0x80000000) x.hi |= 1;
            x.lo <<= 1;
        }
    } else {
        for (i = 0; i < n; i++) {
            x.lo >>= 1;
            if (x.hi & 1) x.lo |= 0x80000000;
            x.hi = (s32)x.hi >> 1;
        }
    }
    return x;
}
__asm__(".word 0"); /* padding between the library's objects */

/* Shift a 64-bit value n places left, or right filling with zeros. */
D64 func_801EAC70(s32 right, D64 x, s32 n) {
    s32 i;

    if (right == 0) {
        for (i = 0; i < n; i++) {
            x.hi <<= 1;
            if (x.lo & 0x80000000) x.hi |= 1;
            x.lo <<= 1;
        }
    } else {
        for (i = 0; i < n; i++) {
            x.lo >>= 1;
            if (x.hi & 1) x.lo |= 0x80000000;
            x.hi >>= 1;
        }
    }
    return x;
}
__asm__(".word 0"); /* padding between the library's objects */
