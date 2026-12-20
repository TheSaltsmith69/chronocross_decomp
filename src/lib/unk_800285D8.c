#include "common.h"

extern s32 D_8006AD78;

s32 func_800285D8(void) {
    return D_8006AD78;
}

/* the original object ends with three words of padding after func_800285D8 */
__asm__(".word 0, 0, 0");
