#include "battle.h"
#include "ov_battle/battle_parts.h"

/* The list of monsters. */

/* Draw a sprite of the font of the list. */
void monsterListFontDraw(s16 x, s16 y, s32 n) {
    shapeDrawResource(x, y, gMonsterListFont, n, gDrawBuffer->ot2, 3, 0x80808080);
}

/* Number of glyphs in a text; from 0xF8 on they take two bytes. */
u8 textCountGlyphs(u8 *text) {
    s32 n = 0;

    while (1) {
        u8 letter = *text;

        if (letter < 0x20) {
            break;
        }
        if (letter >= 0xF8) {
            text++;
        }
        text++;
        n++;
    }
    return n;
}
extern s16 monsterFormWords[] asm("gMonsterForms");

/* The arrows of the list: there is more above or below. */
void monsterListArrows(void) {
    u8 mayGoUp;
    u8 mayGoDown;
    POLY_F3 *poly;

    if (gMonsterListMostTop != 0 && gMonsterListCount >= 12) {
        if (gMonsterListMostTop - 1 == gMonsterListTop) {
            mayGoUp = 0;
            mayGoDown = 1;
        } else if (gMonsterListTop != 0) {
            mayGoDown = 1;
            mayGoUp = mayGoDown;
        } else {
            mayGoUp = 1;
            mayGoDown = 0;
        }
        if (mayGoUp) {
            poly = (POLY_F3 *)gPacket;
            gPacket = (u8 *)(poly + 1);
            SetPolyF3((u8 *)poly);
            poly->x0 = 0x109;
            poly->y0 = 0x38;
            poly->x1 = 0x114;
            poly->y1 = 0x38;
            poly->x2 = 0x10F;
            poly->y2 = 0x3E;
            poly->r0 = 0xFF;
            poly->g0 = 0;
            poly->b0 = 0;
            AddPrim(gDrawBuffer->ot2, poly);
        }
        if (mayGoDown) {
            poly = (POLY_F3 *)gPacket;
            gPacket = (u8 *)(poly + 1);
            SetPolyF3((u8 *)poly);
            poly->x0 = 0x10F;
            poly->y0 = 0x90;
            poly->x1 = 0x114;
            poly->y1 = 0x96;
            poly->x2 = 0x109;
            poly->y2 = 0x96;
            poly->r0 = 0xFF;
            poly->g0 = 0;
            poly->b0 = 0;
            AddPrim(gDrawBuffer->ot2, poly);
        }
    }
}

/* The list window. */
void monsterListDraw(void) {
    s32 k = (gBattleFrame >> 4) & 1;
    s32 i, n, sum, v, sub, cnt, x;
    u8 *entry, *textLength, *letter;
    TextWindow *t;
    s32 offsetY;

    if (gMonsterListStep != 0 && gWindowStates[4] == 2) {
        fontSelect(0xC);
        fontDrawPlain(gMonsterListColumn % 2 * 104 + 0x34, gMonsterListRow * 16 + 0x3A, k + 1);
        sum = 0;
        offsetY = 0;
        entry = gMonsterListText;
        textLength = gMonsterListLengths;
        gTextWindow = 1;
        t = &gTextWindow2;
        for (i = 0; i < gMonsterListTop * 2; i++, entry += 3, textLength++) {
            sum += *textLength;
        }
        v = sum / 64 * 12;
        sub = sum % 4;
        cnt = sum % 64;
        sum = sum % 64 / 4 * 16;
        gLetterPageX = 0x1C0;
        t->r = t->g = t->b = 0x80;
        for (i = 0; i < 12; i++, entry += 3, textLength++) {
            x = 0;
            if (gMonsterListTop == 0 && i == 0) {
                t->b = 0;
                t->r = 0;
                t->g = 0x80;
                letter = (u8 *)gSaveNames[gMonsterListWho];
            } else {
                t->r = t->g = t->b = 0x80;
                letter = (u8 *)archiveText(6, (entry[2] << 8) | entry[1]);
            }
            for (n = *textLength; n != 0; n--) {
                s32 columnX = i % 2 * 102 + 0x40;
                s32 y = i / 2 * 16 + 0x38;

                ((void (*)(s32, s32, s32, s32, s32))textDrawNarrowLetter)(x + columnX, offsetY + y, sum, v, sub);
                x += gLetterWidths[*letter++ - 0x20];
                sub++;
                if (sub >= 4) {
                    sub = 0;
                    sum += 16;
                }
                cnt++;
                if (cnt >= 0x40) {
                    cnt = 0;
                    v += 12;
                    sum = 0;
                }
            }
        }
        monsterListArrows();
    }
}

/* Make its text: the own shape, then all monsters that have been beaten. */
void monsterListMake(void) {
    s32 n = 3;
    u8 *text = gMonsterListText;
    u8 *textLength = gMonsterListLengths;
    u8 *form;
    s32 i, k;
    Message *message;

    message = &gMessages[gMessageShown & 0xF];
    form = gMonsterListForms;
    gMonsterListWho = message->who = gBattleParty[gBattle.fighter];
    text[0] = 0x15;
    text[1] = 0;
    text[2] = 1;
    text += 3;
    *textLength++ = textCountGlyphs((u8 *)&gSaveNames[gMonsterListWho]);
    gMonsterListMostTop = 1;
    *form = gBattleParty[gBattle.fighter];
    form++;
    if (gDevEndlessElements != 0) {
        i = 0;
        gMonsterListCount = 0;
        for (; i < 0x100; i++) {
            if (monsterFormWords[i * 2 + 1] != 0) {
                text[0] = 9;
                text[1] = i;
                text[2] = 0;
                text += 3;
                n += 3;
                *textLength++ = textCountGlyphs((u8 *)archiveText(6, i));
                *form++ = i;
                gMonsterListCount++;
            }
        }
    } else {
        i = 0;
        gMonsterListCount = 0;
        for (; i < 0x100; i++) {
            if (hasFighterBit(gBattleScripts->vars[i / 16 + 0x30], i % 16) != 0) {
                text[0] = 9;
                text[1] = i;
                text[2] = 0;
                text += 3;
                n += 3;
                *textLength++ = textCountGlyphs((u8 *)archiveText(6, i));
                *form++ = i;
                gMonsterListCount++;
            }
        }
    }
    do { /* FAKE: only steers register allocation */
        gMonsterListMostTop += (k = gMonsterListCount - 11) - k / 2;
    } while (0);
    if (gMonsterListMostTop < 0) {
        gMonsterListMostTop = 0;
    }
    text[0] = 0;
    gTextWindow2.text = gMonsterListText;
    textStart(1, &gTextWindow2, 0, n);
    gTextWindow2.vramX = 0x1C0;
    gTextWindow2.vramY = 0x100;
    gTextWindow2.x = 0x20;
    gTextWindow2.on = 0;
    gTextWindow2.y = 0x90;
    gTextWindow2.nlines = 0;
}

/* Give back the memory of the list. */
void monsterListFree(void) {
    memFree(gMonsterListText);
    memFree(gMonsterListLengths);
    memFree(gMonsterListForms);
}

/* Sprigg turns into a monster: the list for one frame. */
void monsterListMenu(void) {
    RECT r;
    s32 i, chosen, form;
    BattleAction *action;

    switch (gMonsterListStep) {
    case 0:
        r.x = 0x1C0;
        r.y = 0x100;
        r.w = 0x40;
        r.h = 0x100;
        ClearImage(&r, 0, 0, 0);
        gMonsterListText = memAlloc(0x304, 1, 3);
        gMonsterListLengths = memAlloc(0x101, 1, 3);
        gMonsterListForms = memAlloc(0x101, 1, 3);
        bzero(gMonsterListLengths, 0x101);
        for (i = 0; i < 0x100; i++) {
            gMonsterListForms[i] = 0xFF;
        }
        monsterListMake();
        gBattle.targetBits = fighterBit(gBattle.fighter);
        gMonsterListTop = 0;
        gMonsterListRow = 0;
        gMonsterListColumn = 0;
        gBattle.target = gBattle.fighter;
        gMonsterListStep++;
        windowOpen(4, 0x38, 0x34, 0xD0, 0x60, 0, 0, 3, 8);
        break;
    case 1:
        if (filesLoading()) {
            break;
        }
        switch (gBattleButtons[0]) {
        case 5:
            if (gMonsterListForms[(gMonsterListRow * 2 + gMonsterListColumn) + gMonsterListTop * 2] == 0xFF || (gFighters[gBattle.fighter].c.portrait < 0x40 && gMonsterListTop == 0 && gMonsterListColumn == 0 && gMonsterListRow == 0)) {
                menuSound(0x18);
                break;
            }
            chosen = 1;
            __asm__("" : "=r"(chosen) : "0"(chosen)); /* FAKE: keeps gcc from folding the test of chosen */
            if (chosen) {
                windowClose(4, 0);
                gMonsterListStep = 2;
            }
            break;
        case 6:
            menuFirstTarget();
            windowClose(4, 0);
            gCameraTarget = 0xFF;
            gBattle.menuPage--;
            elementLookAtCaster();
            gBattle.helpedColumn = 0xFF;
            menuSound(6);
            gMonsterListStep = 0;
            monsterListFree();
            break;
        case 1:
            if (++gMonsterListColumn >= 2) {
                gMonsterListColumn = 0;
                if (++gMonsterListRow >= 6) {
                    gMonsterListRow = 5;
                    if (((s16)gTextWindow2.nlines - 11) / 2 >= gMonsterListTop + 1) {
                        gMonsterListTop++;
                        if (gMonsterListMostTop < gMonsterListTop) {
                            gMonsterListTop = gMonsterListMostTop;
                        }
                    }
                }
            }
            break;
        case 3:
            if (--gMonsterListColumn < 0) {
                gMonsterListColumn = 1;
                if (--gMonsterListRow < 0) {
                    gMonsterListRow = 0;
                    if (--gMonsterListTop < 0) {
                        gMonsterListTop = 0;
                    }
                }
            }
            break;
        case 2:
            if (++gMonsterListRow >= 6) {
                gMonsterListRow = 5;
                if (((s16)gTextWindow2.nlines - 11) / 2 >= gMonsterListTop + 1) {
                    gMonsterListTop++;
                    if (gMonsterListMostTop < gMonsterListTop) {
                        gMonsterListTop = gMonsterListMostTop;
                    }
                }
            }
            break;
        case 4:
            if (--gMonsterListRow < 0) {
                gMonsterListRow = 0;
                if (--gMonsterListTop < 0) {
                    gMonsterListTop = 0;
                }
            }
            break;
        }
        break;
    case 2:
        if (gWindowStates[4]) {
            break;
        }
        gCameraTarget = 0xFF;
        gFighters[gBattle.fighter].gridState[gGridPlace] |= 1;
        if (gDevEndlessElements || gDevMachine) {
            gFighters[gBattle.fighter].gridState[gGridPlace] &= ~1;
        }
        action = &gAction;
        gFighterLoad.pipModel = 0;
        gFighterLoad.slot = gBattle.fighter;
        form = gMonsterListForms[(gMonsterListRow * 2 + gMonsterListColumn) + gMonsterListTop * 2];
        action->which = form;
        gFighterLoad.who = form;
        if ((s16)(gMonsterListColumn | (gMonsterListTop | gMonsterListRow))) {
            action->which = gMonsterForms[form].file;
            gFighterLoad.who = form + 0x40;
        }
        if (gFighters[gBattle.fighter].c.portrait < 0x40) {
            action->which |= 0x8000;
        }
        if (gBattle.inCombo) {
            menuWaitForAction(1, 0);
            gBattle.cameraShot = 5;
        }
        gBattle.menuPage++;
        menuSound(8);
        gMonsterListStep = 0;
        monsterListFree();
        break;
    }
}

/* Sprigg (character 0x1A), or somebody with the Forget-me-not Pot (accessory 0xFC), has beaten a monster: it is in
 * the list from now on. */
void monsterListAdd(u8 beaten, void *x) {
    s32 i = 0;
    u8 n = gBattleScripts->vars[0x28];
    u8 r = gFighters[n].c.portrait == 0x1A;

    for (; i < 3; i++) {
        if (gFighters[n].c.accessories[i] == 0xFC) {
            r = 1;
            break;
        }
    }
    if (r != 0 && !(gFighters[beaten].c.raiseFrom & 0x80)) {
        u32 b = gFighters[beaten].c.catchNumber;

        gBattleScripts->vars[(b >> 4) + 0x30] |= fighterBit(b & 0xF);
    }
}
