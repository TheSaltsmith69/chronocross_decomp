#include "ov_result/libmath.h"

/* Square root (Newton's method). */
double func_80018694(double x) {
    double r, prev;

    r = 0.0;
    if (func_801EAAD0(x, r) > 0) {
        r = 1.0;
        if (func_801EAAD0(x, r) > 0) {
            r = x;
        }
        do {
            prev = r;
            r = func_801EA190(func_800188B4(func_801EA7A0(x, r), r), 0.5);
        } while (func_801EA610(r, prev) < 0);
        return prev;
    }
    if (func_801EA610(x, r) < 0) {
        func_801EA000(0x21, 6);
    }
    return r;
}
