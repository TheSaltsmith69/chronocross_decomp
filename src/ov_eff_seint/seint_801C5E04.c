#include "effect.h"

extern s32 D_801C64E4;
extern s32 D_801C64E8;
extern s32 D_801C64EC;
extern Resource *D_801C64F0;
extern u8 D_801C64F4[];
extern BattleChar D_801C653C[];
extern BattleChar D_801C683C[];
extern BattleChar D_801C6B3C[];
extern Actor *D_801C6E3C;
extern BattleChar *(*D_801C6E40)(s32);
extern BattleChar *(*D_801C6E44)(s32);
void func_801C60FC(void);

BattleChar *func_801C6024(s32 index);
BattleChar *func_801C6090(s32 index);
void func_801C6438(void);
void func_801C6440(void);

s32 func_801C5E04(s32 m, EffectMsg *e) {
    s32 r, i;

    switch (m) {
    case 0x100:
        D_801C64E8 = 0;
        for (i = 0; i != D_801C64EC; i++) {
            if (D_801C6B3C[i].h10 == 3 && !(D_801C6B3C[i].w14 & 1)) {
                D_801C683C[D_801C64E8] = D_801C6B3C[i];
                D_801C64E8++;
            }
        }
        break;
    case 0x101:
        D_801C64E8 = 0;
        for (i = 0; i != D_801C64EC; i++) {
            if (D_801C6B3C[i].h10 != 3) {
                D_801C683C[D_801C64E8] = D_801C6B3C[i];
                D_801C64E8++;
            }
        }
        break;
    case 0:
        func_801C60FC();
        break;
    case 1:
        func_801C6438();
        break;
    case 2:
        func_801C6440();
        r = effectCommand(2, e);
        break;
    default:
        r = effectCommand(m, e);
        break;
    }
    return r;
}

BattleChar *func_801C6024(s32 index) {
    D_8006B479 = 1;
    if (index < 0) {
        return otherCaster();
    }
    if (index >= D_801C64E4) {
        return 0;
    }
    return &D_801C653C[index];
}

BattleChar *func_801C6090(s32 index) {
    D_8006B479 = 1;
    if (index < 0) {
        return otherTarget();
    }
    if (index >= D_801C64E8) {
        return 0;
    }
    return &D_801C683C[index];
}

void func_801C60FC(void) {
    BattleChar *m, *p;
    Resource *t;
    Actor *u;

    m = lookupCaster(0);
    t = func_80041F0C(0x25, 0x706D6F63);
    if (t) {
        D_801C64F0 = unpackNew(func_80041F6C(t), 0);
        func_80041AEC(D_801C64F0);
        func_80042004(D_801C64F0);
        func_80041FD4(D_801C64F0);
        func_80042214(D_801C64F0);
    }
    D_801C64EC = 0;
    D_801C64E8 = 0;
    D_801C6E44 = D_8006B1F8;
    D_801C6E40 = D_8006B1FC;
    while ((p = lookupTarget(D_801C64EC)) != 0) {
        D_801C6B3C[D_801C64EC] = *p;
        D_801C64EC++;
        if (lookupCaster(0)->h18 & 0x8000) {
            if (!(p->h18 & 0x8000)) {
                D_801C683C[D_801C64E8] = *m;
                D_801C64E8++;
            }
        } else if (p->h18 & 0x8000) {
            D_801C683C[D_801C64E8] = *m;
            D_801C64E8++;
        }
    }
    if (D_801C64E8 == 0) {
        D_801C683C[0] = *m;
        D_801C64E8++;
    }
    setTargetFinder(func_801C6090);
    setCasterFinder(func_801C6024);
    u = func_80041F6C(func_80041F0C(0x14, 0x37396565));
    actorSetWeapon(u, func_80041F6C(func_80041F0C(2, 0x69726179)), 0);
    actorMakeWeapons(u, 0);
    D_801C6E3C = u;
    func_80029C68(D_801C64F4);
    effectScriptStart();
}

void func_801C6438(void) {
}

void func_801C6440(void) {
    func_80029C94(D_801C64F4);
    actorFreeWeapons(D_801C6E3C);
    setTargetFinder(D_801C6E44);
    setCasterFinder(D_801C6E40);
    if (D_801C64F0 != 0) {
        func_80041C0C(D_801C64F0);
        func_8003D504(D_801C64F0);
        D_801C64F0 = 0;
    }
}
