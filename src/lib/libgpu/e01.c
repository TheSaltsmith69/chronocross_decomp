#include "gpu.h"

u16 LoadClut(u32 *clut, s32 x, s32 y) {
    RECT r;
    r.x = x;
    r.y = y;
    r.w = 256;
    r.h = 1;
    LoadImage(&r, clut);
    return GetClut(x, y);
}
