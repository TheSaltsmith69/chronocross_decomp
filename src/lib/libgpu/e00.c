#include "gpu.h"

s32 LoadTPage(u32 *p, s32 tp, s32 abr, s32 x, s32 y, s32 w, s32 h) {
    RECT r;

    r.x = x;
    r.y = y;
    r.h = h;
    switch (tp) {
    case 0:
        r.w = w / 4;
        break;
    case 1:
        r.w = w / 2;
        break;
    case 2:
        r.w = w;
        break;
    }
    LoadImage(&r, p);
    return GetTPage(tp, abr, x, y) & 0xFFFF;
}
