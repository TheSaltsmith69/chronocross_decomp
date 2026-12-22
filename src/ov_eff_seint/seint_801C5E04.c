#include "common.h"

typedef struct { s32 w0[4]; s16 h10, h12; s32 w14; s32 w18[6]; } Bl_h5E04;
extern s32 D_801C64EC_h5E04 asm("D_801C64EC");
extern s32 D_801C64E8_h5E04 asm("D_801C64E8");
extern Bl_h5E04 D_801C683C_h5E04[] asm("D_801C683C");
extern Bl_h5E04 D_801C6B3C_h5E04[] asm("D_801C6B3C");
extern void func_801C60FC_h5E04(void) asm("func_801C60FC");
extern void func_801C6438_h5E04(void) asm("func_801C6438");
extern void func_801C6440_h5E04(void) asm("func_801C6440");
extern s32 func_8002CEB4_h5E04(s32, s32) asm("func_8002CEB4");
s32 func_801C5E04(s32 m, s32 e) {
    s32 r, i;

    switch (m) {
    case 0x100:
        D_801C64E8_h5E04 = 0;
        for (i = 0; i != D_801C64EC_h5E04; i++) {
            if (D_801C6B3C_h5E04[i].h10 == 3 && !(D_801C6B3C_h5E04[i].w14 & 1)) {
                D_801C683C_h5E04[D_801C64E8_h5E04] = D_801C6B3C_h5E04[i];
                D_801C64E8_h5E04++;
            }
        }
        break;
    case 0x101:
        D_801C64E8_h5E04 = 0;
        for (i = 0; i != D_801C64EC_h5E04; i++) {
            if (D_801C6B3C_h5E04[i].h10 != 3) {
                D_801C683C_h5E04[D_801C64E8_h5E04] = D_801C6B3C_h5E04[i];
                D_801C64E8_h5E04++;
            }
        }
        break;
    case 0:
        func_801C60FC_h5E04();
        break;
    case 1:
        func_801C6438_h5E04();
        break;
    case 2:
        func_801C6440_h5E04();
        r = func_8002CEB4_h5E04(2, e);
        break;
    default:
        r = func_8002CEB4_h5E04(m, e);
        break;
    }
    return r;
}

u8 *func_800A9E48_b11() asm("func_800A9E48");
extern s8 D_8006B479_b11 asm("D_8006B479");
extern s32 D_801C64E4_b11 asm("D_801C64E4");
extern u8 D_801C653C_b11[] asm("D_801C653C");
u8 *func_801C6024(s32 arg0)
{
  D_8006B479_b11 = 1;
  if (arg0 < 0)
  {
    return func_800A9E48_b11();
  }
  if (arg0 >= D_801C64E4_b11) {
        return 0;
    }
return (arg0 * 0x30) + (D_801C653C_b11);
}

u8 *func_800A9E24_b12() asm("func_800A9E24");
extern s8 D_8006B479_b12 asm("D_8006B479");
extern s32 D_801C64E8_b12 asm("D_801C64E8");
extern u8 D_801C683C_b12[] asm("D_801C683C");
u8 *func_801C6090(s32 arg0)
{
  D_8006B479_b12 = 1;
  if (arg0 < 0)
  {
    return func_800A9E24_b12();
  }
  if (arg0 >= D_801C64E8_b12) {
        return 0;
    }
return (arg0 * 0x30) + (D_801C683C_b12);
}

typedef struct { u8 p[0x18]; u16 h18; u8 p1[2]; s32 w1C[5]; } Ac_h60FC;
extern void func_801C60FC_h60FC(void) asm("func_801C60FC");
extern Ac_h60FC *func_8003099C_h60FC(s32) asm("func_8003099C");
extern s32 func_80041F0C_h60FC(s32, s32) asm("func_80041F0C");
extern s32 func_80041F6C_h60FC(s32) asm("func_80041F6C");
extern s32 func_80033974_h60FC(s32, s32) asm("func_80033974");
extern void func_80041AEC_h60FC(s32) asm("func_80041AEC");
extern void func_80042004_h60FC(s32) asm("func_80042004");
extern void func_80041FD4_h60FC(s32) asm("func_80041FD4");
extern void func_80042214_h60FC(s32) asm("func_80042214");
extern Ac_h60FC *func_800309D0_h60FC(s32) asm("func_800309D0");
extern void func_800308F8_h60FC(void *) asm("func_800308F8");
extern void func_80030904_h60FC(void *) asm("func_80030904");
extern void func_80099100_h60FC(s32, s32, s32) asm("func_80099100");
extern void func_800992F8_h60FC(s32, s32) asm("func_800992F8");
extern void func_80029C68_h60FC(void *) asm("func_80029C68");
extern void func_8002E5B8_h60FC(void) asm("func_8002E5B8");
extern void func_801C6090_h60FC() asm("func_801C6090");
extern void func_801C6024_h60FC() asm("func_801C6024");
extern s32 D_801C64F0_h60FC asm("D_801C64F0");
extern s32 D_801C64EC_h60FC asm("D_801C64EC");
extern s32 D_801C64E8_h60FC asm("D_801C64E8");
extern Ac_h60FC D_801C6B3C_h60FC[] asm("D_801C6B3C");
extern Ac_h60FC D_801C683C_h60FC[] asm("D_801C683C");
extern s32 D_8006B1F8_h60FC asm("D_8006B1F8");
extern s32 D_8006B1FC_h60FC asm("D_8006B1FC");
extern s32 D_801C6E44_h60FC asm("D_801C6E44");
extern s32 D_801C6E40_h60FC asm("D_801C6E40");
extern s32 D_801C6E3C_h60FC asm("D_801C6E3C");
extern u8 D_801C64F4_h60FC[] asm("D_801C64F4");
void func_801C60FC_h60FC(void) {
    Ac_h60FC *m, *p;
    s32 t, u;

    m = func_8003099C_h60FC(0);
    t = func_80041F0C_h60FC(0x25, 0x706D6F63);
    if (t) {
        D_801C64F0_h60FC = func_80033974_h60FC(func_80041F6C_h60FC(t), 0);
        func_80041AEC_h60FC(D_801C64F0_h60FC);
        func_80042004_h60FC(D_801C64F0_h60FC);
        func_80041FD4_h60FC(D_801C64F0_h60FC);
        func_80042214_h60FC(D_801C64F0_h60FC);
    }
    D_801C64EC_h60FC = 0;
    D_801C64E8_h60FC = 0;
    D_801C6E44_h60FC = D_8006B1F8_h60FC;
    D_801C6E40_h60FC = D_8006B1FC_h60FC;
    while ((p = func_800309D0_h60FC(D_801C64EC_h60FC)) != 0) {
        D_801C6B3C_h60FC[D_801C64EC_h60FC] = *p;
        D_801C64EC_h60FC++;
        if (func_8003099C_h60FC(0)->h18 & 0x8000) {
            if (!(p->h18 & 0x8000)) {
                D_801C683C_h60FC[D_801C64E8_h60FC] = *m;
                D_801C64E8_h60FC++;
            }
        } else if (p->h18 & 0x8000) {
            D_801C683C_h60FC[D_801C64E8_h60FC] = *m;
            D_801C64E8_h60FC++;
        }
    }
    if (D_801C64E8_h60FC == 0) {
        D_801C683C_h60FC[0] = *m;
        D_801C64E8_h60FC++;
    }
    func_800308F8_h60FC(func_801C6090_h60FC);
    func_80030904_h60FC(func_801C6024_h60FC);
    u = func_80041F6C_h60FC(func_80041F0C_h60FC(0x14, 0x37396565));
    func_80099100_h60FC(u, func_80041F6C_h60FC(func_80041F0C_h60FC(2, 0x69726179)), 0);
    func_800992F8_h60FC(u, 0);
    D_801C6E3C_h60FC = u;
    func_80029C68_h60FC(D_801C64F4_h60FC);
    func_8002E5B8_h60FC();
}

void func_801C6438(void) {
}

s32 func_80029C94_b194(s32 *) asm("func_80029C94");
s32 func_800308F8_b194(s32) asm("func_800308F8");
s32 func_80030904_b194(s32) asm("func_80030904");
s32 func_8003D504_b194(s32) asm("func_8003D504");
s32 func_80041C0C_b194(s32) asm("func_80041C0C");
s32 func_800994B4_b194(s32) asm("func_800994B4");
extern s32 D_801C64F0_b194 asm("D_801C64F0");
extern s32 D_801C64F4_b194 asm("D_801C64F4");
extern s32 D_801C6E3C_b194 asm("D_801C6E3C");
extern s32 D_801C6E40_b194 asm("D_801C6E40");
extern s32 D_801C6E44_b194 asm("D_801C6E44");

void func_801C6440(void) {
    func_80029C94_b194(&D_801C64F4_b194);
    func_800994B4_b194(D_801C6E3C_b194);
    func_800308F8_b194(D_801C6E44_b194);
    func_80030904_b194(D_801C6E40_b194);
    if (D_801C64F0_b194 != 0) {
        func_80041C0C_b194(D_801C64F0_b194);
        func_8003D504_b194(D_801C64F0_b194);
        D_801C64F0_b194 = 0;
    }
}
