#include "common.h"

extern volatile u32 *gVSyncGpuStatus_hSync asm("gVSyncGpuStatus");
extern volatile s32 *gVSyncTimer_hSync asm("gVSyncTimer");
extern volatile s32 gVSyncLastTimer_hSync asm("gVSyncLastTimer");
extern s32 gVSyncLast_hSync asm("gVSyncLast");
extern volatile s32 Vcount_hSync asm("Vcount");
extern void v_wait_hSync(s32, s32) asm("v_wait");
s32 VSync(s32 mode) {
    volatile s32 h;
    u32 st;
    s32 dt;
    s32 t;

    st = *gVSyncGpuStatus_hSync;
    do {
        h = *gVSyncTimer_hSync;
    } while (h != *gVSyncTimer_hSync);
    dt = (h - gVSyncLastTimer_hSync) & 0xFFFF;
    if (mode < 0) {
        return Vcount_hSync;
    }
    if (mode == 1) {
        return dt;
    }
    t = mode > 0 ? gVSyncLast_hSync - (1 - mode) : gVSyncLast_hSync;
    v_wait_hSync(t, mode > 0 ? mode - 1 : 0);
    st = *gVSyncGpuStatus_hSync;
    v_wait_hSync(Vcount_hSync + 1, 1);
    if (st & 0x400000) {
        if ((s32)(st ^ *gVSyncGpuStatus_hSync) >= 0) {
            do {
            } while (!((st ^ *gVSyncGpuStatus_hSync) & 0x80000000));
        }
    }
    gVSyncLast_hSync = Vcount_hSync;
    do {
        gVSyncLastTimer_hSync = *gVSyncTimer_hSync;
    } while (gVSyncLastTimer_hSync != *gVSyncTimer_hSync);
    return dt;
}

extern volatile s32 Vcount_w asm("Vcount");
extern char gVSyncTimeoutText[];
void puts(char *);
void ChangeClearPAD_w(s32) asm("ChangeClearPAD");
void ChangeClearRCnt_w(s32, s32) asm("ChangeClearRCnt");
void v_wait(s32 n, s32 t) {
    volatile s32 cnt = t << 15;
    while (Vcount_w < n) {
        if (--cnt == -1) {
            puts(gVSyncTimeoutText);
            ChangeClearPAD_w(0);
            ChangeClearRCnt_w(3, 0);
            return;
        }
    }
}
