#include "common.h"

INCLUDE_ASM("asm/ov_eff_golem/nonmatchings/golem_801C5E04", func_801C5E04);

s32 func_80029C68_b130(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b130() asm("func_8002E5B8");
extern s32 D_801C6184_b130 asm("D_801C6184");

void func_801C5FA8(void) {
    func_80029C68_b130(&D_801C6184_b130);
    func_8002E5B8_b130();
}

void func_801C5FD4(void) {
}

typedef struct { u8 pad[0xAE]; s16 xAE; } T6090_h5FDC;
typedef struct { s16 x0, x2, x4, x6; T6090_h5FDC **x8; } S6090_h5FDC;
extern s16 D_1F800010_h5FDC asm("D_1F800010");
extern void func_80033F20_h5FDC() asm("func_80033F20");
void func_801C5FDC(S6090_h5FDC *a0) {
    s16 dt = D_1F800010_h5FDC;
    T6090_h5FDC *q;
    s16 s;
    if (dt != 0) {
        q = *a0->x8;
        if (a0->x2 != 0) {
            s = a0->x4 + (a0->x6 - a0->x4) * a0->x0 / a0->x2;
        }
        a0->x0 += dt;
        if (a0->x2 < a0->x0) {
            s = a0->x6;
            func_80033F20_h5FDC(a0);
        }
        q->xAE = s;
    }
}

typedef struct { u8 pad[0xAE]; s16 xAE; } T6090_h6090;
typedef struct { s16 x0, x2, x4, x6; T6090_h6090 **x8; } S6090_h6090;
extern s16 D_1F800010_h6090 asm("D_1F800010");
extern void func_80033F20_h6090() asm("func_80033F20");
void func_801C6090(S6090_h6090 *a0) {
    s16 dt = D_1F800010_h6090;
    T6090_h6090 *q;
    s16 s;
    if (dt != 0) {
        q = *a0->x8;
        if (a0->x2 != 0) {
            s = a0->x4 + (a0->x6 - a0->x4) * a0->x0 / a0->x2;
        }
        a0->x0 += dt;
        if (a0->x2 < a0->x0) {
            s = a0->x6;
            func_80033F20_h6090(a0);
        }
        q->xAE = s;
    }
}

s32 func_80029C94_b131(s32 *) asm("func_80029C94");
extern s32 D_801C6184_b131 asm("D_801C6184");

void func_801C6144(void) {
    func_80029C94_b131(&D_801C6184_b131);
}
