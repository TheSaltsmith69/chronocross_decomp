#include "battle.h"
#include "ov_battle/battle_parts.h"

/* Lists of the menu, the colors of the field, and the display with everything in it. */

/* Copy name n of the list to where drawElementName looks for it. */
void listNameCopy(u8 n) {
    RECT r;

    if (gListNameWanted) {
        r.x = 0x2C0;
        r.y = n * 12 + 0x100;
        r.w = 0xC;
        r.h = 0xC;
        MoveImage(&r, 0x200, 0xE0);
        gListNameWanted = 0;
    }
    DrawSync(0);
}

/* Everything for one frame. */
void battleFrame(void) {
    frameBegin();
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    asm("lui $v1,0x1f80\nori $v1,$v1,0x3fc\naddu $t0,$v1,$zero\nsw $sp,0($t0)\naddiu $t0,$t0,-4\naddu $sp,$t0,$zero"); /* FAKE: SetStack(0x1F8003FC) */
    drawPanels();
    menuCamera();
    ResetStack();
    frameEnd();
}

/* Go on for n tenths of ... */
void battleFrames(s32 n) {
    gWaitFrames = (s16)n * 10;
    frameEnd();
    while (gWaitFrames != 0) {
        battleFrame();
    }
    frameBegin();
    SetStack(0x1F8003FC);
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    drawPanels();
    ResetStack();
    asm("nop"); /* the assembler put it in: the next instruction uses $29 */
}

#define hudTag(p) ((OT_TAG *)(p))
#define addHud(type)                                \
    {                                               \
        u8 *p = gHudPacket;                         \
        gHudPacket += sizeof(type);                 \
        hudTag(p)->addr = hudTag(gDisplayOt)->addr; \
        hudTag(gDisplayOt)->addr = (u32)p;          \
    }

/* Every time the screen is sent to the TV: stop the drawing of the battle, draw the display into the
 * picture that is shown, and let it go on. So the menu runs at full speed when the battle does not. */
void displayDraw(void) {
    u8 ok = 1;
    s32 rest, t, u;
    RECT r;

    (&gBattleFrame)[0]++;
    (&gBattleFrame)[1]++;
    (&gBattleFrame)[2]++;
    (&gBattleFrame)[3]++;
    rest = BreakDraw();
    if (rest == -1)
        return;
    while (IsIdleGPU(1) == 1)
        ;
    t = gHudPackets;
    if (gHudPacketHalf == t)
        t += 0x4B0;
    gHudPacketHalf = t;
    u = gListMemory;
    gHudHalfOdd = !gHudHalfOdd;
    if (gListPacketHalf == u)
        u += 0x2580;
    gListPacketHalf = u;
    gListHalfOdd = !gListHalfOdd;
    ClearOTag(gDisplayOt, 2);
    gHudPacket = (u8 *)gHudPacketHalf;
    gListPacket = (u8 *)gListPacketHalf;
    drawContinueWindow(gDisplayOt, rest);
    SetDrawArea((DR_AREA *)gHudPacket, &gDrawnArea);
    addHud(DR_AREA);
    SetDrawOffset((DR_OFFSET *)gHudPacket, (u16 *)&gDrawnArea);
    addHud(DR_OFFSET);
    if (gDisplayOn) {
        if ((gControllers->held & 0x100) && gEffectRuns)
            ok = 0;
        if (ok)
            displayStep();
    }
    SetDrawArea((DR_AREA *)gHudPacket, &gShownArea);
    addHud(DR_AREA);
    SetDrawOffset((DR_OFFSET *)gHudPacket, (u16 *)&gShownArea);
    addHud(DR_OFFSET);
    if (gListMemoryThere) {
        r.x = 0;
        r.y = 0;
        r.w = 0x400;
        r.h = 0x200;
        SetDrawMode((DR_MODE *)gHudPacket, 0, 0, GetTPage(0, 0, 0, 0), &r);
        addHud(DR_MODE);
    }
    while (IsIdleGPU(1) == 1)
        ;
    ContinueDraw(gDisplayOt, rest);
}

/* Keep the picture behind the ten lines of the element list. */
void listKeepBackground() {
    s32 i;
    Battle *battle;

    if (gBackgroundReady != 0) {
        battle = &gBattle;
        for (i = 0; i < 10; i++) {
            if (battle->columnFonts[i] != 0) {
                gBattle.r[i].x = gShownArea.x + gListSlideBackX[battle->slideStep];
                gBattle.r[i].y = gShownArea.y + i * 15 + 0x3C;
                gBattle.r[i].w = gListSlideBackW[battle->slideStep];
                gBattle.r[i].h = 0x10;
                MoveImage2(&gBattle.r[i], 0x1C0, i * 16 + 0x100);
            }
        }
        gBackgroundReady = 0;
    }
}

/* Where a palette of a group is: four next to each other, 64 for each group. */
static __inline__ s32 clutX(s32 palette, s32 group) {
    s32 columnX = palette % 4 * 16;
    s32 b = group * 64;

    b += 0x100;
    return columnX + b;
}

/* The ten names of the list, how often each can still be used, and the levels up or down. */
void listDrawNames(void) {
    u8 used[16];
    s32 i, j, x, sel, b;
    u32 col, gridState, k, gridSave;
    Battle *battle = &gBattle;
    s16 uses;
    u8 *letter;
    SPRT *sprite, *shadow;
    DR_TPAGE *tpage;

    if (battle->namedRow != battle->gridRow)
        return;
    for (i = 0; i < 10; i++) {
        used[i] = 0;
        gridState = gFighters[gBattle.fighter].gridState[battle->gridRow * 10 + i];
        if (gridState & 0x10) {
            gridSave = gFighters[gBattle.fighter].gridSave[battle->gridRow * 10 + i];
            if (!(gridSave & 1)) {
                uses = gSave.gridUses[gridSave >> 1] & 7;
            } else {
                uses = (gSave.gridUses[gridSave >> 1] & 0x70) >> 4;
            }
            displayFontDraw(battle->listX + 0x72, i * 15 + 0x3F, gDisplayFonts[0x12], 10, 0, 0x80808080, 0);
            displayFontDraw(battle->listX + 0x78, i * 15 + 0x3F, gDisplayFonts[0x12], uses + 11, 0, 0x80808080, 0);
        }
        k = gridState & 0x700;
        if (k && gStartGrids[gBattle.fighter][battle->gridRow * 10 + i] && !(gridState & 0x40) && (gridState & 0xE)) {
            col = 0x80808080;
            if (gridState & 0x81) {
                col = 0x40404040;
            }
            displayFontDraw(battle->listX + battle->countX[i] - 6, i * 15 + 0x40, gDisplayFonts[0x12], (b = gridState & 0x8000, b = b != 0) + 1 /* FAKE */, 0, col, 0);
            displayFontDraw(battle->listX + battle->countX[i], i * 15 + 0x40, gDisplayFonts[0x12], (k >> 8) + 2, 0, col, 0);
            used[i] = 1;
        }
    }
    for (i = 0; i < 10; i++) {
        x = 0;
        sel = ((gFighters[gBattle.fighter].gridState[battle->gridRow * 10 + i] & 0xC1) != 0) * 2;
        letter = archiveText(4, gStartGrids[gBattle.fighter][battle->gridRow * 10 + i]);
        for (j = 0; j < 12; j++) {
            sprite = (SPRT *)gListPacket;
            gListPacket += sizeof(SPRT);
            setSprt(sprite);
            sprite->r0 = 0x80;
            sprite->g0 = 0x80;
            sprite->b0 = 0x80;
            sprite->x0 = battle->listX + x + (battle->nameX[i] + 12) - used[i] * 6;
            sprite->y0 = i * 15 + 0x3E;
            sprite->w = 12;
            sprite->h = 12;
            sprite->u0 = j / 4 * 16;
            sprite->v0 = i * 12;
            sprite->clut = GetClut(clutX(j, sel), 0xFF);
            AddPrim(gDisplayOt, sprite);
            shadow = (SPRT *)gListPacket;
            gListPacket += sizeof(SPRT);
            memmove(shadow, sprite, sizeof(SPRT));
            shadow->x0 = battle->listX + x + (battle->nameX[i] + 13) - used[i] * 6;
            shadow->y0 = i * 15 + 0x3F;
            shadow->clut = GetClut(clutX(j, sel + 1), 0xFF);
            AddPrim(gDisplayOt, shadow);
            x += gLetterWidths[*letter++ - ' '];
        }
    }
    tpage = (DR_TPAGE *)gListPacket;
    gListPacket += sizeof(DR_TPAGE);
    setlen(tpage, 1);
    tpage->code[0] = (GetTPage(0, 0, 0x2C0, 0x100) & 0x9FF) | 0xE1000000;
    AddPrim(gDisplayOt, tpage);
}

/* The one that has been chosen, while it moves to the top. */
void listDrawChosen(s32 n) {
    u8 narrow[16];
    s32 x;
    s32 u;
    u8 *str;
    SPRT *sprite;
    SPRT *firstSprite;
    s32 i;
    DR_TPAGE *tpage;
    Battle *battle;

    x = 0;
    narrow[n] = 0;
    battle = &gBattle;
    if ((gFighters[battle->fighter].gridState[battle->gridRow * 10 + n] & 0x700) && (gFighters[battle->fighter].gridState[battle->gridRow * 10 + n] & 0xE)) {
        i = 0x80808080;
        displayFontDraw(battle->listX + battle->countX[n] - 6, battle->listY + 4, gDisplayFonts[0x12], (gFighters[battle->fighter].gridState[battle->gridRow * 10 + n] >> 15) + 1, 0, i, 0);
        displayFontDraw(battle->listX + battle->countX[n], battle->listY + 4, gDisplayFonts[0x12], ((gFighters[battle->fighter].gridState[battle->gridRow * 10 + n] & 0x700) >> 8) + 2, 0, i, 0);
        narrow[n] = 1;
    }
    str = archiveText(4, gStartGrids[gBattle.fighter][battle->gridRow * 10 + n]);
    for (i = 0; i < 12; i++) {
        sprite = (SPRT *)gListPacket;
        gListPacket = (u8 *)(sprite + 1);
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
        AddPrim(gDisplayOt, sprite);
        firstSprite = sprite;
        sprite = (SPRT *)gListPacket;
        gListPacket = (u8 *)(sprite + 1);
        memmove(sprite, firstSprite, sizeof(SPRT));
        sprite->x0 = battle->listX + x + (battle->nameX[n] + 0xD) - narrow[n] * 6;
        sprite->y0 = battle->listY + 3;
        sprite->clut = GetClut(u + 0x140, 0xFF);
        AddPrim(gDisplayOt, sprite);
        x += gLetterWidths[*str - ' '];
        str++;
    }
    tpage = (DR_TPAGE *)gListPacket;
    gListPacket = (u8 *)(tpage + 1);
    setDrawTPage(tpage, 0, 0, GetTPage(0, 0, 0x200, 0));
    AddPrim(gDisplayOt, tpage);
}

extern s16 gBattleLine; /* FAKE: is gBattle.h106 */
/* The element list; listState: 2, 1: comes in, 0: there, 3: goes, 4: gone. */
void listMove(void) {
    RECT r;
    s32 i, sprite;
    Battle *battle;

    listKeepBackground(0);
    battle = &gBattle;
    battle->chosenStep = 0;
    switch (battle->listState) {
    case 0:
    case 4:
        listDrawNames();
        break;
    case 2:
        battle->listFrom = battle->gridFrom;
        if (battle->listFrom != 0) {
            battle->slideStep = 0x14;
        } else {
            battle->slideStep = 0x28;
        }
        battle->listState = 1;
    case 1:
        battle->listX = gListSlideX[battle->slideStep];
        battle->slideStep++;
        if (gListSlideX[battle->slideStep] == 0) {
            battle->listState = 0;
        }
        break;
    case 3:
        battle->listX = gListSlideX[battle->slideStep];
        battle->slideStep++;
        if (gListSlideX[battle->slideStep] == 0) {
            battle->listState = 4;
        }
        break;
    }
    for (i = 0; i < 10; i++) {
        if (battle->columnFonts[i] != 0) {
            r.x = 0x1C0;
            r.y = i * 16 + 0x100;
            r.w = battle->r[i].w;
            r.h = battle->r[i].h;
            if (battle->r[i].x < 0x140) {
                if (battle->r[i].x + r.w >= 0x140) {
                    r.w = 0x140 - battle->r[i].x;
                }
            } else {
                if (battle->r[i].x + r.w >= 0x280) {
                    r.w = 0x280 - battle->r[i].x;
                }
            }
            MoveImage2(&r, battle->r[i].x, battle->r[i].y);
            if (battle->listState == 0 && gBattleLine == i) {
                if (++gListBlinkFrames >= 4) {
                    gListBlinkFrames = 0;
                    battle->blinkStep++;
                }
                if (battle->blinkStep >= 4) {
                    battle->blinkStep = 0;
                }
                sprite = gListBlinkSprites[battle->blinkStep];
            } else {
                sprite = gListSlideSprites[battle->slideStep];
            }
            displayFontDraw(battle->listX, i * 15 + 0x3C, gDisplayFonts[battle->columnFonts[i]], sprite, 0, 0x808080, 0);
        }
    }
}

/* FAKE: alignment word after the jump table */

/* An element has been chosen: the others go, it moves to the top. */
void listChosenMove(void) {
    s32 i, n;
    Battle *battle = &gBattle;
    u8 k;
    s32 unused[2];

    if (battle->chosenStep != 3) {
        listKeepBackground(1);
    }
    switch (battle->chosenStep) {
    case 0:
        battle->blinkStep++;
        if (battle->blinkStep >= 13) {
            battle->blinkStep = 12;
            battle->chosenStep = 1;
            battle->listY = battle->line * 15 + 0x3C;
        }
        break;
    case 2:
        battle->chosenStep = 3;
        break;
    case 1:
        battle->listY -= 0x16;
        if (battle->listY < 0x16) {
            battle->listY = 0x16;
            battle->chosenStep = 2;
        }
        break;
    }
    for (i = 0; i < 10; i++) {
        if (battle->columnFonts[i] != 0) {
            if (battle->chosenStep == 0) {
                battle->listY = i * 15 + 0x3C;
            }
            if (gBattle.line == i) {
                listDrawChosen(i);
                n = 3;
            } else {
                n = gListSlideSprites[0x50 + battle->blinkStep];
            }
            displayFontDraw(battle->listX, battle->listY, gDisplayFonts[battle->columnFonts[i]], n, 0, 0x808080, 0);
        }
    }
    k = gBattle.line;
    if (gDisplayNameWanted != 0) {
        RECT r;
        RECT *rect = &r;

        r.x = 0x2C0;
        r.y = k * 12 + 0x100;
        rect->w = 12;
        rect->h = 12;
        MoveImage2(rect, 0x200, 0xE0);
        gDisplayNameWanted = 0;
    }
    k = gBattle.line;
    gListChosen = k;
}

/* The field: the color of the element that was used comes in, the others move on by a step. */
void fieldColorsMove(void) {
    s32 i;
    u8 fieldColor;

    if (!(gBattleFrame & 1)) {
        if (gBattle.fieldStep != 0 && gBattle.fieldSteps - 1 >= gBattle.fieldStep) {
            if (gBattle.fieldWait == 0) {
                if (gBattle.fieldReplaced == 0) {
                    Element *element = &gBattleElements[gBattle.element];
                    s32 t = element->color >> 2;

                    fieldColor = t;
                    if (t == 0x3F) {
                        fieldColor = 0x21;
                    }
                    for (i = 0; i < 0xB; i++) {
                        gFieldColors[i] = gFieldColors[i + 1];
                    }
                    gFieldColors[0xB] = fieldColor;
                } else {
                    for (i = 0; i < 0xB; i++) {
                        gFieldColors[i] = gFieldColors[i + 1];
                    }
                    gFieldColors[0xB] = gFieldColorsNext[0];
                    for (i = 0; i < 0xB; i++) {
                        gFieldColorsNext[i] = gFieldColorsNext[i + 1];
                    }
                }
            }
            gBattle.fieldStep++;
        }
    }
}

/* One half of the shape for an attack (0: weak to 2: strong) of the combo. */
void comboDrawShape(s16 x, s16 y, u8 which, u8 half, u8 done) {
    u16 k;
    u16 colors[9];
    POLY_G3 *poly;
    s32 i, j;
    u8 offset = 0;

    if (done != 0) {
        offset = 0x12;
    }
    poly = (POLY_G3 *)gHudPacket;
    gHudPacket = (u8 *)(poly + 1);
    setPolyG3(poly);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            colors[i * 3 + j] = k = gComboShapeColors[half * 9 + i * 3 + j + offset];
            if (k == 0x7F) {
                k += gComboBlink;
                colors[i * 3 + j] = k;
            }
        }
    }
    poly->r0 = colors[0];
    poly->g0 = colors[1];
    poly->b0 = colors[2];
    poly->r1 = colors[3];
    poly->g1 = colors[4];
    poly->b1 = colors[5];
    poly->r2 = colors[6];
    poly->g2 = colors[7];
    poly->b2 = colors[8];
    poly->x0 = x + gComboShapesX[half * 3];
    poly->y0 = y + gComboShapesY[which * 6 + half * 3];
    poly->x1 = x + gComboShapesX[half * 3 + 1];
    poly->y1 = y + gComboShapesY[which * 6 + half * 3 + 1];
    poly->x2 = x + gComboShapesX[half * 3 + 2];
    poly->y2 = y + gComboShapesY[which * 6 + half * 3 + 2];
    AddPrim(gDisplayOt, poly);
}

/* The attacks of the combo, one above the other; those that have been done look different. */
void comboDraw(void) {
    s16 y;
    s32 i;
    s32 off;
    s32 n;
    u8 *entry;
    u8 done;

    n = gBattle.ncombo;
    i = 0;
    off = 0;
    if (gComboBlinkAgain != 0) {
        gComboBlink += 4;
        if ((s16)gComboBlink >= 0x80) {
            gComboBlink = 0x80;
            gComboBlinkAgain = 0;
        }
    } else {
        gComboBlink -= 4;
        if ((s16)gComboBlink < -0x1F) {
            gComboBlinkAgain = 1;
        }
    }
    if (n != 0) {
        do {
            entry = &((u8 *)&gBattle)[i]; /* FAKE: entry[0x128] is b128[i] */
            done = i < gBattle.comboDone;
            if (entry[0x128] < 3) {
                y = 0xC4 - off;
                comboDrawShape(0xC, y, entry[0x128], 0, done);
                comboDrawShape(0xC, y, entry[0x128], 1, done);
                off += 0xC + entry[0x128] * 8;
            }
            n--;
            i++;
        } while (n != 0);
    }
}

/* Up and down in the menu, and its cursor. */
void menuCursor(u8 first) {
    s32 t;

    switch (gBattleButtons[0]) {
    case 2:
        gBattle.line++;
        if (gBattle.line >= 4) {
            gBattle.line = 0;
        }
        menuSound(1);
        gBattleButtons[0] = 0;
        if (first != 0) {
            gBattle.choice = gBattle.line;
        }
        break;
    case 4:
        gBattle.line--;
        if (gBattle.line < 0) {
            gBattle.line = 3;
        }
        menuSound(1);
        gBattleButtons[0] = 0;
        if (first != 0) {
            gBattle.choice = gBattle.line;
        }
        break;
    }
    if (gBattle.displayOn != 0 && gBattle.cursorOn != 0) {
        t = (gBattleFrame >> 4) & 1;
        if (filesLoading() == 0) {
            displayFontDraw(gBattleMenuX + 2, gBattleMenuY - 0x2A + gBattle.line * 10, gDisplayFonts[0x11], t + 1, 0, 0x808080, 1);
        }
    }
}

/* What the display does for each stage of the menu. */
void displayMenu(void) {
    fieldColorsMove();
    if (gBattle.running != 0 && gBattle.enemyFirst == 0) {
        if (gBattle.pulseUp != 0) {
            gBattle.pulse += 8;
            if (gBattle.pulse >= 0x80) {
                gBattle.pulse = 0x80;
                gBattle.pulseUp = 0;
            }
        } else {
            gBattle.pulse -= 8;
            if (gBattle.pulse <= -0x80) {
                gBattle.pulse = -0x80;
                gBattle.pulseUp = 1;
            }
        }
        switch (gBattle.menuPage) {
        case 1:
            menuCursor(1);
            break;
        case 2:
            gDisplayNameWanted = 1;
            if (gBattle.choice == 1 && gListMemoryThere != 0) {
                listMove();
            }
            break;
        case 3:
            switch (gBattle.choice) {
            case 0:
                comboDraw();
                menuCursor(0);
                break;
            case 1:
                if (gListMemoryThere != 0) {
                    listChosenMove();
                }
                break;
            }
            break;
        case 4:
            if (gBattle.choice == 1 && gListMemoryThere != 0) {
                listChosenMove();
            }
            break;
        case 5:
            if (gBattle.choice == 0) {
                comboDraw();
            }
            break;
        }
    }
}

/* The outlines of the boxes that open. */
void boxesDraw(void) {
    s32 n = 0;
    s32 i, j, k;
    u16 x;
    s32 y;

    for (i = 0; i < 5; i++) {
        HudBox *hudBox = &gHudBoxes[i];

        if (hudBox->on != 0) {
            if (hudBox->grows != 0 && hudBox->state == 1) {
                k = hudBox->speed;
                while (--k != 0) {
                    u32 g, h;

                    g = hudBox->nowW + hudBox->stepW;
                    h = hudBox->nowH + hudBox->stepH;
                    hudBox->nowW = g;
                    g &= 0xFFFF;
                    hudBox->nowH = h;
                    h &= 0xFFFF;
                    x = g >> 8;
                    y = h >> 8;
                }
                if (x >= hudBox->w) {
                    x = hudBox->w;
                    n++;
                }
                if ((u16)y >= hudBox->h) {
                    y = hudBox->h;
                    n++;
                }
                if (n != 2) {
                    gWindowStates[2] = 0;
                    gWindowStates[1] = 0;
                    gWindowStates[0] = 0;
                } else {
                    hudBox->state = 2;
                }
            } else {
                x = hudBox->w;
                y = hudBox->h;
                hudBox->state = 2;
            }
            if (hudBox->state != 2) {
                s16 x1 = hudBox->x - 6;
                s32 topY = hudBox->y + 5;
                s16 y0 = topY;
                s16 x0 = hudBox->x;
                s16 x2 = x1 + (x + 10);
                s32 height = y + 11;
                s32 y1 = topY - height;

                for (j = 0; j < 3; j++) {
                    LINE_F3 *line = (LINE_F3 *)gHudPacket;

                    gHudPacket = (u8 *)(line + 1);
                    setLineF3(line);
                    line->r0 = 0xFF;
                    line->g0 = 0xFF;
                    line->b0 = 0xFF;
                    if (x != 0) {
                        switch (j) {
                        case 0:
                            line->x0 = x0;
                            line->y0 = y0;
                            line->x1 = x1;
                            line->y1 = y0 - 6;
                            line->x2 = x1;
                            line->y2 = y1;
                            break;
                        case 1:
                            line->x0 = x1;
                            line->y0 = y1;
                            line->x1 = x2 - 6;
                            line->y1 = y1;
                            line->x2 = x2;
                            line->y2 = y1 + 6;
                            break;
                        case 2:
                            line->x0 = x2;
                            line->y0 = y1 + 6;
                            line->x1 = x2;
                            line->y1 = y0;
                            line->x2 = x0;
                            line->y2 = y0;
                            break;
                        }
                    }
                    AddPrim(gDisplayOt, line);
                }
            }
        } else {
            hudBox->state = 0;
        }
    }
}

/* Draw letter n of a font for the display. semi: 1 + the way to blend, small: packets from gHudPacket. */
void displayFontDraw(s16 x, s16 y, s32 font, s32 n, s32 semi, s32 color, u8 small) {
    Font *t = (Font *)font;
    s32 i, cnt, abr;
    u32 sizeWord, uvWord;
    u8 *entry;
    FontSprite *part;
    u32 *ot;
    u32 offset;

    abr = (semi - 1) & 3;
    ot = gDisplayOt;
    if (t->n >= n) {
        n--;
        if (n != -1) {
            offset = t->offsets[n];
            i = 0;
            entry = (u8 *)(offset + (s32)t);
            cnt = *(u16 *)entry;
            part = (FontSprite *)(entry + 4);
            if (cnt != 0) {
                for (; i != cnt; i++, part++) {
                    if ((part->tpage >> 11) & 1) {
                        SPRT *sprite;

                        if (small == 0) {
                            sprite = (SPRT *)gListPacket;
                            gListPacket += sizeof(SPRT);
                        } else {
                            sprite = (SPRT *)gHudPacket;
                            gHudPacket += sizeof(SPRT);
                        }
                        *(s32 *)&sprite->r0 = color;
                        setSprt(sprite);
                        if (semi) {
                            setcode(sprite, 0x66);
                        }
                        sprite->x0 = x + part->x;
                        sprite->y0 = y + part->y;
                        sprite->w = part->w;
                        sprite->h = part->h;
                        sprite->u0 = part->u;
                        sprite->v0 = part->v;
                        sprite->clut = part->clut;
                        AddPrim(ot, sprite);
                        if ((part->tpage >> 11) & 1) {
                            void *mode;

                            if (small == 0) {
                                mode = gListPacket;
                                gListPacket += sizeof(DR_TPAGE);
                            } else {
                                mode = gHudPacket;
                                gHudPacket += sizeof(DR_TPAGE);
                            }
                            SetDrawTPage(mode, 0, 0, (part->tpage & 0xFF) | (abr << 5));
                            AddPrim(ot, mode);
                        }
                    } else {
                        POLY_FT4 *poly;

                        if (small == 0) {
                            poly = (POLY_FT4 *)gListPacket;
                            gListPacket += sizeof(POLY_FT4);
                        } else {
                            poly = (POLY_FT4 *)gHudPacket;
                            gHudPacket += sizeof(POLY_FT4);
                        }
                        if (poly == 0) {
                            errorStop();
                        }
                        *(s32 *)&poly->r0 = color;
                        *(u32 *)&poly->u0 = *(u32 *)&part->u;
                        sizeWord = *(u32 *)&part->w;
                        uvWord = *(u16 *)&part->u;
                        sizeWord &= 0xFFFF00FF;
                        sizeWord |= abr << 21;
                        uvWord += sizeWord;
                        *(u32 *)&poly->u1 = uvWord;
                        poly->u2 = part->u;
                        poly->v2 = part->v + part->h;
                        poly->u3 = part->u + part->w;
                        poly->v3 = part->v + part->h;
                        setPolyFT4(poly);
                        if (semi) {
                            setcode(poly, 0x2E);
                        }
                        if ((part->tpage >> 9) & 1) {
                            poly->x1 = poly->x3 = x + part->x;
                            poly->x0 = poly->x2 = x + part->x + part->w;
                            poly->u1--;
                            poly->u3--;
                            poly->u0--;
                            poly->u2--;
                        } else {
                            poly->x0 = poly->x2 = x + part->x;
                            poly->x1 = poly->x3 = x + part->x + part->w;
                        }
                        if ((part->tpage >> 10) & 1) {
                            poly->y2 = poly->y3 = y + part->y;
                            poly->y0 = poly->y1 = y + part->y + part->h;
                            poly->v2--;
                            poly->v3--;
                            poly->v0--;
                            poly->v1--;
                        } else {
                            poly->y0 = poly->y1 = y + part->y;
                            poly->y2 = poly->y3 = y + part->y + part->h;
                        }
                        AddPrim(ot, poly);
                    }
                }
            }
        }
    }
}

/* The display goes on by a frame. */
void displayStep(void) {
    s32 unused[2];

    gBattle.cameraTurn += 2;
    displayMenu();
    boxesDraw();
    windowsMove();
}

/* Called by the vertical blank: displayDraw on a stack of its own, and never inside itself. */
void displayVblank(void) {
    if (gDisplayVblankRuns == 0) {
        gDisplayVblankRuns = 1;
        SetStack(gDisplayStackTop);
        displayDraw();
        ResetStack();
        gDisplayVblankRuns = 0;
    }
}

/* A frame. */
void displayDrawFrame(s16 x, s16 y, u16 w, s16 h, u8 color) {
    s32 i;
    LINE_F3 *line;

    for (i = 0; i < 2; i++) {
        line = (LINE_F3 *)gHudPacket;
        gHudPacket = (u8 *)(line + 1);
        setLineF3(line);
        line->r0 = gFrameColors[color * 3];
        line->g0 = gFrameColors[color * 3 + 1];
        line->b0 = gFrameColors[color * 3 + 2];
        if (w != 0) {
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
        }
        AddPrim(gDisplayOt, line);
    }
}

/* As listNameCopy. */
void displayNameCopy(u8 n) {
    RECT r;

    if (gDisplayNameWanted) {
        r.x = 0x2C0;
        r.y = n * 12 + 0x100;
        r.w = 0xC;
        r.h = 0xC;
        MoveImage2(&r, 0x200, 0xE0);
        gDisplayNameWanted = 0;
    }
}

/* A frame with two corners cut off, ... */
void displayDrawCutFrame(s16 x, s16 y, u16 w, s16 h) {
    s32 i;
    LINE_F3 *line;

    for (i = 0; i < 3; i++) {
        line = (LINE_F3 *)gHudPacket;
        gHudPacket = (u8 *)(line + 1);
        setLineF3(line);
        line->r0 = 0xFF;
        line->g0 = 0xFF;
        line->b0 = 0xFF;
        if (w != 0) {
            switch (i) {
            case 0:
                line->x0 = x;
                line->y0 = y;
                line->x1 = x + w - 6;
                line->y1 = y;
                line->x2 = x + w;
                line->y2 = y + 6;
                break;
            case 1:
                line->x0 = x + w;
                line->y0 = y + 6;
                line->x1 = x + w;
                line->y1 = y + h;
                line->x2 = x + 6;
                line->y2 = y + h;
                break;
            case 2:
                line->x0 = x + 6;
                line->y0 = y + h;
                line->x1 = x;
                line->y1 = y + h - 6;
                line->x2 = x;
                line->y2 = y;
                break;
            }
        }
        AddPrim(gDisplayOt, line);
    }
}

/* ... and around something, y is its lower end. */
void displayDrawCutFrameAround(s16 x, s16 y, u16 w, s16 h) {
    s32 i;
    LINE_F3 *line;
    s16 wide = w + 10;

    x -= 6;
    y += 5;
    h += 11;
    for (i = 0; i < 3; i++) {
        line = (LINE_F3 *)gHudPacket;
        gHudPacket = (u8 *)(line + 1);
        setLineF3(line);
        line->r0 = 0xFF;
        line->g0 = 0xFF;
        line->b0 = 0xFF;
        if (w != 0) {
            switch (i) {
            case 0:
                line->x0 = x + 6;
                line->y0 = y;
                line->x1 = x;
                line->y1 = y - 6;
                line->x2 = x;
                line->y2 = y - h;
                break;
            case 1:
                line->x0 = x;
                line->y0 = y - h;
                line->x1 = x + wide - 6;
                line->y1 = y - h;
                line->x2 = x + wide;
                line->y2 = y - h + 6;
                break;
            case 2:
                line->x0 = x + wide;
                line->y0 = y - h + 6;
                line->x1 = x + wide;
                line->y1 = y;
                line->x2 = x + 6;
                line->y2 = y;
                break;
            }
        }
        AddPrim(gDisplayOt, line);
    }
}
