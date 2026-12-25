#include "field.h"
#include "ov_field/field_parts.h"

/* Windows with text. */

/* A variable (0x1A, 0x1C ...) as text. The second argument chooses one of two kinds of digits. */
u8 *textOfVariable(s32 n, s32 kind) {
    s32 x = variableGet(n * 2 + 0x1A);
    s32 add, minus, i, j;

    numberToDigits(x, gNumberTexts[n + kind]);
    if (kind == 0) {
        add = 0xD0;
        minus = 0xF6;
    } else {
        add = 0x28;
        minus = 0x23;
    }
    j = 0;
    for (i = 0; i < 4; i++) {
        if (gNumberTexts[n + kind][i + 1] != 0) {
            break;
        }
        j++;
    }
    for (i = 0; i < 5; i++) {
        gNumberTexts[n + kind][i + 1] += add;
    }
    if (x < 0) {
        gNumberTexts[n + kind][j] = minus;
        return &gNumberTexts[n + kind][j];
    }
    return &gNumberTexts[n + kind][j + 1];
}

/* Draw the hand of the player (or the arrow). */
void handDraw(s32 x, s32 y, u32 *ot, s32 buffer, s32 frame, s32 arrow) {
    POLY_FT4 *poly = &gHandPolys[buffer + arrow];

    poly->x0 = x;
    poly->y0 = y;
    poly->x1 = x + 16;
    poly->y1 = y;
    poly->x2 = x;
    poly->y2 = y + 16;
    poly->x3 = x + 16;
    poly->y3 = y + 16;
    poly->u0 = frame * 16 + arrow * 32;
    poly->v0 = 0x50;
    poly->u1 = frame * 16 + 16 + arrow * 32;
    poly->v1 = 0x50;
    poly->u2 = frame * 16 + arrow * 32;
    poly->v2 = 0x60;
    poly->u3 = frame * 16 + 16 + arrow * 32;
    poly->v3 = 0x60;
    addPrim(ot, poly);
}

/* A copy of the colors of the windows where every color is white, for the light parts. */
void windowWhiteClutMake(void) {
    u16 *buf = (u16 *)memAlloc(0x200, 0, 2);
    s32 i;

    vramStore(0x100, 0xFD, 0x100, 1, buf);
    for (i = 0; i < 0x100; i++) {
        if (buf[i] != 0) {
            buf[i] = 0xFFFF;
        }
    }
    vramLoad(0x100, 0xFE, 0x100, 1, buf);
    memFree(buf);
}

/* Other colors for the hand and the arrow. */
void handSetClut(s32 x, s32 y) {
    s32 i;

    for (i = 0; i < 4; i++) {
        gHandPolys[i].clut = GetClut(x, y);
    }
}

/* No windows are open. */
void windowsInit(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        gWindowIsOpen[i] = 0;
        gAllCapitals[i] = 0;
        gWordCase[i] = 0;
        gNameEndings[i] = 0;
    }
    windowWhiteClutMake();
    for (i = 0; i < 4; i++) {
        SetPolyFT4(&gHandPolys[i]);
        gHandPolys[i].r0 = 0x80;
        gHandPolys[i].g0 = 0x80;
        gHandPolys[i].b0 = 0x80;
        gHandPolys[i].clut = GetClut(0x100, 0xFD);
        gHandPolys[i].tpage = GetTPage(1, 0, 0x380, 0x50);
    }
    gHandFrame = 0;
}

/* 1: a window is under its speaker, 0: windows are open, but not there, -1: none is open. */
s32 windowNewestPlace(void) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gWindowIsOpen[i] != 0) {
            r = 1;
            if (gWindows[i]->state.bit.under == 1) {
                return r;
            }
        }
    }
    if (r == 1) {
        return 0;
    }
    return -1;
}

/* Is there a window that waits for the player? */
s32 windowWaitsForPlayer(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gWindowIsOpen[i] != 0 && gWindows[i]->state.bit.waits == 1) {
            return 1;
        }
    }
    return 0;
}

/* Is any window open? */
s32 windowIsOpen(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gWindowIsOpen[i] != 0) {
            return 1;
        }
    }
    return 0;
}

/* Close a window. */
void fieldWindowClose(s32 window) {
    memFree(gWindows[window]->lineEnds);
    memFree(gWindows[window]->letters);
    memFree(gWindows[window]->zeros);
    memFree(gWindows[window]);
    gWindowIsOpen[window] = 0;
    gAllCapitals[window] = 0;
    gWordCase[window] = 0;
    gNameEndings[window] = 0;
}

/* Close all windows. */
void windowsCloseAll(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (gWindowIsOpen[i] != 0) {
            fieldWindowClose(i);
        }
    }
}

/* If the window is full, its lines go up. */
void windowLinesUp(FieldWindow *window) {
    if (window->row >= window->rows) {
        window->scroll = 6;
        window->state.w |= 0x8000;
    }
}

/* The window that an object has opened, -1: none. */
s32 windowOfObject(s32 object) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gWindowIsOpen[i] != 0 && gWindows[i]->object == object) {
            return i;
        }
    }
    return -1;
}

/* 0: an object has a window, -1: not. */
s32 objectHasWindow(s32 object) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gWindowIsOpen[i] != 0 && gWindows[i]->object == object) {
            return 0;
        }
    }
    return -1;
}

/* The same as windowOfObject. */
s32 windowOfObject2(s32 object) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gWindowIsOpen[i] != 0 && gWindows[i]->object == object) {
            return i;
        }
    }
    return -1;
}

/* Play a sound of the menus. */
void menuSoundPlay(s32 sound) {
    soundPlay(sound, 1, 0x80, 0x7F);
}

/* A window that is free, -1: none. */
s32 windowFindFree(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gWindowIsOpen[i] == 0) {
            return i;
        }
    }
    return -1;
}

/* A number as five digits, from out[1] on. */
void numberToDigits(s32 v, u8 *out) {
    s32 tenThousands, b, hundreds, tens;

    out[0] = 0;
    if (v < 0) {
        v = -v;
    }
    tenThousands = v / 10000;
    v -= tenThousands * 10000;
    b = v / 1000;
    v -= b * 1000;
    hundreds = v / 100;
    v -= hundreds * 100;
    tens = v / 10;
    v -= tens * 10;
    out[6] = 0;
    out[1] = tenThousands;
    out[2] = b;
    out[3] = hundreds;
    out[4] = tens;
    out[5] = v;
}

/* Text n of a group. In group 0 the numbers from 0x200 on are elements (group 4), from 0x400 on key items (group 5).
 * Group 1: the names of the characters as the player has given them. Groups from 7 on: a word as each character says it; n: the model of the character. */
u8 *fieldTextGet(s32 group, s32 n) {
    u8 *place, *offset;
    s32 base;

    if (group == 0 && n >= 0x200) {
        if (n < 0x400) {
            group = 4;
            n -= 0x200;
        } else {
            n -= 0x400;
            group = 5;
        }
    }
    if (group == 1) {
        if (n < 0x2C) {
            return gSave.names[n].b;
        }
        n = 0x31;
    } else if (group >= 7) {
        if (group == 0x26) {
            n++;
        } else {
            n = gDialectOfModel[n] + 1;
        }
    }
    offset = *(u8 **)&gFieldTextArchive;
    base = (s32)*(u8 *volatile *)&gFieldTextArchive;
    place = (u8 *)base;
    offset += group * 4 + 4;
    place += *(s32 *)offset;
    return place + *(u16 *)(n * 2 + place);
}

/* The name of a key item. */
u8 *keyItemName(s32 keyItem) {
    return fieldTextGet(5, keyItem);
}

/* Make the 16 letters of a key item for the list. Three key items cannot be used here and are dark. */
void keyItemLettersMake(s32 keyItem) {
    RECT r;
    s32 i, j, width, k;
    u32 letter;
    u16 *src;

    for (i = 0; i < 16; i++) {
        width = 0;
        if ((gWindows[4]->plane & 3) == 0) {
            for (j = 0; j < 0x60; j++) {
                gWindows[4]->dots[j] = 0;
            }
        }
        if (*gWindows[4]->text < 0x20) {
            src = (u16 *)gFieldFont;
        } else {
            src = (u16 *)gWindows[4]->text;
            letter = *(u8 *)src;
            width = gLetterWidths[(u8)(letter - 0x20)];
            if (letter < 0xF8) {
                gWindows[4]->text = (u8 *)src + 1;
                src = (u16 *)gFieldFont + (letter - 0x20) * 11;
            } else {
                k = ((u8 *)src)[1] - 0x20;
                gWindows[4]->text = (u8 *)src + 2;
                src = (u16 *)gFieldFont + (((letter - 0xF7) << 8) + k) * 11;
            }
        }
        glyphToPicture(gWindows[4]->dots, (Glyph *)src, gWindows[4]->plane & 3);
        r.x = gWindows[4]->texX;
        r.y = gWindows[4]->texY;
        r.w = 4;
        r.h = 0xC;
        LoadImage(&r, gWindows[4]->dots);
        if ((gWindows[4]->plane & 3) == 3) {
            DrawSync(0);
        }
        gWindows[4]->letters[gWindows[4]->nletters].u0 = gWindows[4]->texX * 4;
        gWindows[4]->letters[gWindows[4]->nletters].v0 = gWindows[4]->texY;
        gWindows[4]->letters[gWindows[4]->nletters].clut = GetClut(((gWindows[4]->plane & 3) << 4) | 0x380, 0xF8);
        gWindows[4]->letters[gWindows[4]->nletters].x0 = gWindows[4]->letterX;
        gWindows[4]->letters[gWindows[4]->nletters].y0 = gWindows[4]->letterY;
        gWindows[4]->letterX += width;
        gWindows[4]->plane++;
        if ((gWindows[4]->plane & 3) == 0) {
            gWindows[4]->texX += 3;
        }
        if (gWindows[4]->firstTexX + 0x3B < gWindows[4]->texX) {
            gWindows[4]->texX = gWindows[4]->firstTexX;
            gWindows[4]->texY += 0xC;
        }
        if ((keyItem == 0 || keyItem == 0x3E || keyItem == 0x3C) && gPartyChangeAllowed == 0) {
            gWindows[4]->letters[gWindows[4]->nletters].r0 = 0x40;
            gWindows[4]->letters[gWindows[4]->nletters].g0 = 0x40;
            gWindows[4]->letters[gWindows[4]->nletters].b0 = 0x40;
        } else {
            gWindows[4]->letters[gWindows[4]->nletters].r0 = gWindows[4]->r;
            gWindows[4]->letters[gWindows[4]->nletters].g0 = gWindows[4]->g;
            gWindows[4]->letters[gWindows[4]->nletters].b0 = gWindows[4]->b;
        }
        gWindows[4]->nletters++;
    }
}

/* Number of its name; 0: empty. */
s32 keyItemNameNumber(s32 keyItem) {
    if (keyItem == 0xFF) {
        return 0;
    }
    return keyItem + 1;
}

/* Is a key item there? Number of its name, 0: no. */
s32 keyItemOwned(s32 keyItem) {
    if (!(gSave.keyItems[keyItem >> 5] & (1 << (keyItem & 0x1F)))) {
        return 0;
    }
    return keyItem + 1;
}

/* Give or take a key item (counted from 1). */
void keyItemSet(s32 keyItem, s32 isOwned) {
    if (isOwned == 0) {
        keyItem--;
        gSave.keyItems[keyItem >> 5] &= ~(1 << (keyItem & 0x1F));
    } else {
        keyItem--;
        gSave.keyItems[keyItem >> 5] |= 1 << (keyItem & 0x1F);
    }
}

/* Is n in a list of 64? */
s32 listHas(s32 n, u8 *list) {
    s32 i;

    for (i = 0; i < 0x40; i++) {
        if (list[i] == n) {
            return 1;
        }
    }
    return 0;
}

/* Make the list of the key items that are there, in their order, and all their letters. */
void keyItemListMake(void) {
    u8 there[0x40];
    s32 i, j;

    for (i = 0; i < 64; i++) {
        there[i] = 0xFF;
        gKeyItemList[i] = 0xFF;
    }
    i = j = 0;
    for (; j < 64; j++) {
        if (gSave.keyItems[j >> 5] & (1 << (j & 0x1F))) {
            there[i++] = j;
        }
    }
    j = 0;
    for (i = 0; i < 64; i++) {
        if (listHas(gKeyItemOrder[i], there) == 1) {
            gKeyItemList[j++] = gKeyItemOrder[i];
        }
    }
    for (j = 0; j < 32; j++) {
        gWindows[4]->letterX += 0x14;
        gWindows[4]->text = keyItemName(keyItemNameNumber(gKeyItemList[j * 2]));
        keyItemLettersMake(gKeyItemList[j * 2]);
        gWindows[4]->letterX = 0xB2;
        gWindows[4]->text = keyItemName(keyItemNameNumber(gKeyItemList[j * 2 + 1]));
        keyItemLettersMake(gKeyItemList[j * 2 + 1]);
        gWindows[4]->letterX = gWindows[4]->x;
        gWindows[4]->letterY += 0xD;
    }
    DrawSync(0);
}

/* The list of the key items that opens in the area: the player shows or uses one (variable 0x2A: its number + 0x401). */
void keyItemListRun(u32 *ot, s32 buffer) {
    s32 unused[4]; /* FAKE: unused stack slot */
    MATRIX matrix;
    SVECTOR rot;
    s32 unused2[2]; /* FAKE: unused stack slot */
    s32 depthPart, flag, i, n;
    s32 dx, dy; /* FAKE: keep the constant with the half size */
    u8 *packet, *item, *sp2;

    if (variableGet(0x46) == 1 && variableGet(0x3C) == 1) {
        gPartyChangeAllowed = 1;
    } else {
        gPartyChangeAllowed = 0;
    }
    gHandFrame++;
    if (gHandFrame >= 32) {
        gHandFrame = 0;
    }
    if (gKeyItemWindowIsOpen == 0) {
        return;
    }
    if (gKeyItemListRuns == 0) {
        gRepeatDelay = 20;
        gRepeatMask = 3;
        gKeyItemScrolled = 0;
        gKeyItemTop = 0;
        gKeyItemRow = 0;
        gKeyItemColumn = 0;
        gKeyItemScrolls = 0;
        gKeyItemBackground = memAlloc(0x28000, 0, 2);
        vramStore(((buffer + 1) & 1) * 320, 0, 320, 224, gKeyItemBackground);
        vramLoad((buffer & 1) * 320, 0, 320, 224, gKeyItemBackground);
        gKeyItemListRuns = 1;
        keyItemListMake();
        gKeyItemSlide = 0x68;
        gKeyItemSlideSpeed = 0x13;
    }
    gFrames = 1;
    for (i = 0; i < gFrames; i++) {
        FieldWindow **w = gWindows;
        u8 *items = gKeyItemList;

        if (w[4]->size != 0x1000) {
            w[4]->size += 0x100;
            w[4]->offX.w += w[4]->stepX;
            w[4]->offY.w += w[4]->stepY;
        } else if (gJustPressed & 0xE0) {
            if (gJustPressed & 0x20) {
                item = &items[gKeyItemColumn + gKeyItemRow * 2 + gKeyItemTop * 2];
                if (*item != 0xFF) {
                    gKeyItemUsed = 1;
                    variableSet(0x2A, *item + 0x401);
                    if ((variableGet(0x2A) != 0x401 && variableGet(0x2A) != 0x43F && variableGet(0x2A) != 0x43D) || gPartyChangeAllowed == 1) {
                        menuSoundPlay(8);
                        goto done;
                    }
                }
                menuSoundPlay(24);
            } else {
                menuSoundPlay(6);
            done:
                gKeyItemListRuns = 0;
                DrawSync(0);
                memFree(gKeyItemBackground);
                fieldWindowClose(4);
                fieldButtonsClear();
                gButtonsOffFrames = 8;
                gFrames = -1;
                gRepeatDelay = 20;
                gRepeatMask = 0;
                return;
            }
        }
    }
    SetGeomScreen(0x80);
    if (gKeyItemSlide > 0) {
        gKeyItemSlide -= gKeyItemSlideSpeed;
        if (gKeyItemSlideSpeed >= 2) {
            gKeyItemSlideSpeed -= 2;
        }
    } else {
        handDraw(gWindows[4]->x + gKeyItemColumn * 120, gWindows[4]->y + gKeyItemRow * 13 - 2, ot, buffer, gHandFrame >> 3, 0);
    }
    gRepeatMask = 3;
    for (i = 0; i < 2; i++) {
        switch (gKeyItemScrolls) {
        case 0:
            if ((gPressed & 0x8000) && i == 0) {
                if (gKeyItemColumn != 0) {
                    menuSoundPlay(1);
                    gKeyItemColumn--;
                } else if (gKeyItemTop != 0) {
                    menuSoundPlay(1);
                    gKeyItemColumn = 1;
                    goto up;
                } else if (gKeyItemRow != 0) {
                    menuSoundPlay(1);
                    gKeyItemColumn = 1;
                    gKeyItemRow--;
                }
            }
            if ((gPressed & 0x2000) && i == 0) {
                if (gKeyItemColumn != 1) {
                    menuSoundPlay(1);
                    gKeyItemColumn++;
                } else if (gKeyItemTop != 26) {
                    menuSoundPlay(1);
                    gKeyItemColumn = 0;
                    goto down;
                } else if (gKeyItemRow != 5) {
                    menuSoundPlay(1);
                    gKeyItemColumn = 0;
                    gKeyItemRow++;
                }
            }
            if (gPressed & 0x4000) {
            down:
                if (gKeyItemRow == 5) {
                    if (gKeyItemTop < 26) {
                        menuSoundPlay(1);
                        gKeyItemScrolls = 1;
                        goto scroll;
                    }
                } else {
                    gPressed = 0;
                    menuSoundPlay(1);
                    if (i == 0) {
                        gKeyItemRow++;
                    }
                }
            }
            if (gPressed & 0x1000) {
            up:
                if (gKeyItemRow == 0) {
                    if (gKeyItemTop != 0) {
                        menuSoundPlay(1);
                        gKeyItemTop--;
                        gKeyItemScrolled = 12;
                        gKeyItemScrolls = 2;
                        goto back;
                    }
                } else {
                    gPressed = 0;
                    menuSoundPlay(1);
                    if (i == 0) {
                        gKeyItemRow--;
                    }
                }
            }
            break;
        case 1:
        scroll:
            gKeyItemScrolled++;
            if (gKeyItemScrolled >= 13) {
                gKeyItemScrolled = 0;
                gKeyItemScrolls = 0;
                gKeyItemTop++;
            } else {
                gRepeatMask = 0;
            }
            break;
        case 2:
        back:
            if (gKeyItemScrolled <= 0) {
                gKeyItemScrolled = 0;
                gKeyItemScrolls = 0;
            } else {
                gRepeatMask = 0;
            }
            gKeyItemScrolled--;
            break;
        }
    }
    packet = gPacket;
    gPacket = packet + 0xC;
    SetDrawArea((DR_AREA *)packet, &gWindows[4]->screen[buffer]);
    addPrim(ot, packet);
    packet = gPacket;
    sp2 = packet + 0x1180;
    gPacket = packet + 0x2300;
    *(SpritePage *)packet = *(SpritePage *)(gWindows[4]->letters + gKeyItemTop * 32);
    *(SpritePage *)sp2 = *(SpritePage *)(gWindows[4]->letters + gKeyItemTop * 32);
    n = 192;
    if (gKeyItemSlide == 0) {
        n = 224;
    }
    for (i = 0; i < n; i++, packet += 20) {
        ((SPRT *)packet)->y0 -= gKeyItemTop * 13 + gKeyItemScrolled - gKeyItemSlide;
        addPrim(ot, packet);
    }
    packet = gPacket;
    gPacket = packet + 0xC;
    *(DR_MODE *)packet = gWindows[4]->mode[0];
    addPrim(ot, packet);
    for (i = 0; i < n; i++, sp2 += 20) {
        ((SPRT *)sp2)->x0++;
        ((SPRT *)sp2)->y0++;
        ((SPRT *)sp2)->y0 -= gKeyItemTop * 13 + gKeyItemScrolled - gKeyItemSlide;
        ((SPRT *)sp2)->r0 = 0;
        ((SPRT *)sp2)->g0 = 0;
        ((SPRT *)sp2)->b0 = 0;
        addPrim(ot, sp2);
    }
    packet = gPacket;
    gPacket = packet + 0xC;
    *(DR_MODE *)packet = gWindows[4]->mode[1];
    addPrim(ot, packet);
    packet = gPacket;
    gPacket = packet + 0xC;
    if (gKeyItemSlide == 0) {
        SetDrawArea((DR_AREA *)packet, &gWindows[4]->area[buffer]);
        addPrim(ot, packet);
    }
    svectorClear(&rot);
    RotMatrix_gte(&rot, &matrix);
    matrix.t[0] = gWindows[4]->x + (dx = gWindows[4]->width / 2 - 160) + gWindows[4]->offX.h.hi;
    matrix.t[1] = gWindows[4]->y + (dy = (gWindows[4]->rows * 13) / 2 - 120) + gWindows[4]->offY.h.hi;
    matrix.t[2] = 128;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    for (i = 0; i < 10; i++) {
        (gWindows[4]->frame + i)->poly.r0 = 0x80;
        (gWindows[4]->frame + i)->poly.g0 = 0x80;
        (gWindows[4]->frame + i)->poly.b0 = 0x80;
    }
    for (i = 0; i < 8; i++) {
        RotTransPers4(&gWindows[4]->frame[i].corners[0], &gWindows[4]->frame[i].corners[1], &gWindows[4]->frame[i].corners[2], &gWindows[4]->frame[i].corners[3], (s32 *)&gWindows[4]->frame[i].poly.x0, (s32 *)&gWindows[4]->frame[i].poly.x1, (s32 *)&gWindows[4]->frame[i].poly.x2, (s32 *)&gWindows[4]->frame[i].poly.x3, &depthPart, &flag);
        gWindows[4]->frame[i].poly.y0 += gKeyItemSlide;
        gWindows[4]->frame[i].poly.y1 += gKeyItemSlide;
        gWindows[4]->frame[i].poly.y2 += gKeyItemSlide;
        gWindows[4]->frame[i].poly.y3 += gKeyItemSlide;
        packet = gPacket;
        gPacket = packet + 0x28;
        *(POLY_FT4 *)packet = (gWindows[4]->frame + i)->poly;
        addPrim(ot, packet);
        packet = gPacket;
        gPacket = packet + 0x28;
        *(POLY_FT4 *)packet = (gWindows[4]->frame + i)->poly;
        ((POLY_FT4 *)packet)->tpage = GetTPage(1, 2, 0x380, 0);
        ((POLY_FT4 *)packet)->clut = GetClut(0x100, 0xFE);
        addPrim(ot, packet);
        packet = gPacket;
        gPacket = packet + 0xC;
        *(DR_TWIN *)packet = (gWindows[4]->frame + i)->window;
        addPrim(ot, packet);
    }
    for (i = 8; i < 10; i++) {
        RotTransPers4(&gWindows[4]->frame[i].corners[0], &gWindows[4]->frame[i].corners[1], &gWindows[4]->frame[i].corners[2], &gWindows[4]->frame[i].corners[3], (s32 *)&gWindows[4]->frame[i].poly.x0, (s32 *)&gWindows[4]->frame[i].poly.x1, (s32 *)&gWindows[4]->frame[i].poly.x2, (s32 *)&gWindows[4]->frame[i].poly.x3, &depthPart, &flag);
        gWindows[4]->frame[i].poly.y0 += gKeyItemSlide;
        gWindows[4]->frame[i].poly.y1 += gKeyItemSlide;
        gWindows[4]->frame[i].poly.y2 += gKeyItemSlide;
        gWindows[4]->frame[i].poly.y3 += gKeyItemSlide;
        packet = gPacket;
        gPacket = packet + 0x28;
        *(POLY_FT4 *)packet = (gWindows[4]->frame + i)->poly;
        colorDarken(gWindowFrame, &((POLY_FT4 *)packet)->r0, &((POLY_FT4 *)packet)->g0, &((POLY_FT4 *)packet)->b0);
        addPrim(ot, packet);
        packet = gPacket;
        gPacket = packet + 0x28;
        *(POLY_FT4 *)packet = (gWindows[4]->frame + i)->poly;
        ((POLY_FT4 *)packet)->tpage = GetTPage(1, 2, 0x380, 0);
        ((POLY_FT4 *)packet)->clut = GetClut(0x100, 0xFE);
        colorDarken(gWindowFrame, &((POLY_FT4 *)packet)->r0, &((POLY_FT4 *)packet)->g0, &((POLY_FT4 *)packet)->b0);
        addPrim(ot, packet);
        packet = gPacket;
        gPacket = packet + 0xC;
        *(DR_TWIN *)packet = (gWindows[4]->frame + i)->window;
        addPrim(ot, packet);
    }
    DrawSync(0);
    VSync(0);
    vramLoad((buffer & 1) * 320, 0, 320, 224, gKeyItemBackground);
    SetGeomScreen(gCameraLens);
}

/* Set the part of the texture for a polygon; if it is seen from behind it needs a pixel less. (`u + h` should be `v + h`: a mistake of the original.) */
void polySetUv(POLY_FT4 *poly, s32 u, s32 v, s32 w, s32 h) {
    s32 dx = poly->x3 - poly->x0;
    s32 dy = poly->y3 - poly->y0;

    if (dx < 0) {
        u--;
        if (u < 0) {
            u = 0;
            w--;
        }
    }
    if (dy < 0) {
        v--;
        if (v < 0) {
            v = 0;
            h--;
        }
    }
    if (u + w >= 0x100) {
        w--;
    }
    if (u + h >= 0x100) {
        h--;
    }
    poly->u0 = u;
    poly->v0 = v;
    poly->u1 = u + w;
    poly->v1 = v;
    poly->u2 = u;
    poly->v2 = v + h;
    poly->u3 = u + w;
    poly->v3 = v + h;
}

/* Run and draw the windows of the speech, the newest first. In the text a byte below 0x20 is a command, the rest are letters: 0x32 to 0x4B: A to Z, 0x4C to 0x65: a to z.
 * Each letter goes into the VRAM as it appears; the player presses a button to go on, chooses a line or enters a number (variable 0x18).
 * A name may get a y or an i at its end ("Sergey"), if it does not have one yet. */
void windowsRun(u32 *ot, s32 buffer) {
    WindowWork *work = (WindowWork *)0x1F800100;
    s32 i, j, num, n, k, id, end, letter;
    s32 dx, dy; /* FAKE: keep the constant with the half size */
    u8 byteId;

    work->redFrom = work->redTo = 0;
    gField.bits.bit.windowAsks = 0;
    SetGeomScreen(0x80);
    for (i = 0; i < gFrames; i++) {
        gHandFrame++;
        if (gHandFrame >= 32) {
            gHandFrame = 0;
        }
    }
    num = gFrames;
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 4; i++) {
            work->waits = 0;
            if (gWindowIsOpen[i] == 0 || gWindows[i]->order != j) {
                continue;
            }
            if (!gWindows[i]->state.bit.noChoice && gWindows[i]->order == 0) {
                gField.bits.bit.windowAsks = 1;
            }
            if (gWindows[i]->state.bit.number == 1 && gWindows[i]->order == 0) {
                gField.bits.bit.windowAsks = 1;
            }
            if (gWindows[i]->size == 0x1000) {
                if (gWindows[i]->state.bit.number == 1 && gWindows[i]->order == 0) {
                    if (gPressed & 0x1000) {
                        if (gWindows[i]->digits[gWindows[i]->digit] < 9) {
                            gWindows[i]->digits[gWindows[i]->digit]++;
                        } else {
                            gWindows[i]->digits[gWindows[i]->digit] = 0;
                        }
                    }
                    if (gPressed & 0x4000) {
                        if (gWindows[i]->digits[gWindows[i]->digit] == 0) {
                            gWindows[i]->digits[gWindows[i]->digit] = 9;
                        } else {
                            gWindows[i]->digits[gWindows[i]->digit]--;
                        }
                    }
                    if (gPressed & 0x8000) {
                        if (gWindows[i]->digit == 0) {
                            gWindows[i]->digit = gWindows[i]->ndigits - 1;
                        } else {
                            gWindows[i]->digit--;
                        }
                    }
                    if (gPressed & 0x2000) {
                        if (gWindows[i]->digit < gWindows[i]->ndigits - 1) {
                            gWindows[i]->digit++;
                        } else {
                            gWindows[i]->digit = 0;
                        }
                    }
                    gWindows[i]->redLetter = gWindows[i]->firstDigit + gWindows[i]->digit;
                    work->number = 0;
                    for (k = 0; k < gWindows[i]->ndigits; k++) {
                        work->number += gWindows[i]->digits[k] * gPowersOfTen[k + (8 - gWindows[i]->ndigits)];
                    }
                    variableSet(0x18, work->number);
                }
                if (!gWindows[i]->state.bit.noChoice && gWindows[i]->order == 0 && !gWindows[i]->state.bit.busy) {
                    if (gPressed & 0x1000) {
                        gWindows[i]->state.bit.choice--;
                        if (gWindows[i]->state.bit.choice < gWindows[i]->firstChoice) {
                            gWindows[i]->state.bit.choice = gWindows[i]->lastChoice;
                        }
                    }
                    if (gPressed & 0x4000) {
                        gWindows[i]->state.bit.choice++;
                        if (gWindows[i]->state.bit.choice > gWindows[i]->lastChoice) {
                            gWindows[i]->state.bit.choice = gWindows[i]->firstChoice;
                        }
                    }
                }
                if (gWindows[i]->state.bit.fadesIn) {
                    if (gWindows[i]->light < 0x80) {
                        gWindows[i]->light += gFrames * 2;
                    }
                }
                for (n = 0; n < gFrames; n++) {
                    if (gWindows[i]->state.bit.scrolls) {
                        if (gWindows[i]->scroll != 0) {
                            for (k = 0; k < gWindows[i]->nletters; k++) {
                                gWindows[i]->letters[k].y0 -= 2;
                            }
                            gWindows[i]->scroll--;
                            break;
                        }
                        gWindows[i]->nletters -= gWindows[i]->lineEnds[0];
                        memcpy(gWindows[i]->letters, (SPRT *)(gWindows[i]->lineEnds[0] * sizeof(SPRT) + (s32)gWindows[i]->letters), gWindows[i]->nletters * sizeof(SPRT));
                        memcpy(gWindows[i]->zeros, (u16 *)(gWindows[i]->lineEnds[0] * sizeof(u16) + (s32)gWindows[i]->zeros), gWindows[i]->nletters * sizeof(u16));
                        work->scrolled = gWindows[i]->lineEnds[0];
                        for (k = 0; k < gWindows[i]->rows - 1; k++) {
                            gWindows[i]->lineEnds[k] = gWindows[i]->lineEnds[k + 1] - work->scrolled;
                        }
                        gWindows[i]->row--;
                        gWindows[i]->letterY -= 13;
                        gWindows[i]->state.bit.scrolls = 0;
                        break;
                    }
                    if (gWindows[i]->pause > 0) {
                        if (gWindows[i]->pause != 0xFF) {
                            gWindows[i]->pause -= gFrames;
                        }
                        if (!gWindows[i]->state.bit.busy) {
                            goto wait;
                        }
                        break;
                    }
                    if (gWindows[i]->text >= gWindows[i]->textEnd) {
                        if (gWindows[i]->state.bit.fades) {
                            gWindows[i]->state.bit.fadesIn = 0;
                            gWindows[i]->light += gFrames * 2;
                            if (gWindows[i]->light < 0x100) {
                                break;
                            }
                        }
                        fieldWindowClose(i);
                        goto next;
                    }
                    if (*gWindows[i]->text < 0x20) {
                        switch (*gWindows[i]->text) {
                        case 0x00: /* end of the text: back to the text around it, or wait for a button */
                            n--;
                        wait:
                            if (gWindows[i]->state.bit.nest != 0) {
                                if (gWindows[i]->state.bit.nest == 1) {
                                    gWindows[i]->text = gWindows[i]->next;
                                    gWindows[i]->textEnd = gWindows[i]->nextEnd;
                                    gWindows[i]->state.bit.nest = 0;
                                    gWordCase[i] = 0;
                                    gNameEndings[i] = 0;
                                } else {
                                    gWindows[i]->text = gWindows[i]->next2;
                                    gWindows[i]->textEnd = gWindows[i]->nextEnd2;
                                    gWindows[i]->state.bit.nest = 1;
                                }
                                break;
                            }
                            if (gWindows[i]->order != 0) {
                                goto out;
                            }
                            if (gWindows[i]->state.bit.number) {
                                for (k = 0; k < gWindows[i]->ndigits; k++) {
                                    gWindows[i]->letters[gWindows[i]->firstDigit + k].u0 = gWindows[i]->digitTex[gWindows[i]->digits[k]].u;
                                    gWindows[i]->letters[gWindows[i]->firstDigit + k].v0 = gWindows[i]->digitTex[gWindows[i]->digits[k]].v;
                                    gWindows[i]->letters[gWindows[i]->firstDigit + k].clut = gWindows[i]->digitTex[gWindows[i]->digits[k]].clut;
                                }
                            }
                            gWindows[i]->state.bit.busy = 0;
                            work->waits = 1;
                            if (!(gJustPressed & 0x20)) {
                                goto out;
                            }
                            if (!gWindows[i]->state.bit.noChoice && gWindows[i]->order == 0 && !gWindows[i]->state.bit.busy) {
                                gMapObjects[gWindows[i]->object].answer = gWindows[i]->state.bit.choice;
                            }
                            gWindows[i]->pause = 0;
                            work->waits = 0;
                            gWindows[i]->textEnd = gWindows[i]->text;
                            goto out;
                        case 0x01: /* new line */
                            gWindows[i]->text++;
                            gWindows[i]->letterX = gWindows[i]->x;
                            gWindows[i]->letterY += 13;
                            gWindows[i]->lineEnds[gWindows[i]->row] = gWindows[i]->nletters;
                            gWindows[i]->row++;
                            windowLinesUp(gWindows[i]);
                            break;
                        case 0x02: /* wait for a button, then empty the window */
                            if (gWindows[i]->order != 0) {
                                goto out;
                            }
                            work->waits = 1;
                            if (!(gJustPressed & 0x20)) {
                                goto out;
                            }
                            gWindows[i]->text++;
                            gWindows[i]->text++;
                            gWindows[i]->letterX = gWindows[i]->x;
                            gWindows[i]->letterY = gWindows[i]->y;
                            gWindows[i]->lineEnds[0] = 0;
                            gWindows[i]->nletters = 0;
                            gWindows[i]->row = 0;
                            work->waits = 0;
                            goto out;
                        case 0x03: /* wait for a button */
                            if (gWindows[i]->order != 0) {
                                goto out;
                            }
                            work->waits = 1;
                            if (!(gJustPressed & 0x20)) {
                                goto out;
                            }
                            gWindows[i]->text++;
                            work->waits = 0;
                            goto out;
                        case 0x16: /* wait until variable 0x22 has a value */
                            gWindows[i]->text++;
                            work->value = variableGet(0x22);
                            if (*gWindows[i]->text == work->value) {
                                gWindows[i]->text++;
                            } else {
                                gWindows[i]->text--;
                            }
                            goto out;
                        case 0x17: /* set variable 0x22 */
                            gWindows[i]->text++;
                            variableSet(0x22, *gWindows[i]->text);
                            gWindows[i]->text++;
                            n--;
                            break;
                        case 0x04: /* pause */
                            gWindows[i]->text++;
                            gWindows[i]->pause = *gWindows[i]->text;
                            gWindows[i]->text++;
                            n = 0xFF;
                            break;
                        case 0x05: /* speed */
                            gWindows[i]->text++;
                            gWindows[i]->speed = *gWindows[i]->text;
                            n--;
                            if (gWindows[i]->speed == -1) {
                                gWindows[i]->speed = 0xFF;
                            }
                            if (gWindows[i]->speed == 0xFF) {
                                gFrames = 0xFF;
                            }
                            gWindows[i]->text++;
                            break;
                        case 0x06: /* pause, then close */
                            gWindows[i]->text++;
                            gWindows[i]->pause = *gWindows[i]->text;
                            gWindows[i]->text = gWindows[i]->textEnd + 1;
                            gWindows[i]->text++;
                            n = 0xFF;
                            if (!gWindows[i]->state.bit.noChoice) {
                                gWindows[i]->state.bit.busy = 0;
                            } else {
                                gWindows[i]->state.bit.waits = 0;
                            }
                            break;
                        case 0x1B: /* name of a button */
                            gWindows[i]->text++;
                            gWindows[i]->state.bit.nest = 1;
                            work->text = fieldTextGet(3, buttonForAction(0, *gWindows[i]->text));
                            gWindows[i]->text++;
                            gWindows[i]->next = gWindows[i]->text;
                            gWindows[i]->nextEnd = gWindows[i]->textEnd;
                            n--;
                            gWindows[i]->text = work->text;
                            gWindows[i]->textEnd = work->text + 0x100;
                            break;
                        case 0x19: /* name of the thing in a variable */
                            gWindows[i]->text++;
                            gWindows[i]->state.bit.nest = 1;
                            work->text = fieldTextGet(0, variableGet(*gWindows[i]->text * 2 + 0x1A));
                            gWindows[i]->text++;
                            gWindows[i]->next = gWindows[i]->text;
                            gWindows[i]->nextEnd = gWindows[i]->textEnd;
                            n--;
                            gWindows[i]->text = work->text;
                            gWindows[i]->textEnd = work->text + 0x100;
                            break;
                        case 0x07: /* name of a thing */
                            gWindows[i]->text++;
                            gWindows[i]->state.bit.nest = 1;
                            work->text = fieldTextGet(0, gWindows[i]->text[0] | (gWindows[i]->text[1] << 8));
                            gWindows[i]->text++;
                            gWindows[i]->text++;
                            gWindows[i]->next = gWindows[i]->text;
                            gWindows[i]->nextEnd = gWindows[i]->textEnd;
                            n--;
                            gWindows[i]->text = work->text;
                            gWindows[i]->textEnd = work->text + 0x100;
                            break;
                        case 0x08: /* name of a character; 0x80 + n: the first n letters of Serge's, 0x83: 3 of Razzly's */
                            gWindows[i]->text++;
                            id = *gWindows[i]->text;
                            byteId = id;
                            n--;
                            if (id & 0x80) {
                                if (byteId == 0x83) {
                                    work->text = fieldTextGet(1, 0xD);
                                    *(CharName *)gNameEdited = *(CharName *)work->text;
                                    gNameEdited[textBytes(work->text, 3)] = 0;
                                    work->text = gNameEdited;
                                } else {
                                    if (gSave.chars[0].portrait == 0x31 && gField.bits.bit.ownName == 0) {
                                        work->text = fieldTextGet(1, 0x31);
                                    } else {
                                        work->text = fieldTextGet(1, 0);
                                    }
                                    *(CharName *)gNameEdited = *(CharName *)work->text;
                                    gNameEdited[textBytes(work->text, *gWindows[i]->text - 0x80)] = 0;
                                    work->text = gNameEdited;
                                }
                            } else if (id < 0x2C) {
                                if (gSave.chars[id].portrait == 0x31 && gField.bits.bit.ownName == 0) {
                                    work->text = fieldTextGet(1, 0x31);
                                } else {
                                    work->text = fieldTextGet(1, id);
                                }
                            } else {
                                work->text = fieldTextGet(1, 0);
                            }
                            if (gNameEndings[i] != 0) {
                                *(CharName *)gNameEdited = *(CharName *)work->text;
                                end = textBytes(work->text, 6);
                                letter = gNameEdited[end - 1];
                                if ((u8)letter != 0x3A && (u8)letter != 0x4A && (u8)letter != 0x54 && (u8)letter != 0x64) {
                                    if ((u32)(letter - 0x32) < 0x1A) {
                                        if (gNameEndings[i] == 1) {
                                            gNameEdited[end] = 0x4A;
                                        } else {
                                            gNameEdited[end] = 0x3A;
                                        }
                                    } else {
                                        if (gNameEndings[i] == 1) {
                                            gNameEdited[end] = 0x64;
                                        } else {
                                            gNameEdited[end] = 0x54;
                                        }
                                    }
                                    gNameEdited[end + 1] = 0;
                                    work->text = gNameEdited;
                                }
                            }
                            gWindows[i]->text++;
                            if (gWindows[i]->state.bit.nest == 0) {
                                gWindows[i]->next = gWindows[i]->text;
                                gWindows[i]->nextEnd = gWindows[i]->textEnd;
                                gWindows[i]->state.bit.nest = 1;
                                gWindows[i]->text = work->text;
                                gWindows[i]->textEnd = work->text + 0x100;
                            } else {
                                gWindows[i]->next2 = gWindows[i]->text;
                                gWindows[i]->nextEnd2 = gWindows[i]->textEnd;
                                gWindows[i]->state.bit.nest = 2;
                                gWindows[i]->text = work->text;
                                gWindows[i]->textEnd = work->text + 0x100;
                            }
                            break;
                        case 0x15: /* name of the character in a variable */
                            gWindows[i]->text++;
                            gWindows[i]->state.bit.nest = 1;
                            n--;
                            id = variableGet(*gWindows[i]->text * 2 + 0x1A);
                            if (id < 0x2C) {
                                if (gSave.chars[id].portrait == 0x31 && gField.bits.bit.ownName == 0) {
                                    work->text = fieldTextGet(1, 0x31);
                                } else {
                                    work->text = fieldTextGet(1, id);
                                }
                            } else {
                                work->text = fieldTextGet(1, 0);
                            }
                            if (gNameEndings[i] != 0) {
                                *(CharName *)gNameEdited = *(CharName *)work->text;
                                end = textBytes(work->text, 6);
                                letter = gNameEdited[end - 1];
                                if ((u8)letter != 0x3A && (u8)letter != 0x4A && (u8)letter != 0x54 && (u8)letter != 0x64) {
                                    if ((u32)(letter - 0x32) < 0x1A) {
                                        if (gNameEndings[i] == 1) {
                                            gNameEdited[end] = 0x4A;
                                        } else {
                                            gNameEdited[end] = 0x3A;
                                        }
                                    } else {
                                        if (gNameEndings[i] == 1) {
                                            gNameEdited[end] = 0x64;
                                        } else {
                                            gNameEdited[end] = 0x54;
                                        }
                                    }
                                    gNameEdited[end + 1] = 0;
                                    work->text = gNameEdited;
                                }
                            }
                            gWindows[i]->text++;
                            gWindows[i]->next = gWindows[i]->text;
                            gWindows[i]->nextEnd = gWindows[i]->textEnd;
                            gWindows[i]->text = work->text;
                            gWindows[i]->textEnd = work->text + 0x100;
                            break;
                        case 0x18: /* name of a party member */
                            gWindows[i]->text++;
                            gWindows[i]->state.bit.nest = 1;
                            n--;
                            id = gParty[*gWindows[i]->text];
                            if (id == 0xFF) {
                                id = 0;
                            }
                            if (gSave.chars[id].portrait == 0x31 && gField.bits.bit.ownName == 0) {
                                work->text = fieldTextGet(1, 0x31);
                            } else {
                                work->text = fieldTextGet(1, id);
                            }
                            if (gNameEndings[i] != 0) {
                                *(CharName *)gNameEdited = *(CharName *)work->text;
                                end = textBytes(work->text, 6);
                                letter = gNameEdited[end - 1];
                                if ((u8)letter != 0x3A && (u8)letter != 0x4A && (u8)letter != 0x54 && (u8)letter != 0x64) {
                                    if ((u32)(letter - 0x32) < 0x1A) {
                                        if (gNameEndings[i] == 1) {
                                            gNameEdited[end] = 0x4A;
                                        } else {
                                            gNameEdited[end] = 0x3A;
                                        }
                                    } else {
                                        if (gNameEndings[i] == 1) {
                                            gNameEdited[end] = 0x64;
                                        } else {
                                            gNameEdited[end] = 0x54;
                                        }
                                    }
                                    gNameEdited[end + 1] = 0;
                                    work->text = gNameEdited;
                                }
                            }
                            gWindows[i]->text++;
                            gWindows[i]->next = gWindows[i]->text;
                            gWindows[i]->nextEnd = gWindows[i]->textEnd;
                            gWindows[i]->text = work->text;
                            gWindows[i]->textEnd = work->text + 0x100;
                            break;
                        case 0x1C: /* capitals */
                            gWindows[i]->text++;
                            gWordCase[i] = *gWindows[i]->text + 1;
                            gWindows[i]->text++;
                            n--;
                            break;
                        case 0x1E: /* the next names end in y or i */
                            gWindows[i]->text++;
                            gNameEndings[i] = *gWindows[i]->text + 1;
                            gWindows[i]->text++;
                            n--;
                            break;
                        case 0x0A: /* number in a variable */
                        case 0x0B: /* number, the second kind of digits */
                            n--;
                            if (*gWindows[i]->text == 0xA) {
                                work->kind = 0;
                            } else {
                                work->kind = 4;
                            }
                            gWindows[i]->text++;
                            gWindows[i]->state.bit.nest = 1;
                            work->text = textOfVariable(*gWindows[i]->text, work->kind);
                            gWindows[i]->text++;
                            gWindows[i]->next = gWindows[i]->text;
                            gWindows[i]->nextEnd = gWindows[i]->textEnd;
                            gWindows[i]->text = work->text;
                            gWindows[i]->textEnd = work->text + 0x100;
                            break;
                        case 0x12: /* a word as the speaker says it */
                            gWindows[i]->text++;
                            gWindows[i]->state.bit.nest = 1;
                            work->text = fieldTextGet(*gWindows[i]->text + 6, gMapObjects[gWindows[i]->speaker].speaker);
                            gWindows[i]->text++;
                            gWindows[i]->next = gWindows[i]->text;
                            gWindows[i]->nextEnd = gWindows[i]->textEnd;
                            n--;
                            gWindows[i]->text = work->text;
                            gWindows[i]->textEnd = work->text + 0x100;
                            break;
                        case 0x0E: /* color */
                            gWindows[i]->text++;
                            gWindows[i]->r = gTextColors[*gWindows[i]->text][0];
                            gWindows[i]->g = gTextColors[*gWindows[i]->text][1];
                            gWindows[i]->b = gTextColors[*gWindows[i]->text][2];
                            gWindows[i]->text++;
                            n--;
                            break;
                        case 0x1F: /* nothing */
                            gWindows[i]->text++;
                            n--;
                            break;
                        case 0x10: /* the player enters a number */
                            gWindows[i]->text++;
                            gWindows[i]->ndigits = *gWindows[i]->text;
                            gWindows[i]->text++;
                            gWindows[i]->loading = 10;
                            gWindows[i]->digit = gWindows[i]->ndigits - 1;
                            gWindows[i]->firstDigit = gWindows[i]->nletters;
                            n--;
                            gWindows[i]->state.bit.number = 1;
                            for (k = 0; k < 8; k++) {
                                gWindows[i]->digits[k] = 0;
                            }
                            numberToDigits(variableGet(0x18), work->digits);
                            for (k = 0; k < gWindows[i]->ndigits; k++) {
                                gWindows[i]->digits[k] = work->digits[k + (6 - gWindows[i]->ndigits)];
                                gWindows[i]->text[k + 10] = gWindows[i]->digits[k] + 0x28;
                            }
                            gWindows[i]->redLetter = gWindows[i]->nletters;
                            break;
                        }
                    } else {
                        gWindows[i]->progress += gWindows[i]->speed;
                        if (gWindows[i]->progress >= 0x80) {
                            gWindows[i]->progress -= 0x80;
                            if ((gWindows[i]->plane & 3) == 0) {
                                for (k = 0; k < 0x60; k++) {
                                    gWindows[i]->dots[k] = 0;
                                }
                            }
                            if (gAllCapitals[i] == 1) {
                                work->width = gLetterWidths[(u8)(letterToCapital(*gWindows[i]->text) - 0x20)];
                                work->glyph = (Glyph *)((u16 *)gFieldFont + (letterToCapital(*gWindows[i]->text) - 0x20) * 11);
                                gWindows[i]->text++;
                            } else {
                                switch (gWordCase[i]) {
                                case 0:
                                plain:
                                    work->width = gLetterWidths[(u8)(*gWindows[i]->text - 0x20)];
                                    work->glyph = (Glyph *)((u16 *)gFieldFont + (*gWindows[i]->text - 0x20) * 11);
                                    gWindows[i]->text++;
                                    break;
                                case 1:
                                    work->width = gLetterWidths[(u8)(letterToCapital(*gWindows[i]->text) - 0x20)];
                                    work->glyph = (Glyph *)((u16 *)gFieldFont + (letterToCapital(*gWindows[i]->text) - 0x20) * 11);
                                    gWordCase[i] = 0;
                                    gWindows[i]->text++;
                                    break;
                                case 2:
                                    work->width = gLetterWidths[(u8)(letterToCapital(*gWindows[i]->text) - 0x20)];
                                    work->glyph = (Glyph *)((u16 *)gFieldFont + (letterToCapital(*gWindows[i]->text) - 0x20) * 11);
                                    gWindows[i]->text++;
                                    break;
                                case 3:
                                    if (gMapObjects[gWindows[i]->speaker].speaker != 0x23) {
                                        goto plain;
                                    }
                                    work->width = gLetterWidths[(u8)(letterToCapital(*gWindows[i]->text) - 0x20)];
                                    work->glyph = (Glyph *)((u16 *)gFieldFont + (letterToCapital(*gWindows[i]->text) - 0x20) * 11);
                                    gWordCase[i] = 0;
                                    gWindows[i]->text++;
                                    break;
                                }
                            }
                            glyphToPicture(gWindows[i]->dots, work->glyph, gWindows[i]->plane & 3);
                            work->rect.x = gWindows[i]->texX;
                            work->rect.y = gWindows[i]->texY;
                            work->rect.w = 4;
                            work->rect.h = 0xC;
                            LoadImage(&work->rect, gWindows[i]->dots);
                            if ((gWindows[i]->plane & 3) == 3) {
                                DrawSync(0);
                            }
                            if (gWindows[i]->loading != 0) {
                                gWindows[i]->digitTex[10 - gWindows[i]->loading].u = gWindows[i]->texX * 4;
                                gWindows[i]->digitTex[10 - gWindows[i]->loading].v = gWindows[i]->texY;
                                gWindows[i]->digitTex[10 - gWindows[i]->loading].clut = GetClut(((gWindows[i]->plane & 3) << 4) | 0x380, 0xF8);
                                n--;
                                gWindows[i]->loading--;
                            } else {
                                gWindows[i]->letters[gWindows[i]->nletters].u0 = gWindows[i]->texX * 4;
                                gWindows[i]->letters[gWindows[i]->nletters].v0 = gWindows[i]->texY;
                                gWindows[i]->letters[gWindows[i]->nletters].clut = GetClut(((gWindows[i]->plane & 3) << 4) | 0x380, 0xF8);
                                gWindows[i]->zeros[gWindows[i]->nletters] = 0;
                                if (gWindows[i]->state.bit.face == 1 && gWindows[i]->state.bit.side == 0) {
                                    gWindows[i]->letters[gWindows[i]->nletters].x0 = gWindows[i]->letterX + 0x40;
                                } else {
                                    gWindows[i]->letters[gWindows[i]->nletters].x0 = gWindows[i]->letterX;
                                }
                                gWindows[i]->letters[gWindows[i]->nletters].y0 = gWindows[i]->letterY;
                                gWindows[i]->letterX += work->width;
                                if (gWindows[i]->x + gWindows[i]->width < gWindows[i]->letterX) {
                                    if (*gWindows[i]->text == 1) {
                                        gWindows[i]->text++;
                                    }
                                    gWindows[i]->letterX = gWindows[i]->x;
                                    gWindows[i]->letterY += 13;
                                    gWindows[i]->lineEnds[gWindows[i]->row] = gWindows[i]->nletters + 1;
                                    gWindows[i]->row++;
                                    windowLinesUp(gWindows[i]);
                                }
                                gWindows[i]->letters[gWindows[i]->nletters].r0 = gWindows[i]->r;
                                gWindows[i]->letters[gWindows[i]->nletters].g0 = gWindows[i]->g;
                                gWindows[i]->letters[gWindows[i]->nletters].b0 = gWindows[i]->b;
                                gWindows[i]->nletters++;
                            }
                            gWindows[i]->plane++;
                            if ((gWindows[i]->plane & 3) == 0) {
                                gWindows[i]->texX += 3;
                            }
                            if (gWindows[i]->firstTexX + 0x3B < gWindows[i]->texX) {
                                gWindows[i]->texX = gWindows[i]->firstTexX;
                                gWindows[i]->texY += 0xC;
                            }
                        }
                    }
                }
            out:
                if (!gWindows[i]->state.bit.noChoice && gWindows[i]->order == 0 && !gWindows[i]->state.bit.busy) {
                    if (gWindows[i]->state.bit.face == 1 && gWindows[i]->state.bit.side == 0) {
                        handDraw(gWindows[i]->x + 0x51, gWindows[i]->y + gWindows[i]->state.bit.choice * 13 - 2, ot, buffer, gHandFrame >> 3, 0);
                    } else {
                        handDraw(gWindows[i]->x + 0x11, gWindows[i]->y + gWindows[i]->state.bit.choice * 13 - 2, ot, buffer, gHandFrame >> 3, 0);
                    }
                } else if (work->waits != 0 && !gWindows[i]->state.bit.noFrame) {
                    if (gWindows[i]->state.bit.face == 1 && gWindows[i]->state.bit.side == 0) {
                        handDraw(gWindows[i]->letterX + 0x40, gWindows[i]->letterY + 4, ot, buffer, gHandFrame >> 3, 2);
                    } else {
                        handDraw(gWindows[i]->letterX, gWindows[i]->letterY + 4, ot, buffer, gHandFrame >> 3, 2);
                    }
                }
                gWindows[i]->lineEnds[gWindows[i]->row] = gWindows[i]->nletters;
                work->prim = gPacket;
                gPacket += 0xC;
                if (gPacketEnd < work->prim + (gWindows[i]->nletters * 40 + 0x754)) {
                    continue;
                }
                SetDrawArea((DR_AREA *)work->prim, &gWindows[i]->screen[buffer]);
                addPrim(ot, work->prim);
                work->prim = gPacket;
                gPacket += gWindows[i]->nletters * 40;
                work->shadow = work->prim + gWindows[i]->nletters * 20;
                memcpy(work->prim, gWindows[i]->letters, gWindows[i]->nletters * 20);
                memcpy(work->shadow, gWindows[i]->letters, gWindows[i]->nletters * 20);
                if (gWindows[i]->state.bit.asks) {
                    if (!(gWindows[i]->state.w & 0x3FE)) {
                        work->redFrom = 0;
                    } else {
                        work->redFrom = gWindows[i]->lineEnds[gWindows[i]->state.bit.choice - 1];
                    }
                    work->redTo = gWindows[i]->lineEnds[gWindows[i]->state.bit.choice];
                }
                if (!(gWindows[i]->light & 0x80)) {
                    work->light = gWindows[i]->light;
                } else {
                    work->light = 0x80 - (gWindows[i]->light & 0x7F);
                }
                for (k = 0; k < gWindows[i]->nletters; k++) {
                    if (gWindows[i]->state.bit.fades) {
                        ((SPRT *)work->prim)->r0 = work->light;
                        ((SPRT *)work->prim)->g0 = work->light;
                        ((SPRT *)work->prim)->b0 = work->light;
                    }
                    if (((gWindows[i]->state.bit.noChoice) ? (1) : (!gWindows[i]->state.bit.busy)) && gWindows[i]->state.bit.asks && k >= work->redFrom && k < work->redTo && (u32)(work->light - 0x7D) < 7) {
                        ((SPRT *)work->prim)->r0 = 0x80;
                        ((SPRT *)work->prim)->g0 = 0x50;
                        ((SPRT *)work->prim)->b0 = 0x28;
                    }
                    if (gWindows[i]->redLetter == k) {
                        ((SPRT *)work->prim)->r0 = 0x80;
                        ((SPRT *)work->prim)->g0 = 0x50;
                        ((SPRT *)work->prim)->b0 = 0x28;
                    }
                    addPrim(ot, work->prim);
                    work->prim += 20;
                }
                work->prim = gPacket;
                gPacket += 0xC;
                *(DR_MODE *)work->prim = gWindows[i]->mode[0];
                addPrim(ot, work->prim);
                if (gWindows[i]->state.bit.shadow) {
                    work->light = 0;
                }
                for (k = 0; k < gWindows[i]->nletters; k++) {
                    ((SPRT *)work->shadow)->x0++;
                    ((SPRT *)work->shadow)->y0++;
                    ((SPRT *)work->shadow)->r0 = work->light;
                    ((SPRT *)work->shadow)->g0 = work->light;
                    ((SPRT *)work->shadow)->b0 = work->light;
                    addPrim(ot, work->shadow);
                    work->shadow += 20;
                }
                work->prim = gPacket;
                gPacket += 0xC;
                *(DR_MODE *)work->prim = gWindows[i]->mode[1];
                addPrim(ot, work->prim);
                work->prim = gPacket;
                gPacket += 0xC;
                SetDrawArea((DR_AREA *)work->prim, &gWindows[i]->area[buffer]);
                addPrim(ot, work->prim);
            }
            for (k = 0; k < gFrames; k++) {
                if (gWindows[i]->size != 0x1000) {
                    gWindows[i]->size += 0x100;
                    gWindows[i]->offX.w += gWindows[i]->stepX;
                    gWindows[i]->offY.w += gWindows[i]->stepY;
                }
            }
            if (!gWindows[i]->state.bit.noFrame) {
                work->scale.vx = gWindows[i]->size;
                work->scale.vy = gWindows[i]->size;
                work->scale.vz = 0x1000;
                svectorClear(&work->rot);
                RotMatrix_gte(&work->rot, &work->m);
                work->m.t[0] = gWindows[i]->x + (dx = gWindows[i]->width / 2 - 160) + gWindows[i]->offX.h.hi;
                work->m.t[1] = gWindows[i]->y + (dy = (gWindows[i]->rows * 13) / 2 - 120) + gWindows[i]->offY.h.hi;
                work->m.t[2] = 128;
                ScaleMatrix(&work->m, &work->scale);
                SetRotMatrix(&work->m);
                SetTransMatrix(&work->m);
                for (k = 0; k < 10; k++) {
                    if (gWindows[i]->frame[k].poly.r0 + gFrames * 6 < 0x80) {
                        gWindows[i]->frame[k].poly.r0 += gFrames * 6;
                        gWindows[i]->frame[k].poly.g0 += gFrames * 6;
                        gWindows[i]->frame[k].poly.b0 += gFrames * 6;
                    } else {
                        (gWindows[i]->frame + k)->poly.r0 = 0x80;
                        (gWindows[i]->frame + k)->poly.g0 = 0x80;
                        (gWindows[i]->frame + k)->poly.b0 = 0x80;
                    }
                }
                for (k = 0; k < 8; k++) {
                    RotTransPers4(&gWindows[i]->frame[k].corners[0], &gWindows[i]->frame[k].corners[1], &gWindows[i]->frame[k].corners[2], &gWindows[i]->frame[k].corners[3], (s32 *)&gWindows[i]->frame[k].poly.x0, (s32 *)&gWindows[i]->frame[k].poly.x1, (s32 *)&gWindows[i]->frame[k].poly.x2, (s32 *)&gWindows[i]->frame[k].poly.x3, &work->p, &work->flag);
                    work->prim = gPacket;
                    gPacket += 0x28;
                    *(POLY_FT4 *)work->prim = (gWindows[i]->frame + k)->poly;
                    addPrim(ot, work->prim);
                    work->prim = gPacket;
                    gPacket += 0x28;
                    *(POLY_FT4 *)work->prim = (gWindows[i]->frame + k)->poly;
                    ((POLY_FT4 *)work->prim)->tpage = GetTPage(1, 2, 0x380, 0);
                    ((POLY_FT4 *)work->prim)->clut = GetClut(0x100, 0xFE);
                    addPrim(ot, work->prim);
                    work->prim = gPacket;
                    gPacket += 0xC;
                    *(DR_TWIN *)work->prim = (gWindows[i]->frame + k)->window;
                    addPrim(ot, work->prim);
                }
                if (gWindows[i]->state.bit.face == 1 && gWindows[i]->state.bit.side == 0) {
                    work->faceX = -gWindows[i]->width / 2 + 0x1A;
                    work->corners[0].vx = work->faceX + 0x20;
                    work->corners[0].vy = -0x20;
                    work->corners[0].vz = 0;
                    work->corners[1].vx = work->faceX - 0x20;
                    work->corners[1].vy = -0x20;
                    work->corners[1].vz = 0;
                    work->corners[2].vx = work->faceX + 0x20;
                    work->corners[2].vy = 0x20;
                    work->corners[2].vz = 0;
                    work->corners[3].vx = work->faceX - 0x20;
                    work->corners[3].vy = 0x20;
                    work->corners[3].vz = 0;
                } else {
                    work->faceX = gWindows[i]->width / 2 - 0x1B;
                    work->corners[0].vx = work->faceX - 0x20;
                    work->corners[0].vy = -0x20;
                    work->corners[0].vz = 0;
                    work->corners[1].vx = work->faceX + 0x20;
                    work->corners[1].vy = -0x20;
                    work->corners[1].vz = 0;
                    work->corners[2].vx = work->faceX - 0x20;
                    work->corners[2].vy = 0x20;
                    work->corners[2].vz = 0;
                    work->corners[3].vx = work->faceX + 0x20;
                    work->corners[3].vy = 0x20;
                    work->corners[3].vz = 0;
                }
                polySetUv(&gWindows[i]->facePoly, gWindows[i]->faceU, gWindows[i]->faceV, 0x40, 0x40);
                if (gWindows[i]->state.bit.face) {
                    RotTransPers4(&work->corners[0], &work->corners[1], &work->corners[2], &work->corners[3], (s32 *)&gWindows[i]->facePoly.x0, (s32 *)&gWindows[i]->facePoly.x1, (s32 *)&gWindows[i]->facePoly.x2, (s32 *)&gWindows[i]->facePoly.x3, &work->p, &work->flag);
                    if (gWindows[i]->facePoly.r0 + gFrames * 6 < 0x80) {
                        gWindows[i]->facePoly.r0 += gFrames * 6;
                        gWindows[i]->facePoly.g0 += gFrames * 6;
                        gWindows[i]->facePoly.b0 += gFrames * 6;
                    } else {
                        gWindows[i]->facePoly.r0 = 0x80;
                        gWindows[i]->facePoly.g0 = 0x80;
                        gWindows[i]->facePoly.b0 = 0x80;
                    }
                    work->prim = gPacket;
                    gPacket += 0x28;
                    *(POLY_FT4 *)work->prim = gWindows[i]->facePoly;
                    addPrim(ot, work->prim);
                    work->prim = gPacket;
                    gPacket += 0x28;
                    *(POLY_FT4 *)work->prim = gWindows[i]->facePoly;
                    ((POLY_FT4 *)work->prim)->tpage = GetTPage(1, 2, 0x300, 0);
                    ((POLY_FT4 *)work->prim)->clut = GetClut(0, gWindows[i]->facePlace + 0xF7);
                    addPrim(ot, work->prim);
                    work->prim = gPacket;
                    gPacket += 0xC;
                    *(DR_TWIN *)work->prim = gWindows[i]->faceWindow;
                    addPrim(ot, work->prim);
                }
                for (k = 8; k < 10; k++) {
                    RotTransPers4(&gWindows[i]->frame[k].corners[0], &gWindows[i]->frame[k].corners[1], &gWindows[i]->frame[k].corners[2], &gWindows[i]->frame[k].corners[3], (s32 *)&gWindows[i]->frame[k].poly.x0, (s32 *)&gWindows[i]->frame[k].poly.x1, (s32 *)&gWindows[i]->frame[k].poly.x2, (s32 *)&gWindows[i]->frame[k].poly.x3, &work->p, &work->flag);
                    work->prim = gPacket;
                    gPacket += 0x28;
                    *(POLY_FT4 *)work->prim = (gWindows[i]->frame + k)->poly;
                    colorDarken(gWindowFrame, &((POLY_FT4 *)work->prim)->r0, &((POLY_FT4 *)work->prim)->g0, &((POLY_FT4 *)work->prim)->b0);
                    addPrim(ot, work->prim);
                    work->prim = gPacket;
                    gPacket += 0x28;
                    *(POLY_FT4 *)work->prim = (gWindows[i]->frame + k)->poly;
                    ((POLY_FT4 *)work->prim)->tpage = GetTPage(1, 2, 0x380, 0);
                    ((POLY_FT4 *)work->prim)->clut = GetClut(0x100, 0xFE);
                    colorDarken(gWindowFrame, &((POLY_FT4 *)work->prim)->r0, &((POLY_FT4 *)work->prim)->g0, &((POLY_FT4 *)work->prim)->b0);
                    addPrim(ot, work->prim);
                    work->prim = gPacket;
                    gPacket += 0xC;
                    *(DR_TWIN *)work->prim = (gWindows[i]->frame + k)->window;
                    addPrim(ot, work->prim);
                }
            }
        next:;
        }
    }
    SetGeomScreen(gCameraLens);
    gFrames = num;
}

/* Cut a rectangle so that it is inside another one. */
void rectClip(RECT *rect, RECT *limit) {
    if (rect->x >= limit->x + limit->w) {
        rect->x = limit->x;
        rect->y = limit->y;
        rect->w = 0;
        rect->h = 0;
        return;
    }
    if (rect->y >= limit->y + limit->h) {
        rect->x = limit->x;
        rect->y = limit->y;
        rect->w = 0;
        rect->h = 0;
        return;
    }
    if (rect->x < limit->x) {
        rect->w -= limit->x - rect->x;
        rect->x = limit->x;
    }
    if (rect->y < limit->y) {
        rect->h -= limit->y - rect->y;
        rect->y = limit->y;
    }
    if (rect->x + rect->w > limit->x + limit->w) {
        rect->w = limit->x + limit->w - rect->x;
    }
    if (rect->y + rect->h > limit->y + limit->h) {
        rect->h = limit->y + limit->h - rect->y;
    }
}

/* The corners of a rectangle. */
void rectCorners(SVECTOR *corners, s32 x, s32 y, s32 w, s32 h) {
    corners[0].vx = *(s16 *)&x;
    corners[0].vy = *(s16 *)&y;
    corners[0].vz = 0;
    corners[1].vx = *(s16 *)&x + *(s16 *)&w;
    corners[1].vy = *(s16 *)&y;
    corners[1].vz = 0;
    corners[2].vx = *(s16 *)&x;
    corners[2].vy = *(s16 *)&y + *(s16 *)&h;
    corners[2].vz = 0;
    corners[3].vx = *(s16 *)&x + *(s16 *)&w;
    corners[3].vy = *(s16 *)&y + *(s16 *)&h;
    corners[3].vz = 0;
}

/* Open a window with a text. Window 4 is the list of the key items.
 * flags: 0x10: no frame, 0x20: it is open at once, 0x100, 0x200: the letters fade in, out, 0x400: it stays when the speaker is off the screen, 0x800, 0x1000: the face is on the right, left.
 * It grows from (fromX, fromY), where the speaker is. The frame has ten parts (table gWindowPieces): four corners, four sides and two halves of the inside. */
void fieldWindowOpen(s16 window, s16 text, s16 x, s16 y, s16 columns, s16 rows, s16 texX, s16 texY, u16 flags, s16 speaker, s16 width, s32 fromX, s32 fromY, s32 place, s32 face, s32 under, s32 side) {
    s32 i, j, n, wayX, wayY, uAdd, vAdd, pieceX, pieceY, growW, growH;
    RECT rect;
    POLY_FT4 *poly;

    if (window != 4) {
        windowsNumber();
        for (i = 0; i < 4; i++) {
            if (gWindowIsOpen[i] != 0) {
                gWindows[i]->order++;
            }
        }
    }
    gWindowIsOpen[window] = 1;
    gWindows[window] = memAlloc(0x54C, 0, 2);
    if (window != 4) {
        gWindows[window]->letters = memAlloc(columns * ((rows * 5) << 2) * 4, 0, 2);
        gWindows[window]->zeros = memAlloc(columns * (rows << 1) * 4, 0, 2);
        n = columns * rows * 2;
    } else {
        gWindows[4]->letters = memAlloc(0x5280, 0, 2);
        gWindows[4]->zeros = memAlloc(0x840, 0, 2);
        n = 0x420;
    }
    gWindows[window]->lineEnds = memAlloc((rows + 2) * 2, 0, 2);
    for (j = 0; j < rows + 1; j++) {
        gWindows[window]->lineEnds[j] = 0;
    }
    gWindows[window]->letterX = gWindows[window]->x = x;
    gWindows[window]->letterY = gWindows[window]->y = y;
    gWindows[window]->columns = columns;
    gWindows[window]->rows = rows;
    gWindows[window]->texX = gWindows[window]->firstTexX = texX;
    gWindows[window]->texY = texY;
    gWindows[window]->row = gWindows[window]->loading = gWindows[window]->progress = gWindows[window]->state.bit.scrolls = gWindows[window]->state.bit.asks = gWindows[window]->pause = gWindows[window]->state.bit.number = gWindows[window]->state.bit.shadow = gWindows[window]->state.bit.nest = 0;
    gWindows[window]->state.bit.under = under;
    gWindows[window]->redLetter = -1;
    gWindows[window]->speed = 0x80;
    gWindows[window]->speaker = speaker;
    gWindows[window]->object = gScriptObjectIndex;
    gWindows[window]->width = width;
    gWindows[window]->state.bit.noChoice = 1;
    gWindows[window]->state.bit.busy = 1;
    gWindows[window]->state.bit.face = face;
    gWindows[window]->state.bit.side = side;
    if (flags & 0x1000) {
        gWindows[window]->state.bit.side = 0;
    }
    if (flags & 0x800) {
        gWindows[window]->state.bit.side = 1;
    }
    gWindows[window]->r = gWindows[window]->g = gWindows[window]->b = 0x80;
    gWindows[window]->state.bit.waits = 1;
    gWindows[window]->order = 0;
    if (!(flags & 0x400)) {
        gWindows[window]->state.bit.stays = 0;
    } else {
        gWindows[window]->state.bit.stays = 1;
    }
    gWindows[window]->texWindow[0].x = 0;
    gWindows[window]->texWindow[0].y = 0;
    gWindows[window]->texWindow[0].w = 0xFF;
    gWindows[window]->texWindow[0].h = 0xFF;
    gWindows[window]->texWindow[1].x = 0;
    gWindows[window]->texWindow[1].y = 0;
    gWindows[window]->texWindow[1].w = 0xFF;
    gWindows[window]->texWindow[1].h = 0xFF;
    if (flags & 0x300) {
        SetDrawMode(&gWindows[window]->mode[0], 0, 0, GetTPage(0, 1, texX, 0), &gWindows[window]->texWindow[0]);
        SetDrawMode(&gWindows[window]->mode[1], 0, 0, GetTPage(0, 2, texX, 0), &gWindows[window]->texWindow[1]);
    } else {
        SetDrawMode(&gWindows[window]->mode[0], 0, 0, GetTPage(0, 0, texX, 0), &gWindows[window]->texWindow[0]);
        SetDrawMode(&gWindows[window]->mode[1], 0, 0, GetTPage(0, 0, texX, 0), &gWindows[window]->texWindow[1]);
        gWindows[window]->state.bit.shadow = 1;
    }
    gWindows[window]->area[0].x = x;
    gWindows[window]->area[0].y = y;
    gWindows[window]->area[0].w = width;
    gWindows[window]->area[0].h = rows * 13;
    gWindows[window]->area[1].x = x + 0x140;
    gWindows[window]->area[1].y = y;
    gWindows[window]->area[1].w = width;
    gWindows[window]->area[1].h = rows * 13;
    gWindows[window]->screen[0].x = 0;
    gWindows[window]->screen[0].y = 0;
    gWindows[window]->screen[0].w = 0x140;
    gWindows[window]->screen[0].h = 0xE0;
    gWindows[window]->screen[1].x = 0x140;
    gWindows[window]->screen[1].y = 0;
    gWindows[window]->screen[1].w = 0x140;
    gWindows[window]->screen[1].h = 0xE0;
    rectClip(&gWindows[window]->area[0], &gWindows[window]->screen[0]);
    rectClip(&gWindows[window]->area[1], &gWindows[window]->screen[1]);
    if (!(flags & 0x20)) {
        gWindows[window]->size = 0;
        wayX = (fromX - x) << 16;
        gWindows[window]->offX.w = wayX;
        wayY = (fromY - y) << 16;
        gWindows[window]->offY.w = wayY;
        gWindows[window]->stepX = -wayX / 16;
        gWindows[window]->stepY = -wayY / 16;
    } else {
        gWindows[window]->size = 0x1000;
        gWindows[window]->offX.w = gWindows[window]->offY.w = gWindows[window]->stepX = gWindows[window]->stepY = 0;
    }
    gWindows[window]->light = 0x7F;
    gWindows[window]->facePlace = place;
    poly = &gWindows[window]->facePoly;
    SetPolyFT4(poly);
    poly->r0 = 0;
    poly->g0 = 0;
    poly->b0 = 0;
    poly->tpage = GetTPage(1, 1, 0x300, 0);
    poly->clut = GetClut(0, place + 0xF3);
    SetSemiTrans(poly, 1);
    gWindows[window]->faceU = (place & 1) << 6;
    gWindows[window]->faceV = (place >> 1) << 6;
    rect.x = 0;
    rect.y = 0;
    rect.w = 0xFF;
    rect.h = 0xFF;
    SetTexWindow(&gWindows[window]->faceWindow, &rect);
    if (!(flags & 0x100)) {
        gWindows[window]->state.bit.fadesIn = 0;
    } else {
        gWindows[window]->state.bit.fadesIn = 1;
        gWindows[window]->light = 0;
    }
    if (!(flags & 0x200)) {
        gWindows[window]->state.bit.fades = 0;
    } else {
        gWindows[window]->state.bit.fades = 1;
    }
    if (!(flags & 0x10)) {
        gWindows[window]->state.bit.noFrame = 0;
    } else {
        gWindows[window]->state.bit.noFrame = 1;
    }
    gMapObjects[gScriptObjectIndex].answer = 0xFF;
    for (j = 0; j < n; j++) {
        SetSprt(&gWindows[window]->letters[j]);
        (gWindows[window]->letters + j)->r0 = 0;
        (gWindows[window]->letters + j)->g0 = 0;
        (gWindows[window]->letters + j)->b0 = 0;
        gWindows[window]->zeros[j] = 0;
        (gWindows[window]->letters + j)->w = (gWindows[window]->letters + j)->h = 0xB;
        if (flags & 0x300) {
            SetSemiTrans(&gWindows[window]->letters[j], 1);
        }
    }
    width += 8;
    gWindows[window]->text = (u8 *)gAreaTexts + gAreaTexts[text].start;
    gWindows[window]->textEnd = (u8 *)gAreaTexts + gAreaTexts[text + 1].start;
    gWindows[window]->nletters = 0;
    gWindows[window]->plane = 0;
    for (i = 0; i < 10; i++) {
        vAdd = 0;
        uAdd = 0;
        j = i * 7;
        (gWindows[window]->frame + i)->texWindow.x = gWindowPieces[j];
        (gWindows[window]->frame + i)->texWindow.y = gWindowPieces[j + 1];
        (gWindows[window]->frame + i)->texWindow.w = gWindowPieces[j + 2];
        (gWindows[window]->frame + i)->texWindow.h = gWindowPieces[j + 3];
        SetPolyFT4(&(gWindows[window]->frame + i)->poly);
        (gWindows[window]->frame + i)->poly.r0 = 0;
        (gWindows[window]->frame + i)->poly.g0 = 0;
        (gWindows[window]->frame + i)->poly.b0 = 0;
        gWindows[window]->frame[i].poly.clut = GetClut(0x100, 0xFD);
        gWindows[window]->frame[i].poly.tpage = GetTPage(1, 1, 0x380, 0);
        SetSemiTrans(&(gWindows[window]->frame + i)->poly, 1);
        pieceX = 0;
        growH = 0;
        growW = 0;
        pieceY = -4;
        switch (gWindowPieces[j + 6]) {
        case 0:
            (gWindows[window]->frame + i)->texWindow.x = 0;
            (gWindows[window]->frame + i)->texWindow.y = 0;
            (gWindows[window]->frame + i)->texWindow.w = 0xFF;
            (gWindows[window]->frame + i)->texWindow.h = 0xFF;
            if (rows == 1) {
                growH -= 5;
            }
            break;
        case 1:
            (gWindows[window]->frame + i)->texWindow.x = 0;
            (gWindows[window]->frame + i)->texWindow.y = 0;
            (gWindows[window]->frame + i)->texWindow.w = 0xFF;
            (gWindows[window]->frame + i)->texWindow.h = 0xFF;
            pieceX = width;
            if (rows == 1) {
                growH -= 5;
            }
            break;
        case 2:
            (gWindows[window]->frame + i)->texWindow.x = 0;
            (gWindows[window]->frame + i)->texWindow.y = 0;
            (gWindows[window]->frame + i)->texWindow.w = 0xFF;
            (gWindows[window]->frame + i)->texWindow.h = 0xFF;
            pieceY = rows * 13 + 4;
            if (rows == 1) {
                pieceY += 6;
                growH -= 6;
                vAdd = 6;
            }
            break;
        case 3:
            (gWindows[window]->frame + i)->texWindow.x = 0;
            (gWindows[window]->frame + i)->texWindow.y = 0;
            (gWindows[window]->frame + i)->texWindow.w = 0xFF;
            (gWindows[window]->frame + i)->texWindow.h = 0xFF;
            pieceX = width;
            pieceY = rows * 13 + 4;
            if (rows == 1) {
                pieceY += 6;
                growH -= 6;
                vAdd = 6;
            }
            break;
        case 4:
            pieceX += 0x10;
            growW = width - gWindowPieces[j + 2] - 0x20;
            break;
        case 5:
            pieceX += 0x10;
            pieceY = rows * 13 + 4;
            growW = width - gWindowPieces[j + 2] - 0x20;
            break;
        case 6:
            pieceY += 0x10;
            growH = rows * 13 - gWindowPieces[j + 3] - 0x18;
            if (rows == 1) {
                growH = -0x10;
            }
            break;
        case 7:
            pieceY += 0x10;
            pieceX = width;
            growH = rows * 13 - gWindowPieces[j + 3] - 0x18;
            if (rows == 1) {
                growH = -0x10;
            }
            break;
        case 8:
            pieceX -= 4;
            pieceY -= 4;
            growW = (width + 8) / 2 - gWindowPieces[j + 2];
            growH = rows * 13 - gWindowPieces[j + 3] + 0x10;
            break;
        case 9:
            pieceY -= 4;
            pieceX = (width + 8) / 2 - 4;
            uAdd = (width + 8) / 2;
            growW = uAdd - gWindowPieces[j + 2];
            growH = rows * 13 - gWindowPieces[j + 3] + 0x10;
            break;
        default:
            pieceX = 0;
            pieceY = 0;
            break;
        }
        SetTexWindow(&gWindows[window]->frame[i].window, &gWindows[window]->frame[i].texWindow);
        rectCorners(gWindows[window]->frame[i].corners, pieceX + (gWindowPieces[j] - gWindowPieces[j + 4]) - width / 2, pieceY + (gWindowPieces[j + 1] - gWindowPieces[j + 5]) - (rows * 13) / 2, gWindowPieces[j + 2] + growW, gWindowPieces[j + 3] + growH);
        (gWindows[window]->frame + i)->poly.u0 = gWindowPieces[j] + uAdd;
        (gWindows[window]->frame + i)->poly.v0 = gWindowPieces[j + 1] + vAdd;
        (gWindows[window]->frame + i)->poly.u1 = gWindowPieces[j] + gWindowPieces[j + 2] + growW + uAdd;
        (gWindows[window]->frame + i)->poly.v1 = gWindowPieces[j + 1] + vAdd;
        (gWindows[window]->frame + i)->poly.u2 = gWindowPieces[j] + uAdd;
        (gWindows[window]->frame + i)->poly.v2 = gWindowPieces[j + 1] + gWindowPieces[j + 3] + growH + vAdd;
        (gWindows[window]->frame + i)->poly.u3 = gWindowPieces[j] + gWindowPieces[j + 2] + growW + uAdd;
        (gWindows[window]->frame + i)->poly.v3 = gWindowPieces[j + 1] + gWindowPieces[j + 3] + growH + vAdd;
    }
}

/* Number the open windows again, the newest is 0. */
void windowsNumber(void) {
    s16 list[4];
    s32 n = 0;
    s32 k, j;

    for (k = 0; k < 4; k++) {
        for (j = 0; j < 4; j++) {
            if (gWindowIsOpen[j] != 0 && gWindows[j]->order == k) {
                list[n++] = j;
            }
        }
    }
    for (k = 0; k < n; k++) {
        gWindows[list[k]]->order = k;
    }
}

/* Columns of a text, at most 22. */
s32 textColumns(s32 text) {
    s32 columns = gAreaTexts[text].columns;

    if (columns >= 0x17) {
        columns = 0x16;
    }
    return columns;
}

/* Bytes that the first n letters of a text take. A letter from 0xF8 on has two bytes. */
s32 textBytes(u8 *text, s32 n) {
    s32 off = 0;
    s32 i = 0;

    do {
        u8 letter = text[off];

        if (letter < 0x20) {
            break;
        }
        if (letter < 0xF8) {
            off++;
        } else {
            off += 2;
        }
    } while (++i < n);
    return off;
}

/* A letter as a capital. */
s32 letterToCapital(s32 letter) {
    if ((u32)(letter - 0x4C) < 0x1A) {
        letter -= 0x1A;
    } else {
        switch (letter) {
        case 0x90:
            letter = 0x85;
            break;
        case 0x9D:
            letter = 0x8C;
            break;
        case 0xA1:
            letter = 0x8A;
            break;
        case 0x95:
            letter = 0x88;
            break;
        case 0x99:
            letter = 0xA6;
            break;
        }
    }
    return letter;
}

/* The first n letters of a name. */
static __inline__ void cutName(u8 *name, s32 n) {
    *(NameText *)gNameEdited = *(NameText *)name;
    gNameEdited[textBytes(name, n)] = 0;
}

/* Width of a name or word in dots, as the window will show it (see windowsRun). */
s32 wordWidth(s32 group, s32 n, s32 window, s32 speaker) {
    s32 width = 0;
    u8 *word;
    s32 end, letter;

    if (group == 1) {
        if (n & 0x80) {
            if (n == 0x83) {
                word = fieldTextGet(group, 0xD);
                cutName(word, 3);
            } else {
                if (gSave.chars[0].portrait == 0x31 && gField.bits.bit.ownName == 0) {
                    word = fieldTextGet(group, 0x31);
                } else {
                    word = fieldTextGet(group, 0);
                }
                cutName(word, n - 0x80);
            }
            word = gNameEdited;
        } else {
            word = fieldTextGet(group, n);
        }
        if (gNameEndings[window] != 0) {
            *(CharName *)gNameEdited = *(CharName *)word;
            end = textBytes(word, 6);
            letter = gNameEdited[end - 1];
            if ((u8)letter != 0x3A && (u8)letter != 0x4A && (u8)letter != 0x54 && (u8)letter != 0x64) {
                if ((u32)(letter - 0x32) < 0x1A) {
                    if (gNameEndings[window] == 1) {
                        gNameEdited[end] = 0x4A;
                    } else {
                        gNameEdited[end] = 0x3A;
                    }
                } else {
                    if (gNameEndings[window] == 1) {
                        gNameEdited[end] = 0x64;
                    } else {
                        gNameEdited[end] = 0x54;
                    }
                }
                gNameEdited[end + 1] = 0;
                word = gNameEdited;
            }
            gNameEndings[window] = 0;
        }
    } else {
        word = fieldTextGet(group, n);
    }
    while (1) {
        if (*word < 0x20) {
            switch (*word) {
            case 8:
                word++;
                width += wordWidth(1, *word, window, speaker);
                word++;
                break;
            case 4:
            case 5:
            case 0xE:
            case 0xF:
            case 0x16:
            case 0x17:
            case 0x1C:
            case 0x1E:
                word += 2;
                break;
            default:
                gWordCase[window] = 0;
                gNameEndings[window] = 0;
                return width;
            }
        } else {
            if (gAllCapitals[window] == 1) {
                goto kana;
            }
            switch (gWordCase[window]) {
            case 0:
            plain:
                width += gLetterWidths[(*word - 0x20) & 0xFF];
                word++;
                break;
            case 2:
            kana:
                width += gLetterWidths[(letterToCapital(*word) - 0x20) & 0xFF];
                word++;
                break;
            case 3:
                if (speaker != 0x23) {
                    goto plain;
                }
            case 1:
                width += gLetterWidths[(letterToCapital(*word++) - 0x20) & 0xFF];
                gWordCase[window] = 0;
                break;
            }
        }
    }
}

/* Width of the longest line of a text in dots. Character 8 speaks in capitals only. */
s32 textWidth(s32 text, s32 speaker, s32 window) {
    u8 *letter, *end;
    s32 max, width, n;

    letter = (u8 *)gAreaTexts + gAreaTexts[text].start;
    end = (u8 *)gAreaTexts + gAreaTexts[text + 1].start;
    gWordCase[window] = 0;
    gNameEndings[window] = 0;
    if (speaker == 8) {
        gAllCapitals[window] = 1;
    } else {
        gAllCapitals[window] = 0;
    }
    max = 0;
    width = 0;
    do {
        if (*letter < 0x20) {
            switch (*letter) {
            case 0:
            case 2:
                width += 12;
            case 1:
                if (width >= max) {
                    max = width;
                }
                width = 0;
                letter++;
                break;
            case 3:
            case 0x1F:
                letter++;
                break;
            case 6:
                if (width >= max) {
                    max = width;
                }
                width = 0;
            case 4:
            case 5:
            case 0xE:
            case 0xF:
            case 0x16:
            case 0x17:
            skip2:
                letter += 2;
                break;
            case 7:
                letter++;
                width += wordWidth(0, letter[0] | (letter[1] << 8), window, speaker);
                letter += 2;
                break;
            case 0x19:
                letter++;
                width += wordWidth(0, variableGet(*letter * 2 + 0x1A), window, speaker);
                letter++;
                break;
            case 0x1B:
                letter++;
                width += wordWidth(3, buttonForAction(0, *letter), window, speaker);
                letter++;
                break;
            case 8:
                letter++;
                width += wordWidth(1, *letter, window, speaker);
                letter++;
                break;
            case 0x15:
                letter++;
                n = variableGet(*letter * 2 + 0x1A);
                if (n < 0x2C) {
                    if (gSave.chars[n].portrait == 0x31 && gField.bits.bit.ownName == 0) {
                        n = 0x31;
                    }
                } else {
                    n = 0;
                }
                width += wordWidth(1, n, window, speaker);
                letter++;
                break;
            case 0x18:
                letter++;
                n = gParty[*letter];
                if (n == 0xFF) {
                    n = 0;
                }
                if (gSave.chars[n].portrait == 0x31 && gField.bits.bit.ownName == 0) {
                    width += wordWidth(1, 0x31, window, speaker);
                } else {
                    width += wordWidth(1, gParty[*letter], window, speaker);
                }
                letter++;
                break;
            case 9:
                letter += 3;
                break;
            case 0xA:
                width += 0x48;
                goto skip2;
            case 0xB:
                width += 0x30;
                goto skip2;
            case 0x10:
                width -= 0x50;
                goto skip2;
            case 0x1C:
                letter++;
                gWordCase[window] = *letter++ + 1;
                break;
            case 0x1E:
                letter++;
                gNameEndings[window] = *letter++ + 1;
                break;
            case 0x12:
                letter++;
                width += wordWidth(*letter + 6, speaker, window, speaker);
                letter++;
                break;
            }
        } else {
            if (gAllCapitals[window] == 1) {
                width += gLetterWidths[(letterToCapital(*letter) - 0x20) & 0xFF];
            } else {
                width += gLetterWidths[(*letter - 0x20) & 0xFF];
            }
            letter++;
        }
    } while (letter < end);
    return max;
}

/* Rows of a text. */
u16 textRows(s32 text) {
    return gAreaTexts[text].rows;
}

/* Put a letter of the font (11 x 12, a bit for each dot) into a picture with 4 bits for each dot, in one of its four planes. */
void glyphToPicture(void *dst, Glyph *glyph, s32 plane) {
    u16 *src = (u16 *)glyph;
    s32 highBit = 0x10 << plane;
    s32 lowBit = 1 << plane;
    s32 i, j;

    for (i = 0; i < 12; i++) {
        u32 bits = *src;

        for (j = 0; j < 11; j++) {
            if (bits & 0x8000) {
                if (j & 1) {
                    ((u8 *)dst)[i * 8 + (j >> 1)] |= highBit;
                } else {
                    ((u8 *)dst)[i * 8 + (j >> 1)] |= lowBit;
                }
            }
            bits <<= 1;
        }
        src++;
    }
}

/* Square opens the list of the key items, if nothing else is going on. */
void keyItemListCheck(void) {
    if (gKeyItemWindowIsOpen == 0 && windowWaitsForPlayer() == 0 && windowIsOpen() == 0 && !((gFieldBits >> 1) & 1) && gMenuWanted == 0 && gSaveAtEndWanted == 0 && gMenuByPlayerWanted == 0 && gNameEntryWanted == 0
        && gElementShopWanted == 0 && gTraderWanted == 0 && gSmithWanted == 0 && gNewGamePlusWanted == 0 && gStartScreenWanted == 0 && (gJustPressed & 0x80)) {
        fieldWindowOpen(4, 0, 0x28, 0x78, 0x14, 6, 0x280, 0x4E, 0, 0, 0xF0, 0x28, 0x78, 0xFF, 0, 0, 0);
    }
}
