#include "shop.h"
#include "ov_shop/shop_parts.h"

/* The smith. */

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
    MATRIX matrix = m0;
    void *showPicture;
    s32 n, i, smithMode;
    Resource *res;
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
    smithMode = 0;
    res = resourceFind(3, 0x65636166); /* "face" */
    if (res)
        gSmithFaces = resourceData(res);
    showPicture = smithShowPicture;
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
    vblankCallAdd((s32 *)&showPicture);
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
        cameraUse(&matrix);
        frameUpdate();
        shopDrawBackground(gOt + 0xFF);
        if (smithMode != 6) {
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
    vblankCallRemove((s32 *)&showPicture);
    DrawSyncCallback((void *)old);
    DrawSync(0);
    ResetGraph(1);
    packetBuffersFree();
}

/* The smith's messages in Japanese, for textQueueAdd, which throws them away in this version. */
void smithSayJapanese(s32 message) {
    textQueueClear();
    switch (message) {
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

const NumText gSmithBlankNumber = { "           " };

const u8 gSmithFormat3[] = "%3d";

const u8 gSmithFormat3Zeros[] = "%03d";

/* As shopDrawMoney. */
void smithDrawMoney(s32 x, s32 y, s32 n) {
    u8 textLow[8];
    u8 textMid[8];
    u8 textHigh[8];
    NumText u = gSmithBlankNumber;
    s32 low, mid, high;
    s32 unused[2]; /* FAKE: unused stack slot */

    low = n % 1000;
    n /= 1000;
    mid = n % 1000;
    n /= 1000;
    high = n % 1000;
    if (mid == 0 && high == 0) {
        formatText(textLow, gSmithFormat3, low);
    } else {
        formatText(textLow, gSmithFormat3Zeros, low);
    }
    if (high == 0) {
        formatText(textMid, gSmithFormat3, mid);
    } else {
        formatText(textMid, gSmithFormat3Zeros, mid);
    }
    formatText(textHigh, gSmithFormat3, high);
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
s32 smithCountFree(s32 item) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0x180; i++) {
        if (gSave.items[i] == item) {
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
        u8 *smithRecipes = gSmithRecipes;
        s32 k = smithChosen() << 5;
        s32 v = smithRecipes[i + k];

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
void smithMakeForgeList(s16 *stock, s16 *list, s32 kind) {
    s32 i, nothing;

    gSmithListLength = 0;
    nothing = -1;
    for (i = 0x17F; i >= 0; i--)
        list[i] = nothing;
    for (i = 0; i < 0x40; i++, stock++) {
        s32 v = *stock;

        if (v == 0)
            break;
        if ((gSmithItems[v].kind & 0xF) == kind) {
            list[gSmithListLength] = *stock;
            gSmithListLength++;
        }
    }
    if (gSmithListLength < 0xB)
        gSmithListLength = 0xB;
}

/* Make the list of the items of one kind that can be taken apart or sold, also those in use. It does not
 * return a value though declared so. */
s32 smithMakeItemList(s16 *list, s32 kind) {
    s32 v[4];
    s32 i, j, k, n, nothing;

    gSmithListLength = 0;
    nothing = -1;
    for (i = 0x17F; i >= 0; i--) {
        list[i] = nothing;
    }
    for (i = 0; i < 0x180; i++) {
        if (gSave.items[i] != 0 && (gSmithItems[gSave.items[i]].kind & 0xF) == kind) {
            if (gSmithPage == 0x20) {
                if (gSmithItems[gSave.items[i]].flags & 0x20) {
                    continue;
                }
            } else if (gSmithPage == 0x30) {
                if (gSmithItems[gSave.items[i]].flags & 0x80) {
                    continue;
                }
            }
            list[gSmithListLength] = gSave.items[i];
            gSmithListLength++;
        }
    }
    for (i = 0; i < 0x2C; i++) {
        if (charIsAvailable(i) != 0) {
            switch (kind) {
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
                        if (list[k] == v[j]) {
                            break;
                        }
                    }
                    if (k == gSmithListLength) {
                        gSmithListLength++;
                        list[k] = v[j];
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
void smithDrawNeeded(s32 x, s32 y, s32 needed, s32 there, s32 color) {
    u8 buf[0x10];

    if (needed != -1) {
        formatText(buf, gSmithFormat2, needed);
        shopDrawSmallDigits(x, y + 2, buf, color, gOt + 5);
    } else {
        shopDrawPart(x + 2, y, gShopWindowParts[0], 0x9E, gOt + 5, 0, color);
    }
    shopDrawPart(x + 0x10, y, gShopWindowParts[0], 0x13, gOt + 5, 0, color);
    formatText(buf, gSmithFormat2, there);
    shopDrawSmallDigits(x + 0x18, y + 2, buf, color, gOt + 5);
}

/* The list of items to forge or take apart. */
void smithDrawList(s32 kind) {
    u8 buf[0x38];
    u8 text[0x38];
    s32 i, x, y, r, t;

    shopDrawPart(0x14, 0x20, gShopWindowParts[0], kind + 0x9A, gOt + 5, 0, 0x808080);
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
        text[0] = 0;
        if (lineListNextShop(text) == 0) {
            gSmithNamesDrawn = 0xB;
        } else {
            gSmithNamesDrawn = gSmithNamesDrawn + 1;
        }
    }
}

/* The window with the materials of the chosen item; showNeeded 0: just done, without the numbers needed. */
void smithDrawMaterials(s32 showNeeded) {
    s32 i, n;
    s32 windowX = 0xDC;
    s32 windowY = 0x20;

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
        u8 *recipe = gSmithRecipes;
        s32 amount;

        recipe += i + smithChosen() * 32;
        amount = *recipe;
        if (amount != 0) {
            s32 col = 0x808080;
            s32 x = (n & 1) * 0x90;
            s32 y = (n >> 1) * 0x18;
            s32 smithMaterial = gSmithMaterials[i];

            if (smithMaterial < amount && gSmithPage == 0x10) {
                col = 0x303080;
            }
            shopDrawName(shopArchiveText(0, i) + 1, windowX + x + 4, windowY + y + 0x10, 0x808080);
            if (showNeeded == 0) {
                amount = -1;
            }
            smithDrawNeeded(windowX + x + 0x60, windowY + y + 0x10, amount, smithMaterial, col);
            n++;
        }
    }
}

/* Weapon of a character. */
s32 smithWeaponOf(s32 character) {
    return gSave.chars[character].weapon;
}

/* Armor of a character. */
s32 smithArmorOf(s32 character) {
    return gSave.chars[character].armor;
}

/* Accessory n of a character. */
s32 smithAccessoryOf(s32 character, s32 n) {
    return gSave.chars[character].accessories[n];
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
    s32 i, j, n, count, k, id, col, worn;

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
                    worn = (s16)smithWeaponOf(n);
                    if (worn == id) {
                        k = 3;
                    } else if (gSmithEquipment[worn].power > gSmithEquipment[id].power) {
                        k = 2;
                    } else if (gSmithEquipment[worn].power < gSmithEquipment[id].power) {
                        k = 1;
                    }
                    break;
                case 1:
                    worn = (s16)smithArmorOf(n);
                    if (worn == id) {
                        k = 3;
                    } else if (gSmithEquipment[worn].power > gSmithEquipment[id].power) {
                        k = 2;
                    } else if (gSmithEquipment[worn].power < gSmithEquipment[id].power) {
                        k = 1;
                    }
                    break;
                case 2:
                    for (count = 0; count < 3; count++) {
                        if ((s16)smithAccessoryOf(n, count) == id) {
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
    s32 enough = 1;
    s32 i;

    for (i = 0; i < 0x20; i++) {
        u8 *smithRecipes = gSmithRecipes;
        s32 k = smithChosen() << 5;
        s32 v = smithRecipes[i + k];

        if (v != 0 && smithCountFree(i) < v)
            enough = 0;
    }
    if (enough)
        return (gSave.money < smithForgePrice()) * 2;
    return 1;
}

/* Forge it. */
s32 smithDoForge(void) {
    s32 i, j, n;

    for (i = 0; i < 0x20; i++) {
        u8 *smithRecipes = gSmithRecipes;
        s32 k = smithChosen() << 5;

        n = smithRecipes[i + k];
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
    u8 *question;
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
        question = shopMessage(gMenuTexts, gSmithKind + 0x11);
        shopDrawText(question, gSmithMessageX, gSmithMessageY, 0x808080);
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
        question = shopMessage(gMenuTexts, 0x14);
        shopDrawText(question, gSmithMessageX, gSmithMessageY, 0x808080);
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
            question = shopMessage(gMenuTexts, gSmithKind + 0x15);
            shopDrawText(question, gSmithMessageX, gSmithMessageY, 0x808080);
        } else {
            question = shopMessage(gMenuTexts, 0x18);
            shopDrawText(question, gSmithMessageX, gSmithMessageY, 0x808080);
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
        question = shopMessage(gMenuTexts, 0x19);
        shopDrawText(question, gSmithMessageX, gSmithMessageY, 0x808080);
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

/* Can the chosen item be taken apart? 0: yes, 1: no, all are in use. */
s32 smithCheckTakeApart(void) {
    return smithCountFree(smithChosen()) < 1;
}

/* Take it apart: all its materials come back. What goes beyond 99 is sold for a quarter. */
s32 smithDoTakeApart(void) {
    s32 i, j, n, x;
    u8 *recipe;

    gSmithSoldRest = 0;
    for (i = 0; i < 0x20; i++) {
        recipe = gSmithRecipes;
        recipe += i + smithChosen() * 32;
        n = *recipe;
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
    u8 *question;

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
            question = shopMessage(gMenuTexts, 0x1E);
        } else {
            question = shopMessage(gMenuTexts, 0x18);
        }
        shopDrawText(question, gSmithMessageX, gSmithMessageY, 0x808080);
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
    s32 tenfold = n * 10;

    return v * tenfold;
}

/* The list of items to sell. It does not return a value though declared so. */
s32 smithDrawSellList(s32 kind) {
    u8 buf[0x28];
    u8 text[0x70];
    s32 i, x, y, r, t;
    u8 *fmt;

    shopDrawPart(0x14, 0x20, gShopWindowParts[0], kind + 0xA0, gOt + 5, 0, 0x808080);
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
            text[0] = 0;
            if (lineListNextShop(text) == 0) {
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
s32 smithFrame(s32 unused) {
    s32 x = 0x114;
    s32 y = 0x84;

    switch (gSmithPage) {
    case 0x30:
        smithSell();
        columnInactive();
        smithDrawColumn(gSmithKind, 1, gOt + 6, 5);
        break;
    case 0x20:
        smithTakeApart();
        columnInactive();
        smithDrawColumn(gSmithKind, 1, gOt + 6, 5);
        break;
    case 0x10:
        smithForge();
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
