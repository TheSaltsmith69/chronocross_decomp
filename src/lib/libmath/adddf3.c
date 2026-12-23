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
        ma = func_801EAD30(ma);
    }
    if (b.w.hi & 0x80000000) {
        mb = func_801EAD30(mb);
    }
    ma = func_801EABB0(0, ma, 9);
    mb = func_801EABB0(0, mb, 9);
    if (ea > eb) {
        mb = func_801EABB0(1, mb, ea - eb);
    } else {
        ma = func_801EABB0(1, ma, eb - ea);
        ea = eb;
    }
    ma = func_801EA6F0(ma, mb);
    if ((s32)ma.hi < 0) {
        ma = func_801EAD30(ma);
        sign = 0x80000000;
    } else if (ma.hi == 0 && ma.lo == 0) {
        return r.d;
    }
    while (!(ma.hi & 0xE0000000)) {
        ma = func_801EABB0(0, ma, 1);
        ea--;
    }
    if (ma.hi & 0x40000000) {
        ma = func_801EABB0(1, ma, 1);
        ea++;
    }
    c.hi = 0;
    c.lo = (ma.lo & 0x200) ? 0x100 : 0xFF;
    ma = func_801EA6F0(ma, c);
    if (ma.hi & 0x40000000) {
        ma = func_801EABB0(1, ma, 1);
        ea++;
    }
    ma = func_801EABB0(1, ma, 9);
    ma.hi &= 0xFFEFFFFF;
    if (ea >= 0x7FF) {
        func_801EA000(0x22, 0xB);
        a.w.hi = sign ? 0xFFF00000 : 0x7FF00000;
        a.w.lo = 0;
        return a.d;
    }
    a.w.hi = sign | (ea << 20) | ma.hi;
    a.w.lo = ma.lo;
    return a.d;
}
