#include "common.h"

typedef struct { u8 p[4]; u16 h4; u8 p1[2]; s16 h8, hA, hC, hE, h10, h12; } Ms_h5E04;
typedef struct { s32 w0, w4, w8; } Ch_h5E04;
extern Ch_h5E04 *D_800DDEE8_h5E04 asm("D_800DDEE8");
extern s32 *D_801C61B8_h5E04 asm("D_801C61B8");
extern s32 D_801C6154_h5E04 asm("D_801C6154");
extern s32 func_80048B44_h5E04(s32, s32) asm("func_80048B44");
extern void func_8004582C_h5E04(s32) asm("func_8004582C");
extern void func_80048E6C_h5E04(s32, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_80048E6C");
extern void func_80041C0C_h5E04(Ch_h5E04 *) asm("func_80041C0C");
extern void func_8003D504_h5E04(Ch_h5E04 *) asm("func_8003D504");
extern s32 func_80044924_h5E04(s32) asm("func_80044924");
extern void func_8003D070_h5E04(s32, Ch_h5E04 *) asm("func_8003D070");
extern void func_80045F14_h5E04(s32, Ch_h5E04 *, s32) asm("func_80045F14");
extern void func_80041AEC_h5E04(Ch_h5E04 *) asm("func_80041AEC");
extern void func_80042004_h5E04(Ch_h5E04 *) asm("func_80042004");
extern void func_80041FD4_h5E04(Ch_h5E04 *) asm("func_80041FD4");
extern void func_80042214_h5E04(Ch_h5E04 *) asm("func_80042214");
extern u32 func_8003DC64_h5E04(s32) asm("func_8003DC64");
extern void func_8003F884_h5E04(Ch_h5E04 *, s32) asm("func_8003F884");
extern void func_80041F94_h5E04(Ch_h5E04 *) asm("func_80041F94");
extern void func_80041EB4_h5E04(Ch_h5E04 *, s32) asm("func_80041EB4");
extern void func_801C60B4_h5E04(void) asm("func_801C60B4");
extern void func_801C60E8_h5E04(void) asm("func_801C60E8");
extern void func_801C60F0_h5E04(void) asm("func_801C60F0");
extern s32 func_8002CEB4_h5E04(s32, Ms_h5E04 *) asm("func_8002CEB4");
s32 func_801C5E04(s32 msg, Ms_h5E04 *a) {
    s32 res;
    s32 q;
    s32 *p;
    u32 n;
    Ch_h5E04 *c;

    switch (msg) {
    case 0x100:
        D_801C6154_h5E04 = func_80048B44_h5E04(0x20, 0);
        func_8004582C_h5E04(0xB);
        func_80048E6C_h5E04(a->h8 * 3 + 2, D_801C6154_h5E04, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 0x101:
        func_80041C0C_h5E04(D_800DDEE8_h5E04);
        func_8003D504_h5E04(D_800DDEE8_h5E04);
        p = (s32 *)D_800DDEE8_h5E04;
        D_801C61B8_h5E04 = p - 2;
        D_801C61B8_h5E04 = (s32 *)p[-2];
        func_8004582C_h5E04(0xB);
        func_8003D070_h5E04(func_80044924_h5E04(a->h8 * 3 + 3), D_800DDEE8_h5E04);
        func_80045F14_h5E04(a->h8 * 3 + 3, D_800DDEE8_h5E04, 0);
        break;
    case 0x102:
        func_80041AEC_h5E04(D_800DDEE8_h5E04);
        func_80042004_h5E04(D_800DDEE8_h5E04);
        func_80041FD4_h5E04(D_800DDEE8_h5E04);
        func_80042214_h5E04(D_800DDEE8_h5E04);
        q = (((D_801C61B8_h5E04[1] & 0x1FFFFF) << 2) | 0x80000000) + 8;
        n = func_8003DC64_h5E04(q);
        if (n > 0x10) {
            c = ((Ch_h5E04 *(*)(u32, s32))func_8003D070_h5E04)(n, q);
            func_8003F884_h5E04(c, 0xC);
            func_80041F94_h5E04(c);
            c->w4 = 0x6C6C6966;
            c->w8 = (c->w8 & ~0x3F) | 7 | 0x80;
            func_80041EB4_h5E04(c, 0);
            c->w8 = (c->w8 & ~0x3F00) | ((D_800DDEE8_h5E04->w8 & 0x3F) << 8);
        }
        if (D_801C6154_h5E04 != 0) {
            func_8003D504_h5E04((Ch_h5E04 *)D_801C6154_h5E04);
        }
        break;
    case 0:
        func_801C60B4_h5E04();
        break;
    case 1:
        func_801C60E8_h5E04();
        break;
    case 2:
        func_801C60F0_h5E04();
        res = func_8002CEB4_h5E04(2, a);
        break;
    default:
        res = func_8002CEB4_h5E04(msg, a);
        break;
    }
    return res;
}

s32 func_80029C68_b101(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b101() asm("func_8002E5B8");
extern s8 D_8006B43E_b101 asm("D_8006B43E");
extern s32 D_801C6158_b101 asm("D_801C6158");

void func_801C60B4(void) {
    D_8006B43E_b101 = 0;
    func_80029C68_b101(&D_801C6158_b101);
    func_8002E5B8_b101();
}

void func_801C60E8(void) {
}

s32 func_80029C94_b102(s32 *) asm("func_80029C94");
extern s8 D_8006B43E_b102 asm("D_8006B43E");
extern s32 D_801C6158_b102 asm("D_801C6158");

void func_801C60F0(void) {
    func_80029C94_b102(&D_801C6158_b102);
    D_8006B43E_b102 = 1;
}
