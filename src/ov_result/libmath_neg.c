#include "libmath.h"

/* Double-precision maths routines (Sony libmath), part 5: gcc 2.7.2. */

/* Negate a 64-bit value. */
D64 _mainasu(D64 x) {
    D64 one;

    one.hi = 0;
    one.lo = 1;
    x.hi = ~x.hi;
    x.lo = ~x.lo;
    x = _add_mant_d(x, one);
    return x;
}
