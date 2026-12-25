#include "common.h"

typedef struct { u16 h0, h2, h4, h6, h8, hA, hC, hE; } Rc_hRCnt;
extern volatile Rc_hRCnt *gRootCounters_hRCnt asm("gRootCounters");
s32 SetRCnt(s32 a, u16 t, s32 f) {
    s32 i = a & 0xFFFF;
    s32 m = 0x48;

    if (i >= 3) {
        return 0;
    }
    gRootCounters_hRCnt[i].h4 = 0;
    gRootCounters_hRCnt[i].h8 = t;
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
    gRootCounters_hRCnt[i].h4 = m;
    return 1;
}

extern s32 gRootCounters;
u16 GetRCnt(s32 arg0) {
    int nv;
    s32 t;
    t = arg0 & 0xFFFF;
    if (t < 3) {
        if (arg0) {
            nv = (t = t * 0x10);
            nv = nv + gRootCounters;
            return *(s32 *)nv;
        } else {
            nv = t * 0x10;
            t = nv + gRootCounters;
            return *(s32 *)t;
        }
    }
    return 0U;
}

extern u8 *gRootCounterMasks_c asm("gRootCounterMasks"); extern s32 gRootCounterBits_c[] asm("gRootCounterBits");
s32 StartRCnt(s32 arg0) { s32 i = arg0 & 0xFFFF; *(s32 *)(gRootCounterMasks_c + 4) |= gRootCounterBits_c[i]; return i < 3; }

extern u8 *gRootCounterMasks_c asm("gRootCounterMasks"); extern s32 gRootCounterBits_c[] asm("gRootCounterBits");
s32 StopRCnt(s32 arg0) { *(s32 *)(gRootCounterMasks_c + 4) &= ~gRootCounterBits_c[arg0 & 0xFFFF]; return 1; }

typedef struct { volatile u16 c, p2; s32 w[3]; } RcT;
extern RcT *rcp asm("gRootCounters");
s32 ResetRCnt(s32 n) {
    n &= 0xFFFF;
    if (n >= 3) {
        return 0;
    }
    rcp[n].c = 0;
    return 1;
}
