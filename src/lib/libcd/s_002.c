#include "common.h"

typedef struct { u8 minute, second, sector, track; } CdlLOC;

#define BCD(x) ((x) / 10 * 16 + (x) % 10)
CdlLOC *CdIntToPos(s32 i, CdlLOC *p) {
    s32 s, m, f;

    i += 150;
    s = i / 75;
    f = i % 75;
    m = s / 60;
    s = s % 60;
    p->sector = BCD(f);
    p->second = BCD(s);
    p->minute = BCD(m);
    return p;
}

#define BTOI(b) (((b) >> 4) * 10 + ((b) & 0xF))
s32 CdPosToInt(CdlLOC *p) {
    return (BTOI(p->minute) * 60 + BTOI(p->second)) * 75 + BTOI(p->sector) - 150;
}
