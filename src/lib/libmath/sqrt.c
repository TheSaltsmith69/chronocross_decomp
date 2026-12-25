#include "ov_result/libmath.h"

/* Square root (Newton's method). */
double func_80018694(double x) {
    double r, prev;

    r = 0.0;
    if (__gtdf2(x, r) > 0) {
        r = 1.0;
        if (__gtdf2(x, r) > 0) {
            r = x;
        }
        do {
            prev = r;
            r = __muldf3(func_800188B4(__divdf3(x, r), r), 0.5);
        } while (__ltdf2(r, prev) < 0);
        return prev;
    }
    if (__ltdf2(x, r) < 0) {
        _err_math(0x21, 6);
    }
    return r;
}
