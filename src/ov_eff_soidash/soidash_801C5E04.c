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
        while ((ac = lookupCaster(i++)) != 0) {
            ac->actor->flags &= 0xFDFF;
        }
        break;
    case 0x101:
        i = 0;
        while ((ac = lookupCaster(i++)) != 0) {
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
        ret = effectCommand(2, a);
        break;
    default:
        ret = effectCommand(mode, a);
        break;
    }
    return ret;
}

void func_801C5F14(void) {
    BattleChar *c;
    s32 i;

    func_80029C68(D_801C6004);
    effectScriptStart();
    trailsAlloc(1);
    trailsClear();
    if (func_80041F0C(0x1A, 0x6E69616D) != 0) { /* "main" */
        i = 0;
        while ((c = lookupCaster(i)) != 0) {
            c->hC = 0x80;
            scriptStart(c->actor, 0x80, c->b1A);
            i++;
        }
    }
}

void func_801C5FA4(void) {
}

void func_801C5FAC(void) {
    func_80029C94(D_801C6004);
    trailsFree();
}
