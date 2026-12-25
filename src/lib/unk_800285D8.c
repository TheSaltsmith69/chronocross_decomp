#include "common.h"

extern s32 gVideoMode;

s32 GetVideoMode(void) {
    return gVideoMode;
}

/* the original object ends with three words of padding after GetVideoMode */
__asm__(".word 0, 0, 0");
