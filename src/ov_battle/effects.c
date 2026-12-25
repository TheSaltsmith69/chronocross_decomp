#include "battle.h"
#include "ov_battle/battle_parts.h"

/* What the elements and techs do besides their damage. */

/* FAKE: the same arrays as gMonsterForms, gFighters and gBattleChars, seen as other types; gcc orders the addresses by it. */
typedef struct {
    u8 pad0;

    u8 low : 2, color : 6;
    u8 pad2[sizeof(Fighter) - 2];
} ColorFighter;
typedef struct {
    u8 pad0[0x16];
    u8 twice;             /* 0x16 */
    u8 pad17[0x19];
} BattleCharBytes;
extern ColorFighter colorFighters[] asm("gFighters");
extern BattleCharBytes battleCharBytes[] asm("gBattleChars");

/* Nothing to do at the end of a status. */
void hitStatusEnd(void) {
}

/* Level of the grid that a fighter has after so many more. */
s16 gridLevelAfter(s16 more, u8 who) {
    Fighter *t = gFighters;
    Fighter *fighter = &t[who];
    s16 v = fighter->s.gridRow + more;

    if (v >= fighter->s.topRow) {
        v = fighter->s.topRow;
    }
    if (v < -1) {
        v = -1;
    }
    return v;
}

/* The effects of the elements, table gElementEffects; the names are ours, many after the only element that uses them.
 * element->hE often chooses a variant. No element has effect 8, B, 10 to 1C, 1F, 22, 24, 25 or 29. */

/* 0: damage, perhaps with a status: AquaBeam, Fireball, ... extra 0x8000: a status or damage, not both. */
void effectDamage(void) {
    u8 r = 1;
    u8 v = statusTryElement();
    Element *element = gHit.element;

    if (element->extra & 0x8000)
        r = (v == 0);
    if (((u16)element->extra & 0x4000) && (gHit.toStatus[1] & 0x2000000)) {
        hitDamages();
        r = 0;
        statusAddAll(0x80, 0);
    }
    if (r) {
        hitElementKind();
        hitColors(1);
        hitElementStrength();
        hitElementDamageFinish();
        hitElementEnd();
    }
}

/* 1: a status, or (extra 1) cure it: AntiRed, HiRes, Purify, Medicine, ... */
void effectStatus(void) {
    BattleChar *who = gBattleChars;
    BattleHit *hit = &gHit;

    who[hit->target].hitKind = 0;
    if (!((u16)gHit.element->extra & 1)) {
        hit->works = statusTryElement();
    } else {
        statusCureElement();
    }
    hitMissesTargetIfFailed();
}

/* 2: HellSoul, HellBound: if it fails, one of two other status is tried. */
void effectHellSoul(void) {
    BattleHit *hit;
    u8 v = statusTryElement();

    hit = &gHit;
    hit->works = v;
    if (!v) {
        hit->works = ((u8 (*)(u32, s32))statusTryThrough)((u16)randomRange(0, 1) ? 0x40000 : 0x20000, 0);
    }
    gBattleChars[gHit.target].hitKind = 0;
    hitMissesBothIfFailed();
}

/* 3: Cure, Heal, ... */
void effectHeal(void) {
    if (gHit.element->extra == 0) {
        hitHealStrengthA();
        hitFinishHeal();
        statusCureElement();
        hitGiveStamina(gHit.element->power);
    }
    hitRecoverElements(gHit.element->luck);
}

/* Bit 15: the level went up. */
static __inline__ s32 levelWentUp(u16 t) {
    if (t & 0x8000)
        return 1;
    return 0;
}

/* 4: Revive, FullRevival: get up again; an element on another level gives more or less HP. */
void effectRevive(void) {
    s16 v;
    u16 t;
    s32 h;
    u32 i;

    gBattleChars[gHit.target].hitKind = 0;
    if (gHit.element->extra == 0) {
        v = 15;
        if (gHit.who < 3) {
            t = gFighters[gBattle.fighter].gridState[gGridPlace];
            h = levelWentUp(t);
            v = gRevivePercent[((t & 0x700) >> 8) + h * 8];
        }
    } else {
        v = 100;
    }
    gHit.toChar->hp = gHit.toChar->maxHp * v / 100;
    gFighters[gHit.target].s.wait = gHit.toChar->turnTime + (u16)randomRange(0, gHit.toChar->turnTime >> 2);
    gFighters[gHit.target].s.stamina = 0x46;
    gFighters[gHit.target].s.actor->signal = 1;
    if (gFighters[gHit.target].c.portrait < 0x40) {
        gBattleChars[gHit.target].flags |= 0x1000;
    }
    gBattleChars[gHit.target].flags &= ~1;
    gBattleChars[gHit.target].flags |= 2;
    gFighters[gHit.target].c.status &= ~0x80;
    if (gHit.who < 3) {
        gBattleScripts->orderDropped = 0;
    }
    for (i = 0; i < gScriptFile->n; i++) {
        BattleScript *script = gBattleScripts->scripts[i];

        if (script->fighter == gHit.target) {
            if (script->fighter < 3) {
                script->downStarted = 0;
            }
            gBattleScripts->running[i] = i;
            break;
        }
    }
}

/* 5: the traps: one waits for the element extra. */
void effectTrap(void) {
    u16 i = 0;

    if (gHit.who >= 3) {
        i = 1;
        gBattleChars[gBattle.caster].effect = 0x18D;
    }
    if (gElementField.traps[i] != gHit.element->extra) {
        gElementField.traps[i] = gHit.element->extra;
        gElementField.trapState = 2;
    } else {
        gHit.works = 0;
    }
}

/* 6: change the field: all of it (BlueField, ...), or for some time (Magnify, Diminish). */
void effectField(void) {
    s32 i;
    s16 v;

    for (i = 8; i >= 0; i--) {
        gBattleChars[i].hitKind = 0;
    }
    v = gHit.element->extra & 0xFC;
    if (v != 0) {
        u8 *fieldColor;

        v >>= 2;
        i = 0xB;
        fieldColor = &gFieldColorsNext[i];
        gBattle.fieldReplaced = 1;
        gBattle.fieldSteps = 0xD;
        for (; i >= 0; i--) {
            *fieldColor-- = v;
        }
    } else if (!(gElementField.sealed & 3)) {
        gElementField.sealed = gHit.element->extra;
        gElementField.sealTurns[(gHit.element->extra & 2) >> 1] = 0x14;
    } else {
        gHit.works = 0;
    }
}

/* 7: change the percents of attack, defense and so on: Strengthen, Nimble, ... extra: only with the Hero's Medal (Medalsome). */
void effectStats(void) {
    u8 mayWork = 1;
    u32 statBits;
    s32 i;
    u16 *percent;
    BattleHit *hit = &gHit;
    BattleChar *who = gBattleChars;

    statBits = (gHit.element->cures2 & 0xFC0) >> 6;
    who[hit->target].hitKind = 0;
    if (gHit.element->extra != 0)
        mayWork = ((BattleCharBits *)&who[hit->target])->fullSet;
    if (mayWork) {
        if ((hit->works = statusTryElement())) {
            percent = (u16 *)(hit->toStats->percent);
            for (i = 0; i < 6; i++, percent++) {
                if (hasStatusBit(statBits, i))
                    *percent = (u16)gHit.element->power;
            }
        } else {
            hitMissesBoth();
        }
    }
    if (gHit.element->luck != 0) {
        hitHealStrengthC();
        hitFinishHeal();
    }
}

/* 8: less most HP; no element does it. */
void effectLessMaxHp(void) {
    if (((s32 (*)())hitRollElement)() != 0) {
        gHit.toChar->maxHp = gHit.toChar->maxHp * gHit.element->power / 100;
        if (gHit.toChar->maxHp <= gHit.toChar->hp) {
            gHit.toChar->hp = gHit.toChar->maxHp;
        }
    }
    hitMissesBothIfFailed();
}

/* 9: StepDown, another level of the grid. BUG?: for the target, but worked out from the level of who acts. */
void effectStepDown(void) {
    if (((s32 (*)(void))hitRollElement)()) {
        FighterStates *states = &gFighterStates[gHit.target];

        states->s.gridRow = gridLevelAfter(gHit.element->power, gBattle.fighter);
    }
    hitMissesBothIfFailed();
}

/* 0xA: Mix&Match, OwlEyes: any bad status. */
void effectRandomStatus(void) {
    if (((s32 (*)(void))hitRollElement)()) {
        BattleHit *hit = &gHit;
        u8 k;

        do {
            k = (u16)randomRange(0, 0x1F);
        } while (!hasStatusBit(0x8E8EA939, k));
        hit->works = ((u8 (*)(u32, s32))statusTryThrough)(statusBit(k), 0);
    }
    hitMissesBothIfFailed();
}

/* 0xB: no stamina; no element does it. */
void effectNoStamina(void) {
    if (((s32 (*)(void))hitRollElement)()) {
        FighterStates *states = &gFighterStates[gHit.target];

        if (states->s.stamina >= 0) {
            states->s.stamina = 0;
        }
    }
    hitMissesBothIfFailed();
}

/* 0xC: Recharge: the elements of the levels below can be used again. */
void effectRecharge(void) {
    s32 i, j;

    if (gBattle.gridRow >= 2) {
        for (i = 0; i < gBattle.gridRow; i++) {
            for (j = 0; j < 10; j++) {
                gFighters[gHit.target].gridState[i * 10 + j] &= 0xFFFE;
            }
        }
    } else {
        gHit.works = 0;
        hitMissesBoth();
    }
}

/* 0xD: Revenge: gives its own status to the target. */
void effectRevenge(void) {
    if (((s32 (*)(void))hitRollElement)()) {
        u32 statusBits = gHit.byChar->status & 0xAA9EED39;

        ((u8 (*)(u32, s32))statusTryThrough)(statusBits, 0);
        statusRemoveAll(statusBits, 0, 1);
    }
    hitMissesBothIfFailed();
}

/* 0xE: Saints: damage for the monsters, healing for the party. */
void effectSaints(void) {
    s32 isMonster = gHit.target >= 3;

    if (isMonster) {
        effectDamage();
    } else {
        effectHeal();
    }
    gBattleChars[gHit.who].hitKind = 3;
}

/* 0xF: BlackHole: a status, or else damage. */
void effectBlackHole(void) {
    if (!((s32 (*)(void))statusTryElement)()) {
        hitElementKind();
        hitColors(1);
        hitElementStrength();
        hitElementDamageFinish();
    } else {
        hitDamages();
    }
}

/* 0x10 to 0x1C: the attack of a weapon. */
void effectAttack(void) {
    hitRollAttack();
    if (!gComboGoesOn) {
        hitWeaponKind();
        hitColors(0);
        hitAttackStrength();
        hitAttackDamage();
        hitAttackEnd();
        statusWakeUp(0);
    }
}

/* 0x1D: the techs of the party: several hits, from everybody in gHit.partners. */
void effectTech(void) {
    s32 i;
    u8 n;
    u8 hasPartners;

    gTechDamage = 0;
    gTechWho = gHit.who;
    gTechEffect = gBattle.effect;
    hasPartners = 1;
    if (gHit.partners[0] == 0xFF) {
        hasPartners = 0;
        n = gHit.who;
    }
    for (i = 0; i < gHit.element->extra; i++) {
        if (hasPartners) {
            n = gHit.partners[i];
        }
        gHit.who = n;
        gBattle.effect = gFighters[n].items[0].techEffect;
        hitGather(0);
        gHit.power = gHit.element->power;
        gHit.criticalRange = 0;
        hitWeaponKind();
        hitColors(0);
        hitAttackStrength();
        if (gHit.strength < gHit.element->luck) {
            gHit.strength = gHit.element->luck;
        }
        hitAttackDamage();
        hitAttackEnd();
        gTechDamage += gHit.damage;
        statusWakeUp(gHit.element->cures);
    }
    gBattleChars[gHit.target].damage = gHit.damage = gTechDamage;
    hitFinishFixed();
    gHit.who = gTechWho;
    gBattle.effect = gTechEffect;
}

/* One more of an item in a list, at most 99. */
void itemListAdd(u16 *items, u8 *counts, u8 item, s16 length) {
    s32 i;
    u8 isNew = 1;

    for (i = 0; i < length; i++) {
        if (items[i] == item) {
            isNew = 0;
            if (++counts[i] >= 100)
                counts[i] = 99;
            break;
        }
    }
    if (isNew) {
        for (i = 0; i < length; i++) {
            if (items[i] == 0) {
                items[i] = item;
                counts[i] = 1;
                return;
            }
        }
    }
}

/* Keep what has been stolen. */
void keepStolen(void) {
    s32 i;

    if (gElementField.hasStolen && !gBattleResult && gElementField.nstolen) {
        i = 0;
        do {
            if (gStolen[i] & 0x8000)
                itemListAdd(gSave.elements, gSave.elementCounts, *(u8 *)&gStolen[i], 0xC0);
            else
                itemListAdd(gSave.items, gSave.itemCounts, *(u8 *)&gStolen[i], 0x180);
            i++;
        } while (i < gElementField.nstolen);
    }
}

/* 0x1E: Pilfer, Pillage, Snatch, DoubleTake; twice the chance from the other sex, and 10 (20) percent of the time it is the rare
 * thing. */
void effectSteal(void) {
    u8 otherSex = 0;
    u8 failed = 0;
    s16 chance = 0xA;
    u16 v;
    u16 *stealTable, *loot;
    u16 k;
    s32 item;

    gMessage = &gMessages[gMessageNext & 0xF];
    if (gFighters[gHit.target].s.robbed != 0) {
        gMessage->text = 3;
        failed = 1;
    } else {
        if (gBattle.comboBonus[0] == 0) {
            gBattle.stealChance = gFighters[gBattle.fighter].c.accuracy3;
        }
        if (gFighters[gHit.who].c.sex & 0x4000) {
            k = gFighters[gHit.target].c.sex & 0x8000;
        } else {
            k = gFighters[gHit.target].c.sex & 0x4000;
        }
        if (k) {
            otherSex = 1;
        }
        if (otherSex) {
            gBattle.stealChance *= 2;
            if (gHit.element->extra != 0) {
                gBattle.stealChance += gFighters[gBattle.caster2].c.accuracy3;
                chance *= 2;
            }
        }
        stealTable = (u16 *)unpackNew((void *)gStealFile, 1);
        loot = (u16 *)((u16)(gFighters[gHit.target].c.loot * 4) * 2 + (s32)stealTable);
        if ((loot[2] | loot[3]) == 0) {
            failed = 1;
            gMessage->text = 3;
        } else if ((u16)randomRange(0, 0x64) < gBattle.stealChance) {
            if ((u8)(u16)randomRange(0, 0x63) < chance) {
                v = loot[3];
            } else {
                v = loot[2];
            }
            gFighters[gHit.target].s.robbed = 1;
        } else {
            failed = 1;
            gMessage->text = 2;
        }
        memFree(stealTable);
    }
    if (failed) {
        gBattleChars[1].hitKind = 2;
        gBattleChars[0].hitKind = 2;
        gBattleChars[2].hitKind = 2;
        gBattleChars[gHit.target].hitKind = 2;
    } else {
        gBattleChars[1].hitKind = 0;
        gBattleChars[0].hitKind = 0;
        gBattleChars[2].hitKind = 0;
        gBattleChars[gHit.target].hitKind = 0;
        gStolen[gElementField.nstolen] = v;
        gMessage->what = item = v & 0x7FFF;
        gElementField.nstolen++;
        if (v & 0x8000) {
            gMessage->what = item + 0x200;
            gMessage->text = 1;
        } else {
            gMessage->text = 0;
        }
        gMessage->who = gBattleParty[gBattle.fighter];
        gElementField.hasStolen = 1;
    }
    gMessage->stage = 1;
    gMessageNext++;
}

/* Effect command without effect. */
void effectNop1F(void) {
}

/* 0x20: techs of monsters: a hit and a status. */
void effectMonsterTech(void) {
    hitElementKind();
    hitColors(1);
    hitTechStrength();
    hitElementDamageFinish();
    gHit.works = statusTryElement();
    statusWakeUp(0);
}

/* 0x21: percent of the HP of the target, or of who acts. */
void effectHpPercent(void) {
    Element *element = gHit.element;
    s32 i;

    gHit.percent = 0;
    if (element->extra == 0) {
        i = gFighters[gHit.target].c.hp * element->power / 100;
    } else {
        i = gFighters[gHit.who].c.hp * element->power / 100;
    }
    gHit.colored = i;
    hitFinish(1);
    gHit.works = statusTryElement();
}

/* Effect command without effect. */
void effectNop22(void) {
}

/* 0x23: MysteryMenu, SlurpSlurp, SuckBlood: who acts gets 1 / extra of the damage. */
void effectDrain(void) {
    hitElementKind();
    hitColors(1);
    hitElementStrength();
    hitDrain();
}

/* 0x24: a status by the color of the target; no element does it. */
void effectStatusByColor(void) {
    if ((u16)randomRange(0, 0x63) < gHit.element->chance) {
        statusAddAll(gColorStatus[gColorNumber[gHit.toChar->element >> 2] - 1], 0);
    } else {
        gHit.works = 0;
    }
}

/* 0x25: damage, and three colors for the field; no element does it. */
void effectDamageAndField(void) {
    s32 i;

    hitElementKind();
    hitColors(1);
    hitElementStrength();
    hitElementDamageFinish();
    gBattle.fieldReplaced = 1;
    gBattle.fieldSteps = 13;
    gBattle.fieldWait = 2;
    for (i = 0; i < 4; i++) {
        gFieldColorsNext[i + 8] = (u8)gHit.element->extra;
        gFieldColorsNext[i + 4] = (u8)gHit.element->luck;
        gFieldColorsNext[i] = (u8)gHit.element->chance;
    }
}

/* 0x26: Slots, a tech of a monster: nothing. */
void effectSlots(void) {
}

/* 0x27: BigCatch: the attack of any monster that has been beaten. */
void effectBigCatch(void) {
    u8 caught = 0;
    s16 v;
    s32 n;

    switch (gBigCatchStep) {
    case 0:
        if ((u16)randomRange(0, 0x10) != 0) {
            while (1) {
                gCatchRandom = (u16)randomRange(0, 0xFF);
                n = gCatchRandom;
                if ((gBattleScripts->vars[(gCatchRandom >> 4) + 0x30] >> (gCatchRandom & 0xF)) & 1) {
                    ((volatile BattleAction *)&gAction)->which = gMonsterForms[n].file;
                    break;
                }
            }
            gBigCatchStep = 2;
            caught = 1;
        } else {
            gBigCatchStep = 1;
        }
        break;
    case 2:
        caught = 1;
        break;
    }
    if (caught) {
        v = (0x2710 - gMonsterForms[gCatchRandom].file) / 200;
        if (v < 10) {
            v = 10;
        }
        gHit.power = v * 100;
        hitElementKind();
        hitColors(1);
        hitElementStrength();
        hitElementDamageFinish();
        {
            s32 target = gHit.target, b = gHit.who;

            gBattleChars[target].hitKind = 0;
            gBattleChars[b].hitKind = 0;
        }
    } else {
        gHit.works = 0;
        hitMissesBoth();
    }
}

/* 0x28: SuicideBomb, ToxicBurst: both lose half the HP that the target has. */
void effectSuicideBomb(void) {
    BattleHit *hit;

    effectDamage();
    hit = &gHit;
    if (!(hit->toStatus[1] & 0x10000)) {
        BattleChar *who = gBattleChars;
        Fighter *fighter = gFighters;
        s32 caster = hit->who;
        s32 target = hit->target;

        who[target].damage = who[caster].damage = fighter[target].c.hp / 2;
    }
}

/* 0x29: no element does it. */
void effect29(void) {
    gBattleChars[gHit.who].common = gBattleScripts->vars[0x2D];
}

/* 0x2A: VaryInnate: a fighter takes the color of the field. */
void effectVaryInnate(void) {
    u8 counts[6];
    u8 r = 0xFF;
    s32 i;
    u8 n;
    s32 t;

    for (i = 0; i < 6; i++) {
        counts[i] = ((u8 (*)(s32))countFieldColor)(1 << i);
    }
    for (i = 0; i < 6; i++) {
        if (counts[i] == 3) {
            r = i;
        }
    }
    if (r == 0xFF) {
        for (i = 0; i < 6; i++) {
            if (counts[i] == 2) {
                r = i;
            }
        }
        while (r == 0xFF) {
            i = (u16)randomRange(0, 5);
            if (counts[i] != 0) {
                r = i;
            }
        }
    }
    t = ((s32 (*)(u8))fighterBit)(r);
    n = gBattle.caster;
    gFighters[n].c.element = (gFighters[n].c.element & 3) | (t << 2);
    gBattleChars[n].element = gFighters[n].c.element;
}

/* 0x2B: Tablet, Capsule, Nostrum. */
void effectTablet(void) {
    hitFixedHealStrength();
    hitFinishFixedHeal();
}

/* 0x2C: element 335, without a name. */
void effect2C(void) {
    hitDamages();
    gBattle.caster = 0;
    gBattle.caster2 = 4;
}

/* All techs of Pip get this color. */
void pipSetTechColors(u8 color) {
    s32 i;

    for (i = 0; i < 0x12; i++) {
        gBattleElements[gPipTechs[i]].color = (gBattleElements[gPipTechs[i]].color & 3) | (color & 0xFC);
    }
}

/* Pip takes the color that has been used most. */
void pipTakeMostUsedColor(void) {
    s32 var = 0;
    s32 i;
    s32 k;
    BattleScripts *scripts;

    i = var;
    scripts = gBattleScripts;
    for (; i < 6; i++) {
        if (scripts->vars[i + 2] >= var) {
            var = scripts->vars[i + 2];
            k = i;
        }
    }
    colorFighters[gHitWho].color = ((s32 (*)())fighterBit)((u8)k);
}

/* Another tech on a level of the grid. */
void pipSetTech(s16 level) {
    gStartGrids[gHit.who][level * 10 + 7] = (gStartGrids[gHit.who][level * 10 + 7] & 0xFE00) | gPipTechs[(gHit.element->power - 0x2B) * 3 - (1 - level / 2)];
    gFighters[gHit.who].grid[level * 10 + 7] = (gFighters[gHit.who].grid[level * 10 + 7] & 0xFE00) | gPipTechs[(gHit.element->power - 0x2B) * 3 - (1 - level / 2)];
    gFighters[gHit.who].gridState[level * 10 + 7] &= 0xFFFE;
}

/* 0x2D: Pip takes another form: element->power is the character, from 0x2B on. */
void effectPipForm(void) {
    s32 i;
    u8 b;
    s16 *gridEntry;

    pipTakeMostUsedColor();
    for (i = 0; i < 6; i++) {
        gBattleScripts->vars[i + 2] = 0;
    }
    gFighters[gHit.who].s.wait = 0x15;
    b = gHit.element->power;
    gFighterLoad.slot = gHit.who;
    gFighterLoad.pipModel = b;
    gFighterLoad.who = gAction.which = gHit.element->power;
    gAction.which |= 0x8000;
    gBattleScripts->pipForm = 0;
    gSave.chars[gBattleParty[gHit.who]].gridKind = gFighters[gHit.who].c.gridKind = gPipWeapons[gHit.element->power - 0x2B];
    gPartyFaces[gHit.who] = gHit.element->power;
    if (gStartGrids[gHit.who][2 * 10 + 7] != 0) {
        pipSetTech(2);
    }
    gridEntry = (s16 *)&gSave.chars[gBattleParty[gHit.who]].grid[gGridSource[gHit.who][2 * 10 + 7]];
    *gridEntry = (*gridEntry & 0xC000) | gPipTechs[(gHit.element->power - 0x2B) * 3];
    gridEntry = (s16 *)&gFighters[gHit.who].c.grid[gGridSource[gHit.who][2 * 10 + 7]];
    *gridEntry = (*gridEntry & 0xC000) | gPipTechs[(gHit.element->power - 0x2B) * 3];
    if (gStartGrids[gHit.who][4 * 10 + 7] != 0) {
        pipSetTech(4);
    }
    gridEntry = (s16 *)&gSave.chars[gBattleParty[gHit.who]].grid[gGridSource[gHit.who][4 * 10 + 7]];
    *gridEntry = (*gridEntry & 0xC000) | gPipTechs[(gHit.element->power - 0x2B) * 3 + 1];
    gridEntry = (s16 *)&gFighters[gHit.who].c.grid[gGridSource[gHit.who][4 * 10 + 7]];
    *gridEntry = (*gridEntry & 0xC000) | gPipTechs[(gHit.element->power - 0x2B) * 3 + 1];
    if (gHit.element->power >= 0x2E) {
        if (gStartGrids[gHit.who][6 * 10 + 7] != 0) {
            pipSetTech(6);
        }
        gridEntry = (s16 *)&gSave.chars[gBattleParty[gHit.who]].grid[gGridSource[gHit.who][6 * 10 + 7]];
        *gridEntry = (*gridEntry & 0xC000) | gPipTechs[(gHit.element->power - 0x2B) * 3 + 2];
        gridEntry = (s16 *)&gFighters[gHit.who].c.grid[gGridSource[gHit.who][6 * 10 + 7]];
        *gridEntry = (*gridEntry & 0xC000) | gPipTechs[(gHit.element->power - 0x2B) * 3 + 2];
    }
    if (gBattle.fighter == gHit.who) {
        gLeaveMenu = 1;
    }
    pipSetTechColors(gFighters[gHit.who].c.element);
    softFadeStop(gFighters[gHit.who].s.actor);
}

/* 0x2E: PiggyBoink: gVramKept.boinkChance of 16 times twice as strong. */
void effectPiggyBoink(void) {
    s32 r = 1;

    struct Unk76698 *g = &gVramKept;
    if ((u16)randomRange(0, 15) < g->boinkChance) {
        r = 2;
        g->boinkChance = 0;
    }
    battleCharBytes[gHit.who].twice = battleCharBytes[gHit.target].twice = r - 1;
    hitElementKind();
    hitColors(1);
    hitPiggyBoinkStrength(r);
    hitElementDamageFinish();
    statusWakeUp(0);
}

/* 0x2F: WetPaint: the whole field in any color. */
void effectWetPaint(void) {
    u8 again = 1;
    s32 colorBit;
    s32 i;
    u8 *fieldColor;

    do {
        colorBit = ((s32 (*)(u8))fighterBit)((u16)randomRange(0, 5));
        for (i = 0; i < 3; i++) {
            if (!((gFighters[i].c.element >> 2) & (s16)colorBit)) {
                again = 0;
                break;
            }
        }
    } while (again);
    i = 11;
    fieldColor = gFieldColorsNext + i;
    gBattle.fieldReplaced = 1;
    gBattle.fieldSteps = 0xD;
    for (; i >= 0; i--)
        *fieldColor-- = colorBit;
    gWetPaint = 1;
    gBattleChars[gHit.who].damage = colorBit * 4;
}

/* Damage: the digits of the HP of the target in another order. */
void effectHpShuffle(void) {
    s16 digits[3];
    s32 i;
    s16 v;

    digits[2] = (s16)gFighters[gHit.target].c.hp / 100;
    digits[1] = (s16)((s16)gFighters[gHit.target].c.hp % 100) / 10;
    digits[0] = (s16)gFighters[gHit.target].c.hp % 10;
    for (i = 0; i < 3; i++) {
        s16 x = (s16)randomRange(0, 2);
        s16 t = digits[x];
        s16 y = (s16)randomRange(0, 2);

        digits[x] = digits[y];
        digits[y] = t;
    }
    v = digits[0] + (digits[2] * 100 + digits[1] * 10);
    gBattleChars[gHit.who].damage = v;
    gFighters[gHit.who].c.hp = v * 2;
}

/* 0x31: ChronoCross: all stamina back, in the last battle (0x1D8) the elements, too. */
void effectChronoCross(void) {
    s32 i;

    gFighters[gHit.target].s.stamina = 70;
    if (gEncounter == 0x1D8 && gHit.target < 3) {
        for (i = 0; i < 80; i++) {
            if (gFighters[gHit.target].grid[i]) {
                gFighters[gHit.target].gridState[i] &= 0xFFFE;
            }
        }
    }
}

/* 0x32: 38 elements, nearly all without a name: always misses and ends the combo. */
void effectFails(void) {
    gHit.miss = 1;
    gBattle.broken = 0;
    gBattle.comboBonus[0] = 0;
    comboChances(1);
    gHit.works = 0;
    hitMissesBoth();
}

/* 0x33: SlapOfCyrus: misses without the Hero's Medal. */
void effectSlapOfCyrus(void) {
    if ((gBattleChars[gHit.who].flags >> 15) & 1) {
        effectTech();
    } else {
        gHit.works = 0;
        hitMissesBoth();
    }
}
