#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_MIKATA_TARGET = 0x100,
    EFC_TARGET_RESET = 0x101,
};

extern s32 gNewCasterCount;
extern s32 gNewTargetCount;
extern s32 gAllTargetCount;
extern Resource *gOpenFile;
extern u8 gEffectCommands[];
extern BattleChar gNewCasters[]; /* copies of the characters: caster and targets are other ones here */
extern BattleChar gNewTargets[];
extern BattleChar gAllTargets[];
extern Actor *gNewActor;
extern BattleChar *(*gOldCasterFinder)(s32);
extern BattleChar *(*gOldTargetFinder)(s32);
void programStart(void);

BattleChar *replacedCaster(s32 index);
BattleChar *replacedTarget(s32 index);
void programFrame(void);
void programEnd(void);

/* Effect entry: start, every frame, end and the commands of the effect's script. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 r, i;

    switch (mode) {
    case EFC_MIKATA_TARGET:
        gNewTargetCount = 0;
        for (i = 0; i != gAllTargetCount; i++) {
            if (gAllTargets[i].hitKind == 3 && !(gAllTargets[i].flags & 1)) {
                gNewTargets[gNewTargetCount] = gAllTargets[i];
                gNewTargetCount++;
            }
        }
        break;
    case EFC_TARGET_RESET:
        gNewTargetCount = 0;
        for (i = 0; i != gAllTargetCount; i++) {
            if (gAllTargets[i].hitKind != 3) {
                gNewTargets[gNewTargetCount] = gAllTargets[i];
                gNewTargetCount++;
            }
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
        r = effectCommand(2, msg);
        break;
    default:
        r = effectCommand(mode, msg);
        break;
    }
    return r;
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

/* Start: open the file "comp". From now on the only target is the caster, as many times as there are targets on the
 * other side (at least once). The actor "ee97" gets the weapon "yari" (spear). */
void programStart(void) {
    BattleChar *caster, *target;
    Resource *res;
    Actor *actor;

    caster = lookupCaster(0);
    res = resourceFind(0x25, 0x706D6F63);
    if (res) {
        gOpenFile = unpackNew(resourceData(res), 0);
        fileOpen(gOpenFile);
        fileUseAll(gOpenFile);
        fileDropAfterDraw(gOpenFile);
        fileMakeAll(gOpenFile);
    }
    gAllTargetCount = 0;
    gNewTargetCount = 0;
    gOldTargetFinder = gTargetFinder;
    gOldCasterFinder = gCasterFinder;
    while ((target = lookupTarget(gAllTargetCount)) != 0) {
        gAllTargets[gAllTargetCount] = *target;
        gAllTargetCount++;
        if (lookupCaster(0)->model & 0x8000) {
            if (!(target->model & 0x8000)) {
                gNewTargets[gNewTargetCount] = *caster;
                gNewTargetCount++;
            }
        } else if (target->model & 0x8000) {
            gNewTargets[gNewTargetCount] = *caster;
            gNewTargetCount++;
        }
    }
    if (gNewTargetCount == 0) {
        gNewTargets[0] = *caster;
        gNewTargetCount++;
    }
    setTargetFinder(replacedTarget);
    setCasterFinder(replacedCaster);
    actor = resourceData(resourceFind(0x14, 0x37396565));
    actorSetWeapon(actor, resourceData(resourceFind(2, 0x69726179)), 0);
    actorMakeWeapons(actor, 0);
    gNewActor = actor;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* End: the targets and casters are the real ones again; give back the weapon and the unpacked file. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    actorFreeWeapons(gNewActor);
    setTargetFinder(gOldTargetFinder);
    setCasterFinder(gOldCasterFinder);
    if (gOpenFile != 0) {
        fileClose(gOpenFile);
        memFree(gOpenFile);
        gOpenFile = 0;
    }
}
