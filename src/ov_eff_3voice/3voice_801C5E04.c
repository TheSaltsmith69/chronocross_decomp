#include "effect.h"

extern u8 D_801C5FEC[];

void func_801C5F00(void);
void func_801C5F90(void);
void func_801C5F98(void);

/* Effect message handler. */
s32 func_801C5E04(s32 mode, EffectMsg *a) {
    s32 ret;
    Resource *e;

    switch (mode) {
    case 0x100:
        if (a->w[2] != 0) {
            e = func_8002AAAC(func_80041F0C(0x10, a->w[2]), 1);
            func_8002AD1C(func_80041F6C(e), a->h[6], 0);
            func_8002A1DC(func_80041F6C(e), e->name);
        }
        break;
    case 0:
        func_801C5F00();
        break;
    case 1:
        func_801C5F90();
        break;
    case 2:
        func_801C5F98();
        ret = func_8002CEB4(2, a);
        break;
    default:
        ret = func_8002CEB4(mode, a);
        break;
    }
    return ret;
}

void func_801C5F00(void) {
    BattleChar *c;
    s32 i;

    func_80029C68(D_801C5FEC);
    func_8002E5B8();
    func_800B4058(1);
    func_800B417C();
    if (func_80041F0C(0x1A, 0x6E69616D) != 0) { /* "main" */
        i = 0;
        while ((c = func_8003099C(i)) != 0) {
            c->hC = 0x80;
            func_8009B0D8(c->actor, 0x80, c->b1A);
            i++;
        }
    }
}

void func_801C5F90(void) {
}

void func_801C5F98(void) {
    func_80029C94(D_801C5FEC);
    func_800B409C();
}
