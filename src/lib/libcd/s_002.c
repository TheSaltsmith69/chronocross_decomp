#include "common.h"

typedef struct { u8 m, s, f, t; } Loc_hoPos;

#define BCD(x) ((x) / 10 * 16 + (x) % 10)
Loc_hoPos *CdIntToPos(s32 i, Loc_hoPos *p) {
    s32 s, m, f;

    i += 150;
    s = i / 75;
    f = i % 75;
    m = s / 60;
    s = s % 60;
    p->f = BCD(f);
    p->s = BCD(s);
    p->m = BCD(m);
    return p;
}

#define BTOI(b) (((b) >> 4) * 10 + ((b) & 0xF))
s32 CdPosToInt(u8 *p) {
    return (BTOI(p[0]) * 60 + BTOI(p[1])) * 75 + BTOI(p[2]) - 150;
}
