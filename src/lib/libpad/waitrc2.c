#include "common.h"

extern s32 D_8006EA60_b9 asm("D_8006EA60");
extern s32 D_8006EA64_b9 asm("D_8006EA64");
void setRC2wait(s32 arg0) {
    D_8006EA64_b9 = arg0;
    D_8006EA60_b9 = (s32)*(volatile u16 *)0x1F801120;
}

extern u32 D_8006EA60_w asm("D_8006EA60");
extern u32 D_8006EA64_w asm("D_8006EA64");
s32 func_800185F4(void) {
    u32 v = *(volatile u16 *)0x1F801120;
    if (v < D_8006EA60_w) {
        if (*(volatile u16 *)0x1F801128 != 0) {
            v += *(volatile u16 *)0x1F801128;
        } else {
            v += 0x10000;
        }
    }
    if (*(volatile u16 *)0x1F801124 & 0x200) {
        return !((v - D_8006EA60_w) < D_8006EA64_w);
    }
    return !(((v - D_8006EA60_w) >> 3) < D_8006EA64_w);
}
