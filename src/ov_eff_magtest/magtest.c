#include "effect.h"

void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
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
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

/* Start: start the script. */
void programStart(void) {
    effectScriptStart();
}

/* Every frame: only asks for the display area. */
void programFrame(void) {
    DISPENV env;

    GetDispEnv(&env);
}

/* Nothing to clean up. */
void programEnd(void) {
}
