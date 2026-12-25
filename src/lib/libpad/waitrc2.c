#include "pad.h"

void setRC2wait(s32 arg0) {
    gPadTimerWait = arg0;
    gPadTimerStart = (s32)*(volatile u16 *)0x1F801120;
}

s32 chkRC2wait(void) {
    u32 v = *(volatile u16 *)0x1F801120;
    if (v < gPadTimerStart) {
        if (*(volatile u16 *)0x1F801128 != 0) {
            v += *(volatile u16 *)0x1F801128;
        } else {
            v += 0x10000;
        }
    }
    if (*(volatile u16 *)0x1F801124 & 0x200) {
        return !((v - gPadTimerStart) < gPadTimerWait);
    }
    return !(((v - gPadTimerStart) >> 3) < gPadTimerWait);
}
