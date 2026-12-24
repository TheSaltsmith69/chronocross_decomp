#include "effect.h"

typedef struct {
    s16 x0, x2;
    s32 x4, x8;
    u8 *wC;
    s32 x10;
    RECT r;
} Sl;
typedef struct {
    u8 pad0[0x10];
    s32 x10;
} S6368;

extern s32 D_801C64E4;
extern u8 D_801C64E8;
extern RECT D_801C64EC[];
extern s32 D_801C656C[];
extern u8 D_801C6578[];
extern u8 D_801C65C0[];
extern s32 D_801C65C4;

void func_801C5F04(Sl *s, s32 z);
void func_801C60E8(Sl *a0);
void func_801C6178(Sl *t);
void func_801C62A0(void);
void func_801C6368(void);
void func_801C6448(void);

/* Effect entry: mode 0/1/2 run hooks, 0x100 sets the flag, 0x101 releases the "dr@0".."dr@2" and
 * "dra0".."dra2" resources; anything else goes to the default handler. */
s32 func_801C5E04(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0x101:
        func_8003B660(0x30407264);
        func_8003B660(0x31407264);
        func_8003B660(0x32407264);
        func_8003AFE4(0x30617264);
        func_8003AFE4(0x31617264);
        func_8003AFE4(0x32617264);
        break;
    case 0x100:
        D_801C64E8 = 1;
        break;
    case 0:
        func_801C62A0();
        break;
    case 1:
        func_801C6368();
        break;
    case 2:
        func_801C6448();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

void func_801C5F04(Sl *s, s32 z) {
    DR_MOVE *nw;
    s16 y;
    s32 unused[2];
    RECT a, b;
    DR_MOVE *p;
    s32 c;
    s16 k = s->x2 / 64;

    k %= 21;
    c = s->wC[k];
    D_801C65C0[s->x10] = c;
    a = D_801C64EC[c];
    a.h = 1;
    a.y += s->x2 % 64;
    p = (DR_MOVE *)D_1F800014;
    D_1F800014 = (u8 *)p + 0x18;
    SetDrawMove(p, &a, s->r.x, s->r.y + 0xBF);
    AddPrim((u8 *)D_8007EE0C - (z * 4 - 0x4000) - 0x400, p);
    b = s->r;
    nw = (DR_MOVE *)D_1F800014;
    D_1F800014 = (u8 *)nw + 0x18;
    b.h--;
    y = b.y + 1;
    b.y = y;
    SetDrawMove(nw, &b, b.x, y - 1);
    AddPrim((u8 *)D_8007EE0C - (z * 4 - 0x4000) - 0x400, nw);
    s->x2++;
}

void func_801C60E8(Sl *a0) {
    s32 k;
    u32 v = a0->x8;
    u16 o = v >> 16;
    a0->x0++;
    v += a0->x4 * D_1F800010;
    a0->x8 = v;
    for (k = 0; o != (u32)a0->x8 >> 16; o++, k++) {
        func_801C5F04(a0, k);
    }
}

/* Slot reel: slow down, step the symbols and stop on one. */
void func_801C6178(Sl *t) {
    u16 i;
    u32 n;

    t->x0++;
    t->x4 -= D_1F800010 * 0x600;
    if ((u32)t->x4 <= 0xFFFF) {
        t->x4 = 0x10000;
    }
    i = (u32)t->x8 >> 16;
    t->x8 += t->x4 * D_1F800010;
    n = 0;
    while (i != ((u32)t->x8 >> 16)) {
        func_801C5F04(t, n);
        i++;
        n++;
    }
    n = (s16)(t->x2 % 64);
    if ((n > 0x40 - D_1F800010 || n < D_1F800010) && t->x4 == 0x10000) {
        func_80033F20(t);
    }
}

void func_801C62A0(void) {
    s32 i;
    Sl *p;
    func_80029C68(D_801C6578);
    func_8002B41C();
    func_8002A228(0x74696E69);
    for (i = 0; i != 3; i++) {
        p = func_8003C630(0x1C, func_801C60E8);
        p->x2 = 0;
        p->x0 = 0;
        p->wC = (u8 *)D_801C656C[i];
        p->r.x = 0x1C0 + i * 0x20;
        p->x10 = i;
        p->r.y = 0x100;
        p->r.w = 0x20;
        p->x8 = 0;
        p->r.h = 0xC0;
        p->x4 = D_801C64E4;
        func_801C60E8(p);
    }
}

void func_801C6368(void) {
    S6368 *p;
    if (D_801C64E8 == 0) {
        return;
    }
    p = 0;
    if (D_801C65C4 < 3 && (D_8007E9EA & 0x20)) {
        while ((p = func_8003BE00(p, func_801C60E8)) != 0) {
            if (p->x10 == D_801C65C4) {
                func_8003B134(p, func_801C6178);
                D_801C65C4++;
            }
        }
        if (D_801C65C4 == 3) {
            func_8002E5B8();
            func_8002B434();
        }
    }
}

void func_801C6448(void) {
    s16 temp_s0;

    func_80029C94(D_801C6578);
    func_8002C9C0(func_801C60E8);
    func_8002C9C0(func_801C6178);
    temp_s0 = *(u8 *)(D_801C65C0) | (*((u8 *)(D_801C65C0) + 1) * 8) | (*((u8 *)(D_801C65C0) + 2) << 6);
    func_8003099C(0)->h2A = temp_s0;
}
