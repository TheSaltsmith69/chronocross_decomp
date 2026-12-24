#include "effect.h"

extern u8 D_801C6004[];

void func_801C5F14(void);
void func_801C5FA4(void);
void func_801C5FAC(void);

/* Effect message handler. */
s32 func_801C5E04(s32 mode, EffectMsg *a) {
    s32 ret;
    BattleChar *ac;
    s32 i;

    switch (mode) {
    case 0x100:
        i = 0;
        while ((ac = func_8003099C(i++)) != 0) {
            ac->actor->flags &= 0xFDFF;
        }
        break;
    case 0x101:
        i = 0;
        while ((ac = func_8003099C(i++)) != 0) {
            ac->actor->flags |= 0x200;
        }
        break;
    case 0:
        func_801C5F14();
        break;
    case 1:
        func_801C5FA4();
        break;
    case 2:
        func_801C5FAC();
        ret = func_8002CEB4(2, a);
        break;
    default:
        ret = func_8002CEB4(mode, a);
        break;
    }
    return ret;
}

void func_801C5F14(void) {
    BattleChar *c;
    s32 i;

    func_80029C68(D_801C6004);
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

void func_801C5FA4(void) {
}

void func_801C5FAC(void) {
    func_80029C94(D_801C6004);
    func_800B409C();
}
