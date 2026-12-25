#include "gpu.h"

void SetDrawMove(DR_MOVE *p, RECT *r, s32 x, s32 y) {
    s32 len = 5;
    if (r->w == 0 || r->h == 0) {
        len = 0;
    }
    p->code[0] = 0x01000000;
    p->code[1] = 0x80000000;
    setlen(p, len);
    p->code[2] = *(u32 *)&r->x;
    p->code[3] = (y << 16) | (x & 0xFFFF);
    p->code[4] = *(u32 *)&r->w;
}
