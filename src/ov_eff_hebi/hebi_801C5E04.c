#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C5F0C_h5E04() asm("func_801C5F0C");
extern void func_801C5F7C_h5E04() asm("func_801C5F7C");
extern void func_801C616C_h5E04() asm("func_801C616C");
extern s32 func_8004208C_h5E04(s32, s32, s32) asm("func_8004208C");
extern void *func_80041F6C_h5E04(s32) asm("func_80041F6C");
extern void func_801C60A4_h5E04(void *) asm("func_801C60A4");
extern void func_8002C130_h5E04() asm("func_8002C130");
extern void func_800BA24C_h5E04() asm("func_800BA24C");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    s32 e;

    switch (mode) {
    case 0x101:
        func_8002C130_h5E04();
        func_800BA24C_h5E04();
        break;
    case 0x100:
        if (a->w[2] != 0) {
            s32 k = a->w[2];

            e = 0;
            while ((e = func_8004208C_h5E04(e, 0xA, k)) != 0) {
                func_801C60A4_h5E04(func_80041F6C_h5E04(e));
            }
        }
        break;
    case 0:
        func_801C5F0C_h5E04();
        break;
    case 1:
        func_801C5F7C_h5E04();
        break;
    case 2:
        func_801C616C_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

s32 func_80029C68_b132(s32 *) asm("func_80029C68");
s32 func_8002A228_b132(s32) asm("func_8002A228");
s32 func_8003D8F4_b132(s32, s32, s32) asm("func_8003D8F4");
s32 func_80044924_b132(s32) asm("func_80044924");
s32 func_8004582C_b132(s32) asm("func_8004582C");
s32 func_80045F14_b132(s32, s32, s32) asm("func_80045F14");
s32 func_800BA164_b132(s32) asm("func_800BA164");
extern s32 D_801C61C4_b132 asm("D_801C61C4");
extern s32 D_801C61C8_b132 asm("D_801C61C8");

void func_801C5F0C(void) {
    s32 temp_v0;

    func_800BA164_b132(1);
    func_8004582C_b132(0xB);
    temp_v0 = func_8003D8F4_b132(func_80044924_b132(8), 1, 1);
    D_801C61C4_b132 = temp_v0;
    func_80045F14_b132(8, temp_v0, 0);
    func_80029C68_b132(&D_801C61C8_b132);
    func_8002A228_b132(0x74696E69);
}

s32 func_8002E5B8_b133() asm("func_8002E5B8");
s32 func_8003D504_b133(s32) asm("func_8003D504");
s32 func_80044DD4_b133() asm("func_80044DD4");
s32 func_8004AC00_b133(s32, s32) asm("func_8004AC00");
extern s32 D_801C61C4_b133 asm("D_801C61C4");

void func_801C5F7C(void) {
    if ((D_801C61C4_b133 != 0) && (func_80044DD4_b133() == 0)) {
        func_8004AC00_b133(D_801C61C4_b133, 1);
        func_8002E5B8_b133();
        func_8003D504_b133(D_801C61C4_b133);
        D_801C61C4_b133 = 0;
    }
}

typedef struct { u8 pad[4]; s32 x4, x8, xC; u8 pad2[0x6C]; s16 x7C; } T601C_h601C_h5FDC;
typedef struct { s32 x0, x4, x8, xC; } S601C_h601C_h5FDC;
extern s32 *D_1F800008_h5FDC asm("D_1F800008");
extern void func_80043B30_h5FDC() asm("D_80043B30");
extern void func_8003BEC4_h5FDC() asm("func_8003BEC4");
extern void func_8003C22C_h5FDC() asm("func_8003C22C");
void func_801C5FDC(s32 a0) {
    S601C_h601C_h5FDC *e;
    T601C_h601C_h5FDC *q;
    func_8003BEC4_h5FDC(a0, 1);
retry:
    e = (S601C_h601C_h5FDC *)(D_1F800008_h5FDC + 1);
    while (*(u16 *)e != 0) {
        if (e->x0 < 0 && e->x4 == (s32)func_80043B30_h5FDC) {
            q = (T601C_h601C_h5FDC *)((u8 *)e + 0xC);
            if (q->xC == a0 && q->x7C != 0) {
                q->x7C = 1;
                e->xC = 0;
                q->x4 = 0;
                q->x8 = 0;
                func_8003C22C_h5FDC(q);
                goto retry;
            }
        }
        e = (S601C_h601C_h5FDC *)(*(u16 *)e * 4 + (s32)D_1F800008_h5FDC);
    }
}

s32 func_8003BEC4_b0(s32, s32) asm("func_8003BEC4");
extern s32 D_80043B30_b0 asm("D_80043B30");
extern u8 *D_1F800008_b0 asm("D_1F800008");
typedef struct { u32 next : 16; u32 prev : 15; u32 used : 1; void *func; s32 pad8; u8 obj[1]; } Blk_l;
void func_801C60A4(s32 arg0) { Blk_l *b; u8 *o; u8 *base; func_8003BEC4_b0(arg0, 1); base = D_1F800008_b0; b = (Blk_l *)(base + 4); if (b->next != 0) { void *fn = &D_80043B30_b0; s16 one = 1; s32 bit = 0x40000; u32 base2 = (u32)base; do { if (b->used) { o = b->obj; if (b->func == fn && *(s32 *)(o + 0xC) == arg0 && *(s16 *)(o + 0x7C) != 0) { *(s16 *)(o + 0x7C) = one; *(s32 *)(o + 0x88) |= bit; } } b = (Blk_l *)(b->next * 4 + base2); } while (b->next != 0); } }

s32 func_80029C94_b134(s32 *) asm("func_80029C94");
extern s32 D_801C61C8_b134 asm("D_801C61C8");

void func_801C616C(void) {
    func_80029C94_b134(&D_801C61C8_b134);
}
