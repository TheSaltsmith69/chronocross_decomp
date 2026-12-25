#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_LUSTER = 0x100,   /* s sin-x, s sin-v */
    EFC_ENVMAP = 0x101,
};

extern s32 gNewCasterCount;
extern s32 gNewTargetCount;
extern u8 gEffectCommands[];
extern BattleChar gNewCasters[]; /* copies of the characters: caster and targets are other ones here */
extern BattleChar gNewTargets[];
extern BattleCharFunc gOldCasterFinder; /* to put it back at the end */
extern BattleCharFunc gOldTargetFinder;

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
    if (index >= gNewCasterCount) {
        return 0;
    }
    return &gNewCasters[index];
}

/* Used in place of the usual target finder while the effect runs. */
BattleChar *replacedTarget(s32 index) {
    gProgramKind = 1;
    if (index < 0) {
        return otherTarget();
    }
    if (index >= gNewTargetCount) {
        return 0;
    }
    return &gNewTargets[index];
}

/* Start: the caster is now who stands nearest to place 0x19 and the targets are kept. */
void programStart(void) {
    SVECTOR v;
    s32 unused[6];
    VECTOR delta, squares;
    MATRIX matrix;
    s32 b = 0x7FFF;
    s32 i, r;
    BattleChar *who, *sameWho;

    charPlace(&matrix, 0x19, 0);
    gNewTargetCount = 0;
    v.vx = matrix.t[0];
    v.vy = matrix.t[1];
    v.vz = matrix.t[2];
    gOldTargetFinder = gTargetFinder;
    gOldCasterFinder = gCasterFinder;
    while (lookupTarget(gNewTargetCount) != 0) {
        gNewTargets[gNewTargetCount] = *lookupTarget(gNewTargetCount);
        gNewTargetCount++;
    }
    i = 0;
    while ((who = lookupChar(i++)) != 0) {
        delta.vx = v.vx - who->pos.vx;
        delta.vy = v.vy - who->pos.vy;
        delta.vz = v.vz - who->pos.vz;
        Square0(&delta, &squares);
        r = SquareRoot0(squares.vx + squares.vy + squares.vz);
        if (r < b) {
            b = r;
            sameWho = who;
        }
    }
    gNewCasterCount = 1;
    gNewCasters[0] = *sameWho;
    setTargetFinder(replacedTarget);
    setCasterFinder(replacedCaster);
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* End: the targets and casters are the real ones again. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    setTargetFinder(gOldTargetFinder);
    setCasterFinder(gOldCasterFinder);
}
