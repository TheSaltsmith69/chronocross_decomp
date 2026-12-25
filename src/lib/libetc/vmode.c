#include "common.h"

extern s32 D_8006AD78;
s32 SetVideoMode(s32 mode) {
    s32 old = D_8006AD78;
    D_8006AD78 = mode;
    return old;
}
