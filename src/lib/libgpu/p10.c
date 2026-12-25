#include "common.h"

void SetSemiTrans(u8 *p, s32 abe) {
    if (abe) {
        p[7] |= 2;
    } else {
        p[7] &= ~2;
    }
}
