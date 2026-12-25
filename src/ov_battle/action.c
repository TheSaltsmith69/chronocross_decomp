#include "battle.h"
#include "ov_battle/battle_parts.h"

/* An action from its hits to its end. */

/* Start with an empty BattleHit. */
void hitClear(void) {
    s32 i;
    u16 v = 0xFFFF;

    for (i = 8; i >= 0; i--) {
        gBattleChars[i].damage = v;
    }
    bzero(&gHit, 0xA4);
    gHit.partners[2] = 0xFF;
    gHit.partners[1] = 0xFF;
    gHit.partners[0] = 0xFF;
}
/* What a hit needs of the target (ofTarget 1) or of who acts (0): attack, defense, ... with equipment, status and
 * colors. A percentage is always rounded up. */
void hitGather(u8 ofTarget) {
    s32 i, colorBits, n, powerMore;
    s16 v;
    s16 k;
    Fighter *r;
    Character *character;
    FighterStats *stats;

    if (ofTarget) {
        u8 *z;
        Fighter *r;
        Character *character;
        FighterStats *stats;

        for (i = 6, z = (u8 *)&gHit + i; i >= 0; i--, z--) {
            z[0x8F] = 0;
        }
        r = gHit.to = &gFighters[gHit.target];
        character = gHit.toChar = &gFighters[gHit.target].c;
        stats = gHit.toStats = &gFighters[gHit.target].stats;
        gHit.toTimers = (StatusTimers *)gFighters[gHit.target].timers;
        gHit.toStatus[0] = character->itemStatus | character->status;
        gHit.toStatus[1] = character->itemStatus2 | character->status2;
        gHit.ndefense = character->resistance + 1;
        v = stats->defense * stats->percent[2];
        gHit.defense = v / 100;
        if ((s16)(v % 100)) {
            gHit.defense++;
        }
        gHit.nmagicDefense = character->magicResistance + 1;
        v = stats->magicDefense * stats->percent[5];
        gHit.magicDefense = v / 100;
        if ((s16)(v % 100)) {
            gHit.magicDefense++;
        }
        if (gHit.toStatus[0] & 0x4008) {
            gHit.defense = gHit.defense * 300 / 400;
            if (gHit.toStatus[0] & 8) {
                gHit.magicDefense = gHit.magicDefense * 300 / 400;
            }
        }
        v = stats->evade * stats->percent[3];
        gHit.evade = v / 100;
        if ((s16)(v % 100)) {
            gHit.evade++;
        }
        if (charBits(gHit.who).fullSet) {
            gHit.evade = gHit.evade * 125 / 100;
        }
        if (gHit.toStatus[0] & 0x2000000) {
            gHit.evade /= 2;
        }
        if (gHit.toStatus[0] & STATUS_SLEEP) {
            gHit.evade = 0;
        }
        gHit.targetElement = character->element;
        gHit.immune[0] = stats->immune0;
        gHit.immune[1] = stats->immune1;
        gHit.weak[0] = character->weak0;
        gHit.weak[1] = character->weak1;
        colorBits = character->element >> 2;
        gHit.toColor = gColorNumber[colorBits] - 1;
        gHit.targetColors[gHit.toColor] = 1;
        gHit.absorbs = 0;
        if (character->element & 2) {
            gHit.absorbs = character->element & 0xFC;
        }
        if (r->items[1].color & 2) {
            gHit.absorbs |= r->items[1].color;
        }
        gHit.resists = stats->resists;
        gHit.time = character->statusTime + (u8)gFighterBonuses[gHit.target].statusTime;
        gHit.resisted = gHit.critical = 0;
        gHit.colors = 1000;
        return;
    }
    for (i = 0; i < 7; i++) {
        gHit.attackColors[i] = 0;
        gHit.fieldColors[i] = 0;
    }
    r = gHit.by = &gFighters[gHit.who];
    character = gHit.byChar = &gFighters[gHit.who].c;
    stats = gHit.byStats = &gFighters[gHit.who].stats;
    gHit.byTimers = (StatusTimers *)gFighters[gHit.who].timers;
    gHit.byStatus[0] = character->itemStatus | character->status;
    gHit.byStatus[1] = character->itemStatus2 | character->status2;
    gHit.nattack = character->strength + 1;
    k = (gHit.byStatus[1] >> 29) * 10 + 100;
    v = stats->attack * stats->percent[0];
    gHit.attack = v / 100;
    if ((s16)(v % 100)) {
        gHit.attack++;
    }
    v = gHit.attack * k;
    gHit.attack = v / 100;
    if ((s16)(v % 100)) {
        gHit.attack++;
    }
    if (charBits(gHit.who).fullSet) {
        gHit.attack *= 2;
    }
    gHit.nmagic = character->magic + 1;
    v = stats->magic * stats->percent[4];
    gHit.magic = v / 100;
    if ((s16)(v % 100)) {
        gHit.magic++;
    }
    if (gHit.byStatus[0] & 0x10) {
        gHit.attack = gHit.attack * 300 / 400;
        gHit.magic = gHit.magic * 300 / 400;
    }
    gHit.targetElement = character->element;
    colorBits = character->element >> 2;
    gHit.attackColors[gColorNumber[colorBits] - 1] = 1;
    if (gBattle.kind == 1) {
        colorBits = gHit.element->color >> 2;
        if (colorBits == 0x3F) {
            colorBits = 0x21;
        }
    } else {
        colorBits = gHit.byStatus[1] & 0x3F;
        if (colorBits == 0) {
            colorBits = character->element >> 2;
        }
    }
    gHit.color = gColorNumber[colorBits] - 1;
    for (i = 0; i < 3; i++) {
        gHit.attackColors[gColorNumber[colorBits] - 1]++;
        gHit.fieldColors[gColorNumber[gFieldColors[i * 4]] - 1]++;
    }
    gHit.goodAgainst = r->items[0].immune1;
    for (i = 0; i < 3; i++) {
        if (r->items[i + 2].weaponKind & 0x10) {
            gHit.goodAgainst |= gHit.by->items[i + 2].immune1;
        }
    }
    gHit.casterTime = character->statusTime + (u8)gFighterBonuses[gHit.who].statusTime;
    gHit.criticalRange = 0xE;
    if (gBattle.kind == 1) {
        gHit.power = 1000;
        if (gHit.who < 3) {
            n = gFighters[gBattle.fighter].gridState[gGridPlace];
            colorBits = (n & 0x700);
            if (colorBits) {
                powerMore = n & 0x8000 ? 0x7D : -0x7D;
                colorBits = (u32)colorBits >> 8;
                for (i = 0; i < colorBits; i++) {
                    gHit.power += powerMore;
                }
            }
        }
    } else if (gHit.who < 3) {
        switch (gBattle.which) {
        case 0:
            gHit.power = 10;
            break;
        case 1:
            gHit.power = 0x19;
            break;
        case 2:
            gHit.power = 0x28;
            gHit.criticalRange = 0xF;
            break;
        }
    } else {
        switch (gBattle.which) {
        case 0:
            gHit.power = 10;
            break;
        case 1:
            gHit.power = 0xC;
            break;
        case 2:
            gHit.power = 0xF;
            gHit.criticalRange = 0xF;
            break;
        }
    }
    gBattleChars[gHit.who].hitKind = 0xFF;
}

/* Status of those who take part: from the equipment and in this battle. */
void statusCombineAll(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (hasFighterBit(gTakingPart, i)) {
            gFighters[i].s.status = gFighters[i].c.itemStatus | gFighters[i].c.status;
            gFighters[i].s.status2 = gFighters[i].c.itemStatus2 | gFighters[i].c.status2;
        }
    }
}

/* Lock the elements of the colors that a status of the fighter forbids. */
s32 lockElementsByStatus(s32 who) {
    u8 fighter = who;
    s32 i, j;
    u8 color;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            if (gStartGrids[fighter][i * 10 + j] != 0) {
                s32 v = gStartGrids[fighter][i * 10 + j];
                Element *element = &gBattleElements[v];

                color = element->color >> 2;
                if ((element->color >> 2) != 0x3F) {
                    s32 t = color;

                    if (gFighters[fighter].s.status & gColorLocks[gColorNumber[t]]) {
                        gFighters[fighter].gridState[i * 10 + j] |= 0x80;
                    } else {
                        gFighters[fighter].gridState[i * 10 + j] &= 0xFF7F;
                    }
                }
            }
        }
    }
}

/* Chances of the three attacks: attack 1 to 3 raise them in a combo; begins: a new combo. */
void comboChances(u8 begins) {
    s16 chances[3];
    s32 i, j;
    u8 k = gComboGoesOn;

    if (gCommands[0].kind & 0x7FFF) {
        return;
    }
    if (begins != 0) {
        gBattle.comboBonus[0] = 0;
    } else {
        if (k != 0) {
            return;
        }
        gBattle.comboBonus[0] += gComboSteps[gAction.which];
    }
    for (i = 0; i < 3; i++) {
        chances[i] = gFighters[gBattle.fighter].stats.hits[i] * gFighters[gBattle.fighter].stats.percent[1] / 100;
        if (chances[i] >= 100) {
            chances[i] = 99;
        }
        chances[i] -= gFighters[gBattle.target].c.agility * gFighters[gBattle.target].stats.percent[3] / 100;
        if (chances[i] < 0) {
            chances[i] = 0;
        }
        for (j = 0; j < gBattle.comboBonus[0]; j++) {
            chances[i] += (gComboLimits[i] - chances[i]) * gComboSpeeds[i] / 100;
            if (chances[i] >= 100) {
                chances[i] = 99;
            }
        }
        gBattle.chances[i] = chances[i];
        if (gFighters[gBattle.fighter].s.status2 & 0x1000) {
            gBattle.chances[i] = 99;
        }
        if (gFighters[gBattle.fighter].s.status & 0x20000) {
            gBattle.chances[i] /= 2;
        }
    }
    gBattle.stealChance = gBattle.chances[2];
}

/* Less 1 + the row that the element has in the grid of who. */
s16 gridLevelCost(u16 element, u8 who) {
    s32 i;
    s32 r;

    for (i = 0; i < 0x50; i++) {
        if (element == gStartGrids[who][i]) {
            r = i / 10 + 1;
            break;
        }
    }
    return -r;
}

/* This fighter is down. */
void fighterFalls(u8 who) {
    Fighter *base = gFighters;
    Fighter *fighter = &base[who];

    if ((u16)fighter->s.staysWhenDown == 0)
        gBattleChars[who].flags |= 1;
    fighter->c.status |= 0x80;
    if (who < 3) {
        gBattleChars[who].flags &= ~0x200;
        fighter->c.status &= 0x400480;
        fighter->c.status2 &= 0x1FE00000;
        gBattle.defending[who] = 0;
        if (gHit.target == who)
            gBattleScripts->orderDropped = 1;
        gBattleScripts->running[who + 1] = 0xFF;
    }
}

/* n less to wait for those of the party who take part. The loop over the monsters does nothing. */
void partyWaitLess(s16 n) {
    s32 i;

    for (i = 3; i < 9; i++) {
        if (gFighterStates[i].s.wait <= 0) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (hasFighterBit(gTakingPart, i) != 0) {
            gFighterStates[i].s.wait -= n;
            if (gFighterStates[i].s.wait < 0) {
                gFighterStates[i].s.wait = 0;
            }
        }
    }
}

/* FAKE: gFighters with the four status words of Character as an array; gcc orders the addresses by it. */
typedef union {
    Fighter f;

    struct {
        u8 pad0[0xA8];
        u32 status[4];
    } s;
} StatusFighter;
extern StatusFighter statusFighters[] asm("gFighters");
#define fighterStatus(i, k) (statusFighters[i].s.status[k])

/* After an action: stamina, damage by poison and healing, level of the grid, and status runs out. 0: somebody is down. */
u8 finishAction(void) {
    s32 w[2];
    s16 step;
    u8 ret;
    s32 i, j, k;
    s16 level, levels;
    u8 b, flag;
    s16 mayAct;
    s32 vigor;
    s16 stamina, v;
    FighterState *state;

    flag = 0;
    ret = 1;
    levels = 0;
    b = gHit.miss;
    state = &statusFighters[gBattle.fighter].f.s;
    vigor = state->status2 & STATUS2_VIGORA;
    mayAct = vigor == 0;
    switch (gCommands[0].kind & 0x7FFF) {
    case 0:
        levels = level = step = gCommands[0].which + 1;
        stamina = step * 10;
        if (vigor) {
            u8 x = statusFighters[gBattle.fighter].f.timers[0x26];

            if (x < step) {
                stamina = (step - x) * 10;
                mayAct = 1;
            }
        }
        if (state->status & STATUS_FATIGUE) {
            stamina = stamina * 500 / 400;
        }
        state->stamina -= stamina * mayAct;
        if (state->stamina < 0) {
            state->stamina = 0;
        }
        break;
    case 1:
        step = 1;
        level = 7;
        levels = ~gBattle.gridRow;
        if (gHit.partners[0] != 0xFF) {
            flag = 1;
            for (i = 0; i < 3; i++) {
                if (gHit.partners[i] != 0xFF) {
                    {
                        s32 t = statusFighters[gHit.partners[i]].f.s.status2;

                        t &= STATUS2_VIGORA;
                        j = t == 0;
                    }
                    statusFighters[gHit.partners[i]].f.s.stamina -= j * 70;
                    if (gDevEndlessElements || gDevMachine) {
                        statusFighters[gHit.partners[i]].f.s.stamina = 0x46;
                    }
                }
            }
        } else {
            state->stamina -= mayAct * 70;
        }
        break;
    case 2:
        level = 1;
        step = 1;
        state->stamina += 10;
        if (state->stamina >= 0x46) {
            state->stamina = 0x46;
        }
        b = 1;
        break;
    default:
        step = 1;
        b = 1;
        break;
    }
    for (i = 0; i < 9; i++) {
        if ((fighterStatus(i, 0) | fighterStatus(i, 2)) & 1) {
            if (i < 3) {
                statusFighters[i].f.c.hp -= level;
                if (statusFighters[i].f.c.hp <= 0) {
                    statusFighters[i].f.c.hp = 0;
                    fighterStatus(i, 2) = (fighterStatus(i, 2) | 0x80) & 0xFFFE;
                    statusFighters[i].f.s.actor->signal = 8;
                    gBattleChars[i].flags &= ~0x1000;
                    actorClearFlags(statusFighters[i].f.s.actor, ACTOR_BLINKS);
                    actorSetEyes(statusFighters[i].f.s.actor, 2);
                    if (i != gBattle.fighter) {
                        scriptStart(statusFighters[i].f.s.actor, 1, 0);
                    }
                    statusFighters[i].f.s.stamina = 0;
                    if (statusFighters[i].f.s.staysWhenDown == 0) {
                        gBattleChars[i].flags |= 1;
                    }
                    fighterStatus(i, 2) |= 0x80;
                    ret = 0;
                    gBattle.defending[i] = 0;
                }
            } else {
                statusFighters[i].f.c.hp -= level;
                if (statusFighters[i].f.c.hp == 0) {
                    statusFighters[i].f.c.hp = 1;
                }
            }
        }
        v = statusFighters[i].f.c.hp;
        if (v != 0 && ((fighterStatus(i, 1) | fighterStatus(i, 3)) & 0x80000)) {
            statusFighters[i].f.c.hp = v + level;
            if (statusFighters[i].f.c.hp > statusFighters[i].f.c.maxHp) {
                statusFighters[i].f.c.hp = statusFighters[i].f.c.maxHp;
            }
        }
    }
    if (b == 0) {
        if (flag) {
            for (i = 0; i < 3; i++) {
                if (gHit.partners[i] != 0xFF) {
                    statusFighters[gHit.partners[i]].f.s.gridRow = gridLevelAfter(gridLevelCost(gBattle.element, gHit.partners[i]), gHit.partners[i]);
                }
            }
        } else {
            state->gridRow = gridLevelAfter(levels, gBattle.fighter);
        }
    }
    for (i = 0; i < 3; i++) {
        if (i != gBattle.fighter && i != gHit.partners[0] && i != gHit.partners[1] && i != gHit.partners[2] && fighterIsAlive(i)) {
            state = &statusFighters[i].f.s;
            {
                s16 recovery;

                recovery = statusFighters[i].f.c.staminaRecovery + gFighterBonuses[i].staminaRecovery;
                if (statusFighters[i].f.s.status & 0x20) {
                    recovery = recovery * 300 / 400;
                }
                state->stamina += recovery * step;
            }
            if (state->stamina > 0x46) {
                state->stamina = 0x46;
            }
        }
    }
    for (i = 3; i < 9; i++) {
        if (hasFighterBit(gTakingPart, i)) {
            state = &statusFighters[i].f.s;
            state->wait -= step;
            if (state->wait < 0) {
                state->wait = 0;
            }
        }
    }
    partyWaitLess(step);
    w[0] = 0x20;
    w[1] = 0x12;
    for (i = 0; i < 9; i++) {
        if (hasFighterBit(gTakingPart, i)) {
            for (j = 0; j < 2; j++) {
                for (k = 0; k < w[j]; k++) {
                    u32 mask = statusBit(k);

                    if ((mask & gTimedStatus[j]) && (mask & fighterStatus(i, j + 2))) {
                        s16 v = statusFighters[i].f.timers[gStatusTimers[j * 32 + k]];

                        v -= step;
                        if (v > 0) {
                            statusFighters[i].f.timers[gStatusTimers[j * 32 + k]] = v;
                        } else {
                            statusFighters[i].f.timers[gStatusTimers[j * 32 + k]] = 0;
                            fighterStatus(i, j + 2) &= statusBitsWithout(k);
                            if (j != 0) {
                                s16 *percent = statusFighters[i].f.stats.percent;

                                if (k >= 6 && k < 12) {
                                    percent[k - 6] = 0x64;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    statusCombineAll();
    for (i = 0; i < 2; i++) {
        if (hasFighterBit(gElementField.sealed, i)) {
            if (--gElementField.sealTurns[i] <= 0) {
                gElementField.sealed &= fighterBit(i);
            }
        }
    }
    return ret;
}

/* Take away or add what has been worked out. */
void applyHits(void) {
    u8 k = 0;
    s32 i;

    if (gHit.who >= 3 && gBattle.kind == 1 && gEncounter != 0x1D9) {
        if (gHit.element->flags & 0x40) {
            k = 2;
        } else if (gActionElement >= 0x96 && gActionElement < 0x12E) {
            k = 1;
        }
    }
    if (gWetPaint != 0) {
        gWetPaint = 0;
        return;
    }
    for (i = 0; i < 9; i++) {
        if (hasFighterBit(gTakingPart, i) != 0) {
            if (gFighters[i].s.status & 0x80) {
                gFighters[i].c.hp = 0;
                fighterFalls(i);
            } else if (gBattleChars[i].damage != 0xFFFF) {
                if (k == 1) {
                    gBattleChars[i].damage /= 2;
                } else if (k == 2) {
                    gBattleChars[i].damage /= 4;
                }
                if (gBattleChars[i].hitKind != 3) {
                    if (gFighters[i].s.status & 0x40000) {
                        gFighters[i].s.stamina -= 10;
                    }
                    gFighters[i].c.hp -= gBattleChars[i].damage;
                    if (gFighters[i].c.hp <= 0) {
                        if (gHit.who != i) {
                            gFighters[i].c.hp = 0;
                            fighterFalls(i);
                        } else {
                            gFighters[i].c.hp = 1;
                        }
                    }
                } else {
                    gFighters[i].c.hp += gBattleChars[i].damage;
                    if (gFighters[i].c.hp >= gFighters[i].c.maxHp) {
                        gFighters[i].c.hp = gFighters[i].c.maxHp;
                    }
                }
            }
        }
    }
}

typedef struct {
    u16 h[sizeof(Character) / 2];
} ElementList; /* Character.grid */

/* Has a trap caught the element? Then it changes sides. */
u8 trapCatches(void) {
    u8 r = 0;
    u8 isFree = 1;
    u16 h = gBattle.element;
    u16 v;
    ElementList *list;
    u16 *place;
    s32 i;
    u8 k;

    if (gBattle.caster >= 3) {
        v = gElementField.traps[0];
        if (v == h) {
            for (i = 0; i < 0x20; i++) {
                if (gElementField.caught[i] == v) {
                    gElementField.ncaught[i]++;
                    if (gElementField.ncaught[i] >= 100) {
                        gElementField.ncaught[i] = 99;
                    }
                    r = 1;
                    isFree = 0;
                    break;
                }
            }
            if (isFree) {
                for (i = 0; i < 0x20; i++) {
                    if (gElementField.caught[i] == 0) {
                        gElementField.caught[i] = h;
                        gElementField.ncaught[i] = 1;
                        r = 1;
                        break;
                    }
                }
            }
            (&gElementField)->trapState = 3;
            itemListAdd(gSave.elements, gSave.elementCounts, h, 0xC0);
            if (gHit.element->flags & 0x40)
                gBattleScripts->vars[1] &= fighterBitsWithout(gColorNumber[gBattle.color] - 1);
        }
    } else {
        k = gBattle.targets[0] - 3;
        if (gElementField.traps[1] == h) {
            i = k;
            gElementField.caughtElement[i] = h;
            gElementField.catcher[i] = gBattle.fighter;
            gElementField.caughtPlace[i] = gGridPlace;
            gStartGrids[gBattle.fighter][gGridPlace] = 0;
            gFighters[gBattle.fighter].grid[gGridPlace] = 0;
            gElementField.trapState = 4;
            list = &((ElementList *)gSave.chars[0].grid)[gBattleParty[gBattle.fighter]];
            place = &list->h[((u8 *)gGridSource)[gBattle.fighter * 0x50 + gGridPlace]];
            *place &= 0xC000;
            place = gFighters[gBattle.fighter].c.grid;
            place = &place[((u8 *)gGridSource)[gBattle.fighter * 0x50 + gGridPlace]];
            *place &= 0xC000;
            r = 1;
            if (gFighters[gBattle.fighter].c.portrait < 0x40 && (gHit.element->flags & 0x40))
                gBattleScripts->vars[1] |= fighterBit(gColorNumber[gBattle.color] - 1);
        }
    }
    return r;
}

/* The partners of an element of several characters; it is used up for all of them. */
void findTechPartners(u16 element) {
    s32 i, j, k;
    u8 user;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            user = gHit.element->users[i];
            if (user != 0xFF && gBattleParty[j] == user) {
                gCasters[i] = gHit.partners[i] = j;
                gBattleChars[j].partner = i;
                gBattleChars[j].effect = gBattleChars[gBattle.caster].effect;
                gBattleChars[j].color = gBattleChars[gBattle.caster].color;
                for (k = 0; k < 0x50; k++) {
                    if (gStartGrids[j][k] == element) {
                        gFighters[j].gridState[k] |= 1;
                        break;
                    }
                }
            }
        }
    }
}

/* The same for monsters. */
void findMonsterPartners(void) {
    s32 i;

    for (i = 0; i < gHit.element->nmonsters; i++) {
        u8 v = gBattleScripts->partners[i];

        if (v != 0xFF) {
            u8 *casterEntry = &gCasters[i];

            gHit.partners[i] = v;
            *casterEntry = v;
            gBattleChars[*casterEntry].partner = i;
            gBattleChars[*casterEntry].effect = gBattleChars[gBattle.caster].effect;
            gBattleChars[*casterEntry].color = gBattleChars[gBattle.caster].color;
        }
    }
}

/* Count the colors that are used while Pip is in the party. */
void pipCountColor(u8 color) {
    u16 k = gColorNumber[color] - 1;
    u8 hasPip = 0;

    if (color) {
        s32 i;

        for (i = 0; i < 3; i++) {
            if (gBattleParty[i] == 0x2B) {
                hasPip = 1;
                break;
            }
        }
        if (hasPip && k < 6) {
            if (++gBattleScripts->vars[k + 2] > 0xFFFE)
                gBattleScripts->vars[k + 2] = 0xFFFF;
        }
    }
}

/* No damage if the color is not the one that the monsters let through. */
void hitOnlyColor(void) {
    u8 r = 1;

    if (gHit.who < 3 && gHit.target >= 3 && gOnlyColor != 0) {
        if (gBattle.kind == 1) {
            r = gColorNumber[gHit.element->color >> 2] != gOnlyColor;
        }
    } else {
        r = 0;
    }
    if (r)
        gBattleChars[gHit.target].damage = 0;
}

/* Do one action: find out what it is, who takes part, and what it does to every target. */
void doAction(void) {
    s32 color = 0;
    u8 message = 0;
    u8 r = 0;
    s32 i;

    gDefendStarts = 0;
    if (gBattle.messageTime) {
        gBattle.messageTime = 0;
    }
    hitClear();
    gBattleScripts->vars[0x2F] = 0;
    switch (gBattle.kind) {
    case 0:
        i = gBattle.caster;
        gBattleChars[i].flags &= ~0x800;
        if ((gFighters[i].c.itemStatus2 | gFighters[i].c.status2) & 0x3F) {
            gBattleChars[i].color = (gFighters[i].c.itemStatus2 | gFighters[i].c.status2) & 0x3F;
            if ((gFighters[i].c.itemStatus2 | gFighters[i].c.status2) & 0xE0000000) {
                gBattleChars[i].flags |= 0x800;
            }
        }
        break;
    case 1: {
        u16 id;
        u8 colorNumber;
        s32 j;

        gActionElement = gBattle.effect;
        gHit.element = &gBattleElements[gBattle.effect];
        id = gBattle.effect;
        if (id < 0x12E) {
            u32 colorLocks = (gFighters[gBattle.caster].c.itemStatus | gFighters[gBattle.caster].c.status) >> 8;

            if ((colorLocks & 0x888888) && (gHit.element->flags & 0x100)) {
                colorNumber = gColorNumber[gHit.element->color >> 2];
                colorLocks >>= (colorNumber - 1) * 4;
                if (colorLocks & 8) {
                    color = colorNumber;
                }
            }
        }
        gBattle.effect = gHit.element->effect;
        gBattleChars[gBattle.caster].color = gBattle.color = gHit.element->color >> 2;
        gBattleChars[gBattle.caster].effect = gHit.element->look;
        if (gBattle.color) {
            if (gBattle.color == 0x3F) {
                gBattleScripts->vars[0x29] = 6;
            } else {
                gBattleScripts->vars[0x29] = gColorNumber[gBattle.color] - 1;
            }
            if (gHit.element->flags & 0x40) {
                gBattleScripts->vars[0x2F] = gBattle.color;
            }
            gHit.trapped = trapCatches();
            if (gBattleScripts->orderTraps) {
                gHit.trapped = 1;
                gBattleScripts->orderTraps = 0;
                gElementField.traps[1] = 0;
                gElementField.trapState = 0;
            }
            if (gHit.trapped == 0) {
                gBattleChars[gBattle.caster].effect = gHit.element->look;
            } else {
                j = gHit.element->color >> 2;
                if (gHit.element->flags & 0x40) {
                    gBattleChars[gBattle.caster].effect = gColorNumber[j] + 0xCA;
                } else {
                    __asm__("" : "=r"(j) : "0"(j)); /* FAKE */
                    gBattleChars[gBattle.caster].effect = gColorNumber[(u8)j] + 0xC4;
                }
            }
        }
        pipCountColor(gBattle.color);
        if (gBattle.caster < 3) {
            if (gHit.element->users[0] != 0xFF) {
                findTechPartners(id);
            }
            if (gBattleParty[gBattle.caster] >= 0x2B && gBattleParty[gBattle.caster] < 0x31) {
                pipCountColor(gBattle.color);
            }
        } else if (gHit.element->nmonsters != 0xFF) {
            findMonsterPartners();
        }
        if (gHit.element->message) {
            message = gHit.element->message;
        }
        if (!(gHit.element->flags & 0x80)) {
            if (gColorHistoryFull) {
                u8 *z;

                for (i = 7, z = (u8 *)&gElementField + i; i >= 0; i--, z--) {
                    z[0x84] = 0;
                }
                gColorHistoryFull = 0;
            }
            gElementField.colorAdded = 1;
            gElementField.colors[gElementField.n] = gBattleScripts->vars[0x29] + 1;
            if (gElementField.n == 7) {
                for (i = 0; i < 7; i++) {
                    gElementField.colors[i] = gElementField.colors[i + 1];
                }
            } else {
                gElementField.n++;
            }
            if (gBattleScripts->vars[0x29] == 6) {
                gElementField.n = 0;
                gColorHistoryFull = 1;
            } else {
                gColorHistoryFull = 0;
            }
        }
        break;
    }
    }
    if (color) {
        gBattle.effect = 0x32;
        gBattleChars[gBattle.caster].effect = color + 0xBE;
    }
    gHit.who = gBattle.caster;
    hitGather(0);
    for (gHit.n = 0; gBattle.targets[gHit.n] != 0xFF; gHit.n++) {
        gHit.target = gBattle.targets[gHit.n];
        hitGather(1);
        if (gHit.trapped == 0) {
            gHit.works = 1;
            gElementEffects[gBattle.effect].f();
            hitOnlyColor();
            r |= gHit.works;
            statusCombineAll();
        }
        lockElementsByStatus(gBattle.targets[gHit.n]);
        hitStatusEnd();
    }
    applyHits();
    statusCombineAll();
    if (gDefendStarts) {
        if (gFighters[gHit.target].c.hp) {
            gMessage = &gMessages[gMessageNext & 0xF];
            gMessage->text = 6;
            gMessage->stage = 1;
            gMessageNext++;
        }
    } else if (message && r) {
        gMessage = &gMessages[gMessageNext & 0xF];
        gMessage->text = message;
        gMessage->stage = 1;
        gMessageNext++;
    }
    if (gBattle.caster < 3) {
        if (!(gFighters[gBattle.caster].s.status & STATUS_CONFUSED)) {
            comboChances(0);
        }
        finishAction();
        if (gFighters[gBattle.target].c.hp == 0 || (gFighters[gBattle.target].c.status & 0x80)) {
            gBattle.ncommands = -2;
        }
    } else {
        partyWaitLess(3);
    }
    if (gBattle.hitAnswers == 0 && gBattle.targets[0] >= 3 && gBattle.caster < 3) {
        gBattle.hitAnswers = 1;
    }
    for (i = 0; i < 9; i++) {
        gBattleChars[i].flags &= 0x7FFFFFFF;
        charBits(i).status = gFighters[i].s.status;
        charBits(i).status2 = gFighters[i].s.status2;
        if (!(gFighters[i].c.maxHp / 4 < gFighters[i].c.hp)) {
            gBattleChars[i].flags |= 0x80000000;
        }
    }
    if (gFirstActionDone == 0) {
        gFirstActionDone = 1;
    }
    gBigCatchStep = 0;
}
