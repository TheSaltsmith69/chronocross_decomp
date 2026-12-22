#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C5F30_h5E04() asm("func_801C5F30");
extern void func_801C6014_h5E04() asm("func_801C6014");
extern void func_801C5FC0_h5E04() asm("func_801C5FC0");
extern s32 func_8004208C_h5E04(s32, s32, s32) asm("func_8004208C");
extern void *func_80041F6C_h5E04(s32) asm("func_80041F6C");
extern void func_801C60E4_h5E04(void *) asm("func_801C60E4");
extern void *D_801C61D4_h5E04 asm("D_801C61D4");
extern void func_80041C0C_h5E04(void *) asm("func_80041C0C");
extern void func_8003D504_h5E04(void *) asm("func_8003D504");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    s32 e;

    switch (mode) {
    case 0x6A:
        if (D_801C61D4_h5E04 != 0) {
            func_80041C0C_h5E04(D_801C61D4_h5E04);
            func_8003D504_h5E04(D_801C61D4_h5E04);
            D_801C61D4_h5E04 = 0;
        }
        ret = func_8002CEB4_h5E04(0x6A, a);
        break;
    case 0x100:
        if (a->w[2] != 0) {
            s32 k = a->w[2];

            e = 0;
            while ((e = func_8004208C_h5E04(e, 0xA, k)) != 0) {
                func_801C60E4_h5E04(func_80041F6C_h5E04(e));
            }
        }
        break;
    case 0:
        func_801C5F30_h5E04();
        break;
    case 1:
        func_801C6014_h5E04();
        break;
    case 2:
        func_801C5FC0_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

s32 func_80029C68_b114(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b114() asm("func_8002E5B8");
s32 func_80033974_b114(s32, s32) asm("func_80033974");
s32 func_80041AEC_b114(s32) asm("func_80041AEC");
s32 func_80041F0C_b114(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b114(s32) asm("func_80041F6C");
s32 func_80041FD4_b114(s32) asm("func_80041FD4");
s32 func_80042004_b114(s32) asm("func_80042004");
s32 func_80042214_b114(s32) asm("func_80042214");
extern s32 D_801C61D4_b114 asm("D_801C61D4");
extern s32 D_801C61D8_b114 asm("D_801C61D8");

void func_801C5F30(void) {
    s32 temp_v0;
    s32 temp_v0_2;

    func_80029C68_b114(&D_801C61D8_b114);
    func_8002E5B8_b114();
    temp_v0 = func_80041F0C_b114(0x25, 0x65726874);
    if (temp_v0 != 0) {
        temp_v0_2 = func_80033974_b114(func_80041F6C_b114(temp_v0), 0);
        D_801C61D4_b114 = temp_v0_2;
        func_80041AEC_b114(temp_v0_2);
        func_80042004_b114(D_801C61D4_b114);
        func_80041FD4_b114(D_801C61D4_b114);
        func_80042214_b114(D_801C61D4_b114);
    }
}

s32 func_80029C94_b115(s32 *) asm("func_80029C94");
s32 func_8003D504_b115(s32) asm("func_8003D504");
s32 func_80041C0C_b115(s32) asm("func_80041C0C");
extern s32 D_801C61D4_b115 asm("D_801C61D4");
extern s32 D_801C61D8_b115 asm("D_801C61D8");

void func_801C5FC0(void) {
    func_80029C94_b115(&D_801C61D8_b115);
    if (D_801C61D4_b115 != 0) {
        func_80041C0C_b115(D_801C61D4_b115);
        func_8003D504_b115(D_801C61D4_b115);
        D_801C61D4_b115 = 0;
    }
}

void func_801C6014(void) {
}

typedef struct { u8 pad[4]; s32 x4, x8, xC; u8 pad2[0x6C]; s16 x7C; } T601C_h601C;
typedef struct { s32 x0, x4, x8, xC; } S601C_h601C;
extern s32 *D_1F800008_h601C asm("D_1F800008");
extern void func_80043B30_h601C() asm("D_80043B30");
extern void func_8003BEC4_h601C() asm("func_8003BEC4");
extern void func_8003C22C_h601C() asm("func_8003C22C");
void func_801C601C(s32 a0) {
    S601C_h601C *e;
    T601C_h601C *q;
    func_8003BEC4_h601C(a0, 1);
retry:
    e = (S601C_h601C *)(D_1F800008_h601C + 1);
    while (*(u16 *)e != 0) {
        if (e->x0 < 0 && e->x4 == (s32)func_80043B30_h601C) {
            q = (T601C_h601C *)((u8 *)e + 0xC);
            if (q->xC == a0 && q->x7C != 0) {
                q->x7C = 1;
                e->xC = 0;
                q->x4 = 0;
                q->x8 = 0;
                func_8003C22C_h601C(q);
                goto retry;
            }
        }
        e = (S601C_h601C *)(*(u16 *)e * 4 + (s32)D_1F800008_h601C);
    }
}

s32 func_8003BEC4_b0(s32, s32) asm("func_8003BEC4");
extern s32 D_80043B30_b0 asm("D_80043B30");
extern u8 *D_1F800008_b0 asm("D_1F800008");
typedef struct { u32 next : 16; u32 prev : 15; u32 used : 1; void *func; s32 pad8; u8 obj[1]; } Blk_l;
void func_801C60E4(s32 arg0) { Blk_l *b; u8 *o; u8 *base; func_8003BEC4_b0(arg0, 1); base = D_1F800008_b0; b = (Blk_l *)(base + 4); if (b->next != 0) { void *fn = &D_80043B30_b0; s16 one = 1; s32 bit = 0x40000; u32 base2 = (u32)base; do { if (b->used) { o = b->obj; if (b->func == fn && *(s32 *)(o + 0xC) == arg0 && *(s16 *)(o + 0x7C) != 0) { *(s16 *)(o + 0x7C) = one; *(s32 *)(o + 0x88) |= bit; } } b = (Blk_l *)(b->next * 4 + base2); } while (b->next != 0); } }
