#include "effect.h"

extern s32 D_801C6184;
extern s32 D_801C6188;
extern u8 D_801C618C[];
extern BattleChar D_801C61D4[];
extern BattleChar D_801C64D4[];
extern BattleCharFunc D_801C67D4;
extern BattleCharFunc D_801C67D8;

BattleChar *func_801C5EAC(s32 index);
BattleChar *func_801C5F18(s32 index);
void func_801C5F84(void);
void func_801C6110(void);
void func_801C6118(void);

/* Effect entry: mode 0/1/2 run hooks, 0x100/0x101 do nothing, anything else goes to the default
 * handler. Modes 0, 1, 0x100 and 0x101 return `ret` unset (the original returns $s0). */
s32 func_801C5E04(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C5F84();
        break;
    case 1:
        func_801C6110();
        break;
    case 2:
        func_801C6118();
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

BattleChar *func_801C5EAC(s32 index) {
    D_8006B479 = 1;
    if (index < 0) {
        return otherCaster();
    }
    if (index >= D_801C6184) {
        return 0;
    }
    return &D_801C61D4[index];
}

BattleChar *func_801C5F18(s32 index) {
    D_8006B479 = 1;
    if (index < 0) {
        return otherTarget();
    }
    if (index >= D_801C6188) {
        return 0;
    }
    return &D_801C64D4[index];
}

void func_801C5F84(void) {
    func_80029C68(D_801C618C);
    D_801C6184 = 0;
    D_801C67D8 = D_8006B1F8;
    D_801C67D4 = D_8006B1FC;
    while (lookupTarget(D_801C6184) != 0) {
        D_801C61D4[D_801C6184] = *lookupTarget(D_801C6184);
        D_801C6184++;
    }
    D_801C6188 = 0;
    while (lookupCaster(D_801C6188) != 0) {
        D_801C64D4[D_801C6188] = *lookupCaster(D_801C6188);
        D_801C6188++;
    }
    setTargetFinder(func_801C5F18);
    setCasterFinder(func_801C5EAC);
    effectScriptStart();
}

void func_801C6110(void) {
}

void func_801C6118(void) {
    func_80029C94(D_801C618C);
    setTargetFinder(D_801C67D8);
    setCasterFinder(D_801C67D4);
}
