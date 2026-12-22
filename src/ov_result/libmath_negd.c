#include "libmath.h"

/* Double-precision maths routines (Sony libmath), part 6: gcc 2.7.2-cdk. */

/* Negate a double (zero stays as it is). */
double func_801EADA0(double x) {
    DBL u;

    u.d = x;
    if (u.w.hi == 0 && u.w.lo == 0) {
        return u.d;
    }
    u.w.hi ^= 0x80000000;
    return u.d;
}
__asm__(".word 0, 0");
