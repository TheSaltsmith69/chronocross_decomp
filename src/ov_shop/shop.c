#include "shop.h"
#include "ov_shop/shop_parts.h"

/* The shop for elements, and the main functions of all three shops. */

/* The element shop: set up the frame buffers, find the resources and run it. */
void shopMain(s32 mode) {
    Resource *res;
    DRAWENV *draw;

    gShopNumber = mode;
    gPauseAllowed = 0;
    SetDefDrawEnv(&gDrawBuffers[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&gDrawBuffers[0].disp, 0, 0, 0x200, 0x1C0);
    draw = &gDrawBuffers[1].draw;
    SetDefDrawEnv(draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&gDrawBuffers[1].disp, 0, 0, 0x200, 0x1C0);
    gDrawBuffers[1].disp.screen.w = gDrawBuffers[0].disp.screen.w = 0x100;
    gDrawBuffers[1].disp.screen.h = gDrawBuffers[0].disp.screen.h = 0xD8;
    gDrawBuffers[1].disp.screen.y = gDrawBuffers[0].disp.screen.y = 0xA;
    gDrawBuffers[1].disp.screen.x = gDrawBuffers[0].disp.screen.x = 0;
    SetGeomOffset(0x140, 0xF0);
    SetGeomScreen(0x200);
    gDrawBuffers[0].draw.isbg = gDrawBuffers[1].draw.isbg = 0;
    gDrawBuffers[0].draw.dfe = gDrawBuffers[1].draw.dfe = 0;
    gDrawBuffers[0].draw.r0 = 0x48;
    gDrawBuffers[0].draw.g0 = 0x40;
    gDrawBuffers[0].draw.b0 = 0x38;
    draw->r0 = 0x48;
    draw->g0 = 0x40;
    draw->b0 = 0x38;
    packetBuffersMake(0xBB80, 0);
    res = 0;
    while ((res = resourceFindNext(res, 0xE, 0x6F636564)) != 0) { /* "deco" */
        gShopOrnament = resourceData(res);
    }
    while ((res = resourceFindNext(res, 0xE, 0x69726168)) != 0) { /* "hari" */
        gShopNeedle = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6E69616D)) != 0) { /* "main" */
        gShopWindowParts[0] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x65657267)) != 0) { /* "gree" */
        gShopWindowParts[1] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x74696877)) != 0) { /* "whit" */
        gShopWindowParts[2] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6F72756B)) != 0) { /* "kuro" */
        gShopWindowParts[3] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x646572)) != 0) { /* "red" */
        gShopWindowParts[4] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6C6C6579)) != 0) { /* "yell" */
        gShopWindowParts[5] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x65756C62)) != 0) { /* "blue" */
        gShopWindowParts[6] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6C6C6F72)) != 0) { /* "roll" */
        gShopWindowParts[7] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x696A7573)) != 0) { /* "suji" */
        gShopDigits = resourceData(res);
    }
    while ((res = resourceFindNext(res, 7, 0x6A696167)) != 0) { /* "gaij" */
        gShopExtraLetters = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6F667375)) != 0) { /* "usfo" */
        gMenuFont = resourceData(res);
    }
    gMenuTexts = resourceData(resourceFind(7, 0x7373656D)); /* "mess" */
    shopLoadTables(mode);
    shopLoop(mode);
    gPauseAllowed = 1;
}

/* The trader, as shopMain. */
void traderMain(s32 mode) {
    Resource *res;
    DRAWENV *draw;

    gShopNumber = mode;
    gPauseAllowed = 0;
    SetDefDrawEnv(&gDrawBuffers[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&gDrawBuffers[0].disp, 0, 0, 0x200, 0x1C0);
    draw = &gDrawBuffers[1].draw;
    SetDefDrawEnv(draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&gDrawBuffers[1].disp, 0, 0, 0x200, 0x1C0);
    gDrawBuffers[1].disp.screen.w = gDrawBuffers[0].disp.screen.w = 0x100;
    gDrawBuffers[1].disp.screen.h = gDrawBuffers[0].disp.screen.h = 0xD8;
    gDrawBuffers[1].disp.screen.y = gDrawBuffers[0].disp.screen.y = 0xA;
    gDrawBuffers[1].disp.screen.x = gDrawBuffers[0].disp.screen.x = 0;
    SetGeomOffset(0x140, 0xF0);
    SetGeomScreen(0x200);
    gDrawBuffers[0].draw.isbg = gDrawBuffers[1].draw.isbg = 0;
    gDrawBuffers[0].draw.dfe = gDrawBuffers[1].draw.dfe = 0;
    gDrawBuffers[0].draw.r0 = 0x48;
    gDrawBuffers[0].draw.g0 = 0x40;
    gDrawBuffers[0].draw.b0 = 0x38;
    draw->r0 = 0x48;
    draw->g0 = 0x40;
    draw->b0 = 0x38;
    packetBuffersMake(0xBB80, 0);
    res = 0;
    while ((res = resourceFindNext(res, 0xE, 0x6F636564)) != 0) { /* "deco" */
        gShopOrnament = resourceData(res);
    }
    while ((res = resourceFindNext(res, 0xE, 0x69726168)) != 0) { /* "hari" */
        gShopNeedle = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6E69616D)) != 0) { /* "main" */
        gShopWindowParts[0] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x65657267)) != 0) { /* "gree" */
        gShopWindowParts[1] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x74696877)) != 0) { /* "whit" */
        gShopWindowParts[2] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6F72756B)) != 0) { /* "kuro" */
        gShopWindowParts[3] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x646572)) != 0) { /* "red" */
        gShopWindowParts[4] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6C6C6579)) != 0) { /* "yell" */
        gShopWindowParts[5] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x65756C62)) != 0) { /* "blue" */
        gShopWindowParts[6] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6C6C6F72)) != 0) { /* "roll" */
        gShopWindowParts[7] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x696A7573)) != 0) { /* "suji" */
        gShopDigits = resourceData(res);
    }
    while ((res = resourceFindNext(res, 7, 0x6A696167)) != 0) { /* "gaij" */
        gShopExtraLetters = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6F667375)) != 0) { /* "usfo" */
        gMenuFont = resourceData(res);
    }
    gMenuTexts = resourceData(resourceFind(7, 0x7373656D)); /* "mess" */
    traderLoadTables(mode);
    traderLoop(mode);
    gPauseAllowed = 1;
}

/* The smith, as shopMain. */
void smithMain(s32 mode) {
    Resource *res;
    DRAWENV *draw;

    gShopNumber = mode;
    gPauseAllowed = 0;
    SetDefDrawEnv(&gDrawBuffers[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&gDrawBuffers[0].disp, 0, 0, 0x200, 0x1C0);
    draw = &gDrawBuffers[1].draw;
    SetDefDrawEnv(draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&gDrawBuffers[1].disp, 0, 0, 0x200, 0x1C0);
    gDrawBuffers[1].disp.screen.w = gDrawBuffers[0].disp.screen.w = 0x100;
    gDrawBuffers[1].disp.screen.h = gDrawBuffers[0].disp.screen.h = 0xD8;
    gDrawBuffers[1].disp.screen.y = gDrawBuffers[0].disp.screen.y = 0xA;
    gDrawBuffers[1].disp.screen.x = gDrawBuffers[0].disp.screen.x = 0;
    SetGeomOffset(0x140, 0xF0);
    SetGeomScreen(0x200);
    gDrawBuffers[0].draw.isbg = gDrawBuffers[1].draw.isbg = 0;
    gDrawBuffers[0].draw.dfe = gDrawBuffers[1].draw.dfe = 0;
    gDrawBuffers[0].draw.r0 = 0x48;
    gDrawBuffers[0].draw.g0 = 0x40;
    gDrawBuffers[0].draw.b0 = 0x38;
    draw->r0 = 0x48;
    draw->g0 = 0x40;
    draw->b0 = 0x38;
    packetBuffersMake(0xBB80, 0);
    res = 0;
    while ((res = resourceFindNext(res, 0xE, 0x6F636564)) != 0) { /* "deco" */
        gShopOrnament = resourceData(res);
    }
    while ((res = resourceFindNext(res, 0xE, 0x69726168)) != 0) { /* "hari" */
        gShopNeedle = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6E69616D)) != 0) { /* "main" */
        gShopWindowParts[0] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x65657267)) != 0) { /* "gree" */
        gShopWindowParts[1] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x74696877)) != 0) { /* "whit" */
        gShopWindowParts[2] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6F72756B)) != 0) { /* "kuro" */
        gShopWindowParts[3] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x646572)) != 0) { /* "red" */
        gShopWindowParts[4] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6C6C6579)) != 0) { /* "yell" */
        gShopWindowParts[5] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x65756C62)) != 0) { /* "blue" */
        gShopWindowParts[6] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6C6C6F72)) != 0) { /* "roll" */
        gShopWindowParts[7] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x696A7573)) != 0) { /* "suji" */
        gShopDigits = resourceData(res);
    }
    while ((res = resourceFindNext(res, 7, 0x6A696167)) != 0) { /* "gaij" */
        gShopExtraLetters = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6F667375)) != 0) { /* "usfo" */
        gMenuFont = resourceData(res);
    }
    gMenuTexts = resourceData(resourceFind(7, 0x7373656D)); /* "mess" */
    smithLoadTables(mode);
    smithLoop(mode);
    gPauseAllowed = 1;
}

/* Show the picture that is ready; run at each VSync. */
void shopShowPicture(void) {
    s32 field;

    if (gShopUploading != 0 || DrawSync(1) != 0) {
        gShopPictureReady = 0;
        return;
    }
    do {
        field = GetODE();
    } while (gShopPictureField == field);
    gShopPictureField = field;
    PutDispEnv(&gShopBuffer->disp);
    PutDrawEnv(&gShopBuffer->draw);
    if (gShopPictureReady != 0) {
        DrawOTag(&gShopBuffer->ot[0xFF]);
        gShopDrawStart = VSync(1);
        gShopPictureReady = 0;
        return;
    }
    if (gShopBuffer == &gDrawBuffers[0]) {
        DrawOTag(&gDrawBuffers[1].ot[0xFF]);
    } else {
        DrawOTag(&gDrawBuffers[0].ot[0xFF]);
    }
    gShopDrawStart = VSync(1);
}

/* Drawing is done: measure the time it took. */
void shopDrawDone(void) {
    gShopDrawTime = VSync(1) - gShopDrawStart;
}

/* The element shop's main loop. */
void shopLoop(s32 mode) {
    s32 unused[2]; /* FAKE: unused stack slot */
    MATRIX matrix = { { { 0x1000, 0, 0 }, { 0, 0x1000, 0 }, { 0, 0, 0x1000 } }, { 0, 0x1F4, 0x200 } };

    void (*cb)(void);
    s32 n = 0;
    s32 k = 0;
    s32 old, i;

    cb = shopShowPicture;
    gShopSells = 0;
    shopLoadPalette();
    ClearOTagR(gDrawBuffers[0].ot, 0x1008);
    ClearOTagR(gDrawBuffers[1].ot, 0x1008);
    gShopBuffer = &gDrawBuffers[0];
    DrawSync(0);
    gShopUploading = 0;
    old = (s32)DrawSyncCallback(shopDrawDone);
    VSync(0);
    gShopPictureField = GetODE() == 0;
    vblankCallAdd((s32 *)&cb);
    while (1) {
        if (n >= 3) {
            SetDispMask(1);
        }
        i = n & 1;
        gShopBuffer = &gDrawBuffers[i];
        ClearOTagR(gShopBuffer->ot, 0x100);
        packetBufferUse(i);
        gOt = gShopBuffer->ot;
        gOtFront = gShopBuffer->ot;
        dbgSetOt(gShopBuffer->ot + 2);
        cameraUse(&matrix);
        frameUpdate();
        shopDrawBackground(gOt + 0xFF);
        if (k != 6) {
            shopDrawOrnament(0x48, 0x187, 0x1000, gOt + 9);
            shopDrawOrnament(0xD9, -0x10, 0xCCC, gOt + 9);
        }
        if (shopFrame(0) != 0) {
            break;
        }
        dbgPadDraw(gDrawBuffers[0].draw.clip.x, gDrawBuffers[0].draw.clip.y, gShopWindowParts[0]);
        dbgTextReset();
        gShopPictureReady = 1;
        while (gShopPictureReady != 0) {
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

/* Load the tables of the element shop. */
void shopLoadTables(s32 mode) {
    gShopList = memAlloc(0x180, 0, 6);
    fileSetDirectory(9);
    gShopElements = memAlloc(fileSize(6), 0, 6);
    fileLoad(6, gShopElements, 0);
    gShopElementUses = memAlloc(fileSize(7), 0, 6);
    fileLoad(7, gShopElementUses, 0);
    gShopTables = memAlloc(fileSize(0xBE), 0, 6);
    fileLoad(0xBE, gShopTables, 0);
    filesWait(0);
    gShopPage = 0;
    gShopStep = 0;
    gShopListTop = 0;
    gShopListHidden = 0;
    gShopUnused008C = 0;
    gShopTable = gShopTables + gShopNumber * 0x20;
    lineListStart(0x20, 0xB);
    lineListAllNew();
}

/* How many of an element a character has in the grid. One of those that get used up counts with its number. */
s32 shopCountInGrid(s32 character, s32 item, Element *tab) {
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

/* How many of an element are in use by all characters. */
s32 shopCountUsed(s32 item, Element *elements) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 0x2C; i++) {
        if (charIsAvailable(i) != 0) {
            n += shopCountInGrid(i, item, elements);
        }
    }
    return n;
}

/* How many of an element are not in use. */
s32 shopCountFree(s32 id) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] == id) {
            r = gSave.elementCounts[i];
        }
    }
    return r;
}

/* The element the cursor is on, 0: none. */
s32 shopChosen(void) {
    s32 v = gShopList[gShopListTop + gShopLine];

    if (v == -1) {
        v = 0;
    }
    return v;
}

/* Element n of the list, 0: none. */
s32 shopListItem(s32 i) {
    s32 v = gShopList[i];

    if (v == -1) {
        v = 0;
    }
    return v;
}

/* Price of n of the chosen element. */
s32 shopPrice(s32 n) {
    return gShopElementUses[shopChosen()].price * n;
}

/* Fill gShopUsedBy: how many of an element each character uses. */
void shopFillUsed(s32 item, Element *element) {
    s32 i, *usedBy;

    i = 0;
    usedBy = gShopUsedBy;
    do {
        *usedBy++ = shopCountInGrid(i, item, element);
        i++;
    } while (i < 0x2C);
}

/* Add them up. */
s32 shopSumUsed(void) {
    s32 i, sum, *usedBy;

    sum = 0;
    i = 0;
    usedBy = gShopUsedBy;
    do {
        if (charIsAvailable(i) != 0) {
            sum += *usedBy;
        }
        i++;
        usedBy++;
    } while (i < 0x2C);
    gShopUsedCount = sum;
    return sum;
}

/* Take cnt of an element out of a character's grid. */
void shopTakeFromGrid(s32 character, s32 item, Element *tbl, s32 cnt) {
    s32 n = 0;
    s32 i, j, uses;
    u16 *gridOpen = gSave.chars[character].gridOpen;
    u16 *grid = gSave.chars[character].grid;

    if (item != 0) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 11; j++) {
                if (cnt > 0 && ((gridOpen[i] >> j) & 1)) {
                    if (!(grid[n] & 0x4000) && (grid[n] & 0x3FFF) == item) {
                        if ((tbl[grid[n] & 0x3FFF].flags & 0x30) == 0x10) {
                            uses = gridUsesGet(character, n);
                            if (uses >= cnt) {
                                uses -= cnt;
                                cnt = 0;
                            } else {
                                cnt -= uses;
                                uses = 0;
                            }
                            gridUsesSet(character, n, uses);
                        } else {
                            uses = 0;
                            cnt--;
                        }
                        if (uses <= 0) {
                            grid[n] &= 0xC000;
                        }
                    }
                    n++;
                }
            }
        }
    }
}

/* Take out what was chosen on the page of the characters: the difference to gShopUsedBy. */
void shopTakeFromAll(void) {
    s32 i, tooMany;

    for (i = 0; i < 0x2C; i++) {
        tooMany = shopCountInGrid(i, shopChosen(), gShopElements) - gShopUsedBy[i];
        shopTakeFromGrid(i, shopChosen(), gShopElements, tooMany);
    }
}

/* Make the list of what this shop sells. */
void shopMakeBuyList(s16 *stock, s16 *list) {
    s32 i, nothing;

    gShopListLength = 0;
    nothing = -1;
    for (i = 0xBF; i >= 0; i--)
        list[i] = nothing;
    for (i = 0; i < 0x20; i++) {
        if (*stock == 0)
            break;
        *list++ = *stock;
        gShopListLength++;
        stock++;
    }
    if (gShopListLength < 0xB)
        gShopListLength = 0xB;
}

/* Make the list of what can be sold: all elements not in use, then those only in grids. It does not return
 * a value though declared so. */
s32 shopMakeSellList(s16 *list) {
    s32 i, j, b, n, count, k, nothing;
    u16 v;

    gShopListLength = 0;
    for (nothing = -1, i = 0xBF; i >= 0; i--) {
        list[i] = nothing;
    }
    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] != 0) {
            k = gSave.elements[i];
            if (!(gShopElementUses[k].heals & 0x20)) {
                list[gShopListLength] = k;
                gShopListLength++;
            }
        }
    }
    for (i = 0; i < 0x2C; i++) {
        n = 0;
        if (charIsAvailable(i)) {
            u16 *gridOpen = gSave.chars[i].gridOpen;
            u16 *h = gSave.chars[i].grid;

            for (j = 0; j < 8; j++) {
                for (b = 0; b < 11; b++) {
                    if ((gridOpen[j] >> b) & 1) {
                        v = h[n];
                        if (!(v & 0x4000)) {
                            k = v & 0x3FFF;
                            if (!(gShopElementUses[k].heals & 0x20) && !(gShopElements[k].flags & 0x200) && k != 0) {
                                for (count = 0; count < gShopListLength; count++) {
                                    if (list[count] == k) {
                                        break;
                                    }
                                }
                                if (count >= gShopListLength) {
                                    list[gShopListLength] = k;
                                    gShopListLength++;
                                }
                            }
                        }
                        n++;
                    }
                }
            }
        }
    }
    if (gShopListLength < 11) {
        gShopListLength = 11;
    }
}

/* Draw an amount of money: up to nine digits with commas, then the sign for it. */
void shopDrawMoney(s32 x, s32 y, s32 n) {
    u8 textLow[8];
    u8 textMid[8];
    u8 textHigh[8];
    NumText u = { "           " };
    s32 low, mid, high;
    s32 unused[2]; /* FAKE: unused stack slot */

    low = n % 1000;
    n /= 1000;
    mid = n % 1000;
    n /= 1000;
    high = n % 1000;
    if (mid == 0 && high == 0) {
        formatText(textLow, "%3d", low);
    } else {
        formatText(textLow, "%03d", low);
    }
    if (high == 0) {
        formatText(textMid, "%3d", mid);
    } else {
        formatText(textMid, "%03d", mid);
    }
    formatText(textHigh, "%3d", high);
    u.text[8] = textLow[0];
    u.text[9] = textLow[1];
    u.text[10] = textLow[2];
    if (mid > 0 || high > 0) {
        u.text[7] = ',';
        u.text[4] = textMid[0];
        u.text[5] = textMid[1];
        u.text[6] = textMid[2];
    }
    if (high > 0) {
        u.text[3] = ',';
        u.text[0] = textHigh[0];
        u.text[1] = textHigh[1];
        u.text[2] = textHigh[2];
    }
    shopDrawSmallDigitsWhite(x, y, u.text, gOt + 4);
    shopDrawPart(x + 0x58, y, gShopWindowParts[0], 0x21, gOt + 4, 0, 0x808080);
}

const u8 gFormatPrice[] = "%4d";

/* The window about the chosen element: how many there are, what it does, color, level, target. */
void shopDrawInfo(void) {
    u8 digits[8];
    u8 b[8];
    s32 id, i, k, x, y;
    u8 *label;

    shopDrawPart(0x126, 0x46, gShopWindowParts[0], 0x85, gOt + 5, 0, 0x808080);
    shopDrawText(shopMessage(gMenuTexts, 0x95), 0x12E, 0x9E, 0x808080);
    y = 0x4E;
    x = 0x12A;
    shopDrawText(shopMessage(gMenuTexts, 0x96), 0x12E, 0xB0, 0x808080);
    shopChosen();
    formatText(digits, gFormatPrice, gShopUsedCount);
    shopDrawSmallDigitsWhite(0x1A2, 0xA0, digits, gOt + 5);
    formatText(digits, gFormatPrice, gShopFreeCount);
    shopDrawSmallDigitsWhite(0x1A2, 0xB2, digits, gOt + 5);
    id = shopChosen();
    if (id > 0) {
        shopDrawName(shopArchiveText(2, id * 3 + 1), x, 0x72, 0x808080);
        shopDrawName(shopArchiveText(2, id * 3 + 2), x, 0x84, 0x808080);
        if (gShopElements[id].flags < 0) {
            s32 color = gShopElements[id].color;

            for (i = 2; i < 8; i++) {
                if ((color >> i) & 1) {
                    k = i - 2;
                }
            }
            if ((color & 0xFC) == 0xFC) {
                k = 7;
            }
            shopDrawText(shopMessage(gMenuTexts, 0xA4), x, y + 0x12, 0x808080);
            shopDrawText(shopMessage(gMenuTexts, k + 0xA5), x + shopTextWidth(shopMessage(gMenuTexts, 0xA4)), y + 0x12, 0x808080);
        } else if (gShopElements[id].flags & 0x10) {
            shopDrawText(shopMessage(gMenuTexts, 0xA3), 0x12A, 0x60, 0x808080);
        }
        shopDrawText("Lv", x, y, 0x808080);
        formatText(b, "%1d", gShopElements[id].level);
        shopDrawFontDigits(x + 0x20, y, b, gOt + 5, 0x808080);
        shopDrawPart(x + 0x34, y - 2, gShopDigits, 1, gOt + 5, 0, 0x808080);
        shopDrawPart(x + 0x34, y + 4, gShopDigits, 2, gOt + 5, 0, 0x808080);
        formatText(b, "%1d", gShopElements[id].range & 0xF);
        shopDrawFontDigits(x + 0x3C, y, b, gOt + 5, 0x808080);
        x = 0x17A;
        if (gShopElements[id].target & 4) {
            label = shopMessage(gMenuTexts, 0xA1);
        } else if ((gShopElements[id].target & 0xC0) == 0xC0) {
            if (gShopElements[id].target & 0x10) {
                label = shopMessage(gMenuTexts, 0x9F);
            } else {
                label = shopMessage(gMenuTexts, 0xA0);
            }
        } else if (gShopElements[id].target & 0x80) {
            if (gShopElements[id].target & 0x10) {
                label = shopMessage(gMenuTexts, 0x9B);
            } else {
                label = shopMessage(gMenuTexts, 0x9D);
            }
        } else if (gShopElements[id].target & 0x10) {
            label = shopMessage(gMenuTexts, 0x9C);
        } else {
            label = shopMessage(gMenuTexts, 0x9E);
        }
        shopDrawText(label, x, y, 0x808080);
    }
}

/* The list of elements with prices; mode: 0: to buy, 1: to sell (a quarter). Two names are drawn each frame until
 * all 11 are there. It does not return a value though declared so. */
s32 shopDrawList(s32 sel, s32 mode) {
    s32 unused[2]; /* FAKE: unused stack slot */
    u8 digits[0x28];
    u8 w[0x70];
    s32 x = 0x14;
    s32 y = 0x20;
    s32 i, j, k, textColor, n;
    u8 *name;
    s32 textX, textY, z, color;

    shopDrawPart(x, y, gShopWindowParts[0], 0x84, gOt + 5, 0, 0x808080);
    shopDrawInfo();
    if (gShopListTop + 0xB < gShopListLength)
        listArrowDraw(0x11D, 0x133, 0, 1, gShopWindowParts[7]);
    if (gShopListTop > 0)
        listArrowDraw(0x11D, 0x32, 1, 0, gShopWindowParts[7]);
    if (gShopListHidden == 0) {
        for (i = 0; i < 0xB; i++) {
            textX = x + 0x30;
            textY = y + i * 0x18 + 0x14;
            k = 0;
            textColor = 0x909090;
            if (gShopListTop + i >= gShopListLength)
                break;
            if (i == sel)
                textColor = 0x7A6AA5;
            n = shopListItem(gShopListTop + i);
            if (n > 0) {
                name = shopArchiveText(4, n);
                shopDrawName(name, textX + (0x80 - shopNameWidth(shopArchiveText(4, n))) / 2, textY, textColor);
                if (mode == 0)
                    formatText(digits, "%5d", gShopElementUses[n].price);
                else
                    formatText(digits, "%5d", gShopElementUses[n].price / 4);
                shopDrawDigitsWhite(textX + 0x98, textY, digits, gOt + 5);
                color = gShopElements[n].color;
                for (j = 2; j < 8; j++) {
                    if ((color >> j) & 1)
                        k = j - 2;
                }
                z = i * 0x18 + 0xF;
                shopDrawPart(x + 0x16, y + z, gShopWindowParts[k + 1], 3, gOt + 5, 0, 0x707070);
            }
        }
    }
    if (gShopNamesDrawn < 0xB) {
        lineListChange();
        lineListChange();
        w[0] = 0;
        if (lineListNextShop(w) == 0)
            gShopNamesDrawn = 0xB;
        else
            gShopNamesDrawn++;
    } else if (gShopNamesDrawn < 0xF)
        gShopNamesDrawn++;
}

/* Draw sign 10 and a number of two digits. */
void shopDrawTimes(s32 x, s32 y, s32 n, s32 col) {
    s32 tens, ones;

    tens = n / 10;
    ones = n - tens * 10;
    shopDrawPart(x, y, gShopDigits, 10, gOt + 5, 0, col);
    if (tens != 0) {
        shopDrawPart(x + 8, y, gShopDigits, tens + 11, gOt + 5, 0, col);
    }
    shopDrawPart(x + 0x10, y, gShopDigits, ones + 11, gOt + 5, 0, col);
}

/* Buying: 0: choose an element, 1: how many. */
void shopBuy(void) {
    u8 buf[8];

    switch (gShopStep) {
    case 0:
        shopDrawCursor(0x14, gShopLine * 24 + 0x34, 1, gOt + 4);
        shopDrawText(shopMessage(gMenuTexts, 1), gShopMessageX, gShopMessageY, 0x808080);
        if ((PAD.repeat & PAD_UP) && gShopNamesDrawn >= 11 && gShopListTop + gShopLine > 0) {
            shopSound(1);
            gShopNamesDrawn = 11;
            gShopLine--;
            if (gShopLine < 0) {
                gShopListTop--;
                if (gShopListTop >= 0) {
                    gShopNamesDrawn = 0;
                    lineListUp();
                } else {
                    gShopListTop = 0;
                }
                gShopLine = 0;
            }
            gShopFreeCount = shopCountFree(shopChosen());
            gShopUsedCount = shopCountUsed(shopChosen(), gShopElements);
        }
        if ((PAD.repeat & PAD_DOWN) && gShopNamesDrawn >= 11 && gShopListTop + gShopLine < gShopListLength - 1) {
            gShopLine++;
            if (shopChosen()) {
                shopSound(1);
                gShopNamesDrawn = 11;
            }
            if (gShopLine >= 11) {
                gShopListTop++;
                if (gShopListTop <= gShopListLength - 11) {
                    gShopNamesDrawn = 0;
                    lineListDown();
                } else {
                    gShopListTop = gShopListLength - 11;
                }
                gShopLine = 10;
            } else if (shopChosen() == 0) {
                gShopLine--;
            }
            gShopFreeCount = shopCountFree(shopChosen());
            gShopUsedCount = shopCountUsed(shopChosen(), gShopElements);
        }
        if ((PAD.pressed & PAD_OK) && gShopNamesDrawn >= 13) {
            if (shopPrice(1) > gSave.money) {
                shopSound(0x18);
            } else {
                shopSound(8);
                gShopStep++;
            }
        }
        if ((PAD.pressed & PAD_CANCEL) && gShopNamesDrawn >= 13) {
            shopSound(6);
            gShopPage = 0;
            gShopStep = 0;
        }
        shopDrawList(gShopLine, 0);
        break;
    case 1:
        shopDrawList(gShopLine, 0);
        shopDrawCursor(0x14, gShopLine * 24 + 0x34, 0, gOt + 4);
        shopDrawPart(0x156, 0xC8, gShopWindowParts[0], 0x86, gOt + 5, 0, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 0x9A), 0x15E, 0xD4, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 0x97), 0x15E, 0xE8, 0x808080);
        formatText(buf, gFormatShopCount, gShopBuyCount);
        shopDrawDigitsWhite(0x19E, 0xD6, buf, gOt + 5);
        shopDrawMoney(0x16E, 0xED, shopPrice(gShopBuyCount));
        shopDrawText(shopMessage(gMenuTexts, 3), gShopMessageX, gShopMessageY, 0x808080);
        if (PAD.pressed & PAD_OK) {
            gSave.money -= shopPrice(gShopBuyCount);
            while (--gShopBuyCount != -1) {
                elementAddOne(shopChosen());
            }
            gShopStep = 0;
            gShopFreeCount = shopCountFree(shopChosen());
            gShopUsedCount = shopCountUsed(shopChosen(), gShopElements);
            shopSound(5);
        }
        if (PAD.pressed & PAD_CANCEL) {
            gShopStep = 0;
            gShopFreeCount = shopCountFree(shopChosen());
            gShopUsedCount = shopCountUsed(shopChosen(), gShopElements);
            shopSound(6);
        }
        if (PAD.repeat & PAD_UP) {
            gShopBuyCount += 10;
            shopSound(1);
        }
        if (PAD.repeat & PAD_DOWN) {
            gShopBuyCount -= 10;
            shopSound(1);
        }
        if (PAD.repeat & PAD_LEFT) {
            gShopBuyCount -= 1;
            shopSound(1);
        }
        if (PAD.repeat & PAD_RIGHT) {
            gShopBuyCount += 1;
            shopSound(1);
        }
        if (gShopBuyCount <= 0) {
            gShopBuyCount = 1;
        }
        if (shopCountFree(shopChosen()) + gShopBuyCount >= 100) {
            gShopBuyCount = 99 - shopCountFree(shopChosen());
        }
        while (gSave.money < shopPrice(gShopBuyCount)) {
            gShopBuyCount--;
        }
        break;
    }
}

const u8 gFormatShopCount[] = "%2d";

/* Selling: 0: choose an element, 1: how many; if more are wanted than are free, 2: message, 3, 4: take them
 * from the characters. */
void shopSell(void) {
    u8 buf[8];
    u8 buf2[8];
    s32 i, x, y, col;
    s32 charactersX = 0x14;
    s32 charactersY = 0x10;
    s32 buttonX = 0xC8;
    s32 buttonY = 0x188;
    s32 countX = 0x156;
    s32 countY = 0xC8;

    switch (gShopStep) {
    case 0:
        shopDrawCursor(0x14, gShopLine * 24 + 0x34, 1, gOt + 4);
        shopDrawText(shopMessage(gMenuTexts, 2), gShopMessageX, gShopMessageY, 0x808080);
        if ((PAD.repeat & PAD_UP) && gShopNamesDrawn >= 11 && gShopListTop + gShopLine > 0) {
            gShopLine--;
            gShopNamesDrawn = 11;
            if (gShopLine < 0) {
                gShopListTop--;
                if (gShopListTop >= 0) {
                    gShopNamesDrawn = 0;
                    lineListUp();
                } else {
                    gShopListTop = 0;
                }
                gShopLine = 0;
            }
            gShopFreeCount = shopCountFree(shopChosen());
            gShopUsedCount = shopCountUsed(shopChosen(), gShopElements);
            shopSound(1);
        }
        if ((PAD.repeat & PAD_DOWN) && gShopNamesDrawn >= 11) {
            gShopLine++;
            if (shopChosen()) {
                shopSound(1);
                gShopNamesDrawn = 11;
            }
            if (gShopLine >= 11) {
                gShopListTop++;
                if (gShopListTop <= gShopListLength - 11) {
                    gShopNamesDrawn = 0;
                    lineListDown();
                } else {
                    gShopListTop = gShopListLength - 11;
                }
                gShopLine = 10;
            } else if (shopChosen() == 0) {
                gShopLine--;
            }
            gShopFreeCount = shopCountFree(shopChosen());
            gShopUsedCount = shopCountUsed(shopChosen(), gShopElements);
        }
        if ((PAD.pressed & PAD_OK) && gShopNamesDrawn >= 13) {
            gShopSellFromGrids = 0;
            gShopSellCount = 0;
            gShopStep++;
            shopSound(8);
        }
        if ((PAD.pressed & PAD_CANCEL) && gShopNamesDrawn >= 13) {
            gShopPage = 0;
            shopSound(6);
            gShopStep = 0;
        }
        shopDrawList(gShopLine, 1);
        break;
    case 1:
        gShopFreeCount = shopCountFree(shopChosen()) - gShopSellCount;
        shopDrawList(gShopLine, 1);
        shopDrawCursor(0x14, gShopLine * 24 + 0x34, 0, gOt + 4);
        shopDrawPart(0x156, 0xC8, gShopWindowParts[0], 0x86, gOt + 5, 0, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 0x9A), 0x15E, 0xD4, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 0x97), 0x15E, 0xE8, 0x808080);
        formatText(buf, gFormatShopCount, gShopSellCount);
        shopDrawDigitsWhite(0x19E, 0xD6, buf, gOt + 5);
        shopDrawMoney(0x16E, 0xED, shopPrice(gShopSellCount) / 4);
        shopDrawText(shopMessage(gMenuTexts, 4), gShopMessageX, gShopMessageY, 0x808080);
        if (PAD.pressed & PAD_OK) {
            gSave.money += shopPrice(gShopSellCount) / 4;
            while (--gShopSellCount != -1) {
                elementTakeOne(shopChosen());
            }
            shopMakeSellList(gShopList);
            lineListStart(0x20, 0xB);
            lineListAllNew();
            gShopNamesDrawn = 0;
            gShopListTop = 0;
            gShopLine = 0;
            gShopSellCount = 0;
            gShopStep = 0;
            gShopFreeCount = shopCountFree(shopChosen());
            gShopUsedCount = shopCountUsed(shopChosen(), gShopElements);
            shopSound(5);
        }
        if (PAD.pressed & PAD_CANCEL) {
            gShopStep = 0;
            gShopFreeCount = shopCountFree(shopChosen());
            gShopUsedCount = shopCountUsed(shopChosen(), gShopElements);
            shopSound(6);
        }
        if (PAD.repeat & PAD_UP) {
            gShopSellCount += 10;
            shopSound(1);
        }
        if (PAD.repeat & PAD_DOWN) {
            gShopSellCount -= 10;
            shopSound(1);
        }
        if (PAD.repeat & PAD_LEFT) {
            gShopSellCount -= 1;
            shopSound(1);
        }
        if (PAD.repeat & PAD_RIGHT) {
            gShopSellCount += 1;
            shopSound(1);
        }
        if (gShopSellCount <= 0) {
            gShopSellCount = 1;
        }
        if (shopCountFree(shopChosen()) < gShopSellCount) {
            gShopSellCount = shopCountFree(shopChosen());
            if (shopCountUsed(shopChosen(), gShopElements) > 0) {
                shopFillUsed(shopChosen(), gShopElements);
                gShopSellFromGrids = 0;
                gShopSellFrames = 0;
                gShopOnButton = 0;
                gShopCharacter = 0;
                gShopStep++;
            }
        }
        break;
    case 2:
    case 3:
    case 4:
        gShopFreeCount = shopCountFree(shopChosen()) - gShopSellCount;
        shopSumUsed();
        shopDrawInfo();
        shopDrawPart(charactersX, charactersY, gShopWindowParts[0], 0x87, gOt + 5, 0, 0x808080);
        shopDrawPart(buttonX, buttonY, gShopWindowParts[0], 0x8C, gOt + 5, 0, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 0x98), buttonX + 0x18, buttonY + 0xC, 0x808080);
        shopDrawPart(countX, countY, gShopWindowParts[0], 0x86, gOt + 5, 0, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 0x9A), countX + 8, countY + 0xC, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 0x97), countX + 8, countY + 0x20, 0x808080);
        formatText(buf2, gFormatPrice, gShopSellCount + gShopSellFromGrids);
        shopDrawDigitsWhite(countX + 0x30, countY + 0xE, buf2, gOt + 5);
        shopDrawMoney(countX + 0x18, countY + 0x25, shopPrice(gShopSellCount + gShopSellFromGrids) / 4);
        for (i = 0; i < 44; i++) {
            col = 0x808080;
            if (charIsAvailable(i)) {
                x = charactersX + 0x14;
                y = charactersY + i * 16 + 0xC;
                if (i >= 22) {
                    x = charactersX + 0x94;
                    y = charactersY + (i - 22) * 16 + 0xC;
                }
                if (gShopUsedBy[i] != 0) {
                    col = 0x4E77;
                    shopDrawTimes(x + 0x60, y, gShopUsedBy[i], 0x808080);
                }
                if (i == 0 && (gSave.chars[0].element & 0x10)) {
                    shopDrawText("Lynx", x, y, col);
                } else {
                    shopDrawName(gSave.names[i].b, x, y, col);
                }
            }
        }
        if (gShopStep == 3) {
            if (gShopOnButton == 0) {
                if (gShopCharacter < 22) {
                    shopDrawCursor(charactersX - 4, charactersY + gShopCharacter * 16 + 0xD, 1, gOt + 4);
                } else {
                    shopDrawCursor(charactersX + 0x7C, charactersY + (gShopCharacter - 22) * 16 + 0xD, 1, gOt + 4);
                }
            } else {
                shopDrawCursor(buttonX + 2, buttonY + 0xD, 1, gOt + 4);
            }
            shopDrawText(shopMessage(gMenuTexts, 6), gShopMessageX, gShopMessageY, 0x808080);
            if (gShopOnButton == 0) {
                if ((PAD.repeat & PAD_OK) && charIsAvailable(gShopCharacter) && gShopUsedBy[gShopCharacter] > 0) {
                    gShopUsedBy[gShopCharacter]--;
                    gShopSellFromGrids++;
                    shopSound(1);
                }
                if (PAD.repeat & PAD_UP) {
                    gShopCharacter--;
                    if (gShopCharacter < 0)
                        gShopOnButton = 1;
                    if (gShopCharacter == 21)
                        gShopOnButton = 1;
                    shopSound(1);
                }
                if (PAD.repeat & PAD_DOWN) {
                    gShopCharacter++;
                    if (gShopCharacter >= 44)
                        gShopOnButton = 1;
                    if (gShopCharacter == 22)
                        gShopOnButton = 1;
                    shopSound(1);
                }
                if (PAD.repeat & (PAD_LEFT | PAD_RIGHT)) {
                    if (gShopCharacter < 22)
                        gShopCharacter += 22;
                    else
                        gShopCharacter -= 22;
                    shopSound(1);
                }
            } else {
                if (PAD.pressed & PAD_OK) {
                    shopTakeFromAll();
                    gShopSellCount += gShopSellFromGrids;
                    gSave.money += shopPrice(gShopSellCount) / 4;
                    while (--gShopSellCount != -1) {
                        elementTakeOne(shopChosen());
                    }
                    shopMakeSellList(gShopList);
                    lineListStart(0x20, 0xB);
                    lineListAllNew();
                    gShopNamesDrawn = 0;
                    gShopListTop = 0;
                    gShopLine = 0;
                    gShopSellCount = 0;
                    gShopStep = 0;
                    shopSound(5);
                }
                if (PAD.repeat & PAD_UP) {
                    gShopCharacter = 43;
                    gShopOnButton = 0;
                    shopSound(1);
                }
                if (PAD.repeat & PAD_DOWN) {
                    gShopCharacter = 0;
                    gShopOnButton = 0;
                    shopSound(1);
                }
            }
        } else {
            shopDrawText(shopMessage(gMenuTexts, 5), gShopMessageX, gShopMessageY, 0x808080);
            if (++gShopSellFrames > 120) {
                gShopStep++;
            }
        }
        if (PAD.pressed & PAD_CANCEL) {
            gShopStep = 0;
            gShopFreeCount = shopCountFree(shopChosen());
            gShopUsedCount = shopCountUsed(shopChosen(), gShopElements);
            shopSound(6);
        }
        break;
    }
}

static const u8 ttl[0x10] = "ELEMENT SHOP\0\314\320h";

/* One frame of the element shop; 1: leave it. */
s32 shopFrame(s32 unused) {
    s32 k;

    switch (gShopPage) {
    case 1:
        shopBuy();
        break;
    case 2:
        shopSell();
        break;
    case 0:
        shopDrawPart(0x114, 0x84, gShopWindowParts[0], 0x77, gOt + 5, 0, 0x808080);
        shopDrawText(ttl, (0xB8 - shopTextWidth(ttl)) / 2 + 0x114, 0x92, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 0), gShopMessageX, gShopMessageY, 0x808080);
        if (PAD.repeat & PAD_UP) {
            if (--gShopSells < 0) {
                gShopSells = 1;
            }
            shopSound(1);
        }
        if (PAD.repeat & PAD_DOWN) {
            if (++gShopSells >= 2) {
                gShopSells = 0;
            }
            shopSound(1);
        }
        if (PAD.pressed & PAD_OK) {
            shopSound(8);
            switch (gShopSells) {
            case 0:
                shopMakeBuyList(gShopTable, gShopList);
                lineListStart(0x20, 0xB);
                lineListAllNew();
                gShopNamesDrawn = 0;
                gShopPage = 1;
                gShopLine = 0;
                gShopListTop = 0;
                gShopBuyCount = 0;
                gShopFreeCount = shopCountFree(shopChosen());
                gShopUsedCount = shopCountUsed(shopChosen(), gShopElements);
                break;
            case 1:
                shopMakeSellList(gShopList);
                lineListStart(0x20, 0xB);
                lineListAllNew();
                gShopNamesDrawn = 0;
                gShopLine = 0;
                gShopListTop = 0;
                gShopSellCount = 0;
                gShopPage = 2;
                gShopFreeCount = shopCountFree(shopChosen());
                gShopUsedCount = shopCountUsed(shopChosen(), gShopElements);
                break;
            }
        }
        if (PAD.pressed & PAD_CANCEL) {
            memFree(gShopList);
            memFree(gShopElements);
            memFree(gShopElementUses);
            memFree(gShopTables);
            return 1;
        }
        break;
    }
    if (gShopPage > 0) {
        columnInactive();
    } else {
        columnActive();
    }
    if (gShopPage == 2) {
        k = 5;
        if (gShopStep >= 2) {
            k = 1;
        }
    } else {
        k = 5;
    }
    shopDrawColumn(gShopSells, gOt + 6, k);
    return 0;
}
