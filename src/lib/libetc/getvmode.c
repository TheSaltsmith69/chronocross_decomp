#include "common.h"

extern s32 gVideoMode;

/* 0: NTSC, 1: PAL. */
s32 GetVideoMode(void) {
    return gVideoMode;
}

/* the original object ends with three words of padding after GetVideoMode */
__asm__(".word 0, 0, 0");
