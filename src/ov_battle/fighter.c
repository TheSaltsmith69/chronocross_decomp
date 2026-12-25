#include "battle.h"
#include "ov_battle/battle_parts.h"

/* Loading the fighters: values, files, textures, elements; and turning them. */

/* the first 0xB0 bytes of a Character */
typedef struct { u8 b[0xB0]; } MonsterData;
typedef struct { u8 pad0[0x1C]; u8 color4Low, color4High; } TextureFile;

/* Lay out the element grid of the fighter that has been loaded. */
void gridLayOut(void) {
    s32 i, j, n;
    u16 x;
    u8 k = gFighterLoad.slot;
    Fighter *fighter;
    Element *element;

    gFighters[k].s.topRow = -1;
    element = gBattleElements;
    element->color = 0;
    fighter = &gFighters[k];
    for (i = 0; i < 8 * 10; i++) {
        fighter->grid[i] = 0;
        gFighters[k].gridSave[i] = 0xFFFF;
    }
    for (i = 0, n = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            if (hasFighterBit(fighter->c.gridOpen[i], j) != 0) {
                if ((gFighters[k].gridState[i * 10 + j] = (u8)((fighter->c.grid[n] & 0x4000) >> 8)) != 0) {
                    fighter->grid[i * 10 + j] = 0;
                    gFighters[k].gridSave[i * 10 + j] = 0xFFFF;
                } else {
                    if ((fighter->grid[i * 10 + j] = fighter->c.grid[n] & 0x7FFF) != 0) {
                        gFighters[k].s.topRow = i;
                    }
                    gFighters[k].gridSave[i * 10 + j] = gBattleParty[k] * 48 + n;
                    if (element[fighter->grid[i * 10 + j]].level - 1 != i) {
                        if (i < element[fighter->grid[i * 10 + j]].level - 1) {
                            x = (element[fighter->grid[i * 10 + j]].level - 1 - i) << 8;
                        } else {
                            x = ((i - (element[fighter->grid[i * 10 + j]].level - 1)) << 8) | 0x8000;
                        }
                        gFighters[k].gridState[i * 10 + j] |= x;
                    }
                    if (element[fighter->grid[i * 10 + j]].level == 0) {
                        gFighters[k].gridState[i * 10 + j] = (u8)gFighters[k].gridState[i * 10 + j];
                    }
                }
                n++;
                gFighters[k].gridState[i * 10 + j] |= *(u16 *)&element[fighter->grid[i * 10 + j]].flags & 0x30;
            }
        }
    }
    memmove(gStartGrids[k], gFighters[k].grid, 0xA0);
}

/* A third. */
static __inline__ s32 third(s32 number) {
    return number / 3;
}

/* Add up what the equipment gives. */
void equipmentAdd(u8 n) {
    s16 attackMore = 0;
    s16 magicMore = 0;
    s16 aimMore = 0;
    s16 defenseMore = 0;
    s16 magicDefenseMore = 0;
    s16 evadeMore = 0;
    s32 immune0 = 0;
    s32 immune1 = 0;
    Fighter *fighter = &gFighters[n];
    Character *character = &fighter->c;
    FighterStats *stats = &gFighters[n].stats;
    s32 i = 0;
    s32 aimPart;
    s16 v;

    for (; i < 3; i++) {
        if (fighter->items[i + 2].bonuses & 0x20) {
            attackMore += fighter->items[i + 2].power;
            magicMore += fighter->items[i + 2].magic;
            aimMore += fighter->items[i + 2].aim;
        }
        if (fighter->items[i + 2].bonuses & 0x40) {
            defenseMore += fighter->items[i + 2].power;
            magicDefenseMore += fighter->items[i + 2].magic;
            evadeMore += fighter->items[i + 2].aim;
            immune0 |= fighter->items[i + 2].immune0;
            immune1 |= fighter->items[i + 2].immune1;
        }
        stats->hitsHarder |= fighter->items[i + 2].bonuses & 4;
        stats->takesLess |= fighter->items[i + 2].bonuses & 8;
        if (fighter->items[i + 2].bonuses & 0x80) {
            if (fighter->items[i + 2].power >= 0x50) {
                gFighterBonuses[n].statusTime -= fighter->items[i + 2].power & 0x7F;
            } else {
                gFighterBonuses[n].statusTime += fighter->items[i + 2].power;
            }
            gFighterBonuses[n].staminaRecovery += fighter->items[i + 2].magic;
        }
        gFighterBonuses[n].flags |= fighter->items[i + 2].bonuses & 0xD;
    }
    gBattleChars[n].variant = fighter->items[0].kind;
    stats->attack = fighter->items[0].power + attackMore;
    stats->defense = fighter->items[1].power + defenseMore;
    v = fighter->items[0].aim + aimMore;
    if (v >= 100) {
        v = 99;
    }
    aimPart = v * 200 / 300;
    stats->hits[0] = third(character->accuracy) + aimPart;
    stats->hits[1] = third(character->accuracy2) + aimPart;
    stats->hits[2] = third(character->accuracy3) + aimPart;
    stats->evade = evadeMore + (character->agility + fighter->items[1].aim);
    stats->magic = fighter->items[0].magic + magicMore + 1;
    stats->magicDefense = fighter->items[1].magic + magicDefenseMore + 1;
    stats->immune0 = character->immune0 | fighter->items[1].immune0 | immune0;
    stats->immune1 = character->immune1 | fighter->items[1].immune1 | immune1;
    character->itemStatus |= fighter->items[0].status | fighter->items[1].status | fighter->items[2].status | fighter->items[3].status | fighter->items[4].status;
    character->itemStatus2 |= fighter->items[0].status2 | fighter->items[1].status2 | fighter->items[2].status2 | fighter->items[3].status2 | fighter->items[4].status2;
    stats->resists = fighter->items[1].immune1 | immune1;
    stats->weaponKind = fighter->items[0].weaponKind & 0x1F;
    stats->percent[0] = stats->percent[1] = stats->percent[2] = stats->percent[3] = stats->percent[4] = stats->percent[5] = 100;
}

/* Look up the five things a fighter wears. */
void equipmentLookUp(u8 n) {
    u8 worn[5];
    s32 i;
    Fighter *fighter;
    Equipment *equipment;
    u8 *r;
    Equipment *table = (Equipment *)unpackNew((void *)gFighterTableFile[5], 1);

    i = 0;
    fighter = &gFighters[n];
    worn[0] = fighter->c.weapon;
    worn[1] = gFighters[n].c.armor;
    worn[2] = gFighters[n].c.accessories[0];
    worn[3] = gFighters[n].c.accessories[1];
    worn[4] = gFighters[n].c.accessories[2];
    equipment = table;
    r = worn;
    for (; i < 5; i++) {
        memmove(&gFighters[n].items[i], &equipment[r[i]], sizeof(Equipment));
    }
    memFree(table);
    equipmentAdd(n);
}

/* Enter a fighter in the engine's list. */
void fighterEnter(u8 n) {
    Fighter *fighter = &gFighters[n];
    FighterState *state = &gFighters[n].s;

    gBattleChars[n].actor = state->actor;
    gBattleChars[n].pos.vx = state->actor->pos.vx >> 12;
    gBattleChars[n].pos.vy = state->actor->pos.vy >> 12;
    gBattleChars[n].pos.vz = state->actor->pos.vz >> 12;
    gBattleChars[n].model = fighter->c.portrait;
    gBattleChars[n].element = fighter->c.element;
    gBattleChars[n].sex = fighter->c.sex;
    gBattleChars[n].weapon = fighter->c.weapon;
    gBattleChars[n].flags = (gBattleChars[n].flags & ~0x70) | 2;
    gFighterList[gFighterCount] = n;
    gFighterCount++;
    fighter->lastTarget = fighter->lastTarget2 = 3;
    fighter->c.itemStatus |= 0x400400;
}

/* Raise a value of a monster by a part of what the party is ahead: 0, 1/16, 1/8 or 1/4. */
void monsterRaiseValue(u8 *value, u8 how) {
    s16 v = *value;

    switch (how) {
    case 1:
        v += gMonsterRaise / 16;
        break;
    case 2:
        v += gMonsterRaise / 8;
        break;
    case 3:
        v += gMonsterRaise / 4;
        break;
    }
    if (v > 255)
        v = 255;
    *value = v;
}

/* Make a monster stronger when the party is ahead of its level: four of its values. */
void monsterRaise(u8 n) {
    Fighter *fighter = &gFighters[n];
    s32 v = fighter->c.raiseFrom & 0x7F;

    if (v < (s16)gSave.summonStars) {
        gMonsterRaise = gSave.summonStars - v;
        if (gMonsterRaise < 0)
            gMonsterRaise = 0;
        monsterRaiseValue(&gFighters[n].c.strength, fighter->c.raises & 3);
        monsterRaiseValue(&gFighters[n].c.resistance, (fighter->c.raises & 0xC) >> 2);
        monsterRaiseValue(&gFighters[n].c.magic, (fighter->c.raises & 0x30) >> 4);
        monsterRaiseValue(&gFighters[n].c.magicResistance, fighter->c.raises >> 6);
    }
}

/* Take fighters away before others are loaded: the last ones of the party, or one. */
void fightersTakeAway(void) {
    s32 i, j, n;
    void *weapon;
    FighterState *state;

    gLeavingCount = gFighterLoad.count;
    if (gFighterLoad.mode == 0) {
        for (i = 2; gLeavingCount != 0; i--) {
            state = &gFighters[i].s;
            gBattleChars[i].flags &= ~2;
            weapon = memAlloc(state->weaponSize, 1, 3);
            gFighterLoad.weapons[i] = weapon;
            memmove(weapon, state->weapon, state->weaponSize);
            actorFreeResources(state->actor);
            if (state->weaponDrawn != 0) {
                resourceUnuse(gFighterFiles[i]);
                state->weaponDrawn = 0;
            }
            memFree(gFighters[i].s.model);
            for (j = 0; gFighterList[j] != i; j++) {
            }
            for (; j < 9; j++) {
                gFighterList[j] = gFighterList[j + 1];
            }
            gFighterCount--;
            gLeavingCount--;
        }
    } else {
        n = gFighterLoad.slot;
        gBattleChars[n].flags &= ~2;
        state = &gFighters[n].s;
        gKeptHp.hp = gFighters[gFighterLoad.slot].c.hp;
        if (gFighters[gFighterLoad.slot].c.portrait < 0x40) {
            if (gFighterLoad.mode == 1) {
                memmove(&gFighters[9], &gFighters[gFighterLoad.slot], sizeof(Fighter));
            }
            gFighterLoad.keptSlot = gFighterLoad.slot;
            gKeptHp.hp = gFighters[gFighterLoad.slot].c.hp;
            gKeptHp.max = gFighters[gFighterLoad.slot].c.maxHp;
            gKeptStatus = gFighters[gFighterLoad.slot].c.status & 0x80;
        } else {
            actorFreeResources(gFighters[gFighterLoad.slot].s.actor);
        }
        if (gFighterLoad.cancelled == 0) {
            gFighterLoad.kept = 1;
        }
        if (state->weaponDrawn != 0) {
            resourceUnuse(gFighterFiles[gFighterLoad.slot]);
            state->weaponDrawn = 0;
        }
        fileSetDirectory(6);
        gFighterTableFile = memAlloc(fileSize(0x77), 1, 3);
        fileLoad(0x77, gFighterTableFile, 0);
        for (i = 0; gFighterList[i] != gFighterLoad.slot; i++) {
        }
        for (; i < 9; i++) {
            gFighterList[i] = gFighterList[i + 1];
        }
        gFighterCount--;
    }
    gFighterLoad.running = 0;
}

/* Loading a fighter, step 0: memory. */
u8 fighterLoadMemory(void) {
    u32 *table;

    if (filesLoading())
        return 0;
    memNameNext(gMemNameChar);
    gFighters[gFighterLoad.slot].s.model = memAlloc(0x12000, 0, 3);
    if (gFighterLoad.mode) {
        table = memAlloc(fileSize(0x77), 1, 3);
        gFighterTableFile = table;
        fileLoad(0x77, table, 0);
    }
    return 1;
}

/* Step 1: who it is; load the files of the model. */
u8 fighterLoadFiles(void) {
    u8 id = gFighterLoad.slot;
    Fighter *fighter;
    FighterState *state;
    MonsterData *data;
    u8 k;
    s32 n, nfiles;

    if (filesLoading() != 0) {
        return 0;
    }
    if (gFighterLoad.mode != 0) {
        gFighterTableFile = memMoveUp(gFighterTableFile, 1);
    }
    fighter = &gFighters[id];
    state = &gFighters[id].s;
    switch (gFighterLoad.mode) {
    case 1:
        archiveToPointers(gFighterTableFile);
        bzero(fighter, sizeof(Fighter));
        state->gridRow = -1;
        if (gFighterLoad.who >= 0x40) {
            data = (MonsterData *)unpackNew((void *)gFighterTableFile[2], 1);
            memmove(fighter, &data[gFighterLoad.who - 0x40], sizeof(MonsterData));
            memFree(data);
        } else if (gFighterLoad.mode != 0 && gFighterLoad.kept != 0) {
            gFighterLoad.kept = 0;
            if (gFighterLoad.mode == 1) {
                memmove(&gFighters[gFighterLoad.slot], &gFighters[9], sizeof(Fighter));
            }
        } else {
            memmove(fighter, &gSave.chars[gFighterLoad.who], sizeof(Character));
        }
        fighter->c.hp = gKeptHp.hp;
        fighter->c.maxHp = gKeptHp.max;
        fighter->c.status |= gKeptStatus;
        break;
    case 2:
        archiveToPointers(gFighterTableFile);
        gFighterLoad.kept = 0;
        fighter->c.hp = gKeptHp.hp;
        fighter->c.maxHp = gKeptHp.max;
        fighter->c.status |= gKeptStatus;
        break;
    }
    state->model = gFighterLoad.models[id];
    fileSetDirectory(0xE);
    k = fighter->c.portrait;
    if (gFighterLoad.mode == 2) {
        k = gFighterLoad.who;
    }
    n = k * 3;
    gFighterLoad.size = fileSize(n + 2);
    gFighterModelFile = memAlloc(gFighterLoad.size, 1, 3);
    gFileLoads[0].file = n + 2;
    gFileLoads[0].dst = gFighterModelFile;
    gFighterLoad.size = fileSize(n + 3);
    gFileLoads[1].file = n + 3;
    gFileLoads[1].dst = state->model;
    nfiles = 2;
    if (fighter->c.weapon != 0 && fighter->c.hasWeapon != 0 && gFighterLoad.mode != 0) {
        gFighterWeaponFile = memAlloc(fileSize(n + 4), 1, 3);
        nfiles = 3;
        gFileLoads[2].file = n + 4;
        gFileLoads[2].dst = gFighterWeaponFile;
    }
    gFileLoads[nfiles].file = 0;
    gFileLoads[nfiles].dst = 0;
    fileListLoad(gFileLoads, 0x80);
    return 1;
}

/* Step 2: textures, equipment, weapon. */
u8 fighterLoadTextures(void) {
    u8 id = gFighterLoad.slot;
    void *t;
    TextureFile *textures;
    Fighter *fighter, *allFighters;
    FighterState *state;
    s32 k, dst, n;

    if (filesLoading() != 0) {
        return 0;
    }
    gNewModelHasEyes = 0;
    if (gFighterLoad.who < 0x40) {
        archiveToPointers(gFighterModelFile);
        t = (void *)gFighterModelFile[2];
        imagesLoad(t, 1, 0x3C0, id * 32 + 0x100, 1, 0, id * 2 + 0xF0);
        t = (void *)gFighterModelFile[1];
        imagesLoad(t, 1, id * 64 + 0x280, 0, 1, 0, id * 2 + 0xF0);
        textures = t;
    } else {
        imagesLoad(gFighterModelFile, 1, id * 64 + 0x280, 0, 1, 0, id * 2 + 0xF0);
        textures = (TextureFile *)gFighterModelFile;
    }
    if (textures->color4Low != 0) {
        gNewModelHasEyes = 1;
    } else if (textures->color4High != 0) {
        gNewModelHasEyes = 1;
    }
    if (gFighterLoad.mode != 0) {
        equipmentLookUp(id);
        if (gFighterLoad.who >= 0x40) {
            monsterRaise(id);
        }
        memFree(gFighterTableFile);
    }
    DrawSync(0);
    memFree(gFighterModelFile);
    allFighters = gFighters;
    fighter = &allFighters[id];
    if (fighter->c.weapon != 0 && fighter->c.hasWeapon != 0) {
        state = &gFighters[id].s;
        textures = state->model;
        dst = (s32)textures + gFighterLoad.size;
        if (gFighterLoad.mode != 0) {
            archiveToPointers(gFighterWeaponFile);
            k = (fighter->items[0].kind * 2 | 1) & 0xFF;
            t = (void *)gFighterWeaponFile[k];
            timLoadAt(t, id * 16 + 0x180, 0x1FF, 0x180, id * 85 + 0x100);
            t = (void *)gFighterWeaponFile[k + 1];
            n = (gFighterWeaponFile[k + 2] - (s32)t + 3) & ~3;
            gFighterLoad.size += n;
            state->weaponSize = n;
            state->weapon = (void *)dst;
            memmove((void *)dst, (void *)gFighterWeaponFile[k + 1], n);
            return 1;
        }
        gFighterLoad.size += state->weaponSize;
        state->weapon = (void *)dst;
        memmove((void *)dst, gFighterLoad.weapons[id], state->weaponSize);
        memFree(gFighterLoad.weapons[id]);
    }
    return 1;
}

/* A number from 0 to 99 as two characters. */
static __inline__ s32 twoDigits(u8 n) {
    s32 tens = (u8)(n / 10);
    s32 ones = (u8)(n % 10);

    return (tens + '0') + (ones + '0') * 256;
}

/* Step 3: put its model on the ground. */
void fighterLoadPlace(void) {
    MATRIX matrix;
    u8 id = gFighterLoad.slot;
    Formation *form = &gFormation;
    Fighter *fighter = &gFighters[id];
    FighterState *state = &gFighters[id].s;
    Model *weapon;
    FighterStates *all;
    void *t;
    u8 *model;
    u32 n;

    if (gFighterLoad.mode == 2) {
        gSave.chars[43].portrait = fighter->c.portrait = gFighterLoad.who;
    }
    model = state->model;
    t = model + 0x13000;
    state->actorMemEnd = t;
    t = model + gFighterLoad.size;
    state->actor = t;
    switch (id) {
    case 0:
        gPartyActor0 = state->actor;
        break;
    case 1:
        gPartyActor1 = state->actor;
        break;
    case 2:
        gPartyActor2 = state->actor;
        break;
    }
    actorFileToPointers(state->model);
    weapon = actorCreateAt(state->model, state->actor, state->actorMemEnd);
    actorSetTexture(state->actor, 1, 0, id * 64 + 0x280, 0);
    if (fighter->c.portrait < 0x40) {
        actorSaveOpenEyes(state->actor);
    }
    actorSetClut(state->actor, 0, id * 2 + 0xF0);
    actorMoveUvDown(state->actor);
    if (fighter->c.weapon != 0 && fighter->c.hasWeapon != 0) {
        actorSetWeapon(state->actor, state->weapon, 0);
        actorSetWeapon(state->actor, state->weapon, 1);
        actorMakeWeaponsAt(state->actor, weapon, state->actorMemEnd);
        if (gFighterLoad.mode != 0) {
            modelSetClut(weapon, id * 16 + 0x180, 0x1FF);
            weapon->uvAdd = id * 85 * 256;
            modelApplyUvAdd(weapon);
            n = fighter->c.portrait;
            resourceWrapIn(gFighterFiles[id], 0xE, twoDigits(n), weapon);
            state->weaponDrawn = 1;
        }
    }
    state->actor->rot.vx = 0;
    state->actor->rot.vy = form->angle[id] << 9;
    state->actor->rot.vz = 0;
    state->x = state->actor->pos.vx = gGroundPlacesX[form->place[id] & 0xF];
    state->actor->pos.vy = 0;
    state->y = 0;
    state->z = state->actor->pos.vz = gGroundPlacesZ[form->place[id] >> 4];
    state->actor->flags |= 1;
    state->angle = state->homeAngle = form->angle[id] << 3;
    fighter->c.turnTime = 8;
    state->wait = 8;
    fighterEnter(id);
    charBits(id).modelEyes = gNewModelHasEyes;
    actorStartMotion(state->actor, 1, 0);
    actorUpdateMotion(state->actor);
    if (gFighterLoad.mode == 0) {
        scriptStart(state->actor, 8, 0);
    } else {
        scriptStart(state->actor, 4, 0);
    }
    actorBoneMatrices(state->actor);
    actorWorldMatrices(state->actor);
    actorGetBox(state->actor, &state->actor->min, &state->actor->max);
    actorUpdateMatrices(state->actor);
    all = &gFighterStates[id];
    actorAttachPoint(state->actor, 0xB, &all->s.middle, &matrix);
    if (gFighterLoad.who >= 0x40) {
        if (!(fighter->c.sex & 0xC000)) {
            s32 w = (u16)randomRange(1, 2) << 14;

            fighter->c.sex |= w;
        }
        charBits(id).eyes = 0;
    } else {
        charBits(id).eyes = 1;
    }
    statusCombineAll();
    lockElementsByStatus(id);
}

/* Step 4: name and elements. */
void fighterLoadElements(void) {
    u8 k = gFighterLoad.slot;
    Fighter *fighter = &gFighters[k];
    FighterState *state = &gFighters[k].s;
    u8 name;
    s32 monster, i;

    if (gFighterLoad.who >= 0x40) {
        monster = 1;
        name = gFighterLoad.who - 0x40;
    } else {
        if (fighter->c.portrait == 0x31) {
            name = 0x31;
        } else if (fighter->c.portrait >= 0x2B && fighter->c.portrait <= 0x30) {
            name = 0x2B;
        } else {
            name = gFighterLoad.who;
        }
        monster = 0;
    }
    fighterSetName(k, name, monster, 0);
    gFighters[k].s.panelX = gPanelsX[gBattle.lastMember][k];
    gFighters[k].s.panelY = gPanelsY;
    if (gFighterLoad.mode != 0) {
        if (gFighterLoad.who >= 0x40) {
            for (i = 0; i < 0x30; i++) {
                fighter->c.grid[i] &= 0x3FFF;
            }
        }
        if (gFighterLoad.mode == 1) {
            gridLayOut();
        }
        gFighterLoad.arrived = gFighterLoad.slot + 1;
    }
    state->panelOn = 1;
    gStatusRefresh.v = 1;
    if (gFighters[gFighterLoad.slot].c.weapon != 0 && gFighters[gFighterLoad.slot].c.hasWeapon != 0 && gFighterLoad.mode != 0) {
        memFree(gFighterWeaponFile);
    }
    gFighterLoad.cancelled = 0;
}

/* Go on loading. */
void fighterLoad(void) {
    if (gFighterLoad.running != 0) {
        switch (gFighterLoad.step) {
        case 0:
            if (fighterLoadMemory() == 0)
                break;
            gFighterLoad.step++;
            break;
        case 1:
            if (fighterLoadFiles() == 0)
                break;
            gFighterLoad.step++;
            break;
        case 2:
            if (fighterLoadTextures() == 0)
                break;
            gFighterLoad.step++;
            break;
        case 3:
            fighterLoadPlace();
            gFighterLoad.step++;
            break;
        case 4:
            fighterLoadElements();
            if (gFighterLoad.mode != 0 || --gFighterLoad.count == 0) {
                gFighterLoad.running = 0;
                gFighterLoad.done = 1;
            } else {
                gFighterLoad.step = 0;
                gFighterLoad.slot = gFighterLoad.next;
                gFighterLoad.who = gFighterLoad.list[gFighterLoad.next];
                gFighterLoad.next--;
            }
            semaphoreDown();
            break;
        }
    }
}

/* Somebody else is to take the place of a fighter. */
void fighterReplace(void) {
    if (gFighterLoad.pipModel) {
        gFighterLoad.mode = 2;
    } else {
        gFighterLoad.mode = 1;
    }
    gFighterLoad.done = 0;
    fightersTakeAway();
    semaphoreUp();
}

/* Begin to load the one who takes the place. */
void fighterReplaceLoad(void) {
    gFighterLoad.running = 1;
    gFighterLoad.step = 1;
}

/* Give back the memory of the last n of the party, ... */
void partyTakeAway(u8 n) {
    s32 j = 2;

    if ((u8)(n - 1) < 3) {
        if (gBattleParty[2] != 0xFF) {
            FighterLoad *loader = &gFighterLoad;

            loader->next = 1;
            loader->mode = 0;
            loader->count = n;
            loader->done = 0;
            for (; n != 0; n--) {
                u8 v = gFighters[j].c.portrait;

                if (v < 0x40)
                    loader->list[j] = gBattleParty[j];
                else
                    loader->list[j] = v;
                j--;
            }
            fightersTakeAway();
            semaphoreUp();
        } else {
            semaphoreUp();
            memFree(gFighters[2].s.model);
        }
    }
}

/* ... and load them again. */
void partyLoadAgain(void) {
    if (gBattleParty[2] != 0xFF) {
        FighterLoad *loader = &gFighterLoad;
        s32 v = loader->list[2];

        loader->running = 1;
        loader->step = 0;
        loader->slot = 2;
        gFighterLoad.who = v;
    } else {
        memNameNext(gMemNameChar);
        gFighters[2].s.model = memAlloc(0x12000, 0, 3);
        semaphoreDown();
    }
}

/* Tell the engine who is in the battle. */
void battleCharsInit(void) {
    s32 i;

    for (i = 0; i < 9; i++)
        bzero(&gBattleChars[i], sizeof(BattleChar));
    setCharFinder(getBattleCharOf);
    setCasterFinder(getCasterOf);
    setTargetFinder(getTargetOf);
    setActionFinder(getBattleAction);
    setNextActionFinder(getBattleActionIfMore);
    setCasterFinder2(getCasterOf);
    fontSelect(0x14);
    for (i = 0; i < 4; i++)
        gMarkerSprites[i] = shapeGet(gBattleFont, i + 1);
}

/* lookupChar: all, ... */
BattleChar *getBattleCharOf(s32 i) {
    BattleChar *who;

    if (i < 0) {
        who = (BattleChar *)otherBattleChar();
    } else if (gFighterList[i] == 0xFF) {
        who = 0;
    } else {
        who = &gBattleChars[gFighterList[i]];
    }
    return who;
}

/* ... lookupCaster: the casters, ... */
BattleChar *getCasterOf(s32 i) {
    BattleChar *who;

    if (i < 0) {
        who = otherCaster();
    } else if (gCasters[i] == 0xFF) {
        who = 0;
    } else {
        who = &gBattleChars[gCasters[i]];
    }
    return who;
}

/* ... lookupTarget: the targets, ... */
BattleChar *getTargetOf(s32 i) {
    BattleChar *who;

    if (i < 0) {
        who = otherTarget();
    } else if (gBattle.targets[i] == 0xFF) {
        who = 0;
    } else {
        who = &gBattleChars[gBattle.targets[i]];
    }
    return who;
}

/* ... lookupAction: what they do. */
BattleAction *getBattleAction(void) {
    return &gAction;
}

/* The same, but only while more of it is to come. */
BattleAction *getBattleActionIfMore(void) {
    if (gBattle.caster < 3) {
        if (gAttacksWaiting < 2) {
            return 0;
        }
        return &gAction;
    }
    if (gOrderCount > 0) {
        return &gAction;
    }
    return 0;
}

/* Turn a fighter toward another one, or to where it looked at first if they are the same. */
void fighterTurnTo(u8 turning, u8 toward) {
    SVECTOR *mark;
    MATRIX *matrix;
    FighterStates *turningStates;
    FighterStates *towardStates;
    Actor *actor;
    SVECTOR *v;
    FighterStates *g;
    s32 t;

    turningStates = &gFighterStates[turning];
    towardStates = &gFighterStates[toward];
    actor = turningStates->s.actor;
    if ((u16)actor->signal != 8) {
        if (turning != toward) {
            turningStates->s.actor->rot.vy = ratan2(actor->pos.vx - towardStates->s.actor->pos.vx, actor->pos.vz - towardStates->s.actor->pos.vz);
        } else {
            actor->rot.vy = turningStates->s.homeAngle << 6;
        }
        t = (u16)turningStates->s.actor->rot.vy & 0xFFF;
        turningStates->s.angle = t / 64;
        g = &gFighterStates[toward];
        getMark(towardStates->s.actor, 0, &mark, &matrix);
        v = &g->s.lookPoint;
        *v = *mark;
        ApplyMatrixSV(matrix, v, v);
        v->vx += matrix->t[0];
        v->vy += matrix->t[1];
        v->vz += matrix->t[2];
    }
}

/* Turn a fighter to a place. */
void fighterTurnToPlace(u8 n, VECTOR *to) {
    FighterStates *states = &gFighterStates[n];
    Actor *actor = states->s.actor;

    states->s.actor->rot.vy = ratan2(actor->pos.vx - to->vx, actor->pos.vz - to->vz);
    states->s.angle = (states->s.actor->rot.vy & 0xFFF) / 64;
}

/* While the player chooses a target: the others half transparent. */
void targetFadeOthers(void) {
    s32 i;

    targetFadeNobody();
    if (gMiddleView == 1) {
        for (i = 0; i < 9; i++) {
            if (hasFighterBit(gTakingPart, i)) {
                gFighters[i].s.actor->flags |= 2;
            }
        }
        gFighters[gBattle.target].s.actor->flags &= 0xFFFD;
        if (gFighters[gBattle.target].s.hidden == 0) {
            gFighters[gBattle.target].s.actor->flags &= 0xFFFC;
        }
    }
}
