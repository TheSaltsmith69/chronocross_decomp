#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h5E04;
typedef struct { Kz_h5E04 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h5E04;
typedef struct { u16 h0, h2; void *w4; } Tk_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C5EFC_h5E04() asm("func_801C5EFC");
extern void func_801C5F3C_h5E04() asm("func_801C5F3C");
extern void func_801C6268_h5E04() asm("func_801C6268");
extern Ac_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C60CC_h5E04() asm("func_801C60CC");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    Ac_h5E04 *ac;
    Tk_h5E04 *t;

    switch (mode) {
    case 0x100:
        ac = func_800309D0_h5E04(0);
        t = func_8003C630_h5E04(8, func_801C60CC_h5E04);
        t->h0 = 0;
        t->h2 = a->u[2];
        t->w4 = ac;
        break;
    case 0x59:
        func_800309D0_h5E04(0)->m->h22 = 0;
        ret = func_8002CEB4_h5E04(0x59, a);
        break;
    case 0:
        func_801C5EFC_h5E04();
        break;
    case 1:
        func_801C5F3C_h5E04();
        break;
    case 2:
        func_801C6268_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

s32 func_80029C68_b148(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b148() asm("func_8002E5B8");
u8 **func_800309D0_b148(s32) asm("func_800309D0");
extern s32 D_801C62B4_b148 asm("D_801C62B4");

void func_801C5EFC(void) {
    func_80029C68_b148(&D_801C62B4_b148);
    func_8002E5B8_b148();
    *(s16 *)((u8 *)(*func_800309D0_b148(0)) + 0x146) = 8;
}

void func_801C5F3C(void) {
}

INCLUDE_ASM("asm/ov_eff_kamedes/nonmatchings/kamedes_801C5E04", func_801C5F44);

INCLUDE_ASM("asm/ov_eff_kamedes/nonmatchings/kamedes_801C5E04", func_801C60CC);

s32 func_80029C94_b149(s32 *, s32) asm("func_80029C94");
u8 *func_800309D0_b149(s32) asm("func_800309D0");
extern s32 D_801C62B4_b149 asm("D_801C62B4");

void func_801C6268(void) {
    u8 *temp_v0;

    temp_v0 = func_800309D0_b149(0);
    *(s32 *)(temp_v0 + 0x14) = (s32) (*(s32 *)(temp_v0 + 0x14) & ~2);
    func_80029C94_b149(&D_801C62B4_b149, -3);
}
