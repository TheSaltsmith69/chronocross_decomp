#ifndef OV_RESULT_LIBMATH_H
#define OV_RESULT_LIBMATH_H

#include "common.h"

/* A double as two words: kept in memory, or (DBL) held in a register pair. */
typedef struct { u32 lo, hi; } D64;
typedef union { double d; struct { u32 lo; s32 hi; } w; } DBL;

s32 _err_math(s32 kind, s32 op);
double __floatsidf(s32 n);
double __muldf3(double x, double y);
D64 _mul_mant_d(u32 a, u32 b);
double __subdf3(double x, double y);
s32 __ltdf2(double x, double y);
D64 _add_mant_d(D64 a, D64 b);
double __divdf3(double x, double y);
s32 _comp_mant(D64 a, D64 b);
s32 __gtdf2(double x, double y);
D64 _dbl_shift(s32 right, D64 x, s32 n);
D64 _dbl_shift_us(s32 right, D64 x, s32 n);
D64 _mainasu(D64 x);
double __negdf2(double x);
double func_800188B4(double x, double y);
s32 DeliverEvent(u32 ev, u32 spec);

#endif
