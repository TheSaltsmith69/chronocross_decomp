#include "effect.h"

extern u8 D_801C5F44[];

void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; 0x100/0x101 do nothing, others go to the default
 * handler. Modes 0, 1, 0x100 and 0x101 return `ret` unset (the original returns $s0). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, msg);
        break;
    case 0x100:
    case 0x101:
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

void programStart(void) {
    toolsAddCommands(D_801C5F44);
    effectScriptStart();
    trailsAlloc(1);
    trailsClear();
}

void programFrame(void) {
}

void programEnd(void) {
    toolsRemoveCommands(D_801C5F44);
    trailsFree();
}
