#include "battle.h"
#include "ov_battle/battle_parts.h"

/* Drawing the battle menu. */

/* of the later pieces */
extern TextArchive gTextArchive;

/* A frame. */
void drawFrame(s16 x, s16 y, s16 w, s16 h, u8 color) {
    s32 i;
    LINE_F3 *line;

    for (i = 0; i < 2; i++) {
        line = (LINE_F3 *)gPacket;
        gPacket = (u8 *)(line + 1);
        SetLineF3(line);
        line->r0 = gFrameColors[color * 3];
        line->g0 = gFrameColors[color * 3 + 1];
        line->b0 = gFrameColors[color * 3 + 2];
        if (i != 0) {
            line->x0 = x;
            line->y0 = y;
            line->x1 = x;
            line->y1 = y + h - 1;
            line->x2 = x + w - 1;
            line->y2 = y + h - 1;
        } else {
            line->x0 = x;
            line->y0 = y;
            line->x1 = x + w - 1;
            line->y1 = y;
            line->x2 = x + w - 1;
            line->y2 = y + h - 1;
        }
        AddPrim(gDrawBuffer->ot2, line);
    }
}

/* A half transparent box. */
void drawShadeBox(s32 x, s32 y, s32 w, s32 h) {
    POLY_F4 *poly = (POLY_F4 *)gPacket;
    DR_TPAGE *tpage;

    gPacket = (u8 *)(poly + 1);
    SetPolyF4(poly);
    setXYWH(poly, x, y, w, h);
    poly->r0 = 0x50;
    poly->g0 = 0x50;
    poly->b0 = 0x50;
    SetSemiTrans(poly, 1);
    AddPrim(gDrawBuffer->ot2, poly);
    tpage = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(tpage + 1);
    SetDrawTPage(tpage, 0, 0, 0x40);
    AddPrim(gDrawBuffer->ot2, tpage);
}

/* Use font i / 4. */
void fontSelect(u8 i) {
    Resource *font = gBattleFonts[i >> 2];

    gBattleFont = font;
    resourceData(font);
}

/* Draw sprite n of the font: ... */
void fontDraw(s16 x, s16 y, s32 n, s32 blend, s32 color) {
    shapeDrawResource(x, y, gBattleFont, n, gDrawBuffer->ot2, blend, color);
}

/* ... in front, ... */
void fontDrawInFront(s16 x, s16 y, s32 n, s32 blend, s32 color) {
    shapeDrawResource(x, y, gBattleFont, n, &gDrawBuffer->ot2[1], blend, color);
}

/* ... nowhere, ... */
void fontDrawNowhere(s16 x, s16 y, s32 n, s32 blend, s32 color) {
    s32 buf[8];

    shapeDrawResource(x, y, gBattleFont, n, buf, blend, color);
}

/* ... as it is, ... */
void fontDrawPlain(s16 x, s16 y, s32 n) {
    shapeDrawResource(x, y, gBattleFont, n, gDrawBuffer->ot2, 0, 0x80808080);
}

/* ... with a color. */
void fontDrawColored(s16 x, s16 y, s32 n, s32 color) {
    shapeDrawResource(x, y, gBattleFont, n, gDrawBuffer->ot2, 0, color);
}

/* Bits of fighters. */
u16 fighterBit(u8 i) {
    return gFighterBits[i];
}

/* All fighters but this one, as bits. */
u16 fighterBitsWithout(u8 i) {
    return ~gFighterBits[i];
}

/* Is the bit of this fighter set? */
u16 hasFighterBit(u16 bits, u8 i) {
    return gFighterBits[i] & bits;
}

/* Bits of a status. */
u32 statusBit(u8 i) {
    return gStatusBits[i];
}

/* All status bits but this one. */
u32 statusBitsWithout(u8 i) {
    return ~gStatusBits[i];
}

/* Is this status bit set? */
u32 hasStatusBit(u32 bits, u8 i) {
    return bits & gStatusBits[i];
}

/* The nine digits of a number, 0xFF for zeros in front. */
void splitDigits(u32 n) {
    u32 power = 100000000;
    s32 i;

    for (i = 0; i < 9; i++) {
        gDigits[i] = n / power;
        n = n % power;
        power /= 10;
    }
    for (i = 1; i < 9; i++) {
        if (gDigits[i] != 0) {
            if (gDigits[i - 1] == 0)
                gDigits[i - 1] = 0xFF;
            return;
        }
        gDigits[i - 1] = 0xFF;
    }
}

/* A sound of the menu. */
void menuSound(s32 sound) {
    Battle *battle = &gBattle;
    u8 heard = 1;

    if (battle->soundsOn == 0) {
        return;
    }
    if (battle->running == 0) {
        return;
    }
    if (gBgDecoreOn) {
        heard = gEncounter != 0x1D8;
    }
    if (heard) {
        soundPlay(sound, 0x800000, 0x80, 0x7F);
    }
}

/* Turn the offsets of an archive into addresses. */
u32 archiveToPointers(u32 *archive) {
    u32 n = archive[0];
    u32 i;

    for (i = 0; i < n; i++) {
        archive[i + 1] = (u32)archive + archive[i + 1];
    }
    return n;
}

/* Read the buttons. */
void readButtons(void) {
    s32 i;
    u32 repeat = gControllers->repeat;
    u32 b = gControllers->pressed;

    for (i = 0; i < 3; i++) {
        gBattleButtons[i] = 0;
        if (repeat & 0x2000) {
            gBattleButtons[i] = 1;
        } else if (repeat & 0x4000) {
            gBattleButtons[i] = 2;
        } else if (repeat & 0x8000) {
            gBattleButtons[i] = 3;
        } else if (repeat & 0x1000) {
            gBattleButtons[i] = 4;
        } else if (b & 0x20) {
            gBattleButtons[i] = 5;
        } else if (repeat & 0x40) {
            gBattleButtons[i] = 6;
        } else if (repeat & 0x10) {
            gBattleButtons[i] = 8;
        } else if (repeat & 0x80) {
            gBattleButtons[i] = 7;
        } else if (repeat & 8) {
            gBattleButtons[i] = 10;
        } else if (repeat & 0x400) {
            if (gDevMachine != 0) {
                gBattleButtons[i] = 13;
            } else {
                gBattleButtons[i] = 6;
            }
        } else if (repeat & 4) {
            gBattleButtons[i] = 9;
        } else if (repeat & 1) {
            gBattleButtons[i] = 11;
        } else if (repeat & 2) {
            gBattleButtons[i] = 12;
        } else if (repeat & 0x200) {
            if (gDevMachine != 0) {
                gBattleButtons[i] = 14;
            } else {
                gBattleButtons[i] = 5;
            }
        } else if (repeat & 0x800) {
            gBattleButtons[i] = 15;
        } else if (repeat & 0x100) {
            gBattleButtons[i] = 16;
        }
    }
    if (gButtonsWork == 0) {
        gBattleButtons[0] = 0;
        gBattleButtons[1] = 0;
    }
}

/* Text n of a kind: 2: help for elements, 4: their names, 6: monsters, ... */
char *archiveText(s32 kind, s32 n) {
    char *b;

    if (kind == 4) {
        u32 k = n - 0xC7;

        if (k < 3) {
            return gCombinedNames[k];
        }
    }
    b = (char *)&gTextArchive + gTextArchive.offsets[kind];
    return b + ((u16 *)b)[n];
}

/* Give a fighter its name; number: 1 for an A after it, 2: B, ... (letters start at 0x32: A to Z, a to z).
 * Character 1 is only called "Girl" (gGirlName) in place 0x186. */
void fighterSetName(u8 who, u8 n, u8 monster, u8 number) {
    u8 *dst;
    u8 b[0x16];
    s32 i, g;
    u8 *src;
    u8 more;
    u8 k;
    u32 v;

    for (i = 0; i < 0xB; i++) {
        gFighters[who].name[i] = 0;
        gFighters[who].nameGlyphs[i] = 0;
    }
    {
        u8 *w;

        for (i = 0x15, w = &b[0x15]; i >= 0; i--)
            *w-- = 0;
    }
    if (monster) {
        if (gEncounter != 0x1DD) {
            src = archiveText(6, n);
        } else {
            v = gFighters[who].c.portrait;
            if (v >= 0x2C)
                v = 0x2B;
            src = gSaveNames[v];
        }
        i = 0;
        while (*src) {
            gFighters[who].name[i] = b[i] = *src;
            src++;
            i++;
        }
        if (number) {
            b[i] = ' ';
            gFighters[who].name[i] = ' ';
            gFighters[who].name[i + 1] = b[i + 1] = number + 0x31;
        }
    } else {
        dst = gSaveNames[n];
        if (gFighters[who].c.portrait == 0x31 || gFighters[who].c.portrait == 0x33)
            dst = archiveText(1, 0x31);
        if (n == 1 && gEncounter == 0x186)
            dst = gGirlName;
        for (i = 0; i < 0xC; i++, dst++) {
            gFighters[who].name[i] = b[i] = *dst;
        }
    }
    i = 0;
    more = 1;
    g = 0;
    while (1) {
        if (*(volatile u8 *)&b[i] != 0) { /* FAKE: volatile keeps the second load */
            k = b[i];
        } else {
            more = 0;
        }
        if (!more)
            break;
        i++;
        gFighters[who].nameGlyphs[g] = gLetterGlyphs[k - ' '];
        g++;
    }
}

/* A stage of the menu without anything to do. */
void menuNothing(void) {
}

/* Nobody is half transparent any more. */
void targetFadeNobody(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (hasFighterBit(gTakingPart, i)) {
            gFighters[i].s.actor->flags &= 0xFFFD;
            if (gFighters[i].c.hp != 0 && !(gFighters[i].s.status & 0x80) && gFighters[i].s.hidden == 0) {
                gFighters[i].s.actor->flags &= 0xFFFC;
            }
        }
    }
}

/* The camera script stops, and nobody is half transparent any more. */
void targetLookEnd(void) {
    cameraScriptStop();
    targetFadeNobody();
}

#define copyXYZ(d, s) (d.vx = s.vx, d.vy = s.vy, d.vz = s.vz)

/* The camera while the player thinks. */
void menuCamera(void) {
    u8 unused1[8];
    SVECTOR eye, lookAt, keepEye, keepAt;
    u8 unused2[40];
    CameraShot *shot;
    FighterStates *states;
    u8 newShot;
    s32 time, viewAngle;

    if (cameraScriptRunning(0))
        return;
    if (timelineIsRunning(0))
        return;
    if (gFlashEndsNext) {
        flashMask0(0, 0, 0, -1, 10);
        flashMask1(0, 0, 0, -1, 10);
        gFlashEndsNext = 0;
    }
    shot = gMenuCameraShots[gBattle.cameraShot];
    newShot = 1;
    if (gBattle.fighter == 0xFF)
        return;
    if (gBattle.cameraShot == 1 && gBattle.fighter == gBattle.target) {
        shot = gMenuCameraShots[3];
    }
    if ((gBattle.cameraShot == 1 || gBattle.cameraShot == 2) && (gMiddleView == 0 || gBattle.cameraShot == 2)) {
        if (gMenuCameraMoved == 0) {
            /* let the script "zen0" say where to, and move there */
            copyXYZ(keepEye, gCameraPos);
            copyXYZ(keepAt, gCameraLookAt);
            cameraScriptStartByName(0x306E657A);
            copyXYZ(eye, gCameraPos);
            copyXYZ(lookAt, gCameraLookAt);
            copyXYZ(gCameraPos, keepEye);
            copyXYZ(gCameraLookAt, keepAt);
            time = gCameraLensNew;
            cameraSetLens(gCameraLens);
            gCameraRoll = 0;
            cameraLook();
            cameraMoveTo(&eye, &lookAt, time, 0x40);
            gMenuCameraMoved = 1;
            gCameraTarget = 0xFF;
        }
        shot = gMenuCameraShots[2];
        newShot = 0;
    } else {
        cameraScriptEndByName(0);
        timelineEnd(0);
    }
    if (!newShot)
        return;
    gMenuCameraMoved = 0;
    if (shot->off)
        return;
    if (gBattle.scriptTurn == 0xFF && (shot->flags & 2))
        return;
    states = &gFighterStates[!(shot->flags & 2) ? gBattle.fighter : gBattle.scriptTurn];
    viewAngle = (((states->s.angle + shot->angle) & 0x3F) << 6) + gBattle.cameraTurn * shot->turn;
    if (!(shot->flags & 1)) {
        gCameraPos.vx = (states->s.actor->pos.vx - rcos(viewAngle) * shot->distance) >> 12;
        gCameraPos.vy = states->s.actor->top + (states->s.actor->pos.vy >> 12) - 0x100;
        gCameraPos.vz = (states->s.actor->pos.vz + rsin(viewAngle) * shot->distance) >> 12;
        states = &gFighterStates[!(shot->flags & 2) ? gBattle.fighter : gBattle.scriptTurn];
    } else {
        states = &gFighterStates[gBattle.target];
    }
    if (!(shot->flags & 1)) {
        if (shot->mark == 0) {
            gCameraLookAt.vx = states->s.actor->pos.vx >> 12;
            gCameraLookAt.vy = (states->s.actor->pos.vy >> 12) + states->s.actor->top * 2 / 3;
            gCameraLookAt.vz = states->s.actor->pos.vz >> 12;
        } else {
            copyXYZ(gCameraLookAt, states->s.lookPoint);
        }
    }
    if (!(shot->flags & 1)) {
        cameraSetLens(0x200);
        gCameraRoll = 0;
        charsSetFog(0);
        cameraLook();
        gCameraTarget = 0xFF;
    } else if (gCameraTarget != gBattle.target) {
        cameraLookFromTo(&gBattleChars[gBattle.fighter], &gBattleChars[gBattle.target], 0x14);
        gCameraTarget = gBattle.target;
    }
}

/* What the player chooses for fighter n, if it is the one that has the turn. The table gMenuActions has four functions for
 * each stage of the menu: attack, element, defend, run. */
void menuFighter(u8 n) {
    Battle *battle;
    u8 menuMember;
    u8 r;

    if (gPlayerLocked == 0) {
        battle = &gBattle;
        menuMember = battle->menuMember;
        if (menuMember == n) {
            if (battle->running == 0) {
                battle->cursorOn = 0;
                return;
            }
            if (gInterruptState == 1) {
                gInterruptState = 2;
            }
            if (battle->enemyFirst != 0) {
                /* an enemy comes first */
                battle->namedRow = 0xFF;
                battle->helpedColumn = 0xFF;
                battle->inCombo = 0;
                battle->nameStep = 0;
                battle->helpLines = 0;
                battle->listX = 0x153;
                battle->listState = 0;
                listMemoryFree();
                battle->cursorOn = 0;
                gMenuWaits = 1;
                return;
            }
            if (gMenuWaits != 0) {
                menuSound(0x16);
                gMenuWaits = 0;
            }
            battle->fighter = n;
            r = menuButtons(menuMember);
            if (r == 0) {
                battle->menuNext = 0;
                gMenuActions[battle->menuPage * 4 + battle->choice](battle->choice);
                if (battle->menuNext == 0)
                    return;
                battle->menuMember = battle->menuNext - 1;
            } else {
                battle->menuMember = r - 1;
            }
        }
    }
}

/* The menu for one frame. */
void menuParty(void) {
    s32 i;

    if (gDevMachine && gBattleButtons[0] == 13) {
        /* only for the developers: stop the battle, and go on */
        Battle *battle = &gBattle;
        u8 k;

        if (battle->running) {
            battle->running = 0;
            k = battle->fighter;
            gHudBoxes[k].on = 0;
            gWindowStates[battle->fighter] = 0;
            toolsNotify(1, k, battle);
            gDisplayOn = 0;
        } else {
            battle->running = 1;
            k = battle->fighter;
            gHudBoxes[k].on = 1;
            gWindowStates[battle->fighter] = 1;
            toolsNotify(3, k, battle);
            gDisplayOn = 1;
        }
    }
    for (i = 0; i < 3; i++) {
        if (hasFighterBit(gTakingPart, i))
            menuFighter(i);
    }
}

/* The sign for the line of the menu that is chosen. */
void menuDrawChoice(void) {
    s32 n = gBattle.choice + 1;

    fontSelect(0);
    fontDraw(0x12C, 0x16, n, 2, 0x60606060);
}

/* The colors of the elements in the row that is chosen. */
void gridRowColors(void) {
    s32 mayFill = 1;
    u8 colorBits;
    Element *element;
    s32 i;
    Battle *battle = &gBattle;

    if (battle->listReady != 0) {
        switch (battle->listState) {
        case 0:
            battle->listFrom = battle->gridFrom;
            if (battle->listFrom == 0) {
                battle->slideStep = 0;
            } else {
                battle->slideStep = 0x3C;
            }
            battle->listState = 3;
        case 3:
            mayFill = 0;
            break;
        case 4:
            break;
        }
    }
    if (mayFill) {
        for (i = 0; i < 10; i++) {
            battle->columnFonts[i] = 0;
            if (gStartGrids[gBattle.fighter][battle->gridRow * 10 + i] != 0) {
                s32 id = gStartGrids[gBattle.fighter][battle->gridRow * 10 + i];

                element = &gBattleElements[id];
                if (id == 0x150) {
                    /* BUG: i is the column, not the fighter */
                    element->color = (element->color & 3) | (gFighters[i].c.element & 0xFC);
                }
                colorBits = element->color & 0xFC;
                if ((element->color & 0xFC) == 0xFC) {
                    battle->columnFonts[i] = gColorNumber[0x21];
                } else {
                    battle->columnFonts[i] = gColorNumber[colorBits >> 2];
                }
                if (gFighters[gBattle.fighter].gridState[battle->gridRow * 10 + i] & 0x81) {
                    battle->columnFonts[i] += 7;
                }
            }
        }
        battle->listState = 2;
        battle->listReady = 1;
        battle->listChanged = 0;
        battle->listFrom = battle->gridFrom;
    }
}

/* Draw the element grid; one more column each frame. */
void gridDraw(void) {
    s32 i, j, k, t;
    s32 id;
    u8 font;
    Element *element;
    Battle *battle = &gBattle;
    s32 b = gBattleFrame & 0x1F;

    if (battle->listChanged != 0) {
        gridRowColors();
    }
    battle->rowsShown++;
    if (battle->rowsShown > 8) {
        do { /* FAKE: only steers register allocation */
            battle->rowsShown = 8;
        } while (0);
    }
    for (i = 0; i < battle->rowsShown; i++) {
        k = i > gFighters[gBattle.fighter].s.gridRow;
        for (j = 0; j < 10; j++) {
            if (gStartGrids[gBattle.fighter][i * 10 + j] != 0) {
                id = gStartGrids[gBattle.fighter][i * 10 + j];
                element = &gBattleElements[id];
                if ((element->color & 0xFC) == 0xFC) {
                    t = 0x21;
                } else {
                    t = (element->color & 0xFC) >> 2;
                }
                font = gElementFonts[t];
                if (font != 0) {
                    if (i == battle->gridRow && b >= 0x10) {
                        font = 0x50;
                    }
                    fontSelect(font);
                    fontDraw(i * 0xF + 0xA0, j * 7 + 0x48, 1, k, 0x80808080);
                }
            }
        }
    }
}

/* Draw a letter of the small font into a picture of 16 x 11, color 1 << shift. */
void smallLetterToPicture(s32 letter, s32 shift, u16 *dst) {
    u8 *buf;
    u8 *dot;
    u16 *line;
    s32 i;
    s32 j;
    s32 k;

    k = letter * 11;
    buf = memAlloc(0x100, 1, 3);
    dot = buf;
    line = (u16 *)(gSmallFont + k * 2);
    for (i = 0; i < 16; i++, line++) {
        for (j = 15; j >= 8; j--) {
            *dot++ = (*line >> j) & 1;
        }
        for (j = 7; j >= 0; j--) {
            *dot++ = (*line >> j) & 1;
        }
    }
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 16; j++) {
            dst[i * 4 + j / 4] |= buf[i * 16 + j] << ((j % 4) * 4 + shift);
        }
    }
    memFree(buf);
}

/* Draw a text of an element into the video memory, line y: its name (12 letters) or its help (24). Four
 * letters share a picture, a bit of each pixel for each; the palette shows the right one. Gives the
 * width of the text. */
u8 smallTextToVram(s32 str, u16 *picture0, u16 *picture1, s32 y, u8 name, u16 *picture2, u16 *picture3, u16 *picture4, u16 *picture5) {
    RECT r;
    s32 x, n, i, j, letter;
    u8 help, more, total;
    u8 *text;

    total = 0;
    bzero(gSmallTextRow, 0x10);
    help = name ^ 1;
    if (name == 0) {
        n = 6;
        text = archiveText(2, str);
    } else {
        n = 3;
        text = archiveText(4, str);
    }
    for (i = 0; i < n; i++) {
        j = 0;
        more = 1;
        if (str != 0) {
            while (more && j < 4) {
                if (*text >= ' ') {
                    letter = *text++ - ' ';
                    switch (i) {
                    case 0:
                        smallLetterToPicture(letter, j, picture0);
                        total += gLetterWidths[letter];
                        break;
                    case 1:
                        smallLetterToPicture(letter, j, picture1);
                        total += gLetterWidths[letter];
                        break;
                    case 2:
                        smallLetterToPicture(letter, j, picture2);
                        total += gLetterWidths[letter];
                        break;
                    case 3:
                        smallLetterToPicture(letter, j, picture3);
                        total += gLetterWidths[letter];
                        break;
                    case 4:
                        smallLetterToPicture(letter, j, picture4);
                        total += gLetterWidths[letter];
                        break;
                    case 5:
                        smallLetterToPicture(letter, j, picture5);
                        total += gLetterWidths[letter];
                        break;
                    }
                    j++;
                } else {
                    more = 0;
                }
            }
        }
        x = help * 32 + 0x2C0;
        r.x = i * 4 + x;
        r.y = y * 12 + 0x100;
        r.w = 4;
        r.h = 12;
        switch (i) {
        case 0:
            LoadImage(&r, picture0);
            break;
        case 1:
            LoadImage(&r, picture1);
            break;
        case 2:
            LoadImage(&r, picture2);
            break;
        case 3:
            LoadImage(&r, picture3);
            break;
        case 4:
            LoadImage(&r, picture4);
            break;
        case 5:
            LoadImage(&r, picture5);
            break;
        }
    }
    return total;
}

/* The same as smallTextToVram. */
void smallTextToVram2(s32 str, u16 *picture0, u16 *picture1, s32 y, u8 name, u16 *picture2, u16 *picture3, u16 *picture4, u16 *picture5) {
    smallTextToVram(str, picture0, picture1, y, name, picture2, picture3, picture4, picture5);
}

/* The same with the memory of the help texts. */
u8 smallTextToVram3(s32 str, u16 *picture0, u16 *picture1, s32 y, u8 name, u16 *picture2) {
    smallTextToVram(str, picture0, picture1, y, name, picture2, gHelpMemory1[0], gHelpMemory2[0], gHelpMemory3[0]); /* BUG: no return, but the value is still there */
}

/* The names of the row that is chosen, three each frame. */
void gridRowNames(void) {
    Battle *battle = &gBattle;
    s32 i, begin, end, t;

    if (battle->gridRow != battle->namedRow) {
        switch (battle->nameStep) {
        case 0:
            begin = 0;
            end = 3;
            break;
        case 1:
            begin = 3;
            end = 6;
            break;
        case 2:
            begin = 6;
            end = 9;
            break;
        case 3:
            begin = 9;
            end = 10;
            break;
        }
        for (i = begin; i < end; i++) {
            gTextMemory1[i] = memAlloc(0x100, 1, 3);
            gTextMemory2[i] = memAlloc(0x100, 0, 3);
            gTextMemory3[i] = memAlloc(0x100, 0, 3);
            bzero(gTextMemory1[i], 0x100);
            bzero(gTextMemory2[i], 0x100);
            bzero(gTextMemory3[i], 0x100);
            battle->countX[i] = battle->nameX[i] = smallTextToVram3(gStartGrids[gBattle.fighter][battle->gridRow * 10 + i], gTextMemory1[i], gTextMemory2[i], i, 1, gTextMemory3[i]);
            t = 0x30 - battle->nameX[i] / 2;
            battle->nameX[i] = t;
            t += 0xC;
            battle->countX[i] += t;
        }
        for (i = begin; i < end; i++) {
            memFree(gTextMemory1[i]);
            memFree(gTextMemory2[i]);
            memFree(gTextMemory3[i]);
        }
        if (++battle->nameStep == 4) {
            battle->nameStep = 0;
            battle->namedRow = battle->gridRow;
            DrawSync(0);
        }
    }
}

/* The help for the element that is chosen: three lines, one each frame. */
void gridHelp(void) {
    s32 n, i, x;
    u8 *str;
    SPRT *sprite;
    DR_TPAGE *tpage;
    Battle *battle = &gBattle;

    if (battle->listState == 0) {
        if (battle->helpedColumn != battle->line && battle->gridRow == battle->namedRow) {
            n = battle->helpLines;
            gTextMemory1[n + 11] = memAlloc(0x100, 1, 3);
            gTextMemory2[n + 11] = memAlloc(0x100, 0, 3);
            gTextMemory3[n] = memAlloc(0x100, 1, 3);
            gHelpMemory1[n] = memAlloc(0x100, 1, 3);
            gHelpMemory2[n] = memAlloc(0x100, 1, 3);
            gHelpMemory3[n] = memAlloc(0x100, 1, 3);
            bzero(gTextMemory1[n + 11], 0x100);
            bzero(gTextMemory2[n + 11], 0x100);
            bzero(gTextMemory3[n], 0x100);
            bzero(gHelpMemory1[n], 0x100);
            bzero(gHelpMemory2[n], 0x100);
            bzero(gHelpMemory3[n], 0x100);
            smallTextToVram2(gStartGrids[battle->fighter][battle->gridRow * 10 + battle->line] * 3 + n, gTextMemory1[n + 11], gTextMemory2[n + 11], n, 0, gTextMemory3[n], gHelpMemory1[n], gHelpMemory2[n], gHelpMemory3[n]);
            DrawSync(0);
            memFree(gTextMemory1[n + 11]);
            memFree(gTextMemory2[n + 11]);
            memFree(gTextMemory3[n]);
            memFree(gHelpMemory1[n]);
            memFree(gHelpMemory2[n]);
            memFree(gHelpMemory3[n]);
            battle->helpedColumn = 0xFF;
            battle->helpLines++;
            if (battle->helpLines >= 3) {
                battle->helpedColumn = battle->line;
            }
        }
        for (n = 0; n < battle->helpLines; n++) {
            str = archiveText(2, gStartGrids[gBattle.fighter][battle->gridRow * 10 + gBattle.line] * 3 + n);
            x = 0;
            for (i = 0; i < 0x18; i++) {
                sprite = (SPRT *)gPacket;
                gPacket = (u8 *)(sprite + 1);
                setSprt(sprite);
                sprite->r0 = 0x80;
                sprite->g0 = 0x80;
                sprite->b0 = 0x80;
                sprite->x0 = x + 0x93;
                sprite->y0 = n * 13 + 0x10;
                sprite->w = 0xC;
                sprite->h = 0xC;
                sprite->u0 = i / 4 * 16 - 0x80;
                sprite->v0 = n * 12;
                sprite->clut = GetClut(i % 4 * 16 + 0x100, 0xFF);
                AddPrim(gDrawBuffer->ot2, sprite);
                x += gLetterWidths[*str - ' '];
                str++;
                tpage = (DR_TPAGE *)gPacket;
                gPacket = (u8 *)(tpage + 1);
                setDrawTPage(tpage, 0, 0, GetTPage(0, 0, 0x2C0, 0x100));
                AddPrim(gDrawBuffer->ot2, tpage);
            }
        }
        fontSelect(0x70);
        fontDraw(0x136, 0xA, 1, 3, 0x80808080);
    }
}
/* The signs of what is wrong with a fighter; side 1: for the target. */
void drawStatusSigns(u32 status, s32 side) {
    if (status) {
        u32 mask = 0x33377339;
        s32 i, k, n;

        fontSelect(0x78);
        i = 0;
        n = 7;
        for (k = i; i < 32; i++) {
            if (hasStatusBit(mask, i)) {
                if (hasStatusBit(status, i)) {
                    fontDrawPlain(gStatusSignsX[(u8)side * 2 + k / 9], gStatusSignsY[k], n);
                    k++;
                }
                n++;
            }
        }
    }
}

/* Those of who has the turn, ... */
void drawFighterStatus(void) {
    drawStatusSigns(gFighters[gBattle.fighter].s.status & 0x22166139, 0);
}

/* ... and of the target. */
void drawTargetStatus(void) {
    drawStatusSigns(gFighters[gBattle.target].s.status & 0x22166139, 1);
}

/* The four lines of the menu. 0: attack, element, ..., 1: weak, medium, strong, element. */
void menuDrawLines(u8 menu) {
    s32 t[4];
    s32 i;
    u8 none = 1;
    u32 addrMask;
    s16 h;

    gMenuLineColors[0] = gMenuLineColors[1] = gMenuLineColors[2] = gMenuLineColors[3] = 0x808080;
    t[0] = t[1] = t[2] = t[3] = 0;
    switch (menu) {
    case 0:
        if (gFighters[gBattle.fighter].s.stamina == 0) {
            gMenuLineColors[0] = 0x40404040;
        }
        if (gFighters[gBattle.fighter].s.gridRow >= 0 && gFighters[gBattle.fighter].s.stamina != 0) {
            gMenuLineColors[1] = 0x80808080;
        } else {
            gMenuLineColors[1] = 0x40404040;
        }
        if (gFighters[gBattle.fighter].s.gridRow >= 0) {
            for (i = 0; i < (gFighters[gBattle.fighter].s.gridRow + 1) * 10; i++) {
                if (gStartGrids[gBattle.fighter][i] != 0 && !(gFighters[gBattle.fighter].gridState[i] & 0x40)) {
                    none = 0;
                    break;
                }
            }
        }
        if (none) {
            gMenuLineColors[1] = 0x40404040;
        }
        t[0] = 1;
        t[1] = 2;
        t[2] = 3;
        t[3] = 4;
        break;
    case 1:
        addrMask = -1;
        if (gFighters[gBattle.fighter].s.status2 & STATUS2_VIGORA) {
            addrMask = 0xFFFFFF00;
        }
        h = gFighters[gBattle.fighter].s.stamina;
        if (gFighters[gBattle.fighter].s.status & STATUS_FATIGUE) {
            for (i = 0; i < 3; i++) {
                if (h < gAttackLevels[i]) {
                    gMenuLineColors[i] = addrMask & 0x40404040;
                } else if (h < gAttackLevels[i] + 0xC) {
                    gMenuLineColors[i] = addrMask & 0x8080;
                } else {
                    gMenuLineColors[i] = addrMask & 0x80808080;
                }
            }
        } else {
            h = h / 10 * 4;
            gMenuLineColors[0] = gStaminaColors[h] & addrMask;
            gMenuLineColors[1] = gStaminaColors[h + 1] & addrMask;
            gMenuLineColors[2] = gStaminaColors[h + 2] & addrMask;
        }
        if (gFighters[gBattle.fighter].s.gridRow >= 0 && gFighters[gBattle.fighter].s.stamina != 0) {
            gMenuLineColors[3] = 0x80808080;
        } else {
            gMenuLineColors[3] = 0x40404040;
        }
        if (gFighters[gBattle.fighter].s.gridRow >= 0) {
            for (i = 0; i < (gFighters[gBattle.fighter].s.gridRow + 1) * 10; i++) {
                if (gStartGrids[gBattle.fighter][i] != 0 && !(gFighters[gBattle.fighter].gridState[i] & 0x40)) {
                    none = 0;
                    break;
                }
            }
        }
        if (none) {
            gMenuLineColors[3] = 0x40404040;
        }
        t[0] = 7;
        t[1] = 8;
        t[2] = 9;
        t[3] = 2;
        break;
    }
    fontSelect(4);
    for (i = 0; i < 4; i++) {
        fontDraw(gBattleMenuX + 0xC, gBattleMenuY + 0xFFD6 + i * 10, t[i], 0, gMenuLineColors[i]);
    }
}

/* The chances to hit beside the three attacks. */
void menuDrawChances(void) {
    s32 i, v;

    fontSelect(4);
    for (i = 0; i < 3; i++) {
        v = gBattle.chances[i];
        if (v >= 100) {
            v = 99;
        }
        splitDigits(v);
        if (gDigits[7] != 0) {
            fontDraw(gBattleMenuX + 0x1F, gBattleMenuY - 0x2A + i * 10, gDigits[7] + 0x65, 0, gMenuLineColors[i]);
        }
        fontDraw(gBattleMenuX + 0x26, gBattleMenuY - 0x2A + i * 10, gDigits[8] + 0x65, 0, gMenuLineColors[i]);
    }
    fontDraw(gBattleMenuX + 0x34, gBattleMenuY - 0x2A, 0xA, 0, 0x808080);
}

/* Draw what belongs to the stage of the menu. */
void menuDraw(void) {
    u8 shown = 1;

    gBattle.cursorOn = 0;
    if (gBattle.running != 0 && gBattle.enemyFirst == 0) {
        if (gControllers->held & 0x100) {
            shown = gEffectRuns == 0;
        }
        if (shown) {
            switch (gBattle.menuPage) {
            case 1:
                menuDrawLines(0);
                gBattle.cursorOn = 1;
                menuDrawChoice();
                drawFighterStatus();
                gBattle.rowsShown = 0;
                break;
            case 2:
                switch (gBattle.choice) {
                case 0:
                    targetsShow();
                    drawTargetStatus();
                    break;
                case 1:
                    gridDraw();
                    gridRowNames();
                    gridHelp();
                    break;
                }
                break;
            case 3:
                switch (gBattle.choice) {
                case 0:
                    menuDrawLines(1);
                    menuDrawChances();
                    gBattle.cursorOn = 1;
                    break;
                case 1:
                    if (((s32 (*)(void))targetsShow)() == 0) { /* FAKE: declared s32 where it was used */
                        drawTargetStatus();
                    }
                    break;
                }
                break;
            }
        }
    }
}

/* Write the name of the element that is used now into the video memory; player: 0: of an enemy. */
void elementNameToVram(u8 player) {
    Battle *battle;
    u16 n = gBattle.element;
    u8 w;

    battle = &gBattle;
    gElementNameOfPlayer = player;
    gTextMemory1[0] = memAlloc(0x100, 1, 3);
    gTextMemory2[0] = memAlloc(0x100, 0, 3);
    gTextMemory3[0] = memAlloc(0x100, 0, 3);
    bzero(gTextMemory1[0], 0x100);
    bzero(gTextMemory2[0], 0x100);
    bzero(gTextMemory3[0], 0x100);
    if (player == 0) {
        Element *element = &gBattleElements[battle->element];

        if (element->effect == 5) {
            n = 0x1FF;
        }
    }
    battle->countX[0] = battle->nameX[0] = smallTextToVram3(n, gTextMemory1[0], gTextMemory2[0], 0, 1, gTextMemory3[0]);
    w = battle->nameX[0];
    battle->nameX[0] = 0x30 - (w >> 1);
    battle->countX[0] = battle->countX[0] + 0xC + battle->nameX[0];
    DrawSync(0);
    memFree(gTextMemory1[0]);
    memFree(gTextMemory2[0]);
    memFree(gTextMemory3[0]);
}

/* Draw it, with its shadow and how many levels up or down it is. */
void drawElementName(s32 n, u8 now) {
    u8 narrow[16];
    s32 x, u;
    u8 *str;
    SPRT *sprite, *firstSprite;
    s32 i;
    DR_TPAGE *tpage;
    Element *element;
    u16 id;
    Battle *battle;

    x = 0;
    id = gBattle.element;
    narrow[n] = 0;
    battle = &gBattle;
    if (gElementNameOfPlayer != 0 && (gFighters[battle->fighter].gridState[gGridPlace] & 0x700) && (gFighters[battle->fighter].gridState[gGridPlace] & 0xE)) {
        fontSelect(0xA8);
        fontDrawPlain(battle->listX + battle->countX[n] - 6, battle->listY + 4, (gFighters[battle->fighter].gridState[gGridPlace] >> 15) + 1);
        splitDigits((gFighters[battle->fighter].gridState[gGridPlace] & 0x700) >> 8);
        fontDrawPlain(battle->listX + battle->countX[n], battle->listY + 4, gDigits[8] + 2);
        narrow[n] = 1;
    }
    if (now == 0) {
        str = archiveText(4, gStartGrids[gBattle.fighter][gGridPlace]);
    } else {
        if (gHitWho >= 3) {
            element = &gBattleElements[id];
            if (element->effect == 5) {
                id = 0x1FF;
            }
        }
        str = archiveText(4, id);
    }
    for (i = 0; i < 12; i++) {
        sprite = (SPRT *)gPacket;
        gPacket = (u8 *)(sprite + 1);
        setSprt(sprite);
        sprite->r0 = 0x80;
        sprite->g0 = 0x80;
        sprite->b0 = 0x80;
        sprite->x0 = battle->listX + x + (battle->nameX[n] + 0xC) - narrow[n] * 6;
        sprite->y0 = battle->listY + 2;
        sprite->w = 0xC;
        sprite->h = 0xC;
        u = i % 4 * 16;
        sprite->u0 = i / 4 * 16;
        sprite->v0 = 0xE0;
        sprite->clut = GetClut(u + 0x100, 0xFF);
        AddPrim(gDrawBuffer->ot2, sprite);
        firstSprite = sprite;
        sprite = (SPRT *)gPacket;
        gPacket = (u8 *)(sprite + 1);
        memmove(sprite, firstSprite, sizeof(SPRT));
        sprite->x0 = battle->listX + x + (battle->nameX[n] + 0xD) - narrow[n] * 6;
        sprite->y0 = battle->listY + 3;
        sprite->clut = GetClut(u + 0x140, 0xFF);
        AddPrim(gDrawBuffer->ot2, sprite);
        x += gLetterWidths[*str - ' '];
        str++;
    }
    tpage = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(tpage + 1);
    setDrawTPage(tpage, 0, 0, GetTPage(0, 0, 0x200, 0));
    AddPrim(gDrawBuffer->ot2, tpage);
}

/* The element that is used now, in its box. */
void drawUsedElement(void) {
    if (gUsedElementShown) {
        Battle *battle = &gBattle;
        u8 k;

        battle->listX = 8;
        battle->listY = 0x16;
        if (battle->color)
            drawElementName(0, 1);
        if (battle->isTech) {
            fontSelect(0xB4);
            fontDrawPlain(8, 0x16, 1);
        } else {
            k = battle->color;
            if (k == 0x3F)
                k = 0x21;
            if (k) {
                fontSelect(gColorNumber[k] * 4 + 0x14);
                fontDrawPlain(8, 0x16, 3);
            }
        }
    }
}
