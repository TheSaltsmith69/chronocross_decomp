#include "common.h"

/* A root counter, 0x1F801100 */
typedef struct {
    u16 count, pad2;
    u16 mode, pad6;
    u16 target, padA;
    u16 padC, padE;
} RootCounter;

extern volatile RootCounter *gRootCounters;
extern u8 *gRootCounterMasks;
extern s32 gRootCounterBits[];

s32 SetRCnt(s32 a, u16 t, s32 f) {
    s32 i = a & 0xFFFF;
    s32 m = 0x48;

    if (i >= 3) {
        return 0;
    }
    gRootCounters[i].mode = 0;
    gRootCounters[i].target = t;
    if ((u32)i < 2) {
        if (f & 0x10) {
            m = 0x49;
        }
        if (!(f & 1)) {
            m |= 0x100;
        }
    } else if (i == 2 && !(f & 1)) {
        m = 0x248;
    }
    if (f & 0x1000) {
        m |= 0x10;
    }
    gRootCounters[i].mode = m;
    return 1;
}

u16 GetRCnt(s32 arg0) {
    int nv;
    s32 t;
    t = arg0 & 0xFFFF;
    if (t < 3) {
        if (arg0) {
            nv = (t = t * 0x10);
            nv = nv + (s32)gRootCounters;
            return *(s32 *)nv;
        } else {
            nv = t * 0x10;
            t = nv + (s32)gRootCounters;
            return *(s32 *)t;
        }
    }
    return 0U;
}

s32 StartRCnt(s32 arg0) { s32 i = arg0 & 0xFFFF; *(s32 *)(gRootCounterMasks + 4) |= gRootCounterBits[i]; return i < 3; }

s32 StopRCnt(s32 arg0) { *(s32 *)(gRootCounterMasks + 4) &= ~gRootCounterBits[arg0 & 0xFFFF]; return 1; }

s32 ResetRCnt(s32 n) {
    n &= 0xFFFF;
    if (n >= 3) {
        return 0;
    }
    gRootCounters[n].count = 0;
    return 1;
}
