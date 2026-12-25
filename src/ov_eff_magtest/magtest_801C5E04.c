#include "effect.h"

void func_801C5E9C(void);
void func_801C5EBC(void);
void func_801C5EDC(void);

/* Effect entry: mode 0 and 1 run the start/end hooks; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 func_801C5E04(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C5E9C();
        break;
    case 1:
        func_801C5EBC();
        break;
    case 2:
        func_801C5EDC();
        ret = effectCommand(2, msg);
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

void func_801C5E9C(void) {
    effectScriptStart();
}

void func_801C5EBC(void) {
    DISPENV env;

    GetDispEnv(&env);
}

void func_801C5EDC(void) {
}
