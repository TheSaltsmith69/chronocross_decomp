#include "battle.h"
#include "ov_battle/battle_parts.h"

/* The panels of the party and the field. */

/* Draw the field: its three colors, and level stars when all are the same. */
void drawField(void) {
    s32 i;
    u8 same = 1;
    u8 first = 1;
    u8 val, v;

    fontSelect(0x80);
    fontDraw(8, 0x18, 1, 2, 0x80808080);
    for (i = 0; i < 12; i++) {
        fontSelect(gFieldSprites[gFieldColors[i]]);
        if (gFieldColors[i] == 4) {
            fontDraw(8, 0x18, i + 1, 3, 0x40404040);
        } else {
            fontDraw(8, 0x18, i + 1, 2, 0x80808080);
        }
    }
    fontSelect(0x80);
    if (gElementField.trapState == 1 || gElementField.trapState == 3 || gElementField.trapState == 4) {
        fontDraw(8, 0x18, 2, 2, 0x80808080);
        i = 0xB;
        if (gElementField.traps[1] != 0) {
            i = 0xA;
        }
        fontDraw(8, 0x18, i, 2, 0x80808080);
        i = 9;
        if (gElementField.traps[0] != 0) {
            Element *element = &gBattleElements[gElementField.traps[0]];

            i = gFieldColorPlace[gColorNumber[element->color >> 2]];
        }
        fontDraw(8, 0x18, i, 2, 0x80808080);
    }
    for (i = 0; i < 3; i++) {
        v = gFieldColors[i * 4];
        if (v == 0x21) {
            continue;
        }
        if (!first) {
            if (val != v) {
                same = 0;
                break;
            }
        } else {
            val = v;
            first = 0;
        }
    }
    if (same) {
        fontSelect(0x10);
        fontDraw(0x3B, 0x1B, 0x26, 2, 0x80808080);
        splitDigits(gSave.summonStars);
        if (gDigits[7] != 0xFF) {
            fontDraw(0x45, 0x1C, gDigits[7] + 0xF, 2, 0x80808080);
        }
        fontDraw(0x49, 0x1C, gDigits[8] + 0xF, 2, 0x80808080);
        fontDraw(0x4E, 0x1B, 0x27, 2, 0x80808080);
        splitDigits(gSave.stars);
        i = 0;
        if (gDigits[7] != 0xFF) {
            fontDraw(0x54, 0x1C, gDigits[7] + 0xF, 2, 0x80808080);
            i = 1;
        }
        fontDraw(i * 4 + 0x54, 0x1C, gDigits[8] + 0xF, 2, 0x80808080);
        gFieldWholeColor = 0;
        for (i = 0; i < 3; i++) {
            if (gFieldColors[i * 4] != 0x21) {
                gFieldWholeColor = gFieldColors[i * 4];
                break;
            }
        }
    } else {
        gFieldWholeColor = 0;
    }
    if (gElementField.showsColors != 0) {
        fontSelect(0xB8);
        for (i = 0; i < 7; i++) {
            if (gElementField.shownColors[i] != 0) {
                fontDrawPlain(i * 0x10 + 0x68, 0x10, gFieldCountGlyphs[gElementField.shownColors[i]]);
            }
        }
    }
}

/* The sign for the speed: R2 fast, L2 slow. */
void drawSpeedSign(void) {
    if (gFontsLoaded && gTimeShifterNow) {
        fontSelect(0xB0);
        if (gSpeedButtonsWork) {
            u16 held = gControllers->held;

            if (held & 2) {
                fontDraw(0xE8, 0x90, 1, 3, 0x80808080);
            } else if (held & 1) {
                fontDraw(0xE8, 0x90, 2, 3, 0x80808080);
            }
        }
    }
}

/* Two sets of colors take turns, every half second. */
void blinkColors(void) {
    RECT r;

    gBlink.left -= gFrames;
    if (gBlink.left < 0) {
        u8 *k = &gBlinkWhich; /* FAKE: is gBlink.which */

        do { /* FAKE */
            gBlink.left = 0x1E;
            *k = 1 - *k;
            r.x = 0x110;
            r.y = 0xF3;
            r.w = 0x10;
            r.h = 1;
            LoadImage(&r, (u32 *)gBlinkClut[*k]);
        } while (0);
    }
}
typedef struct {
    u16 x, y;
} PanelPos;
#define PANEL_BAR ((void (*)(u16, u16, u16, u16, s32))drawFrame) /* FAKE: declared without the real types where it was used */

/* The panels of the party: HP, stamina, name, elements that are left, status; then the menu and what else is shown.
 * Returns nothing, though declared so. */
s32 drawPanels(void) {
    s32 unused[4]; /* FAKE: never used, keeps the stack slot */
    s32 i;
    u8 neg;
    s32 t;
    u8 shown = 1;
    s32 k, j, value, count, base;
    u8 col;
    s16 v, w;
    PanelPos *pos;
    FighterState *state;
    s32 digitBase, n;

    blinkColors();
    t = (s32)gPacket;
    drawSpeedSign();
    if ((cameraScriptRunning(0) || timelineIsRunning(0)) && gPanelsHideInScenes)
        return;
    if (gBattle.running == 0)
        return;
    if (gBattle.displayOn != 0) {
        for (i = 0; i < 3; i++) {
            FighterStates *states = gFighterStates;
            s32 *hpColor;

            {
                PanelPos *first = (PanelPos *)&states->s.panelX; /* FAKE: own block, gcc then moves `states` out of the loop */

                pos = (PanelPos *)(i * sizeof(Fighter) + (s32)first); /* &state->pos */
            }
            hpColor = &gPanelHpColors[i];
            state = &gFighterStates[i].s;
            if (state->panelOn == 0)
                continue;
            if (gStatusRefresh.v) {
                countFieldColor(0x40);
                gPanelHp[i] = gFighters[i].c.hp;
                gPanelMostHp[i] = gFighters[i].c.maxHp;
                *hpColor = 0x80808080;
                gBattleChars[i].flags &= 0x7FFFFFFF;
                if (gPanelMostHp[i] / 4 >= gPanelHp[i]) {
                    gPanelHpColors[i] = 0x4080;
                    gBattleChars[i].flags |= 0x80000000;
                }
                if (gPanelMostHp[i] / 8 >= gPanelHp[i]) {
                    gPanelHpColors[i] = 0x3080;
                    gBattleChars[i].flags |= 0x80000000;
                }
                state->hasStatusSign = 0;
                if (state->status2 & 0x3F) {
                    for (j = 0; j < 6; j++) {
                        if (hasStatusBit(state->status2, j)) {
                            state->statusSign = gStatusSprites[j];
                            break;
                        }
                    }
                    state->hasStatusSign = 1;
                }
            }
            if ((gControllers->held & 0x100) && gEffectRuns)
                shown = 0;
            if (shown == 0)
                continue;
            fontSelect(0x10);
            splitDigits(gPanelHp[i]);
            for (j = 0, k = 0; j < 3; j++) {
                if (gDigits[j + 6] != 0 || k != 0 || j == 2) {
                    k++;
                    fontDrawColored(pos->x + gPanelHpX + j * 8, pos->y + gPanelHpY, gDigits[j + 6] + 1, gPanelHpColors[i]);
                }
            }
            splitDigits(gPanelMostHp[i]);
            count = 0;
            for (j = 0, k = 0; j < 3; j++) {
                if (gDigits[j + 6] != 0xFF || k != 0) {
                    k++;
                    n = count * 8 + 0x20; /* FAKE: own variable, so that gcc counts it up by 8 */
                    fontDrawColored(pos->x + gPanelHpX + n, pos->y + gPanelHpY, gDigits[j + 6] + 1, gPanelHpColors[i]);
                    count++;
                }
            }
            neg = 0;
            fontDrawColored(pos->x + gPanelHpX + 0x18, pos->y + gPanelHpY, 0xB, gPanelHpColors[i]);
            col = 0xE;
            base = 0;
            v = state->stamina;
            w = v;
            if (v < 0) {
                v = ~v + 1;
                w = v;
                neg = 1;
                col = 0x1A;
                base = 0xC;
            }
            splitDigits(w);
            k = 0;
            if (gDigits[6] != 0xFF) {
                s32 digitBase = base + 0xF;

                fontDrawColored(pos->x + gPanelHpX + 0x26, pos->y + gPanelHpY + 0xB, gDigits[6] + digitBase, 0x80808080);
                k = 1;
            }
            if (gDigits[7] == 0xFF)
                gDigits[7] = 0;
            digitBase = base + 0xF;
            fontDrawColored(pos->x + gPanelHpX + (s16)(k * 5 + 0x26), pos->y + gPanelHpY + 0xB, gDigits[7] + digitBase, 0x80808080);
            fontDrawColored(pos->x + gPanelHpX + (s16)((k + 1) * 5 + 0x26), pos->y + gPanelHpY + 0xB, base + 0x19, 0x80808080);
            fontDrawColored(pos->x + gPanelHpX + (s16)((k + 2) * 5 + 0x26), pos->y + gPanelHpY + 0xB, gDigits[8] + digitBase, 0x80808080);
            fontDrawPlain(pos->x + gPanelHpX + 0x1E, pos->y + gPanelHpY + 0xB, col);
            if (neg && w > 70) {
                v = 70;
                w = v;
            }
            w = w * 100 / 140;
            PANEL_BAR(pos->x + gPanelStaminaX, pos->y + gPanelStaminaY, 0x34, 4, 0);
            PANEL_BAR(pos->x + gPanelStaminaX + 1, pos->y + gPanelStaminaY + 1, w, 2, gStaminaSprites[(s16)(v / 10) + neg * 8]);
            PANEL_BAR(pos->x + gPanelStaminaX + 1, pos->y + gPanelStaminaY + 1, 0x32, 2, 0);
            if (state->gridRow > state->topRow)
                state->gridRow = state->topRow;
            value = state->gridRow + 1;
            v = state->gridRow;
            splitDigits(value);
            fontDrawColored(pos->x + gPanelLevelX, pos->y + gPanelLevelY, gDigits[8] + 1, 0x408040);
            fontDrawColored(pos->x + gPanelLevelX - 5, pos->y + gPanelLevelY + 6, 0xD, 0x408040);
            fontSelect(4);
            value = 0;
            for (j = 0; j < 6; j++) {
                fontDrawPlain(pos->x + gPanelNameX + value, pos->y + gPanelNameY, gFighters[i].nameGlyphs[j]);
                if (gFighters[i].nameGlyphs[j] >= 100)
                    value += gGlyphWidths[gFighters[i].nameGlyphs[j] - 0x5A];
                else
                    value += 4;
            }
            fontSelect(8);
            for (j = 0; j < 8; j++) {
                if (v < 0)
                    col = 2;
                else if (j == v)
                    col = 1;
                else if (j < v)
                    col = 3;
                else
                    col = 2;
                for (k = 0; k < 10; k++) {
                    if (gStartGrids[i][j * 10 + k] != 0) {
                        fontDraw(pos->x + gPanelGridX + j * 4, pos->y + gPanelGridY + k * 2, col, 1, 0x80808080);
                    }
                }
            }
            col = 1;
            if (gBattle.choice == 1 && gBattle.menuPage >= 2 && gBattle.menuPage < 4 && gBattle.partyStopped == 0) {
                if (gBattle.running && (gBattleFrame & 0x1F) >= 0x10)
                    col = gBattle.panelFrames[i];
            } else if (gBattle.running && i == gBattle.fighter && gBattle.partyStopped == 0 && (gBattleFrame & 0x1F) >= 0x10) {
                col = 2;
            }
            fontSelect(0x74);
            ((void (*)(s32, s32, s32, s32, s32))fontDrawInFront)(pos->x, pos->y + 1, col, 3, 0x80808080);
            if (state->hasStatusSign)
                fontDrawPlain(pos->x, pos->y + 1, state->statusSign);
            if (gStatusRefresh.v)
                gPanelStatus[i] = state->status & 0xBBBFFB39;
            if (gPanelStatus[i]) {
                fontSelect(0x78);
                for (j = 0, k = 0; j < 6; j++) {
                    if (gPanelStatus[i] & gStatusOfSign[j]) {
                        fontDrawPlain(pos->x + k * 8 + 6, pos->y - 6, j + 1);
                        k++;
                    }
                }
            }
        }
        gStatusRefresh.v = 0;
    }
    shown = 1;
    if (gControllers->held & 0x100)
        shown = gEffectRuns == 0;
    if (shown) {
        monsterListDraw();
        windowsDrawTexts();
    }
    if (gBattle.displayOn) {
        shown = 1;
        if (gControllers->held & 0x100)
            shown = gEffectRuns == 0;
        if (shown) {
            menuDraw();
            drawUsedElement();
            drawField();
            windowsDrawFighters();
        }
    }
    t = (s32)gPacket - t;
    if (!(gControllers->held & 0x100))
        gPacketReserve = t;
}

/* All windows. */
void drawWindows(void) {
    monsterListDraw();
    windowsDrawTexts();
    windowsDrawFighters();
}

/* Does nothing. */
void battleStartEmpty(void) {
    u8 unused[0x50];
    s32 one = 1;

    long long c = one;
    if (c) {
    }
}

/* Memory for the packets of the element list. */
void listMemoryGet(void) {
    s32 new_var;

    if (gListMemoryThere == 0) {
        gListMemory = (new_var = (s32)memAlloc(0x4B00, 0, 3));
        gListMemoryThere = 1;
    }
}

/* Free it. */
void listMemoryFree(void) {
    if (gListMemoryThere) {
        battleFrames(1);
        VSync(0);
        gListMemoryThere = 0;
        memFree((void *)gListMemory);
    }
}

/* No new colors for the field are waiting. */
void fieldColorsReset(void) {
    gBattle.fieldWait = 0;
    gBattle.fieldReplaced = 0;
    gBattle.fieldStep = 0;
    gBattle.fieldSteps = 5;
}
