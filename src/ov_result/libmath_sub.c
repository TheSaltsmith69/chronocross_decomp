#include "libmath.h"

/* Double-precision maths routines (Sony libmath), part 2: gcc 2.7.2-cdk. */

double func_801EADA0_hEA590(DBL x) asm("func_801EADA0");
/* Subtract: x - y. */
double func_801EA590(double x, double y) {
    DBL a, b;

    a.d = x;
    b.d = y;
    if ((b.w.hi & 0x7FFFFFFF) == 0 && b.w.lo == 0) {
        return x;
    }
    if ((a.w.hi & 0x7FFFFFFF) == 0 && a.w.lo == 0) {
        return func_801EADA0_hEA590(b);
    }
    b.w.hi ^= 0x80000000;
    return func_800188B4(x, b.d);
}
__asm__(".word 0"); /* padding between the library's objects */

/* -1 if x < y, else 0. */
s32 func_801EA610(double x, double y) {
    DBL a, b;
    s32 ea, eb, ma, mb;

    a.d = x;
    b.d = y;
    if (a.w.hi == b.w.hi && a.w.lo == b.w.lo) {
        return 0;
    }
    if (!((a.w.hi & 0x7FFFFFFF) == 0 && a.w.lo == 0 && (b.w.hi & 0x7FFFFFFF) == 0 && b.w.lo == 0)) {
        if ((a.w.hi & 0x80000000) != (b.w.hi & 0x80000000)) {
            if ((a.w.hi & 0x80000000) != 0) {
                return -1;
            }
            return 0;
        }
        ea = (a.w.hi >> 20) & 0x7FF;
        eb = (b.w.hi >> 20) & 0x7FF;
        if (ea < eb) goto hit;
        if (ea == eb) {
            ma = (a.w.hi & 0xFFFFF) | 0x100000;
            mb = (b.w.hi & 0xFFFFF) | 0x100000;
            if (ma < mb) goto hit;
            if (ma == mb && a.w.lo < b.w.lo) {
        hit:
                if (a.w.hi < 0) {
                    return 0;
                }
                return -1;
            }
        }
        if (a.w.hi < 0) {
            return -1;
        }
    }
    return 0;
}
__asm__(".word 0"); /* padding between the library's objects */
