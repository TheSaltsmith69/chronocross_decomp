#include "field.h"

/* Start of a New Game+: what the new game takes over from the finished one. */

extern u8 gNotTakenOver[];           /* items that are not taken over */

/* The item in this place of the old list, or -1. */
s32 newGamePlusItem(s32 place) {
    s32 v = gOldSave->items[place];
    s32 i;

    if (gOldSave->itemCounts[place] == 0) {
        return -1;
    }
    for (i = 0; i < 11; i++) {
        if (gNotTakenOver[i] == v) {
            return -1;
        }
    }
    return v;
}

/* The same for the second list. */
s32 newGamePlusElement(s32 place) {
    s32 v = gOldSave->elements[place];

    if (gOldSave->elementCounts[place] == 0) {
        return -1;
    }
    if (v >= 0x7E) {
        return -1;
    }
    if ((u32)(v - 0x25) < 12) {
        return -1;
    }
    return v;
}

/* Take over from the old game: characters (without some fields), items, elements, money, names of those who are not there yet, ... */
void newGamePlusStart(void) {
    u16 h24[3];
    u16 h40[0x30];
    s32 i, j;
    u16 h20, h22;
    u8 element, portrait;
    CharName *name;

    if (gNewGamePlusStarting != 0) {
        for (i = 0; i < 44; i++) {
            portrait = gSave.chars[i].portrait;
            element = gSave.chars[i].element;
            h20 = gSave.chars[i].weapon;
            h22 = gSave.chars[i].armor;
            for (j = 0; j < 3; j++) {
                h24[j] = gSave.chars[i].accessories[j];
            }
            for (j = 0; j < 0x30; j++) {
                h40[j] = gSave.chars[i].grid[j];
            }
            gSave.chars[i] = *(i + gOldSave->chars);
            gSave.chars[i].status &= ~0xFF;
            gSave.chars[i].portrait = portrait;
            gSave.chars[i].element = element;
            gSave.chars[i].weapon = h20;
            gSave.chars[i].armor = h22;
            for (j = 0; j < 3; j++) {
                gSave.chars[i].accessories[j] = h24[j];
            }
            for (j = 0; j < 0x30; j++) {
                gSave.chars[i].grid[j] = h40[j];
            }
        }
        for (i = 0; i < 0x180; i++) {
            itemsGive(newGamePlusItem(i), gOldSave->itemCounts[i]);
        }
        for (i = 0; i < 0xC0; i++) {
            elementsGive(newGamePlusElement(i), gOldSave->elementCounts[i], 0);
        }
        gSave.lastGame[0] = gOldSave->lastGame[0] | gOldSave->recruited[0] | gOldSave->oldFriends[0];
        gSave.lastGame[1] = gOldSave->lastGame[1] | gOldSave->recruited[1] | gOldSave->oldFriends[1];
        gSave.money += gOldSave->money;
        if (gSave.money > 9999999) {
            gSave.money = 9999999;
        }
        for (i = 0; i < 0x2C; i++) {
            if (i != 4 && i != 5 && i != 8 && i != 9 && i != 7 && i != 0x10 && i != 0x11 && i != 0x16 && i != 0x2A &&
                !((gSave.recruited[i >> 5] | gSave.oldFriends[i >> 5]) & (1 << (i & 0x1F)))) {
                name = &gSave.names[i];
                *name = *(i + gOldSave->names);
            }
        }
        for (i = 0; i < 0x160; i++) {
            gSave.gridOpen[i] = gOldSave->gridOpen[i];
        }
        gSave.stars = gOldSave->stars;
        gSave.summonStars = gOldSave->summonStars;
        gridOpenStarPlaces(1);
        gSave.windowPictures |= gOldSave->windowPictures;
        for (i = 0; i < 0x10; i++) {
            gSave.story[i + 0x1F0] |= gOldSave->story[i + 0x1F0];
        }
        gScriptVar3F = 2;
        gSave.story[0x3F] = 2;
        memFree(gOldSave);
        gSave.keyItems[1] |= 0x30000000; /* Relief Charm, Time Shifter */
    }
    gNewGamePlusStarting = 0;
}
