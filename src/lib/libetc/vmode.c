#include "common.h"

extern s32 gVideoMode;
s32 SetVideoMode(s32 mode) {
    s32 old = gVideoMode;
    gVideoMode = mode;
    return old;
}
