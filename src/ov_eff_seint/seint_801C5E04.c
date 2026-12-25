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

s32 programMain(s32 m, EffectMsg *e) {
    s32 r, i;

    switch (m) {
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
        r = effectCommand(2, e);
        break;
    default:
        r = effectCommand(m, e);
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

void programStart(void) {
    BattleChar *m, *p;
    Resource *t;
    Actor *u;

    m = lookupCaster(0);
    t = resourceFind(0x25, 0x706D6F63);
    if (t) {
        gOpenFile = unpackNew(resourceData(t), 0);
        fileOpen(gOpenFile);
        fileUseAll(gOpenFile);
        fileDropAfterDraw(gOpenFile);
        fileMakeAll(gOpenFile);
    }
    gAllTargetCount = 0;
    gNewTargetCount = 0;
    gOldTargetFinder = gTargetFinder;
    gOldCasterFinder = gCasterFinder;
    while ((p = lookupTarget(gAllTargetCount)) != 0) {
        gAllTargets[gAllTargetCount] = *p;
        gAllTargetCount++;
        if (lookupCaster(0)->model & 0x8000) {
            if (!(p->model & 0x8000)) {
                gNewTargets[gNewTargetCount] = *m;
                gNewTargetCount++;
            }
        } else if (p->model & 0x8000) {
            gNewTargets[gNewTargetCount] = *m;
            gNewTargetCount++;
        }
    }
    if (gNewTargetCount == 0) {
        gNewTargets[0] = *m;
        gNewTargetCount++;
    }
    setTargetFinder(replacedTarget);
    setCasterFinder(replacedCaster);
    u = resourceData(resourceFind(0x14, 0x37396565));
    actorSetWeapon(u, resourceData(resourceFind(2, 0x69726179)), 0);
    actorMakeWeapons(u, 0);
    gNewActor = u;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

void programFrame(void) {
}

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
