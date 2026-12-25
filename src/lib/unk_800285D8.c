#include "common.h"

extern s32 D_8006AD78;

s32 GetVideoMode(void) {
    return D_8006AD78;
}

/* the original object ends with three words of padding after GetVideoMode */
__asm__(".word 0, 0, 0");
