#include "common.h"

extern s32 (*D_80063F80_r)(u8 *) asm("D_80063F80");
extern s32 D_80063F38;
void func_80016AD8_r(u8 *, s32) asm("func_80016AD8");
void func_80015C24(u8 *p) {
    s32 r = D_80063F80_r(p);
    u8 *q = *(u8 **)(p + 0x3C);
    D_80063F38 = r;
    *q = 0;
    func_80016AD8_r(p, -2);
}

typedef struct { u8 p[0xC]; s32 wC; u8 p1[0x27]; u8 b37; } Pd_h5C6C;
typedef void (*F_63F98_h5C6C)(void);
typedef void (*F_63F94_h5C6C)(void);
typedef void (*F_63F80_h5C6C)(s32);
extern s32 D_80063FA8_h5C6C asm("D_80063FA8");
extern s32 D_80063FB8_h5C6C asm("D_80063FB8");
extern s32 D_80063FA4_h5C6C asm("D_80063FA4");
extern F_63F98_h5C6C D_80063F98_h5C6C asm("D_80063F98");
extern F_63F94_h5C6C D_80063F94_h5C6C asm("D_80063F94");
extern s32 D_80063F38_h5C6C asm("D_80063F38");
extern F_63F80_h5C6C D_80063F80_h5C6C asm("D_80063F80");
extern s32 func_80016CE8_h5C6C(Pd_h5C6C *, s32) asm("func_80016CE8");
s32 func_80015C6C(Pd_h5C6C *p) {
    if (D_80063FA8_h5C6C == D_80063FB8_h5C6C && D_80063FA4_h5C6C != 0) {
        D_80063F98_h5C6C();
        D_80063F94_h5C6C();
    }
    if (D_80063F38_h5C6C != 0) {
        D_80063F80_h5C6C(p->wC);
        D_80063F80_h5C6C(p->wC + 0xF0);
    }
    if (*(volatile u8 *)&p->b37 != 0) {
        return func_80016CE8_h5C6C(p, p->b37);
    }
    return func_80016CE8_h5C6C(p, 0x42);
}

extern s32 D_80063F38;
extern void (*D_80063F80_d)(u8 *) asm("D_80063F80");
extern s32 D_80063FB4_d asm("D_80063FB4");
extern s32 D_80063F30_d asm("D_80063F30");
s32 func_80016CE8_d(u8 *, s32) asm("func_80016CE8");
s32 func_80015D44(u8 *p) {
    s32 r;
    s32 t;
    if (D_80063F38 != 0) {
        D_80063F80_d(*(u8 **)(p + 0xC) + 0x1E0);
        D_80063F80_d(*(u8 **)(p + 0xC) + 0x2D0);
    }
    r = func_80016CE8_d(p, p[0x37] == 0 ? D_80063FB4_d : 0);
    if (r < 0) {
        return r;
    }
    t = (r & 0xF) * 2;
    D_80063F30_d = t;
    if (t == 0) {
        D_80063F30_d = 0x20;
    }
    return 0;
}

typedef struct { u8 p[0x37]; u8 b37; s32 w38; u8 *w3C; } Pd_h5DF0;
extern s32 D_80063FB4_h5DF0 asm("D_80063FB4");
extern s32 D_80063F3C_h5DF0 asm("D_80063F3C");
extern void (*D_80063F74_h5DF0)(Pd_h5DF0 *) asm("D_80063F74");
extern s32 (*D_80063F70_h5DF0)(Pd_h5DF0 *, s32) asm("D_80063F70");
extern s32 func_80016CE8_h5DF0(Pd_h5DF0 *, s32) asm("func_80016CE8");
s32 func_80015DF0(Pd_h5DF0 *p) {
    s32 r;
    D_80063F3C_h5DF0 = D_80063FB4_h5DF0 != 0 && *p->w3C >> 4 == 8 && p->b37 == 0;
    if (D_80063F3C_h5DF0 == 0) {
        D_80063F74_h5DF0(p);
    }
    r = func_80016CE8_h5DF0(p, D_80063F70_h5DF0(p, D_80063F3C_h5DF0) & 0xFF);
    return r == 0x5A || r == 0 || r < 0 ? r : -4;
}

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padif", func_80015EB4);
