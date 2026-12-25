#include "common.h"

extern volatile u32 *gVSyncModeReg;
extern s32 Vcount;
extern void (*gVSyncCallbacks[])();

void vsyncMemClear(s32 *, s32);
void *InterruptCallback(s32, void *);
void trapIntrVSync(void);
void setIntrVSync(s32, void (*)());

void *startIntrVSync(void) {
    *gVSyncModeReg = 0x100;
    Vcount = 0;
    vsyncMemClear((s32 *)gVSyncCallbacks, 8);
    InterruptCallback(0, trapIntrVSync);
    return setIntrVSync;
}

void trapIntrVSync(void) {
    s32 i;
    Vcount++;
    for (i = 0; i < 8; i++) {
        if (gVSyncCallbacks[i] != 0) {
            gVSyncCallbacks[i]();
        }
    }
}

void setIntrVSync(s32 i, void (*f)()) {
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
