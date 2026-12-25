#include "gpu.h"

/* A packet that holds the picture itself. */
typedef struct { P_TAG tag; u32 code[3]; u32 p[13]; } DR_LOAD;

void SetDrawLoad(DR_LOAD *p, RECT *r) {
    u32 len = (r->w * r->h + 1) / 2;
    u32 l = len + 4;
    if (len > 12) {
        l = 0;
    }
    setlen(p, l);
    p->code[0] = 0xA0000000;
    p->code[1] = *(u32 *)&r->x;
    p->code[2] = *(u32 *)&r->w;
    p->code[l - 1] = 0x01000000;
}
