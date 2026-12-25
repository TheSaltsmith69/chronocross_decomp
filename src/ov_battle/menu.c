#include "battle.h"
#include "ov_battle/battle_parts.h"

/* The battle menu: what the player can choose. */

/* Put the cursor on the strongest attack that hits with 80 percent or more and that there is stamina for, if the player wants that. */
void menuBestAttack(void) {
    if ((gSaveSettings & 3) && (gSaveSettings & 2)) {
        s32 i;

        for (i = 2; i >= 0; i--) {
            if (gBattle.chances[i] >= 80) {
                s32 k;

                if (gFighters[gBattle.fighter].s.status & STATUS_FATIGUE)
                    k = (i * 500) / 40;
                else
                    k = i * 10;
                if (gFighters[gBattle.fighter].s.stamina >= k + 10) {
                    gBattle.line = i;
                    return;
                }
            }
        }
    }
}

/* Is this fighter there and alive? */
u8 fighterIsAlive(u8 who) {
    u8 r = 0;

    if (hasFighterBit(gTakingPart, who) != 0) {
        if (!(gFighters[who].s.status & STATUS_DOWN)) {
            r = gFighters[who].c.hp != 0;
        }
    }
    return r;
}

/* An action is over. */
void actionOver(void) {
    s32 i;

    gBattle.idle = 1;
    gBattle.actionEnded = 1;
    if (gBattle.caster < 3) {
        if (!(gFighters[gBattle.caster].s.status & STATUS_CONFUSED)) {
            gBattle.comboDone++;
        }
        gAttacksWaiting--;
    }
    for (i = 8; i >= 0; i--) {
        gBattleChars[i].partner = 0;
    }
    if (gMessageNext != gMessageShown) {
        gMessages[gMessageShown & 0xF].ready = 1;
    }
    if (gOrderStep1 != 0) {
        gBattle.fieldStep = 1;
        gOrderStep1 = 0;
    }
    gStatusRefresh.v = 1;
    switch (gElementField.trapState) {
    case 2:
        gElementField.trapState = 1;
        break;
    case 3:
        gElementField.traps[0] = 0;
        gElementField.trapState = 0;
        break;
    case 4:
        gElementField.traps[1] = 0;
        gElementField.trapState = 0;
        break;
    }
    if (gFighterLoad.arrived != 0) {
        gFighters[gFighterLoad.arrived - 1].s.actor->flags &= 0xFFFE;
        gFighterLoad.arrived = 0;
    }
    if (gElementField.showsColors != 0 && gElementField.colorAdded != 0) {
        soundPlay(gColorSounds[gBattleScripts->vars[0x29]], 0x400000, 0x80, 0x7F);
        gElementField.colorAdded = 0;
        for (i = 0; i < 7; i++) {
            gElementField.shownColors[i] = gElementField.colors[i];
        }
    }
    gBattle.isTech = 0;
}

/* Look at who chooses an element. */
void elementLookAtCaster(void) {
    Battle *battle = &gBattle;

    battle->cameraShot = 5;
    battle->caster = battle->fighter;
    targetLookEnd();
    if (battle->inCombo == 0) {
        gCasters[0] = battle->fighter;
        cameraScriptStartByName(0x306D6C65);
    }
}

/* Stop the camera script. */
void cameraScriptStop(void) {
    cameraScriptEndByName(0);
    timelineEnd(0);
}

/* An action is over, and its effects, too. */
void actionOverAll(void) {
    actionEnd();
    attackClear();
    actionOver();
    gBattleScripts->vars[0x2E] = 0;
}

/* Wait for everything that still runs, before a character is changed; script: with a camera script "aprN". */
void menuWaitForAction(s32 script, s32 unused) {
    cameraScriptStop();
    gBattle.cameraShot = 5;
    if ((u8)script)
        cameraScriptStartByName((randomRange(gMiddleView * 2, gMiddleView * 2 | 1) << 24) + 0x30727061);
    castersScript3();
    gLoadCancelled = 0;
    if (filesLoading())
        gLoadCancelled = 1;
    filesCancel();
    while (filesLoading())
        battleFrames(1);
    while (gAttackScripts)
        battleFrames(1);
    while (scriptsStillRun())
        battleFrames(1);
    attackFree();
    gBattle.attackReady = 0;
}

/* The camera for choosing a target. */
void targetCamera(void) {
    Battle *battle = &gBattle;

    battle->cameraShot = 5;
    cameraScriptStartByName((randomRange(gMiddleView * 2, (gMiddleView * 2) | 1) << 24) + 0x30727061);
    Kz_ActionRead();
    castersScript2();
    battle->attackReady = 1;
    fighterTurnTo(battle->target, battle->fighter);
}

/* Nobody acts, no targets. */
void actionClear(void) {
    gBattle.caster3 = 0xFF;
    gBattle.caster2 = 0xFF;
    gBattle.caster = 0xFF;
    gBattle.targets[8] = 0xFF;
    gBattle.targets[7] = 0xFF;
    gBattle.targets[6] = 0xFF;
    gBattle.targets[5] = 0xFF;
    gBattle.targets[4] = 0xFF;
    gBattle.targets[3] = 0xFF;
    gBattle.targets[2] = 0xFF;
    gBattle.targets[1] = 0xFF;
    gBattle.targets[0] = 0xFF;
}

/* A turn begins; party: of one of the party. The combo starts again if fighter or target are not those of last
 * time. */
void turnBegin(u8 party) {
    u8 isNew = 0;

    actionClear();
    gBattle.idle = 1;
    gBattle.actionEnded = 0;
    gComboStarts = 0;
    if (party != 0) {
        gBattle.ncommands = -1;
        if (gBattle.broken == 0) {
            if (gBattle.fighter != gBattle.lastFighter) {
                isNew = 1;
            } else if (gBattle.lastTargets[gBattle.fighter] != gBattle.target) {
                isNew = 1;
            }
        }
        if (isNew) {
            gBattle.chances[0] = gFighters[gBattle.fighter].c.accuracy - gFighters[gBattle.target].c.agility * gFighters[gBattle.target].stats.percent[3] / 100;
            gBattle.chances[1] = gFighters[gBattle.fighter].c.accuracy2 - gFighters[gBattle.target].c.agility * gFighters[gBattle.target].stats.percent[3] / 100;
            gBattle.chances[2] = gFighters[gBattle.fighter].c.accuracy3 - gFighters[gBattle.target].c.agility * gFighters[gBattle.target].stats.percent[3] / 100;
            gBattle.comboBonus[0] = 0;
            gBattle.lastTargets[gBattle.fighter] = gBattle.target;
            gComboStarts = 1;
            gBattle.lastFighter = gBattle.fighter;
        } else {
            gComboGoesOn = 1;
        }
        menuBestAttack();
    }
}

typedef struct {
    u8 pad0[0xEC];
    u8 caster, caster2, caster3, targets[9]; /* 0xEC */
} Casters; /* FAKE: gBattle from another start */

/* Who acts and who are the targets, from bits. */
void actionSetFighters(u16 actors, u16 targets) {
    s32 i;
    s32 n;
    s32 offset;
    u8 *casterEntry;
    u8 nobody = 0xFF;

    i = 6;
    casterEntry = gCasters + i;
    for (; i >= 0; i--) {
        *casterEntry-- = nobody;
    }
    gCasterCount = 0;
    i = 0;
    n = i;
    offset = i;
    for (; i < 9; i++) {
        if (hasFighterBit(actors, i)) {
            ((Casters *)((u8 *)&gBattle + n))->caster = i;
            gCasters[gCasterCount] = i;
            n++;
            gCasterCount++;
        }
        if (hasFighterBit(targets, i) && hasFighterBit(gTakingPart, i)) {
            ((Casters *)((u8 *)&gBattle + offset))->targets[0] = i;
            offset++;
        }
    }
    if (gBattle.targets[0] == 0xFF) {
        gBattle.targets[0] = gCasters[0];
    }
}

/* Next element in the row of the grid, ... */
u8 gridNext(u8 around) {
    u8 r = 1;
    s32 i;
    s32 n;
    s32 k;

    if (around) {
        i = gBattle.line + 1;
        for (n = 0; n < 10; n++) {
            if (i >= 10)
                i = 0;
            if (gStartGrids[gBattle.fighter][k = gBattle.gridRow * 10 + i] != 0 && !(gFighters[gBattle.fighter].gridState[k] & 0x40)) {
                gBattle.line = i;
                r = 0;
                break;
            }
            i++;
            if (i >= 11)
                i = 0;
        }
    } else {
        for (i = gBattle.line; i < 10; i++) {
            if (gStartGrids[gBattle.fighter][k = gBattle.gridRow * 10 + i] != 0 && !(gFighters[gBattle.fighter].gridState[k] & 0x40)) {
                gBattle.line = i;
                r = 0;
                break;
            }
        }
    }
    return r;
}

/* ... and the one before. around: from the last to the first again. */
u8 gridPrevious(u8 around) {
    u8 r = 1;
    s32 i;
    s32 n;
    s32 k;

    if (around) {
        i = gBattle.line - 1;
        for (n = 0; n < 10; n++) {
            if (i < 0)
                i = 9;
            if (gStartGrids[gBattle.fighter][k = gBattle.gridRow * 10 + i] != 0 && !(gFighters[gBattle.fighter].gridState[k] & 0x40)) {
                gBattle.line = i;
                r = 0;
                break;
            }
            i--;
            if (i < 0)
                i = 9;
        }
    } else {
        for (i = gBattle.line - 1; i >= 0; i--) {
            if (gStartGrids[gBattle.fighter][k = gBattle.gridRow * 10 + i] != 0 && !(gFighters[gBattle.fighter].gridState[k] & 0x40)) {
                gBattle.line = i;
                r = 0;
                break;
            }
        }
    }
    return r;
}

/* The nearest one; down: to the next, else to the one before; otherWay: or else the other way. */
void gridNearest(u8 down, u8 otherWay, u8 around) {
    if (otherWay) {
        if (down) {
            if (gridNext(around)) {
                gridPrevious(around);
            }
        } else {
            if (gridPrevious(around)) {
                gridNext(around);
            }
        }
    } else {
        if (down) {
            gridNext(around);
        } else {
            gridPrevious(around);
        }
    }
}

/* The nearest row from this one on with an element, down or up. */
s32 gridNearestRow(s32 row, s32 upward) {
    s16 tryRow = row;
    u8 b = upward;
    s16 startRow = row;
    u8 r = 1;
    s32 i;

    if (b != 0) {
        while (tryRow >= 0 && r != 0) {
            for (i = 0; i < 10; i++) {
                if (gStartGrids[gBattle.fighter][tryRow * 10 + i] != 0 && !(gFighters[gBattle.fighter].gridState[tryRow * 10 + i] & 0x40)) {
                    r = 0;
                    break;
                }
            }
            if (r != 0) {
                tryRow--;
            }
        }
    } else {
        while (tryRow <= gFighters[gBattle.fighter].s.gridRow && r != 0) {
            for (i = 0; i < 10; i++) {
                if (gStartGrids[gBattle.fighter][tryRow * 10 + i] != 0 && !(gFighters[gBattle.fighter].gridState[tryRow * 10 + i] & 0x40)) {
                    r = 0;
                    break;
                }
            }
            if (r != 0) {
                if (tryRow + 1 > gFighters[gBattle.fighter].s.gridRow) {
                    tryRow = startRow - 1;
                    break;
                }
                tryRow++;
            }
        }
    }
    return tryRow;
}

/* Can this fighter use the element now? Then its place goes to gPartnerPlaces[partner]. */
s32 gridCanUse(u8 who, u16 element, u8 partner) {
    s16 r = 0;
    Fighter *fighter = &gFighters[who];
    FighterState *state = &gFighters[who].s;
    s32 i;

    for (i = 0; i < 80; i++) {
        if (fighter->grid[i] == element) {
            if (!(gFighters[who].gridState[i] & 0xC1)) {
                gPartnerPlaces[partner] = i;
                r = 1;
            }
            break;
        }
    }
    if (state->gridRow < i / 10) {
        r = 0;
    }
    if (state->stamina < 10) {
        r = 0;
    }
    if (state->status & 0x203000C0) {
        r = 0;
    }
    return r;
}

/* How often an element with a place in the save data can still be used. */
static inline u8 get_count(u16 n) {
    u16 r;

    if (!(n & 1)) {
        r = gSave.gridUses[n >> 1] & 7;
    } else {
        r = (gSave.gridUses[n >> 1] & 0x70) >> 4;
    }
    return r;
}

/* The grids of the turn: which elements can be used, and those that become a combined one. */
void gridPrepare(void) {
    u8 others[2];
    s32 i;
    u8 usable;
    u32 w;
    Element *element;
    Fighter *fighter;

    for (i = 0; i < 3; i++) {
        memmove(gStartGrids[i], gFighters[i].grid, 0xA0);
    }
    switch (gBattle.fighter) {
    case 0:
        others[0] = 1;
        others[1] = 2;
        break;
    case 1:
        others[0] = 0;
        others[1] = 2;
        break;
    case 2:
        others[0] = 0;
        others[1] = 1;
        break;
    }
    fighter = &gFighters[gBattle.fighter];
    for (i = 0; i < 80; i++) {
        if (fighter->grid[i]) {
            element = &gBattleElements[fighter->grid[i]];
            gFighters[gBattle.fighter].gridState[i] &= 0xFF7F;
            if (gFighters[gBattle.fighter].gridState[i] & 0x10) {
                if (get_count(gFighters[gBattle.fighter].gridSave[i]) == 0) {
                    gFighters[gBattle.fighter].gridState[i] |= 1;
                } else {
                    gFighters[gBattle.fighter].gridState[i] &= 0xFFFE;
                }
            }
            if (element->flags & 0x40) {
                gFighters[gBattle.fighter].gridState[i] |= 0x80;
                if (gFieldWholeColor == element->color >> 2 && gSave.summonStars) {
                    gFighters[gBattle.fighter].gridState[i] &= 0xFF7F;
                }
            }
            gFighters[gBattle.fighter].gridState[i] &= 0xFFF1;
            gFighters[gBattle.fighter].gridState[i] |= 2 << gBattle.fighter;
            if (element->partners[0]) {
                usable = gridCanUse(others[0], element->partners[0], 0);
                usable <<= 1;
                usable |= gridCanUse(others[0], element->partners[1], 0);
                usable <<= 1;
                usable |= gridCanUse(others[1], element->partners[0], 1);
                usable <<= 1;
                usable |= gridCanUse(others[1], element->partners[1], 1);
                if ((usable & 0xC) && (usable & 3)) {
                    gStartGrids[others[0]][gPartnerPlaces[0]] = element->all;
                    gFighters[gBattle.fighter].gridState[i] |= 2 << others[0];
                    gStartGrids[others[1]][gPartnerPlaces[1]] = element->all;
                    gFighters[gBattle.fighter].gridState[i] |= 2 << others[1];
                    gStartGrids[gBattle.fighter][i] = element->all;
                    element = &gBattleElements[gStartGrids[gBattle.fighter][i]];
                }
            } else if (element->partner) {
                usable = gridCanUse(others[0], element->partner, 0);
                usable <<= 1;
                usable |= gridCanUse(others[1], element->partner, 1);
                if (usable) {
                    if (usable & 2) {
                        gStartGrids[others[0]][gPartnerPlaces[0]] = element->both;
                        gFighters[gBattle.fighter].gridState[i] |= 2 << others[0];
                    } else {
                        gStartGrids[others[1]][gPartnerPlaces[1]] = element->both;
                        gFighters[gBattle.fighter].gridState[i] |= 2 << others[1];
                    }
                    gStartGrids[gBattle.fighter][i] = element->both;
                    element = &gBattleElements[gStartGrids[gBattle.fighter][i]];
                }
            }
            w = gFighters[gBattle.fighter].s.status >> 8;
            if (w & 0x888888) {
                w >>= (gColorNumber[element->color >> 2] - 1) * 4;
                if (w & 8) {
                    gFighters[gBattle.fighter].gridState[i] |= 0x80;
                }
            }
        }
    }
}

/* Open the element list. */
void gridOpen(void) {
    Battle *battle;

    gridPrepare();
    battle = &gBattle;
    battle->listChanged = 1;
    battle->gridFrom = 1;
    battle->gridRow = gridNearestRow(gFighters[battle->fighter].s.gridRow, 1);
    battle->namedRow = 0xFF;
    battle->helpedColumn = 0xFF;
    battle->listX = 0x153;
    battle->nameStep = 0;
    battle->helpLines = 0;
    battle->listState = 0;
    battle->line = 5;
    gridNearest(1, 1, 0);
    battle->panelFrames[2] = 1;
    battle->panelFrames[1] = 1;
    battle->panelFrames[0] = 1;
    elementLookAtCaster();
}

/* Go to another character and close everything; the new one is returned. */
u8 menuLeave(u8 who, u8 backwards) {
    s32 k = partyNext(who, backwards);

    scriptStart(gFighters[k].s.actor, 1, 0);
    gBattle.menuPage = 0;
    gBattle.choice = 0;
    gHudBoxes[gBattle.fighter].state = 0;
    gHudBoxes[gBattle.fighter].on = 0;
    gWindowStates[gBattle.fighter] = 0;
    gBattle.listReady = 0;
    gBattle.menuChose = 0;
    gBattle.inCombo = 0;
    gBattle.comboBegun = 0;
    gBattle.comboDone = 0;
    gBattle.ncombo = 0;
    cameraScriptStop();
    gBattle.broken = 0;
    return k;
}

/* The buttons that work everywhere: camera, other character (L1, R1). 1 + the new one is returned. */
u8 menuButtons(u8 who) {
    u8 r = 0;
    u8 t = 0;
    u8 k;

    if (gMonsterListStep != 0) {
        return 0;
    }
    if (gBattleButtons[0] == 8) {
        switch (gBattle.menuPage) {
        case 2:
            if (gBattle.choice == 0)
                t = 1;
            break;
        case 3:
            if (gBattle.choice == 1)
                t = 1;
            break;
        }
        if (t) {
            cameraScriptEndByName(0);
            gMiddleView = gMiddleView == 0;
            targetFadeOthers();
        }
    }
    if (gBattle.menuChose != 0) {
        switch (gBattleButtons[0]) {
        case 1:
        case 7:
        case 10:
            k = menuLeave(who, 0);
            if (k != who) {
                r = k + 1;
                menuSound(0x16);
            }
            break;
        case 3:
        case 9:
            k = menuLeave(who, 1);
            if (k != who) {
                r = k + 1;
                menuSound(0x16);
            }
            break;
        }
    }
    return r;
}

/* The menu opens. */
void menuOpen(void) {
    u32 k;

    if (boxOpen(gBattle.fighter, (u16)(gBattleMenuX + 4), (u16)(gBattleMenuY - 4), 0x34, 0x24, 1)) {
        ((void (*)(s32, s32, s32, s32, s32, s32, s32, s32, s32))windowOpen)(gBattle.fighter, (u16)(gBattleMenuX + 4), (u16)(gBattleMenuY - 0x28), 0x34, 0x24, (u16)(gBattleMenuX + 3), (u16)(gBattleMenuY - 5), 0, 0x10);
        gBattle.unused104 = 0;
        gBattle.line = 0;
        gBattle.menuPage += 1;
    }
    gStatusRefresh.v = 1;
    if (gSaveSettings & 1) {
        k = gFighters[gBattle.fighter].menuLine;
        gBattle.line = k;
        gBattle.choice = k;
        if (k >= 4) {
            gFighters[gBattle.fighter].menuLine = 0;
            gBattle.line = 0;
            gBattle.choice = 0;
        }
    }
}

/* A target to start with, chosen as in the view from the side. */
void menuFirstTarget(void) {
    gOldCursorMemory = gMiddleView;
    gMiddleView = 0;
    targetChooseFirst(0x80, 1, gFighters[gBattle.fighter].lastTarget, 1);
    gMiddleView = gOldCursorMemory;
}
#define CANNOT_ACT (0x20300000 | STATUS_SLEEP | STATUS_DOWN) /* frozen, asleep, down, ... */

/* Choosing what to do: attack, element, defend, ... */
void menuChoose(void) {
    s32 battleButton;

    gAttacksWaiting = 0;
    if (gLeaveMenu != 0) {
        gLeaveMenu = 0;
        gBattle.menuNext = menuLeave(gBattle.fighter, 0) + 1;
        return;
    }
    if (gFighters[gBattle.fighter].s.status & CANNOT_ACT) {
        gBattle.menuNext = menuLeave(gBattle.fighter, 0) + 1;
        return;
    }
    if (gBattle.broken - 1 == gBattle.fighter) {
        if (gBattle.resumes != 0) {
            gBattleButtons[0] = 5;
        } else {
            gBattle.comboDone = 0;
            gBattle.ncombo = 0;
        }
    }
    if (gBattle.defending[gBattle.fighter] != 0) {
        gBattleChars[gBattle.fighter].flags &= ~0x200;
        scriptStart(gFighters[gBattle.fighter].s.actor, 1, 0);
    }
    gBattle.defending[gBattle.fighter] = 0;
    gBattle.menuChose = 1;
    gBattle.comboStamina = gFighters[gBattle.fighter].s.stamina + gFighters[gBattle.fighter].timers[0x26] * 10;
    gBattle.cameraShot = 0;
    if (gWindowStates[gBattle.fighter] == 0) {
        gWindowStates[gBattle.fighter] = 2;
    }
    battleButton = gBattleButtons[0];
    if (battleButton == 4) {
    } else if (battleButton < 5) {
    } else if (battleButton == 5) {
        menuFirstTarget();
        if (gBattle.line == 1) {
            listMemoryGet();
            if (gFighters[gBattle.fighter].s.gridRow < 0 || (s16)gridNearestRow(gFighters[gBattle.fighter].s.gridRow, 1) == -1) {
                menuSound(0x18);
                listMemoryFree();
                return;
            }
        }
        if (gBattle.line == 0 || gBattle.line == 1) {
            targetChooseFirst(0x80, 1, gFighters[gBattle.fighter].lastTarget, 1);
            if (gFighters[gBattle.fighter].s.stamina < 10) {
                menuSound(0x18);
                listMemoryFree();
                return;
            }
        }
        cameraScriptStop();
        gBattle.menuChose = 0;
        gBattle.choice = gBattle.line;
        if (gSaveSettings & 1) {
            gFighters[gBattle.fighter].menuLine = gBattle.line;
        }
        gBattle.line = 0;
        if (gBattle.choice == 1) {
            gridOpen();
        }
        if (gBattle.noTarget == 0) {
            gBattle.menuPage++;
            if (gBattle.broken - 1 != gBattle.fighter) {
                menuSound(8);
            }
        }
    }
}

/* FAKE: called with one more argument, which is not used */
#define AIM ((void (*)(u8, s32, u8, s32))targetMove)

/* Choosing the target of a combo. */
void menuComboTarget(void) {
    u8 n = 0;

    if (gDevEndlessElements != 0) {
        gFighters[gBattle.fighter].s.gridRow = gFighters[gBattle.fighter].s.topRow;
    }
    if (gFighters[gBattle.fighter].s.stamina >= 10) {
        if (gBattle.broken - 1 == gBattle.fighter && gBattle.resumes != 0) {
            gBattleButtons[0] = 5;
            gBattle.target = gBattle.brokenTarget;
        }
        gHudBoxes[gBattle.fighter].on = 0;
        gWindowStates[gBattle.fighter] = 0;
        gBattle.cameraShot = 1;
        switch (gBattleButtons[0]) {
        case 9:
            n++;
        case 10:
            n++;
        case 6: /* no */
            gCameraTarget = 0xFF;
            gBattle.cameraShot = 0;
            gBattle.menuPage--;
            gBattle.line = gBattle.choice;
            if (n != 0) {
                gBattle.menuNext = menuLeave(gBattle.fighter, n - 1) + 1;
            } else {
                gHudBoxes[gBattle.fighter].on = 1;
                gWindowStates[gBattle.fighter] = 1;
            }
            menuSound(6);
            gBattle.broken = 0;
            targetFadeNobody();
            break;
        case 5: /* yes */
            if (gBattle.broken - 1 != gBattle.fighter) {
                menuSound(0x28);
                gBattle.broken = 0;
            } else if (gBattle.brokenTarget != gBattle.target) {
                gBattle.broken = 0;
            }
            gCommands[0].kind = 0;
            turnBegin(1);
            gBattle.menuPage++;
            gHudBoxes[gBattle.fighter].on = 1;
            gWindowStates[gBattle.fighter] = 1;
            actionSetFighters(fighterBit(gBattle.fighter), fighterBit(gBattle.target));
            gAction.kind = 1;
            gBattleChars[gBattle.fighter].motion = 0x80;
            gAction.which = 0;
            if (gBattle.broken - 1 != gBattle.fighter) {
                comboChances(gComboStarts);
            }
            targetCamera();
            gFighters[gBattle.fighter].lastTarget = gBattle.target;
            gCameraTarget = 0xFF;
            targetFadeNobody();
            break;
        case 1:
            AIM(gBattle.target, 0x80, 0, 1);
            menuSound(1);
            break;
        case 3:
            AIM(gBattle.target, 0x80, 1, 1);
            menuSound(1);
            break;
        case 2:
        case 4:
        case 7:
        case 8:
            break;
        }
    }
}

/* The shapes of the combo start again when there is no room for the next one. */
void comboDrawRestart(void) {
    s32 i, n;

    for (n = i = 0; i < gBattle.ncombo; i++) {
        n += gBattle.comboAttacks[i] + 1;
    }
    if (n >= 8) {
        gBattle.ncombo = 0;
        gBattle.comboDone = 0;
    }
}

/* In a combo: attack 1 to 3, or the element grid (line 3); the combo waits meanwhile. */
void menuCombo(void) {
    u8 n, attacks, old;
    s16 cost;

    n = 0;
    attacks = 1;
    gComboTried = 1;
    switch (gBattleButtons[0]) {
    case 3:
    case 9:
        n++;
    case 1:
    case 10:
        n++;
    case 6: /* no */
        if (gBattle.ncommands < 0 && gBattle.idle) {
            gBattle.menuPage -= 2;
            gBattle.line = gBattle.choice;
            menuWaitForAction(1, 0);
            gBattle.cameraShot = 0;
            gBattle.resumes = 0;
            if (n) {
                gBattle.menuNext = menuLeave(gBattle.fighter, n - 1) + 1;
                menuSound(0x16);
            } else {
                menuSound(6);
            }
        }
        break;
    case 5: /* yes */
        if (gAttackScripts == 0 && filesLoading() == 0) {
            if (gBattle.line == 3) {
                if (gFighters[gBattle.fighter].s.gridRow >= 0 && gFighters[gBattle.fighter].s.stamina) {
                    if ((s16)gridNearestRow(gFighters[gBattle.fighter].s.gridRow, 1) == -1) {
                        menuSound(0x18);
                    } else if (gBattle.idle && gBattle.ncommands < 0) {
                        listMemoryGet();
                        menuSound(8);
                        gBattle.menuChose = 0;
                        gBattle.line = 0;
                        gBattle.inCombo = 1;
                        gridOpen();
                        gBattle.choice = 1;
                        gBattle.menuPage--;
                        gComboTarget = gBattle.target;
                        gComboTargets = gBattle.targetBits;
                    }
                } else {
                    menuSound(0x18);
                }
            } else if (gBattle.ncommands < 3 && gBattle.ncommands != -2) {
                cost = (gBattle.line + 1) * 10;
                if (gFighters[gBattle.fighter].s.status & STATUS_FATIGUE) {
                    cost = cost * 500 / 400;
                }
                if (gBattle.comboStamina >= cost) {
                    old = gMiddleView;
                    gMiddleView = 0;
                    actionClear();
                    targetChooseFirst(0x80, 1, gFighters[gBattle.fighter].lastTarget, 1);
                    actionSetFighters(fighterBit(gBattle.fighter), fighterBit(gBattle.target));
                    if (gFighters[gBattle.target].c.hp == 0 || (gFighters[gBattle.target].c.status & STATUS_DOWN)) {
                        gBattle.menuPage = 1;
                        attacks = 0;
                    }
                    gMiddleView = old;
                    if (attacks) {
                        gComboUsed |= 1;
                        menuSound((u16)(0x27 - gBattle.line));
                        gBattle.comboBegun = 1;
                        gBattleChars[gBattle.fighter].effect = 0;
                        gBattle.ncommands++;
                        gCommands[gBattle.ncommands].kind = 0;
                        gAttacksWaiting++;
                        gCommands[gBattle.ncommands].which = gBattle.line;
                        comboDrawRestart();
                        gBattle.comboAttacks[gBattle.ncombo] = gBattle.line;
                        gBattle.ncombo++;
                        gBattle.comboStamina -= cost;
                    }
                } else {
                    menuSound(0x18);
                }
            }
        }
        break;
    }
    if (gFighters[gBattle.fighter].s.stamina < 10) {
        gBattle.menuPage += 2;
    }
}

/* After the last attack of a combo: wait until it is over. */
void menuComboWait(void) {
    if (gAttackScripts == 0) {
        u8 *t = gWindowStates;
        Battle *battle = &gBattle;

        t[battle->fighter] = 0;
        if (battle->ncommands < 0 && battle->idle) {
            menuWaitForAction(0, 1);
            battle->cameraShot = 0;
            battle->menuPage++;
        }
    }
}

/* The turn goes to the next one. */
void menuComboEnd(void) {
    if (!gAttackScripts) {
        gBattle.menuNext = menuLeave(gBattle.fighter, 0) + 1;
        menuSound(0x16);
    }
}

/* Has this row of the grid an element that is left? */
u8 gridRowHasElement(u8 row) {
    s32 i;
    u8 r = 0;

    if (gFighters[gBattle.fighter].s.gridRow >= row) {
        for (i = 0; i < 10; i++) {
            if (gStartGrids[gBattle.fighter][row * 10 + i] != 0 && !(gFighters[gBattle.fighter].gridState[row * 10 + i] & 0x40)) {
                r = 1;
                break;
            }
        }
    }
    return r;
}

/* The element grid; back goes to where it was opened: the menu or the combo. */
void menuGrid(void) {
    u8 tbl[8];
    s32 i;
    u8 n;
    s32 cnt;
    s16 old;
    Battle *battle = &gBattle;

    n = 0;
    gHudBoxes[battle->fighter].on = 0;
    gWindowStates[battle->fighter] = 0;
    switch (gBattleButtons[0]) {
    case 6: /* no */
        if (battle->listState == 0) {
            cameraScriptStop();
            battle->helpLines = 0;
            gridOpen();
            if (gBattle.inCombo) {
                gBattle.inCombo = 0;
                gBattle.choice = 0;
                gBattle.line = 0;
                gBattle.target = gComboTarget;
                gBattle.targetBits = gComboTargets;
                gBattle.menuPage++;
                fighterTurnTo(gBattle.fighter, gComboTarget);
                cameraScriptStartByName(gCameraScriptName);
            } else {
                battle->listReady = 0;
                gBattle.menuPage--;
                gBattle.line = gBattle.choice;
                gBattle.cameraShot = 0;
                cameraScriptStop();
            }
            battle->listReady = 0;
            gHudBoxes[gBattle.fighter].on = 1;
            gWindowStates[gBattle.fighter] = 1;
            menuSound(6);
            listMemoryFree();
        }
        break;
    case 5: /* yes */
        if (battle->listState == 0) {
            gGridPlace = gBattle.line + gBattle.gridRow * 10;
            if (!(gFighters[gBattle.fighter].gridState[gGridPlace] & 0x81)) {
                battle->element = gStartGrids[gBattle.fighter][gGridPlace];
                if (targetChooseFirst(({ Element *t = gBattleElements; t + battle->element; })->target, ({ Element *t = gBattleElements; t + battle->element; })->flags, gFighters[gBattle.fighter].lastTarget, 1) == 0) {
                    battle->helpLines = 0;
                    gBattle.menuPage++;
                    cameraScriptStop();
                    menuSound(0x17);
                } else {
                    menuSound(0x18);
                }
            } else {
                menuSound(0x18);
            }
        }
        break;
    case 1:
        if (battle->listState == 0) {
            for (i = 0; i < 8; i++) {
                tbl[i] = gridRowHasElement(i);
            }
            if (battle->gridRow + 1 >= 8) {
                for (i = 0; i < 8; i++) {
                    if (tbl[i]) {
                        battle->gridRow = i;
                        n = 1;
                        break;
                    }
                }
            } else if (tbl[battle->gridRow + 1] == 0) {
                for (i = battle->gridRow + 1; i < 8; i++) {
                    if (tbl[i]) {
                        battle->gridRow = i;
                        n = 1;
                        break;
                    }
                }
                if (n == 0) {
                    for (i = 0; i < 8; i++) {
                        if (tbl[i]) {
                            battle->gridRow = i;
                            n = 1;
                            break;
                        }
                    }
                }
            } else {
                battle->gridRow++;
                n = 1;
            }
            if (n) {
                battle->helpedColumn = 0xFF;
                battle->slideStep = 0;
                battle->gridFrom = 1;
                battle->listChanged = 1;
                gridNearest(1, 1, 0);
                battle->helpLines = 0;
                menuSound(0xC);
            } else {
                menuSound(0x18);
            }
        }
        break;
    case 3:
        if (battle->listState == 0) {
            for (i = 0; i < 8; i++) {
                tbl[i] = gridRowHasElement(i);
            }
            if (battle->gridRow - 1 < 0) {
                for (i = 7; i >= 0; i--) {
                    if (tbl[i]) {
                        battle->gridRow = i;
                        n = 1;
                        break;
                    }
                }
            } else if (tbl[battle->gridRow - 1] == 0) {
                for (i = battle->gridRow - 1; i >= 0; i--) {
                    if (tbl[i]) {
                        battle->gridRow = i;
                        n = 1;
                        break;
                    }
                }
                if (n == 0) {
                    for (i = 7; i >= 0; i--) {
                        if (tbl[i]) {
                            battle->gridRow = i;
                            n = 1;
                            break;
                        }
                    }
                }
            } else {
                battle->gridRow--;
                n = 1;
            }
            if (n) {
                battle->helpedColumn = 0xFF;
                battle->slideStep = 0;
                battle->gridFrom = 0;
                battle->listChanged = 1;
                gridNearest(1, 1, 0);
                battle->helpLines = 0;
                menuSound(0xC);
            } else {
                menuSound(0x18);
            }
        }
        break;
    case 2:
        if (battle->listState == 0) {
            old = gBattle.line;
            gridNearest(1, 0, 1);
            if (old != gBattle.line) {
                battle->helpLines = 0;
                menuSound(0xF);
            }
        }
        break;
    case 4:
        if (battle->listState == 0) {
            old = gBattle.line;
            gridNearest(0, 0, 1);
            if (old != gBattle.line) {
                battle->helpLines = 0;
                menuSound(0xF);
            }
        }
        break;
    }
    cnt = i = 0;
    gBattle.panelFrames[0] = gBattle.panelFrames[1] = gBattle.panelFrames[2] = 1;
    while (i < 3) {
        i++;
        if (hasFighterBit(gFighters[gBattle.fighter].gridState[gBattle.gridRow * 10 + gBattle.line], i)) {
            cnt++;
        }
    }
    for (i = 0; i < 3; i++) {
        if (hasFighterBit(gFighters[gBattle.fighter].gridState[gBattle.gridRow * 10 + gBattle.line], i + 1)) {
            switch (cnt) {
            case 1:
                gBattle.panelFrames[i] = 2;
                break;
            case 2:
                gBattle.panelFrames[i] = 0xA;
                break;
            case 3:
                gBattle.panelFrames[i] = 0xB;
                break;
            }
        }
    }
}

/* Choosing the target of an element, which is then used up. */
void menuElementTarget(void) {
    Element *element;
    u8 v, isLowHalf;
    u32 usesLeft;
    u8 n;
    s32 w;
    u16 t;

    gChosenElement = gStartGrids[gBattle.fighter][gBattle.gridRow * 0xA + gBattle.line];
    if (gChosenElement == 0xEE) {
        monsterListMenu();
        return;
    }
    element = &gBattleElements[gChosenElement];
    v = element->target;
    w = element->flags;
    gBattle.cameraShot = (v & 0x10) ? 2 : 1;
    switch (gBattleButtons[0]) {
    case 6: /* no */
        gCameraTarget = 0xFF;
        gBattle.menuPage--;
        elementLookAtCaster();
        gBattle.helpedColumn = 0xFF;
        gBattle.cameraShot = 5;
        menuSound(6);
        break;
    case 5: /* yes */
        gCameraTarget = 0xFF;
        if (gFighters[gBattle.fighter].gridState[gGridPlace] & 0x10) {
            t = gFighters[gBattle.fighter].gridSave[gGridPlace];
            {
                u32 g = t;

                if (!(g & 1)) {
                    isLowHalf = 1;
                    n = gSave.gridUses[g >> 1] & 7;
                    usesLeft = (u8)n;
                } else {
                    isLowHalf = 0;
                    n = gSave.gridUses[g >> 1] & 0x70;
                    usesLeft = n >> 4;
                }
            }
            if (n)
                n = 1; /* FAKE: leaves no code, keeps n alive */
            if (usesLeft == 1) {
                gFighters[gBattle.fighter].gridState[gGridPlace] |= 1;
            }
            if (isLowHalf) {
                gSave.gridUses[t >> 1] = (gSave.gridUses[t >> 1] & 0x70) | ((gSave.gridUses[t >> 1] & 7) - 1);
            } else {
                gSave.gridUses[t >> 1] = (gSave.gridUses[t >> 1] & 7) | ((gSave.gridUses[t >> 1] & 0x70) - 0x10);
            }
        } else {
            gFighters[gBattle.fighter].gridState[gGridPlace] |= 1;
        }
        if (gDevEndlessElements)
            gFighters[gBattle.fighter].gridState[gGridPlace] &= 0xFFFE;
        menuSound(0x28);
        if (gBattle.inCombo)
            menuWaitForAction(1, 0);
        gBattle.cameraShot = 5;
        gBattle.menuPage++;
        targetFadeNobody();
        break;
    case 1:
        if (!(v & 0x10)) {
            AIM(gBattle.target, v, 0, w);
            menuSound(1);
        }
        break;
    case 3:
        if (!(v & 0x10)) {
            AIM(gBattle.target, v, 1, w);
            menuSound(1);
        }
        break;
    }
}

/* The element is cast. */
void menuElementCast(void) {
    u8 mayCast = 1;
    u16 t;

    if (gAttackScripts == 0) {
        turnBegin(1);
        gBattle.cameraShot = 5;
        if (gChosenElement == 0xEE) {
            mayCast = 0;
            t = fighterBit(gBattle.target);
        }
        if (mayCast != 0) {
            Element *element = &gBattleElements[gStartGrids[gBattle.fighter][gGridPlace]];
            u8 target = element->target;

            if (element->flags & 0x40) {
                gSave.summonStars--;
            }
            if (target & 0x10) {
                t = gBattle.targetBits;
            } else {
                t = fighterBit(gBattle.target);
            }
        }
        actionSetFighters(fighterBit(gBattle.fighter), t);
        gBattle.ncommands++;
        gCommands[gBattle.ncommands].kind = 1;
        if (gBattleTest.on != 0 && gBattleTest.mode == 2 && gBattleTest.element != 0) {
            gCommands[gBattle.ncommands].which = gBattleTest.element;
        } else {
            gCommands[gBattle.ncommands].which = gStartGrids[gBattle.fighter][gGridPlace];
        }
        gBattle.broken = 0;
        gDisplayOn = 0;
        gBattle.menuPage++;
    }
}

/* Wait until the element is over. */
void menuElementWait(void) {
    Battle *battle = &gBattle;

    if (battle->ncommands < 0 && battle->idle) {
        gDisplayOn = 1;
        gUsedElementShown = 0;
        if (!battle->fieldStep) {
            battle->fieldStep = 1;
        }
        if (battle->fieldStep == battle->fieldSteps) {
            fieldColorsReset();
            battle->menuPage++;
        }
    }
}

/* Look at the start angles again and give the turn to the next one, a frame later. */
void menuElementEnd(void) {
    s32 i;
    Battle *battle;

    gridOpen();
    for (i = 0; i < 9; i++) {
        if (fighterIsAlive(i)) {
            gFighters[i].s.actor->rot.vy = gFighters[i].s.homeAngle << 6;
        }
    }
    battle = &gBattle;
    battle->cameraShot = 5;
    if (gMenuElementEnded) {
        battle->menuNext = menuLeave(battle->fighter, 0) + 1;
        menuSound(0x16);
        gMenuElementEnded = 0;
    } else {
        gMenuElementEnded = 1;
    }
}

extern u8 gBattleTarget; /* FAKE: gBattle.target, with its own address */

/* Defend. */
void menuDefend(void) {
    s32 i;
    u8 n = 0;

    gBattle.comboBonus[0] = 0;
    comboChances(1);
    gCommands[0].kind = 2;
    if (finishAction() != 0) {
        gBattleChars[gBattle.fighter].flags |= 0x200;
    } else {
        charBits(gBattle.fighter).status = gFighters[gBattle.fighter].c.itemStatus | gFighters[gBattle.fighter].c.status;
        charBits(gBattle.fighter).status2 = gFighters[gBattle.fighter].c.itemStatus2 | gFighters[gBattle.fighter].c.status2;
    }
    scriptStart(gFighters[gBattle.fighter].s.actor, 1, 0);
    gBattle.menuPage += 4;
    gBattle.defending[gBattle.fighter] = 1;
    for (i = 0; i < 3; i++) {
        if (fighterIsAlive(i) == 0) {
            n++;
        } else if (gFighters[i].s.status & (CANNOT_ACT & ~STATUS_DOWN)) {
            n++;
        } else if (gBattle.defending[i] != 0) {
            n++;
        } else if (gFighters[i].s.stamina < 10) {
            n++;
        }
    }
    if (n == 3) {
        timePass();
    }
    gStatusRefresh.v = 1;
    gBattleTarget = 0xFF;
}

/* After defending: the turn goes to the next one. */
void menuDefendEnd(void) {
    gBattle.menuNext = menuLeave(gBattle.fighter, 0) + 1;
    menuSound(0x16);
}

/* Run away. */
void menuRun(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (fighterIsAlive(i))
            scriptStart(gFighters[i].s.actor, 7, 0);
    }
    soundPlayByName(0x637365, 0x800000, 0x80, 0x7F);
    gMayEnd = 1;
    gBattle.runsAway = 1;
    if (gElementField.hasStolen) {
        gMessage = &gMessages[gMessageNext & 0xF];
        gMessage->text = 5;
        gMessage->stage = 1;
        gElementField.endWait = 0x50;
        gElementField.hasStolen = 0;
        gMessageNext++;
    }
}

/* Can this party member act now? */
s32 partyCanAct(u8 member) {
    s32 r = 0;

    if (gBattleParty[member] != 0xFF) {
        Fighter *t = gFighters;
        Fighter *fighter = &t[member];

        if (!(fighter->s.status & CANNOT_ACT)) {
            r = fighter->s.stamina >= 10;
        }
    }
    return r;
}

/* Next (back = 0) or previous (back = 1) party member that can act. */
s32 partyNext(s32 from, u8 back) {
    s32 i = from;
    u8 n = 0;

    switch (back) {
    case 0:
        for (; n < 3; n++) {
            i++;
            if (i >= 3) {
                i = 0;
            }
            if ((u8)partyCanAct(i)) {
                break;
            }
        }
        break;
    case 1:
        for (; n < 3; n++) {
            i--;
            if (i < 0) {
                i = 2;
            }
            if ((u8)partyCanAct(i)) {
                break;
            }
        }
        break;
    }
    if (n == 3) {
        timePass();
        i = from;
    }
    return i;
}

/* Open a box at x, y with size w, h; 1 once it is open. */
u8 boxOpenBy(u8 box, u16 x, u16 y, u16 w, u16 h, u8 grows, s32 speed) {
    HudBox *hudBox = &gHudBoxes[box];
    s32 r = 0;

    switch (hudBox->state) {
    case 0: /* FAKE: the empty loops */
        do {
            do {
                hudBox->w = w;
                hudBox->h = h;
                hudBox->x = x;
                hudBox->y = y;
                hudBox->speed = speed;
                if (hudBox->w > hudBox->h) {
                    hudBox->stepW = 0x100;
                    hudBox->stepH = (hudBox->h << 8) / hudBox->w;
                } else {
                    hudBox->stepW = (hudBox->w << 8) / hudBox->h;
                    hudBox->stepH = 0x100;
                }
                hudBox->nowW = 0;
                hudBox->nowH = 0;
                hudBox->grows = grows;
                hudBox->state = 1;
                hudBox->on = 1;
            } while (0);
        } while (0);
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}

/* ... with the usual speed, ... */
u8 boxOpen(u8 box, u16 x, u16 y, u16 w, u16 h, u8 grows) {
    return boxOpenBy(box, x, y, w, h, grows, 4);
}

/* ... and faster. */
u8 boxOpenFast(u8 box, u16 x, u16 y, u16 w, u16 h, u8 grows) {
    return boxOpenBy(box, x, y, w, h, grows, 0x10);
}

/* The opening is over: the battle begins. */
u8 battleBegin(void) {
    s32 i;
    s32 one;

    bgDecoreOff();
    i = 0;
    one = 1;
    gBattle.running = one;
    gBattleScripts->vars[0x2E] = 0;
    statusCombineAll();
    do {
        lockElementsByStatus(i);
        i += 1;
    } while (i < 3);
    gPanelsHideInScenes = 0;
    gBattle.soundsOn = 1;
    menuSound(0x16);
    return 0;
}
