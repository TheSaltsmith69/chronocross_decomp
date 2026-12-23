#include "common.h"

extern void *D_80063F80;
extern void *D_80063F84;
extern void *D_80063F88;
void func_80017B78(void);
s32 func_8001851C();
void func_80017DE8(void);
void _padInitMtapSeq(void) {
    D_80063F80 = func_80017B78;
    D_80063F84 = func_8001851C;
    D_80063F88 = func_80017DE8;
}

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padseqm", func_80017B78);

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padseqm", func_80017DE8);

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padseqm", func_800181D0);

typedef struct Pd_h851C { u8 p[0xC]; struct Pd_h851C *wC, *w10; u8 p1[0x32]; u8 b46; u8 p47[0x9F]; u16 hE6; u8 pE8[8]; } Pd_h851C;

s32 func_8001851C(Pd_h851C *p) {
    s32 i;
    Pd_h851C *q;
    if (p->hE6 == 0) {
        return 1;
    }
    if (p->wC != 0) {
        if (p->b46 != 0xFF) {
            return 1;
        }
        q = p->w10->wC;
        for (i = 0; i < 4; i++, q++) {
            if (q->b46 != 0xFF && q->b46 != 0) {
                return 1;
            }
        }
        return 0;
    }
    i = 0;
    if (p->w10->b46 != 0xFF || p->b46 != 0xFF) {
        i = 1;
    }
    return i;
}
