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
            e = timelineCopy(resourceFind(0x10, a->w[2]), 1);
            timelineSetTargets(resourceData(e), a->h[6], 0);
            timelineStart2(resourceData(e), e->name);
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
        ret = effectCommand(2, a);
        break;
    default:
        ret = effectCommand(mode, a);
        break;
    }
    return ret;
}

void func_801C5F00(void) {
    BattleChar *c;
    s32 i;

    func_80029C68(D_801C5FEC);
    effectScriptStart();
    trailsAlloc(1);
    trailsClear();
    if (resourceFind(0x1A, 0x6E69616D) != 0) { /* "main" */
        i = 0;
        while ((c = lookupCaster(i)) != 0) {
            c->hC = 0x80;
            scriptStart(c->actor, 0x80, c->b1A);
            i++;
        }
    }
}

void func_801C5F90(void) {
}

void func_801C5F98(void) {
    func_80029C94(D_801C5FEC);
    trailsFree();
}
