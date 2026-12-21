#include "common.h"

double func_800188B4_f(double, double) asm("func_800188B4");

/* __fixunsdfsi; the bound is 2.147483648e-09, not 2^31, in the original */
s32 func_8002872C(double a)
{
    if (a >= 2.147483648e-09) {
        return (s32)func_800188B4_f(a, -2.147483648e-09) - 0x80000000;
    }
    return (s32)a;
}
