#include "common.h"

typedef struct { u8 p[0x22]; s16 h22; } Mo_h5E04;
typedef struct { Mo_h5E04 *w0; } Ac_h5E04;
typedef struct { u8 p[4]; s16 h4, h6, h8; } Ev_h5E04;
extern Ac_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern void func_800962C4_h5E04(Mo_h5E04 *, s32, s32) asm("func_800962C4");
extern void func_800962E0_h5E04(Mo_h5E04 *, s32, s32) asm("func_800962E0");
extern void func_80096190_h5E04(Mo_h5E04 *, s32) asm("func_80096190");
extern void func_8009635C_h5E04(Mo_h5E04 *, s32, s32) asm("func_8009635C");
extern void func_801C602C_h5E04(void) asm("func_801C602C");
extern void func_801C60A4_h5E04(void) asm("func_801C60A4");
extern void func_801C60AC_h5E04(void) asm("func_801C60AC");
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
s32 func_801C5E04(s32 k, Ev_h5E04 *e) {
    s32 r;

    switch (k) {
    case 0x100: {
            Mo_h5E04 *m = func_800309D0_h5E04(0)->w0;

            func_800962C4_h5E04(m, 2, 1);
            func_800962C4_h5E04(m, 3, 1);
            func_800962C4_h5E04(m, 4, 1);
            func_800962C4_h5E04(m, 5, 1);
            func_800962E0_h5E04(m, 0, 1);
            func_800962E0_h5E04(m, 1, 1);
            func_800962E0_h5E04(m, 6, 1);
            func_800962E0_h5E04(m, 7, 1);
            func_80096190_h5E04(m, 0x200);
            break;
        }
    case 0x101: {
            Mo_h5E04 *m = func_800309D0_h5E04(0)->w0;

            func_8009635C_h5E04(m, e->h8, e->h4);
            m->h22 = 1;
            break;
        }
    case 0x102: {
            Mo_h5E04 *m = func_800309D0_h5E04(0)->w0;

            func_800962C4_h5E04(m, 2, 1);
            func_800962C4_h5E04(m, 3, 1);
            func_800962C4_h5E04(m, 4, 1);
            func_800962C4_h5E04(m, 5, 1);
            func_800962C4_h5E04(m, 0, 1);
            func_800962C4_h5E04(m, 1, 1);
            func_800962C4_h5E04(m, 6, 1);
            func_800962C4_h5E04(m, 7, 1);
            break;
        }
    case 0:
        func_801C602C_h5E04();
        break;
    case 1:
        func_801C60A4_h5E04();
        break;
    case 2:
        func_801C60AC_h5E04();
        r = func_8002CEB4_h5E04(2, e);
        break;
    default:
        r = func_8002CEB4_h5E04(k, e);
        break;
    }
    return r;
}

typedef struct { s32 x0; u8 pad[8]; s16 xC; u8 pad2[0xC]; u8 x1A; } S602C_h602C;
extern S602C_h602C *D_801C6178_h602C asm("D_801C6178");
extern u8 D_801C6104_h602C[] asm("D_801C6104");
extern S602C_h602C *func_8003099C_h602C() asm("func_8003099C");
extern void func_80029C68_h602C() asm("func_80029C68");
extern void func_8002E5B8_h602C() asm("func_8002E5B8");
extern void func_8009B0D8_h602C() asm("func_8009B0D8");
void func_801C602C(void) {
    s32 i;
    func_80029C68_h602C(D_801C6104_h602C);
    func_8002E5B8_h602C();
    i = 0;
    while ((D_801C6178_h602C = func_8003099C_h602C(i)) != 0) {
        i++;
        D_801C6178_h602C->xC = 0x80;
        func_8009B0D8_h602C(D_801C6178_h602C->x0, 0x80, D_801C6178_h602C->x1A);
    }
}

void func_801C60A4(void) {
}

s32 func_80029C94_b147(s32 *) asm("func_80029C94");
extern s32 D_801C6104_b147 asm("D_801C6104");

void func_801C60AC(void) {
    func_80029C94_b147(&D_801C6104_b147);
}
