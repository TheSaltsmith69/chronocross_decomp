#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C64F4, see
 * docs/effect_commands.md). */
enum {
    EFC_MIKATA_TARGET = 0x100,
    EFC_TARGET_RESET = 0x101,
};

extern s32 D_801C64E4;
extern s32 D_801C64E8;
extern s32 D_801C64EC;
extern Resource *D_801C64F0;
extern u8 D_801C64F4[];
extern BattleChar D_801C653C[];
extern BattleChar D_801C683C[];
extern BattleChar D_801C6B3C[];
extern Actor *D_801C6E3C;
extern BattleChar *(*D_801C6E40)(s32);
extern BattleChar *(*D_801C6E44)(s32);
void programStart(void);

BattleChar *replacedCaster(s32 index);
BattleChar *replacedTarget(s32 index);
void programFrame(void);
void programEnd(void);

s32 programMain(s32 m, EffectMsg *e) {
    s32 r, i;

    switch (m) {
    case EFC_MIKATA_TARGET:
        D_801C64E8 = 0;
        for (i = 0; i != D_801C64EC; i++) {
            if (D_801C6B3C[i].h10 == 3 && !(D_801C6B3C[i].w14 & 1)) {
                D_801C683C[D_801C64E8] = D_801C6B3C[i];
                D_801C64E8++;
            }
        }
        break;
    case EFC_TARGET_RESET:
        D_801C64E8 = 0;
        for (i = 0; i != D_801C64EC; i++) {
            if (D_801C6B3C[i].h10 != 3) {
                D_801C683C[D_801C64E8] = D_801C6B3C[i];
                D_801C64E8++;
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
    if (index >= D_801C64E4) {
        return 0;
    }
    return &D_801C653C[index];
}

/* Used in place of the usual target finder while the effect runs. */
BattleChar *replacedTarget(s32 index) {
    gProgramKind = 1;
    if (index < 0) {
        return otherTarget();
    }
    if (index >= D_801C64E8) {
        return 0;
    }
    return &D_801C683C[index];
}

void programStart(void) {
    BattleChar *m, *p;
    Resource *t;
    Actor *u;

    m = lookupCaster(0);
    t = resourceFind(0x25, 0x706D6F63);
    if (t) {
        D_801C64F0 = unpackNew(resourceData(t), 0);
        fileOpen(D_801C64F0);
        fileUseAll(D_801C64F0);
        fileDropAfterDraw(D_801C64F0);
        fileMakeAll(D_801C64F0);
    }
    D_801C64EC = 0;
    D_801C64E8 = 0;
    D_801C6E44 = gTargetFinder;
    D_801C6E40 = gCasterFinder;
    while ((p = lookupTarget(D_801C64EC)) != 0) {
        D_801C6B3C[D_801C64EC] = *p;
        D_801C64EC++;
        if (lookupCaster(0)->h18 & 0x8000) {
            if (!(p->h18 & 0x8000)) {
                D_801C683C[D_801C64E8] = *m;
                D_801C64E8++;
            }
        } else if (p->h18 & 0x8000) {
            D_801C683C[D_801C64E8] = *m;
            D_801C64E8++;
        }
    }
    if (D_801C64E8 == 0) {
        D_801C683C[0] = *m;
        D_801C64E8++;
    }
    setTargetFinder(replacedTarget);
    setCasterFinder(replacedCaster);
    u = resourceData(resourceFind(0x14, 0x37396565));
    actorSetWeapon(u, resourceData(resourceFind(2, 0x69726179)), 0);
    actorMakeWeapons(u, 0);
    D_801C6E3C = u;
    toolsAddCommands(D_801C64F4);
    effectScriptStart();
}

void programFrame(void) {
}

void programEnd(void) {
    toolsRemoveCommands(D_801C64F4);
    actorFreeWeapons(D_801C6E3C);
    setTargetFinder(D_801C6E44);
    setCasterFinder(D_801C6E40);
    if (D_801C64F0 != 0) {
        fileClose(D_801C64F0);
        memFree(D_801C64F0);
        D_801C64F0 = 0;
    }
}
