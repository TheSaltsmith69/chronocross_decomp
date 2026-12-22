#include "libmath.h"

/* Double-precision maths routines (Sony libmath), part 1: gcc 2.7.2. */

extern s32 D_801F270C, D_801F2710;
/* Record a maths error and raise its event. */
s32 func_801EA000(s32 kind, s32 op) {
    D_801F270C = kind;
    D_801F2710 = op;
    switch (kind) {
    case 0x21:
        DeliverEvent(0xF4000002, 0x301);
        break;
    case 0x22:
        DeliverEvent(0xF4000002, 0x302);
        break;
    }
    return 0;
}
__asm__(".word 0, 0, 0"); /* padding between the library's objects */

/* int to double. */
double func_801EA070(s32 n) {
    DBL r;
    D64 x;
    s32 sign = 0;
    s32 exp = 0x41D;

    if (n == 0) {
        r.w.lo = 0;
        r.w.hi = 0;
        return r.d;
    }
    if (n == 0x80000000) {
        r.w.hi = 0xC1E00000;
        r.w.lo = 0;
        return r.d;
    }
    if (n < 0) {
        sign = 0x80000000;
        n = -n;
    }
    while (n <= 0xFFFFFF) {
        n <<= 4;
        exp -= 4;
    }
    while (n <= 0x3FFFFFFF) {
        n <<= 1;
        exp--;
    }
    x.hi = n;
    x.lo = 0;
    x = func_801EAC70(1, x, 10);
    x.hi &= 0xFFEFFFFF;
    r.w.hi = x.hi | sign;
    r.w.hi |= exp << 20;
    r.w.lo = x.lo;
    return r.d;
}
__asm__(".word 0, 0"); /* padding between the library's objects */

/* Multiply two doubles. */
double func_801EA190(double x, double y) {
    DBL a, b, r;
    D64 p, c, ma, mb, t, u;
    s32 sign, exp;
    u32 ah, al, bh, bl;
    u32 top;

    a.d = x;
    b.d = y;
    sign = (a.w.hi & 0x80000000) ^ (b.w.hi & 0x80000000);
    if (((a.w.hi & 0x7FFFFFFF) == 0 && a.w.lo == 0) || ((b.w.hi & 0x7FFFFFFF) == 0 && b.w.lo == 0)) {
        r.w.hi = sign;
        r.w.lo = 0;
        return r.d;
    }
    exp = ((a.w.hi >> 20) & 0x7FF) + ((b.w.hi >> 20) & 0x7FF) - 0x3FE;
    do { } while (0); /* FAKE: scheduling barrier */
    ma.hi = (a.w.hi & 0xFFFFF) | 0x100000;
    ma.lo = a.w.lo;
    mb.hi = (b.w.hi & 0xFFFFF) | 0x100000;
    mb.lo = b.w.lo;
    t = func_801EAC70(1, ma, 0x15);
    ah = t.lo;
    t = func_801EAC70(1, mb, 0x15);
    bh = t.lo;
    al = ma.lo & 0x1FFFFF;
    bl = mb.lo & 0x1FFFFF;
    p = func_801EA4A4(ah, bh);
    u = func_801EA4A4(al, bh);
    t = func_801EAC70(1, u, 0x15);
    p = func_801EA6F0(p, t);
    u = func_801EA4A4(bl, ah);
    t = func_801EAC70(1, u, 0x15);
    p = func_801EA6F0(p, t);
    top = 0x80000000; /* FAKE: loads the mask before the first test */
    if ((s32)p.hi < 0) {
        c.hi = 0;
        c.lo = 0x400;
        p = func_801EA6F0(p, c);
        p = func_801EAC70(1, p, 0xB);
    } else {
        c.hi = 0;
        c.lo = 0x200;
        p = func_801EA6F0(p, c);
        if (p.hi & top) {
            p = func_801EAC70(1, p, 0xB);
        } else {
            p = func_801EAC70(1, p, 0xA);
            exp--;
        }
    }
    p.hi &= 0xFFEFFFFF;
    if (exp >= 0x7FF) {
        func_801EA000(0x22, 0xD);
        r.w.hi = sign ? 0xFFF00000 : 0x7FF00000;
        r.w.lo = 0;
        return r.d;
    }
    do { r.w.hi = sign | (exp << 20) | p.hi; } while (0); /* FAKE: keeps the two stores in order */
    r.w.lo = p.lo;
    return r.d;
}

/* 32 x 32 -> 64 bit multiply out of 16-bit halves. */
D64 func_801EA4A4(u32 a, u32 b) {
    D64 r, s;
    u32 al, bl, t;

    al = a & 0xFFFF;
    bl = b & 0xFFFF;
    r.hi = 0;
    r.lo = al * bl;
    a >>= 16;
    t = a * bl;
    s.hi = t >> 16;
    s.lo = t << 16;
    r = func_801EA6F0(r, s);
    b >>= 16;
    t = al * b;
    s.hi = t >> 16;
    s.lo = t << 16;
    r = func_801EA6F0(r, s);
    r.hi += a * b;
    return r;
}
