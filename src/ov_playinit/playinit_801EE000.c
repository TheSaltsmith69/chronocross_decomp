#include "common.h"

typedef struct { u8 pad[0x2718]; u16 a[0x180]; u8 b[0x100]; } SE000_hE000;
extern SE000_hE000 *D_800E4184_hE000 asm("D_800E4184");
extern u8 D_801EE4F8_hE000[] asm("D_801EE4F8");
s32 func_801EE000(s32 a0) {
    s32 v = D_800E4184_hE000->a[a0];
    s32 i;
    if (D_800E4184_hE000->b[a0] == 0) {
        return -1;
    }
    for (i = 0; i < 11; i++) {
        if (D_801EE4F8_hE000[i] == v) {
            return -1;
        }
    }
    return v;
}

typedef struct { u8 pad[0x2B98]; u16 a[0xC0]; u8 b[0x100]; } SE05C_hE05C;
extern SE05C_hE05C *D_800E4184_hE05C asm("D_800E4184");
s32 func_801EE05C(s32 a0) {
    s32 v = D_800E4184_hE05C->a[a0];
    if (D_800E4184_hE05C->b[a0] == 0) {
        return -1;
    }
    if (v >= 0x7E) {
        return -1;
    }
    if ((u32)(v - 0x25) < 12) {
        return -1;
    }
    return v;
}

typedef struct { u8 b0, b1; u8 p[0x1E]; u16 h20, h22, h24[3]; u8 p1[3]; u8 b2D; u8 p2[0x12]; u16 h40[0x30]; u8 p3[0x10]; u32 wB0; u8 p4[0x18]; } Pl_hE0B0;
typedef struct { u8 b[16]; } It_hE0B0;
typedef struct { Pl_hE0B0 pl[44]; u16 h2310[0x3F]; u16 h238E; u8 p0[0x384]; u32 w2714; u8 p1[0x300]; u8 b2A18[0x300]; u8 b2D18[0xC0]; u32 w2DD8[2]; s32 w2DE0; u8 p2[4]; It_hE0B0 i2DE8[0x2C]; u8 p3[4]; u16 h30AC, h30AE; u8 p4[4]; u16 h30B4[0x160]; u8 p5[0x448]; u32 w37BC[2]; u16 h37C4, h37C6; u32 w37C8[2]; } Sv_hE0B0;
extern void func_801EE0B0_hE0B0(void) asm("func_801EE0B0");
extern Sv_hE0B0 D_8006EBC8_hE0B0 asm("D_8006EBC8");
extern Sv_hE0B0 *D_800E4184_hE0B0 asm("D_800E4184");
extern u8 D_800E39E1_hE0B0 asm("D_800E39E1");
extern s16 D_800E581E_hE0B0 asm("D_800E581E");
extern s32 func_801EE000_hE0B0(s32) asm("func_801EE000");
extern void func_800BB58C_hE0B0(s32, s32) asm("func_800BB58C");
extern s32 func_801EE05C_hE0B0(s32) asm("func_801EE05C");
extern void func_800BB3EC_hE0B0(s32, s32, s32) asm("func_800BB3EC");
extern void func_800197C0_hE0B0(u8) asm("func_800197C0");
extern void func_8003D504_hE0B0(Sv_hE0B0 *) asm("func_8003D504");
void func_801EE0B0_hE0B0(void) {
    u16 a[3];
    u16 b[0x30];
    s32 i, j;
    u16 f20, f22;
    u8 f1, f2D;
    It_hE0B0 *q;

    if (D_800E39E1_hE0B0 != 0) {
        for (i = 0; i < 44; i++) {
            f2D = D_8006EBC8_hE0B0.pl[i].b2D;
            f1 = D_8006EBC8_hE0B0.pl[i].b1;
            f20 = D_8006EBC8_hE0B0.pl[i].h20;
            f22 = D_8006EBC8_hE0B0.pl[i].h22;
            for (j = 0; j < 3; j++) {
                a[j] = D_8006EBC8_hE0B0.pl[i].h24[j];
            }
            for (j = 0; j < 0x30; j++) {
                b[j] = D_8006EBC8_hE0B0.pl[i].h40[j];
            }
            D_8006EBC8_hE0B0.pl[i] = *(Pl_hE0B0 *)(i * 0xCC + (s32)D_800E4184_hE0B0);
            D_8006EBC8_hE0B0.pl[i].wB0 &= ~0xFF;
            D_8006EBC8_hE0B0.pl[i].b2D = f2D;
            D_8006EBC8_hE0B0.pl[i].b1 = f1;
            D_8006EBC8_hE0B0.pl[i].h20 = f20;
            D_8006EBC8_hE0B0.pl[i].h22 = f22;
            for (j = 0; j < 3; j++) {
                D_8006EBC8_hE0B0.pl[i].h24[j] = a[j];
            }
            for (j = 0; j < 0x30; j++) {
                D_8006EBC8_hE0B0.pl[i].h40[j] = b[j];
            }
        }
        for (i = 0; i < 0x180; i++) {
            func_800BB58C_hE0B0(func_801EE000_hE0B0(i), D_800E4184_hE0B0->b2A18[i]);
        }
        for (i = 0; i < 0xC0; i++) {
            func_800BB3EC_hE0B0(func_801EE05C_hE0B0(i), D_800E4184_hE0B0->b2D18[i], 0);
        }
        D_8006EBC8_hE0B0.w37C8[0] = D_800E4184_hE0B0->w37C8[0] | D_800E4184_hE0B0->w2DD8[0] | D_800E4184_hE0B0->w37BC[0];
        D_8006EBC8_hE0B0.w37C8[1] = D_800E4184_hE0B0->w37C8[1] | D_800E4184_hE0B0->w2DD8[1] | D_800E4184_hE0B0->w37BC[1];
        D_8006EBC8_hE0B0.w2DE0 += D_800E4184_hE0B0->w2DE0;
        if (D_8006EBC8_hE0B0.w2DE0 > 9999999) {
            D_8006EBC8_hE0B0.w2DE0 = 9999999;
        }
        for (i = 0; i < 0x2C; i++) {
            if (i != 4 && i != 5 && i != 8 && i != 9 && i != 7 && i != 0x10 && i != 0x11 && i != 0x16 && i != 0x2A && !((D_8006EBC8_hE0B0.w2DD8[i >> 5] | D_8006EBC8_hE0B0.w37BC[i >> 5]) & (1 << (i & 0x1F)))) {
                q = &D_8006EBC8_hE0B0.i2DE8[i];
                *q = ((Sv_hE0B0 *)(i * 16 + (s32)D_800E4184_hE0B0))->i2DE8[0];
            }
        }
        for (i = 0; i < 0x160; i++) {
            D_8006EBC8_hE0B0.h30B4[i] = D_800E4184_hE0B0->h30B4[i];
        }
        D_8006EBC8_hE0B0.h30AC = D_800E4184_hE0B0->h30AC;
        D_8006EBC8_hE0B0.h30AE = D_800E4184_hE0B0->h30AE;
        func_800197C0_hE0B0(1);
        D_8006EBC8_hE0B0.h37C4 |= D_800E4184_hE0B0->h37C4;
        for (i = 0; i < 0x10; i++) {
            D_8006EBC8_hE0B0.h2310[i + 0x1F0] |= D_800E4184_hE0B0->h2310[i + 0x1F0];
        }
        D_800E581E_hE0B0 = 2;
        D_8006EBC8_hE0B0.h238E = 2;
        func_8003D504_hE0B0(D_800E4184_hE0B0);
        D_8006EBC8_hE0B0.w2714 |= 0x30000000;
    }
    D_800E39E1_hE0B0 = 0;
}
