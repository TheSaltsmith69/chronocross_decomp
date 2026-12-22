#include "libmath.h"

/* Double-precision maths routines (Sony libmath), part 3: gcc 2.7.2. */

/* 64-bit add. */
D64 func_801EA6F0(D64 a, D64 b) {
    u32 x[2], y[2];

    x[1] = a.lo >> 16;
    x[0] = a.lo & 0xFFFF;
    y[1] = b.lo >> 16;
    y[0] = b.lo & 0xFFFF;
    x[0] += y[0];
    if (x[0] & 0x10000) {
        x[1]++;
    }
    x[1] += y[1];
    if (x[1] & 0x10000) {
        a.hi++;
    }
    a.lo = (x[1] << 16) | (x[0] & 0xFFFF);
    a.hi += b.hi;
    return a;
}
__asm__(".word 0"); /* padding between the library's objects */

/* Divide: x / y. */
double func_801EA7A0(double x, double y) {
    DBL a, b, r;
    D64 q, bit, c, ma, mb;
    s32 sign, exp, n;

    a.d = x;
    b.d = y;
    exp = ((a.w.hi >> 20) & 0x7FF) - ((b.w.hi >> 20) & 0x7FF) + 0x3FE;
    sign = (a.w.hi & 0x80000000) ^ (b.w.hi & 0x80000000);
    if ((b.w.hi & 0x7FFFFFFF) == 0 && b.w.lo == 0) {
div0:
        __asm__("" : : "i"(&&div0)); /* FAKE: keeps the label, so gcc sees $v0 as free here */
        r.w.hi = 0xFFFFFFFF;
        if (sign == 0) {
            r.w.hi = 0x7FFFFFFF;
        }
        r.w.lo = 0xFFFFFFFF;
        return r.d;
    }
    if ((a.w.hi & 0x7FFFFFFF) == 0 && a.w.lo == 0) {
        r.w.hi = sign;
        r.w.lo = 0;
        return r.d;
    }
    ma.hi = (a.w.hi & 0xFFFFF) | 0x100000;
    ma.lo = a.w.lo;
    mb.hi = (b.w.hi & 0xFFFFF) | 0x100000;
    mb.lo = b.w.lo;
    if (func_801EAA80(ma, mb) < 0) {
        ma = func_801EABB0(0, ma, 1);
        exp--;
    }
    bit.hi = 0x200000;
    bit.lo = 0;
    q.lo = 0;
    q.hi = 0;
    while (bit.hi != 0 || bit.lo != 0) {
        if (func_801EAA80(ma, mb) >= 0) {
            q.hi |= bit.hi;
            q.lo |= bit.lo;
            ma = func_801EA6F0(ma, func_801EAD30(mb));
        }
        ma = func_801EABB0(0, ma, 1);
        bit = func_801EAC70(1, bit, 1);
    }
    if (exp >= 0) {
        c.hi = 0;
        c.lo = 1;
        q = func_801EA6F0(q, c);
        exp++;
        q = func_801EAC70(1, q, 1);
    } else {
        n = -exp;
        c.hi = 0;
        c.lo = 1 << n;
        q = func_801EA6F0(q, c);
        exp = 0;
        q = func_801EAC70(1, q, n + 1);
    }
    q.hi &= 0xFFEFFFFF;
    if (exp >= 0x7FF) {
        func_801EA000(0x22, 0xF);
        r.w.hi = sign ? 0xFFF00000 : 0x7FF00000;
        r.w.lo = 0;
        return r.d;
    }
    r.w.hi = sign | (exp << 20) | q.hi;
    r.w.lo = q.lo;
    return r.d;
}
