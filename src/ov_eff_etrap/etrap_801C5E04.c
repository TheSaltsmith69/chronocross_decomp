#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C618C, see
 * docs/effect_commands.md). */
enum {
    EFC_LUSTER = 0x100,   /* s sin-x, s sin-v */
    EFC_ENVMAP = 0x101,
};

extern s32 D_801C6184;
extern s32 D_801C6188;
extern u8 D_801C618C[];
extern BattleChar D_801C61D4[];
extern BattleChar D_801C64D4[];
extern BattleCharFunc D_801C67D4;
extern BattleCharFunc D_801C67D8;

BattleChar *replacedCaster(s32 index);
BattleChar *replacedTarget(s32 index);
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_LUSTER/EFC_ENVMAP do nothing, others go to the default
 * handler. Modes 0, 1, EFC_LUSTER and EFC_ENVMAP return `ret` unset (the original returns $s0). */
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
    case EFC_LUSTER:
    case EFC_ENVMAP:
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

/* Used in place of the usual caster finder while the effect runs. */
BattleChar *replacedCaster(s32 index) {
    gProgramKind = 1;
    if (index < 0) {
        return otherCaster();
    }
    if (index >= D_801C6184) {
        return 0;
    }
    return &D_801C61D4[index];
}

/* Used in place of the usual target finder while the effect runs. */
BattleChar *replacedTarget(s32 index) {
    gProgramKind = 1;
    if (index < 0) {
        return otherTarget();
    }
    if (index >= D_801C6188) {
        return 0;
    }
    return &D_801C64D4[index];
}

void programStart(void) {
    toolsAddCommands(D_801C618C);
    D_801C6184 = 0;
    D_801C67D8 = gTargetFinder;
    D_801C67D4 = gCasterFinder;
    while (lookupTarget(D_801C6184) != 0) {
        D_801C61D4[D_801C6184] = *lookupTarget(D_801C6184);
        D_801C6184++;
    }
    D_801C6188 = 0;
    while (lookupCaster(D_801C6188) != 0) {
        D_801C64D4[D_801C6188] = *lookupCaster(D_801C6188);
        D_801C6188++;
    }
    setTargetFinder(replacedTarget);
    setCasterFinder(replacedCaster);
    effectScriptStart();
}

void programFrame(void) {
}

void programEnd(void) {
    toolsRemoveCommands(D_801C618C);
    setTargetFinder(D_801C67D8);
    setCasterFinder(D_801C67D4);
}
