#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
/* Effect entry: mode 0 and 1 run the start/end hooks; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C5F28();
        break;
    case 1:
        func_801C5F94();
        break;
    case 2:
        func_801C5F9C();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s32 p[4]; s32 v[4]; } Mv_h5E9C;
extern s16 D_1F800010_h5E9C asm("D_1F800010");
extern u8 D_1F800000_h5E9C asm("D_1F800000");
void func_80039038_h5E9C(Mv_h5E9C *) asm("func_80039038");
void func_801C5E9C(Mv_h5E9C *m) {
    s32 a = (m->v[0] << D_1F800000_h5E9C) * D_1F800010_h5E9C;
    s32 b = (m->v[1] << D_1F800000_h5E9C) * D_1F800010_h5E9C;
    s32 c = (m->v[2] << D_1F800000_h5E9C) * D_1F800010_h5E9C;

    m->p[0] -= a;
    m->p[1] -= b;
    m->p[2] -= c;
    func_80039038_h5E9C(m);
}

typedef struct { u8 pad[0x14]; s32 x14; } S5F28_h5F28;
extern u8 D_801C5FD8_h5F28[] asm("D_801C5FD8");
extern void func_80029C68_h5F28() asm("func_80029C68");
extern void func_8002E5B8_h5F28() asm("func_8002E5B8");
extern void func_801C5E9C_h5F28() asm("func_801C5E9C");
extern s32 func_80041F0C_h5F28() asm("func_80041F0C");
extern S5F28_h5F28 *func_80041F6C_h5F28() asm("func_80041F6C");
extern u16 *func_80030814_h5F28() asm("func_80030814");
void func_801C5F28(void) {
    u32 fp;
    u16 *r;
    func_80029C68_h5F28(D_801C5FD8_h5F28);
    func_8002E5B8_h5F28();
    fp = (u32)func_801C5E9C_h5F28;
    r = func_80030814_h5F28(func_80041F6C_h5F28(func_80041F0C_h5F28(0xA, 0x31))->x14, 0x48);
    if (r != 0) {
        r[2] = fp;
        r[3] = fp >> 16;
    }
}

void func_801C5F94(void) {
}

s32 func_80029C94_b142(s32 *) asm("func_80029C94");
extern s32 D_801C5FD8_b142 asm("D_801C5FD8");

void func_801C5F9C(void) {
    func_80029C94_b142(&D_801C5FD8_b142);
}
