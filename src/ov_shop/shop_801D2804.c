#include "shop.h"

/* The element shop, the trader who gives things for elements, and the smith. Each has its own
 * copies of the main loop and of the small functions (three source files once), then come the
 * functions for drawing that all three use. */

typedef struct { s32 w[3]; } NumText;
typedef struct { s32 w[6]; } Angles;
extern const u8 gFormatShopCount[], gFormatTraderCount[], gFormatTraderNumber[], gSmithFormat2[];
extern const u8 gFormatStars[], gFormatPlayTime[], gFormatMoney[], gShopFormat3[], gShopFormat3Zeros[];
extern const Angles gShopNeedleAngles;   /* of the needle, for each line */
extern const NumText gShopBlankNumber;

/* FAKE: loads the pointer before the index */
#define TRADE(i) ({ Trade *t = gTraderTable; t + (i); })

/* The element shop: set up the frame buffers, find the resources and run it. */
void shopMain(s32 mode) {
    Resource *p;
    DRAWENV *d1;

    gShopNumber = mode;
    gPauseAllowed = 0;
    SetDefDrawEnv(&gDrawBuffers[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&gDrawBuffers[0].disp, 0, 0, 0x200, 0x1C0);
    d1 = &gDrawBuffers[1].draw;
    SetDefDrawEnv(d1, 0, 0, 0x200, 0x1C0);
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
    d1->r0 = 0x48;
    d1->g0 = 0x40;
    d1->b0 = 0x38;
    packetBuffersMake(0xBB80, 0);
    p = 0;
    while ((p = resourceFindNext(p, 0xE, 0x6F636564)) != 0) { /* "deco" */
        gShopOrnament = resourceData(p);
    }
    while ((p = resourceFindNext(p, 0xE, 0x69726168)) != 0) { /* "hari" */
        gShopNeedle = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x6E69616D)) != 0) { /* "main" */
        gShopWindowParts[0] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x65657267)) != 0) { /* "gree" */
        gShopWindowParts[1] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x74696877)) != 0) { /* "whit" */
        gShopWindowParts[2] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x6F72756B)) != 0) { /* "kuro" */
        gShopWindowParts[3] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x646572)) != 0) { /* "red" */
        gShopWindowParts[4] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x6C6C6579)) != 0) { /* "yell" */
        gShopWindowParts[5] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x65756C62)) != 0) { /* "blue" */
        gShopWindowParts[6] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x6C6C6F72)) != 0) { /* "roll" */
        gShopWindowParts[7] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x696A7573)) != 0) { /* "suji" */
        gShopDigits = resourceData(p);
    }
    while ((p = resourceFindNext(p, 7, 0x6A696167)) != 0) { /* "gaij" */
        gShopExtraLetters = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x6F667375)) != 0) { /* "usfo" */
        gMenuFont = resourceData(p);
    }
    gMenuTexts = resourceData(resourceFind(7, 0x7373656D)); /* "mess" */
    shopLoadTables(mode);
    shopLoop(mode);
    gPauseAllowed = 1;
}

/* The trader, as shopMain. */
void traderMain(s32 mode) {
    Resource *p;
    DRAWENV *d1;

    gShopNumber = mode;
    gPauseAllowed = 0;
    SetDefDrawEnv(&gDrawBuffers[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&gDrawBuffers[0].disp, 0, 0, 0x200, 0x1C0);
    d1 = &gDrawBuffers[1].draw;
    SetDefDrawEnv(d1, 0, 0, 0x200, 0x1C0);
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
    d1->r0 = 0x48;
    d1->g0 = 0x40;
    d1->b0 = 0x38;
    packetBuffersMake(0xBB80, 0);
    p = 0;
    while ((p = resourceFindNext(p, 0xE, 0x6F636564)) != 0) { /* "deco" */
        gShopOrnament = resourceData(p);
    }
    while ((p = resourceFindNext(p, 0xE, 0x69726168)) != 0) { /* "hari" */
        gShopNeedle = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x6E69616D)) != 0) { /* "main" */
        gShopWindowParts[0] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x65657267)) != 0) { /* "gree" */
        gShopWindowParts[1] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x74696877)) != 0) { /* "whit" */
        gShopWindowParts[2] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x6F72756B)) != 0) { /* "kuro" */
        gShopWindowParts[3] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x646572)) != 0) { /* "red" */
        gShopWindowParts[4] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x6C6C6579)) != 0) { /* "yell" */
        gShopWindowParts[5] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x65756C62)) != 0) { /* "blue" */
        gShopWindowParts[6] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x6C6C6F72)) != 0) { /* "roll" */
        gShopWindowParts[7] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x696A7573)) != 0) { /* "suji" */
        gShopDigits = resourceData(p);
    }
    while ((p = resourceFindNext(p, 7, 0x6A696167)) != 0) { /* "gaij" */
        gShopExtraLetters = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x6F667375)) != 0) { /* "usfo" */
        gMenuFont = resourceData(p);
    }
    gMenuTexts = resourceData(resourceFind(7, 0x7373656D)); /* "mess" */
    traderLoadTables(mode);
    traderLoop(mode);
    gPauseAllowed = 1;
}

/* The smith, as shopMain. */
void smithMain(s32 mode) {
    Resource *p;
    DRAWENV *d1;

    gShopNumber = mode;
    gPauseAllowed = 0;
    SetDefDrawEnv(&gDrawBuffers[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&gDrawBuffers[0].disp, 0, 0, 0x200, 0x1C0);
    d1 = &gDrawBuffers[1].draw;
    SetDefDrawEnv(d1, 0, 0, 0x200, 0x1C0);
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
    d1->r0 = 0x48;
    d1->g0 = 0x40;
    d1->b0 = 0x38;
    packetBuffersMake(0xBB80, 0);
    p = 0;
    while ((p = resourceFindNext(p, 0xE, 0x6F636564)) != 0) { /* "deco" */
        gShopOrnament = resourceData(p);
    }
    while ((p = resourceFindNext(p, 0xE, 0x69726168)) != 0) { /* "hari" */
        gShopNeedle = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x6E69616D)) != 0) { /* "main" */
        gShopWindowParts[0] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x65657267)) != 0) { /* "gree" */
        gShopWindowParts[1] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x74696877)) != 0) { /* "whit" */
        gShopWindowParts[2] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x6F72756B)) != 0) { /* "kuro" */
        gShopWindowParts[3] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x646572)) != 0) { /* "red" */
        gShopWindowParts[4] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x6C6C6579)) != 0) { /* "yell" */
        gShopWindowParts[5] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x65756C62)) != 0) { /* "blue" */
        gShopWindowParts[6] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x6C6C6F72)) != 0) { /* "roll" */
        gShopWindowParts[7] = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x696A7573)) != 0) { /* "suji" */
        gShopDigits = resourceData(p);
    }
    while ((p = resourceFindNext(p, 7, 0x6A696167)) != 0) { /* "gaij" */
        gShopExtraLetters = resourceData(p);
    }
    while ((p = resourceFindNext(p, 3, 0x6F667375)) != 0) { /* "usfo" */
        gMenuFont = resourceData(p);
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
    MATRIX m = { { { 0x1000, 0, 0 }, { 0, 0x1000, 0 }, { 0, 0, 0x1000 } }, { 0, 0x1F4, 0x200 } };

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
        cameraUse(&m);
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
s32 shopCountInGrid(s32 ch, s32 item, Element *tab) {
    s32 k = 0;
    s32 n = 0;
    s32 i, j, v;
    u16 *mask = gSave.chars[ch].gridOpen;
    u16 *list = gSave.chars[ch].grid;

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
                            n += gridUsesGet(ch, k);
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
void shopFillUsed(s32 a, Element *b) {
    s32 i, *p;

    i = 0;
    p = gShopUsedBy;
    do {
        *p++ = shopCountInGrid(i, a, b);
        i++;
    } while (i < 0x2C);
}

/* Add them up. */
s32 shopSumUsed(void) {
    s32 i, sum, *p;

    sum = 0;
    i = 0;
    p = gShopUsedBy;
    do {
        if (charIsAvailable(i) != 0) {
            sum += *p;
        }
        i++;
        p++;
    } while (i < 0x2C);
    gShopUsedCount = sum;
    return sum;
}

/* Take cnt of an element out of a character's grid. */
void shopTakeFromGrid(s32 a, s32 item, Element *tbl, s32 cnt) {
    s32 n = 0;
    s32 i, j, c;
    u16 *p = gSave.chars[a].gridOpen;
    u16 *q = gSave.chars[a].grid;

    if (item != 0) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 11; j++) {
                if (cnt > 0 && ((p[i] >> j) & 1)) {
                    if (!(q[n] & 0x4000) && (q[n] & 0x3FFF) == item) {
                        if ((tbl[q[n] & 0x3FFF].flags & 0x30) == 0x10) {
                            c = gridUsesGet(a, n);
                            if (c >= cnt) {
                                c -= cnt;
                                cnt = 0;
                            } else {
                                cnt -= c;
                                c = 0;
                            }
                            gridUsesSet(a, n, c);
                        } else {
                            c = 0;
                            cnt--;
                        }
                        if (c <= 0) {
                            q[n] &= 0xC000;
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
    s32 i, d;

    for (i = 0; i < 0x2C; i++) {
        d = shopCountInGrid(i, shopChosen(), gShopElements) - gShopUsedBy[i];
        shopTakeFromGrid(i, shopChosen(), gShopElements, d);
    }
}

/* Make the list of what this shop sells. */
void shopMakeBuyList(s16 *a0, s16 *a1) {
    s32 i, m;

    gShopListLength = 0;
    m = -1;
    for (i = 0xBF; i >= 0; i--)
        a1[i] = m;
    for (i = 0; i < 0x20; i++) {
        if (*a0 == 0)
            break;
        *a1++ = *a0;
        gShopListLength++;
        a0++;
    }
    if (gShopListLength < 0xB)
        gShopListLength = 0xB;
}

/* Make the list of what can be sold: all elements not in use, then those only in grids. It does not return
 * a value though declared so. */
s32 shopMakeSellList(s16 *o) {
    s32 i, j, b, n, q, k, m;
    u16 v;

    gShopListLength = 0;
    for (m = -1, i = 0xBF; i >= 0; i--) {
        o[i] = m;
    }
    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] != 0) {
            k = gSave.elements[i];
            if (!(gShopElementUses[k].heals & 0x20)) {
                o[gShopListLength] = k;
                gShopListLength++;
            }
        }
    }
    for (i = 0; i < 0x2C; i++) {
        n = 0;
        if (charIsAvailable(i)) {
            u16 *a = gSave.chars[i].gridOpen;
            u16 *h = gSave.chars[i].grid;

            for (j = 0; j < 8; j++) {
                for (b = 0; b < 11; b++) {
                    if ((a[j] >> b) & 1) {
                        v = h[n];
                        if (!(v & 0x4000)) {
                            k = v & 0x3FFF;
                            if (!(gShopElementUses[k].heals & 0x20) && !(gShopElements[k].flags & 0x200) && k != 0) {
                                for (q = 0; q < gShopListLength; q++) {
                                    if (o[q] == k) {
                                        break;
                                    }
                                }
                                if (q >= gShopListLength) {
                                    o[gShopListLength] = k;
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
    u8 s0[8];
    u8 s1[8];
    u8 s2[8];
    NumText u = { 0x20202020, 0x20202020, 0x202020 };
    s32 lo, mid, hi;
    s32 unused[2]; /* FAKE: unused stack slot */

    lo = n % 1000;
    n /= 1000;
    mid = n % 1000;
    n /= 1000;
    hi = n % 1000;
    if (mid == 0 && hi == 0) {
        formatText(s0, "%3d", lo);
    } else {
        formatText(s0, "%03d", lo);
    }
    if (hi == 0) {
        formatText(s1, "%3d", mid);
    } else {
        formatText(s1, "%03d", mid);
    }
    formatText(s2, "%3d", hi);
    ((u8 *)&u)[8] = s0[0];
    ((u8 *)&u)[9] = s0[1];
    ((u8 *)&u)[10] = s0[2];
    if (mid > 0 || hi > 0) {
        ((u8 *)&u)[7] = ',';
        ((u8 *)&u)[4] = s1[0];
        ((u8 *)&u)[5] = s1[1];
        ((u8 *)&u)[6] = s1[2];
    }
    if (hi > 0) {
        ((u8 *)&u)[3] = ',';
        ((u8 *)&u)[0] = s2[0];
        ((u8 *)&u)[1] = s2[1];
        ((u8 *)&u)[2] = s2[2];
    }
    shopDrawSmallDigitsWhite(x, y, (u8 *)&u, gOt + 4);
    shopDrawPart(x + 0x58, y, gShopWindowParts[0], 0x21, gOt + 4, 0, 0x808080);
}

const u8 gFormatPrice[] = "%4d";

/* The window about the chosen element: how many there are, what it does, color, level, target. */
void shopDrawInfo(void) {
    u8 a[8];
    u8 b[8];
    s32 id, i, k, x, y;
    u8 *s;

    shopDrawPart(0x126, 0x46, gShopWindowParts[0], 0x85, gOt + 5, 0, 0x808080);
    shopDrawText(shopMessage(gMenuTexts, 0x95), 0x12E, 0x9E, 0x808080);
    y = 0x4E;
    x = 0x12A;
    shopDrawText(shopMessage(gMenuTexts, 0x96), 0x12E, 0xB0, 0x808080);
    shopChosen();
    formatText(a, gFormatPrice, gShopUsedCount);
    shopDrawSmallDigitsWhite(0x1A2, 0xA0, a, gOt + 5);
    formatText(a, gFormatPrice, gShopFreeCount);
    shopDrawSmallDigitsWhite(0x1A2, 0xB2, a, gOt + 5);
    id = shopChosen();
    if (id > 0) {
        shopDrawName(shopArchiveText(2, id * 3 + 1), x, 0x72, 0x808080);
        shopDrawName(shopArchiveText(2, id * 3 + 2), x, 0x84, 0x808080);
        if (gShopElements[id].flags < 0) {
            s32 f = gShopElements[id].color;

            for (i = 2; i < 8; i++) {
                if ((f >> i) & 1) {
                    k = i - 2;
                }
            }
            if ((f & 0xFC) == 0xFC) {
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
            s = shopMessage(gMenuTexts, 0xA1);
        } else if ((gShopElements[id].target & 0xC0) == 0xC0) {
            if (gShopElements[id].target & 0x10) {
                s = shopMessage(gMenuTexts, 0x9F);
            } else {
                s = shopMessage(gMenuTexts, 0xA0);
            }
        } else if (gShopElements[id].target & 0x80) {
            if (gShopElements[id].target & 0x10) {
                s = shopMessage(gMenuTexts, 0x9B);
            } else {
                s = shopMessage(gMenuTexts, 0x9D);
            }
        } else if (gShopElements[id].target & 0x10) {
            s = shopMessage(gMenuTexts, 0x9C);
        } else {
            s = shopMessage(gMenuTexts, 0x9E);
        }
        shopDrawText(s, x, y, 0x808080);
    }
}

/* The list of elements with prices; md: 0: to buy, 1: to sell (a quarter). Two names are drawn each frame until
 * all 11 are there. It does not return a value though declared so. */
s32 shopDrawList(s32 sel, s32 md) {
    s32 unused[2]; /* FAKE: unused stack slot */
    u8 s[0x28];
    u8 w[0x70];
    s32 x = 0x14;
    s32 y = 0x20;
    s32 i, j, k, c, n;
    u8 *q;
    s32 x2, y2, z, m;

    shopDrawPart(x, y, gShopWindowParts[0], 0x84, gOt + 5, 0, 0x808080);
    shopDrawInfo();
    if (gShopListTop + 0xB < gShopListLength)
        listArrowDraw(0x11D, 0x133, 0, 1, gShopWindowParts[7]);
    if (gShopListTop > 0)
        listArrowDraw(0x11D, 0x32, 1, 0, gShopWindowParts[7]);
    if (gShopListHidden == 0) {
        for (i = 0; i < 0xB; i++) {
            x2 = x + 0x30;
            y2 = y + i * 0x18 + 0x14;
            k = 0;
            c = 0x909090;
            if (gShopListTop + i >= gShopListLength)
                break;
            if (i == sel)
                c = 0x7A6AA5;
            n = shopListItem(gShopListTop + i);
            if (n > 0) {
                q = shopArchiveText(4, n);
                shopDrawName(q, x2 + (0x80 - shopNameWidth(shopArchiveText(4, n))) / 2, y2, c);
                if (md == 0)
                    formatText(s, "%5d", gShopElementUses[n].price);
                else
                    formatText(s, "%5d", gShopElementUses[n].price / 4);
                shopDrawDigitsWhite(x2 + 0x98, y2, s, gOt + 5);
                m = gShopElements[n].color;
                for (j = 2; j < 8; j++) {
                    if ((m >> j) & 1)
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
    s32 x0 = 0x14;
    s32 y0 = 0x10;
    s32 x1 = 0xC8;
    s32 y1 = 0x188;
    s32 x2 = 0x156;
    s32 y2 = 0xC8;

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
        shopDrawPart(x0, y0, gShopWindowParts[0], 0x87, gOt + 5, 0, 0x808080);
        shopDrawPart(x1, y1, gShopWindowParts[0], 0x8C, gOt + 5, 0, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 0x98), x1 + 0x18, y1 + 0xC, 0x808080);
        shopDrawPart(x2, y2, gShopWindowParts[0], 0x86, gOt + 5, 0, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 0x9A), x2 + 8, y2 + 0xC, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 0x97), x2 + 8, y2 + 0x20, 0x808080);
        formatText(buf2, gFormatPrice, gShopSellCount + gShopSellFromGrids);
        shopDrawDigitsWhite(x2 + 0x30, y2 + 0xE, buf2, gOt + 5);
        shopDrawMoney(x2 + 0x18, y2 + 0x25, shopPrice(gShopSellCount + gShopSellFromGrids) / 4);
        for (i = 0; i < 44; i++) {
            col = 0x808080;
            if (charIsAvailable(i)) {
                x = x0 + 0x14;
                y = y0 + i * 16 + 0xC;
                if (i >= 22) {
                    x = x0 + 0x94;
                    y = y0 + (i - 22) * 16 + 0xC;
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
                    shopDrawCursor(x0 - 4, y0 + gShopCharacter * 16 + 0xD, 1, gOt + 4);
                } else {
                    shopDrawCursor(x0 + 0x7C, y0 + (gShopCharacter - 22) * 16 + 0xD, 1, gOt + 4);
                }
            } else {
                shopDrawCursor(x1 + 2, y1 + 0xD, 1, gOt + 4);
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
s32 shopFrame(s32 a) {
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
    MATRIX m = m0;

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
        cameraUse(&m);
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
s32 traderCountInGrid(s32 ch, s32 item, Element *tab) {
    s32 k = 0;
    s32 n = 0;
    s32 i, j, v;
    u16 *mask = gSave.chars[ch].gridOpen;
    u16 *list = gSave.chars[ch].grid;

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
                            n += gridUsesGet(ch, k);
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
void traderFillUsed(s32 a, Element *b) {
    s32 i, *p;

    i = 0;
    p = gTraderUsedBy;
    do {
        *p++ = traderCountInGrid(i, a, b);
        i++;
    } while (i < 0x2C);
}

/* Number of a color (Element.color), 1 to 6, 0: none. */
s32 traderColorNumber(u8 a0) {
    s32 r = 0;
    s32 i;

    for (i = 2; i < 8; i++) {
        if ((a0 >> i) & 1)
            r = i - 1;
    }
    return r;
}

/* As shopSumUsed; not used. */
s32 traderSumUsed(void) {
    s32 i, sum, *p;

    sum = 0;
    i = 0;
    p = gTraderUsedBy;
    do {
        if (charIsAvailable(i) != 0) {
            sum += *p;
        }
        i++;
        p++;
    } while (i < 0x2C);
    gTraderUsedCount = sum;
    return sum;
}

/* Take away the elements given. */
void traderTakeElements(u8 *a0) {
    s32 i, j, h;

    for (i = 0; i < 0xC0; i++) {
        h = traderListElement(i);
        if (h != 0) {
            for (j = 0; j < a0[i]; j++)
                elementTakeOne(h);
        }
    }
}

/* Make the list of what this trader has. */
void traderMakeItemList(Trade *a0, s16 *a1) {
    s32 i, m;

    gTraderListLength = 0;
    m = -1;
    for (i = 0xBF; i >= 0; i--)
        a1[i] = m;
    for (i = 0; i < 0x10; i++) {
        if (a0->item == 0)
            return;
        if (a0->levels != 0) {
            u16 n = gTraderListLength;

            *a1 = a0->item;
            gTraderListLength = n + 1;
        }
        a1++;
        a0++;
    }
}

/* Make the list of the elements that can be given. */
void traderMakeElementList(s16 *a0) {
    s32 i, m;

    gTraderListLength = 0;
    m = -1;
    for (i = 0xBF; i >= 0; i--)
        a0[i] = m;
    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] != 0) {
            s32 v = gSave.elements[i];

            if (!(gTraderElementUses[v].heals & 0x20)) {
                a0[gTraderListLength] = v;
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
    u8 *p = counts + i;

    do {
        *p = 0;
        i--;
        p--;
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
    s32 x1, y1, x2, y2, r, k;
    u8 *a;
    Trade *p;

    x1 = 0x12C;
    y1 = 0x46;
    x2 = 0x146;
    y2 = 0xC8;
    shopDrawPart(0x12C, 0x46, gShopWindowParts[0], 0x85, gOt + 5, 0, 0x808080);
    shopDrawPart(0x146, 0xC8, gShopWindowParts[0], 0x91, gOt + 5, 0, 0x808080);
    shopDrawText(shopMessage(gMenuTexts, 0x88), 0x134, 0xA6, 0x808080);
    formatText(num, "%9d", traderCountItem(traderChosenItem()));
    shopDrawFontDigits(0x17C, 0xA7, num, gOt + 5, 0x808080);
    p = gTraderTable;
    p += gTraderItem;
    r = traderColorNumber(p->color);
    if (r != 0) {
        shopDrawText(shopMessage(gMenuTexts, r + 0xAA), 0x14E, 0xD2, 0x808080);
        a = shopMessage(gMenuTexts, 0x89);
        shopDrawText(a, shopTextWidth(shopMessage(gMenuTexts, r + 0xAA)) + 0x14E, 0xD2, 0x808080);
    } else {
        shopDrawText(shopMessage(gMenuTexts, 0x8A), 0x14E, 0xD2, 0x808080);
    }
    shopDrawText(shopMessage(gMenuTexts, 0x8B), x2 + 0x30, y2 + 0x1C, 0x808080);
    p = gTraderTable;
    p += gTraderItem;
    formatText(num2, gFormatTraderCount, p->levels);
    shopDrawFontDigits(x2, y2 + 0x1C, num2, gOt + 5, 0x808080);
    k = traderChosenItem() * 3;
    shopDrawName(shopMessage(gTraderTexts, k), x1 + 8, y1 + 0x18, 0x808080);
    shopDrawName(shopMessage(gTraderTexts, k + 1), x1 + 8, y1 + 0x28, 0x808080);
    shopDrawName(shopMessage(gTraderTexts, k + 2), x1 + 8, y1 + 0x38, 0x808080);
}

/* The list of elements to give; those of a wrong color are dark. It does not return a value though declared so. */
s32 traderDrawElements(s32 sel, s32 a) {
    u8 unused[0x18]; /* FAKE: unused stack slot */
    u8 buf[0x20];
    u8 s[0x38];
    s32 i, k2, j, k, y, t, id, col;
    u16 x = 0xA;
    u16 x2 = 0x5A;
    u16 y0 = 0x20;

    shopDrawPart(x, 0x20, gShopWindowParts[0], 0x93, gOt + 5, 0, 0x808080);
    if (gTraderListTop + 0xB < gTraderListLength) {
        listArrowDraw(0x128, 0x133, 0, 1, gShopWindowParts[7]);
    }
    if (gTraderListTop > 0) {
        listArrowDraw(0x128, 0x32, 1, 0, gShopWindowParts[7]);
    }
    for (i = 0; i < 0xB; i++) {
        y = y0 + i * 0x18;
        k2 = i * 0x18 + 0xF;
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
            traderDrawTimes(x2 + 0x9C, t, traderCountFree(id) - gTraderGiven[gTraderListTop + i], col);
            if (gTraderGiven[gTraderListTop + i] != 0) {
                traderDrawNumber(x2 + 0xB4, t, gTraderGiven[gTraderListTop + i], 0x7A6AA5);
            }
            shopDrawName(shopArchiveText(4, id), x2 + (0x80 - shopNameWidth(shopArchiveText(4, id))) / 2, t, col);
            for (j = 2; j < 8; j++) {
                if ((gTraderElements[id].color >> j) & 1) {
                    k = j - 2;
                }
            }
            shopDrawPart(x + 0x36, y0 + k2 + 4, gShopWindowParts[k + 1], 3, gOt + 5, 0, col);
        }
    }
    if (gTraderNamesDrawn < 0xB) {
        lineListChange();
        lineListChange();
        s[0] = 0;
        if (lineListNextShop(s) == 0) {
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
s32 traderDrawItems(s32 sel, s32 a) {
    u8 num[0x10];
    u8 buf[0x38];
    u8 s[0x70];
    s32 x;
    s32 y0 = 0x20;
    s32 y, t, i, id, r, w, col;
    s16 k;

    x = 0x14;
    k = x + 0x20;
    shopDrawPart(x, 0x20, gShopWindowParts[0], 0x90, gOt + 5, 0, 0x808080);
    shopDrawText(shopMessage(gMenuTexts, 0x87), 0x24, 0x2C, 0x808080);
    i = 0;
    col = 0x808080;
    for (; i < 0x10; i++) {
        y = y0 + i * 0x12;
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
        s[0] = 0;
        if (lineListNextShop(s) == 0) {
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
    u8 *p;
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
                    p = &gTraderGiven[gTraderListTop + gTraderLine];
                    if (id != *p) {
                        (*p)++;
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
s32 traderFrame(s32 a) {
    u8 *s;

    switch (gTraderPage) {
    case 2:
        traderGive();
        break;
    case 1:
        traderChoose();
        break;
    case 0:
        shopDrawPart(0x114, 0x84, gShopWindowParts[0], 0x77, gOt + 5, 0, 0x808080);
        s = shopMessage(gMenuTexts, 0x99);
        shopDrawText(s, (0xB8 - shopTextWidth(shopMessage(gMenuTexts, 0x92))) / 2 + 0x114, 0x92, 0x808080);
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

/* Show the picture that is ready; run at each VSync. */
void smithShowPicture(void) {
    s32 field;

    if (gShopUploading != 0 || DrawSync(1) != 0) {
        gSmithPictureReady = 0;
        return;
    }
    do {
        field = GetODE();
    } while (gSmithPictureField == field);
    gSmithPictureField = field;
    PutDispEnv(&gSmithBuffer->disp);
    PutDrawEnv(&gSmithBuffer->draw);
    if (gSmithPictureReady != 0) {
        DrawOTag(&gSmithBuffer->ot[0xFF]);
        gSmithDrawStart = VSync(1);
        gSmithPictureReady = 0;
        return;
    }
    if (gSmithBuffer == &gDrawBuffers[0]) {
        DrawOTag(&gDrawBuffers[1].ot[0xFF]);
    } else {
        DrawOTag(&gDrawBuffers[0].ot[0xFF]);
    }
    gSmithDrawStart = VSync(1);
}

/* Drawing is done: measure the time it took. */
void smithDrawDone(void) {
    gSmithDrawTime = VSync(1) - gSmithDrawStart;
}

/* The smith's main loop. */
void smithLoop(s32 mode) {
    s32 unused[2]; /* FAKE: unused stack slot */
    static const MATRIX m0 = { { { 0x1000, 0, 0 }, { 0, 0x1000, 0 }, { 0, 0, 0x1000 } }, { 0, 0x1F4, 0x200 } }; /* own copy: this was a separate source file */
    MATRIX m = m0;
    void *cb;
    s32 n, i, md;
    Resource *p;
    s32 old;

    fileSetDirectory(9);
    gSmithTexts = memAlloc(fileSize(0xB), 0, 6);
    fileLoad(0xB, gSmithTexts, 0);
    filesWait(0);
    gSmithFaceFile = memAlloc(fileSize(0xC3), 0, 6);
    fileLoad(0xC3, gSmithFaceFile, 0);
    filesWait(0);
    fileOpen(gSmithFaceFile);
    fileUseAll(gSmithFaceFile);
    fileDropAfterDraw(gSmithFaceFile);
    n = 0;
    md = 0;
    p = resourceFind(3, 0x65636166); /* "face" */
    if (p)
        gSmithFaces = resourceData(p);
    cb = smithShowPicture;
    gSmithJob = 0;
    shopLoadPalette();
    ClearOTagR(gDrawBuffers[0].ot, 0x1008);
    ClearOTagR(gDrawBuffers[1].ot, 0x1008);
    gSmithBuffer = &gDrawBuffers[0];
    DrawSync(0);
    gShopUploading = 0;
    old = (s32)DrawSyncCallback(smithDrawDone);
    VSync(0);
    gSmithPictureField = GetODE() == 0;
    vblankCallAdd((s32 *)&cb);
    while (1) {
        if (n >= 3)
            SetDispMask(1);
        i = n & 1;
        gSmithBuffer = &gDrawBuffers[i];
        ClearOTagR(gSmithBuffer->ot, 0x100);
        packetBufferUse(i);
        gOt = gSmithBuffer->ot;
        gOtFront = gSmithBuffer->ot;
        dbgSetOt(&gSmithBuffer->ot[2]);
        cameraUse(&m);
        frameUpdate();
        shopDrawBackground(gOt + 0xFF);
        if (md != 6) {
            shopDrawOrnament(0x48, 0x187, 0x1000, gOt + 9);
            shopDrawOrnament(0xD9, -0x10, 0xCCC, gOt + 9);
        }
        if (smithFrame(0))
            break;
        dbgPadDraw(gDrawBuffers[0].draw.clip.x, gDrawBuffers[0].draw.clip.y, gShopWindowParts[0]);
        dbgTextReset();
        gSmithPictureReady = 1;
        while (gSmithPictureReady)
            ;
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

/* The smith's messages in Japanese, for textQueueAdd, which throws them away in this version. */
void smithSayJapanese(s32 a) {
    textQueueClear();
    switch (a) {
    case 0:
        textQueueAdd("\x82\xC7\x82\xF1\x82\xC8\x82\xB2\x97\x70\x8C\x8F\x82\xC5\x82\xB7\x82\xA9\x81\x48", 0x40); /* What can I do for you? */
        break;
    case 1:
        textQueueAdd("\x89\xBD\x82\xF0", 0x40); /* What */
        textQueueAdd("\x92\x62\x91\xA2\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41); /* will you have forged? */
        break;
    case 2:
        textQueueAdd("\x89\xBD\x82\xF0", 0x40); /* What */
        textQueueAdd("\x95\xAA\x89\xF0\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41); /* will you have taken apart? */
        break;
    case 3:
        textQueueAdd("\x89\xBD\x82\xF0", 0x40); /* What */
        textQueueAdd("\x94\x84\x82\xE8\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41); /* will you sell? */
        break;
    case 16:
        switch (gSmithKind) {
        case 0:
            textQueueAdd("\x82\xC7\x82\xCC\x95\x90\x8A\xED\x82\xF0", 0x40); /* Which weapon */
            break;
        case 1:
            textQueueAdd("\x82\xC7\x82\xCC\x96\x68\x8B\xEF\x82\xF0", 0x40); /* Which armor */
            break;
        case 2:
            textQueueAdd("\x82\xC7\x82\xCC\x83\x41\x83\x4E\x83\x5A\x83\x54\x83\x8A\x81\x5B\x82\xF0", 0x40); /* Which accessory */
            break;
        }
        textQueueAdd("\x8D\xEC\x82\xE8\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41); /* shall I make? */
        break;
    case 17:
        textQueueAdd("\x92\x62\x91\xA2\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x40); /* will you have forged? */
        textQueueAdd("\x81\x40\x81\x40\x82\xCD\x82\xA2", 0x41); /* Yes */
        textQueueAdd("\x81\x40\x81\x40\x82\xA2\x82\xA2\x82\xA6", 0x42); /* No */
        break;
    case 18:
        switch (gSmithKind) {
        case 0:
            textQueueAdd("\x82\xBB\x82\xCC\x95\x90\x8A\xED\x82\xF0\x8D\xEC\x82\xE9\x82\xC9\x82\xCD\x81\x41", 0x40); /* To make that weapon, */
            break;
        case 1:
            textQueueAdd("\x82\xBB\x82\xCC\x96\x68\x8B\xEF\x82\xF0\x8D\xEC\x82\xE9\x82\xC9\x82\xCD\x81\x41", 0x40); /* To make that armor, */
            break;
        case 2:
            textQueueAdd("\x82\xBB\x82\xEA\x82\xF0\x8D\xEC\x82\xE9\x82\xC9\x82\xCD\x81\x41", 0x40); /* To make that, */
            break;
        }
        textQueueAdd("\x91\x66\x8D\xDE\x82\xAA\x91\xAB\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x82\xE6\x81\x42", 0x41); /* there is not enough material. */
        break;
    case 19:
        textQueueAdd("\x82\xA8\x8B\xE0\x82\xAA\x91\xAB\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x82\xE6\x81\x49", 0x40); /* There is not enough money! */
        break;
    case 20:
        textQueueAdd("\x82\xCD\x82\xA2\x81\x41\x82\x50\x92\x9A\x82\xA0\x82\xAA\x82\xE8\x81\x49", 0x40); /* There, all done! */
        textQueueAdd("\x82\xA0\x82\xE8\x82\xAA\x82\xC6\x82\xA4\x82\xB2\x82\xB4\x82\xA2\x82\xDC\x82\xB5\x82\xBD\x81\x42", 0x41); /* Thank you. */
        break;
    case 32:
        switch (gSmithKind) {
        case 0:
            textQueueAdd("\x82\xC7\x82\xCC\x95\x90\x8A\xED\x82\xF0", 0x40); /* Which weapon */
            break;
        case 1:
            textQueueAdd("\x82\xC7\x82\xCC\x96\x68\x8B\xEF\x82\xF0", 0x40); /* Which armor */
            break;
        case 2:
            textQueueAdd("\x82\xC7\x82\xCC\x83\x41\x83\x4E\x83\x5A\x83\x54\x83\x8A\x81\x5B\x82\xF0", 0x40); /* Which accessory */
            break;
        }
        textQueueAdd("\x95\xAA\x89\xF0\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41); /* will you have taken apart? */
        break;
    case 33:
        textQueueAdd("\x95\xAA\x89\xF0\x82\xB5\x82\xC4\x82\xE0\x82\xA2\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81\x48", 0x40); /* Is it all right to take it apart? */
        textQueueAdd("\x81\x40\x81\x40\x82\xCD\x82\xA2", 0x41); /* Yes */
        textQueueAdd("\x81\x40\x81\x40\x82\xA2\x82\xA2\x82\xA6", 0x42); /* No */
        break;
    case 34:
        textQueueAdd("\x91\x95\x94\xF5\x92\x86\x82\xCC\x82\xE0\x82\xCC\x82\xCD", 0x40); /* Things in use */
        textQueueAdd("\x95\xAA\x89\xF0\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x82\xE6", 0x41); /* cannot be taken apart. */
        break;
    case 35:
        textQueueAdd("\x82\xA8\x8B\xE0\x82\xAA\x91\xAB\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x82\xE6\x81\x49", 0x40); /* There is not enough money! */
        break;
    case 36:
        textQueueAdd("\x82\xCD\x82\xA2\x81\x41\x82\x50\x92\x9A\x82\xA0\x82\xAA\x82\xE8\x81\x49", 0x40); /* There, all done! */
        textQueueAdd("\x82\xA0\x82\xE8\x82\xAA\x82\xC6\x82\xA4\x82\xB2\x82\xB4\x82\xA2\x82\xDC\x82\xB5\x82\xBD\x81\x42", 0x41); /* Thank you. */
        textQueueAdd("", 0x42);
        textQueueAdd("\x82\x58\x82\x58\x8C\xC2\x88\xC8\x8F\xE3\x82\xCC", 0x43); /* Material you cannot carry, */
        textQueueAdd("\x8E\x9D\x82\xBF\x82\xAB\x82\xEA\x82\xC8\x82\xA2\x91\x66\x8D\xDE\x82\xCD", 0x44); /* beyond 99, */
        textQueueAdd("\x89\xBA\x8E\xE6\x82\xE8\x82\xB5\x82\xC4\x82\xA8\x82\xAB\x82\xDC\x82\xB5\x82\xBD\x82\xE6\x81\x42", 0x45); /* I have bought from you. */
        break;
    case 48:
        switch (gSmithKind) {
        case 0:
            textQueueAdd("\x82\xC7\x82\xCC\x95\x90\x8A\xED\x82\xF0", 0x40); /* Which weapon */
            break;
        case 1:
            textQueueAdd("\x82\xC7\x82\xCC\x96\x68\x8B\xEF\x82\xF0", 0x40); /* Which armor */
            break;
        case 2:
            textQueueAdd("\x82\xC7\x82\xCC\x83\x41\x83\x4E\x83\x5A\x83\x54\x83\x8A\x81\x5B\x82\xF0", 0x40); /* Which accessory */
            break;
        }
        textQueueAdd("\x94\x84\x82\xE8\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41); /* will you sell? */
        break;
    case 49:
        textQueueAdd("\x82\xA2\x82\xAD\x82\xC2", 0x40); /* How many */
        textQueueAdd("\x94\x84\x82\xE8\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41); /* will you sell? */
        break;
    case 50:
        textQueueAdd("\x91\x95\x94\xF5\x92\x86\x82\xCC\x82\xE0\x82\xCC\x82\xCD", 0x40); /* Things in use */
        textQueueAdd("\x89\xBA\x8E\xE6\x82\xE8\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81\x42\0\0\0", 0x41); /* cannot be sold.; FAKE: the zeros move the next jump table, a source file ended here */
        break;
    }
}

/* Load the tables of the smith. */
void smithLoadTables(s32 mode) {
    gSmithList = memAlloc(0x300, 0, 6);
    fileSetDirectory(9);
    gSmithTables = memAlloc(fileSize(0xBF), 0, 6);
    fileLoad(0xBF, gSmithTables, 0);
    gSmithRecipes = memAlloc(fileSize(0xC0), 0, 6);
    fileLoad(0xC0, gSmithRecipes, 0);
    gSmithItems = memAlloc(fileSize(0xA), 0, 6);
    fileLoad(0xA, gSmithItems, 0);
    gSmithEquipment = memAlloc(fileSize(8), 0, 6);
    fileLoad(8, gSmithEquipment, 0);
    filesWait(0);
    gSmithPage = 0;
    gSmithStep = 0;
    gSmithListTop = 0;
    gSmithTable = gSmithTables + gShopNumber * 0x40;
    smithSayJapanese(0);
}

const NumText gSmithBlankNumber = { 0x20202020, 0x20202020, 0x202020 };

const u8 gSmithFormat3[] = "%3d";

const u8 gSmithFormat3Zeros[] = "%03d";

/* As shopDrawMoney. */
void smithDrawMoney(s32 x, s32 y, s32 n) {
    u8 s0[8];
    u8 s1[8];
    u8 s2[8];
    NumText u = gSmithBlankNumber;
    s32 lo, mid, hi;
    s32 unused[2]; /* FAKE: unused stack slot */

    lo = n % 1000;
    n /= 1000;
    mid = n % 1000;
    n /= 1000;
    hi = n % 1000;
    if (mid == 0 && hi == 0) {
        formatText(s0, gSmithFormat3, lo);
    } else {
        formatText(s0, gSmithFormat3Zeros, lo);
    }
    if (hi == 0) {
        formatText(s1, gSmithFormat3, mid);
    } else {
        formatText(s1, gSmithFormat3Zeros, mid);
    }
    formatText(s2, gSmithFormat3, hi);
    ((u8 *)&u)[8] = s0[0];
    ((u8 *)&u)[9] = s0[1];
    ((u8 *)&u)[10] = s0[2];
    if (mid > 0 || hi > 0) {
        ((u8 *)&u)[7] = ',';
        ((u8 *)&u)[4] = s1[0];
        ((u8 *)&u)[5] = s1[1];
        ((u8 *)&u)[6] = s1[2];
    }
    if (hi > 0) {
        ((u8 *)&u)[3] = ',';
        ((u8 *)&u)[0] = s2[0];
        ((u8 *)&u)[1] = s2[1];
        ((u8 *)&u)[2] = s2[2];
    }
    shopDrawSmallDigitsWhite(x, y, (u8 *)&u, gOt + 4);
    shopDrawPart(x + 0x58, y, gShopWindowParts[0], 0x21, gOt + 4, 0, 0x808080);
}

/* How many of a character's five equipment slots hold this item. */
s32 smithCountOnCharacter(s32 who, s32 id) {
    s32 n = 0;

    if (gSave.chars[who].weapon == id) {
        n++;
    }
    if (gSave.chars[who].armor == id) {
        n++;
    }
    if (gSave.chars[who].accessories[0] == id) {
        n++;
    }
    if (gSave.chars[who].accessories[1] == id) {
        n++;
    }
    if (gSave.chars[who].accessories[2] == id) {
        n++;
    }
    return n;
}

/* How many of an item are in use by all characters. */
s32 smithCountUsed(s32 item) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 0x2C; i++) {
        if (charIsAvailable(i) != 0) {
            n += smithCountOnCharacter(i, item);
        }
    }
    return n;
}

/* How many of an item are not in use. */
s32 smithCountFree(s32 a0) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0x180; i++) {
        if (gSave.items[i] == a0) {
            r = gSave.itemCounts[i];
            break;
        }
    }
    return r;
}

/* The item the cursor is on, 0: none. */
s32 smithChosen(void) {
    s32 v = gSmithList[gSmithListTop + gSmithLine];

    if (v == -1) {
        v = 0;
    }
    return v;
}

/* What it costs to forge the chosen item: for each piece of material a fifth of the price of the last
 * of the first seven kinds in it, 200 if there is none of them but kind 0. */
s32 smithForgePrice(void) {
    s32 tot = 0;
    s32 last = 0;
    s32 i, x;

    for (i = 0; i < 0x20; i++) {
        u8 *p = gSmithRecipes;
        s32 k = smithChosen() << 5;
        s32 v = p[i + k];

        if (v != 0) {
            if (i < 7)
                last = i;
            tot += v;
        }
    }
    if (last == 0) {
        x = 1000;
    } else {
        x = gSmithItems[last].price * 10;
    }
    x /= 5;
    return x * tot;
}

/* Item n of the list, 0: none. */
s32 smithListItem(s32 i) {
    s32 v = gSmithList[i];

    if (v == -1) {
        v = 0;
    }
    return v;
}

/* Make the list of what this smith can make, of one kind. */
void smithMakeForgeList(s16 *a0, s16 *a1, s32 a2) {
    s32 i, m;

    gSmithListLength = 0;
    m = -1;
    for (i = 0x17F; i >= 0; i--)
        a1[i] = m;
    for (i = 0; i < 0x40; i++, a0++) {
        s32 v = *a0;

        if (v == 0)
            break;
        if ((gSmithItems[v].kind & 0xF) == a2) {
            a1[gSmithListLength] = *a0;
            gSmithListLength++;
        }
    }
    if (gSmithListLength < 0xB)
        gSmithListLength = 0xB;
}

/* Make the list of the items of one kind that can be taken apart or sold, also those in use. It does not
 * return a value though declared so. */
s32 smithMakeItemList(s16 *o, s32 m) {
    s32 v[4];
    s32 i, j, k, n, e;

    gSmithListLength = 0;
    e = -1;
    for (i = 0x17F; i >= 0; i--) {
        o[i] = e;
    }
    for (i = 0; i < 0x180; i++) {
        if (gSave.items[i] != 0 && (gSmithItems[gSave.items[i]].kind & 0xF) == m) {
            if (gSmithPage == 0x20) {
                if (gSmithItems[gSave.items[i]].flags & 0x20) {
                    continue;
                }
            } else if (gSmithPage == 0x30) {
                if (gSmithItems[gSave.items[i]].flags & 0x80) {
                    continue;
                }
            }
            o[gSmithListLength] = gSave.items[i];
            gSmithListLength++;
        }
    }
    for (i = 0; i < 0x2C; i++) {
        if (charIsAvailable(i) != 0) {
            switch (m) {
            case 0:
                v[0] = gSave.chars[i].weapon;
                n = 1;
                break;
            case 1:
                v[0] = gSave.chars[i].armor;
                n = 1;
                break;
            case 2:
                v[0] = gSave.chars[i].accessories[0];
                v[1] = gSave.chars[i].accessories[1];
                v[2] = gSave.chars[i].accessories[2];
                n = 3;
                break;
            }
            for (j = 0; j < n; j++) {
                if (v[j] != 0 && !(gSmithItems[v[j]].flags & 0x20)) {
                    for (k = 0; k < gSmithListLength; k++) {
                        if (o[k] == v[j]) {
                            break;
                        }
                    }
                    if (k == gSmithListLength) {
                        gSmithListLength++;
                        o[k] = v[j];
                    }
                }
            }
        }
    }
    if (gSmithListLength < 11) {
        gSmithListLength = 11;
    }
}

/* Draw sign 10 and a number of two digits; not used. */
void smithDrawTimes(s32 x, s32 y, s32 n, s32 col) {
    s32 tens, ones;

    tens = n / 10;
    ones = n - tens * 10;
    shopDrawPart(x, y, gShopDigits, 10, gOt + 5, 0, col);
    if (tens != 0) {
        shopDrawPart(x + 8, y, gShopDigits, tens + 11, gOt + 5, 0, col);
    }
    shopDrawPart(x + 0x10, y, gShopDigits, ones + 11, gOt + 5, 0, col);
}

/* Draw sign 2 and a number of two digits; not used. */
void smithDrawNumber(s32 x, s32 y, s32 n, s32 col) {
    s32 tens, ones;

    tens = n / 10;
    ones = n - tens * 10;
    shopDrawPart(x, y, gShopDigits, 2, gOt + 5, 0, col);
    if (tens != 0) {
        shopDrawPart(x + 8, y, gShopDigits, tens + 11, gOt + 5, 0, col);
    }
    shopDrawPart(x + 0x10, y, gShopDigits, ones + 11, gOt + 5, 0, col);
}

/* Draw "needed / there"; needed = -1: a sign. */
void smithDrawNeeded(s32 x, s32 y, s32 a, s32 b, s32 c) {
    u8 buf[0x10];

    if (a != -1) {
        formatText(buf, gSmithFormat2, a);
        shopDrawSmallDigits(x, y + 2, buf, c, gOt + 5);
    } else {
        shopDrawPart(x + 2, y, gShopWindowParts[0], 0x9E, gOt + 5, 0, c);
    }
    shopDrawPart(x + 0x10, y, gShopWindowParts[0], 0x13, gOt + 5, 0, c);
    formatText(buf, gSmithFormat2, b);
    shopDrawSmallDigits(x + 0x18, y + 2, buf, c, gOt + 5);
}

/* The list of items to forge or take apart. */
void smithDrawList(s32 a0) {
    u8 buf[0x38];
    u8 s[0x38];
    s32 i, x, y, r, t;

    shopDrawPart(0x14, 0x20, gShopWindowParts[0], a0 + 0x9A, gOt + 5, 0, 0x808080);
    shopDrawText(shopMessage(gMenuTexts, 0x8E), 0x1E, 0x144, 0x808080);
    shopDrawText(shopMessage(gMenuTexts, 0x8F), 0x1E, 0x154, 0x808080);
    formatText(buf, gSmithFormat2, smithCountUsed(smithChosen()));
    shopDrawSmallDigits(0xA0, 0x148, buf, 0x808080, gOt + 5);
    x = 0x14;
    formatText(buf, gSmithFormat2, smithCountFree(smithChosen()));
    shopDrawSmallDigits(0xA0, 0x158, buf, 0x808080, gOt + 5);
    if (gSmithListTop + 0xB < gSmithListLength) {
        listArrowDraw(0xD2, 0x12E, 0, 1, gShopWindowParts[7]);
    }
    if (gSmithListTop > 0) {
        listArrowDraw(0xD2, 0x32, 1, 0, gShopWindowParts[7]);
    }
    i = 0;
    y = 0x20;
loop: /* FAKE: a for loop gives other registers */
    t = y + 0x10;
    if (gSmithListTop + i < gSmithListLength) {
        r = smithListItem(gSmithListTop + i);
        if (r > 0) {
            shopDrawName(shopArchiveText(0, r), x + 0x30, t, 0x808080);
        }
        i++;
        y += 0x18;
        if (i < 0xB) {
            goto loop;
        }
    }
    if (textQueueAllDone() != 0 && gSmithNamesDrawn < 0xB) {
        lineListChange();
        lineListChange();
        s[0] = 0;
        if (lineListNextShop(s) == 0) {
            gSmithNamesDrawn = 0xB;
        } else {
            gSmithNamesDrawn = gSmithNamesDrawn + 1;
        }
    }
}

/* The window with the materials of the chosen item; f: 0: just done, without the numbers needed. */
void smithDrawMaterials(s32 f) {
    s32 i, n;
    s32 bx = 0xDC;
    s32 by = 0x20;

    if (gSmithPage == 0x10) {
        shopDrawPart(0xDC, 0x20, gShopWindowParts[0], 0x9D, gOt + 5, 0, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 0x91), 0x174, 0x1C, 0x808080);
        smithDrawMoney(0x174, 0xD8, smithForgePrice());
        shopDrawText(shopMessage(gMenuTexts, 0x90), 0x154, 0xD4, 0x808080);
    } else {
        shopDrawPart(0xDC, 0x20, gShopWindowParts[0], 0x9F, gOt + 5, 0, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 0x93), 0x134, 0x1C, 0x808080);
    }
    for (i = 0, n = 0; i < 0x20; i++) {
        u8 *q = gSmithRecipes;
        s32 c;

        q += i + smithChosen() * 32;
        c = *q;
        if (c != 0) {
            s32 col = 0x808080;
            s32 x = (n & 1) * 0x90;
            s32 y = (n >> 1) * 0x18;
            s32 m = gSmithMaterials[i];

            if (m < c && gSmithPage == 0x10) {
                col = 0x303080;
            }
            shopDrawName(shopArchiveText(0, i) + 1, bx + x + 4, by + y + 0x10, 0x808080);
            if (f == 0) {
                c = -1;
            }
            smithDrawNeeded(bx + x + 0x60, by + y + 0x10, c, m, col);
            n++;
        }
    }
}

/* Weapon of a character. */
s32 smithWeaponOf(s32 c) {
    return gSave.chars[c].weapon;
}

/* Armor of a character. */
s32 smithArmorOf(s32 c) {
    return gSave.chars[c].armor;
}

/* Accessory n of a character. */
s32 smithAccessoryOf(s32 c, s32 n) {
    return gSave.chars[c].accessories[n];
}

/* Can character n use this one? */
static __inline__ s32 bit(s32 id, s32 n) {
    if (n < 32) {
        return (gSmithItems[id].users[0] >> n) & 1;
    }
    return (gSmithItems[id].users[1] >> (n - 32)) & 1;
}

/* All characters: those who cannot use the item are dark, the others get a sign if it is better or worse
 * than theirs, or the same. */
void smithDrawCharacters(s32 x, s32 y) {
    s32 i, j, n, m, k, id, col, a;

    shopDrawPart(x, y, gShopWindowParts[0], 0xAD, gOt + 5, 0, 0x808080);
    n = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 11; j++, n++) {
            s32 sx = x + j * 24;

            col = 0x707070;
            k = gSave.chars[n].portrait + 1;
            id = smithChosen();
            if (charIsAvailable(n) != 0) {
                if (bit(id, n) == 0) {
                    col = 0x303030;
                }
            } else {
                col = 0;
            }
            shopDrawPart(sx, y + i * 24, gSmithFaces, k, gOt + 5, 0, col);
            k = 0;
            id = smithChosen();
            if (id != 0 && col == 0x707070) {
                switch (gSmithItems[id].kind & 0xF) {
                case 0:
                    a = (s16)smithWeaponOf(n);
                    if (a == id) {
                        k = 3;
                    } else if (gSmithEquipment[a].power > gSmithEquipment[id].power) {
                        k = 2;
                    } else if (gSmithEquipment[a].power < gSmithEquipment[id].power) {
                        k = 1;
                    }
                    break;
                case 1:
                    a = (s16)smithArmorOf(n);
                    if (a == id) {
                        k = 3;
                    } else if (gSmithEquipment[a].power > gSmithEquipment[id].power) {
                        k = 2;
                    } else if (gSmithEquipment[a].power < gSmithEquipment[id].power) {
                        k = 1;
                    }
                    break;
                case 2:
                    for (m = 0; m < 3; m++) {
                        if ((s16)smithAccessoryOf(n, m) == id) {
                            k = 3;
                        }
                    }
                    break;
                }
                if (k != 0) {
                    shopDrawPart(sx, y + i * 24, gSmithFaces, k + 0x33, gOt + 4, 0, 0x808080);
                }
            }
        }
    }
}

/* Count the materials. */
void smithCountMaterials(void) {
    s32 i;

    for (i = 0; i < 0x20; i++)
        gSmithMaterials[i] = smithCountFree(i);
}

/* Can the chosen item be forged? 0: yes, 1: not enough material, 2: not enough money. */
s32 smithCheckForge(void) {
    s32 ok = 1;
    s32 i;

    for (i = 0; i < 0x20; i++) {
        u8 *p = gSmithRecipes;
        s32 k = smithChosen() << 5;
        s32 v = p[i + k];

        if (v != 0 && smithCountFree(i) < v)
            ok = 0;
    }
    if (ok)
        return (gSave.money < smithForgePrice()) * 2;
    return 1;
}

/* Forge it. */
s32 smithDoForge(void) {
    s32 i, j, n;

    for (i = 0; i < 0x20; i++) {
        u8 *p = gSmithRecipes;
        s32 k = smithChosen() << 5;

        n = p[i + k];
        if (n != 0) {
            for (j = 0; j < n; j++)
                equipmentTakeOne(i);
        }
    }
    equipmentAddOne(smithChosen());
    smithCountMaterials();
    gSave.money -= smithForgePrice();
    return 1;
}

const u8 gSmithFormat2[] = "%2d";

/* Forging: 0: choose an item, 1: sure?, 2, 3: not enough material or money, 4: done. */
void smithForge(void) {
    u8 *s;
    s32 x, y;

    smithDrawList(gSmithKind);
    gShopUploading = 1;
    textQueueStepNoWait();
    DrawSync(0);
    gShopUploading = 0;
    x = 0x14;
    y = 0x20;
    switch (gSmithStep) {
    case 0:
        s = shopMessage(gMenuTexts, gSmithKind + 0x11);
        shopDrawText(s, gSmithMessageX, gSmithMessageY, 0x808080);
        smithDrawCharacters(0xE6, 0x13A);
        smithDrawMaterials(1);
        shopDrawCursor(x + 10, y + gSmithLine * 24 + 0x10, 1, gOt + 4);
        if (PAD.repeat & PAD_UP) {
            if (gSmithNamesDrawn == 0xB) {
                shopSound(1);
                gSmithNamesDrawn = 0xB;
                if (--gSmithLine < 0) {
                    if (--gSmithListTop >= 0) {
                        gSmithNamesDrawn = 0;
                        lineListUp();
                    } else {
                        gSmithListTop = 0;
                    }
                    gSmithLine = 0;
                }
            }
        }
        if (PAD.repeat & PAD_DOWN) {
            if (gSmithNamesDrawn == 0xB) {
                shopSound(1);
                gSmithNamesDrawn = 0xB;
                if (++gSmithLine >= 0xB) {
                    if (++gSmithListTop <= gSmithListLength - 0xB) {
                        gSmithNamesDrawn = 0;
                        lineListDown();
                    } else {
                        gSmithListTop = gSmithListLength - 0xB;
                    }
                    gSmithLine = 0xA;
                } else if (smithChosen() == 0) {
                    gSmithLine--;
                }
            }
        }
        if (PAD.pressed & PAD_OK) {
            if (gSmithNamesDrawn == 0xB) {
                shopSound(8);
                switch (smithCheckForge()) {
                case 0:
                    gSmithAnswerNo = 1;
                    gSmithStep = 1;
                    break;
                case 1:
                    gSmithMessageFrames = 0x78;
                    gSmithStep = 2;
                    break;
                case 2:
                    gSmithMessageFrames = 0x78;
                    gSmithStep = 3;
                    break;
                }
                smithSayJapanese(gSmithStep + 0x10);
            }
        }
        if (PAD.pressed & PAD_CANCEL) {
            gSmithPage = 1;
            shopSound(6);
            smithSayJapanese(0);
        }
        break;
    case 1:
        s = shopMessage(gMenuTexts, 0x14);
        shopDrawText(s, gSmithMessageX, gSmithMessageY, 0x808080);
        smithDrawMaterials(1);
        shopDrawCursor(x + 10, y + gSmithLine * 24 + 0x10, 0, gOt + 4);
        shopDrawCursor(gSmithMessageX, gSmithMessageY + gSmithAnswerNo * 16 + 0x16, 1, gOt + 4);
        if (PAD.pressed & (PAD_UP | PAD_DOWN)) {
            gSmithAnswerNo = (gSmithAnswerNo + 1) & 1;
        }
        if (PAD.pressed & PAD_OK) {
            if (gSmithAnswerNo == 0) {
                shopSound(0xBF);
                smithDoForge();
                gSmithMessageFrames = 0x78;
                gSmithStep = 4;
            } else {
                shopSound(6);
                gSmithStep = 0;
            }
            smithSayJapanese(gSmithStep + 0x10);
        }
        break;
    case 2:
    case 3:
        if (gSmithStep == 2) {
            s = shopMessage(gMenuTexts, gSmithKind + 0x15);
            shopDrawText(s, gSmithMessageX, gSmithMessageY, 0x808080);
        } else {
            s = shopMessage(gMenuTexts, 0x18);
            shopDrawText(s, gSmithMessageX, gSmithMessageY, 0x808080);
        }
        smithDrawMaterials(1);
        shopDrawCursor(x + 10, y + gSmithLine * 24 + 0x10, 1, gOt + 4);
        gSmithMessageFrames -= gFrames;
        if (gSmithMessageFrames <= 0) {
            gSmithStep = 0;
            smithSayJapanese(0x10);
        }
        break;
    case 4:
        s = shopMessage(gMenuTexts, 0x19);
        shopDrawText(s, gSmithMessageX, gSmithMessageY, 0x808080);
        smithDrawMaterials(0);
        shopDrawCursor(x + 10, y + gSmithLine * 24 + 0x10, 1, gOt + 4);
        gSmithMessageFrames -= gFrames;
        if (gSmithMessageFrames <= 0) {
            gSmithStep = 0;
            smithSayJapanese(0x10);
        }
        break;
    }
}

const s32 jtbl_801DF794_pad = 0; /* aligns the next jump table */

/* Can the chosen item be taken apart? 0: yes, 1: no, all are in use. */
s32 smithCheckTakeApart(void) {
    return smithCountFree(smithChosen()) < 1;
}

/* Take it apart: all its materials come back. What goes beyond 99 is sold for a quarter. */
s32 smithDoTakeApart(void) {
    s32 i, j, n, x;
    u8 *p;

    gSmithSoldRest = 0;
    for (i = 0; i < 0x20; i++) {
        p = gSmithRecipes;
        p += i + smithChosen() * 32;
        n = *p;
        if (n != 0) {
            x = n + smithCountFree(i) - 0x63;
            if (x > 0) {
                x = x * gSmithItems[i].price * 10;
                gSave.money += x / 4;
                gSmithSoldRest = 1;
            }
            for (j = 0; j < n; j++) {
                equipmentAddOne(i);
            }
        }
    }
    equipmentTakeOne(smithChosen());
    smithCountMaterials();
    return 1;
}

/* Taking apart: 0: choose an item, 1: sure?, 2, 3: not possible, 4: done. */
void smithTakeApart(void) {
    s32 x, y;
    u8 *s;

    smithDrawList(gSmithKind);
    gShopUploading = 1;
    textQueueStepNoWait();
    DrawSync(0);
    gShopUploading = 0;
    x = 0x14;
    y = 0x20;
    switch (gSmithStep) {
    case 0:
        shopDrawText(shopMessage(gMenuTexts, gSmithKind + 0x1A), gSmithMessageX, gSmithMessageY, 0x808080);
        smithDrawMaterials(1);
        shopDrawCursor(x | 0xA, y + gSmithLine * 24 + 0x10, 1, gOt + 4);
        if ((PAD.repeat & PAD_UP) && gSmithNamesDrawn == 11) {
            shopSound(1);
            gSmithNamesDrawn = 11;
            gSmithLine--;
            if (gSmithLine < 0) {
                gSmithListTop--;
                if (gSmithListTop >= 0) {
                    gSmithNamesDrawn = 0;
                    lineListUp();
                } else {
                    gSmithListTop = 0;
                }
                gSmithLine = 0;
            }
        }
        if ((PAD.repeat & PAD_DOWN) && gSmithNamesDrawn == 11) {
            shopSound(1);
            gSmithNamesDrawn = 11;
            gSmithLine++;
            if (gSmithLine >= 11) {
                gSmithListTop++;
                if (gSmithListTop <= gSmithListLength - 11) {
                    gSmithNamesDrawn = 0;
                    lineListDown();
                } else {
                    gSmithListTop = gSmithListLength - 11;
                }
                gSmithLine = 10;
            } else if (smithChosen() == 0) {
                gSmithLine--;
            }
        }
        if ((PAD.pressed & PAD_OK) && gSmithNamesDrawn == 11) {
            shopSound(8);
            switch (smithCheckTakeApart()) {
            case 0:
                gSmithAnswerNo = 1;
                gSmithStep = 1;
                break;
            case 1:
                gSmithMessageFrames = 0x78;
                gSmithStep = 2;
                break;
            case 2:
                gSmithMessageFrames = 0x78;
                gSmithStep = 3;
                break;
            }
            smithSayJapanese(gSmithStep + 0x20);
        }
        if (PAD.pressed & PAD_CANCEL) {
            gSmithPage = 2;
            shopSound(6);
            smithSayJapanese(0);
        }
        break;
    case 1:
        shopDrawText(shopMessage(gMenuTexts, 0x1D), gSmithMessageX, gSmithMessageY, 0x808080);
        smithDrawMaterials(1);
        shopDrawCursor(x | 0xA, y + gSmithLine * 24 + 0x10, 0, gOt + 4);
        shopDrawCursor(gSmithMessageX, gSmithMessageY + gSmithAnswerNo * 16 + 0x16, 1, gOt + 4);
        if (PAD.pressed & (PAD_UP | PAD_DOWN)) {
            gSmithAnswerNo = (gSmithAnswerNo + 1) & 1;
        }
        if (PAD.pressed & PAD_OK) {
            if (gSmithAnswerNo == 0) {
                shopSound(0xBF);
                smithDoTakeApart();
                smithMakeItemList(gSmithList, gSmithKind);
                lineListAllNew();
                gSmithNamesDrawn = 0;
                gSmithMessageFrames = 0x78;
                gSmithStep = 4;
            } else {
                shopSound(6);
                gSmithStep = 0;
            }
            smithSayJapanese(gSmithStep + 0x20);
        }
        break;
    case 2:
    case 3:
        if (gSmithStep == 2) {
            s = shopMessage(gMenuTexts, 0x1E);
        } else {
            s = shopMessage(gMenuTexts, 0x18);
        }
        shopDrawText(s, gSmithMessageX, gSmithMessageY, 0x808080);
        smithDrawMaterials(1);
        shopDrawCursor(x | 0xA, y + gSmithLine * 24 + 0x10, 1, gOt + 4);
        gSmithMessageFrames -= gFrames;
        if (gSmithMessageFrames <= 0) {
            gSmithStep = 0;
            smithSayJapanese(0x20);
        }
        break;
    case 4:
        shopDrawText(shopMessage(gMenuTexts, 0x1F), gSmithMessageX, gSmithMessageY, 0x808080);
        smithDrawMaterials(0);
        shopDrawCursor(x | 0xA, y + gSmithLine * 24 + 0x10, 1, gOt + 4);
        gSmithMessageFrames -= gFrames;
        if (gSmithMessageFrames <= 0) {
            gSmithStep = 0;
            smithSayJapanese(0x20);
        }
        if (gSmithSoldRest) {
            shopDrawText(shopMessage(gMenuTexts, 0x20), gSmithMessageX, gSmithMessageY + 0x40, 0x808080);
        }
        break;
    }
}

/* Price of n of the chosen item. */
s32 smithPrice(s32 n) {
    s32 v = gSmithItems[((s32 (*)(s32))smithChosen)(n)].price;
    s32 m = n * 10;

    return v * m;
}

/* The list of items to sell. It does not return a value though declared so. */
s32 smithDrawSellList(s32 a0) {
    u8 buf[0x28];
    u8 s[0x70];
    s32 i, x, y, r, t;
    u8 *fmt;

    shopDrawPart(0x14, 0x20, gShopWindowParts[0], a0 + 0xA0, gOt + 5, 0, 0x808080);
    x = 0x14;
    if (gSmithListTop + 0xB < gSmithListLength) {
        listArrowDraw(0x11C, 0x138, 0, 1, gShopWindowParts[7]);
    }
    if (gSmithListTop > 0) {
        listArrowDraw(0x11C, 0x32, 1, 0, gShopWindowParts[7]);
    }
    for (i = 0, fmt = "%6d", y = 0x20; i < 0xB; i++, y += 0x18) {
        t = y + 0x10;
        if (gSmithListTop + i >= gSmithListLength) {
            break;
        }
        r = smithListItem(gSmithListTop + i);
        if (r > 0) {
            shopDrawName(shopArchiveText(0, r), x + 0x30, t, 0x808080);
            formatText(buf, fmt, (gSmithItems[r].price * 10) / 4);
            shopDrawDigitsWhite(x + 0xB0, y + 0x12, buf, gOt + 4);
        }
    }
    if (textQueueAllDone() != 0) {
        if (gSmithNamesDrawn < 0xB) {
            lineListChange();
            lineListChange();
            s[0] = 0;
            if (lineListNextShop(s) == 0) {
                gSmithNamesDrawn = 0xB;
            } else {
                gSmithNamesDrawn = gSmithNamesDrawn + 1;
            }
        } else if (gSmithNamesDrawn < 0xE) {
            gSmithNamesDrawn = gSmithNamesDrawn + 1;
        }
    }
}

/* The window about the chosen item: how many there are, what it is. */
void smithDrawInfo(void) {
    u8 buf[0x10];
    s32 n;

    shopDrawPart(0x126, 0x46, gShopWindowParts[0], 0x85, gOt + 5, 0, 0x808080);
    shopDrawText(shopMessage(gMenuTexts, 0x8E), 0x12E, 0x9D, 0x808080);
    shopDrawText(shopMessage(gMenuTexts, 0x8F), 0x12E, 0xAF, 0x808080);
    formatText(buf, gSmithFormat2, smithCountUsed(smithChosen()));
    shopDrawSmallDigits(0x1AE, 0xA1, buf, 0x808080, gOt + 5);
    formatText(buf, gSmithFormat2, smithCountFree(smithChosen()));
    shopDrawSmallDigits(0x1AE, 0xB3, buf, 0x808080, gOt + 5);
    n = smithChosen() * 3;
    shopDrawName(shopMessage(gSmithTexts, n), 0x12E, 0x5E, 0x808080);
    shopDrawName(shopMessage(gSmithTexts, n + 1), 0x12E, 0x6E, 0x808080);
    shopDrawName(shopMessage(gSmithTexts, n + 2), 0x12E, 0x7E, 0x808080);
}

/* Selling: 0: choose an item, 1: how many, 2: all are in use. */
void smithSell(void) {
    u8 buf[8];

    smithDrawSellList(gSmithKind);
    smithDrawInfo();
    gShopUploading = 1;
    textQueueStepNoWait();
    DrawSync(0);
    gShopUploading = 0;
    switch (gSmithStep) {
    case 0:
        shopDrawText(shopMessage(gMenuTexts, gSmithKind + 0x21), gSmithMessageX, gSmithMessageY, 0x808080);
        shopDrawCursor(0x1E, gSmithLine * 24 + 0x30, 1, gOt + 4);
        if ((PAD.repeat & PAD_UP) && gSmithNamesDrawn >= 11) {
            shopSound(1);
            gSmithNamesDrawn = 11;
            gSmithLine--;
            if (gSmithLine < 0) {
                gSmithListTop--;
                if (gSmithListTop >= 0) {
                    gSmithNamesDrawn = 0;
                    lineListUp();
                } else {
                    gSmithListTop = 0;
                }
                gSmithLine = 0;
            }
        }
        if ((PAD.repeat & PAD_DOWN) && gSmithNamesDrawn >= 11) {
            shopSound(1);
            gSmithNamesDrawn = 11;
            gSmithLine++;
            if (gSmithLine >= 11) {
                gSmithListTop++;
                if (gSmithListTop <= gSmithListLength - 11) {
                    gSmithNamesDrawn = 0;
                    lineListDown();
                } else {
                    gSmithListTop = gSmithListLength - 11;
                }
                gSmithLine = 10;
            } else if (smithChosen() == 0) {
                gSmithLine--;
            }
        }
        if ((PAD.pressed & PAD_OK) && gSmithNamesDrawn >= 11) {
            if (smithCountFree(smithChosen())) {
                shopSound(8);
                gSmithStep = 1;
                gSmithSellCount = 0;
            } else {
                shopSound(0x18);
                gSmithStep = 2;
                gSmithMessageFrames = 0x78;
            }
            smithSayJapanese(gSmithStep + 0x30);
        }
        if (PAD.pressed & PAD_CANCEL) {
            gSmithPage = 3;
            shopSound(6);
            smithSayJapanese(0);
        }
        break;
    case 1:
        shopDrawText(shopMessage(gMenuTexts, 0x24), gSmithMessageX, gSmithMessageY, 0x808080);
        shopDrawCursor(0x1E, gSmithLine * 24 + 0x30, 0, gOt + 4);
        shopDrawPart(0x156, 0xC8, gShopWindowParts[0], 0x86, gOt + 5, 0, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 0x9A), 0x15E, 0xD4, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 0x97), 0x15E, 0xE8, 0x808080);
        formatText(buf, gSmithFormat2, gSmithSellCount);
        shopDrawDigitsWhite(0x19E, 0xD6, buf, gOt + 5);
        smithDrawMoney(0x16E, 0xED, smithPrice(gSmithSellCount) / 4);
        if (PAD.pressed & PAD_OK) {
            shopSound(5);
            gSave.money += smithPrice(gSmithSellCount) / 4;
            while (--gSmithSellCount != -1) {
                equipmentTakeOne(smithChosen());
            }
            smithMakeItemList(gSmithList, gSmithKind);
            lineListStart(0x10, 0xB);
            lineListAllNew();
            gSmithNamesDrawn = 0;
            gSmithSellCount = 0;
            gSmithStep = 0;
            smithSayJapanese(0x30);
        }
        if (PAD.pressed & PAD_CANCEL) {
            gSmithStep = 0;
            shopSound(6);
        }
        if (PAD.repeat & PAD_UP) {
            gSmithSellCount += 10;
            shopSound(1);
        }
        if (PAD.repeat & PAD_DOWN) {
            gSmithSellCount -= 10;
            shopSound(1);
        }
        if (PAD.repeat & PAD_LEFT) {
            gSmithSellCount -= 1;
            shopSound(1);
        }
        if (PAD.repeat & PAD_RIGHT) {
            gSmithSellCount += 1;
            shopSound(1);
        }
        if (gSmithSellCount <= 0) {
            gSmithSellCount = 1;
        }
        if (gSmithSellCount > smithCountFree(smithChosen())) {
            gSmithSellCount = smithCountFree(smithChosen());
        }
        break;
    case 2:
        shopDrawText(shopMessage(gMenuTexts, 0x25), gSmithMessageX, gSmithMessageY, 0x808080);
        gSmithMessageFrames -= gFrames;
        if (gSmithMessageFrames <= 0) {
            gSmithStep = 0;
            smithSayJapanese(0x30);
        }
        break;
    }
}

/* One frame of the smith; 1: leave. */
s32 smithFrame(s32 a) {
    s32 x = 0x114;
    s32 y = 0x84;

    switch (gSmithPage) {
    case 0x30:
        smithSell();
        goto draw;
    case 0x20:
        smithTakeApart();
        goto draw;
    case 0x10:
        smithForge();
    draw:
        columnInactive();
        smithDrawColumn(gSmithKind, 1, gOt + 6, 5);
        break;
    case 1:
    case 2:
    case 3:
        shopDrawPart(x, y, gShopWindowParts[0], 0x77, gOt + 5, 0, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 0x92), x + (0xB8 - shopTextWidth(shopMessage(gMenuTexts, 0x92))) / 2, y + 0xE, 0x808080);
        textQueueStepNoWait();
        switch (gSmithPage) {
        case 1:
            shopDrawText(shopMessage(gMenuTexts, 0xE), gSmithMessageX, gSmithMessageY, 0x808080);
            break;
        case 2:
            shopDrawText(shopMessage(gMenuTexts, 0xF), gSmithMessageX, gSmithMessageY, 0x808080);
            break;
        case 3:
            shopDrawText(shopMessage(gMenuTexts, 0x10), gSmithMessageX, gSmithMessageY, 0x808080);
            break;
        }
        columnActive();
        smithDrawColumn(gSmithKind, 1, gOt + 6, 5);
        if (PAD.repeat & PAD_UP) {
            shopSound(1);
            if (--gSmithKind < 0) {
                gSmithKind = 2;
            }
        }
        if (PAD.repeat & PAD_DOWN) {
            shopSound(1);
            if (++gSmithKind >= 3) {
                gSmithKind = 0;
            }
        }
        if (PAD.pressed & PAD_OK) {
            shopSound(8);
            lineListStart(0x10, 0xB);
            lineListAllNew();
            gSmithNamesDrawn = 0;
            gSmithStep = 0;
            gSmithLine = 0;
            gSmithListTop = 0;
            gSmithSellCount = 0;
            gSmithPage = gSmithJob * 0x10 + 0x10;
            if (gSmithJob == 0) {
                smithMakeForgeList(gSmithTable, gSmithList, gSmithKind);
            } else {
                smithMakeItemList(gSmithList, gSmithKind);
            }
            smithSayJapanese(gSmithPage);
            smithCountMaterials();
        }
        if (PAD.pressed & PAD_CANCEL) {
            shopSound(6);
            gSmithPage = 0;
            smithSayJapanese(0);
        }
        break;
    case 0:
        shopDrawPart(x, y, gShopWindowParts[0], 0x77, gOt + 5, 0, 0x808080);
        shopDrawText(shopMessage(gMenuTexts, 0x92), x + (0xB8 - shopNameWidth(shopMessage(gMenuTexts, 0x92))) / 2, y + 0xE, 0x808080);
        textQueueStepNoWait();
        shopDrawText(shopMessage(gMenuTexts, 0xD), gSmithMessageX, gSmithMessageY, 0x808080);
        columnActive();
        smithDrawColumn(gSmithJob, 0, gOt + 6, 5);
        if (PAD.repeat & PAD_UP) {
            shopSound(1);
            if (--gSmithJob < 0) {
                gSmithJob = 2;
            }
        }
        if (PAD.repeat & PAD_DOWN) {
            shopSound(1);
            if (++gSmithJob >= 3) {
                gSmithJob = 0;
            }
        }
        if (PAD.pressed & PAD_OK) {
            shopSound(8);
            gSmithPage = gSmithJob + 1;
            smithSayJapanese(gSmithPage);
            gSmithKind = 0;
        }
        if (PAD.pressed & PAD_CANCEL) {
            shopSound(6);
            memFree(gSmithTexts);
            memFree(gSmithList);
            memFree(gSmithItems);
            memFree(gSmithRecipes);
            memFree(gSmithTables);
            memFree(gSmithEquipment);
            fileClose(gSmithFaceFile);
            memFree(gSmithFaceFile);
            return 1;
        }
        break;
    }
    shopDrawColumn(gSmithJob, gOt + 6, 4);
    return 0;
}

/* Copy one of the four extra letters into the picture of a text. */
void shopExtraLetter(s32 col, u8 *dst, s32 blk) {
    s32 i, *d, *s;

    s = gShopExtraLetters;
    d = (s32 *)(dst + col * 8);
    i = 0;
    s += 0x10;
    s = (s32 *)((u8 *)s + (blk << 7));
    do {
        *d++ = *s++;
        i++;
        *d = *s++;
        d += 15;
    } while (i < 15);
}

/* Draw a letter of the BIOS font (16 x 15) into the picture of a text, with a shadow. */
void shopMakeGlyph(s32 col, u16 *buf, u16 *src) {
    u16 *d, *s;
    s32 i, j, k;

    s = src;
    d = buf + col * 4;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            *d++ = 0;
        }
        d += 28;
    }
    d = buf + col * 4;
    d += 32;
    for (i = 0; i < 15; i++) {
        for (j = 7; j >= 4; j--) {
            k = j + 1;
            *d |= (((*src >> k) & 1) * 2) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 3; j >= 0; j--) {
            k = j + 1;
            *d |= (((*src >> k) & 1) * 2) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 15; j >= 12; j--) {
            k = j + 1;
            if (j == 15) {
                k = 0;
            }
            *d |= (((*src >> k) & 1) * 2) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 11; j >= 8; j--) {
            k = j + 1;
            *d |= (((*src >> k) & 1) * 2) << ((3 - (j & 3)) * 4);
        }
        d += 29;
        src++;
    }
    src = s;
    d = buf + col * 4;
    for (i = 0; i < 15; i++) {
        for (j = 7; j >= 4; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 3; j >= 0; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 15; j >= 12; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 11; j >= 8; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d += 29;
        src++;
    }
}

/* Upload the colors of the Japanese texts and make those of the grey font. */
void shopLoadPalette(void) {
    u16 clut[0x40];
    RECT r;

    setRECT(&r, 0x310, 0xC8, 4, 1);
    clut[0] = 0;
    clut[1] = 0x5694;
    clut[2] = 0x2529;
    clut[3] = 0x5694;
    LoadImage(&r, clut);
    DrawSync(0);
    shopGreyPalette();
}

/* Width of a name. */
s32 shopNameWidth(u8 *s) {
    s32 w;
    u8 c;
    FontLetter *g;

    w = 0;
    c = *s;
    if (c != 0) {
        do {
            if ((u8)(c - 0x21) < 0x9D || c == 0xDB) {
                if (c == 0xDB) {
                    g = (FontLetter *)(gMenuFont->letters[3] + (s32)gMenuFont);
                } else {
                    g = (FontLetter *)(gMenuFont->letters[*s - 0x21] + (s32)gMenuFont);
                }
                if (g->pieces != 0) {
                    w += g->x + g->w + 1;
                } else {
                    w += 4;
                }
            } else {
                w += 4;
            }
            s++;
            c = *s;
        } while (c != 0);
    }
    return w;
}

/* Copy the font's colors one line down, all grey but the first two. */
void shopGreyPalette(void) {
    RECT rect;
    u16 clut, *src, *dst, *s, *d;
    s32 i, r, g, b;

    clut = ((FontLetter *)(gMenuFont->letters[0] + (u32)gMenuFont))->clut;
    rect.x = (clut & 0x3F) * 16;
    rect.y = clut >> 6;
    src = memAlloc(0x20, 1, 6);
    dst = memAlloc(0x20, 1, 6);
    rect.w = 16;
    rect.h = 1;
    StoreImage(&rect, src);
    DrawSync(0);
    i = 0;
    d = dst;
    s = src;
    for (; i < 16; i++) {
        b = (*s >> 10) & 0x1F;
        g = (*s >> 5) & 0x1F;
        r = *s & 0x1F;
        if (i >= 2) {
            b = 10;
            g = 10;
            r = 10;
        }
        *d = (b << 10) | (g << 5) | r;
        d++;
        s++;
    }
    rect.y++;
    LoadImage(&rect, dst);
    DrawSync(0);
    memFree(src);
    memFree(dst);
}

/* Draw a letter. */
void shopDrawLetter(s32 x, s32 y, FontLetter *e, void *ot, s32 cy, s32 col) {
    u32 cl = e->clut;
    POLY_FT4 *p = (POLY_FT4 *)gPacket;

    gPacket = (u8 *)(p + 1);
    setXY4(p, e->x + x, e->y + y, e->w + (e->x + x), e->y + y, e->x + x, e->h + (e->y + y), e->w + (e->x + x), e->h + (e->y + y));
    setUV4(p, e->u, e->v, e->u + e->w, e->v, e->u, e->v + e->h, e->u + e->w, e->v + e->h);
    *(s32 *)&p->r0 = col;
    p->clut = (((cl >> 6) + cy) << 6) | (cl & 0x3F);
    p->tpage = e->tpage;
    setPolyFT4(p);
    AddPrim(ot, p);
}

/* Draw a name (in the game's own letters); returns its width. */
s32 shopDrawName(u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    FontLetter *g;
    s32 w = 0;
    s32 flag = 0;
    s32 t;

    if (col == 0x404041) {
        col = 0x808080;
        flag = 1;
    }
    *(u8 *)&col = (*(u8 *)&col * gShopBrightness) / 128;
    c = (u8 *)&col;
    c[1] = (c[1] * gShopBrightness) / 128;
    c[2] = (c[2] * gShopBrightness) / 128;
    while (*s != 0) {
        if ((u8)(*s - 0x21) < 0x9D || *s == 0xDB) {
            if (*s == 0xDB) {
                g = (FontLetter *)(gMenuFont->letters[3] + (u32)gMenuFont);
            } else {
                g = (FontLetter *)(gMenuFont->letters[*s - 0x21] + (u32)gMenuFont);
            }
            if (g->pieces != 0) {
                shopDrawLetter(x + w, y, g, gOt + 4, flag, col);
                t = w + 1;
                w = t + (g->x + g->w);
            } else {
                w += 4;
            }
        } else {
            w += 4;
        }
        if (*s >= 0xF1) {
            s++;
        }
        s++;
    }
    return w;
}

/* Width of a text. */
s32 shopTextWidth(const u8 *str) {
    const u8 *s = str;
    FontLetter *p;
    s32 w = 0;
    s32 g, t;

    while (*s != 0) {
        if (*s == 9) {
            s++;
            w = 0x80;
        } else {
            if (*s != 0xD && *s != 0xA) {
                g = -1;
                if (*s == 0x81 && s[1] == 0x67) {
                    g = 0x5E;
                    s++;
                } else if (*s == 0x81 && s[1] == 0x68) {
                    g = 0x5F;
                    s++;
                } else if (*s == 0x81 && s[1] == 0x9B) {
                    g = 0xA0;
                    s++;
                } else if ((*s == 0x81 && s[1] == 0x7E) || (*s == 0x82 && s[1] == 0x77)) {
                    g = 0x96;
                    s++;
                } else if ((u8)(*s - 0x30) < 10) {
                    g = *s - 0x28;
                } else if ((u8)(*s - 0x41) < 26) {
                    g = *s - 0x2F;
                } else if ((u8)(*s - 0x61) < 26) {
                    g = *s - 0x35;
                } else {
                    switch (*s) {
                    case 0x3D:
                        g = 0x46;
                        break;
                    case 0x21:
                        g = 0x47;
                        break;
                    case 0x22:
                        g = 0x48;
                        break;
                    case 0x24:
                        g = 0x49;
                        break;
                    case 0x25:
                        g = 0x4A;
                        break;
                    case 0x26:
                        g = 0x4B;
                        break;
                    case 0x2A:
                        g = 0x4C;
                        break;
                    case 0x3A:
                        g = 0x4D;
                        break;
                    case 0x3F:
                        g = 0x4E;
                        break;
                    case 0x5F:
                        g = 0x4F;
                        break;
                    case 0x5B:
                        g = 0x50;
                        break;
                    case 0x5D:
                        g = 0x51;
                        break;
                    case 0xA1:
                        g = 0x52;
                        break;
                    case 0x27:
                        g = 0x53;
                        break;
                    case 0x28:
                        g = 1;
                        break;
                    case 0x29:
                        g = 2;
                        break;
                    case 0x2D:
                        g = 3;
                        break;
                    case 0x2C:
                        g = 4;
                        break;
                    case 0x2B:
                        g = 5;
                        break;
                    case 0x2E:
                        g = 6;
                        break;
                    case 0x2F:
                        g = 7;
                        break;
                    }
                }
                if (g >= 0) {
                    p = (FontLetter *)(gMenuFont->letters[g - 1] + (u32)gMenuFont);
                    if (p->pieces != 0) {
                        t = w + 1;
                        w = t + (p->x + p->w);
                    } else {
                        w += 4;
                    }
                } else {
                    w += 4;
                }
            }
            s++;
        }
    }
    return w;
}

const s32 gShopTablePad = 0; /* aligns the next jump table */

/* Draw a text (ASCII with tabs, line breaks and some signs); returns its width. */
s32 shopDrawText(const u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    FontLetter *p;
    s32 w = 0;
    s32 h = 0;
    s32 g, t;

    *(u8 *)&col = (*(u8 *)&col * gShopBrightness) / 128;
    c = (u8 *)&col;
    c[1] = (c[1] * gShopBrightness) / 128;
    c[2] = (c[2] * gShopBrightness) / 128;
    while (*s != 0) {
        if (*s == 0x20) {
            s++;
            w += 4;
        } else if (*s == 9) {
            s++;
            w += 0x80;
        } else if (*s == 0xD || *s == 0xA) {
            s++;
            w = 0;
            h += 0x12;
        } else {
            g = -1;
            if (*s == 0x81 && s[1] == 0x67) {
                g = 0x5E;
                s++;
            } else if (*s == 0x81 && s[1] == 0x68) {
                g = 0x5F;
                s++;
            } else if (*s == 0x81 && s[1] == 0x9B) {
                g = 0x9F;
                s++;
            } else if ((*s == 0x81 && s[1] == 0x7E) || (*s == 0x82 && s[1] == 0x77)) {
                g = 0x96;
                s++;
            } else if ((u8)(*s - 0x30) < 10) {
                g = *s - 0x28;
            } else if ((u8)(*s - 0x41) < 26) {
                g = *s - 0x2F;
            } else if ((u8)(*s - 0x61) < 26) {
                g = *s - 0x35;
            } else {
                switch (*s) {
                case 0x3D:
                    g = 0x46;
                    break;
                case 0x21:
                    g = 0x47;
                    break;
                case 0x22:
                    g = 0x48;
                    break;
                case 0x24:
                    g = 0x49;
                    break;
                case 0x25:
                    g = 0x4A;
                    break;
                case 0x26:
                    g = 0x4B;
                    break;
                case 0x2A:
                    g = 0x4C;
                    break;
                case 0x3A:
                    g = 0x4D;
                    break;
                case 0x3F:
                    g = 0x4E;
                    break;
                case 0x5F:
                    g = 0x4F;
                    break;
                case 0x5B:
                    g = 0x50;
                    break;
                case 0x5D:
                    g = 0x51;
                    break;
                case 0xA1:
                    g = 0x52;
                    break;
                case 0x27:
                    g = 0x53;
                    break;
                case 0x28:
                    g = 1;
                    break;
                case 0x29:
                    g = 2;
                    break;
                case 0x2D:
                    g = 3;
                    break;
                case 0x2C:
                    g = 4;
                    break;
                case 0x2B:
                    g = 5;
                    break;
                case 0x2E:
                    g = 6;
                    break;
                case 0x2F:
                    g = 7;
                    break;
                }
            }
            if (g >= 0) {
                p = (FontLetter *)(gMenuFont->letters[g - 1] + (u32)gMenuFont);
                if (p->pieces != 0) {
                    shopDrawLetter(x + w, y + h, p, gOt + 4, 0, col);
                    t = w + 1;
                    w = t + (p->x + p->w);
                } else {
                    w += 4;
                }
            } else {
                w += 4;
            }
            s++;
        }
    }
    return w;
}

/* Upload a Japanese text as a picture; not used, nor are the next four. */
s32 shopUploadText(u8 *s, s32 pos) {
    RECT r;
    u16 buf[0x200];
    s32 n = 0;
    s32 x, i, g;
    u16 code;

    x = (pos >> 4) * 32;
    pos &= 0xF;
    for (i = 0x1FF; i >= 0; i--) {
        buf[i] = 0;
    }
    while (*s != 0) {
        if ((s8)*s < 0 || *s == ' ' || (*s >= '0' && *s <= '9')) {
            if (*s == ' ') {
                code = 0x4081;
                s++;
            } else if (*s >= '0' && *s <= '9') {
                code = ((*s++ + 0x1F) << 8) | 0x82;
            } else {
                code = s[0] | (s[1] << 8);
                s += 2;
            }
            code = (code >> 8) | ((code & 0xFF) << 8);
            switch (code) {
            case 0x83BF:
            case 0x83C0:
            case 0x83C1:
            case 0x83C2:
                shopExtraLetter(n & 7, (u8 *)buf, code - 0x83BF);
                break;
            default:
                g = biosFontGet(code);
                shopMakeGlyph((u8)(n & 7), buf, (u16 *)g);
                break;
            }
            n++;
            if (n == 8 || n == 16) {
                setRECT(&r, (n - 8) * 4 + (s32)((u32)x + 0x200), pos * 16, 0x20, 0x10);
                LoadImage(&r, buf);
                DrawSync(0);
            }
        } else {
            s++;
        }
    }
    if (n & 7) {
        i = 8;
        if (n > 8) {
            i = 0x10;
        }
        setRECT(&r, (i - 8) * 4 + (s32)((u32)x + 0x200), pos * 16, 0x20, 0x10);
        LoadImage(&r, buf);
        DrawSync(0);
    }
    DrawSync(0);
    return n;
}

/* Draw n letters of such a picture; not used. */
void shopDrawTiles(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *c;
    SPRT_16 *p;
    DR_TPAGE *m;
    s32 tu, i;
    u32 page;
    s32 w = 16;
    s32 h = 16;

    *(u8 *)&col = (*(u8 *)&col * gShopBrightness) / 128;
    c = (u8 *)&col;
    c[1] = (c[1] * gShopBrightness) / 128;
    c[2] = (c[2] * gShopBrightness) / 128;
    tu = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    for (i = 0; i < n; i++) {
        p = (SPRT_16 *)gPacket;
        gPacket = (u8 *)(p + 1);
        setlen(p, 3);
        p->code = 0x7C;
        p->x0 = x + i * 16;
        p->y0 = y;
        p->u0 = tu + i * w;
        p->v0 = tile * h;
        p->clut = 0x3231;
        setRGB0(p, col, col >> 8, col >> 16);
        AddPrim(gOt + 5, p);
    }
    m = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(m + 1);
    setlen(m, 1);
    m->code[0] = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim(gOt + 5, m);
}

/* Draw n letters of the first one, number sel in another color; not used. */
void shopDrawTilesSel(s32 x, s32 y, s32 n, s32 sel) {
    SPRT_16 *p;
    DR_TPAGE *m;
    s32 i, tu, tile;
    u32 page, col;
    s32 w = 16;
    s32 h = 16;

    i = 0;
    tu = (i >> 4) << 7;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    tile = 0;
    for (; i < n; i++) {
        col = 0x808080;
        if (i == sel) {
            col = 0x4E77;
        }
        *(u8 *)&col = (*(u8 *)&col * gShopBrightness) / 128;
        ((u8 *)&col)[1] = (((u8 *)&col)[1] * gShopBrightness) / 128;
        ((u8 *)&col)[2] = (((u8 *)&col)[2] * gShopBrightness) / 128;
        p = (SPRT_16 *)gPacket;
        gPacket = (u8 *)(p + 1);
        setlen(p, 3);
        p->code = 0x7C;
        p->x0 = x + i * 16;
        p->y0 = y;
        p->u0 = tu + i * w;
        p->v0 = tu * h;
        p->clut = 0x3231;
        setRGB0(p, col, col >> 8, col >> 16);
        AddPrim(gOt + 5, p);
    }
    m = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(m + 1);
    setlen(m, 1);
    m->code[0] = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim(gOt + 5, m);
}

/* Draw one letter of it; not used. */
void shopDrawTile(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *c;
    SPRT_16 *p;
    DR_TPAGE *m;
    s32 tu;
    u32 page;

    *(u8 *)&col = (*(u8 *)&col * gShopBrightness) / 128;
    c = (u8 *)&col;
    c[1] = (c[1] * gShopBrightness) / 128;
    c[2] = (c[2] * gShopBrightness) / 128;
    tu = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    p = (SPRT_16 *)gPacket;
    gPacket = (u8 *)(p + 1);
    setlen(p, 3);
    p->code = 0x7C;
    p->x0 = x;
    p->y0 = y;
    p->u0 = n * 16 + tu;
    p->v0 = tile * 16;
    p->clut = 0x3231;
    setRGB0(p, col, col >> 8, col >> 16);
    AddPrim(gOt + 5, p);
    m = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(m + 1);
    setlen(m, 1);
    m->code[0] = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim(gOt + 5, m);
}

/* From the game's own letters to Shift-JIS; not used. */
void shopTextToSjis(u8 *dst, u8 *src) {
    s32 c;

    while (*src != 0) {
        c = *src++;
        if (c >= 0x20) {
            if (c >= 0xF8) {
                c = *src++ + ((c - 0xF7) << 8);
            }
            c -= 0x20;
            *dst++ = gShopSjisCodes[c * 2];
            *dst = gShopSjisCodes[c * 2 + 1];
        } else {
            *dst++ = 0x81;
            *dst = 0x40;
        }
        dst++;
    }
    *dst = 0;
}

/* Draw digits, 12 pixels each. */
void shopDrawDigits(s32 x, s32 y, u8 *s, void *ot, s32 col) {
    u8 *c;
    s32 d;

    *(u8 *)&col = (*(u8 *)&col * gShopBrightness) / 128;
    c = (u8 *)&col;
    c[1] = (c[1] * gShopBrightness) / 128;
    c[2] = (c[2] * gShopBrightness) / 128;
    for (; *s != 0; s++, x += 12) {
        if (*s >= '0' && *s <= '9') {
            d = 0;
            if (*s != '0') {
                d = *s - '0';
            }
            shapeDraw(x, y, gShopWindowParts[0], d + 9, ot, 0, col);
        }
    }
}

/* The same in white. */
void shopDrawDigitsWhite(s32 x, s32 y, u8 *s, void *ot) {
    shopDrawDigits(x, y, s, ot, 0x808080);
}

/* Draw small digits, commas and colons, 8 pixels each. */
void shopDrawSmallDigits(s32 x, s32 y, u8 *s, s32 col, void *ot) {
    u8 *p;
    s32 c, glyph;

    *(u8 *)&col = (*(u8 *)&col * gShopBrightness) / 128;
    p = (u8 *)&col;
    p[1] = (p[1] * gShopBrightness) / 128;
    p[2] = (p[2] * gShopBrightness) / 128;
    c = *s;
    if (c != 0) {
        do {
            if ((u32)(c - '0') < 11 || c == ',') {
                if ((u8)c == '0') {
                    glyph = 0;
                } else if ((u8)c == ':') {
                    glyph = 14;
                } else if ((u8)c == ',') {
                    glyph = 11;
                } else {
                    glyph = *s - '0';
                }
                shapeDraw(x, y, gShopWindowParts[0], glyph + 0x15, ot, 0, col);
            }
            s++;
            c = *s;
            x += 8;
        } while (c != 0);
    }
}

/* The same in white. */
void shopDrawSmallDigitsWhite(s32 x, s32 y, u8 *s, void *ot) {
    shopDrawSmallDigits(x, y, s, 0x808080, ot);
}

/* Draw digits with the font's letters. */
void shopDrawFontDigits(s32 x, s32 y, u8 *s, void *w, s32 c) {
    s32 n = 0;
    FontLetter *g;
    CVECTOR *p;
    s32 t;

    *(u8 *)&c = (*(u8 *)&c * gShopBrightness) / 128;
    p = (CVECTOR *)&c;
    p->g = (p->g * gShopBrightness) / 128;
    p->b = (p->b * gShopBrightness) / 128;
    while (*s != 0) {
        if (*s >= '0' && *s <= '9') {
            g = (FontLetter *)(gMenuFont->letters[*s - 0x29] + (s32)gMenuFont);
            shopDrawLetter(x + n + 4, y, g, gOt + 5, 0, c);
            t = n + 2;
            n = t + (g->x + g->w);
        } else {
            n += 9;
        }
        s++;
    }
}

/* Text b of group a in the archive, group 1: name of a character. */
u8 *shopArchiveText(s32 a, s32 b) {
    u8 *base = gTextArchive;
    u8 *t;

    if (a == 1) {
        return gSave.names[0].b + b * 16;
    }
    t = base + ((s32 *)base)[a + 1];
    return t + ((u16 *)t)[b];
}

/* Message n. */
u8 *shopMessage(void *messages, s32 n) {
    return (u8 *)messages + ((u16 *)messages)[n];
}

/* Draw a window part. */
void shopDrawPart(s32 x, s32 y, void *parts, s32 n, void *ot, s32 a5, s32 col) {
    u8 *c;

    *(u8 *)&col = (*(u8 *)&col * gShopBrightness) / 128;
    c = (u8 *)&col;
    c[1] = (c[1] * gShopBrightness) / 128;
    c[2] = (c[2] * gShopBrightness) / 128;
    shapeDraw(x, y, parts, n, ot, a5, col);
}

/* Draw the cursor; lit: it glows. */
void shopDrawCursor(s32 x, s32 y, s32 flag, void *ot) {
    POLY_F3 *p = (POLY_F3 *)gPacket;

    gPacket = (u8 *)(p + 1);
    setPolyF3(p);
    p->x0 = x;
    p->y0 = y;
    p->x1 = x;
    p->y1 = y + 0xC;
    p->x2 = x + 0x17;
    p->y2 = y + 6;
    if (flag != 0) {
        setRGB0(p, gShopCursorRed, gShopCursorRed - 0x80, gShopCursorRed - 0x80);
        if (gShopCursorRed > 0xF0) {
            gShopCursorRedStep = -1;
        } else if (gShopCursorRed < 0x90) {
            gShopCursorRedStep = 1;
        }
        gShopCursorRed += gShopCursorRedStep * 2;
    } else {
        setRGB0(p, 0x80, 0, 0);
    }
    AddPrim(ot, p);
}

/* The second byte of a color. */
static __inline__ u8 ColG(u32 c) {
    return c >> 8;
}

/* The third byte of a color. */
static __inline__ u8 ColB(u32 c) {
    return c >> 16;
}

/* Draw a large portrait (0x80 x 0xE0 pixels), in the order b, g, r; not used. */
void shopDrawPortrait(s32 i, s32 x, s32 y, void *ot, u32 c) {
    CVECTOR *q;
    SPRT *p, *o;
    DR_TPAGE *m;
    s32 k = i;
    u8 r, g, b;

    ((CVECTOR *)&c)->r = (((CVECTOR *)&c)->r * gShopBrightness) / 128;
    q = (CVECTOR *)&c;
    q->g = (q->g * gShopBrightness) / 128;
    q->b = (q->b * gShopBrightness) / 128;
    if (i >= 3) {
        k = i - 3;
        i = 1;
    }
    x += gShopPortraitX[i];
    y += gShopPortraitY[i];
    p = (SPRT *)gPacket;
    o = p + 1;
    gPacket = (u8 *)(p + 2);
    setSprt(p);
    setSprt(o);
    p->x0 = x;
    p->y0 = y;
    o->x0 = x;
    o->y0 = y + 0xE0;
    p->u0 = 0;
    p->v0 = 0;
    o->u0 = 0x40;
    o->v0 = 0;
    p->w = 0x40;
    r = ColB(c);
    g = ColG(c);
    b = c;
    p->h = 0xE0;
    o->w = 0x40;
    o->h = 0xE0;
    setRGB0(p, r, g, b);
    setRGB0(o, r, g, b);
    p->clut = (k + 0x1C0) << 6;
    o->clut = (k + 0x1C0) << 6;
    AddPrim(ot, p);
    AddPrim(ot, o);
    m = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(m + 1);
    setlen(m, 1);
    m->code[0] = (((i * 64 + 0x240) & 0x3FF) >> 6) | 0xE1000280;
    AddPrim(ot, m);
}

/* Draw the needle. */
void shopDrawNeedle(s32 x, s32 y, s16 angle, void *ot) {
    shopDrawModel(x, y, 0x1000, angle, 0, 0, gShopNeedle, ot, 0x707070);
}

/* The column on the right: fl & 1: buy or sell with the needle on line a, fl & 4: two numbers, time and money. */
void shopDrawColumn(s32 a, void *pri, s32 fl) {
    Angles tb = gShopNeedleAngles;
    u8 buf[0x10];
    u8 b1[8];
    u8 b2[8];
    u8 b3[8];
    s32 sv = gShopBrightness;
    s32 i, y, base, cnt, col, sec, min, hr, lo, mid, hi;

    if (fl & 1) {
        if (a != gShopNeedleLine) {
            y = ((tb.w[a] - gShopNeedleAngle) / 10) * gShopNeedleSteps + gShopNeedleAngle;
            gShopNeedleAngle = y;
            if (gShopNeedleSteps < 10) {
                gShopNeedleSteps++;
            } else {
                gShopNeedleSteps = 0;
                gShopNeedleLine = a;
            }
        } else {
            y = tb.w[a];
        }
        shopDrawOrnament(0x1BE, 0x16F, 0x800, pri);
        if (gColumnIsActive == 0) {
            gShopBrightness = 0x40;
        }
        base = 0x89;
        cnt = 2;
        shopDrawPart(0x1BE, 0x16F, gShopWindowParts[0], 0x88, pri, 0, 0x808080);
        shopDrawNeedle(0x1BE, 0x16F, (s16)y, gOt + 4);
        for (i = 0; i < cnt; i++) {
            col = 0x808080;
            if (i == a) {
                col = 0x4E77;
            }
            shopDrawPart(0x1BE, 0x16F, gShopWindowParts[0], base + i, pri, 0, col);
        }
        gShopBrightness = sv;
    }
    if (fl & 4) {
        shopDrawPart(0x1E, 0x186, gShopWindowParts[0], 6, pri, 0, 0x808080);
        formatText(buf, gFormatStars, ((s16)gSave.summonStars < 100) ? ((s16)gSave.summonStars) : (99));
        shopDrawDigitsWhite(0x2C, 0x188, buf, pri);
        shopDrawPart(0x42, 0x188, gShopWindowParts[0], 0x13, pri, 0, 0x808080);
        formatText(buf, gFormatStars, ((s16)gSave.stars < 100) ? ((s16)gSave.stars) : (99));
        shopDrawDigitsWhite(0x4E, 0x188, buf, pri);
        sec = (u32)gPlayTime / 60;
        min = sec / 60;
        sec = sec % 60;
        hr = min / 60;
        min = min % 60;
        shopDrawPart(0x74, 0x17E, gShopWindowParts[0], 0x24, pri, 0, 0x808080);
        formatText(buf, gFormatPlayTime, hr, min, sec);
        shopDrawSmallDigitsWhite(0x94, 0x17E, buf, pri);
        formatText(buf, gFormatMoney, gSave.money);
        lo = gSave.money % 1000;
        mid = (gSave.money / 1000) % 1000;
        hi = (gSave.money / 1000 / 1000) % 1000;
        *(NumText *)buf = gShopBlankNumber;
        if (mid == 0 && hi == 0) {
            formatText(b1, gShopFormat3, lo);
        } else {
            formatText(b1, gShopFormat3Zeros, lo);
        }
        if (hi == 0) {
            formatText(b2, gShopFormat3, mid);
        } else {
            formatText(b2, gShopFormat3Zeros, mid);
        }
        formatText(b3, gShopFormat3, hi);
        buf[8] = b1[0];
        buf[9] = b1[1];
        buf[0xA] = b1[2];
        if (mid > 0 || hi > 0) {
            buf[4] = b2[0];
            buf[5] = b2[1];
            buf[6] = b2[2];
            buf[7] = ',';
            if (hi > 0) {
                buf[0] = b3[0];
                buf[1] = b3[1];
                buf[2] = b3[2];
                buf[3] = ',';
            }
        }
        shopDrawSmallDigitsWhite(0x7C, 0x190, buf, pri);
        shopDrawPart(0xD4, 0x190, gShopWindowParts[0], 0x21, pri, 0, 0x808080);
    }
}

/* The same with the three lines of the smith; b: 0: what to do, 1: the kinds of item. */
void smithDrawColumn(s32 a, s32 b, void *pri, s32 fl) {
    Angles tb = gShopNeedleAngles;
    u8 buf[0x10];
    u8 b1[8];
    u8 b2[8];
    u8 b3[8];
    s32 sv = gShopBrightness;
    s32 i, y, col, base, cnt, hr, min, sec, lo, mid, hi, n;

    if (fl & 1) {
        if (a != gSmithNeedleLine) {
            n = (tb.w[a] - gSmithNeedleAngle) / 10;
            y = n * gSmithNeedleSteps + gSmithNeedleAngle;
            gSmithNeedleAngle = y;
            if (gSmithNeedleSteps < 10) {
                gSmithNeedleSteps++;
            } else {
                gSmithNeedleSteps = 0;
                gSmithNeedleLine = a;
            }
        } else {
            y = tb.w[a];
        }
        shopDrawOrnament(0x1BE, 0x16F, 0x800, pri);
        if (gColumnIsActive == 0) {
            gShopBrightness = 0x40;
        }
        base = 0x97;
        cnt = 3;
        if (b == 0) {
            base = 0x94;
        }
        shopDrawPart(0x1BE, 0x16F, gShopWindowParts[0], 0x8B, pri, 0, 0x808080);
        shopDrawNeedle(0x1BE, 0x16F, (s16)y, gOt + 4);
        for (i = 0; i < cnt; i++) {
            col = 0x808080;
            if (i == a) {
                col = 0x4E77;
            }
            shopDrawPart(0x1BE, 0x16F, gShopWindowParts[0], base + i, pri, 0, col);
        }
        gShopBrightness = sv;
    }
    if (fl & 4) {
        shopDrawPart(0x1E, 0x186, gShopWindowParts[0], 6, pri, 0, 0x808080);
        formatText(buf, gFormatStars, ((s16)gSave.summonStars < 100) ? ((s16)gSave.summonStars) : (99));
        shopDrawDigitsWhite(0x2C, 0x188, buf, pri);
        shopDrawPart(0x42, 0x188, gShopWindowParts[0], 0x13, pri, 0, 0x808080);
        formatText(buf, gFormatStars, ((s16)gSave.stars < 100) ? ((s16)gSave.stars) : (99));
        shopDrawDigitsWhite(0x4E, 0x188, buf, pri);
        sec = (u32)gPlayTime / 60;
        min = sec / 60;
        sec = sec % 60;
        hr = min / 60;
        min = min % 60;
        shopDrawPart(0x74, 0x17E, gShopWindowParts[0], 0x24, pri, 0, 0x808080);
        formatText(buf, gFormatPlayTime, hr, min, sec);
        shopDrawSmallDigitsWhite(0x94, 0x17E, buf, pri);
        formatText(buf, gFormatMoney, gSave.money);
        lo = gSave.money % 1000;
        mid = (gSave.money / 1000) % 1000;
        hi = (gSave.money / 1000 / 1000) % 1000;
        *(NumText *)buf = gShopBlankNumber;
        if (mid == 0 && hi == 0) {
            formatText(b1, gShopFormat3, lo);
        } else {
            formatText(b1, gShopFormat3Zeros, lo);
        }
        if (hi == 0) {
            formatText(b2, gShopFormat3, mid);
        } else {
            formatText(b2, gShopFormat3Zeros, mid);
        }
        formatText(b3, gShopFormat3, hi);
        buf[8] = b1[0];
        buf[9] = b1[1];
        buf[0xA] = b1[2];
        if (mid > 0 || hi > 0) {
            buf[4] = b2[0];
            buf[5] = b2[1];
            buf[6] = b2[2];
            buf[7] = ',';
            if (hi > 0) {
                buf[0] = b3[0];
                buf[1] = b3[1];
                buf[2] = b3[2];
                buf[3] = ',';
            }
        }
        shopDrawSmallDigitsWhite(0x7C, 0x190, buf, pri);
        shopDrawPart(0xD4, 0x190, gShopWindowParts[0], 0x21, pri, 0, 0x808080);
    }
}

/* Draw the background. */
void shopDrawBackground(void *ot) {
    u32 col;
    s32 i, j;
    SPRT *p;
    DR_TPAGE *t;

    col = 0x808080;
    ((u8 *)&col)[0] = (((u8 *)&col)[0] * gShopBrightness) / 128;
    ((u8 *)&col)[1] = (((u8 *)&col)[1] * gShopBrightness) / 128;
    ((u8 *)&col)[2] = (((u8 *)&col)[2] * gShopBrightness) / 128;
    for (j = 0; j < 7; j++) {
        for (i = 0; i < 8; i++) {
            p = (SPRT *)gPacket;
            gPacket = (u8 *)(p + 1);
            p->y0 = j << 6;
            p->x0 = i << 6;
            p->u0 = 0;
            p->v0 = 0x80;
            p->w = 0x40;
            p->h = 0x40;
            p->clut = GetClut(0x380, 0xC0);
            *(u32 *)&p->r0 = col;
            setSprt(p);
            AddPrim(ot, p);
        }
    }
    t = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(t + 1);
    setlen(t, 1);
    t->code[0] = 0xE100020E;
    AddPrim(ot, t);
}

const Angles gShopNeedleAngles = { -0x3C0, -0x44C, -0x4E0 };

const u8 gFormatStars[] = "%2d";

const u8 gFormatPlayTime[] = "%03d:%02d:%02d";

const u8 gFormatMoney[] = "%9d";

const NumText gShopBlankNumber = { 0x20202020, 0x20202020, 0x202020 };

const u8 gShopFormat3[] = "%3d";

const u8 gShopFormat3Zeros[] = "%03d";

/* Draw the ornament. */
void shopDrawOrnament(s32 x, s32 y, s32 size, void *ot) {
    VECTOR t;
    SVECTOR rot = { 0 };
    VECTOR sc = { 0xD99, 0x1000, 0x1000 };
    CVECTOR col = { 0x80, 0x80, 0x80 };
    MATRIX m;

    t.vx = x - 0x140;
    t.vy = y - 0xF0;
    t.vz = 0x200;
    sc.vx = (sc.vx * size) >> 12;
    sc.vy = (sc.vy * size) >> 12;
    sc.vz = (sc.vz * size) >> 12;
    RotMatrix(&rot, &m);
    ScaleMatrix(&m, &sc);
    TransMatrix(&m, &t);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    modelSetFlags(gShopOrnament, 2);
    modelSetBlend(gShopOrnament, 3);
    modelSetDepth(gShopOrnament, 0xFE00);
    col.r = (col.r * gShopBrightness) / 128;
    col.g = (col.g * gShopBrightness) / 128;
    col.b = (col.b * gShopBrightness) / 128;
    modelSetColor(gShopOrnament, &col);
    modelDraw(gShopOrnament, ot);
}

/* Draw a model at a place of the screen. */
void shopDrawModel(s32 x, s32 y, s32 size, s32 rz, s32 narrow, s32 anim, Model *model, void *unused, u32 rgb) {
    VECTOR t;
    SVECTOR rot = { 0 };
    VECTOR sc = { 0x1000, 0x1000, 0x1000 };
    CVECTOR col = *(CVECTOR *)&rgb;
    MATRIX m;

    t.vx = x - 0x140;
    t.vy = y - 0xF0;
    t.vz = 0x200;
    if (narrow) {
        sc.vx = 0xCCC;
    }
    rot.vz = rz;
    sc.vx = (sc.vx * size) >> 12;
    sc.vy = (sc.vy * size) >> 12;
    sc.vz = (sc.vz * size) >> 12;
    RotMatrix(&rot, &m);
    ScaleMatrix(&m, &sc);
    TransMatrix(&m, &t);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    if (anim) {
        modelSetFlags(model, 2);
    }
    modelSetBlend(model, anim - 1);
    modelSetDepth(model, 0xFE00);
    col.r = (col.r * gShopBrightness) / 128;
    col.g = (col.g * gShopBrightness) / 128;
    col.b = (col.b * gShopBrightness) / 128;
    modelSetColor(model, &col);
    modelDraw(model, gOt + 5);
}

const s32 D_801DFpadF0F8 = 0;

/* Upload a large picture (file n + 0xD); not used. */
void shopLoadPicture(s32 n) {
    void *buf;

    fileSetDirectory(9);
    buf = memAlloc(0x7220, 0, 6);
    fileLoad(n + 0xD, buf, 0);
    filesWait(0);
    gShopUploading = 1;
    timToVram(buf, 0, 0x1C2, 0x2C0, 0);
    DrawSync(0);
    gShopUploading = 0;
    memFree(buf);
}

/* Play a sound. */
void shopSound(s32 sound) {
    soundPlay(sound, 0x40, 0x80, 0x7F);
}

/* Play a sound with these voices; not used. */
void shopSoundVoices(s32 sound, s32 voices) {
    soundPlay(sound, voices, 0x80, 0x7F);
}
