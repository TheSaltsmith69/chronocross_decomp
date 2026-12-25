#include "common.h"

extern volatile u32 *gVSyncModeReg_r asm("gVSyncModeReg");
extern s32 Vcount_r asm("Vcount");
void vsyncMemClear_r(void *, s32) asm("vsyncMemClear");
void *InterruptCallback_v(s32, void *) asm("InterruptCallback");
void trapIntrVSync(void);
extern s32 gVSyncCallbacks[];
void setIntrVSync(s32 i, s32 f);
void *startIntrVSync(void) {
    *gVSyncModeReg_r = 0x100;
    Vcount_r = 0;
    vsyncMemClear_r(gVSyncCallbacks, 8);
    InterruptCallback_v(0, trapIntrVSync);
    return setIntrVSync;
}

extern s32 Vcount_c asm("Vcount");
extern void (*gVSyncCallbacks_c[8])(void) asm("gVSyncCallbacks");
void trapIntrVSync(void) {
    s32 i;
    Vcount_c++;
    for (i = 0; i < 8; i++) {
        if (gVSyncCallbacks_c[i] != 0) {
            gVSyncCallbacks_c[i]();
        }
    }
}

extern s32 gVSyncCallbacks[];
void setIntrVSync(s32 i, s32 f) {
    if (f != gVSyncCallbacks[i]) {
        gVSyncCallbacks[i] = f;
    }
}

void vsyncMemClear(s32 *p, s32 n)
{
    s32 i;

    for (i = n - 1; i != -1; i--) {
        *p++ = 0;
    }
}
