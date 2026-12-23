#include "common.h"

extern s16 D_80064598[];
/* Cosine of any angle (0x1000 is a full turn), from the sine table. */
s32 func_80025114(s32 a) {
    if (a < 0) {
        a = -a;
    }
    a &= 0xFFF;
    if (a <= 0x800) {
        if (a <= 0x400) {
            return D_80064598[0x400 - a];
        }
        return -D_80064598[a - 0x400];
    }
    if (a <= 0xC00) {
        return -D_80064598[0xC00 - a];
    }
    return D_80064598[a - 0xC00];
}
