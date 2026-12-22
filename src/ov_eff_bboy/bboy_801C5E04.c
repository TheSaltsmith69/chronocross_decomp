#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h5E04;
typedef struct { Kz_h5E04 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h5E04;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_h5E04;
typedef struct { s16 vx, vy, vz, pad; } SV_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C5FDC_h5E04() asm("func_801C5FDC");
extern void func_801C604C_h5E04() asm("func_801C604C");
extern void func_801C6054_h5E04() asm("func_801C6054");
extern Ac_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern void func_80031AC0_h5E04(MTX_h5E04 *, s32, s32) asm("func_80031AC0");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    MTX_h5E04 t, m;
    SV_h5E04 rot, pos;
    Ac_h5E04 *ac;
    s32 i;

    switch (mode) {
    case 0x100:
        func_80031AC0_h5E04(&m, 3, 0);
        func_80031AC0_h5E04(&t, 4, 0);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        pos.vx = t.t[0];
        pos.vy = t.t[1];
        pos.vz = t.t[2];
        i = 0;
        while ((ac = func_800309D0_h5E04(i++)) != 0) {
            Kz_h5E04 *k = ac->m;

                k->hA6 = 0xC00;
            k->x84 = ac->h4 << 12;
            k->y84 = ac->h6 << 12;
            k->z84 = ac->h8 << 12;
        }
        break;
    case 0:
        func_801C5FDC_h5E04();
        break;
    case 1:
        func_801C604C_h5E04();
        break;
    case 2:
        func_801C6054_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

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

typedef struct { u8 p[0x14]; void *w14; } Ow_h5FDC;
extern char D_801C6090_h5FDC[] asm("D_801C6090");
extern void func_80029C68_h5FDC(char *) asm("func_80029C68");
extern void func_8002E5B8_h5FDC() asm("func_8002E5B8");
extern s32 func_80041F0C_h5FDC(s32, u32) asm("func_80041F0C");
extern Ow_h5FDC *func_80041F6C_h5FDC(s32) asm("func_80041F6C");
extern u16 *func_80030814_h5FDC(void *, s32) asm("func_80030814");
extern void func_801C5F44_h5FDC() asm("func_801C5F44");
void func_801C5FDC(void) {
    u32 f;
    u16 *p;

    func_80029C68_h5FDC(D_801C6090_h5FDC);
    func_8002E5B8_h5FDC();
    f = (u32)func_801C5F44_h5FDC;
    p = func_80030814_h5FDC(func_80041F6C_h5FDC(func_80041F0C_h5FDC(10, 0x79617762))->w14, 0x48);
    if (p != 0) {
        p[2] = f;
        p[3] = f >> 16;
    }
}

void func_801C604C(void) {
}

s32 func_80029C94_b100(s32 *) asm("func_80029C94");
extern s32 D_801C6090_b100 asm("D_801C6090");

void func_801C6054(void) {
    func_80029C94_b100(&D_801C6090_b100);
}
