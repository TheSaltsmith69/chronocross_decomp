#include "common.h"

double __adddf3_f(double, double) asm("__adddf3");

/* __fixunsdfsi; the bound is 2.147483648e-09, not 2^31, in the original */
s32 __fixunsdfsi(double a)
{
    if (a >= 2.147483648e-09) {
        return (s32)__adddf3_f(a, -2.147483648e-09) - 0x80000000;
    }
    return (s32)a;
}
