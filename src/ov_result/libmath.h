#ifndef OV_RESULT_LIBMATH_H
#define OV_RESULT_LIBMATH_H

#include "common.h"

/* A double as two words: kept in memory, or (DBL) held in a register pair. */
typedef struct { u32 lo, hi; } D64;
typedef union { double d; struct { u32 lo; s32 hi; } w; } DBL;

s32 func_801EA000(s32 kind, s32 op);
double func_801EA070(s32 n);
double func_801EA190(double x, double y);
D64 func_801EA4A4(u32 a, u32 b);
double func_801EA590(double x, double y);
s32 func_801EA610(double x, double y);
D64 func_801EA6F0(D64 a, D64 b);
double func_801EA7A0(double x, double y);
s32 func_801EAA80(D64 a, D64 b);
s32 func_801EAAD0(double x, double y);
D64 func_801EABB0(s32 right, D64 x, s32 n);
D64 func_801EAC70(s32 right, D64 x, s32 n);
D64 func_801EAD30(D64 x);
double func_801EADA0(double x);
double func_800188B4(double x, double y);
s32 DeliverEvent(u32 ev, u32 spec);

#endif
