#include "menu.h"
#include "ov_menu/menu_parts.h"

/* The page of the elements. */

extern u8 gElemRemoveTexts[][0x14], gElemFillTexts[][0x14];

/* Element page: start to load the tables and the pictures. */
void elemBeginLoad(void) {
    fileSetDirectory(9);
    gElements = memAlloc(fileSize(6), 0, 6);
    gMenuElementUses = memAlloc(fileSize(7), 0, 6);
    gElemFile = memAlloc(fileSize(2), 0, 6);
    gElementLoads[0].file = 2;
    gElementLoads[0].dst = gElemFile;
    gElementLoads[1].file = 6;
    gElementLoads[1].dst = gElements;
    gElementLoads[2].file = 7;
    gElementLoads[2].dst = gMenuElementUses;
    gElementLoads[3].dst = 0;
    fileListLoad(gElementLoads, 0);
}

/* Lowest level of a character's grid that has an open slot. */
s32 elemLowestLevel(s32 character) {
    s32 n = 0;
    s32 i, k;
    u16 *gridOpen = gSave.chars[character].gridOpen;
    u16 *b = &gSave.chars[character].grid[0];

    for (i = 0; i < 8; i++) {
        for (k = 0; k < 11; k++) {
            if ((gridOpen[i] >> k) & 1) {
                if (!(b[n] & 0x4000)) {
                    return i;
                }
                n++;
            }
        }
    }
}

/* Set up the element page. */
void elemPageInit(void) {
    s32 unused[8]; /* FAKE: unused stack slot */
    RECT rect = gElementTextureArea;
    RECT b;
    Resource *res;

    menuLoadFirstPortrait(1);
    menuClearOffsets();
    res = 0;
    menuPortraitKeep(gMenu.member);
    b = gElementVramArea;
    gElemVramKept = memAlloc(0x8000, 1, 6);
    StoreImage2(&b, gElemVramKept);
    while (filesLoading() != 0) {
    }
    fileOpen(gElemFile);
    fileUseAll(gElemFile);
    fileDropAfterDraw(gElemFile);
    while ((res = resourceFindNext(res, 3, 0x69626C65)) != 0) { /* "elbi" */
        gElemSmallGrid = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6C706C65)) != 0) { /* "elpl" */
        gElemParts = resourceData(res);
    }
    gMenuElementList = memAlloc(0x182, 0, 6);
    gMenu.last[0] = 10;
    gMenuBrightness = 0x80;
    gMenu.item = 0;
    gMenu.top = 0;
    gMenu.unused2C = 0;
    gMenu.listFrames = 0;
    gMenu.levelFrames = 0;
    gMenu.line[1] = 0;
    gMenu.line[0] = 0;
    gMenu.frames = 0;
    gMenu.count = elementListMake(1, gSave.party[gMenu.member], gMenuElementUses, gElements, gMenuElementList);
    gElemLevel = elemLowestLevel(gSave.party[gMenu.member]);
    gridLevelList(gMenu.member, gElemLevel, gElemLevelNow);
    gridLevelList(gMenu.member, gElemLevel, gElemLevelNext);
    gElemDrawsGrid = 1;
    gElemDrawsList = 1;
    gElemSliding = 0;
    gElemSlide = 0;
    gElemFromGrid = 0;
    gElemFromList = 0;
    gElemListCursorOff = 0;
    gElemGridCursorOff = 0;
    gElemListDelay = 0;
    gElemListWaits = 0;
    gMenu.pageChanges = 0;
    PAD.held = 0;
    PAD.pressed = 0;
    PAD.repeat = 0;
    lineListStart(0x10, 0xB);
    lineListAllNew();
    gElemSwapping = 0;
    gElemQuestion = 0;
    gMenu.page = 0;
    gElemAutoSide = 0;
    SetDispMask(0);
}

/* Leave the element page: put back VRAM, free the memory. */
void elemLeave(void) {
    RECT r = gElementVramArea;

    LoadImage(&r, gElemVramKept);
    DrawSync(0);
    memFree(gElemVramKept);
    memFree(gElements);
    memFree(gMenuElementUses);
    memFree(gMenuElementList);
    fileClose(gElemFile);
    memFree(gElemFile);
}

/* Element under the cursor in the stock, 0: none. */
s32 elemUnderCursor(void) {
    s32 list = gMenuElementList[gMenu.top + gMenu.line[0]];

    if (list != -1)
        return gSave.elements[list & 0x3FFF];
    return 0;
}

/* Element that is being placed or moved, 0: none. */
s32 elemInHand(void) {
    if (gElemFromList != 0) {
        s32 list = gMenuElementList[gMenu.top + gMenu.line[0]];

        if (list == -1)
            return 0;
        return gSave.elements[list & 0x3FFF];
    }
    if (gElemFromGrid != 0) {
        if (gElemSwapping != 0)
            return gElemSwapElement;
        return gElemLevelNow[gMenu.line[1]];
    }
    return 0;
}

/* How many there are of the element under the cursor. */
s32 elemCountUnderCursor(void) {
    s32 list = gMenuElementList[gMenu.top + gMenu.line[0]];

    if (list != -1)
        return gSave.elementCounts[list & 0x3FFF];
    return 0;
}

/* Element on a line of the list. */
s32 elemOnLine(s32 line) {
    line = gMenuElementList[line];
    if (line != -1)
        return gSave.elements[line & 0x3FFF];
    return 0;
}

/* ... and how many there are. */
s32 elemCountOnLine(s32 line) {
    line = gMenuElementList[line];
    if (line != -1)
        return gSave.elementCounts[line & 0x3FFF];
    return 0;
}

/* How many levels up an element can go. */
s32 elemLevelsUp(s32 element) {
    return gElements[element].range & 0xF;
}

/* Level of an element, from 0. */
s32 elemLevel(s32 element) {
    return gElements[element].level - 1;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/page_elements", gFormat2);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/page_elements", gLevelText);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/page_elements", gFormat1);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/page_elements", gElementVramArea);

/* Take all elements out of a character's grid and put them back in stock. The ones that belong to a character
 * (0x80 and up) stay. */
void elemTakeAll(s32 character) {
    s32 k = 0;
    s32 t[6] = { 3, 6, 7, 2, 5, 4 };
    s32 i, j, n, id;
    u16 v;
    u16 *gridOpen = gSave.chars[character].gridOpen;
    u16 *h = gSave.chars[character].grid;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((gridOpen[i] >> j) & 1) {
                v = h[k];
                if (!(v & 0x4000)) {
                    id = v & 0x3FFF;
                    if (id != 0 && id < 0x80) {
                        h[k] = v & 0xC000;
                        if (!((gSave.elementsSeen[id >> 3] >> (id & 7)) & 1)) {
                            elementAddOne(id);
                        } else {
                            n = 0;
                            while (n < gridUsesGet(character, k)) {
                                elementAddOne(id);
                                n++;
                            }
                            gridUsesSet(character, k, 0);
                        }
                    }
                }
                k++;
            }
        }
    }
}

/* The small picture of the whole grid: a dot for each slot in the color of its element; the levels
 * where the element in hand can go are lit up. */
void elemDrawSmallGrid(s32 x, s32 y, s32 lit, void *parts, u32 *ot) {
    s32 t[7] = { 3, 6, 7, 2, 5, 4, 9 };
    u16 *gridOpen, *grid;
    s32 n = 0;
    s32 u, v, i, j, k, elementColor, colorNumber, id, col, w;

    gridOpen = gSave.chars[gSave.party[gMenu.member]].gridOpen;
    grid = gSave.chars[gSave.party[gMenu.member]].grid;
    u = elemLevel(elemInHand());
    v = elemLevelsUp(elemInHand());
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((gridOpen[i] >> j) & 1) {
                w = grid[n];
                if (!(w & 0x4000)) {
                    col = 0x303030;
                    id = w & 0x3FFF;
                    if (elemInHand() != 0 && i >= u - v && i <= u + v) {
                        col = 0x4040A0;
                    }
                    if (i == lit) {
                        col = 0xA0A0A0;
                    }
                    if (id != 0) {
                        if (gElements[id].flags & 0x200) {
                            elementColor = gSave.chars[gSave.party[gMenu.member]].element;
                        } else {
                            elementColor = gElements[id].color;
                        }
                        for (k = 2; k < 8; k++) {
                            if ((elementColor >> k) & 1) {
                                colorNumber = k - 2;
                            }
                        }
                        if ((elementColor & 0xFC) == 0xFC) {
                            colorNumber = 6;
                        }
                        menuDrawPart(i * 18 + x, y + j * 9, parts, t[colorNumber], ot, 0, col);
                    } else {
                        menuDrawPart(i * 18 + x, y + j * 9, parts, 8, ot, 0, col);
                    }
                }
                n++;
            }
        }
    }
}

/* Flag every element slot of a character that is no longer unlocked. */
void elemLockPlaces(s32 character) {
    s32 n = 0;
    s32 i, k;
    s32 z = character * 204;
    u16 *gridOpen = gSave.chars[0].gridOpen;
    u16 *b = (u16 *)(z + (s32)&gSave.chars[0].grid[0]);
    u16 *openNow, *openBefore;

    for (i = 0, openNow = &gSave.gridOpen[character * 8], openBefore = (u16 *)(z + (s32)gridOpen); i < 8; openNow++, i++, openBefore++) {
        for (k = 0; k < 11; k++) {
            if ((*openBefore >> k) & 1) {
                if (!((*openNow >> k) & 1)) {
                    b[n] |= 0x4000;
                }
                n++;
            }
        }
    }
}

/* Highest level of a character's grid that has an open slot. */
s32 elemHighestLevel(s32 character) {
    s32 n = 0;
    s32 r = 0;
    s32 i, k;
    u16 *gridOpen = &gSave.chars[character].gridOpen[0];
    u16 *b = &gSave.chars[character].grid[0];

    for (i = 0; i < 8; i++) {
        for (k = 0; k < 11; k++) {
            if ((gridOpen[i] >> k) & 1) {
                if (!(b[n] & 0x4000)) {
                    r = i;
                }
                n++;
            }
        }
    }
    return r;
}

/* Can this character use the element? */
s32 elemCanUse(s32 character, s32 element) {
    s32 r = 0;

    if (character < 32) {
        r = (gMenuElementUses[element].users[0] >> character) & 1;
    } else if ((gMenuElementUses[element].users[1] >> (character - 32)) & 1) {
        r = 1;
    }
    if (gElements[element].flags < 0 && gElements[element].color != gSave.chars[character].element)
        r = 0;
    return r;
}

/* Can element i go in a slot of level n? The range has levels up in its low half, down in its high half. */
s32 elemFitsLevel(s32 i, s32 n) {
    if (i != 0) {
        s32 level = gElements[i].level;
        u8 v = gElements[i].range;

        if (n + 1 < level - (v >> 4) || level + (v & 0xF) < n + 1) {
            return 0;
        }
    }
    return 1;
}

/* How many of an element there are in the grid of a character. */
s32 elemCountInGrid(s16 character, s16 id) {
    s32 n = 0;
    s32 r = 0;
    s32 i, k;
    u16 *gridOpen = &gSave.chars[character].gridOpen[0];
    u16 *b = &gSave.chars[character].grid[0];

    for (i = 0; i < 8; i++) {
        for (k = 0; k < 11; k++) {
            if ((gridOpen[i] >> k) & 1) {
                if (!(b[n] & 0x4000) && (b[n] & 0x3FFF) == id) {
                    r++;
                }
                n++;
            }
        }
    }
    return r;
}

/* How good an element is for a character, for filling the grid: 10 more for the character's own color, 10 less for
 * the opposite one, and another value for the second one of a kind. No third one. */
s32 elemFillValue(s16 character, s16 element) {
    s32 n = 0;
    u32 r;
    s32 t;

    if (element == 0) {
        return -200;
    }
    r = elemCountInGrid(character, element);
    switch (gSave.chars[character].element & 0xFC) {
    case 0x4:
        t = gElements[element].color;
        if (t & 0x4) {
            n = 10;
        }
        if (t & 0x40) {
            n = -10;
        }
        break;
    case 0x8:
        t = gElements[element].color;
        if (t & 0x8) {
            n = 10;
        }
        if (t & 0x10) {
            n = -10;
        }
        break;
    case 0x10:
        t = gElements[element].color;
        if (t & 0x10) {
            n = 10;
        }
        if (t & 0x8) {
            n = -10;
        }
        break;
    case 0x20:
        t = gElements[element].color;
        if (t & 0x20) {
            n = 10;
        }
        if (t & 0x80) {
            n = -10;
        }
        break;
    case 0x40:
        t = gElements[element].color;
        if (t & 0x40) {
            n = 10;
        }
        if (t & 0x4) {
            n = -10;
        }
        break;
    case 0x80:
        t = gElements[element].color;
        if (t & 0x80) {
            n = 10;
        }
        if (t & 0x20) {
            n = -10;
        }
        break;
    }
    if (r == 0) {
        return gMenuElementUses[element].value[0] + n;
    }
    if (r == 1) {
        if (gElements || r) {
            return gMenuElementUses[element].value[1] + n;
        } else {
            return gMenuElementUses[element].value[1] + n;
        }
    }
    return -100;
}

/* Sort a list by value, largest first. */
void elemFillSort(s16 character, s16 list) {
    s32 i, j;
    s16 u, v;
    s32 x, y;
    s16 t;

    for (i = 0; i < gElemFillCounts[list] - 1; i++) {
        for (j = i; j < gElemFillCounts[list]; j++) {
            u = elemOnLine(gElemFillLists[list][i]);
            v = elemOnLine(gElemFillLists[list][j]);
            x = elemFillValue(character, u);
            y = elemFillValue(character, v);
            if (x < y) {
                t = gElemFillLists[list][i];
                gElemFillLists[list][i] = gElemFillLists[list][j];
                gElemFillLists[list][j] = t;
            }
        }
    }
}

/* Sort the stock into a list for each level. */
void elemFillMakeLists(void) {
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        u16 v = elemOnLine(i);

        if ((u16)(v - 1) < 0x7F) {
            s32 k = gElements[(s16)v].level - 1;

            if (k >= 0) {
                gElemFillLists[k][gElemFillCounts[k]] = i;
                gElemFillCounts[k]++;
            }
        }
    }
}

/* Find an element that fits a slot of this level, searching neighbouring levels if otherLevels is set. */
s16 elemFillFind(s16 character, s16 level, s16 otherLevels) {
    s32 side = 0;
    s32 n = side;
    s32 idx = level;
    s32 i, k;
    s16 v;

    do {
        for (i = 0; i < gElemFillCounts[idx]; i++) {
            v = elemOnLine(gElemFillLists[idx][i]);
            if (elemCanUse(character, v) != 0 && elemFitsLevel(v, level) != 0) {
                k = 5;
                if (!(gElements[v].flags & 0x30)) {
                    k = 1;
                }
                if (elemCountOnLine(gElemFillLists[idx][i]) >= k && elemCountInGrid(character, v) < 2) {
                    return v;
                }
            }
        }
        if (otherLevels == 0) {
            break;
        }
        do {
            if (side == 0) {
                side = 1;
                n += side;
            } else if (side == 1) {
                side = -1;
            } else if (side == -1) {
                side = 1;
                n += side;
            }
            idx = level + side * n;
            if (idx >= 0 && idx < 8) {
                break;
            }
            if (n >= 9) {
                return 0;
            }
        } while (1);
    } while (1);
    return 0;
}

/* Fill the empty slots of a level; otherLevels: also with elements of other levels. */
s32 elemFillLevel(s16 character, s16 level, s16 otherLevels) {
    s32 n = 0;
    s32 i, j, k;
    s16 r;
    u16 *gridOpen, *grid;

    elemLevel(r);
    elemLevelsUp(r);
    gridOpen = gSave.chars[character].gridOpen;
    grid = gSave.chars[character].grid;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((gridOpen[i] >> j) & 1) {
                if (!(grid[n] & 0x4000) && i == level && !(grid[n] & 0x3FFF)) {
                    ((void (*)(s32, s32))elemFillSort)(character, i); /* called as if their arguments were s32 */
                    r = ((s16 (*)(s32, s32, s16))elemFillFind)(character, i, otherLevels);
                    if (r != 0) {
                        grid[n] |= r;
                        if (!(gElements[r].flags & 0x30)) {
                            elementTakeOne(r);
                        } else {
                            for (k = 0; k < 5; k++) {
                                if (elementTakeOne(r) == 0) {
                                    break;
                                }
                            }
                            gridUsesSet(character, n, k);
                        }
                    }
                }
                n++;
            }
        }
    }
    return 0;
}

/* Fill the grid of the character on this page; a == 0: empty it first. High levels go first, and
 * elements of other levels only get what is left. */
void elemFillCharacter(s32 keep) {
    s32 i, n;

    for (i = 0; i < 8; i++) {
        gElemFillLists[i] = memAlloc(0x100, 0, 6);
        gElemFillCounts[i] = 0;
    }
    n = gSave.party[gMenu.member];
    if (keep == 0) {
        elemTakeAll(n);
        gMenu.count = elementListMake(1, n, gMenuElementUses, gElements, gMenuElementList);
    }
    elemFillMakeLists();
    for (i = 7; i >= 0; i--) {
        elemFillLevel(n, i, 0);
    }
    for (i = 7; i >= 0; i--) {
        elemFillLevel(n, i, 1);
    }
    for (i = 0; i < 8; i++) {
        memFree(gElemFillLists[i]);
    }
    menuPlaySound(0x17);
}

/* The same for the whole party: each level goes around all three members, so that they share. */
void elemFillParty(s32 keep) {
    s32 i, j, party;

    for (i = 0; i < 8; i++) {
        gElemFillLists[i] = memAlloc(0x100, 0, 6);
        gElemFillCounts[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        party = gSave.party[i];
        if (keep == 0 && party != 0xFF) {
            elemTakeAll(party);
        }
    }
    party = gSave.party[0];
    gMenu.count = elementListMake(1, party, gMenuElementUses, gElements, gMenuElementList);
    elemFillMakeLists();
    for (i = 7; i >= 0; i--) {
        for (j = 0; j < 3; j++) {
            party = gSave.party[j];
            if (party != 0xFF) {
                elemFillLevel(party, i, 0);
            }
        }
    }
    for (i = 7; i >= 0; i--) {
        for (j = 0; j < 3; j++) {
            party = gSave.party[j];
            if (party != 0xFF) {
                elemFillLevel(party, i, 1);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        memFree(gElemFillLists[i]);
    }
    menuPlaySound(0x17);
}

/* Put the first three letters of Razzly's name before "-Star", "-Heart" or "-Flower", so these
 * elements follow the name that the player chose. */
void elemRazzlyName(u8 *text) {
    u8 letters[8];
    u8 b[0x18];
    u8 name[0x20];

    do {
        letters[0] = 0x81;
        letters[1] = 0;
        strcpy(b, gSave.names[0xD].b);
        b[3] = 0;
        strcpy(name, letters);
    } while (0);
    strcat(name, b);
    strcat(name, text);
    strcpy(text, name);
}

/* Show the list on the right again: only that part is drawn for some frames. */
void elemShowList(void) {
    gMenu.listFrames = 0xB;
    gElemDrawsList = 1;
    gElemDrawsGrid = 0;
    setRECT(&gDrawBuffers[0].draw.clip, 0xFA, 0, 0x106, 0x1C0);
    setRECT(&gDrawBuffers[1].draw.clip, 0xFA, 0, 0x106, 0x1C0);
    gMenu.pageChanges = 1;
    gMenu.nextPage = 1;
    gMenu.pageWait = 5;
}

/* Do elemShowList after three frames. */
void elemShowListLater(void) {
    gElemListDelay = 3;
    gElemListWaits = 1;
}

/* ... count them. */
void elemShowListCount(void) {
    if (gElemListWaits != 0) {
        if (gElemListDelay == 0) {
            gElemListWaits = 0;
            elemShowList();
        } else {
            gElemListDelay--;
        }
    }
}

/* The next level that has slots, from this one down (upward == 0) or up, around the end. */
s32 elemNextLevel(s32 level, s32 upward) {
    switch (upward) {
    case 0:
        while (1) {
            if (gridLevelList(gMenu.member, level, gElemLevelNext) != 0)
                return level;
            if (--level < 0)
                level = 7;
        }
    case 1:
        while (1) {
            if (gridLevelList(gMenu.member, level, gElemLevelNext) != 0)
                return level;
            if (++level >= 8)
                level = 0;
        }
    }
    return level;
}

/* Go to a level of the grid; direction: which way to turn the page. */
void elemGoToLevel(s32 level, s32 direction) {
    s32 old = gElemLevel;

    gElemLevel = level;
    if (level != old) {
        gElemSliding = 1;
        gElemSlideStep = direction;
        menuPlaySound(0xC);
    } else {
        gridLevelList(gMenu.member, level, gElemLevelNow);
        menuPlaySound(1);
        gElemGridEntered = 1;
    }
    gMenu.pageChanges = 1;
    gMenu.nextPage = 1;
    gMenu.pageWait = 2;
    gMenu.levelFrames = 0;
}

const u8 gFormatLevel[4] = "%d\0\n"; /* text goes on after the terminator */

/* Draw the element list of the open character's grid column. */
void elemDrawLevel(void) {
    u8 levelText[0x10];
    u8 name[0x70];
    s32 i, j, kind, x, y, pos, textX, textY, col, id, w, diff, nameX, n, tens, ones, flags, k, lineY, lvl, textColor, r, page;
    Menu *menu;

    if (gElemDrawsGrid == 0) {
        return;
    }
    if (menuFirstMember() == -1) {
        menuDrawPart(0x14, 0x195, gMenuWindowParts[0], buttonForAction(0, 4) + 0x7C, gOt + 5, 0, 0x808080);
        menuDrawPart(0xC6, 0x195, gMenuWindowParts[0], buttonForAction(0, 5) + 0x7C, gOt + 5, 0, 0x808080);
    }
    if (gMenu.member == 0) {
        menuDrawPortrait(3, 0x10, 0, gOt + 0xA, 0x404040);
    } else if (gMenu.member >= 0) {
        if (gMenu.member < 3) {
            menuDrawPortrait(gMenu.member, 0x10, 0, gOt + 0xA, 0x404040);
        }
    }
    formatText(levelText, gFormatLevel, gElemLevel + 1);
    menuDrawPart(gElemGridX, gElemGridY, gMenuWindowParts[0], 0x38, gOt + 5, 0, 0x808080);
    menuDrawDigitsWhite(gElemGridX + 0x5C, gElemGridY - 2, levelText, gOt + 5);
    elemDrawSmallGrid(gElemGridX + 0x28, gElemGridY + 0x12, gElemLevel, gElemSmallGrid, gOt + 5);
    for (i = 0; i < 11; i++) {
        kind = 0;
        lineY = i * 24 + 0xF;
        x = gElemGridX + 0xC + gElemSlide;
        y = gElemGridY + lineY + 0x6E;
        textY = gElemGridY + lineY + 0x73;
        r = gridPlaceIndex(gMenu.member, gElemLevel, i);
        page = gMenu.page;
        textX = x + 0x18;
        col = 0x909090;
        pos = r;
        if (i == gMenu.line[page] && gElemGridCursorOff == 0) {
            col = 0x7A6AA5;
        }
        id = gElemLevelNow[i];
        if (id == 0) {
            menuDrawLineFrame(x, y, gOt + 5);
        }
        if (id > 0) {
            if (gElemFromList && elemFitsLevel(elemUnderCursor(), gElemLevel) == 0) {
                col = 0x404041;
            }
            if (gElemSwapping && elemFitsLevel(id, gElemSwapLevel) == 0) {
                col = 0x404041;
            }
            if (gElements[gSave.chars[gSave.party[gMenu.member]].grid[pos] & 0x3FFF].flags & 0x200) {
                col = 0x404041;
            }
            if (gElemSliding == 0 && gMenu.levelFrames >= i) {
                strcpy(name, menuArchiveText(4, id));
                if (id >= 0xC7 && id <= 0xC9) {
                    elemRazzlyName(name);
                }
                w = menuNameWidth(name);
                lvl = gElements[id].level - 1;
                diff = gElemLevel - lvl;
                if (id == 0xEE) {
                    diff = 0;
                }
                if (diff) {
                    k = 1;
                    if (diff < 0) {
                        k = 2;
                    }
                    w += 0x10;
                    nameX = textX + (0x80 - w) / 2;
                    nameX += w;
                    menuDrawPart(nameX - 0x10, textY, gMenuDigits, k, gOt + 5, 0, col);
                    menuDrawPart(nameX - 8, textY, gMenuDigits, (diff >= 0) ? (diff + 2) : (-diff + 2), gOt + 5, 0, col);
                }
                if ((gElements[id].flags & 0x30) == 0x10) {
                    n = gridUsesGet(gSave.party[gMenu.member], pos);
                    tens = n / 10;
                    ones = n - tens * 10;
                    menuDrawPart(textX + 0x80, textY, gMenuDigits, 0xA, gOt + 4, 0, col);
                    if (tens) {
                        menuDrawPart(textX + 0x88, textY, gMenuDigits, tens + 0xB, gOt + 4, 0, col);
                    }
                    menuDrawPart(textX + 0x90, textY, gMenuDigits, ones + 0xB, gOt + 4, 0, col);
                }
                menuDrawName(name, textX + (0x80 - w) / 2, textY, col);
            }
            if (gElements[id].flags & 0x200) {
                flags = gSave.chars[gSave.party[gMenu.member]].element;
            } else {
                flags = gElements[id].color;
            }
            for (j = 2; j < 8; j++) {
                if ((flags >> j) & 1) {
                    kind = j - 2;
                }
            }
            if ((flags & 0xFC) == 0xFC) {
                kind = 7;
            }
            textColor = col;
            if (textColor == 0x7A6AA5) { /* FAKE: both arms give the same color */
                textColor = 0x808080;
            } else {
                textColor = 0x808080;
            }
            menuDrawPart(x, y, gMenuWindowParts[kind + 1], 3, gOt + 5, 0, textColor);
        }
    }
    if (gMenu.levelFrames < 11) {
        gMenu.levelFrames++;
    }
    menu = &gMenu;
    do { /* FAKE: scheduling barrier */
    } while (0);
    if (menu->page && gElemGridCursorOff == 0 && gElemSliding == 0) {
        if (gElemSwapping) {
            menuDrawCursorLeft(gElemListX - 0x2A, gElemListY + menu->line[1] * 24 + 0x7C, 1, gOt + 4);
            if (gElemLevel == gElemSwapLevel) {
                menuDrawCursorFaint(gElemListX - 0x30, gElemListY + menu->line[2] * 24 + 0x82, 1, gOt + 4);
            }
        } else {
            menuDrawCursorLeft(gElemListX - 0x30, gElemListY + menu->line[1] * 24 + 0x82, 1, gOt + 4);
        }
    }
}

/* Room for a name and the space behind it. */
static __inline__ s32 wd(s32 w) {
    return w + 0x10;
}

/* Draw the element page: the grid, the stock, and the text about the element. */
void elemDraw(void) {
    u8 buf[8];
    u8 name[0x20];
    u8 num[0x20];
    u8 tmp[0x90];
    s32 bit, markColor, nameWidth, labelWidth, lvl, color, target, listFrames, i, j, kind, x, y, col, textColor, idx, arrowY, textX, textY, eid, id, n, colorNumber, flags, k, arrow;
    u8 *colorName;

    if (gElemSideArrow > 0x40000) {
        gElemSideArrow = 0;
    } else {
        gElemSideArrow += 0x3000;
    }
    if (gElemDrawsList != 0) {
        menuDrawPart(gElemListX, gElemListY, gMenuWindowParts[0], 0x35, gOt + 5, 0, 0x808080);
        for (i = 0; i < 11; i++) {
            kind = 0;
            x = gElemListX + 0x30;
            arrowY = i * 24 + 0x16;
            y = gElemListY + i * 24 + 0x14;
            col = 0x909090;
            if (gMenu.top + i >= gMenu.count) {
                break;
            }
            if (i == gMenu.line[0] && gElemListCursorOff == 0) {
                col = 0x7A6AA5;
            }
            if (gMenu.top + i < 2) {
                s32 lineY = i * 24 + 0xF;

                idx = gMenu.top + i;
                menuDrawLineFrame(gElemListX + 0x16, gElemListY + lineY, gOt + 5);
                if (gMenu.top + i == 0 || gElemAutoSide != 0) {
                    if (gElemListCursorOff != 0 || gElemFromGrid != 0) {
                        col = 0x404040;
                    }
                }
                if (gElemAutoSide != 0) {
                    menuDrawText(gElemFillTexts[idx], x + (0x80 - menuTextWidth(gElemFillTexts[idx])) / 2, y, col);
                } else {
                    menuDrawText(gElemRemoveTexts[idx], x + (0x80 - menuTextWidth(gElemRemoveTexts[idx])) / 2, y, col);
                }
                if (gElemListCursorOff == 0) {
                    s32 h = gElemSideArrow >> 16;

                    if (gElemAutoSide != 0) {
                        s32 offset = h - 0x22;

                        menuDrawPart(gElemListX - offset, gElemListY + arrowY, gMenuWindowParts[7], 3, gOt + 4, 0, 0x808080);
                    } else {
                        s32 offset = h + 0xBE;

                        menuDrawPart(gElemListX + offset, gElemListY + arrowY, gMenuWindowParts[7], 1, gOt + 4, 0, 0x808080);
                    }
                }
            } else {
                id = elemOnLine(gMenu.top + i);
                if (id > 0) {
                    if (elemCanUse(gSave.party[gMenu.member], id) == 0) {
                        col = 0x404041;
                    }
                    if (gElemFromGrid != 0 && gElemSwapping == 0 && elemFitsLevel(id, gElemLevel) == 0) {
                        col = 0x404041;
                    }
                    if (elemHighestLevel(gSave.party[gMenu.member]) < elemLevel(id) - elemLevelsUp(id)) {
                        col = 0x404041;
                    }
                    if (elemLowestLevel(gSave.party[gMenu.member]) > elemLevel(id) + elemLevelsUp(id)) {
                        col = 0x404041;
                    }
                    formatText(buf, gFormat2, elemCountOnLine(gMenu.top + i));
                    menuDrawFontDigits(x + 0x98, y, buf, (s32)(gOt + 5), col);
                    strcpy(name, menuArchiveText(4, id));
                    if (id >= 0xC7 && id <= 0xC9) {
                        elemRazzlyName(name);
                    }
                    nameWidth = menuNameWidth(name);
                    menuDrawName(name, x + (0x80 - nameWidth) / 2, y, col);
                    flags = gElements[id].color;
                    for (j = 2; j < 8; j++) {
                        if ((flags >> j) & 1) {
                            kind = j - 2;
                        }
                    }
                    if ((flags & 0xFC) == 0xFC) {
                        kind = 7;
                    }
                    textColor = col;
                    if (textColor == 0x7A6AA5) { /* FAKE: both arms give the same color */
                        textColor = 0x808080;
                    } else {
                        textColor = 0x808080;
                    }
                    {
                        s32 lineY = i * 24 + 0xF;

                        menuDrawPart(gElemListX + 0x16, gElemListY + lineY, gMenuWindowParts[kind + 1], 3, gOt + 5, 0, textColor);
                    }
                }
            }
        }
        textX = gElemInfoX + 8;
        textY = gElemInfoY + 8;
        if (gMenu.page == 0) {
            eid = elemUnderCursor();
        } else {
            eid = gElemLevelNow[gMenu.line[gMenu.page]];
        }
        if (gElemWasPut != 0) {
            eid = gElemLevelNow[gMenu.line[1]];
        }
        if (gMenu.frames >= 0x1A && gMenu.pageChanges == 0 && gMenu.page == 0 && (gElemQuestion != 0 || gMenu.top + gMenu.line[0] < 2)) {
            if (gMenu.listFrames >= 0xF) {
                if (gElemQuestion == 0) {
                    k = gElemAutoSide * 2 + gMenu.top + gMenu.line[0];
                } else {
                    k = gElemQuestion + 3;
                }
                if (gElemQuestion == 1) {
                    menuDrawText(menuMessage(gMenuTexts, 0x86), textX, textY, 0x808080);
                } else if (gElemQuestion == 4) {
                    menuDrawText(menuMessage(gMenuTexts, 0x4D), textX, textY, 0x808080);
                } else if (gElemQuestion == 2 || gElemQuestion == 3) {
                    if (gSave.party[gMenu.member] == 0 && (gSave.chars[0].element & 0x10)) {
                        menuDrawText(gLynxName, textX + 0x14, textY, 0x808080);
                        menuDrawText(menuMessage(gMenuTexts, 0x4B), textX + wd(menuTextWidth(gLynxName)), textY, 0x808080);
                    } else {
                        u8 *ownName = gSave.names[gSave.party[gMenu.member]].b;

                        menuDrawName(ownName, textX + 0x14, textY, 0x808080);
                        menuDrawText(menuMessage(gMenuTexts, 0x4B), textX + wd(menuNameWidth(ownName)), textY, 0x808080);
                    }
                    if (menuFirstMember() != -1) {
                        menuDrawText(menuMessage(gMenuTexts, 0x4C), textX + 0x14, textY + 0x24, 0x404040);
                    } else {
                        menuDrawText(menuMessage(gMenuTexts, 0x4C), textX + 0x14, textY + 0x24, 0x808080);
                    }
                } else {
                    menuDrawText(menuMessage(gMenuTexts, k + 0x47), textX, textY, 0x808080);
                }
            }
        } else if (eid > 0) {
            menuDrawName(menuArchiveText(2, eid * 3 + 1), textX, textY + 0x24, 0x808080);
            menuDrawName(menuArchiveText(2, eid * 3 + 2), textX, textY + 0x36, 0x808080);
            if (gElements[eid].flags < 0) {
                color = gElements[eid].color;
                for (bit = 2; bit < 8; bit++) {
                    if ((color >> bit) & 1) {
                        colorNumber = bit - 2;
                    }
                }
                if ((color & 0xFC) == 0xFC) {
                    colorNumber = 7;
                }
                menuDrawText(menuMessage(gMenuTexts, 0xA4), textX, textY + 0x12, 0x808080);
                colorName = menuMessage(gMenuTexts, colorNumber + 0xA5);
                labelWidth = menuTextWidth(menuMessage(gMenuTexts, 0xA4));
                menuDrawText(colorName, textX + labelWidth, textY + 0x12, 0x808080);
            } else if (gElements[eid].flags & 0x10) {
                menuDrawText(menuMessage(gMenuTexts, 0xA3), textX, textY + 0x12, 0x808080);
            }
            if (eid == 0xEE) {
                lvl = 5;
            } else {
                lvl = gElements[eid].level;
            }
            menuDrawText(gLevelText, textX, textY, 0x808080);
            formatText(num, gFormat1, lvl);
            menuDrawFontDigits(textX + 0x20, textY, num, (s32)(gOt + 5), 0x808080);
            menuDrawPart(textX + 0x34, textY - 2, gMenuDigits, 1, gOt + 5, 0, 0x808080);
            menuDrawPart(textX + 0x34, textY + 4, gMenuDigits, 2, gOt + 5, 0, 0x808080);
            formatText(num, gFormat1, gElements[eid].range & 0xF);
            menuDrawFontDigits(textX + 0x3C, textY, num, (s32)(gOt + 5), 0x808080);
            textX = gElemInfoX + 0x5C;
            target = gElements[eid].target;
            if (target & 4) {
                menuDrawText(menuMessage(gMenuTexts, 0xA1), textX, textY, 0x808080);
            } else if ((target & 0xC0) == 0xC0) {
                if (target & 0x10) {
                    menuDrawText(menuMessage(gMenuTexts, 0x9F), textX, textY, 0x808080);
                } else {
                    menuDrawText(menuMessage(gMenuTexts, 0xA0), textX, textY, 0x808080);
                }
            } else if (target & 0x80) {
                if (target & 0x10) {
                    menuDrawText(menuMessage(gMenuTexts, 0x9B), textX, textY, 0x808080);
                } else {
                    menuDrawText(menuMessage(gMenuTexts, 0x9D), textX, textY, 0x808080);
                }
            } else {
                if (target & 0x10) {
                    menuDrawText(menuMessage(gMenuTexts, 0x9C), textX, textY, 0x808080);
                } else {
                    menuDrawText(menuMessage(gMenuTexts, 0x9E), textX, textY, 0x808080);
                }
            }
        }
        n = gMenu.count;
        if (n < 11) {
            n = 11;
        }
        arrow = gElemScrollArrow >> 16;
        if (gMenu.top > 0) {
            s32 elemListY = gElemListY;
            s32 offset = arrow - 8;

            menuDrawPart(gElemListX + 0xE8, elemListY - offset, gMenuWindowParts[7], 5, gOt + 4, 0, 0x808080);
        }
        if (gMenu.top < n - 11) {
            s32 elemListY = gElemListY;
            s32 offset = arrow + 0x11C;

            menuDrawPart(gElemListX + 0xE8, elemListY + offset, gMenuWindowParts[7], 7, gOt + 4, 0, 0x808080);
        }
        if (gElemScrollArrow > 0x40000) {
            gElemScrollArrow = 0;
        } else {
            gElemScrollArrow += 0x3000;
        }
        if (gMenu.listFrames < 11) {
            listFrames = gMenu.listFrames;
            if (lineListChange() == 1) {
                listFrames = 0;
            }
            if (lineListChange() == 2) {
                listFrames = 10;
            }
            elemOnLine(gMenu.top + listFrames);
            if (lineListNext(tmp) == 0) {
                gMenu.listFrames = 11;
            } else {
                gMenu.listFrames++;
            }
        } else if (gMenu.listFrames < 0xF) {
            if (gMenu.pageChanges != 0 && gMenu.page == 0) {
            } else if (gMenu.frames >= 0x1A && gMenu.pageChanges == 0 && gMenu.page == 0 && (gElemQuestion != 0 || gMenu.top + gMenu.line[0] < 2)) {
            } else if (gMenu.page == 0) {
                elemUnderCursor();
            }
            gMenu.listFrames++;
        }
        if (gElemQuestion != 0) {
            switch (gElemQuestion) {
            case 1:
                menuDrawCursor(gElemInfoX + 0x10, gElemInfoY + gMenu.line[3] * 18 + 0x1E, 1, gOt + 4);
                menuDrawCursor(gElemListX - 2, gElemListY + gMenu.line[0] * 24 + 0x14, 0, gOt + 4);
                break;
            case 2:
            case 3:
                menuDrawCursor(gElemInfoX + 4, gElemInfoY + gMenu.line[3] * 36 + 8, 1, gOt + 4);
                menuDrawCursor(gElemListX - 2, gElemListY + gMenu.line[0] * 24 + 0x14, 0, gOt + 4);
                break;
            case 4:
                menuDrawCursor(gElemInfoX + 4, gElemInfoY + gMenu.line[3] * 18 + 0x1E, 1, gOt + 4);
                menuDrawCursor(gElemListX - 2, gElemListY + gMenu.line[0] * 24 + 0x14, 0, gOt + 4);
                break;
            }
        } else if ((gMenu.page == 0 && gElemListCursorOff == 0) || gElemFromList != 0) {
            menuDrawCursor(gElemListX - 2, gElemListY + gMenu.line[0] * 24 + 0x14, 1, gOt + 4);
        }
        menuDrawPart(gElemInfoX, gElemInfoY, gMenuWindowParts[0], 0x36, gOt + 5, 0, 0x808080);
    }
    markColor = 0x808080;
    if (gMenu.page != 0 || gElemListCursorOff != 0 || gElemSliding != 0 || gMenu.pageChanges != 0) {
        markColor = 0x404040;
    }
    menuDrawPart(gElemListX + 0x84, gElemListY + 0x11C, gMenuWindowParts[0], buttonForAction(0, 3) + 0x7C, gOt + 5, 0, markColor);
    menuDrawPart(gElemListX, gElemListY, gMenuWindowParts[0], 0x68, gOt + 5, 0, markColor);
}

/* Draw the side column of the element page. */
void elemDrawColumn(void) {
    menuDrawColumn(0, gOt + 5, 1, 3);
}

/* Element allocation page: grid and list cursors, page turning, placing, swapping and removing Elements. */
s32 elemPage(void) {
    s32 i, j, n, k, place, b, item, id, lowest, highest, tmp, cnt;
    u16 *grid;

    gMenu.frames++;
    elemShowListCount();
    if (gElemSliding != 0) {
        PAD.pressed = PAD.held = PAD.repeat = 0;
        if (gMenu.page != 0) {
            switch (gElemSlideStep) {
            case 1:
                if (gElemSlide < -gElemSlideEnd) {
                    gElemSlide = gElemSlideEnd;
                    for (j = 0; j < 11; j++) {
                        gElemLevelNow[j] = gElemLevelNext[j];
                    }
                    gElemSlideStep = 2;
                } else {
                    gElemSlide -= gElemSlideSpeed;
                }
                break;
            case 0:
                if (gElemSlide > gElemSlideEnd) {
                    gElemSlide = -gElemSlideEnd;
                    for (j = 0; j < 11; j++) {
                        gElemLevelNow[j] = gElemLevelNext[j];
                    }
                    gElemSlideStep = 3;
                } else {
                    gElemSlide += gElemSlideSpeed;
                }
                break;
            case 2:
                if (gElemSlide <= 0) {
                    gElemSlide = 0;
                    gElemSliding = 0;
                    for (j = 0; j < 11; j++) {
                        gElemLevelNow[j] = gElemLevelNext[j];
                    }
                } else {
                    gElemSlide -= gElemSlideSpeed;
                }
                elemShowListLater();
                break;
            case 3:
                if (gElemSlide >= 0) {
                    gElemSlide = 0;
                    gElemSliding = 0;
                    for (j = 0; j < 11; j++) {
                        gElemLevelNow[j] = gElemLevelNext[j];
                    }
                } else {
                    gElemSlide += gElemSlideSpeed;
                }
                elemShowListLater();
                break;
            }
        }
    }
    if (gMenu.frames >= 4) {
        SetDispMask(1);
    }
    if (gMenu.frames == 3 || gMenu.frames == 26) {
        if (gMenu.frames == 26) {
            gMenu.listFrames = 11;
        }
        gElemDrawsList = 1;
        gElemDrawsGrid = 0;
        {
            DrawBuffer *buffer0 = &gDrawBuffers[0];
            DrawBuffer *buffer1 = &gDrawBuffers[1];

            buffer0->draw.clip.x = 0xFA;
            buffer0->draw.clip.y = 0;
            buffer0->draw.clip.w = 0x106;
            buffer0->draw.clip.h = 0x1C0;
            buffer1->draw.clip.x = 0xFA;
            buffer1->draw.clip.y = 0;
            buffer1->draw.clip.w = 0x106;
            buffer1->draw.clip.h = 0x1C0;
        }
    }
    if (gMenu.frames == 14) {
        gElemDrawsList = 0;
        gElemDrawsGrid = 1;
        {
            DrawBuffer *buffer0 = &gDrawBuffers[0];
            DrawBuffer *buffer1 = &gDrawBuffers[1];

            buffer0->draw.clip.x = 0;
            buffer0->draw.clip.y = 0;
            buffer0->draw.clip.w = gElemListX;
            buffer0->draw.clip.h = 0x1C0;
            buffer1->draw.clip.x = 0;
            buffer1->draw.clip.y = 0;
            buffer1->draw.clip.w = gElemListX;
            buffer1->draw.clip.h = 0x1C0;
        }
    }
    if (gMenu.pageChanges != 0) {
        if (gMenu.pageWait == 0) {
            gMenu.pageChanges = 0;
            gMenu.page = gMenu.nextPage;
            gElemWasPut = 0;
            switch (gMenu.page) {
            case 0:
                gElemDrawsList = 1;
                gElemDrawsGrid = 0;
                gElemListCursorOff = 0;
                {
                    DrawBuffer *buffer0 = &gDrawBuffers[0];
                    DrawBuffer *buffer1 = &gDrawBuffers[1];

                    buffer0->draw.clip.x = 0xFA;
                    buffer0->draw.clip.y = 0;
                    buffer0->draw.clip.w = 0x106;
                    buffer0->draw.clip.h = 0x1C0;
                    buffer1->draw.clip.x = 0xFA;
                    buffer1->draw.clip.y = 0;
                    buffer1->draw.clip.w = 0x106;
                    buffer1->draw.clip.h = 0x1C0;
                }
                if (gMenu.listFrames != 0) {
                    gMenu.listFrames = 11;
                }
                break;
            case 1:
                gElemDrawsList = 0;
                gElemDrawsGrid = 1;
                gElemGridCursorOff = 0;
                {
                    DrawBuffer *buffer0 = &gDrawBuffers[0];
                    DrawBuffer *buffer1 = &gDrawBuffers[1];

                    buffer0->draw.clip.x = gElemGridX + 3;
                    buffer0->draw.clip.y = gElemGridX + 8;
                    buffer0->draw.clip.w = 0xDA;
                    buffer0->draw.clip.h = 0x185;
                    buffer1->draw.clip.x = gElemGridX + 3;
                    buffer1->draw.clip.y = gElemGridX + 8;
                    buffer1->draw.clip.w = 0xDA;
                    buffer1->draw.clip.h = 0x185;
                }
                if (gElemGridEntered != 0) {
                    gElemGridEntered = 0;
                    elemShowListLater();
                }
                if (gElemSliding != 0) {
                    while (gElemLevelNext[gMenu.line[gMenu.page]] < 0) {
                        gMenu.line[gMenu.page]++;
                        if (gMenu.line[gMenu.page] >= 11) {
                            gMenu.line[gMenu.page] = 0;
                        }
                    }
                } else {
                    while (gElemLevelNow[gMenu.line[gMenu.page]] < 0) {
                        gMenu.line[gMenu.page]++;
                        if (gMenu.line[gMenu.page] >= 11) {
                            gMenu.line[gMenu.page] = 0;
                        }
                    }
                }
                break;
            }
        } else {
            gMenu.pageWait--;
        }
    }
    if (gElemFlipsSides != 0) {
        if (gElemFlipDelay == 0) {
            if (gElemDrawsGrid != 0) {
                gElemDrawsList = 1;
                gElemDrawsGrid = 0;
                {
                    DrawBuffer *buffer0 = &gDrawBuffers[0];
                    DrawBuffer *buffer1 = &gDrawBuffers[1];

                    buffer0->draw.clip.x = 0xFA;
                    buffer0->draw.clip.y = 0;
                    buffer0->draw.clip.w = 0x106;
                    buffer0->draw.clip.h = 0x1C0;
                    buffer1->draw.clip.x = 0xFA;
                    buffer1->draw.clip.y = 0;
                    buffer1->draw.clip.w = 0x106;
                    buffer1->draw.clip.h = 0x1C0;
                }
            } else {
                gElemDrawsList = 0;
                gElemDrawsGrid = 1;
                {
                    DrawBuffer *buffer0 = &gDrawBuffers[0];
                    DrawBuffer *buffer1 = &gDrawBuffers[1];

                    buffer0->draw.clip.x = 0;
                    buffer0->draw.clip.y = 0;
                    buffer0->draw.clip.w = 0xFA;
                    buffer0->draw.clip.h = 0x1C0;
                    buffer1->draw.clip.x = 0;
                    buffer1->draw.clip.y = 0;
                    buffer1->draw.clip.w = 0xFA;
                    buffer1->draw.clip.h = 0x1C0;
                }
            }
            gElemFlipDelay = 1;
        } else {
            gElemFlipDelay--;
        }
    }
    switch (gMenu.page) {
    case 0:
        switch (gElemQuestion) {
        case 1:
            if (PAD.repeat & (PAD_UP | PAD_DOWN)) {
                menuPlaySound(1);
                gMenu.line[3] = (gMenu.line[3] + 1) & 1;
            }
            if (PAD.pressed & PAD_OK) {
                gElemQuestion = 0;
                if (gMenu.line[3] == 0) {
                    elemTakeAll(gSave.party[gMenu.member]);
                    gElemFromGrid = 0;
                    gElemFromList = 0;
                    lineListAllNew();
                    gMenu.listFrames = 0;
                    gMenu.levelFrames = 0;
                    gMenu.top = 0;
                    gridLevelList(gMenu.member, gElemLevel, gElemLevelNext);
                    gridLevelList(gMenu.member, gElemLevel, gElemLevelNow);
                    gMenu.count = elementListMake(1, gSave.party[gMenu.member], gMenuElementUses, gElements, gMenuElementList);
                    gMenu.frames = 0;
                    menuPlaySound(23);
                } else {
                    gMenu.listFrames = 11;
                }
                goto draw;
            }
            break;
        case 2:
        case 3:
            if (PAD.repeat & PAD_UP) {
                menuPlaySound(1);
                gMenu.line[3]--;
                if (gMenu.line[3] < 0) {
                    gMenu.line[3] = 1;
                }
            }
            if (PAD.repeat & PAD_DOWN) {
                menuPlaySound(1);
                gMenu.line[3]++;
                if (gMenu.line[3] >= 2) {
                    gMenu.line[3] = 0;
                }
            }
            if (PAD.pressed & PAD_OK) {
                if (menuFirstMember() != -1 && gMenu.line[3] == 1) {
                    menuPlaySound(24);
                    PAD.pressed = 0;
                } else {
                    menuPlaySound(1);
                    if (gMenu.line[3] == 0 || gMenu.line[3] == 1) {
                        if (gMenu.line[3] == 0) {
                            elemFillCharacter(gElemQuestion - 2);
                        }
                        if (gMenu.line[3] == 1) {
                            elemFillParty(gElemQuestion - 2);
                        }
                        gElemFromGrid = 0;
                        gElemFromList = 0;
                        lineListAllNew();
                        gMenu.listFrames = 0;
                        gMenu.levelFrames = 0;
                        gMenu.top = 0;
                        gridLevelList(gMenu.member, gElemLevel, gElemLevelNext);
                        gridLevelList(gMenu.member, gElemLevel, gElemLevelNow);
                        gMenu.count = elementListMake(1, gSave.party[gMenu.member], gMenuElementUses, gElements, gMenuElementList);
                        gMenu.frames = 0;
                    } else {
                        gMenu.listFrames = 11;
                    }
                    gElemQuestion = 0;
                    goto draw;
                }
            }
            break;
        case 4:
            if (PAD.repeat & PAD_UP) {
                menuPlaySound(1);
                gMenu.line[3]--;
                if (gMenu.line[3] < 0) {
                    gMenu.line[3] = 2;
                }
            }
            if (PAD.repeat & PAD_DOWN) {
                menuPlaySound(1);
                gMenu.line[3]++;
                if (gMenu.line[3] >= 3) {
                    gMenu.line[3] = 0;
                }
            }
            if (PAD.pressed & PAD_CANCEL) {
                menuPlaySound(6);
                gElemQuestion = 0;
                PAD.pressed = 0;
                gMenu.listFrames = 11;
                goto draw;
            } else if (PAD.pressed & PAD_OK) {
                menuPlaySound(1);
                elementsSort(gMenu.line[3], gSave.party[gMenu.member], gElements);
                gElemFromGrid = 0;
                gElemFromList = 0;
                lineListAllNew();
                gMenu.listFrames = 0;
                gMenu.levelFrames = 0;
                gMenu.top = 0;
                gridLevelList(gMenu.member, gElemLevel, gElemLevelNext);
                gridLevelList(gMenu.member, gElemLevel, gElemLevelNow);
                gMenu.count = elementListMake(1, gSave.party[gMenu.member], gMenuElementUses, gElements, gMenuElementList);
                gMenu.frames = 0;
                gElemQuestion = 0;
                menuPlaySound(8);
                goto draw;
            }
            break;
        }
        if (gElemQuestion == 0 && gElemSliding == 0 && gMenu.pageChanges == 0 && gMenu.frames >= 27) {
            n = gMenu.count;
            if (n < 11) {
                gMenu.last[gMenu.page] = n - 1;
                n = 11;
            } else {
                gMenu.last[gMenu.page] = 10;
            }
            if ((PAD.repeat & PAD_UP) && gMenu.listFrames >= 13) {
                gMenu.line[gMenu.page]--;
                gMenu.listFrames = 11;
                menuPlaySound(1);
            }
            if ((PAD.repeat & PAD_DOWN) && gMenu.listFrames >= 13) {
                gMenu.line[gMenu.page]++;
                gMenu.listFrames = 11;
                menuPlaySound(1);
            }
            if (gMenu.line[gMenu.page] < 0) {
                gMenu.line[gMenu.page] = 0;
                if (gMenu.listFrames >= 10) {
                    gMenu.top--;
                    if (gMenu.top >= 0) {
                        gMenu.listFrames = 0;
                        lineListUp();
                    } else {
                        gMenu.top = 0;
                    }
                }
            } else if (gMenu.line[gMenu.page] > gMenu.last[gMenu.page]) {
                gMenu.line[gMenu.page] = gMenu.last[gMenu.page];
                if (gMenu.listFrames >= 10) {
                    gMenu.top++;
                    if (gMenu.top <= n - 11) {
                        gMenu.listFrames = 0;
                        lineListDown();
                    } else {
                        gMenu.top = n - 11;
                    }
                }
            }
            if (gMenu.top < 0) {
                gMenu.top = 0;
            } else if (gMenu.top > n - 11) {
                gMenu.top = n - 11;
            }
            if ((PAD.repeat & PAD_LEFT) && gMenu.listFrames >= 13) {
                if (gElemAutoSide == 0) {
                    if (gElemFromList == 0) {
                        gElemListCursorOff = 1;
                    } else {
                        gElemListCursorOff = 0;
                    }
                    if (gElemFromGrid != 0) {
                        gElemSwapElement = elemInHand();
                        gMenu.line[2] = gMenu.line[1];
                        gElemSwapping = 1;
                        gElemSwapLevel = gElemLevel;
                    }
                    elemGoToLevel(gElemLevel, 0);
                } else {
                    gElemAutoSide = 0;
                    gMenu.listFrames = 11;
                    menuPlaySound(1);
                }
            }
            if ((PAD.repeat & PAD_RIGHT) && gElemFromGrid == 0 && gMenu.listFrames >= 13) {
                if (gElemAutoSide != 0) {
                    if (gElemFromList == 0) {
                        gElemListCursorOff = 1;
                    } else {
                        gElemListCursorOff = 0;
                    }
                    if (gElemFromGrid != 0) {
                        gElemSwapElement = elemInHand();
                        gMenu.line[2] = gMenu.line[1];
                        gElemSwapping = 1;
                        gElemSwapLevel = gElemLevel;
                    }
                    elemGoToLevel(gElemLevel, 0);
                    gElemAutoSide = 0;
                } else {
                    gElemAutoSide = 1;
                    gMenu.listFrames = 11;
                    menuPlaySound(1);
                }
            }
        }
        break;
    case 1:
        if (gMenu.frames >= 27 && gMenu.pageChanges == 0) {
            if ((PAD.repeat & PAD_UP) && gMenu.levelFrames >= 11) {
                do { /* FAKE: only steers register allocation */
                    gMenu.line[gMenu.page]--;
                    if (gMenu.line[gMenu.page] < 0) {
                        gMenu.line[gMenu.page] = 10;
                    }
                } while (gElemLevelNow[gMenu.line[gMenu.page]] < 0);
                menuPlaySound(1);
                elemShowListLater();
            }
            if ((PAD.repeat & PAD_DOWN) && gMenu.levelFrames >= 11) {
                do { /* FAKE: only steers register allocation */
                    gMenu.line[gMenu.page]++;
                    if (gMenu.line[gMenu.page] >= 11) {
                        gMenu.line[gMenu.page] = 0;
                    }
                } while (gElemLevelNow[gMenu.line[gMenu.page]] < 0);
                menuPlaySound(1);
                elemShowListLater();
            }
            if ((PAD.repeat & PAD_LEFT) && gElemSliding == 0 && gMenu.levelFrames >= 11) {
                n = elemNextLevel(gElemLevel - 1, 0);
                if ((gElemFromList != 0 || gElemFromGrid != 0) && elemFitsLevel(elemInHand(), n) == 0) {
                    break;
                }
                if (gElemLevel < n && gElemFromList == 0) {
                    if (gElemSwapping == 0) {
                        gMenu.pageChanges = 1;
                        gMenu.nextPage = 0;
                        gMenu.pageWait = 2;
                        gMenu.listFrames = 11;
                        menuPlaySound(1);
                        if (gElemFromGrid == 0) {
                            gElemGridCursorOff = 1;
                        } else {
                            gElemGridCursorOff = 0;
                        }
                        break;
                    }
                } else {
                    gElemLevel = n;
                }
                gridLevelList(gMenu.member, gElemLevel, gElemLevelNext);
                gElemSliding = 1;
                gElemSlide = 0;
                gElemSlideStep = 0;
                gMenu.levelFrames = 0;
                gMenu.line[gMenu.page] = 0;
                do { /* FAKE: only steers register allocation */
                    gMenu.line[gMenu.page]++;
                    if (gMenu.line[gMenu.page] >= 11) {
                        gMenu.line[gMenu.page] = 0;
                    }
                } while (gElemLevelNext[gMenu.line[gMenu.page]] < 0);
                menuPlaySound(12);
            }
            if ((PAD.repeat & PAD_RIGHT) && gElemSliding == 0 && gMenu.levelFrames >= 11) {
                n = elemNextLevel(gElemLevel + 1, 1);
                if ((gElemFromList != 0 || gElemFromGrid != 0) && elemFitsLevel(elemInHand(), n) == 0) {
                    break;
                }
                if (gElemLevel > n && gElemFromList == 0) {
                    if (gElemSwapping == 0) {
                        gMenu.pageChanges = 1;
                        gMenu.nextPage = 0;
                        gMenu.pageWait = 2;
                        gMenu.listFrames = 11;
                        menuPlaySound(1);
                        if (gElemFromGrid == 0) {
                            gElemGridCursorOff = 1;
                        } else {
                            gElemGridCursorOff = 0;
                        }
                        break;
                    }
                } else {
                    gElemLevel = n;
                }
                gridLevelList(gMenu.member, gElemLevel, gElemLevelNext);
                gElemSliding = 1;
                gElemSlide = 0;
                gElemSlideStep = 1;
                gMenu.levelFrames = 0;
                gMenu.line[gMenu.page] = 0;
                do { /* FAKE: only steers register allocation */
                    gMenu.line[gMenu.page]++;
                    if (gMenu.line[gMenu.page] >= 11) {
                        gMenu.line[gMenu.page] = 0;
                    }
                } while (gElemLevelNext[gMenu.line[gMenu.page]] < 0);
                menuPlaySound(12);
            }
        }
        break;
    }
    if ((PAD.pressed & 0x10) && gMenu.page == 0 && (PAD.held & 0xFFEF) == 0 && gMenu.frames >= 27 && gElemQuestion == 0) {
        menuPlaySound(1);
        gElemQuestion = 4;
        gMenu.line[3] = 0;
        gMenu.listFrames = 11;
    }
    if ((PAD.pressed & PAD_OK) && gMenu.pageChanges == 0 && gElemListWaits == 0 && gElemSliding == 0 && gMenu.frames >= 27) {
        switch (gMenu.page) {
        case 0:
            if (gMenu.listFrames < 11) {
                break;
            }
            if (gElemFromGrid != 0) {
                k = gMenu.top + gMenu.line[0];
                if (k == 0 || (gElemAutoSide != 0 && k < 2)) {
                    menuPlaySound(24);
                    goto draw;
                }
                goto put;
            }
            if (elemUnderCursor() != 0) {
                highest = elemHighestLevel(gSave.party[gMenu.member]);
                lowest = elemLowestLevel(gSave.party[gMenu.member]);
                id = elemUnderCursor();
                if (elemCanUse(gSave.party[gMenu.member], id) == 0) {
                    break;
                }
                if (highest < elemLevel(id) - elemLevelsUp(id)) {
                    break;
                }
                if (elemLevel(id) + elemLevelsUp(id) < lowest) {
                    break;
                }
                n = elemLevel(id);
                if (n > highest) {
                    n = highest;
                }
                if (n < lowest) {
                    n = lowest;
                }
                gridLevelList(gMenu.member, n, gElemLevelNext);
                elemGoToLevel(n, 0);
                gElemFromList = 1;
            } else {
                k = gMenu.top + gMenu.line[0];
                if (k == 0) {
                    if (gElemAutoSide != 0) {
                        gElemQuestion = 2;
                        gMenu.line[3] = 0;
                        gMenu.listFrames = 11;
                    } else {
                        gElemQuestion = 1;
                        gMenu.line[3] = 1;
                        gMenu.listFrames = 11;
                    }
                } else if (k == 1 && gElemAutoSide != 0) {
                    gElemQuestion = 3;
                    gMenu.line[3] = 0;
                    gMenu.listFrames = 11;
                } else {
                    gMenu.pageChanges = 1;
                    gMenu.nextPage = 1;
                    gMenu.pageWait = 2;
                    gElemGridEntered = 1;
                    gElemFromList = 1;
                }
            }
            break;
        case 1:
            if (gMenu.levelFrames < 11) {
                break;
            }
            {
                s32 placeHere = gridPlaceIndex(gMenu.member, gElemLevel, gMenu.line[1]);

                gridPlaceIndex(gMenu.member, gElemSwapLevel, gMenu.line[2]);
                if (gElements[gSave.chars[gSave.party[gMenu.member]].grid[placeHere] & 0x3FFF].flags & 0x200) {
                    menuPlaySound(24);
                    goto draw;
                }
            }
            if (gElemSwapping == 0) {
                gElemFromGrid = 1;
                if (gElemFromList == 0) {
                    gMenu.pageChanges = 1;
                    gMenu.nextPage = 0;
                    gMenu.pageWait = 2;
                    break;
                }
            }
            goto put;
        }
        menuPlaySound(1);
        goto draw;
    put:
        menuPlaySound(23);
        place = gridPlaceIndex(gMenu.member, gElemLevel, gMenu.line[1]);
        if (gElemSwapping != 0) {
            b = gridPlaceIndex(gMenu.member, gElemSwapLevel, gMenu.line[2]);
            grid = gSave.chars[gSave.party[gMenu.member]].grid;
            if (elemFitsLevel(grid[place] & 0x3FFF, gElemSwapLevel) == 0) {
                menuPlaySound(24);
                goto draw;
            }
            item = grid[place];
            tmp = gridUsesGet(gSave.party[gMenu.member], place);
            cnt = gridUsesGet(gSave.party[gMenu.member], b);
            grid[place] = grid[b];
            gridUsesSet(gSave.party[gMenu.member], place, cnt);
            grid[b] = item;
            gridUsesSet(gSave.party[gMenu.member], b, tmp);
            gridLevelList(gMenu.member, gElemLevel, gElemLevelNow);
            gMenu.levelFrames = 0;
            gElemSwapping = 0;
            gElemFromGrid = 0;
            gElemFromList = 0;
        } else if (gMenu.top + gMenu.line[0] == 1) {
            grid = gSave.chars[gSave.party[gMenu.member]].grid;
            item = grid[place];
            if (gElements[item & 0x3FFF].flags & 0x200) {
                gElemFromGrid = 0;
                menuPlaySound(24);
                goto draw;
            }
            grid[place] = item & 0xC000;
            item &= 0x3FFF;
            if (!(gElements[item].flags & 0x30)) {
                elementAddOne(item);
            } else {
                for (i = 0; i < gridUsesGet(gSave.party[gMenu.member], place); i++) {
                    elementAddOne(item);
                }
                gridUsesSet(gSave.party[gMenu.member], place, 0);
            }
            gElemFromGrid = 0;
            gElemFromList = 0;
            lineListAllNew();
            gMenu.listFrames = 0;
            gMenu.top = 0;
            gridLevelList(gMenu.member, gElemLevel, gElemLevelNow);
            gMenu.count = elementListMake(1, gSave.party[gMenu.member], gMenuElementUses, gElements, gMenuElementList);
            if (gMenu.page != 0) {
                gMenu.pageChanges = 1;
                gMenu.nextPage = 0;
                gMenu.pageWait = 2;
                gElemGridCursorOff = 1;
            } else {
                gMenu.pageChanges = 1;
                gMenu.nextPage = 1;
                gMenu.pageWait = 16;
                gElemListCursorOff = 1;
            }
        } else {
            n = elemUnderCursor();
            if (n == 0) {
                goto draw;
            }
            if (gElements[n].level - (gElements[n].range >> 4) <= gElemLevel + 1 && gElements[n].level + (gElements[n].range & 0xF) >= gElemLevel + 1 && elemCanUse(gSave.party[gMenu.member], n) != 0) {
                grid = gSave.chars[gSave.party[gMenu.member]].grid;
                item = grid[place];
                if (gElements[item & 0x3FFF].flags & 0x200) {
                    gElemFromGrid = 0;
                    menuPlaySound(24);
                    goto draw;
                }
                grid[place] = (item & 0xC000) | (n & 0x3FFF);
                item &= 0x3FFF;
                if (!(gElements[n].flags & 0x30)) {
                    elementTakeOne(n);
                    if (!(gElements[item].flags & 0x30)) {
                        if (item != 0) {
                            elementAddOne(item);
                        }
                    } else {
                        if (item != 0) {
                            for (i = 0; i < gridUsesGet(gSave.party[gMenu.member], place); i++) {
                                elementAddOne(item);
                            }
                        }
                        gridUsesSet(gSave.party[gMenu.member], place, 0);
                    }
                } else {
                    for (cnt = 0; cnt < 5; cnt++) {
                        if (elementTakeOne(n) == 0) {
                            break;
                        }
                    }
                    if (!(gElements[item].flags & 0x30)) {
                        if (item != 0) {
                            elementAddOne(item);
                        }
                        gridUsesSet(gSave.party[gMenu.member], place, cnt);
                    } else {
                        if (item != 0) {
                            for (i = 0; i < gridUsesGet(gSave.party[gMenu.member], place); i++) {
                                elementAddOne(item);
                            }
                        }
                        gridUsesSet(gSave.party[gMenu.member], place, cnt);
                    }
                }
                gElemFromGrid = 0;
                gElemFromList = 0;
                gridLevelList(gMenu.member, gElemLevel, gElemLevelNow);
                gMenu.count = elementListMake(1, gSave.party[gMenu.member], gMenuElementUses, gElements, gMenuElementList);
                if (gMenu.top + gMenu.line[0] > gMenu.count) {
                    gMenu.line[0]--;
                    if (gMenu.line[0] < 0) {
                        gMenu.top--;
                        gMenu.line[0] = 0;
                    }
                    if (gMenu.top < 0) {
                        gMenu.top = 0;
                    }
                }
                if (gMenu.top + 11 > gMenu.count && gMenu.top != 0) {
                    gMenu.top--;
                }
                lineListAllNew();
                gMenu.listFrames = 0;
                if (gMenu.page != 0) {
                    gMenu.pageChanges = 1;
                    gMenu.nextPage = 0;
                    gMenu.pageWait = 2;
                    gElemGridCursorOff = 1;
                    gElemWasPut = 0;
                } else {
                    gMenu.pageChanges = 1;
                    gMenu.nextPage = 1;
                    gMenu.pageWait = 16;
                    gElemListCursorOff = 1;
                    gElemWasPut = 1;
                }
            } else {
                menuPlaySound(24);
                if (gMenu.page != 0) {
                    gElemFromGrid = 0;
                } else {
                    gElemFromList = 0;
                }
            }
        }
    }
draw:
    elemDrawLevel();
    elemDraw();
    if ((PAD.pressed & PAD_CANCEL) && gElemSliding == 0) {
        menuPlaySound(6);
        if (gElemFromGrid != 0) {
            gMenu.pageChanges = 1;
            gMenu.nextPage = 1;
            gMenu.pageWait = 2;
            gElemListCursorOff = 1;
            gElemFromGrid = 0;
            gElemSwapping = 0;
            elemShowListLater();
        } else if (gElemFromList != 0 || gMenu.page == 1) {
            if (gElemFromList != 0 || gMenu.levelFrames >= 11) {
                gMenu.pageChanges = 1;
                gMenu.nextPage = 0;
                gMenu.pageWait = 2;
                gElemGridCursorOff = 1;
                gElemSwapping = 0;
                gElemFromList = 0;
                gMenu.listFrames = 11;
            }
        } else if (gElemQuestion == 0) {
            elemLeave();
            gMenuLeavesPage = 1;
            gMenu.item = 1;
            gMenu.firstPage = 3;
            return 1;
        } else {
            gElemQuestion = 0;
            gMenu.listFrames = 11;
        }
    }
    if (menuFirstMember() == -1) {
        if ((PAD.pressed & 4) && gMenu.frames >= 27 && gElemSliding == 0 && gElemListWaits == 0) {
            menuPlaySound(1);
            elemLeave();
            elemBeginLoad();
            gMenu.item = 1;
            gMenuLeavesPage = 1;
            gMenu.member--;
            if (gMenu.member < 0) {
                gMenu.member = gPartyCount - 1;
            }
            return 8;
        }
        if ((PAD.pressed & 8) && gMenu.frames >= 27 && gElemSliding == 0 && gElemListWaits == 0) {
            menuPlaySound(1);
            elemLeave();
            elemBeginLoad();
            gMenu.item = 1;
            gMenuLeavesPage = 1;
            gMenu.member++;
            if (gMenu.member >= gPartyCount) {
                gMenu.member = 0;
            }
            return 8;
        }
    }
    return 0;
}
