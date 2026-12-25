#include "effect.h"

extern SectorBuffer *D_801C6154;
extern u8 D_801C6158[];
extern s32 *D_801C61B8;

void func_801C60B4(void);
void func_801C60E8(void);
void func_801C60F0(void);

s32 func_801C5E04(s32 msg, EffectMsg *a) {
    s32 res;
    Resource *q;
    s32 *p;
    u32 n;
    Resource *c;

    switch (msg) {
    case 0x100:
        D_801C6154 = func_80048B44(0x20, 0);
        func_8004582C(0xB);
        func_80048E6C(a->h[4] * 3 + 2, D_801C6154, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 0x101:
        func_80041C0C(D_800DDEE8);
        func_8003D504(D_800DDEE8);
        p = (s32 *)D_800DDEE8;
        D_801C61B8 = p - 2;
        D_801C61B8 = (s32 *)p[-2];
        func_8004582C(0xB);
        func_8003D070(func_80044924(a->h[4] * 3 + 3), D_800DDEE8);
        func_80045F14(a->h[4] * 3 + 3, D_800DDEE8, 0);
        break;
    case 0x102:
        func_80041AEC(D_800DDEE8);
        func_80042004(D_800DDEE8);
        func_80041FD4(D_800DDEE8);
        func_80042214(D_800DDEE8);
        q = (Resource *)((((D_801C61B8[1] & 0x1FFFFF) << 2) | 0x80000000) + 8);
        n = func_8003DC64(q);
        if (n > 0x10) {
            c = func_8003D070(n, q);
            func_8003F884(c, 0xC);
            func_80041F94(c);
            c->name = 0x6C6C6966; /* "fill" */
            c->flags = (c->flags & ~0x3F) | 7 | 0x80;
            func_80041EB4(c, 0);
            c->flags = (c->flags & ~0x3F00) | ((D_800DDEE8->flags & 0x3F) << 8);
        }
        if (D_801C6154 != 0) {
            func_8003D504(D_801C6154);
        }
        break;
    case 0:
        func_801C60B4();
        break;
    case 1:
        func_801C60E8();
        break;
    case 2:
        func_801C60F0();
        res = effectCommand(2, a);
        break;
    default:
        res = effectCommand(msg, a);
        break;
    }
    return res;
}

void func_801C60B4(void) {
    D_8006B43E = 0;
    func_80029C68(D_801C6158);
    effectScriptStart();
}

void func_801C60E8(void) {
}

void func_801C60F0(void) {
    func_80029C94(D_801C6158);
    D_8006B43E = 1;
}
