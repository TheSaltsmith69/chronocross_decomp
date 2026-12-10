#include "common.h"

s32 strlen(s8 *s) {
    s32 len = 0;
    s32 r = 0;
    if (s) { while (*s++) len++; r = len; }
    return r;
}
