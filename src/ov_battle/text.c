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

/* Start the text of a window; it lies from lo to hi. */
void textStart(s32 i, TextWindow *p, s32 lo, s32 hi) {
    u8 *t;

    p->buffer = 1;
    p->isMessage = i ^ 1;
    p->b = 0x80;
    p->g = 0x80;
    p->r = 0x80;
    t = p->text;
    p->pageLeft = 0;
    p->pagePlane = 0;
    p->pageV = 0;
    p->pageU = 0;
    p->ntext = 0;
    p->firstLetter = 0;
    p->noButton = 0;
    p->endState = 0;
    p->waits = 0;
    p->nwaits = 0;
    p->inserted = 0;
    p->nread = 0;
    p->nloaded = 0;
    p->length = hi - lo;
    p->window = i + 3;
    p->loading = 1;
    p->on = 1;
    p->next = t;
    p->shown = p->text;
}

/* Begin to load the text of the next message. */
void messageLoad(void) {
    TextWindow *m = gTextWindows;
    Message *s = &gMessages[gMessageShown & 0xF];
    TextEntry *x;
    s32 lo, hi;

    if (s->stage != 0 && s->stage != 2 && s->stage != 3 && m->wait == 0) {
        x = &((TextEntry *)gBattleTexts)[s->text];
        lo = x[0].offset;
        hi = x[1].offset;
        m->text = gBattleTexts + lo;
        textStart(0, m, lo, hi);
        m->vramX = 0x3C0;
        m->vramY = 0x1EA;
        m->x = 0x20;
        m->y = 0x90;
        s->stage = 2;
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
    POLY_FT4 *p, *q;

    p = (POLY_FT4 *)gPacket;
    gPacket = (u8 *)(p + 1);
    SetPolyFT4(p);
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 12;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 12;
    p->x3 = x + 12;
    p->y3 = y + 12;
    p->u0 = u;
    p->v0 = v;
    p->u1 = u + 12;
    p->v1 = v;
    p->u2 = u;
    p->v2 = v + 12;
    p->u3 = u + 12;
    p->v3 = v + 12;
    p->tpage = GetTPage(0, 0, gLetterPageX, 0x100);
    p->clut = GetClut(color * 16 + 0x100, 0xFF);
    p->r0 = gTextWindows[gTextWindow].r;
    p->g0 = gTextWindows[gTextWindow].g;
    p->b0 = gTextWindows[gTextWindow].b;
    AddPrim(gDrawBuffer->ot2, p);
    q = (POLY_FT4 *)gPacket;
    gPacket = (u8 *)(q + 1);
    memmove(q, p, sizeof(POLY_FT4));
    q->x0 = x + 1;
    q->y0 = y + 1;
    q->x1 = x + 13;
    q->y1 = y + 1;
    q->x2 = x + 1;
    q->y2 = y + 13;
    q->x3 = x + 13;
    q->y3 = y + 13;
    q->clut = GetClut(color * 16 + 0x140, 0xFF);
    q->r0 = 0x80;
    q->g0 = 0x80;
    q->b0 = 0x80;
    AddPrim(gDrawBuffer->ot2, q);
}

/* ... and a narrow one. */
void textDrawNarrowLetter(s16 x, s16 y, u8 u, u8 v, u8 color) {
    POLY_FT4 *p, *q;

    p = (POLY_FT4 *)gPacket;
    gPacket = (u8 *)(p + 1);
    SetPolyFT4(p);
    p->u0 = u;
    p->v0 = v;
    p->u1 = u + 8;
    p->v1 = v;
    p->u2 = u;
    p->v2 = v + 12;
    p->u3 = u + 8;
    p->v3 = v + 12;
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 8;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 12;
    p->x3 = x + 8;
    p->y3 = y + 12;
    p->tpage = GetTPage(0, 0, gLetterPageX, 0x100);
    p->clut = GetClut(color * 16 + 0x100, 0xFF);
    p->r0 = gTextWindows[gTextWindow].r;
    p->g0 = gTextWindows[gTextWindow].g;
    p->b0 = gTextWindows[gTextWindow].b;
    AddPrim(gDrawBuffer->ot2, p);
    q = (POLY_FT4 *)gPacket;
    gPacket = (u8 *)(q + 1);
    memmove(q, p, sizeof(POLY_FT4));
    q->x0 = x + 1;
    q->y0 = y + 1;
    q->x1 = x + 9;
    q->y1 = y + 1;
    q->x2 = x + 1;
    q->y2 = y + 13;
    q->x3 = x + 9;
    q->y3 = y + 13;
    q->clut = GetClut(color * 16 + 0x140, 0xFF);
    q->r0 = 0x80;
    q->g0 = 0x80;
    q->b0 = 0x80;
    AddPrim(gDrawBuffer->ot2, q);
}

/* Draw both texts as far as they have been typed, following the control codes in them: 0: end, 1: new line,
 * 2: new page, 4 and 6: wait, 7: item or element, 9: monster, 0xE: color, 0x15: who, 0x1A: a variable. */
void textDraw(void) {
    s32 w, x, y, n, col, line;
    TextWindow *t;
    Message *e;
    u8 *s, *back, *p;
    u8 u, v, sub, b3B, go, ins;

    for (w = 0; w < 2; w++) {
        if (gWindowStates[w + 3] != 2)
            continue;
        t = &gTextWindows[w];
        e = &gMessages[gMessageShown & 0xF];
        if (t->on == 0)
            continue;
        s = t->shown;
        x = t->x;
        y = t->y;
        gTextWindow = w;
        go = 1;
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
        for (; n < t->nloaded; s++) {
            if (!go)
                break;
            if (*s >= 0x20) {
                textDrawLetter(x, y, u, v, sub);
                x += gLetterWidths[*s - 0x20];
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
                switch (*s) {
                case 0:
                case 1:
                    s = back;
                    ins = 0;
                    break;
                }
            } else {
                switch (*s) {
                case 0:
                    fontSelect(0xAC);
                    fontDrawPlain(x, y - 8, ((gBattleFrame & 0x3F) >> 3) + 1);
                    go = 0;
                    t->endState = 1;
                    break;
                case 1:
                    x = t->x;
                    y += 0x10;
                    break;
                case 0x15:
                    ins = 1;
                    s++;
                    back = s;
                    if (e->who < 0x40) {
                        s = gSaveNames[e->who];
                    } else {
                        s = archiveText(6, e->who - 0x40);
                    }
                    s--;
                    break;
                case 7:
                    ins = 1;
                    s += 2;
                    back = s;
                    if (e->what >= 0x200) {
                        s = archiveText(4, e->what - 0x200);
                    } else {
                        s = archiveText(0, e->what);
                    }
                    s--;
                    break;
                case 9:
                    ins = 1;
                    s++;
                    p = s++;
                    back = s;
                    s = archiveText(6, (p[1] << 8) | p[0]);
                    s--;
                    break;
                case 0x1A:
                    ins = 1;
                    s++;
                    back = s;
                    s = gBattleTextNumbers[gBattleScripts->vars[*s + 0x1C]];
                    s--;
                    break;
                case 0xE:
                    s++;
                    t->r = gBattleTextColors[*s][0];
                    t->g = gBattleTextColors[*s][1];
                    t->b = gBattleTextColors[*s][2];
                    break;
                case 4:
                    if (line == t->nwaits) {
                        if (t->waits == 0) {
                            go = 0;
                            t->wait = s[1];
                            t->waits = 1;
                        } else if (t->waits == 2) {
                            s++;
                            line++;
                            t->waits = 0;
                            t->nwaits++;
                        } else {
                            go = 0;
                        }
                    } else {
                        s++;
                        line++;
                    }
                    break;
                case 6:
                    if (t->waits == 0) {
                        go = 0;
                        t->wait = s[1];
                        t->waits = 1;
                        t->noButton = 1;
                    } else if (t->waits == 2) {
                        s++;
                        line++;
                        t->waits = 0;
                        t->endState = 1;
                        t->nwaits++;
                    } else {
                        go = 0;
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
                        s += 2;
                        t->endState = 0;
                        t->shown = s;
                        y = t->y;
                        x = t->x;
                        t->pageU = u;
                        t->pageV = v;
                        t->pagePlane = sub;
                        t->pageLeft = b3B;
                        t->firstLetter = n;
                        break;
                    }
                    go = 0;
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
    u8 ok;
    s16 c;
    s32 k;
    u8 *s, *p;
    TextWindow *t;
    Message *q;

    for (i = 0; i < 2; i++) {
        t = &gTextWindows[i];
        q = &gMessages[gMessageShown & 0xF];
        if (t->loading != 0 && (i != 0 || q->stage == 2)) {
            n = 0;
            ok = 1;
            s = t->next;
            t->buffer ^= 1;
            bzero(t->buffer ? t->buffers[1] : t->buffers[0], 0x100);
            r.x = t->vramX + (t->nloaded & 0x3C);
            r.y = t->vramY + (t->nloaded >> 6) * 12;
            r.w = 4;
            r.h = 12;
            while (ok && n < 4) {
                if (*s >= 0x20) {
                    if (*s >= 0xF8) {
                        c = *s - 0xF7;
                        s++;
                        t->nread++;
                        if (t->inserted) {
                            t->length++;
                        } else {
                            t->ntext++;
                        }
                        k = *s + (c << 8) - 0x20;
                    } else {
                        k = *s - 0x20;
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
                    switch (*s) {
                    case 0:
                    case 1:
                        s = t->back;
                        t->inserted = 0;
                        t->nlines++;
                        break;
                    }
                } else {
                    switch (*s) {
                    case 0:
                    case 6:
                        ok = 0;
                        t->loading = 0;
                        t->nloaded++;
                        t->ntext++;
                        break;
                    case 0x15:
                        do {
                            s++;
                        } while (0); /* FAKE: extra register weight for s */
                        t->inserted = 1;
                        t->back = s;
                        if (q->who < 0x40) {
                            s = gSaveNames[q->who];
                        } else {
                            s = archiveText(6, q->who - 0x40);
                        }
                        s--;
                        t->ntext += 2;
                        break;
                    case 0x1A:
                        s++;
                        t->inserted = 1;
                        t->back = s;
                        s = gBattleTextNumbers[gBattleScripts->vars[*s + 0x1C]];
                        t->ntext++;
                        s--;
                        break;
                    case 7:
                        do {
                            s += 2;
                        } while (0); /* FAKE: extra register weight for s */
                        t->inserted = 1;
                        t->back = s;
                        if (q->what >= 0x200) {
                            s = archiveText(4, q->what - 0x200);
                        } else {
                            s = archiveText(0, q->what);
                        }
                        s--;
                        t->ntext += 2;
                        break;
                    case 9:
                        s++;
                        p = s;
                        s++;
                        t->inserted = 1;
                        t->back = s;
                        s = archiveText(6, (p[1] << 8) | p[0]);
                        s--;
                        t->ntext += 2;
                        break;
                    case 4:
                    case 0xE:
                        s++;
                        t->nread++;
                        t->ntext++;
                        break;
                    }
                }
                do {
                    s++;
                } while (0); /* FAKE: extra register weight for s */
                if (++t->nread >= t->length - 1) {
                    t->loading = 0;
                    ok = 0;
                }
            }
            t->next = s;
            LoadImage(&r, t->buffer ? t->buffers[1] : t->buffers[0]);
        }
    }
}
