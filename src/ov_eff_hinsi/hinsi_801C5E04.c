#include "effect.h"

extern u8 D_801C5F40[];

void func_801C5EAC(void);
void func_801C5EEC(void);
void func_801C5EF4(void);

/* Effect entry: mode 0/1/2 run hooks, 0x100/0x101 do nothing, anything else goes to the default
 * handler. Modes 0, 1, 0x100 and 0x101 return `ret` unset (the original returns $s0). */
s32 func_801C5E04(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C5EAC();
        break;
    case 1:
        func_801C5EEC();
        break;
    case 2:
        func_801C5EF4();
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

void func_801C5EAC(void) {
    func_80029C68(D_801C5F40);
    effectScriptStart();
    lookupTarget(0)->actor->h146 = 8;
}

void func_801C5EEC(void) {
}

void func_801C5EF4(void) {
    func_80029C94(D_801C5F40);
}
