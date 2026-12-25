#include "common.h"

extern s16 gSinTable[];
/* Cosine of any angle (0x1000 is a full turn), from the sine table. */
s32 rcos(s32 a) {
    if (a < 0) {
        a = -a;
    }
    a &= 0xFFF;
    if (a <= 0x800) {
        if (a <= 0x400) {
            return gSinTable[0x400 - a];
        }
        return -gSinTable[a - 0x400];
    }
    if (a <= 0xC00) {
        return -gSinTable[0xC00 - a];
    }
    return gSinTable[a - 0xC00];
}
