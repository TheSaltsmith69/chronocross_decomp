#include "field.h"
#include "ov_field/field_parts.h"

/* Starting the menu programs; lists, elements and equipment for them. */

/* triangles and quadrangles of a model, with everything (slow) */
void actorDrawFT3(Actor *, void *prims, s32 count, u32 *ot);
void actorDrawFT4(Actor *, void *prims, s32 count, u32 *ot);
void shopMain(s32);
void nameEntry(s32);
void traderMain(s32);
void smithMain(s32);
void menuMain(s32);

/* Run a menu that is a program of its own: 0 to 4: the menu, 0x10: a name, 0x20 to 0x22: the shops and the smith.
 * file4 and file5: resources with those numbers; both are unpacked and freed here. For developers: held L1 gives items, L2 all pictures for the windows, Cross an element. */
s32 menuProgramRun(u32 mode, void *file4, void *file5) {
    RECT r;
    s32 i, old;
    s32 *heap;

    gProgramKind = 2;
    old = gRepeatMask;
    gRepeatMask = 2;
    gSaveForbidden = 0;
    gMenuResult = 0;
    if (gDevMachine | gDevEndlessElements) {
        if (PAD.held & 4) {
            for (i = 0; i < 0x100; i++) {
                gSave.items[i] = i + 1;
                gSave.itemCounts[i] = rand() % 100;
            }
        }
        if (PAD.held & 1) {
            gSave.windowPictures = 0xFFFF;
        }
        if (PAD.held & 0x40) {
            elementAddOne(0x72);
        }
    }
    switch (mode) {
    case 1:
        if (!(gDevMachine | gDevEndlessElements)) {
            gSaveForbidden = 1;
        }
        break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 0x10:
    case 0x20:
    case 0x21:
    case 0x22:
        break;
    }
    fileOpen(file4);
    fileUseAll(file4);
    fileClose(file4);
    memFree(file4);
    if (gSave.party[0] == 0) {
        r.x = 0x2C0;
        r.y = 0;
        r.w = 0x40;
        r.h = 0xE0;
        MoveImage2(&r, 0x240, 0);
        r.x = 0;
        r.y = 0x1C2;
        r.w = 0x100;
        r.h = 1;
        MoveImage2(&r, 0, 0x1C0);
    } else if (gSave.party[1] == 0) {
        r.x = 0x2C0;
        r.y = 0;
        r.w = 0x40;
        r.h = 0xE0;
        MoveImage2(&r, 0x280, 0);
        r.x = 0;
        r.y = 0x1C2;
        r.w = 0x100;
        r.h = 1;
        MoveImage2(&r, 0, 0x1C1);
    }
    fileOpen(file5);
    fileUseAll(file5);
        fileMakeAll(file5);
    heap = tasksPutAway(0);
    instructionCacheClear();
    VSync(0);
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 0x30:
        SetDispMask(0);
        menuMain(mode);
        break;
    case 0x10:
        nameEntry(gNameEntryWho);
        break;
    case 0x20:
        shopMain(gShopNumber);
        break;
    case 0x21:
        traderMain(gShopNumber);
        break;
    case 0x22:
        smithMain(gShopNumber);
        break;
    }
    ResetGraph(1);
    tasksBringBack(heap);
    fileClose(file5);
    memFree(file5);
    gRepeatMask = old;
    gProgramKind = 0;
    return gMenuResult;
}

/* The column of a list that is drawn next is the active one ... */
void columnActive(void) {
    gColumnIsActive = 1;
}

/* ... or not: then it is half as bright (gColumnIsActive). */
void columnInactive(void) {
    gColumnIsActive = 0;
}

/* Use the saved settings; load: also the picture for the windows. */
void settingsUse(s32 load) {
    s32 settings = gSaveSettings;
    void *image;

    gRunSettings = 0;
    if (settings & 0x200) {
        gRunSettings = 1;
    }
    if (settings & 0x800) {
        gRunSettings |= 2;
    }
    if (settings & 0x400) {
        controllerSetVibration(1);
    } else {
        controllerSetVibration(0);
    }
    if (gSaveSettings & 4) {
        soundSetMono(1);
    } else {
        soundSetMono(0);
    }
    if (gSaveSettings & 0x100) {
        gButtonsStandard = 0;
    } else {
        gButtonsStandard = 1;
    }
    if (!((u32)gSave.settings & 8)) {
        gWindowFrame = 0;
    }
    if (load) {
        fileSetDirectory(5);
        image = memAlloc(fileSize(gWindowFrame + 0x725), 0, 6);
        fileLoad(gWindowFrame + 0x725, image, 0);
        filesWait(0);
        timToVram(image, 0x100, 0x1FD, 0x380, 0);
        memFree(image);
    }
    gSave.story[0x22] = gWindowFrame;
}

/* Start a list of `count` lines whose textures begin at `first`. */
void lineListStart(s32 first, u16 count) {
    s32 i;

    gListLines.count = count;
    for (i = 0; i < gListLines.count; i++) {
        gListLines.place[i] = first + i;
        gListLines.zeros[i] = 0;
    }
}

/* Set the texture of one line. */
void lineListSet(s32 count, s32 n, s32 place) {
    gListLines.count = count;
    gListLines.place[n] = place;
    gListLines.zeros[n] = 0;
}

/* The list goes down one line: the first texture is free and gets the new last line. */
void lineListDown(void) {
    u16 place = gListLines.place[0];
    u16 h2A = gListLines.zeros[0];
    s32 i;

    for (i = 0; i < gListLines.count - 1; i++) {
        gListLines.place[i] = gListLines.place[i + 1];
        gListLines.zeros[i] = gListLines.zeros[i + 1];
    }
    gListLines.place[gListLines.count - 1] = place;
    gListLines.zeros[gListLines.count - 1] = h2A;
    gListLines.change = 2;
    gListLines.next = gListLines.count - 1;
}

/* The list goes up one line: the last texture gets the new first line. */
void lineListUp(void) {
    s32 i, j;
    u16 place, h2A;

    j = gListLines.count - 1;
    place = gListLines.place[j];
    h2A = gListLines.zeros[j];
    i = j;
    while (i > 0) {
        gListLines.place[i] = gListLines.place[i - 1];
        gListLines.zeros[i] = gListLines.zeros[i - 1];
        j = i - 1;
        i = j;
    }
    gListLines.place[0] = place;
    gListLines.zeros[0] = h2A;
    gListLines.change = 1;
    gListLines.next = 0;
}

/* All lines have to be made again. */
void lineListAllNew(void) {
    gListLines.change = 3;
    gListLines.next = 0;
}

/* What changed. */
s32 lineListChange(void) {
    return gListLines.change;
}

/* The texture of a line. */
u16 lineListPlace(s32 n) {
    return gListLines.place[n];
}

/* Always 0. */
u16 lineListZero(s32 n) {
    return gListLines.zeros[n];
}

/* Go on to the next line that has to be made; 0: that was the last one. */
s32 lineListNext(u8 *unused) {
    s32 change = gListLines.change;

    switch (change) {
    case 0:
        return 0;
    case 1:
    case 2:
        gListLines.change = 0;
        break;
    case 3:
        if (gListLines.next < gListLines.count) {
            gListLines.change = change;
        } else {
            gListLines.change = 0;
        }
        break;
    }
    lineListPlace(gListLines.next);
    gListLines.next++;
    return gListLines.change;
}

/* The same again, for the shops. */
s32 lineListNextShop(u8 *unused) {
    s32 change = gListLines.change;

    switch (change) {
    case 0:
        return 0;
    case 1:
    case 2:
        gListLines.change = 0;
        break;
    case 3:
        if (gListLines.next < gListLines.count) {
            gListLines.change = change;
        } else {
            gListLines.change = 0;
        }
        break;
    }
    lineListPlace(gListLines.next);
    gListLines.next++;
    return gListLines.change;
}

/* Copy a TIM to the VRAM. x and y, and clutX and clutY: another place than the one in the file, if they are not 0. */
void timToVram(void *file, s32 clutX, s32 clutY, s32 x, s32 y) {
    RECT r;
    Tim *tim = file;
    TimBlock *block = &tim->first;

    if (tim->flags & 8) {
        block = (TimBlock *)((u8 *)block + block->size);
        r = tim->first.place;
        if (clutX | clutY) {
            r.x = clutX;
            r.y = clutY;
        }
        LoadImage(&r, tim->first.data);
        DrawSync(0);
    }
    clutX = (s32)block; /* FAKE: decides registers */
    r = ((TimBlock *)clutX)->place;
    if (x | y) {
        r.x = x;
        r.y = y;
    }
    LoadImage(&r, ((TimBlock *)clutX)->data);
    DrawSync(0);
}

/* Empty the list of texts. */
void textQueueClear(void) {
    gTextQueue.done = 0;
    gTextQueue.count = 0;
    gTextQueueDelay = 2;
}

/* Add a text. */
void textQueueAdd(char *text, s32 h) {
    s32 i = gTextQueue.count;

    gTextQueue.texts[i] = text;
    gTextQueue.h[i] = h;
    gTextQueue.count++;
}

/* Text n is done. */
s32 textQueueIsDone(s32 n) {
    return n < gTextQueue.done;
}

/* All texts are done. */
s32 textQueueAllDone(void) {
    return gTextQueue.done >= gTextQueue.count;
}

/* Do one text (this version does nothing with it). */
s32 textQueueStep(void) {
    if (gTextQueueDelay != 0) {
        gTextQueueDelay--;
        return 0;
    }
    if (gTextQueue.done >= gTextQueue.count) {
        return 1;
    }
    gTextQueue.busy[gTextQueue.done] = 0;
    gTextQueue.done++;
    return 0;
}

/* Text n is done. */
s32 textQueueIsDone2(s32 unused1, s32 unused2, s32 n) {
    return textQueueIsDone(n) != 0;
}

/* The same as textQueueStep without the wait at the start. */
s32 textQueueStepNoWait(void) {
    if (gTextQueue.done >= gTextQueue.count) {
        return 1;
    }
    gTextQueue.busy[gTextQueue.done] = 0;
    gTextQueue.done++;
    return 0;
}

/* The same. */
s32 textQueueIsDone3(s32 unused1, s32 unused2, s32 n) {
    return textQueueIsDone(n) != 0;
}

/* The character is there: has joined and has not left. */
s32 charIsAvailable(s32 character) {
    if (character < 0x20) {
        return ((u32)gSave.recruited[0] & ~(u32)gSave.gone[0]) & (1 << character);
    }
    return ((u32)gSave.recruited[1] & ~(u32)gSave.gone[1]) & (1 << (character - 0x20));
}

/* How often element n of the grid can still be used. */
s32 gridUsesGet(s32 character, s32 n) {
    u8 both = gSave.gridUses[character * 24 + n / 2];

    if (!(n & 1)) {
        return both & 0xF;
    }
    return both >> 4;
}

/* Set that. */
void gridUsesSet(s32 character, s32 n, s32 v) {
    s32 bits;

    if (n & 1) {
        bits = v << 4;
        v = 0xF;
    } else {
        bits = v & 0xF;
        v = 0xF0;
    }
    gSave.gridUses[character * 24 + n / 2] = (gSave.gridUses[character * 24 + n / 2] & v) | bits;
}

/* Fill up the elements in the grid of a member that are used up when they are used, from those that are left.
 * It cannot work: 0xC000 and 0xC0 should be 0x3FFF, n * member is no place, and full is 10 here but the array has 4 bits for each. */
s32 gridRefill(s32 member, Element *elements) {
    s32 n = 0;
    s32 level, j, character;
    u16 *grid, *open, element;

    character = gSave.party[member];
    grid = gSave.chars[character].grid;
    open = gSave.chars[character].gridOpen;
    for (level = 0; level < 8; level++) {
        for (j = 0; j < 11; j++) {
            if ((open[level] >> j) & 1) {
                element = grid[n];
                if (!(element & 0x4000) && ((u32)elements[element & 0xC000].flags & 0x30) == 0x10) {
                    while (gSave.gridUses[n * member] < 10) {
                        if (elementTakeOne(grid[n] & 0xC0) == 0) {
                            break;
                        }
                    }
                }
                n++;
            }
        }
    }
    return 0;
}

/* Sort by number, empty places at the end. */
void listSortUp(u16 *ids, u8 *counts, s32 n) {
    s32 i, j;

    for (i = 0; i < n - 1; i++) {
        for (j = i; j < n; j++) {
            u16 first = ids[i];
            u16 second = ids[j];

            if (second < first || first == 0) {
                u8 t;

                ids[i] = second;
                ids[j] = first;
                t = counts[i];
                counts[i] = counts[j];
                counts[j] = t;
            }
        }
    }
}

/* The other way round. */
void listSortDown(u16 *ids, u8 *counts, s32 n) {
    s32 i, j;

    for (i = 0; i < n - 1; i++) {
        for (j = i; j < n; j++) {
            u16 first = ids[i];
            u16 second = ids[j];

            if (first < second || first == 0) {
                u8 t;

                ids[i] = second;
                ids[j] = first;
                t = counts[i];
                counts[i] = counts[j];
                counts[j] = t;
            }
        }
    }
}

/* Take the elements with numbers from `first` to `last` out of the inventory, sorted. Returns how many. */
s32 elementsTakeRange(u16 *ids, u8 *counts, u16 *ids2, u8 *counts2, s32 first, s32 last, s32 down) {
    s32 i, j, n;

    for (n = i = 0; i < 0xC0; i++) {
        s32 id = gSave.elements[i];

        if (id >= first && id <= last) {
            ids2[n] = id;
            counts2[n] = gSave.elementCounts[i];
            n++;
            gSave.elements[i] = 0;
            gSave.elementCounts[i] = 0;
        }
    }
    if (down) {
        listSortDown(ids2, counts2, n);
    } else {
        listSortUp(ids2, counts2, n);
    }
    for (j = i = 0; i < n; i++) {
        ids[j] = ids2[i];
        counts[j++] = counts2[i];
    }
    return j;
}

/* Sort the elements in the inventory.
 * 0: first the color of the character, then the others, then the opposite color, 1: ones that are used up first, 2: by kind. */
s32 elementsSort(s32 mode, s32 character, Element *elements) {
    s32 n = 0;
    s32 i, count, color, opposite, id;
    u16 *ids, *ids2;
    u8 *counts, *counts2;

    color = gSave.chars[character].element & 0xFC;
    switch (color) {
    case 4:
        opposite = 0x40;
        break;
    case 8:
        opposite = 0x10;
        break;
    case 0x10:
        opposite = 8;
        break;
    case 0x20:
        opposite = 0x80;
        break;
    case 0x40:
        opposite = 4;
        break;
    case 0x80:
        opposite = 0x20;
        break;
    }
    ids = memAlloc(0x180, 0, 6);
    counts = memAlloc(0xC0, 0, 6);
    for (i = 0; i < 0xC0; i++) {
        ids[i] = 0;
        counts[i] = 0;
    }
    ids2 = memAlloc(0x180, 0, 6);
    counts2 = memAlloc(0xC0, 0, 6);
    for (i = 0; i < 0xC0; i++) {
        ids2[i] = 0;
        counts2[i] = 0;
    }
    switch (mode) {
    case 0:
        for (i = 0, count = 0; i < 0xC0; i++) {
            if (gSave.elements[i] != 0) {
                id = gSave.elements[i];
                if (!(elements[id].color & color)) {
                    continue;
                }
                ids2[count] = id;
                counts2[count] = gSave.elementCounts[i];
                count++;
                gSave.elements[i] = 0;
                gSave.elementCounts[i] = 0;
            }
        }
        listSortUp(ids2, counts2, count);
        n = 0;
        for (i = 0; i < count; i++) {
            ids[n] = ids2[i];
            counts[n] = counts2[i];
            n++;
        }
        for (i = 0, count = 0; i < 0xC0; i++) {
            if (gSave.elements[i] != 0) {
                id = gSave.elements[i];
                if (!(elements[id].color & opposite)) {
                    continue;
                }
                ids2[count] = id;
                counts2[count] = gSave.elementCounts[i];
                count++;
                gSave.elements[i] = 0;
                gSave.elementCounts[i] = 0;
            }
        }
        listSortUp(gSave.elements, gSave.elementCounts, 0xC0);
        for (i = 0; i < 0xC0; i++) {
            if (gSave.elements[i] != 0) {
                ids[n] = gSave.elements[i];
                counts[n] = gSave.elementCounts[i];
                n++;
                gSave.elements[i] = 0;
                gSave.elementCounts[i] = 0;
            }
        }
        for (i = 0; i < count; i++) {
            ids[n] = ids2[i];
            counts[n] = counts2[i];
            n++;
        }
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 49, 9999, 0);
        break;
    case 1:
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 1, 48, 1);
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 49, 9999, 0);
        break;
    case 2:
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 128, 128, 0);
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 85, 107, 0);
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 49, 84, 0);
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 1, 48, 1);
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 108, 125, 1);
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 1, 9999, 0);
        break;
    }
    for (i = 0; i < 0xC0; i++) {
        gSave.elements[i] = ids[i];
        gSave.elementCounts[i] = counts[i];
    }
    memFree(ids);
    memFree(counts);
    memFree(ids2);
    memFree(counts2);
    return n;
}

/* List the elements in the inventory. kind 0: only those with bit 0x80, else all, after two empty lines. 0x4000: the character can use it. Returns the length. */
s32 elementListMake(s32 kind, s32 character, ElementUse *use, Element *elements, s16 *list) {
    s32 n = 0;
    s32 mask = 0x80;
    s32 none = -1;
    s32 i;
    u32 bit;

    for (i = 0xBF; i >= 0; i--) {
        list[i] = none;
    }
    if (kind) {
        n += 2;
        list[0] = -1;
        list[1] = -1;
    }
    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] != 0) {
            if ((use[gSave.elements[i]].icon & mask) || kind) {
                list[n] = i;
                if (character < 0x20) {
                    bit = use[gSave.elements[i]].users[0] >> character;
                } else {
                    bit = use[gSave.elements[i]].users[1] >> (character - 0x20);
                }
                if (bit & 1) {
                    list[n] = i | 0x4000;
                }
                if (elements[gSave.elements[i]].flags < 0 && elements[gSave.elements[i]].color != gSave.chars[character].element) {
                    list[n] = i;
                }
                n++;
            }
        }
    }
    return n;
}

/* Take one away; 0: there is none. */
s32 elementTakeOne(s32 id) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] == id) {
            if (gSave.elementCounts[i] != 0) {
                gSave.elementCounts[i]--;
                found = 1;
                if (gSave.elementCounts[i] == 0) {
                    gSave.elements[i] = 0;
                }
                break;
            }
        }
    }
    return found;
}

/* Add one, up to 99. */
s32 elementAddOne(s32 id) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] == id) {
            if (gSave.elementCounts[i] < 99) {
                gSave.elementCounts[i]++;
            }
            found = 1;
            break;
        }
    }
    if (!found) {
        for (i = 0; i < 0xC0; i++) {
            if (gSave.elements[i] == 0) {
                gSave.elements[i] = id;
                gSave.elementCounts[i] = 1;
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* List the elements in one level of the grid of a member, -1: empty place. Returns how many. */
s32 gridLevelList(s32 member, s32 level, s16 *list) {
    s32 n = 0;
    s32 count = 0;
    s32 none = -1;
    s32 i, j;
    u16 *open, *grid;

    open = gSave.chars[gSave.party[member]].gridOpen;
    grid = gSave.chars[gSave.party[member]].grid;
    for (j = 10; j >= 0; j--) {
        list[j] = none;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((open[i] >> j) & 1) {
                if (!(grid[n] & 0x4000) && i == level) {
                    list[j] = grid[n] & 0x3FFF;
                    count++;
                }
                n++;
            }
        }
    }
    return count;
}

/* The number in Character.grid of a place in the grid. */
s32 gridPlaceIndex(s32 member, s32 level, s32 column) {
    u8 *base = (u8 *)&gSave + member;
    u8 *grid, *open;
    u16 *element;
    s32 off = base[0x2DE4] * sizeof(Character);
    s32 n = 0;
    s32 best = n;
    s32 i = n;
    s32 j = 0;
    s32 bits;

    grid = (u8 *)gSave.chars[0].grid + off;
    open = (u8 *)gSave.chars[0].gridOpen + off;
    for (; i < 8; i++) {
        j = 0;
        bits = *(u16 *)open;
        element = (u16 *)(n * 2 + (u32)grid);
        for (; j < 11; j++) {
            if ((bits >> j) & 1) {
                if (!(*element & 0x4000) && i == level && column == j) {
                    best = n;
                }
                element += 1;
                n += 1;
            }
        }
        open += 2;
    }
    return best;
}

/* Put the lines with items below 0x20 at the end of the list. */
void listEmptyLast(s16 *list) {
    s32 n = 0;
    u16 *sorted = memAlloc(0x300, n, 6);
    s32 i;
    u16 none = 0x4000;

    for (i = 0x17F; i >= 0; i--) {
        sorted[i] = none;
    }
    n++;
    for (i = 0; i < 0x17F; i++) {
        if (list[i] != 0x4000 && gSave.items[list[i] & 0x3FFF] >= 0x20) {
            sorted[n++] = list[i];
        }
    }
    for (i = 0; i < 0x17F; i++) {
        if (list[i] != 0x4000 && gSave.items[list[i] & 0x3FFF] < 0x20) {
            sorted[n++] = list[i];
        }
    }
    for (i = 0; i < 0x180; i++) {
        list[i] = sorted[i];
    }
    memFree(sorted);
}

/* List the equipment in the inventory. kind: of equipment, side: which half of EquipmentUse.kind it is in, slot: of the character, for accessories.
 * 0x8000: the character can use it, and has no other accessory that does the same. 0x4000: empty line. */
s32 equipmentListMake(s32 kind, s32 side, s32 character, EquipmentUse *use, Equipment *equipment, s16 *list, s32 slot) {
    s32 i, j, n;
    s16 none;
    s32 mask = 0;

    switch (side) {
    case 0:
        mask = 0xF;
        break;
    case 1:
        mask = 0xF0;
        break;
    case 2:
        mask = 0xFF;
        break;
    }
    none = 0x4000;
    for (i = 0x17F; i >= 0; i--) {
        list[i] = none;
    }
    slot = gSave.chars[character].accessories[slot];
    for (i = 0, n = 0; i < 0x180; i++) {
        if (gSave.items[i] != 0 && ((kind == 2 && gSave.items[i] < 0x20) || (use[gSave.items[i]].kind & mask) == kind)) {
            list[n] = i;
            if (character < 0x20) {
                if ((use[gSave.items[i]].users[0] >> character) & 1) {
                    s32 can = -0x8000;

                    list[n] = i | can;
                }
            } else {
                u32 users = use[gSave.items[i]].users[1];

                if ((users >> (character - 0x20)) & 1) {
                    s32 can = -0x8000;

                    list[n] = i | can;
                }
            }
            if (kind == 2) {
                equipment[0].group = 0;
                if ((equipment[slot].group & equipment[gSave.items[i]].group) == 0) {
                    for (j = 0; j < 3; j++) {
                        if (equipment[gSave.chars[character].accessories[j]].group & equipment[gSave.items[i]].group) {
                            list[n] &= 0x7FFF;
                        }
                    }
                }
            }
            n++;
        }
    }
    if (kind == 2) {
        listEmptyLast(list);
    }
    return n + 1;
}

/* Take one away; 0: there is none. */
s32 equipmentTakeOne(s32 id) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 0x180; i++) {
        if (gSave.items[i] == id) {
            if (gSave.itemCounts[i] != 0) {
                gSave.itemCounts[i]--;
                found = 1;
                if (gSave.itemCounts[i] == 0) {
                    gSave.items[i] = 0;
                }
                break;
            }
        }
    }
    return found;
}

/* Add one, up to 99. */
s32 equipmentAddOne(s32 id) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 0x180; i++) {
        if (gSave.items[i] == id) {
            if (gSave.itemCounts[i] < 99) {
                gSave.itemCounts[i]++;
            }
            found = 1;
            break;
        }
    }
    if (!found) {
        for (i = 0; i < 0x180; i++) {
            if (gSave.items[i] == 0) {
                gSave.items[i] = id;
                gSave.itemCounts[i] = 1;
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Draw an arrow of a list, which moves up or down again and again. */
void listArrowDraw(s32 x, s32 y, s32 n, s32 down, void *parts) {
    s32 way = gListArrows[n].h.hi;

    switch (down) {
    case 0:
        shapeDraw((s16)x, (s16)(y - way), parts, 5, gOt + 4, 0, 0x808080);
        break;
    case 1:
        shapeDraw((s16)x, (s16)(y + way), parts, 7, gOt + 4, 0, 0x808080);
        break;
    }
    if (gListArrows[n].w > 0x40000) {
        gListArrows[n].w = 0;
    } else {
        gListArrows[n].w += gFrames * 0x3000;
    }
}

/* For developers: show the controller and light up the buttons that are held. */
void dbgPadDraw(s32 x, s32 y, void *parts) {
    s32 buttons[0xE] = { 4, 1, 0x8000, 0x2000, 0x1000, 0x4000, 0x100, 0x800, 0x20, 0x40, 0x80, 0x10, 8, 2 };
    s32 colors[0xE];
    s32 i, left;

    if (gPacket + 0x320 <= gPacketEnd && gDevKeysShown != 0) {
        for (i = 0; i < 14; i++) {
            if (PAD.held & buttons[i]) {
                colors[i] = 0x808080;
            } else {
                colors[i] = 0x303030;
            }
        }
        left = x + 0x10;
        shapeDraw((s16)left, (s16)(y + 0x20), parts, 0xA9, gOt, 0, colors[0]);
        shapeDraw((s16)left, (s16)(y + 0x20), parts, 0xAA, gOt, 0, colors[1]);
        shapeDraw((s16)left, (s16)(y + 0x40), parts, 0xA3, gOt, 0, colors[2]);
        shapeDraw((s16)left, (s16)(y + 0x40), parts, 0xA4, gOt, 0, colors[3]);
        shapeDraw((s16)left, (s16)(y + 0x40), parts, 0xA5, gOt, 0, colors[4]);
        shapeDraw((s16)left, (s16)(y + 0x40), parts, 0xA6, gOt, 0, colors[5]);
        left = x + 0x2E;
        shapeDraw((s16)left, (s16)(y + 0x50), parts, 0xA7, gOt, 0, colors[6]);
        shapeDraw((s16)(x + 0x42), (s16)(y + 0x50), parts, 0xA8, gOt, 0, colors[7]);
        left = x + 0x4C;
        shapeDraw((s16)(x + 0x74), (s16)(y + 0x34), parts, 0x7C, gOt, 0, colors[8]);
        shapeDraw((s16)(x + 0x60), (s16)(y + 0x48), parts, 0x7D, gOt, 0, colors[9]);
        shapeDraw((s16)left, (s16)(y + 0x34), parts, 0x7E, gOt, 0, colors[0xA]);
        shapeDraw((s16)(x + 0x60), (s16)(y + 0x20), parts, 0x7F, gOt, 0, colors[0xB]);
        shapeDraw((s16)(x + 0x6A), (s16)(y + 0x20), parts, 0xAB, gOt, 0, colors[0xC]);
        shapeDraw((s16)(x + 0x6A), (s16)(y + 0x20), parts, 0xAC, gOt, 0, colors[0xD]);
    }
}

INCLUDE_ASM("asm/ov_field/nonmatchings/menu_lists", fieldDrawLitGT3);

INCLUDE_ASM("asm/ov_field/nonmatchings/menu_lists", fieldDrawLitGT4);

/* Draw a character of the field. */
void fieldActorDraw(Actor *actor, u32 *ot) {
    VECTOR pos;
    SVECTOR lightPos;
    s32 i, n;
    u8 flags;

    gVertsOut = gVertsDrawn = gVertBuffer;
    gDepthsOut = gDepthsDrawn = gDepthBuffer;
    if (!(actor->flags & 1)) {
        actorGetPointPos(actor, 9, &pos);
        lightPos.vx = pos.vx;
        lightPos.vy = pos.vy;
        lightPos.vz = pos.vz;
        lightsApply(&lightPos, 0);
        if (actor->flags & 0x160) {
            actorSkin(actor, gVertsOut, gDepthsOut);
        } else {
            n = actorFileCountMeshes(actor->model);
            for (i = 0, flags = 0; i < n; i++) {
                flags |= actor->colors[i].cd;
            }
            if (flags & 0x60) {
                actorSkin(actor, gVertsOut, gDepthsOut);
            } else {
                actorTransformVerts(actor, &gVertsOut);
            }
        }
        gte_SetRotMatrix(gActorCamera);
        gte_SetTransMatrix(gActorCamera);
        fieldModelDraw(actor, ot);
    }
}

/* Draw the parts of a model: groups of triangles (0x24) and quadrangles (0x2C), with a function for each kind. */
void fieldModelDraw(Actor *actor, u32 *ot) {
    s32 i, n, kind, data, count;
    CVECTOR color;
    s32 *list;

    for (i = *actor->model->meshes - 1; i >= 0; i--) {
        actorMeshPrims(actor, i, &list);
        n = *list++;
        color = actor->colors[i];
        gModelColor.r = (actor->color.r * color.r) / 128;
        gModelColor.g = (actor->color.g * color.g) / 128;
        gModelColor.b = (actor->color.b * color.b) / 128;
        gModelWaterColor.r = (actor->waterColor.r * color.r) / 128;
        gModelWaterColor.g = (actor->waterColor.g * color.g) / 128;
        gModelWaterColor.b = (actor->waterColor.b * color.b) / 128;
        gModelColor.cd = gModelWaterColor.cd = (color.cd | actor->flags) & 2;
        if (actor->flags & 2) {
            gModelTPage = actor->tpage;
        } else {
            gModelTPage = (actor->tpage & 0xFF9F) | ((color.cd & 0xC) << 3);
        }
        if (!(color.cd & 1)) {
            do {
                kind = *list++;
                data = *list++;
                count = kind >> 16;
                kind &= 0xFFFF;
                gModelColor.cd = (color.cd | actor->flags) & 2;
                switch (kind) {
                case 0x24:
                    if ((actor->flags & 0x160) || (color.cd & 0x60)) {
                        gModelColor.cd = color.cd;
                        actorDrawFT3(actor, (void *)data, count, ot);
                    } else if (gPacket + count * 32 < gPacketEnd) {
                        if (color.cd & 0x10) {
                            fieldModelDrawFT3Far(actor, (void *)data, count, ot);
                        } else {
                            fieldModelDrawFT3(actor, (void *)data, count, ot);
                        }
                    }
                    break;
                case 0x2C:
                    if ((actor->flags & 0x160) || (color.cd & 0x60)) {
                        gModelColor.cd = color.cd;
                        actorDrawFT4(actor, (void *)data, count, ot);
                    } else if (gPacket + count * 40 < gPacketEnd) {
                        if (color.cd & 0x10) {
                            fieldModelDrawFT4Far(actor, (void *)data, count, ot);
                        } else {
                            fieldModelDrawFT4(actor, (void *)data, count, ot);
                        }
                    }
                    break;
                }
            } while (--n != 0);
        }
    }
}

INCLUDE_ASM("asm/ov_field/nonmatchings/menu_lists", fieldModelDrawFT3);

INCLUDE_ASM("asm/ov_field/nonmatchings/menu_lists", fieldModelDrawFT3Far);

INCLUDE_ASM("asm/ov_field/nonmatchings/menu_lists", fieldModelDrawFT4);

INCLUDE_ASM("asm/ov_field/nonmatchings/menu_lists", fieldModelDrawFT4Far);
