#include "shop.h"
#include "ov_shop/shop_parts.h"

/* The trader. */

/* FAKE: loads the pointer before the index */
#define TRADE(i) ({ Trade *t = gTraderTable; t + (i); })

/* Show the picture that is ready; run at each VSync. */
void traderShowPicture(void) {
    s32 field;

    if (gShopUploading != 0 || DrawSync(1) != 0) {
        gTraderPictureReady = 0;
        return;
    }
    do {
        field = GetODE();
    } while (gTraderPictureField == field);
    gTraderPictureField = field;
    PutDispEnv(&gTraderBuffer->disp);
    PutDrawEnv(&gTraderBuffer->draw);
    if (gTraderPictureReady != 0) {
        DrawOTag(&gTraderBuffer->ot[0xFF]);
        gTraderDrawStart = VSync(1);
        gTraderPictureReady = 0;
        return;
    }
    if (gTraderBuffer == &gDrawBuffers[0]) {
        DrawOTag(&gDrawBuffers[1].ot[0xFF]);
    } else {
        DrawOTag(&gDrawBuffers[0].ot[0xFF]);
    }
    gTraderDrawStart = VSync(1);
}

/* Drawing is done: measure the time it took. */
void traderDrawDone(void) {
    gTraderDrawTime = VSync(1) - gTraderDrawStart;
}

/* The trader's main loop. */
void traderLoop(s32 mode) {
    s32 unused[2]; /* FAKE: unused stack slot */
    static const MATRIX m0 = { { { 0x1000, 0, 0 }, { 0, 0x1000, 0 }, { 0, 0, 0x1000 } }, { 0, 0x1F4, 0x200 } }; /* own copy: this was a separate source file */
    MATRIX matrix = m0;

    void (*cb)(void);
    s32 n = 0;
    s32 k = 0;
    s32 old, i;

    fileSetDirectory(9);
    gTraderTexts = memAlloc(fileSize(0xB), 0, 6);
    fileLoad(0xB, gTraderTexts, 0);
    filesWait(0);
    cb = traderShowPicture;
    gTraderNeedleLine = 0;
    shopLoadPalette();
    ClearOTagR(gDrawBuffers[0].ot, 0x1008);
    ClearOTagR(gDrawBuffers[1].ot, 0x1008);
    gTraderBuffer = &gDrawBuffers[0];
    DrawSync(0);
    gShopUploading = 0;
    old = (s32)DrawSyncCallback(traderDrawDone);
    VSync(0);
    gTraderPictureField = GetODE() == 0;
    vblankCallAdd((s32 *)&cb);
    while (1) {
        if (n >= 3) {
            SetDispMask(1);
        }
        i = n & 1;
        gTraderBuffer = &gDrawBuffers[i];
        ClearOTagR(gTraderBuffer->ot, 0x100);
        packetBufferUse(i);
        gOt = gTraderBuffer->ot;
        gOtFront = gTraderBuffer->ot;
        dbgSetOt(gTraderBuffer->ot + 2);
        cameraUse(&matrix);
        frameUpdate();
        shopDrawBackground(gOt + 0xFF);
        if (k != 6) {
            shopDrawOrnament(0x48, 0x187, 0x1000, gOt + 9);
            shopDrawOrnament(0xD9, -0x10, 0xCCC, gOt + 9);
        }
        if (traderFrame(0) != 0) {
            break;
        }
        dbgPadDraw(gDrawBuffers[0].draw.clip.x, gDrawBuffers[0].draw.clip.y, gShopWindowParts[0]);
        dbgTextReset();
        gTraderPictureReady = 1;
        while (gTraderPictureReady != 0) {
        }
        VSync(1);
        n++;
    }
    DrawSync(0);
    vblankCallRemove((s32 *)&cb);
    DrawSyncCallback((void *)old);
    DrawSync(0);
    ResetGraph(1);
    packetBuffersFree();
}

/* Load the tables of the trader. */
void traderLoadTables(s32 mode) {
    void *elements, *uses, *trades;

    gTraderItemList = memAlloc(0x180, 0, 6);
    gTraderElementList = memAlloc(0x180, 0, 6);
    gTraderGiven = memAlloc(0xC0, 0, 6);
    fileSetDirectory(9);
    elements = memAlloc(fileSize(6), 0, 6);
    gTraderElements = elements;
    fileLoad(6, elements, 0);
    uses = memAlloc(fileSize(7), 0, 6);
    gTraderElementUses = uses;
    fileLoad(7, uses, 0);
    trades = memAlloc(fileSize(0xC2), 0, 6);
    gTraderTables = trades;
    fileLoad(0xC2, trades, 0);
    filesWait(0);
    gTraderPage = 0;
    gTraderAsksSure = 0;
    gTraderListTop = 0;
    gTraderTable = gTraderTables + gShopNumber * 0x10;
}

/* As shopCountInGrid. */
s32 traderCountInGrid(s32 character, s32 item, Element *tab) {
    s32 k = 0;
    s32 n = 0;
    s32 i, j, v;
    u16 *mask = gSave.chars[character].gridOpen;
    u16 *list = gSave.chars[character].grid;

    if (item == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((mask[i] >> j) & 1) {
                v = list[k];
                if (!(v & 0x4000)) {
                    v &= 0x3FFF;
                    if (v == item) {
                        if ((tab[v].flags & 0x30) == 0x10) {
                            n += gridUsesGet(character, k);
                        } else {
                            n++;
                        }
                    }
                }
                k++;
            }
        }
    }
    return n;
}

/* As shopCountUsed; not used. */
s32 traderCountUsed(s32 item, Element *elements) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 0x2C; i++) {
        if (charIsAvailable(i) != 0) {
            n += traderCountInGrid(i, item, elements);
        }
    }
    return n;
}

/* How many of an element are not in use. */
s32 traderCountFree(s32 id) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] == id) {
            r = gSave.elementCounts[i];
        }
    }
    return r;
}

/* How many of an item there are. */
s32 traderCountItem(s32 id) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0x180; i++) {
        if (gSave.items[i] == id) {
            r = gSave.itemCounts[i];
        }
    }
    return r;
}

/* The element the cursor is on, 0: none. */
s32 traderChosenElement(void) {
    s32 v = gTraderElementList[gTraderListTop + gTraderLine];

    if (v == -1) {
        v = 0;
    }
    return v;
}

/* The item chosen, 0: none. */
s32 traderChosenItem(void) {
    s32 v = gTraderItemList[gTraderItem];

    if (v == -1) {
        v = 0;
    }
    return v;
}

/* Element n of the list, 0: none. */
s32 traderListElement(s32 i) {
    s32 v = gTraderElementList[i];

    if (v == -1) {
        v = 0;
    }
    return v;
}

/* Price of n of the chosen element; not used. */
s32 traderPrice(s32 n) {
    return gTraderElementUses[traderChosenElement()].price * n;
}

/* As shopFillUsed; not used. */
void traderFillUsed(s32 item, Element *element) {
    s32 i, *usedBy;

    i = 0;
    usedBy = gTraderUsedBy;
    do {
        *usedBy++ = traderCountInGrid(i, item, element);
        i++;
    } while (i < 0x2C);
}

/* Number of a color (Element.color), 1 to 6, 0: none. */
s32 traderColorNumber(u8 color) {
    s32 r = 0;
    s32 i;

    for (i = 2; i < 8; i++) {
        if ((color >> i) & 1)
            r = i - 1;
    }
    return r;
}

/* As shopSumUsed; not used. */
s32 traderSumUsed(void) {
    s32 i, sum, *usedBy;

    sum = 0;
    i = 0;
    usedBy = gTraderUsedBy;
    do {
        if (charIsAvailable(i) != 0) {
            sum += *usedBy;
        }
        i++;
        usedBy++;
    } while (i < 0x2C);
    gTraderUsedCount = sum;
    return sum;
}

/* Take away the elements given. */
void traderTakeElements(u8 *counts) {
    s32 i, j, h;

    for (i = 0; i < 0xC0; i++) {
        h = traderListElement(i);
        if (h != 0) {
            for (j = 0; j < counts[i]; j++)
                elementTakeOne(h);
        }
    }
}

/* Make the list of what this trader has. */
void traderMakeItemList(Trade *trades, s16 *list) {
    s32 i, nothing;

    gTraderListLength = 0;
    nothing = -1;
    for (i = 0xBF; i >= 0; i--)
        list[i] = nothing;
    for (i = 0; i < 0x10; i++) {
        if (trades->item == 0)
            return;
        if (trades->levels != 0) {
            u16 n = gTraderListLength;

            *list = trades->item;
            gTraderListLength = n + 1;
        }
        list++;
        trades++;
    }
}

/* Make the list of the elements that can be given. */
void traderMakeElementList(s16 *list) {
    s32 i, nothing;

    gTraderListLength = 0;
    nothing = -1;
    for (i = 0xBF; i >= 0; i--)
        list[i] = nothing;
    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] != 0) {
            s32 v = gSave.elements[i];

            if (!(gTraderElementUses[v].heals & 0x20)) {
                list[gTraderListLength] = v;
                gTraderListLength++;
            }
        }
    }
    if (gTraderListLength < 0xB)
        gTraderListLength = 0xB;
}

/* No elements given. */
void traderClearGiven(u8 *counts) {
    s32 i = 0xBF;
    u8 *given = counts + i;

    do {
        *given = 0;
        i--;
        given--;
    } while (i >= 0);
}

/* Sum of the levels of the elements given. */
s32 traderSumLevels(u8 *counts) {
    s32 sum = 0;
    s32 i, item;

    for (i = 0; i < 0xC0; i++) {
        item = traderListElement(i);
        if (item != 0 && counts[i] != 0) {
            sum += gTraderElements[item].level * counts[i];
        }
    }
    return sum;
}

/* Draw sign 10 and a number of two digits. */
void traderDrawTimes(s32 x, s32 y, s32 n, s32 col) {
    s32 tens, ones;

    tens = n / 10;
    ones = n - tens * 10;
    shopDrawPart(x, y, gShopDigits, 10, gOt + 5, 0, col);
    if (tens != 0) {
        shopDrawPart(x + 8, y, gShopDigits, tens + 11, gOt + 5, 0, col);
    }
    shopDrawPart(x + 0x10, y, gShopDigits, ones + 11, gOt + 5, 0, col);
}

/* Draw sign 2 and a number of two digits. */
void traderDrawNumber(s32 x, s32 y, s32 n, s32 col) {
    s32 tens, ones;

    tens = n / 10;
    ones = n - tens * 10;
    shopDrawPart(x, y, gShopDigits, 2, gOt + 5, 0, col);
    if (tens != 0) {
        shopDrawPart(x + 8, y, gShopDigits, tens + 11, gOt + 5, 0, col);
    }
    shopDrawPart(x + 0x10, y, gShopDigits, ones + 11, gOt + 5, 0, col);
}

/* The window about the chosen item: how many there are, what the trader wants for it, what it is. */
void traderDrawInfo(void) {
    u8 num[0x10];
    u8 num2[8];
    s32 infoX, infoY, levelsX, levelsY, r, k;
    u8 *label;
    Trade *trade;

    infoX = 0x12C;
    infoY = 0x46;
    levelsX = 0x146;
    levelsY = 0xC8;
    shopDrawPart(0x12C, 0x46, gShopWindowParts[0], 0x85, gOt + 5, 0, 0x808080);
    shopDrawPart(0x146, 0xC8, gShopWindowParts[0], 0x91, gOt + 5, 0, 0x808080);
    shopDrawText(shopMessage(gMenuTexts, 0x88), 0x134, 0xA6, 0x808080);
    formatText(num, "%9d", traderCountItem(traderChosenItem()));
    shopDrawFontDigits(0x17C, 0xA7, num, gOt + 5, 0x808080);
    trade = gTraderTable;
    trade += gTraderItem;
    r = traderColorNumber(trade->color);
    if (r != 0) {
        shopDrawText(shopMessage(gMenuTexts, r + 0xAA), 0x14E, 0xD2, 0x808080);
        label = shopMessage(gMenuTexts, 0x89);
        shopDrawText(label, shopTextWidth(shopMessage(gMenuTexts, r + 0xAA)) + 0x14E, 0xD2, 0x808080);
    } else {
        shopDrawText(shopMessage(gMenuTexts, 0x8A), 0x14E, 0xD2, 0x808080);
    }
    shopDrawText(shopMessage(gMenuTexts, 0x8B), levelsX + 0x30, levelsY + 0x1C, 0x808080);
    trade = gTraderTable;
    trade += gTraderItem;
    formatText(num2, gFormatTraderCount, trade->levels);
    shopDrawFontDigits(levelsX, levelsY + 0x1C, num2, gOt + 5, 0x808080);
    k = traderChosenItem() * 3;
    shopDrawName(shopMessage(gTraderTexts, k), infoX + 8, infoY + 0x18, 0x808080);
    shopDrawName(shopMessage(gTraderTexts, k + 1), infoX + 8, infoY + 0x28, 0x808080);
    shopDrawName(shopMessage(gTraderTexts, k + 2), infoX + 8, infoY + 0x38, 0x808080);
}

/* The list of elements to give; those of a wrong color are dark. It does not return a value though declared so. */
s32 traderDrawElements(s32 sel, s32 unusedArg) {
    u8 unused[0x18]; /* FAKE: unused stack slot */
    u8 buf[0x20];
    u8 text[0x38];
    s32 i, lineY, j, k, y, t, id, col;
    u16 x = 0xA;
    u16 nameX = 0x5A;
    u16 top = 0x20;

    shopDrawPart(x, 0x20, gShopWindowParts[0], 0x93, gOt + 5, 0, 0x808080);
    if (gTraderListTop + 0xB < gTraderListLength) {
        listArrowDraw(0x128, 0x133, 0, 1, gShopWindowParts[7]);
    }
    if (gTraderListTop > 0) {
        listArrowDraw(0x128, 0x32, 1, 0, gShopWindowParts[7]);
    }
    for (i = 0; i < 0xB; i++) {
        y = top + i * 0x18;
        lineY = i * 0x18 + 0xF;
        t = y + 0x18;
        k = 0;
        if (gTraderListTop + i >= gTraderListLength) {
            break;
        }
        id = traderListElement(gTraderListTop + i);
        if (id > 0) {
            if (TRADE(gTraderItem)[0].color == 0 || (TRADE(gTraderItem)[0].color & gTraderElements[id].color)) {
                col = 0x808080;
            } else {
                col = 0x404040;
            }
            shopDrawPart(x + 0x1E, t, gShopWindowParts[0], 0x92, gOt + 5, 0, col);
            formatText(buf, gFormatTraderNumber, gTraderElements[id].level);
            shopDrawSmallDigits(x + 0x2E, t, buf, col, gOt + 5);
            traderDrawTimes(nameX + 0x9C, t, traderCountFree(id) - gTraderGiven[gTraderListTop + i], col);
            if (gTraderGiven[gTraderListTop + i] != 0) {
                traderDrawNumber(nameX + 0xB4, t, gTraderGiven[gTraderListTop + i], 0x7A6AA5);
            }
            shopDrawName(shopArchiveText(4, id), nameX + (0x80 - shopNameWidth(shopArchiveText(4, id))) / 2, t, col);
            for (j = 2; j < 8; j++) {
                if ((gTraderElements[id].color >> j) & 1) {
                    k = j - 2;
                }
            }
            shopDrawPart(x + 0x36, top + lineY + 4, gShopWindowParts[k + 1], 3, gOt + 5, 0, col);
        }
    }
    if (gTraderNamesDrawn < 0xB) {
        lineListChange();
        lineListChange();
        text[0] = 0;
        if (lineListNextShop(text) == 0) {
            gTraderNamesDrawn = 0xB;
        } else {
            gTraderNamesDrawn = gTraderNamesDrawn + 1;
        }
    }
}

const u8 gFormatTraderCount[] = "%5d";

const u8 gFormatTraderNumber[] = "%d";

const u8 gTimesSign[4] = ":\0\xAD\xD9";

/* The list of items and what they cost. It does not return a value though declared so. */
s32 traderDrawItems(s32 sel, s32 unused) {
    u8 num[0x10];
    u8 buf[0x38];
    u8 text[0x70];
    s32 x;
    s32 top = 0x20;
    s32 y, t, i, id, r, w, col;
    s16 k;

    x = 0x14;
    k = x + 0x20;
    shopDrawPart(x, 0x20, gShopWindowParts[0], 0x90, gOt + 5, 0, 0x808080);
    shopDrawText(shopMessage(gMenuTexts, 0x87), 0x24, 0x2C, 0x808080);
    i = 0;
    col = 0x808080;
    for (; i < 0x10; i++) {
        y = top + i * 0x12;
        t = y + 0x24;
        if (i >= gTraderListLength) {
            break;
        }
        id = gTraderItemList[i];
        if (id == -1) {
            id = 0;
        }
        strcpy(buf, shopArchiveText(0, id) + 1);
        w = shopNameWidth(buf) - 0x5C;
        shopDrawName(buf, k - w, t, 0x808080);
        shopDrawText(gTimesSign, x + 0x7C, t, 0x808080);
        r = traderColorNumber(TRADE(i)[0].color);
        if (r != 0) {
            shopDrawPart(x + 0x80, t, gShopWindowParts[0], 0x5A, gOt + 5, 0, gTraderColors[r - 1]);
        }
        formatText(num, gFormatTraderNumber, TRADE(i)[0].levels);
        shopDrawFontDigits(x + 0x90, t, num, gOt + 5, col);
    }
    if (gTraderNamesDrawn < 0x10) {
        text[0] = 0;
        if (lineListNextShop(text) == 0) {
            gTraderNamesDrawn = 0x10;
        } else {
            gTraderNamesDrawn = gTraderNamesDrawn + 1;
        }
    } else if (gTraderNamesDrawn < 0x13) {
        gTraderNamesDrawn = gTraderNamesDrawn + 1;
    }
}

/* Giving elements: 0: choose them until their levels are enough, 1: sure? */
void traderGive(void) {
    u8 buf[8];
    s32 n, id, v;
    u8 *traderGiven;
    s32 x = 0x14;
    s32 y = 0x20;

    traderDrawElements(gTraderLine, 0);
    traderDrawInfo();
    n = traderSumLevels(gTraderGiven);
    if (n < TRADE(gTraderItem)[0].levels) {
        shopDrawText(shopMessage(gMenuTexts, 0x8C), 0x53, 0x14E, 0x808080);
        formatText(buf, gFormatTraderCount, TRADE(gTraderItem)[0].levels - n);
        shopDrawFontDigits(0x26, 0x14E, buf, gOt + 5, 0x808080);
    } else {
        shopDrawText(shopMessage(gMenuTexts, 0x8D), 0x26, 0x14E, 0x808080);
    }
    switch (gTraderAsksSure) {
    case 0:
        shopDrawCursor(x, y + gTraderLine * 24 + 0x18, 1, gOt + 4);
        shopDrawText(shopMessage(gMenuTexts, 0xA), gTraderMessageX, gTraderMessageY, 0x808080);
        if ((PAD.repeat & PAD_UP) && gTraderNamesDrawn >= 0xB) {
            shopSound(1);
            gTraderNamesDrawn = 0xB;
            if (--gTraderLine < 0) {
                if (--gTraderListTop >= 0) {
                    gTraderNamesDrawn = 0;
                    lineListUp();
                } else {
                    gTraderListTop = 0;
                }
                gTraderLine = 0;
            }
        }
        if ((PAD.repeat & PAD_DOWN) && gTraderNamesDrawn >= 0xB) {
            shopSound(1);
            gTraderNamesDrawn = 0xB;
            if (++gTraderLine >= 0xB) {
                gTraderListTop++;
                v = gTraderListLength - 0xB;
                if (gTraderListTop <= v) {
                    gTraderNamesDrawn = 0;
                    lineListDown();
                } else {
                    gTraderListTop = v;
                }
                gTraderLine = 0xA;
            } else if (traderChosenElement() == 0) {
                gTraderLine--;
            }
        }
        if ((PAD.repeat & PAD_OK) && gTraderNamesDrawn >= 0xB) {
            shopSound(8);
            if (TRADE(gTraderItem)[0].color == 0 || (TRADE(gTraderItem)[0].color & gTraderElements[traderChosenElement()].color)) {
                if (n < TRADE(gTraderItem)[0].levels) {
                    id = traderCountFree(traderChosenElement());
                    traderGiven = &gTraderGiven[gTraderListTop + gTraderLine];
                    if (id != *traderGiven) {
                        (*traderGiven)++;
                    }
                    if (traderSumLevels(gTraderGiven) >= TRADE(gTraderItem)[0].levels) {
                        gTraderFrames = 0;
                        gTraderAsksSure = 1;
                        gTraderAnswerNo = 0;
                    }
                }
            }
        }
        if (PAD.pressed & PAD_CANCEL) {
            shopSound(6);
            traderMakeItemList(gTraderTable, gTraderItemList);
            lineListStart(0x20, 0x10);
            lineListAllNew();
            gTraderNamesDrawn = 0;
            gTraderPage = 1;
        }
        break;
    case 1:
        gTraderFrames++;
        shopDrawCursor(gTraderMessageX, gTraderMessageY + ({ s32 t = gTraderAnswerNo * 16; t + 0x16; }) /* FAKE: load order */, 1, gOt + 4);
        shopDrawText(shopMessage(gMenuTexts, 0xB), gTraderMessageX, gTraderMessageY, 0x808080);
        if (PAD.repeat & (PAD_UP | PAD_DOWN)) {
            shopSound(1);
            gTraderAnswerNo = (gTraderAnswerNo + 1) & 1;
        }
        if ((PAD.pressed & PAD_OK) && gTraderFrames >= 0x1F) {
            if (gTraderAnswerNo == 0) {
                traderTakeElements(gTraderGiven);
                equipmentAddOne(traderChosenItem());
                shopSound(0x1B);
            } else {
                shopSound(8);
            }
            traderClearGiven(gTraderGiven);
            gTraderAsksSure = 0;
        }
        if (PAD.pressed & PAD_CANCEL) {
            traderClearGiven(gTraderGiven);
            shopSound(6);
            gTraderAsksSure = 0;
        }
        break;
    }
}

/* Choosing an item. */
void traderChoose(void) {
    traderDrawItems(gTraderItem, 0);
    traderDrawInfo();
    shopDrawText(shopMessage(gMenuTexts, 9), gTraderMessageX, gTraderMessageY, 0x808080);
    shopDrawCursor(0x1E, gTraderItem * 18 + 0x46, 1, gOt + 4);
    if ((PAD.repeat & PAD_UP) && gTraderNamesDrawn >= 0x10) {
        gTraderItem--;
        if (gTraderItem < 0) {
            gTraderItem = 0;
        }
        gTraderNamesDrawn = 0x10;
        shopSound(1);
    }
    if ((PAD.repeat & PAD_DOWN) && gTraderNamesDrawn >= 0x10) {
        gTraderItem++;
        if (gTraderListLength - 1 < gTraderItem) {
            gTraderItem = gTraderListLength - 1;
        }
        gTraderNamesDrawn = 0x10;
        shopSound(1);
    }
    if ((PAD.pressed & PAD_OK) && gTraderNamesDrawn >= 0x10) {
        shopSound(8);
        traderMakeElementList(gTraderElementList);
        lineListStart(0x20, 0xB);
        lineListAllNew();
        gTraderPage = 2;
        gTraderAsksSure = 0;
        gTraderNamesDrawn = 0;
        gTraderListTop = 0;
        traderClearGiven(gTraderGiven);
    }
    if (PAD.pressed & PAD_CANCEL) {
        gTraderPage = 0;
        shopSound(6);
    }
}

/* One frame of the trader; 1: leave. */
s32 traderFrame(s32 unused) {
    u8 *question;

    switch (gTraderPage) {
    case 2:
        traderGive();
        break;
    case 1:
        traderChoose();
        break;
    case 0:
        shopDrawPart(0x114, 0x84, gShopWindowParts[0], 0x77, gOt + 5, 0, 0x808080);
        question = shopMessage(gMenuTexts, 0x99);
        shopDrawText(question, (0xB8 - shopTextWidth(shopMessage(gMenuTexts, 0x92))) / 2 + 0x114, 0x92, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 8), gTraderMessageX, gTraderMessageY, 0x808080);
        if (PAD.pressed & PAD_OK) {
            shopSound(8);
            traderMakeItemList(gTraderTable, gTraderItemList);
            lineListStart(0x20, 0x10);
            lineListAllNew();
            gTraderNamesDrawn = 0;
            gTraderPage = 1;
            gTraderItem = 0;
        }
        if (PAD.pressed & PAD_CANCEL) {
            shopSound(6);
            memFree(gTraderTexts);
            memFree(gTraderGiven);
            memFree(gTraderItemList);
            memFree(gTraderElementList);
            memFree(gTraderElements);
            memFree(gTraderElementUses);
            memFree(gTraderTables);
            return 1;
        }
        break;
    }
    shopDrawColumn(gTraderNeedleLine, gOt + 6, 4);
    return 0;
}
