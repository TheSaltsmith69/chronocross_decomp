#include "field.h"

/* Start of a New Game+: what the new game takes over from the finished one. */

extern u8 D_801EE4F8[];           /* items that are not taken over */

/* The item in place a0 of the old list, or -1. */
s32 newGamePlusItem(s32 a0) {
    s32 v = D_800E4184->h2718[a0];
    s32 i;

    if (D_800E4184->b2A18[a0] == 0) {
        return -1;
    }
    for (i = 0; i < 11; i++) {
        if (D_801EE4F8[i] == v) {
            return -1;
        }
    }
    return v;
}

/* The same for the second list. */
s32 newGamePlusElement(s32 a0) {
    s32 v = D_800E4184->h2B98[a0];

    if (D_800E4184->b2D18[a0] == 0) {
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

    if (D_800E39E1 != 0) {
        for (i = 0; i < 44; i++) {
            portrait = D_8006EBC8.chars[i].portrait;
            element = D_8006EBC8.chars[i].element;
            h20 = D_8006EBC8.chars[i].h20;
            h22 = D_8006EBC8.chars[i].h22;
            for (j = 0; j < 3; j++) {
                h24[j] = D_8006EBC8.chars[i].h24[j];
            }
            for (j = 0; j < 0x30; j++) {
                h40[j] = D_8006EBC8.chars[i].h40[j];
            }
            D_8006EBC8.chars[i] = *(i + D_800E4184->chars);
            D_8006EBC8.chars[i].wB0 &= ~0xFF;
            D_8006EBC8.chars[i].portrait = portrait;
            D_8006EBC8.chars[i].element = element;
            D_8006EBC8.chars[i].h20 = h20;
            D_8006EBC8.chars[i].h22 = h22;
            for (j = 0; j < 3; j++) {
                D_8006EBC8.chars[i].h24[j] = h24[j];
            }
            for (j = 0; j < 0x30; j++) {
                D_8006EBC8.chars[i].h40[j] = h40[j];
            }
        }
        for (i = 0; i < 0x180; i++) {
            itemsGive(newGamePlusItem(i), D_800E4184->b2A18[i]);
        }
        for (i = 0; i < 0xC0; i++) {
            elementsGive(newGamePlusElement(i), D_800E4184->b2D18[i], 0);
        }
        D_8006EBC8.w37C8[0] = D_800E4184->w37C8[0] | D_800E4184->recruited[0] | D_800E4184->w37BC[0];
        D_8006EBC8.w37C8[1] = D_800E4184->w37C8[1] | D_800E4184->recruited[1] | D_800E4184->w37BC[1];
        D_8006EBC8.money += D_800E4184->money;
        if (D_8006EBC8.money > 9999999) {
            D_8006EBC8.money = 9999999;
        }
        for (i = 0; i < 0x2C; i++) {
            if (i != 4 && i != 5 && i != 8 && i != 9 && i != 7 && i != 0x10 && i != 0x11 && i != 0x16 && i != 0x2A &&
                !((D_8006EBC8.recruited[i >> 5] | D_8006EBC8.w37BC[i >> 5]) & (1 << (i & 0x1F)))) {
                q = &D_8006EBC8.names[i];
                *q = *(i + D_800E4184->names);
            }
        }
        for (i = 0; i < 0x160; i++) {
            D_8006EBC8.h30B4[i] = D_800E4184->h30B4[i];
        }
        D_8006EBC8.h30AC = D_800E4184->h30AC;
        D_8006EBC8.h30AE = D_800E4184->h30AE;
        gridOpenStarPlaces(1);
        D_8006EBC8.h37C4 |= D_800E4184->h37C4;
        for (i = 0; i < 0x10; i++) {
            D_8006EBC8.h2310[i + 0x1F0] |= D_800E4184->h2310[i + 0x1F0];
        }
        D_800E581E = 2;
        D_8006EBC8.h2310[0x3F] = 2;
        memFree(D_800E4184);
        D_8006EBC8.w2710[1] |= 0x30000000; /* Relief Charm, Time Shifter */
    }
    D_800E39E1 = 0;
}
