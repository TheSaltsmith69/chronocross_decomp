#include "effect.h"

extern u8 D_801C6004[];

void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *a) {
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
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, a);
        break;
    default:
        ret = effectCommand(mode, a);
        break;
    }
    return ret;
}

void programStart(void) {
    BattleChar *c;
    s32 i;

    toolsAddCommands(D_801C6004);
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

void programFrame(void) {
}

void programEnd(void) {
    toolsRemoveCommands(D_801C6004);
    trailsFree();
}
