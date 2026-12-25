#include "battle.h"
#include "ov_battle/battle_parts.h"

/* The rules for a hit: does it hit, how strong, what does it change. */

/* No critical hit: who acts and the target. */
void hitNoCritical(void) {
    BattleChar *who = gBattleChars;
    s32 target = gHit.target;
    s32 b = gHit.who;

    who[target].flags &= ~4;
    who[b].flags &= ~4;
}

/* Both miss. (hitKind: 0: damage, 1: nothing, 2: misses, 3: heals, 0xFF: not known yet) */
void hitMissesBoth(void) {
    BattleChar *who = gBattleChars;
    s32 target = gHit.target;
    s32 b = gHit.who;

    who[target].hitKind = 2;
    who[b].hitKind = 2;
}

/* Only the target does. */
void hitMissesTarget(void) {
    gBattleChars[gHit.target].hitKind = 2;
}

/* The same if the element did not work. */
void hitMissesBothIfFailed(void) {
    if (!gHit.works) {
        hitMissesBoth();
    }
}

/* If the hit does not work, it misses. */
void hitMissesTargetIfFailed(void) {
    if (!gHit.works) {
        hitMissesTarget();
    }
}

/* Nothing happens to the target. */
void hitDoesNothing(void) {
    BattleChar *t = gBattleChars;
    BattleChar *who;

    t[gHit.target].hitKind = 1;
    who = &t[gHit.who];
    if (who->hitKind == 0xFF) {
        who->hitKind = 1;
        hitNoCritical();
    }
}

/* It heals. */
void hitHeals(void) {
    BattleChar *who = gBattleChars;
    s32 target = gHit.target;
    s32 b = gHit.who;

    who[target].hitKind = 3;
    who[b].hitKind = 3;
    hitNoCritical();
}

/* It does damage. */
void hitDamages(void) {
    BattleChar *who = gBattleChars;
    s32 target = gHit.target;
    s32 b = gHit.who;

    who[target].hitKind = 0;
    who[b].hitKind = 0;
}

/* Accessories: who acts does 125 percent, the target takes 75. */
void hitEquipmentBonus(void) {
    FighterBonus *t = gFighterBonuses;
    BattleHit *hit = &gHit;

    if (t[hit->who].flags & 4)
        hit->damage = hit->damage * 125 / 100;
    if (t[hit->target].flags & 8)
        hit->damage = hit->damage * 75 / 100;
}

/* Does an attack hit? Every hit of the combo before raises the chance; somebody who sleeps is always hit and wakes up. */
void hitRollAttack(void) {
    s32 i, n;
    Battle *battle = &gBattle;
    s32 k;

    gHit.chance = gHit.byStats->hits[k = battle->which] * gHit.byStats->percent[1] / 100;
    n = 0;
    if (gHit.who < 3) {
        n = gBattle.comboBonus[0];
    }
    gHit.chance -= gHit.evade;
    if (gHit.chance < 0) {
        gHit.chance = 0;
    }
    for (i = 0; i < n; i++) {
        gHit.chance += (gComboLimits[k] - gHit.chance) * gComboSpeeds[k] / 100;
        if (gHit.chance >= 100) {
            gHit.chance = 99;
        }
    }
    if (gHit.byStatus[1] & 0x1000) {
        gHit.chance = 99;
    }
    if (gFighters[gBattle.fighter].s.status & 0x20000) {
        gHit.chance /= 2;
    }
    if (gHit.toStatus[0] & STATUS_SLEEP) {
        gHit.chance = 100;
        gFighters[gHit.target].timers[gStatusTimers[0xE]] = 0;
        gHit.toChar->itemStatus &= statusBitsWithout(0xE);
    }
    if ((u16)randomRange(0, 1000) > gHit.chance * 10) {
        gHit.miss = 1;
    }
    if (gHit.miss != 0) {
        gBattleChars[gHit.target].hitKind = 2;
        if (gBattleChars[gHit.who].hitKind == 0xFF) {
            gBattleChars[gHit.who].hitKind = 2;
            hitNoCritical();
        }
    }
}

/* Does an element work? */
u8 hitRollElement(void) {
    gHit.works = 0;
    if ((u16)randomRange(1, 0x63) <= gHit.element->chance) {
        gHit.works = 1;
    }
    return gHit.works;
}

/* Does the target resist the weapon, or is the weapon made for it? */
void hitWeaponKind(void) {
    BattleHit *hit = &gHit;

    if (hit->resists & hit->byStatus[1]) {
        hit->resisted = 1;
    }
    if (hit->goodAgainst & hit->toStatus[1]) {
        hit->critical = 1;
    }
}

/* The same for an element. */
void hitElementKind(void) {
    u32 statusBits = gHit.toStatus[1] & 0xE007FFFF;

    if (gHit.element->cures2 & statusBits) {
        gHit.critical = 1;
    }
}

/* How well the colors of attack, target and field go together. */
void hitColors(s32 isElement) {
    s32 i;
    s32 k;

    for (i = 0; i < 7; i++) {
        gColorCounts[i] = gHit.attackColors[i];
    }
    for (i = 0; i < 6; i++) {
        if (gColorCounts[i] != 0 && gColorCounts[gOppositeColor[i]] != 0) {
            k = gColorCounts[i] > gColorCounts[gOppositeColor[i]] ? gColorCounts[gOppositeColor[i]] : gColorCounts[i];
            gColorCounts[i] -= k;
            gColorCounts[gOppositeColor[i]] -= k;
        }
    }
    for (i = 0; i < 7; i++) {
        if (gHit.fieldColors[i] != 0) {
            if (gColorCounts[gOppositeColor[i]] != 0) {
                if (i != 6) {
                    k = gHit.fieldColors[i] >= gColorCounts[gOppositeColor[i]] ? gColorCounts[gOppositeColor[i]] : gHit.fieldColors[i];
                    gColorCounts[gOppositeColor[i]] -= k;
                }
            } else if (gColorCounts[i] != 0) {
                gColorCounts[i] += gHit.fieldColors[i];
            }
            if (gHit.targetColors[i] != 0) {
                gHit.targetColors[i] += gHit.fieldColors[i];
            }
        }
    }
    for (i = 0; i < 6; i++) {
        gColorCounts[i] -= gHit.targetColors[i];
    }
    if (gColorCounts[gHit.color] < 0) {
        gHit.colors = 500;
    } else {
        gHit.colors = gColorPower[gColorCounts[gHit.color]];
    }
    if ((u8)isElement != 0) {
        switch (gElementFieldPower & 3) {
        case 1:
            gHit.colors /= 2;
            break;
        case 2:
            gHit.colors = gHit.colors * 300 / 200;
            break;
        }
    }
}

/* The last step: damage, nothing or healing; isElement: the hit is by an element. */
void hitFinish(u8 isElement) {
    u8 isImmune = 0;
    u8 isAbsorbed = 0;

    gHit.damage = gHit.colored * (gHit.percent + 100) / 100;
    if (gHit.damage < 0) {
        gHit.damage = 0;
    }
    if (isElement != 0) {
        if (gHit.toStatus[1] & 0x10000) {
            isImmune = 1;
        }
        if (gHit.toStatus[1] & 0x4000) {
            isAbsorbed = 1;
        }
        if (gHit.absorbs != 0) {
            if (gHit.absorbs & gHit.element->color) {
                isAbsorbed = 1;
            }
        }
    } else {
        if (gHit.toStatus[1] & 0x8000) {
            isImmune = 1;
        }
        if (gHit.toStatus[1] & 0x2000) {
            isAbsorbed = 1;
        }
    }
    if (isImmune != 0) {
        gHit.damage = -1;
        hitMissesBoth();
        if (gBattle.kind != 1) {
            gHit.miss = 1;
        }
    } else {
        if (gHit.color == gOppositeColor[gHit.toColor]) {
            gHit.damage = gHit.damage * 300 / 200;
        }
        hitEquipmentBonus();
        if (gHit.damage != 0) {
            if (isAbsorbed != 0) {
                hitHeals();
            } else {
                hitDamages();
            }
            if (gHit.byStatus[1] & 0x40000) {
                gBattleChars[gHit.who].hitKind = 3;
                gBattleChars[gHit.who].damage = gHit.damage;
            }
        } else {
            hitDoesNothing();
        }
    }
    gBattleChars[gHit.target].damage = gHit.damage;
}

/* The same for damage that is fixed. */
void hitFinishFixed(void) {
    BattleHit *hit = &gHit;
    u8 isImmune = 0;
    u8 isAbsorbed = 0;

    if (hit->damage < 0)
        hit->damage = 0;
    if (hit->toStatus[1] & 0x8000)
        isImmune = 1;
    if (hit->toStatus[1] & 0x2000)
        isAbsorbed = 1;
    if (isImmune) {
        hit->damage = -1;
        hitMissesBoth();
        if (gBattle.kind != 1)
            hit->miss = 1;
    } else {
        hitEquipmentBonus();
        if (hit->damage != 0) {
            if (isAbsorbed)
                hitHeals();
            else
                hitDamages();
            if (gHit.byStatus[1] & 0x40000) {
                gBattleChars[gHit.who].hitKind = 3;
                gBattleChars[gHit.who].damage = gHit.damage;
            }
        } else {
            hitDoesNothing();
        }
    }
}

/* Damage of an attack: critical hits, luck. */
void hitAttackDamage(void) {
    s32 from = 0;
    s32 needed = 0xF;
    u8 weaponLuck;

    if (gHit.resisted != 0) {
        gHit.reduced = gHit.reducedBefore = gHit.reduced * 3 / 4;
    }
    gHit.colored = gHit.reduced * gHit.colors / 1000;
    if (gHit.toStatus[0] & 0x100) {
        from = 5;
    }
    if ((gBattleChars[gHit.who].flags >> 15) & 1) {
        needed = 7;
    }
    if ((u16)randomRange(from, gHit.criticalRange) >= needed) {
        gHit.critical = 1;
    }
    if (gHit.critical != 0) {
        s32 n = gHit.target;
        s32 who = gHit.who;

        gBattleChars[n].flags |= 4;
        gBattleChars[who].flags |= 4;
        weaponLuck = gWeaponLuck[gHit.byStats->weaponKind * 16 + 15];
        if ((s8)weaponLuck < 0) {
            gHit.percent = ~((u8)~weaponLuck + 1) + 1;
        } else {
            gHit.percent = (u8)weaponLuck;
        }
    } else {
        hitNoCritical();
        gHit.percent = 0;
    }
    if (gHit.target < 3 && gBattle.defending[gHit.target] != 0) {
        gHit.colored /= 2;
    }
    hitFinish(0);
}

/* Damage of an element. */
void hitElementDamage(void) {
    u8 v;
    s32 x, target, g;

    v = gFighters[gHit.target].items[1].color;
    if (gHit.resisted != 0) {
        gHit.reduced = gHit.reducedBefore = gHit.reduced * 3 / 4;
    }
    gHit.colored = gHit.reduced * gHit.colors / 1000;
    gHit.percent = randomRange(0, 5);
    if (gHit.critical != 0) {
        gHit.percent = 0x32;
        target = gHit.target;
        g = gHit.who;
        gBattleChars[target].flags |= 4;
        gBattleChars[g].flags |= 4;
    } else {
        hitNoCritical();
    }
    if (gFighters[gHit.target].stats.percent[5] < 100) {
        gHit.colored = gHit.colored * 120 / 100;
    } else if (gFighters[gHit.target].stats.percent[5] > 100) {
        gHit.colored = gHit.colored * 80 / 100;
    }
    x = gColorNumber[gHit.toStatus[1] & 0x3F];
    if (x != 0) {
        x--;
        if (gOppositeColor[x] == gColorNumber[gHit.element->color >> 2] - 1) {
            gHit.colored = gHit.colored * 120 / 100;
        } else if (x == gColorNumber[gHit.element->color >> 2] - 1) {
            gHit.colored = gHit.colored * 80 / 100;
        }
    }
    if (v & 2) {
        if (gOppositeColor[v >> 2] == gColorNumber[gHit.element->color >> 2] - 1) {
            gHit.colored = gHit.colored * 150 / 100;
        }
    }
}

/* The damage of an element, then the end of the hit. */
void hitElementDamageFinish(void) {
    hitElementDamage();
    hitFinish(1);
}

/* The last step of healing; for some targets it is damage. */
void hitFinishHeal(void) {
    BattleHit *hit = &gHit;
    u16 t = hit->strength;
    s16 healed;
    s16 b;

    hit->strengthBefore = t;
    healed = ((s16)t * hit->power) / 1000;
    hit->reduced = healed;
    b = (healed * hit->colors) / 1000;
    hit->colored = b;
    hit->damage = b;
    if (b >= 1000)
        hit->damage = 999;
    gBattleChars[hit->target].damage = hit->damage;
    hitEquipmentBonus();
    if (hit->damage != 0) {
        if (hit->toStatus[1] & 0x02000000) {
            gBattleChars[hit->target].hitKind = 0;
        } else {
            hitHeals();
        }
    } else {
        hitDoesNothing();
    }
}

/* Damage whose HP go to who acts. */
void hitDrain(void) {
    hitElementDamage();
    gHit.damage = gHit.colored * (gHit.percent + 100) / 100;
    if (gHit.damage < 0) {
        gHit.damage = 0;
    }
    if (gHit.toStatus[1] & 0x10000) {
        hitMissesBoth();
        gHit.damage = -1;
        if (gBattle.kind != 1) {
            gHit.miss = 1;
        }
    } else {
        if (gHit.color == gOppositeColor[gHit.toColor]) {
            gHit.damage = gHit.damage * 300 / 200;
        }
        hitEquipmentBonus();
        if (gHit.damage != 0) {
            gBattleChars[gHit.who].hitKind = 3;
            gBattleChars[gHit.target].hitKind = 0;
        } else {
            hitDoesNothing();
        }
    }
    if (gHit.element->extra != 0) {
        gBattleChars[gHit.who].damage = gHit.damage / gHit.element->extra;
    } else {
        gBattleChars[gHit.who].damage = gHit.damage;
    }
    gBattleChars[gHit.target].damage = gHit.damage;
}

/* The same for a fixed number. */
void hitFinishFixedHeal(void) {
    BattleHit *hit = &gHit;

    hit->damage = hit->strength;
    hitEquipmentBonus();
    gBattleChars[hit->target].damage = hit->damage;
    if (hit->damage) {
        if (hit->toStatus[1] & 0x2000000) {
            hitDamages();
        } else {
            hitHeals();
        }
    } else {
        hitDoesNothing();
    }
}

/* Strength of an attack: a sum of random numbers for each side. */
void hitAttackStrength(void) {
    s32 i;
    s32 attackSum;
    s32 b;
    s32 t;

    i = 0;
    attackSum = 0;
    if (gHit.nattack >= 0) {
        do {
            i++;
            attackSum += gHit.attack * 100 - gHit.attack * (u16)randomRange(0, gHit.by->items[0].luck);
        } while (i <= gHit.nattack);
        i = 0;
    }
    b = i;
    if (gHit.ndefense >= 0) {
        do {
            i++;
            b += gHit.defense * 100 - gHit.defense * (u16)randomRange(0, gHit.to->items[1].luck);
        } while (i <= gHit.ndefense);
    }
    gHit.strength = (attackSum - b) * gHit.power / 20000;
    t = (gHit.attack - gHit.defense) / 2;
    if (gHit.strength < t) {
        gHit.strength = t;
    }
    if (gHit.strength < 0) {
        gHit.strength = randomRange(0, 3);
    }
    gHit.strengthBefore = gHit.strength;
    gHit.reduced = gHit.strength;
}

/* Strength of an element. */
void hitElementStrength(void) {
    s32 i, attackSum, t, r;

    for (i = 0, attackSum = 0; i <= gHit.nmagic + gHit.magic; i++) {
        s32 r = (u16)randomRange(0, (u16)gHit.element->luck);

        attackSum += gHit.element->power * 100 - gHit.element->power * r;
    }
    for (i = 0, t = 0; i <= gHit.nmagicDefense; i++) {
        s32 r = (u16)randomRange(0, gHit.to->items[1].luck);

        t += gHit.magicDefense * 100 - gHit.magicDefense * r;
    }
    gHit.strength = (attackSum - t) * gHit.power / 400000;
    r = (gHit.element->power - gHit.magicDefense) / 4;
    if (gHit.strength < r) {
        gHit.strength = r;
    }
    if (gHit.strength < 0) {
        gHit.strength = (u16)randomRange(0, 3);
    }
    gHit.strengthBefore = gHit.strength;
    gHit.reduced = gHit.strength;
    if (gFighters[gHit.who].stats.percent[4] > 100) {
        gHit.reduced = gHit.strength * 120 / 100;
    }
    if (gFighters[gHit.who].stats.percent[4] < 100) {
        gHit.reduced = gHit.reduced * 80 / 100;
    }
}

/* How much is healed. */
void hitHealStrength(s16 percent) {
    s32 i, sum;

    sum = i = 0;
    for (; i <= gHit.nmagic; i++) {
        sum += percent * 100 - (u16)randomRange(0, (u16)percent);
    }
    gHit.strength = sum / 400;
    if (gHit.strength < 0)
        gHit.strength = 1;
}

/* Healing with the strength in Element.chance. */
void hitHealStrengthA(void) {
    hitHealStrength(gHit.element->chance);
}

/* Healing with the strength in Element.luck. */
void hitHealStrengthC(void) {
    hitHealStrength(gHit.element->luck);
}

/* Strength of an element that uses the attack of the weapon. */
void hitTechStrengthOf(s16 attack) {
    s32 i, attackSum, t, v;

    i = 0;
    attackSum = 0;
    for (; i <= gHit.nattack; i++) {
        attackSum += attack * 100 - attack * (u16)randomRange(0, (u16)gHit.element->luck);
    }
    i = 0;
    t = 0;
    for (; i <= gHit.ndefense; i++) {
        t += gHit.defense * 100 - gHit.defense * (u16)randomRange(0, gHit.to->items[1].luck);
    }
    gHit.strength = (attackSum - t) * gHit.power / 400000;
    v = (gHit.attack - gHit.defense) / 4;
    if (gHit.strength < v) {
        gHit.strength = v;
    }
    if (gHit.strength < 0) {
        gHit.strength = 1;
    }
    gHit.reduced = gHit.strengthBefore = gHit.strength;
}

/* The strength of a tech is Element.power. */
void hitTechStrength(void) {
    hitTechStrengthOf(gHit.element->power);
}

/* Items heal a fixed number. */
void hitFixedHealStrength(void) {
    gHit.strength = (u16)gHit.element->chance;
}

/* PiggyBoink: stronger by a number of the saved game. */
void hitPiggyBoinkStrength(s16 factor) {
    hitTechStrengthOf((s16)((u16)gHit.element->power + gSavePiggyBoink * factor));
}

/* Give back stamina, at most 7.0. */
void hitGiveStamina(s16 points) {
    Fighter *fighter = gFighters;
    BattleHit *hit = &gHit;

    if ((s16)(fighter[hit->target].s.stamina += points * 10) >= 0x47) {
        fighter[hit->target].s.stamina = 0x46;
    }
}

/* Used elements of the target can be used again, each with this chance in percent. */
void hitRecoverElements(s16 chance) {
    s32 i;

    for (i = 0; i < 80; i++) {
        if ((u16)randomRange(0, 99) < chance) {
            u16 v = gFighters[gHit.target].gridState[i];

            if (v & 1)
                gFighters[gHit.target].gridState[i] = v & 0xFFFE;
        }
    }
}

/* The target gets a status (its number and the word it is in), if it is not immune and does not have it. */
void statusAdd(u8 number, u8 word) {
    u32 bit;
    s32 j;
    BattleHit *hit;
    u8 k;

    bit = statusBit(number);
    hit = &gHit;
    j = word;
    if (!(bit & hit->toStatus[j]) && !(hit->immune[j] & statusBit(number))) {
        charStatus(hit->toChar)[j + 2] |= bit;
        if (bit & gTimedStatus[j]) {
            k = gStatusTimers[number + (j << 5)];
            hit->toTimers->b[k] = gTimerLengths[k] * hit->time;
            if (j == 0 && (bit & STATUS_FROZEN)) {
                gFighters[hit->target].s.defends = 1;
                gDefendStarts = 1;
                gFighters[hit->target].s.wait += 3;
            }
        }
    }
}

/* Take a status away again; fromCaster: from who acts, otherwise from the target. */
void statusRemove(u8 status, u8 word, u8 fromCaster) {
    u32 mask = statusBit(status);

    if (fromCaster != 0) {
        charStatus(gHit.byChar)[word + 2] &= ~mask;
    } else {
        charStatus(gHit.toChar)[word + 2] &= ~mask;
    }
    if (mask & gTimedStatus[word]) {
        if (fromCaster != 0) {
            gFighters[gHit.who].timers[gStatusTimers[status + word * 32]] = 0;
        } else {
            gHit.toTimers->b[gStatusTimers[status + word * 32]] = 0;
        }
    }
}

/* Try to give the target the statuses in first and second (bits 31 to 29 of second: ...); 1: one of them worked. */
u8 statusTry(s32 first, s32 second) {
    s32 v[2];
    u8 r = 0;
    u8 byItem = 0;
    s32 kindBits, i, j, h, chance;

    if (gHit.toStatus[1] & 0x10000) {
        return 0;
    }
    kindBits = second & 0xE0000000;
    v[0] = first;
    v[1] = second;
    if (kindBits != 0) {
        Character *character = gHit.toChar;
        u8 g = (u32)(character->accessories[0] - 0xF9) < 3;

        if ((u32)(character->accessories[1] - 0xF9) < 3) {
            g = 1;
        }
        if ((u32)(character->accessories[2] - 0xF9) < 3) {
            g = 1;
        }
        if (g) {
            if (character->itemStatus2 & kindBits) {
                character->itemStatus2 &= 0x1FFFFFC0;
            }
            gHit.toStatus[1] &= 0x1FFFFFC0;
            byItem = 1;
            v[1] |= gHit.element->color >> 2;
        } else {
            v[1] = second & 0x1FFFFFC0;
        }
    }
    if (v[1] & 0x3F) {
        gHit.toChar->status2 &= ~0x3F;
    }
    h = gHit.element->chance;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 0x20; i++) {
            if (hasStatusBit(v[j], (u8)i) != 0) {
                if (!(gHit.immune[j] & statusBit((u8)i))) {
                    u8 byChance;

                    if (hasStatusBit(gHit.weak[j], (u8)i) != 0) {
                        chance = h << 1;
                    } else {
                        chance = h;
                    }
                    byChance = 1;
                    if (byItem) {
                        if (j == 1 && (i < 6 || i > 0x1C)) {
                            statusAdd((u8)i, 1);
                            byChance = 0;
                        }
                    }
                    if (byChance) {
                        if (chance >= (u16)randomRange(1, 0x63)) {
                            statusAdd((u8)i, (u8)j);
                            r = 1;
                        }
                    }
                }
            }
        }
    }
    return r;
}

/* Nothing to do at the end of an attack. */
void hitAttackEnd(void) {
}

/* The status of the element. */
u8 statusTryElement(void) {
    return statusTry(gHit.element->cures, gHit.element->cures2 & 0xE007FFFF);
}

/* All of them for sure. */
void statusAddAll(u32 bits, u8 word) {
    s32 i;

    for (i = 0; i < 0x20; i++) {
        if (hasStatusBit(bits, i)) {
            statusAdd(i, word);
        }
    }
}

/* Take all of them away. */
void statusRemoveAll(s32 bits, u32 bits2, s32 ofActor) {
    u32 bits12[2];
    s32 i, j;

    bits12[0] = bits;
    bits12[1] = bits2;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 0x20; i++) {
            if (hasStatusBit(bits12[j], i)) {
                statusRemove(i, j, ofActor);
            }
        }
    }
}

/* The element takes its status away. */
void statusCureElement(void) {
    statusRemoveAll(gHit.element->cures, gHit.element->cures2 & 0xE007FFFF, 0);
}

/* statusTry again. */
u8 statusTryThrough(void) {
    return ((u8 (*)())statusTry)() /* its own arguments go through */;
}

/* Who is hit wakes up and is no longer confused, unless the hit does just that. */
void statusWakeUp(s32 hitStatus) {
    if (!(hitStatus & 0x4000)) {
        statusRemove(0xE, 0, 0);
    }
    if (!(hitStatus & 0x100000)) {
        statusRemove(0x14, 0, 0);
    }
}

/* Does nothing. */
void hitEmpty(void) {
}

/* Nothing to do at the end of an element. */
void hitElementEnd(void) {
}
