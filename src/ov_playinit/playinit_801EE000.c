#include "field.h"

/* Start of a New Game+: what the new game takes over from the finished one. */

extern u8 gNotTakenOver[];           /* items that are not taken over */

/* The item in place a0 of the old list, or -1. */
s32 newGamePlusItem(s32 a0) {
    s32 v = gOldSave->h2718[a0];
    s32 i;

    if (gOldSave->b2A18[a0] == 0) {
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
s32 newGamePlusElement(s32 a0) {
    s32 v = gOldSave->h2B98[a0];

    if (gOldSave->b2D18[a0] == 0) {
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
    CharName *q;

    if (gNewGamePlusStarting != 0) {
        for (i = 0; i < 44; i++) {
            portrait = gSave.chars[i].portrait;
            element = gSave.chars[i].element;
            h20 = gSave.chars[i].h20;
            h22 = gSave.chars[i].h22;
            for (j = 0; j < 3; j++) {
                h24[j] = gSave.chars[i].h24[j];
            }
            for (j = 0; j < 0x30; j++) {
                h40[j] = gSave.chars[i].h40[j];
            }
            gSave.chars[i] = *(i + gOldSave->chars);
            gSave.chars[i].wB0 &= ~0xFF;
            gSave.chars[i].portrait = portrait;
            gSave.chars[i].element = element;
            gSave.chars[i].h20 = h20;
            gSave.chars[i].h22 = h22;
            for (j = 0; j < 3; j++) {
                gSave.chars[i].h24[j] = h24[j];
            }
            for (j = 0; j < 0x30; j++) {
                gSave.chars[i].h40[j] = h40[j];
            }
        }
        for (i = 0; i < 0x180; i++) {
            itemsGive(newGamePlusItem(i), gOldSave->b2A18[i]);
        }
        for (i = 0; i < 0xC0; i++) {
            elementsGive(newGamePlusElement(i), gOldSave->b2D18[i], 0);
        }
        gSave.w37C8[0] = gOldSave->w37C8[0] | gOldSave->recruited[0] | gOldSave->w37BC[0];
        gSave.w37C8[1] = gOldSave->w37C8[1] | gOldSave->recruited[1] | gOldSave->w37BC[1];
        gSave.money += gOldSave->money;
        if (gSave.money > 9999999) {
            gSave.money = 9999999;
        }
        for (i = 0; i < 0x2C; i++) {
            if (i != 4 && i != 5 && i != 8 && i != 9 && i != 7 && i != 0x10 && i != 0x11 && i != 0x16 && i != 0x2A &&
                !((gSave.recruited[i >> 5] | gSave.w37BC[i >> 5]) & (1 << (i & 0x1F)))) {
                q = &gSave.names[i];
                *q = *(i + gOldSave->names);
            }
        }
        for (i = 0; i < 0x160; i++) {
            gSave.h30B4[i] = gOldSave->h30B4[i];
        }
        gSave.h30AC = gOldSave->h30AC;
        gSave.h30AE = gOldSave->h30AE;
        gridOpenStarPlaces(1);
        gSave.h37C4 |= gOldSave->h37C4;
        for (i = 0; i < 0x10; i++) {
            gSave.h2310[i + 0x1F0] |= gOldSave->h2310[i + 0x1F0];
        }
        gScriptVar3F = 2;
        gSave.h2310[0x3F] = 2;
        memFree(gOldSave);
        gSave.w2710[1] |= 0x30000000; /* Relief Charm, Time Shifter */
    }
    gNewGamePlusStarting = 0;
}
