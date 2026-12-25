#include "common.h"

extern volatile u32 *gVSyncGpuStatus;
extern volatile s32 *gVSyncTimer;
extern volatile s32 gVSyncLastTimer;
extern s32 gVSyncLast;
extern volatile s32 Vcount;
extern char gVSyncTimeoutText[];

void v_wait(s32, s32);
void puts(char *);
void ChangeClearPAD(s32);
void ChangeClearRCnt(s32, s32);

s32 VSync(s32 mode) {
    volatile s32 h;
    u32 st;
    s32 dt;
    s32 t;

    st = *gVSyncGpuStatus;
    do {
        h = *gVSyncTimer;
    } while (h != *gVSyncTimer);
    dt = (h - gVSyncLastTimer) & 0xFFFF;
    if (mode < 0) {
        return Vcount;
    }
    if (mode == 1) {
        return dt;
    }
    t = mode > 0 ? gVSyncLast - (1 - mode) : gVSyncLast;
    v_wait(t, mode > 0 ? mode - 1 : 0);
    st = *gVSyncGpuStatus;
    v_wait(Vcount + 1, 1);
    if (st & 0x400000) {
        if ((s32)(st ^ *gVSyncGpuStatus) >= 0) {
            do {
            } while (!((st ^ *gVSyncGpuStatus) & 0x80000000));
        }
    }
    gVSyncLast = Vcount;
    do {
        gVSyncLastTimer = *gVSyncTimer;
    } while (gVSyncLastTimer != *gVSyncTimer);
    return dt;
}

void v_wait(s32 n, s32 t) {
    volatile s32 cnt = t << 15;
    while (Vcount < n) {
        if (--cnt == -1) {
            puts(gVSyncTimeoutText);
            ChangeClearPAD(0);
            ChangeClearRCnt(3, 0);
            return;
        }
    }
}
