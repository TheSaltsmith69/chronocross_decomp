#include "effect.h"

extern u8 D_801C6104[];
extern BattleChar *D_801C6178;

void func_801C602C(void);
void func_801C60A4(void);
void func_801C60AC(void);

s32 func_801C5E04(s32 k, EffectMsg *e) {
    s32 r;

    switch (k) {
    case 0x100: {
        Actor *m = func_800309D0(0)->actor;

        func_800962C4(m, 2, 1);
        func_800962C4(m, 3, 1);
        func_800962C4(m, 4, 1);
        func_800962C4(m, 5, 1);
        func_800962E0(m, 0, 1);
        func_800962E0(m, 1, 1);
        func_800962E0(m, 6, 1);
        func_800962E0(m, 7, 1);
        func_80096190(m, ACTOR_SHADOW);
        break;
    }
    case 0x101: {
        Actor *m = func_800309D0(0)->actor;

        func_8009635C(m, e->h[4], e->h[2]);
        m->loop = 1;
        break;
    }
    case 0x102: {
        Actor *m = func_800309D0(0)->actor;

        func_800962C4(m, 2, 1);
        func_800962C4(m, 3, 1);
        func_800962C4(m, 4, 1);
        func_800962C4(m, 5, 1);
        func_800962C4(m, 0, 1);
        func_800962C4(m, 1, 1);
        func_800962C4(m, 6, 1);
        func_800962C4(m, 7, 1);
        break;
    }
    case 0:
        func_801C602C();
        break;
    case 1:
        func_801C60A4();
        break;
    case 2:
        func_801C60AC();
        r = func_8002CEB4(2, e);
        break;
    default:
        r = func_8002CEB4(k, e);
        break;
    }
    return r;
}

void func_801C602C(void) {
    s32 i;
    func_80029C68(D_801C6104);
    func_8002E5B8();
    i = 0;
    while ((D_801C6178 = func_8003099C(i)) != 0) {
        i++;
        D_801C6178->hC = 0x80;
        func_8009B0D8(D_801C6178->actor, 0x80, D_801C6178->b1A);
    }
}

void func_801C60A4(void) {
}

void func_801C60AC(void) {
    func_80029C94(D_801C6104);
}
