#include "ov_result/libmath.h"

double func_800188B4(double x, double y) {
    DBL a, b, r;
    D64 ma, mb, c;
    s32 ea, eb, sign;

    r.w.lo = 0;
    r.w.hi = 0;
    sign = 0;
    a.d = x;
    b.d = y;
    if ((a.w.hi & 0x7FFFFFFF) == 0 && a.w.lo == 0) {
        return b.d;
    }
    if ((b.w.hi & 0x7FFFFFFF) == 0 && b.w.lo == 0) {
        return a.d;
    }
    ea = (a.w.hi >> 20) & 0x7FF;
    eb = (b.w.hi >> 20) & 0x7FF;
    if (ea > eb + 0x36) {
        return a.d;
    }
    if (eb > ea + 0x36) {
        return b.d;
    }
    ma.hi = (a.w.hi & 0xFFFFF) | 0x100000;
    ma.lo = a.w.lo;
    mb.hi = (b.w.hi & 0xFFFFF) | 0x100000;
    mb.lo = b.w.lo;
    if (a.w.hi & 0x80000000) {
        ma = _mainasu(ma);
    }
    if (b.w.hi & 0x80000000) {
        mb = _mainasu(mb);
    }
    ma = _dbl_shift(0, ma, 9);
    mb = _dbl_shift(0, mb, 9);
    if (ea > eb) {
        mb = _dbl_shift(1, mb, ea - eb);
    } else {
        ma = _dbl_shift(1, ma, eb - ea);
        ea = eb;
    }
    ma = _add_mant_d(ma, mb);
    if ((s32)ma.hi < 0) {
        ma = _mainasu(ma);
        sign = 0x80000000;
    } else if (ma.hi == 0 && ma.lo == 0) {
        return r.d;
    }
    while (!(ma.hi & 0xE0000000)) {
        ma = _dbl_shift(0, ma, 1);
        ea--;
    }
    if (ma.hi & 0x40000000) {
        ma = _dbl_shift(1, ma, 1);
        ea++;
    }
    c.hi = 0;
    c.lo = (ma.lo & 0x200) ? 0x100 : 0xFF;
    ma = _add_mant_d(ma, c);
    if (ma.hi & 0x40000000) {
        ma = _dbl_shift(1, ma, 1);
        ea++;
    }
    ma = _dbl_shift(1, ma, 9);
    ma.hi &= 0xFFEFFFFF;
    if (ea >= 0x7FF) {
        _err_math(0x22, 0xB);
        a.w.hi = sign ? 0xFFF00000 : 0x7FF00000;
        a.w.lo = 0;
        return a.d;
    }
    a.w.hi = sign | (ea << 20) | ma.hi;
    a.w.lo = ma.lo;
    return a.d;
}
