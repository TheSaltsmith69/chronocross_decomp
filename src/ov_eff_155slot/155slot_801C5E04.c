#include "common.h"

s32 func_8002CEB4_e_b0(s32, s32) asm("func_8002CEB4");
void func_801C62A0_e_b0(void) asm("func_801C62A0");
void func_801C6368_e_b0(void) asm("func_801C6368");
void func_801C6448_e_b0(void) asm("func_801C6448");
void func_8003B660_e_b0(s32) asm("func_8003B660");
void func_8003AFE4_e_b0(s32) asm("func_8003AFE4");
extern u8 D_801C64E8_b0 asm("D_801C64E8");

/* Effect entry: mode 0/1/2 run hooks, 0x100 sets the flag, 0x101 releases the "dr@0".."dr@2" and
 * "dra0".."dra2" resources; anything else goes to the default handler. */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0x101:
        func_8003B660_e_b0(0x30407264);
        func_8003B660_e_b0(0x31407264);
        func_8003B660_e_b0(0x32407264);
        func_8003AFE4_e_b0(0x30617264);
        func_8003AFE4_e_b0(0x31617264);
        func_8003AFE4_e_b0(0x32617264);
        break;
    case 0x100:
        D_801C64E8_b0 = 1;
        break;
    case 0:
        func_801C62A0_e_b0();
        break;
    case 1:
        func_801C6368_e_b0();
        break;
    case 2:
        func_801C6448_e_b0();
        ret = func_8002CEB4_e_b0(2, arg1);
        break;
    default:
        ret = func_8002CEB4_e_b0(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s16 x, y, w, h; } Rc_h5F04;
typedef struct { s16 h0, h2; u8 p[8]; u8 *wC; s32 w10; Rc_h5F04 r; } Sl_h5F04;
extern u8 D_801C65C0_h5F04[] asm("D_801C65C0");
extern Rc_h5F04 D_801C64EC_h5F04[] asm("D_801C64EC");
extern u8 *D_1F800014_h5F04 asm("D_1F800014");
extern void SetDrawMove_h5F04(void *, Rc_h5F04 *, s32, s32) asm("SetDrawMove");
extern u8 *D_8007EE0C_h5F04 asm("D_8007EE0C");
extern void AddPrim_h5F04(void *, void *) asm("AddPrim");
void func_801C5F04(Sl_h5F04 *s, s32 z) {
    u8 *nw;
    s16 y;
    s32 unused[2];
    Rc_h5F04 a, b;
    u8 *p;
    s32 c;
    s16 k = s->h2 / 64;

    k %= 21;
    c = s->wC[k];
    D_801C65C0_h5F04[s->w10] = c;
    a = D_801C64EC_h5F04[c];
    a.h = 1;
    a.y += s->h2 % 64;
    p = D_1F800014_h5F04;
    D_1F800014_h5F04 = p + 0x18;
    SetDrawMove_h5F04(p, &a, s->r.x, s->r.y + 0xBF);
    AddPrim_h5F04(D_8007EE0C_h5F04 - (z * 4 - 0x4000) - 0x400, p);
    b = s->r;
    nw = D_1F800014_h5F04;
    D_1F800014_h5F04 = nw + 0x18;
    b.h--;
    y = b.y + 1;
    b.y = y;
    SetDrawMove_h5F04(nw, &b, b.x, y - 1);
    AddPrim_h5F04(D_8007EE0C_h5F04 - (z * 4 - 0x4000) - 0x400, nw);
    s->h2++;
}

typedef struct { u16 x0; s32 x4; u32 x8; } S60E8_h60E8;
extern s16 D_1F800010_h60E8 asm("D_1F800010");
extern void func_801C5F04_h60E8() asm("func_801C5F04");
void func_801C60E8(S60E8_h60E8 *a0) {
    s32 k;
    u32 v = a0->x8;
    u16 o = v >> 16;
    a0->x0++;
    v += a0->x4 * D_1F800010_h60E8;
    a0->x8 = v;
    for (k = 0; o != a0->x8 >> 16; o++, k++) {
        func_801C5F04_h60E8(a0, k);
    }
}

typedef struct { u16 h0; s16 h2; u32 w4; u32 w8; } Tk_h6178;
extern s16 D_1F800010_h6178 asm("D_1F800010");
extern void func_801C5F04_h6178(Tk_h6178 *, s32) asm("func_801C5F04");
extern void func_80033F20_h6178(Tk_h6178 *) asm("func_80033F20");
/* Slot reel: slow down, step the symbols and stop on one. */
void func_801C6178(Tk_h6178 *t) {
    u16 i;
    u32 n;

    t->h0++;
    t->w4 -= D_1F800010_h6178 * 0x600;
    if (t->w4 <= 0xFFFF) {
        t->w4 = 0x10000;
    }
    i = t->w8 >> 16;
    t->w8 += t->w4 * D_1F800010_h6178;
    n = 0;
    while (i != (t->w8 >> 16)) {
        func_801C5F04_h6178(t, n);
        i++;
        n++;
    }
    n = (s16)(t->h2 % 64);
    if ((n > 0x40 - D_1F800010_h6178 || n < D_1F800010_h6178) && t->w4 == 0x10000) {
        func_80033F20_h6178(t);
    }
}

typedef struct { s16 x0, x2; s32 x4, x8, xC, x10; s16 x14, x16, x18, x1A; } S62A0_h62A0;
extern S62A0_h62A0 *func_8003C630_h62A0() asm("func_8003C630");
extern u8 D_801C6578_h62A0[] asm("D_801C6578");
extern s32 D_801C656C_h62A0[] asm("D_801C656C");
extern s32 D_801C64E4_h62A0 asm("D_801C64E4");
extern void func_801C60E8_h62A0() asm("func_801C60E8");
extern void func_80029C68_h62A0() asm("func_80029C68");
extern void func_8002B41C_h62A0() asm("func_8002B41C");
extern void func_8002A228_h62A0() asm("func_8002A228");
void func_801C62A0(void) {
    s32 i;
    S62A0_h62A0 *p;
    func_80029C68_h62A0(D_801C6578_h62A0);
    func_8002B41C_h62A0();
    func_8002A228_h62A0(0x74696E69);
    for (i = 0; i != 3; i++) {
        p = func_8003C630_h62A0(0x1C, func_801C60E8_h62A0);
        p->x2 = 0;
        p->x0 = 0;
        p->xC = D_801C656C_h62A0[i];
        p->x14 = 0x1C0 + i * 0x20;
        p->x10 = i;
        p->x16 = 0x100;
        p->x18 = 0x20;
        p->x8 = 0;
        p->x1A = 0xC0;
        p->x4 = D_801C64E4_h62A0;
        func_801C60E8_h62A0(p);
    }
}

typedef struct { u8 pad[0x10]; s32 x10; } S6368_h6368;
extern u8 D_801C64E8_h6368 asm("D_801C64E8");
extern s32 D_801C65C4_h6368 asm("D_801C65C4");
extern u16 D_8007E9EA_h6368 asm("D_8007E9EA");
extern S6368_h6368 *func_8003BE00_h6368() asm("func_8003BE00");
extern void func_801C60E8_h6368() asm("func_801C60E8");
extern void func_801C6178_h6368() asm("func_801C6178");
extern void func_8003B134_h6368() asm("func_8003B134");
extern void func_8002E5B8_h6368() asm("func_8002E5B8");
extern void func_8002B434_h6368() asm("func_8002B434");
void func_801C6368(void) {
    S6368_h6368 *p;
    if (D_801C64E8_h6368 == 0) {
        return;
    }
    p = 0;
    if (D_801C65C4_h6368 < 3 && (D_8007E9EA_h6368 & 0x20)) {
        while ((p = func_8003BE00_h6368(p, func_801C60E8_h6368)) != 0) {
            if (p->x10 == D_801C65C4_h6368) {
                func_8003B134_h6368(p, func_801C6178_h6368);
                D_801C65C4_h6368++;
            }
        }
        if (D_801C65C4_h6368 == 3) {
            func_8002E5B8_h6368();
            func_8002B434_h6368();
        }
    }
}

s32 func_80029C94_b75(s32 *) asm("func_80029C94");
s32 func_8002C9C0_b75(s32 *) asm("func_8002C9C0");
u8 *func_8003099C_b75(s32, s32 *) asm("func_8003099C");
extern s32 D_801C6578_b75 asm("D_801C6578");
extern s32 D_801C65C0_b75 asm("D_801C65C0");
void func_801C60E8_b75() asm("func_801C60E8");
void func_801C6178_b75() asm("func_801C6178");

void func_801C6448(void) {
    s16 temp_s0;

    func_80029C94_b75(&D_801C6578_b75);
    func_8002C9C0_b75(func_801C60E8_b75);
    func_8002C9C0_b75(func_801C6178_b75);
    temp_s0 = *(u8 *)(u8 *)(&D_801C65C0_b75) | (*(u8 *)((u8 *)(&D_801C65C0_b75) + 1) * 8) | (*(u8 *)((u8 *)(&D_801C65C0_b75) + 2) << 6);
    *(s16 *)((u8 *)(func_8003099C_b75(0, &D_801C65C0_b75)) + 0x2A) = temp_s0;
}
