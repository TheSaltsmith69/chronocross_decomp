#include "common.h"

extern s32 gPadTimerStart_b9 asm("gPadTimerStart");
extern s32 gPadTimerWait_b9 asm("gPadTimerWait");
void setRC2wait(s32 arg0) {
    gPadTimerWait_b9 = arg0;
    gPadTimerStart_b9 = (s32)*(volatile u16 *)0x1F801120;
}

extern u32 gPadTimerStart_w asm("gPadTimerStart");
extern u32 gPadTimerWait_w asm("gPadTimerWait");
s32 chkRC2wait(void) {
    u32 v = *(volatile u16 *)0x1F801120;
    if (v < gPadTimerStart_w) {
        if (*(volatile u16 *)0x1F801128 != 0) {
            v += *(volatile u16 *)0x1F801128;
        } else {
            v += 0x10000;
        }
    }
    if (*(volatile u16 *)0x1F801124 & 0x200) {
        return !((v - gPadTimerStart_w) < gPadTimerWait_w);
    }
    return !(((v - gPadTimerStart_w) >> 3) < gPadTimerWait_w);
}
