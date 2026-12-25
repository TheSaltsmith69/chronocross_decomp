#include "battle.h"
#include "ov_battle/battle_parts.h"

/* Messages, and drawing text. */

/* On every vertical blank: the texts go on by themselves. R2: twice as fast, L2: half as fast. */
void textVblank(void) {
    s32 n = 1;
    s32 i, j;
    Battle *battle;

    if (gSpeedButtonsWork && (gControllers->held & 2))
        n = 2;
    battle = &gBattle;
    if (battle->messageOpen) {
        if (battle->messageTime == 0 || --battle->messageTime == 0) {
            windowClose(3, 1);
            battle->messageOpen = 0;
        }
    }
    gTextFrameOdd = !gTextFrameOdd;
    if (!gSpeedButtonsWork || !(gControllers->held & 1) || gTextFrameOdd) {
        for (j = 0; j < n; j++) {
            for (i = 0; i < 2; i++) {
                if (gTextWindows[i].waits == 1) {
                    if (--gTextWindows[i].wait <= 0)
                        gTextWindows[i].waits = 2;
                }
            }
        }
    }
}

/* Start the text of a window; it lies from start to end. */
void textStart(s32 i, TextWindow *window, s32 start, s32 end) {
    u8 *t;

    window->buffer = 1;
    window->isMessage = i ^ 1;
    window->b = 0x80;
    window->g = 0x80;
    window->r = 0x80;
    t = window->text;
    window->pageLeft = 0;
    window->pagePlane = 0;
    window->pageV = 0;
    window->pageU = 0;
    window->ntext = 0;
    window->firstLetter = 0;
    window->noButton = 0;
    window->endState = 0;
    window->waits = 0;
    window->nwaits = 0;
    window->inserted = 0;
    window->nread = 0;
    window->nloaded = 0;
    window->length = end - start;
    window->window = i + 3;
    window->loading = 1;
    window->on = 1;
    window->next = t;
    window->shown = window->text;
}

/* Begin to load the text of the next message. */
void messageLoad(void) {
    TextWindow *window = gTextWindows;
    Message *message = &gMessages[gMessageShown & 0xF];
    TextEntry *x;
    s32 start, end;

    if (message->stage != 0 && message->stage != 2 && message->stage != 3 && window->wait == 0) {
        x = &((TextEntry *)gBattleTexts)[message->text];
        start = x[0].offset;
        end = x[1].offset;
        window->text = gBattleTexts + start;
        textStart(0, window, start, end);
        window->vramX = 0x3C0;
        window->vramY = 0x1EA;
        window->x = 0x20;
        window->y = 0x90;
        message->stage = 2;
    }
}

/* Open the window for it. */
void messageOpen(void) {
    if (gMessages[gMessageShown & 0xF].ready) {
        Battle *battle;

        windowOpen(3, 0x20, 0x90, 0x100, 10, 0, 0, 0, 0x10);
        battle = &gBattle;
        battle->messageTime = 0x78;
        battle->messageOpen = 1;
        gMessages[gMessageShown & 0xF].stage = 3;
        gMessages[gMessageShown & 0xF].ready = 0;
    }
}

/* A letter of a text, with its shadow, ... */
void textDrawLetter(s16 x, s16 y, u8 u, u8 v, u8 color) {
    POLY_FT4 *poly, *shadow;

    poly = (POLY_FT4 *)gPacket;
    gPacket = (u8 *)(poly + 1);
    SetPolyFT4(poly);
    poly->x0 = x;
    poly->y0 = y;
    poly->x1 = x + 12;
    poly->y1 = y;
    poly->x2 = x;
    poly->y2 = y + 12;
    poly->x3 = x + 12;
    poly->y3 = y + 12;
    poly->u0 = u;
    poly->v0 = v;
    poly->u1 = u + 12;
    poly->v1 = v;
    poly->u2 = u;
    poly->v2 = v + 12;
    poly->u3 = u + 12;
    poly->v3 = v + 12;
    poly->tpage = GetTPage(0, 0, gLetterPageX, 0x100);
    poly->clut = GetClut(color * 16 + 0x100, 0xFF);
    poly->r0 = gTextWindows[gTextWindow].r;
    poly->g0 = gTextWindows[gTextWindow].g;
    poly->b0 = gTextWindows[gTextWindow].b;
    AddPrim(gDrawBuffer->ot2, poly);
    shadow = (POLY_FT4 *)gPacket;
    gPacket = (u8 *)(shadow + 1);
    memmove(shadow, poly, sizeof(POLY_FT4));
    shadow->x0 = x + 1;
    shadow->y0 = y + 1;
    shadow->x1 = x + 13;
    shadow->y1 = y + 1;
    shadow->x2 = x + 1;
    shadow->y2 = y + 13;
    shadow->x3 = x + 13;
    shadow->y3 = y + 13;
    shadow->clut = GetClut(color * 16 + 0x140, 0xFF);
    shadow->r0 = 0x80;
    shadow->g0 = 0x80;
    shadow->b0 = 0x80;
    AddPrim(gDrawBuffer->ot2, shadow);
}

/* ... and a narrow one. */
void textDrawNarrowLetter(s16 x, s16 y, u8 u, u8 v, u8 color) {
    POLY_FT4 *poly, *shadow;

    poly = (POLY_FT4 *)gPacket;
    gPacket = (u8 *)(poly + 1);
    SetPolyFT4(poly);
    poly->u0 = u;
    poly->v0 = v;
    poly->u1 = u + 8;
    poly->v1 = v;
    poly->u2 = u;
    poly->v2 = v + 12;
    poly->u3 = u + 8;
    poly->v3 = v + 12;
    poly->x0 = x;
    poly->y0 = y;
    poly->x1 = x + 8;
    poly->y1 = y;
    poly->x2 = x;
    poly->y2 = y + 12;
    poly->x3 = x + 8;
    poly->y3 = y + 12;
    poly->tpage = GetTPage(0, 0, gLetterPageX, 0x100);
    poly->clut = GetClut(color * 16 + 0x100, 0xFF);
    poly->r0 = gTextWindows[gTextWindow].r;
    poly->g0 = gTextWindows[gTextWindow].g;
    poly->b0 = gTextWindows[gTextWindow].b;
    AddPrim(gDrawBuffer->ot2, poly);
    shadow = (POLY_FT4 *)gPacket;
    gPacket = (u8 *)(shadow + 1);
    memmove(shadow, poly, sizeof(POLY_FT4));
    shadow->x0 = x + 1;
    shadow->y0 = y + 1;
    shadow->x1 = x + 9;
    shadow->y1 = y + 1;
    shadow->x2 = x + 1;
    shadow->y2 = y + 13;
    shadow->x3 = x + 9;
    shadow->y3 = y + 13;
    shadow->clut = GetClut(color * 16 + 0x140, 0xFF);
    shadow->r0 = 0x80;
    shadow->g0 = 0x80;
    shadow->b0 = 0x80;
    AddPrim(gDrawBuffer->ot2, shadow);
}

/* Draw both texts as far as they have been typed, following the control codes in them: 0: end, 1: new line,
 * 2: new page, 4 and 6: wait, 7: item or element, 9: monster, 0xE: color, 0x15: who, 0x1A: a variable. */
void textDraw(void) {
    s32 w, x, y, n, col, line;
    TextWindow *t;
    Message *message;
    u8 *letter, *back, *nameCode;
    u8 u, v, sub, b3B, more, ins;

    for (w = 0; w < 2; w++) {
        if (gWindowStates[w + 3] != 2)
            continue;
        t = &gTextWindows[w];
        message = &gMessages[gMessageShown & 0xF];
        if (t->on == 0)
            continue;
        letter = t->shown;
        x = t->x;
        y = t->y;
        gTextWindow = w;
        more = 1;
        u = t->pageU;
        v = t->pageV;
        sub = t->pagePlane;
        b3B = t->pageLeft;
        t->r = t->g = t->b = 0x80;
        gLetterPageX = 0x1C0;
        ins = 0;
        if (t->isMessage) {
            v = 0xEA;
            gLetterPageX = 0x3C0;
        }
        n = t->firstLetter;
        col = n - n / 64 * 64;
        line = 0;
        for (; n < t->nloaded; letter++) {
            if (!more)
                break;
            if (*letter >= 0x20) {
                textDrawLetter(x, y, u, v, sub);
                x += gLetterWidths[*letter - 0x20];
                if (++sub >= 4) {
                    sub = 0;
                    u += 0x10;
                }
                n++;
                col++;
                if (col >= 0x40) {
                    col = 0;
                    u = 0;
                    v += 0xC;
                }
            } else if (ins) {
                switch (*letter) {
                case 0:
                case 1:
                    letter = back;
                    ins = 0;
                    break;
                }
            } else {
                switch (*letter) {
                case 0:
                    fontSelect(0xAC);
                    fontDrawPlain(x, y - 8, ((gBattleFrame & 0x3F) >> 3) + 1);
                    more = 0;
                    t->endState = 1;
                    break;
                case 1:
                    x = t->x;
                    y += 0x10;
                    break;
                case 0x15:
                    ins = 1;
                    letter++;
                    back = letter;
                    if (message->who < 0x40) {
                        letter = gSaveNames[message->who];
                    } else {
                        letter = archiveText(6, message->who - 0x40);
                    }
                    letter--;
                    break;
                case 7:
                    ins = 1;
                    letter += 2;
                    back = letter;
                    if (message->what >= 0x200) {
                        letter = archiveText(4, message->what - 0x200);
                    } else {
                        letter = archiveText(0, message->what);
                    }
                    letter--;
                    break;
                case 9:
                    ins = 1;
                    letter++;
                    nameCode = letter++;
                    back = letter;
                    letter = archiveText(6, (nameCode[1] << 8) | nameCode[0]);
                    letter--;
                    break;
                case 0x1A:
                    ins = 1;
                    letter++;
                    back = letter;
                    letter = gBattleTextNumbers[gBattleScripts->vars[*letter + 0x1C]];
                    letter--;
                    break;
                case 0xE:
                    letter++;
                    t->r = gBattleTextColors[*letter][0];
                    t->g = gBattleTextColors[*letter][1];
                    t->b = gBattleTextColors[*letter][2];
                    break;
                case 4:
                    if (line == t->nwaits) {
                        if (t->waits == 0) {
                            more = 0;
                            t->wait = letter[1];
                            t->waits = 1;
                        } else if (t->waits == 2) {
                            letter++;
                            line++;
                            t->waits = 0;
                            t->nwaits++;
                        } else {
                            more = 0;
                        }
                    } else {
                        letter++;
                        line++;
                    }
                    break;
                case 6:
                    if (t->waits == 0) {
                        more = 0;
                        t->wait = letter[1];
                        t->waits = 1;
                        t->noButton = 1;
                    } else if (t->waits == 2) {
                        letter++;
                        line++;
                        t->waits = 0;
                        t->endState = 1;
                        t->nwaits++;
                    } else {
                        more = 0;
                    }
                    break;
                case 2:
                    switch (t->endState) {
                    case 0:
                        fontSelect(0xAC);
                        fontDrawPlain(x, y - 8, ((gBattleFrame & 0x3F) >> 3) + 1);
                        t->endState = 2;
                        break;
                    case 2:
                        fontSelect(0xAC);
                        fontDrawPlain(x, y - 8, ((gBattleFrame & 0x3F) >> 3) + 1);
                        break;
                    case 3:
                        letter += 2;
                        t->endState = 0;
                        t->shown = letter;
                        y = t->y;
                        x = t->x;
                        t->pageU = u;
                        t->pageV = v;
                        t->pagePlane = sub;
                        t->pageLeft = b3B;
                        t->firstLetter = n;
                        break;
                    }
                    more = 0;
                    break;
                }
            }
        }
    }
}

/* FAKE: alignment word after the jump table */

/* Draw the next four letters of the texts into the video memory; the codes are those of textDraw. */
void textToVram(void) {
    RECT r;
    s32 i, n;
    u8 more;
    s16 letter;
    s32 k;
    u8 *text, *nameCode;
    TextWindow *t;
    Message *message;

    for (i = 0; i < 2; i++) {
        t = &gTextWindows[i];
        message = &gMessages[gMessageShown & 0xF];
        if (t->loading != 0 && (i != 0 || message->stage == 2)) {
            n = 0;
            more = 1;
            text = t->next;
            t->buffer ^= 1;
            bzero(t->buffer ? t->buffers[1] : t->buffers[0], 0x100);
            r.x = t->vramX + (t->nloaded & 0x3C);
            r.y = t->vramY + (t->nloaded >> 6) * 12;
            r.w = 4;
            r.h = 12;
            while (more && n < 4) {
                if (*text >= 0x20) {
                    if (*text >= 0xF8) {
                        letter = *text - 0xF7;
                        text++;
                        t->nread++;
                        if (t->inserted) {
                            t->length++;
                        } else {
                            t->ntext++;
                        }
                        k = *text + (letter << 8) - 0x20;
                    } else {
                        k = *text - 0x20;
                    }
                    smallLetterToPicture(k, n, t->buffer ? t->buffers[1] : t->buffers[0]);
                    n++;
                    t->nloaded++;
                    if (t->inserted) {
                        t->length++;
                    } else {
                        t->ntext++;
                    }
                } else if (t->inserted) {
                    switch (*text) {
                    case 0:
                    case 1:
                        text = t->back;
                        t->inserted = 0;
                        t->nlines++;
                        break;
                    }
                } else {
                    switch (*text) {
                    case 0:
                    case 6:
                        more = 0;
                        t->loading = 0;
                        t->nloaded++;
                        t->ntext++;
                        break;
                    case 0x15:
                        do {
                            text++;
                        } while (0); /* FAKE: extra register weight for text */
                        t->inserted = 1;
                        t->back = text;
                        if (message->who < 0x40) {
                            text = gSaveNames[message->who];
                        } else {
                            text = archiveText(6, message->who - 0x40);
                        }
                        text--;
                        t->ntext += 2;
                        break;
                    case 0x1A:
                        text++;
                        t->inserted = 1;
                        t->back = text;
                        text = gBattleTextNumbers[gBattleScripts->vars[*text + 0x1C]];
                        t->ntext++;
                        text--;
                        break;
                    case 7:
                        do {
                            text += 2;
                        } while (0); /* FAKE: extra register weight for text */
                        t->inserted = 1;
                        t->back = text;
                        if (message->what >= 0x200) {
                            text = archiveText(4, message->what - 0x200);
                        } else {
                            text = archiveText(0, message->what);
                        }
                        text--;
                        t->ntext += 2;
                        break;
                    case 9:
                        text++;
                        nameCode = text;
                        text++;
                        t->inserted = 1;
                        t->back = text;
                        text = archiveText(6, (nameCode[1] << 8) | nameCode[0]);
                        text--;
                        t->ntext += 2;
                        break;
                    case 4:
                    case 0xE:
                        text++;
                        t->nread++;
                        t->ntext++;
                        break;
                    }
                }
                do {
                    text++;
                } while (0); /* FAKE: extra register weight for text */
                if (++t->nread >= t->length - 1) {
                    t->loading = 0;
                    more = 0;
                }
            }
            t->next = text;
            LoadImage(&r, t->buffer ? t->buffers[1] : t->buffers[0]);
        }
    }
}
