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
    s32 a = palette % 4 * 16;
    s32 b = group * 64;

    b += 0x100;
    return a + b;
}

/* The ten names of the list, how often each can still be used, and the levels up or down. */
void listDrawNames(void) {
    u8 used[16];
    s32 i, j, x, sel, b;
    u32 col, f, k, e;
    Battle *battle = &gBattle;
    s16 c;
    u8 *s;
    SPRT *p, *q;
    DR_TPAGE *m;

    if (battle->namedRow != battle->gridRow)
        return;
    for (i = 0; i < 10; i++) {
        used[i] = 0;
        f = gFighters[gBattle.fighter].gridState[battle->gridRow * 10 + i];
        if (f & 0x10) {
            e = gFighters[gBattle.fighter].gridSave[battle->gridRow * 10 + i];
            if (!(e & 1)) {
                c = gSave.gridUses[e >> 1] & 7;
            } else {
                c = (gSave.gridUses[e >> 1] & 0x70) >> 4;
            }
            displayFontDraw(battle->listX + 0x72, i * 15 + 0x3F, gDisplayFonts[0x12], 10, 0, 0x80808080, 0);
            displayFontDraw(battle->listX + 0x78, i * 15 + 0x3F, gDisplayFonts[0x12], c + 11, 0, 0x80808080, 0);
        }
        k = f & 0x700;
        if (k && gStartGrids[gBattle.fighter][battle->gridRow * 10 + i] && !(f & 0x40) && (f & 0xE)) {
            col = 0x80808080;
            if (f & 0x81) {
                col = 0x40404040;
            }
            displayFontDraw(battle->listX + battle->countX[i] - 6, i * 15 + 0x40, gDisplayFonts[0x12], (b = f & 0x8000, b = b != 0) + 1 /* FAKE */, 0, col, 0);
            displayFontDraw(battle->listX + battle->countX[i], i * 15 + 0x40, gDisplayFonts[0x12], (k >> 8) + 2, 0, col, 0);
            used[i] = 1;
        }
    }
    for (i = 0; i < 10; i++) {
        x = 0;
        sel = ((gFighters[gBattle.fighter].gridState[battle->gridRow * 10 + i] & 0xC1) != 0) * 2;
        s = archiveText(4, gStartGrids[gBattle.fighter][battle->gridRow * 10 + i]);
        for (j = 0; j < 12; j++) {
            p = (SPRT *)gListPacket;
            gListPacket += sizeof(SPRT);
            setSprt(p);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->x0 = battle->listX + x + (battle->nameX[i] + 12) - used[i] * 6;
            p->y0 = i * 15 + 0x3E;
            p->w = 12;
            p->h = 12;
            p->u0 = j / 4 * 16;
            p->v0 = i * 12;
            p->clut = GetClut(clutX(j, sel), 0xFF);
            AddPrim(gDisplayOt, p);
            q = (SPRT *)gListPacket;
            gListPacket += sizeof(SPRT);
            memmove(q, p, sizeof(SPRT));
            q->x0 = battle->listX + x + (battle->nameX[i] + 13) - used[i] * 6;
            q->y0 = i * 15 + 0x3F;
            q->clut = GetClut(clutX(j, sel + 1), 0xFF);
            AddPrim(gDisplayOt, q);
            x += gLetterWidths[*s++ - ' '];
        }
    }
    m = (DR_TPAGE *)gListPacket;
    gListPacket += sizeof(DR_TPAGE);
    setlen(m, 1);
    m->code[0] = (GetTPage(0, 0, 0x2C0, 0x100) & 0x9FF) | 0xE1000000;
    AddPrim(gDisplayOt, m);
}

/* The one that has been chosen, while it moves to the top. */
void listDrawChosen(s32 n) {
    u8 f[16];
    s32 x;
    s32 u;
    u8 *str;
    SPRT *p;
    SPRT *o;
    s32 i;
    DR_TPAGE *d;
    Battle *battle;

    x = 0;
    f[n] = 0;
    battle = &gBattle;
    if ((gFighters[battle->fighter].gridState[battle->gridRow * 10 + n] & 0x700) && (gFighters[battle->fighter].gridState[battle->gridRow * 10 + n] & 0xE)) {
        i = 0x80808080;
        displayFontDraw(battle->listX + battle->countX[n] - 6, battle->listY + 4, gDisplayFonts[0x12], (gFighters[battle->fighter].gridState[battle->gridRow * 10 + n] >> 15) + 1, 0, i, 0);
        displayFontDraw(battle->listX + battle->countX[n], battle->listY + 4, gDisplayFonts[0x12], ((gFighters[battle->fighter].gridState[battle->gridRow * 10 + n] & 0x700) >> 8) + 2, 0, i, 0);
        f[n] = 1;
    }
    str = archiveText(4, gStartGrids[gBattle.fighter][battle->gridRow * 10 + n]);
    for (i = 0; i < 12; i++) {
        p = (SPRT *)gListPacket;
        gListPacket = (u8 *)(p + 1);
        setSprt(p);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->x0 = battle->listX + x + (battle->nameX[n] + 0xC) - f[n] * 6;
        p->y0 = battle->listY + 2;
        p->w = 0xC;
        p->h = 0xC;
        u = i % 4 * 16;
        p->u0 = i / 4 * 16;
        p->v0 = 0xE0;
        p->clut = GetClut(u + 0x100, 0xFF);
        AddPrim(gDisplayOt, p);
        o = p;
        p = (SPRT *)gListPacket;
        gListPacket = (u8 *)(p + 1);
        memmove(p, o, sizeof(SPRT));
        p->x0 = battle->listX + x + (battle->nameX[n] + 0xD) - f[n] * 6;
        p->y0 = battle->listY + 3;
        p->clut = GetClut(u + 0x140, 0xFF);
        AddPrim(gDisplayOt, p);
        x += gLetterWidths[*str - ' '];
        str++;
    }
    d = (DR_TPAGE *)gListPacket;
    gListPacket = (u8 *)(d + 1);
    setDrawTPage(d, 0, 0, GetTPage(0, 0, 0x200, 0));
    AddPrim(gDisplayOt, d);
}

extern s16 gBattleLine; /* FAKE: is gBattle.h106 */
/* The element list; listState: 2, 1: comes in, 0: there, 3: goes, 4: gone. */
void listMove(void) {
    RECT r;
    s32 i, c;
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
                c = gListBlinkSprites[battle->blinkStep];
            } else {
                c = gListSlideSprites[battle->slideStep];
            }
            displayFontDraw(battle->listX, i * 15 + 0x3C, gDisplayFonts[battle->columnFonts[i]], c, 0, 0x808080, 0);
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
        RECT *q = &r;

        r.x = 0x2C0;
        r.y = k * 12 + 0x100;
        q->w = 12;
        q->h = 12;
        MoveImage2(q, 0x200, 0xE0);
        gDisplayNameWanted = 0;
    }
    k = gBattle.line;
    gListChosen = k;
}

/* The field: the color of the element that was used comes in, the others move on by a step. */
void fieldColorsMove(void) {
    s32 i;
    u8 c;

    if (!(gBattleFrame & 1)) {
        if (gBattle.fieldStep != 0 && gBattle.fieldSteps - 1 >= gBattle.fieldStep) {
            if (gBattle.fieldWait == 0) {
                if (gBattle.fieldReplaced == 0) {
                    Element *element = &gBattleElements[gBattle.element];
                    s32 t = element->color >> 2;

                    c = t;
                    if (t == 0x3F) {
                        c = 0x21;
                    }
                    for (i = 0; i < 0xB; i++) {
                        gFieldColors[i] = gFieldColors[i + 1];
                    }
                    gFieldColors[0xB] = c;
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
    u16 c[9];
    POLY_G3 *p;
    s32 i, j;
    u8 o = 0;

    if (done != 0) {
        o = 0x12;
    }
    p = (POLY_G3 *)gHudPacket;
    gHudPacket = (u8 *)(p + 1);
    setPolyG3(p);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            c[i * 3 + j] = k = gComboShapeColors[half * 9 + i * 3 + j + o];
            if (k == 0x7F) {
                k += gComboBlink;
                c[i * 3 + j] = k;
            }
        }
    }
    p->r0 = c[0];
    p->g0 = c[1];
    p->b0 = c[2];
    p->r1 = c[3];
    p->g1 = c[4];
    p->b1 = c[5];
    p->r2 = c[6];
    p->g2 = c[7];
    p->b2 = c[8];
    p->x0 = x + gComboShapesX[half * 3];
    p->y0 = y + gComboShapesY[which * 6 + half * 3];
    p->x1 = x + gComboShapesX[half * 3 + 1];
    p->y1 = y + gComboShapesY[which * 6 + half * 3 + 1];
    p->x2 = x + gComboShapesX[half * 3 + 2];
    p->y2 = y + gComboShapesY[which * 6 + half * 3 + 2];
    AddPrim(gDisplayOt, p);
}

/* The attacks of the combo, one above the other; those that have been done look different. */
void comboDraw(void) {
    s16 y;
    s32 i;
    s32 off;
    s32 n;
    u8 *p;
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
            p = &((u8 *)&gBattle)[i]; /* FAKE: p[0x128] is b128[i] */
            done = i < gBattle.comboDone;
            if (p[0x128] < 3) {
                y = 0xC4 - off;
                comboDrawShape(0xC, y, p[0x128], 0, done);
                comboDrawShape(0xC, y, p[0x128], 1, done);
                off += 0xC + p[0x128] * 8;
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
        HudBox *p = &gHudBoxes[i];

        if (p->on != 0) {
            if (p->grows != 0 && p->state == 1) {
                k = p->speed;
                while (--k != 0) {
                    u32 g, h;

                    g = p->nowW + p->stepW;
                    h = p->nowH + p->stepH;
                    p->nowW = g;
                    g &= 0xFFFF;
                    p->nowH = h;
                    h &= 0xFFFF;
                    x = g >> 8;
                    y = h >> 8;
                }
                if (x >= p->w) {
                    x = p->w;
                    n++;
                }
                if ((u16)y >= p->h) {
                    y = p->h;
                    n++;
                }
                if (n != 2) {
                    gWindowStates[2] = 0;
                    gWindowStates[1] = 0;
                    gWindowStates[0] = 0;
                } else {
                    p->state = 2;
                }
            } else {
                x = p->w;
                y = p->h;
                p->state = 2;
            }
            if (p->state != 2) {
                s16 x1 = p->x - 6;
                s32 ty = p->y + 5;
                s16 y0 = ty;
                s16 x0 = p->x;
                s16 x2 = x1 + (x + 10);
                s32 hh = y + 11;
                s32 y1 = ty - hh;

                for (j = 0; j < 3; j++) {
                    LINE_F3 *q = (LINE_F3 *)gHudPacket;

                    gHudPacket = (u8 *)(q + 1);
                    setLineF3(q);
                    q->r0 = 0xFF;
                    q->g0 = 0xFF;
                    q->b0 = 0xFF;
                    if (x != 0) {
                        switch (j) {
                        case 0:
                            q->x0 = x0;
                            q->y0 = y0;
                            q->x1 = x1;
                            q->y1 = y0 - 6;
                            q->x2 = x1;
                            q->y2 = y1;
                            break;
                        case 1:
                            q->x0 = x1;
                            q->y0 = y1;
                            q->x1 = x2 - 6;
                            q->y1 = y1;
                            q->x2 = x2;
                            q->y2 = y1 + 6;
                            break;
                        case 2:
                            q->x0 = x2;
                            q->y0 = y1 + 6;
                            q->x1 = x2;
                            q->y1 = y0;
                            q->x2 = x0;
                            q->y2 = y0;
                            break;
                        }
                    }
                    AddPrim(gDisplayOt, q);
                }
            }
        } else {
            p->state = 0;
        }
    }
}

/* Draw letter n of a font for the display. semi: 1 + the way to blend, small: packets from gHudPacket. */
void displayFontDraw(s16 x, s16 y, s32 font, s32 n, s32 semi, s32 color, u8 small) {
    Font *t = (Font *)font;
    s32 i, cnt, abr;
    u32 w1, c1;
    u8 *q;
    FontSprite *e;
    u32 *ot;
    u32 o;

    abr = (semi - 1) & 3;
    ot = gDisplayOt;
    if (t->n >= n) {
        n--;
        if (n != -1) {
            o = t->offsets[n];
            i = 0;
            q = (u8 *)(o + (s32)t);
            cnt = *(u16 *)q;
            e = (FontSprite *)(q + 4);
            if (cnt != 0) {
                for (; i != cnt; i++, e++) {
                    if ((e->tpage >> 11) & 1) {
                        SPRT *s;

                        if (small == 0) {
                            s = (SPRT *)gListPacket;
                            gListPacket += sizeof(SPRT);
                        } else {
                            s = (SPRT *)gHudPacket;
                            gHudPacket += sizeof(SPRT);
                        }
                        *(s32 *)&s->r0 = color;
                        setSprt(s);
                        if (semi) {
                            setcode(s, 0x66);
                        }
                        s->x0 = x + e->x;
                        s->y0 = y + e->y;
                        s->w = e->w;
                        s->h = e->h;
                        s->u0 = e->u;
                        s->v0 = e->v;
                        s->clut = e->clut;
                        AddPrim(ot, s);
                        if ((e->tpage >> 11) & 1) {
                            void *d;

                            if (small == 0) {
                                d = gListPacket;
                                gListPacket += sizeof(DR_TPAGE);
                            } else {
                                d = gHudPacket;
                                gHudPacket += sizeof(DR_TPAGE);
                            }
                            SetDrawTPage(d, 0, 0, (e->tpage & 0xFF) | (abr << 5));
                            AddPrim(ot, d);
                        }
                    } else {
                        POLY_FT4 *p;

                        if (small == 0) {
                            p = (POLY_FT4 *)gListPacket;
                            gListPacket += sizeof(POLY_FT4);
                        } else {
                            p = (POLY_FT4 *)gHudPacket;
                            gHudPacket += sizeof(POLY_FT4);
                        }
                        if (p == 0) {
                            errorStop();
                        }
                        *(s32 *)&p->r0 = color;
                        *(u32 *)&p->u0 = *(u32 *)&e->u;
                        w1 = *(u32 *)&e->w;
                        c1 = *(u16 *)&e->u;
                        w1 &= 0xFFFF00FF;
                        w1 |= abr << 21;
                        c1 += w1;
                        *(u32 *)&p->u1 = c1;
                        p->u2 = e->u;
                        p->v2 = e->v + e->h;
                        p->u3 = e->u + e->w;
                        p->v3 = e->v + e->h;
                        setPolyFT4(p);
                        if (semi) {
                            setcode(p, 0x2E);
                        }
                        if ((e->tpage >> 9) & 1) {
                            p->x1 = p->x3 = x + e->x;
                            p->x0 = p->x2 = x + e->x + e->w;
                            p->u1--;
                            p->u3--;
                            p->u0--;
                            p->u2--;
                        } else {
                            p->x0 = p->x2 = x + e->x;
                            p->x1 = p->x3 = x + e->x + e->w;
                        }
                        if ((e->tpage >> 10) & 1) {
                            p->y2 = p->y3 = y + e->y;
                            p->y0 = p->y1 = y + e->y + e->h;
                            p->v2--;
                            p->v3--;
                            p->v0--;
                            p->v1--;
                        } else {
                            p->y0 = p->y1 = y + e->y;
                            p->y2 = p->y3 = y + e->y + e->h;
                        }
                        AddPrim(ot, p);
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
    LINE_F3 *p;

    for (i = 0; i < 2; i++) {
        p = (LINE_F3 *)gHudPacket;
        gHudPacket = (u8 *)(p + 1);
        setLineF3(p);
        p->r0 = gFrameColors[color * 3];
        p->g0 = gFrameColors[color * 3 + 1];
        p->b0 = gFrameColors[color * 3 + 2];
        if (w != 0) {
            if (i != 0) {
                p->x0 = x;
                p->y0 = y;
                p->x1 = x;
                p->y1 = y + h - 1;
                p->x2 = x + w - 1;
                p->y2 = y + h - 1;
            } else {
                p->x0 = x;
                p->y0 = y;
                p->x1 = x + w - 1;
                p->y1 = y;
                p->x2 = x + w - 1;
                p->y2 = y + h - 1;
            }
        }
        AddPrim(gDisplayOt, p);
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
    LINE_F3 *p;

    for (i = 0; i < 3; i++) {
        p = (LINE_F3 *)gHudPacket;
        gHudPacket = (u8 *)(p + 1);
        setLineF3(p);
        p->r0 = 0xFF;
        p->g0 = 0xFF;
        p->b0 = 0xFF;
        if (w != 0) {
            switch (i) {
            case 0:
                p->x0 = x;
                p->y0 = y;
                p->x1 = x + w - 6;
                p->y1 = y;
                p->x2 = x + w;
                p->y2 = y + 6;
                break;
            case 1:
                p->x0 = x + w;
                p->y0 = y + 6;
                p->x1 = x + w;
                p->y1 = y + h;
                p->x2 = x + 6;
                p->y2 = y + h;
                break;
            case 2:
                p->x0 = x + 6;
                p->y0 = y + h;
                p->x1 = x;
                p->y1 = y + h - 6;
                p->x2 = x;
                p->y2 = y;
                break;
            }
        }
        AddPrim(gDisplayOt, p);
    }
}

/* ... and around something, y is its lower end. */
void displayDrawCutFrameAround(s16 x, s16 y, u16 w, s16 h) {
    s32 i;
    LINE_F3 *p;
    s16 w2 = w + 10;

    x -= 6;
    y += 5;
    h += 11;
    for (i = 0; i < 3; i++) {
        p = (LINE_F3 *)gHudPacket;
        gHudPacket = (u8 *)(p + 1);
        setLineF3(p);
        p->r0 = 0xFF;
        p->g0 = 0xFF;
        p->b0 = 0xFF;
        if (w != 0) {
            switch (i) {
            case 0:
                p->x0 = x + 6;
                p->y0 = y;
                p->x1 = x;
                p->y1 = y - 6;
                p->x2 = x;
                p->y2 = y - h;
                break;
            case 1:
                p->x0 = x;
                p->y0 = y - h;
                p->x1 = x + w2 - 6;
                p->y1 = y - h;
                p->x2 = x + w2;
                p->y2 = y - h + 6;
                break;
            case 2:
                p->x0 = x + w2;
                p->y0 = y - h + 6;
                p->x1 = x + w2;
                p->y1 = y;
                p->x2 = x + 6;
                p->y2 = y;
                break;
            }
        }
        AddPrim(gDisplayOt, p);
    }
}
