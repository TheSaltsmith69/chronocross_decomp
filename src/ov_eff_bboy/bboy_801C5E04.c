#include "common.h"

INCLUDE_ASM("asm/ov_eff_bboy/nonmatchings/bboy_801C5E04", func_801C5E04);

typedef struct { u8 pad[0x84]; s32 x, y, z; } S5F44_h5F44;
typedef struct { u8 pad[0x14]; s32 x14; } T5F44_h5F44;
typedef struct { s32 x, y, z; T5F44_h5F44 *p; } A5F44_h5F44;
extern u8 *func_80030814_h5F44() asm("func_80030814");
extern S5F44_h5F44 *func_80031AC0_h5F44() asm("func_80031AC0");
extern void func_800961A4_h5F44() asm("func_800961A4");
void func_801C5F44(A5F44_h5F44 *a0) {
    u8 buf[0x20];
    S5F44_h5F44 *q;
    u8 *p = func_80030814_h5F44(a0->p->x14, 0x39);
    if (p != 0) {
        q = func_80031AC0_h5F44(buf, p[2], p[3]);
        if (q != 0) {
            func_800961A4_h5F44(q, 1);
            q->x = a0->x >> 4;
            q->y = a0->y >> 4;
            q->z = a0->z >> 4;
        }
    }
}

INCLUDE_ASM("asm/ov_eff_bboy/nonmatchings/bboy_801C5E04", func_801C5FDC);

void func_801C604C(void) {
}

s32 func_80029C94_b100(s32 *) asm("func_80029C94");
extern s32 D_801C6090_b100 asm("D_801C6090");

void func_801C6054(void) {
    func_80029C94_b100(&D_801C6090_b100);
}
