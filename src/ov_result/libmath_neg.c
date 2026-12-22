#include "libmath.h"

/* Double-precision maths routines (Sony libmath), part 5: gcc 2.7.2. */

/* Negate a 64-bit value. */
D64 func_801EAD30(D64 x) {
    D64 one;

    one.hi = 0;
    one.lo = 1;
    x.hi = ~x.hi;
    x.lo = ~x.lo;
    x = func_801EA6F0(x, one);
    return x;
}
