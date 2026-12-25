#include "battle.h"
#include "ov_battle/battle_parts.h"

/* Windows, begin and end of a frame, and the main loop of a battle. */

/* Open a window; slow: step by step, speed: steps for each frame. */
void windowOpen(u8 number, s16 x, s16 y, u16 w, u16 h, s32 unused1, s32 unused2, u8 slow, u8 speed) {
    s32 startSize;
    BattleWindow *window = &gBattleWindows[number];
    s32 v;

    window->x = x;
    window->y = y;
    window->w = w;
    if (w & 1) {
        window->w = w + 1;
    }
    window->h = h;
    window->openX = x;
    window->openY = y;
    if (slow != 0) {
        if (w < h) {
            gWindowSteps = window->nsteps = h >> 1;
        } else {
            gWindowSteps = window->nsteps = w >> 1;
        }
        if (w >= h) {
            window->stepW = (v = w << 12) / window->nsteps;
            window->stepH = h * window->stepW / w;
        } else {
            window->stepH = (h << 12) / window->nsteps;
            window->stepW = w * window->stepW / h;
        }
        window->fineH = (startSize = 0x10000);
        window->fineW = 0x10000;
    }
    window->done = 0;
    window->closes = 0;
    window->slow = slow;
    window->speed = speed;
    gWindowStates[number] = 1;
}

/* Close it; atOnce: without the steps. */
void windowClose(s32 number, u8 atOnce) {
    if (atOnce == 0) {
        gBattleWindows[(u8)number].nsteps = gWindowSteps;
        gBattleWindows[(u8)number].done = 0;
        gBattleWindows[(u8)number].slow = 1;
        gBattleWindows[(u8)number].closes = 1;
        gWindowStates[(u8)number] = 1;
    } else {
        gWindowStates[(u8)number] = 0;
    }
    if ((u8)number == 3) {
        gMessages[gMessageShown & 0xF].stage = 0;
        gMessages[gMessageShown & 0xF].ready = 0;
        gMessageShown++;
    }
}

/* A packet for a piece of a window. */
POLY_FT4 *windowPacket(void) {
    POLY_FT4 *poly = (POLY_FT4 *)gPacket;

    gPacket = (u8 *)(poly + 1);
    setPolyFT4(poly);
    poly->r0 = 0x80;
    poly->g0 = 0x80;
    poly->b0 = 0x80;
    poly->tpage = GetTPage(0, 0, 0x380, 0x100);
    poly->clut = GetClut(0x1F0, 0xF0);
    poly->tpage |= 0x40;
    poly->code |= 2;
    return poly;
}

/* Repeat a part of the texture. */
void windowTexture(s16 x, s16 y, s16 w, s16 h) {
    RECT r;
    DR_TWIN *twin;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    twin = (DR_TWIN *)gPacket;
    gPacket = (u8 *)(twin + 1);
    SetTexWindow(twin, &r);
    AddPrim(gDrawBuffer->ot2, twin);
}

#define windowPart(left, top, right, bottom, u, v, u_, v_) \
    poly = windowPacket();                                \
    poly->x0 = left;                                       \
    poly->y0 = top;                                        \
    poly->x1 = right;                                      \
    poly->y1 = top;                                        \
    poly->x2 = left;                                       \
    poly->y2 = bottom;                                     \
    poly->x3 = right;                                      \
    poly->y3 = bottom;                                     \
    poly->u0 = u;                                          \
    poly->v0 = v;                                          \
    poly->u1 = u_;                                         \
    poly->v1 = v;                                          \
    poly->u2 = u;                                          \
    poly->v2 = v_;                                         \
    poly->u3 = u_;                                         \
    poly->v3 = v_;                                         \
    AddPrim(gDrawBuffer->ot2, poly)

/* Draw a window: the middle, the sides and the corners. */
void windowDraw(u16 x, u16 y, u16 w, u16 h) {
    POLY_FT4 *poly;
    RECT r; /* never used */

    windowTexture(0, 0, 0x100, 0x100);
    windowPart(x, y, x + w / 2, y + h, 0x30, 0, 0x30 + w / 2, h);
    windowTexture(0x30, 0, 0x10, 0x10);
    windowTexture(0, 0, 0x100, 0x100);
    windowPart(x + w / 2, y, x + w / 2 + w / 2, y + h, 0x30, 0, 0x30 + w / 2, h);
    windowTexture(0x30, 0, 0x10, 0x10);
    windowTexture(0, 0, 0x100, 0x100);
    windowPart(x, y - 8, x + w / 2, y, 0, 0, w / 2, 8);
    windowTexture(0, 0, 0x10, 8);
    windowTexture(0, 0, 0x100, 0x100);
    windowPart(x + w / 2, y - 8, x + w / 2 + w / 2, y, 0, 0, w / 2, 8);
    windowTexture(0, 0, 0x10, 8);
    windowTexture(0, 0, 0x100, 0x100);
    windowPart(x, y + h, x + w / 2, y + h + 8, 0, 8, w / 2, 0x10);
    windowTexture(0, 8, 0x10, 8);
    windowTexture(0, 0, 0x100, 0x100);
    windowPart(x + w / 2, y + h, x + w / 2 + w / 2, y + h + 8, 0, 8, w / 2, 0x10);
    windowTexture(0, 8, 0x10, 8);
    windowTexture(0, 0, 0x100, 0x100);
    windowPart(x - 8, y, x, y + h, 0x10, 0, 0x18, h);
    windowTexture(0x10, 0, 8, 0x10);
    windowTexture(0, 0, 0x100, 0x100);
    windowPart(x + w, y, x + w + 8, y + h, 0x18, 0, 0x20, h);
    windowTexture(0x18, 0, 8, 0x10);
    windowPart(x - 8, y - 8, x, y, 0x20, 0, 0x28, 8);
    windowPart(x + w, y - 8, x + w + 8, y, 0x28, 0, 0x30, 8);
    windowPart(x - 8, y + h, x, y + h + 8, 0x20, 8, 0x28, 0x10);
    windowPart(x + w, y + h, x + w + 8, y + h + 8, 0x28, 8, 0x30, 0x10);
    windowTexture(0, 0, 0x100, 0x100);
}

/* The windows of the fighters, ... */
void windowsDrawFighters(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gBattle.enemyFirst == 0 && gBattle.menuPage != 2 && gWindowStates[i] == 2) {
            windowDraw(gBattleWindows[i].x, gBattleWindows[i].y, gBattleWindows[i].w, gBattleWindows[i].h);
        }
    }
}

/* ... and the texts with theirs. */
void windowsDrawTexts(void) {
    s32 i;

    textDraw();
    for (i = 3; i < 5; i++) {
        if (gWindowStates[i] == 2) {
            windowDraw(gBattleWindows[i].x, gBattleWindows[i].y, gBattleWindows[i].w, gBattleWindows[i].h);
        }
    }
}

/* Windows open and close. */
void windowsMove(void) {
    s32 i;
    s32 n;
    BattleWindow *window;

    for (i = 0; i < 5; i++) {
        window = &gBattleWindows[i];
        if (gWindowStates[i] == 1) {
            if (window->slow != 0) {
                n = window->speed;
                if (window->done == 0) {
                    while (n != 0) {
                        if (window->closes == 0) {
                            window->fineW += window->stepW;
                            window->fineH += window->stepH;
                        } else {
                            window->fineW -= window->stepW;
                            window->fineH -= window->stepH;
                        }
                        window->nsteps--;
                        n--;
                        if (window->nsteps == 0) {
                            break;
                        }
                    }
                    window->nowW = window->fineW / 4096;
                    window->nowH = window->fineH / 4096;
                    if (window->nsteps == 0) {
                        window->done = 1;
                        if (window->closes == 0) {
                            window->nowW = window->w;
                            window->nowH = window->h;
                            gWindowStates[i] = 2;
                        } else {
                            gWindowStates[i] = 0;
                        }
                    }
                }
                ((void (*)(s32, s32, s32, s32))displayDrawCutFrame)(window->openX + window->w / 2 - window->nowW / 2, window->openY + window->h / 2 - window->nowH / 2, window->nowW - 2, window->nowH - 2); /* FAKE: declared without the real types where it was used */
            } else {
                gWindowStates[i] = 2;
                window->nowW = window->w;
                window->nowH = window->h;
            }
        }
    }
}

/* Begin a frame: the other buffer, empty lists. */
void frameBegin(void) {
    DrawBuffer *v = gDrawBuffer;
    DrawBuffer *b = gDrawBuffers;

    if (v == b)
        b++;
    gDrawBuffer = b;
    ClearOTagR(b->ot, 0x1000);
    ClearOTagR(gDrawBuffer->ot2, 8);
    packetBufferUse(gBattleBuffer = (gBattleBuffer == 0));
    cameraUse(gBattleCameraMatrix);
    gOtFront = gOt = gDrawBuffer->ot;
    dbgSetOt(gDrawBuffer->ot + 2);
    gOtFront = gDrawBuffer->ot2;
    dbgSetOt(gDrawBuffer->ot2 + 2);
    frameUpdate();
    readButtons();
}

/* End it: wait, show the last one, draw this one. */
void frameEnd(void) {
    s32 line = VSync(1);
    s32 b;

    DrawSync(0);
    gBackgroundReady = 1;
    gUnused92E1 = 0;
    gShownArea = gDrawBuffer->disp.disp;
    b = VSync(1);
    gCpuLines = line;
    gGpuLines = b;
    ((void (*)(s32))battleVSync)(0);
    PutDispEnv(&gDrawBuffer->disp);
    PutDrawEnv(&gDrawBuffer->draw);
    gDrawnArea = gDrawBuffer->draw.clip;
    DrawOTag(&gDrawBuffer->ot[0xFFF]);
    DrawOTag(&gDrawBuffer->ot2[7]);
}

/* After the battle: stop everything and load the files for the result. */
void battleEnd(void) {
    s32 n, loadNumber;

    gHudBoxes[0].on = gHudBoxes[1].on = gHudBoxes[2].on = 0;
    gWindowStates[0] = gWindowStates[1] = gWindowStates[2] = gWindowStates[3] = gWindowStates[4] = 0;
    gBattle.running = 0;
    n = 14;
    do {
        n--;
        frameBegin();
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        frameEnd();
    } while (n != 0);
    VSync(0);
    vblankCallRemove(gBattleVblankCall1);
    vblankCallRemove(gBattleVblankCall2);
    vblankCallRemove(gBattleVblankCall3);
    n = 14;
    do {
        n--;
        frameBegin();
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        frameEnd();
    } while (n != 0);
    bgDecoreOn();
    if (gBattleTestQuiet == 0) {
        timelineStartByName(0x306F7462);
    }
    if (gBattleResult == 0 && gEncounter != 0x1D7 && gEncounter != 0x1D8 && gEncounter != 0x1DD) {
        songChangeVictory(gFormationStar & 0x80);
        while (songChangeVictoryStep() == 0) {
            frameBegin();
            SetRotMatrix(gCameraMatrix);
            SetTransMatrix(gCameraMatrix);
            frameEnd();
        }
    }
    fileSetDirectory(8);
    memAllocAt(fileSize(7), (void *)0x801EA000);
    gFileLoads[0].file = 7;
    gFileLoads[0].dst = (void *)0x801EA000;
    loadNumber = 1;
    if ((gPartyKind & 2) && gBattleResult == 2) {
        gPartyKind &= 0xFD;
    }
    if ((gPartyKind & 3) == 0) {
        gResultTablesFile = memAlloc(fileSize(8), 0, 3);
        gFileLoads[loadNumber].file = 8;
        gFileLoads[loadNumber].dst = gResultTablesFile;
        gResultPicturesFile = (s32)memAlloc(fileSize(9), 1, 3);
        gFileLoads[loadNumber + 1].file = 9;
        gFileLoads[loadNumber + 1].dst = (void *)gResultPicturesFile;
        loadNumber += 2;
    }
    gFileLoads[loadNumber].file = 0;
    gFileLoads[loadNumber].dst = (void *)0;
    fileListLoad(gFileLoads, 0x80);
}

/* Is the battle over? 0: yes, gBattleResult says how. */
s32 battleGoesOn(void) {
    s32 r, i;
    u8 enemiesGone, partyIsDown;

    r = 1;
    if (gBattle.orderRuns != 0) {
        return gBattle.orderRuns;
    }
    if (gMayEnd == 0) {
        return 1;
    }
    if (gBattle.idle != 0 && gAttackScripts == 0) {
        partyIsDown = 1;
        enemiesGone = 1;
        for (i = 0; i < 3; i++) {
            if (hasFighterBit(gTakingPart, i) != 0 && (gFighters[i].s.status & (STATUS_FROZEN | STATUS_DOWN)) == 0) {
                partyIsDown = 0;
            }
        }
        for (i = 3; i < 9; i++) {
            if (hasFighterBit(gTakingPart, i) != 0) {
                if (gFighters[i].s.staysWhenDown != 0) {
                    enemiesGone = 0;
                } else if (gFighters[i].s.hidden == 0) {
                    enemiesGone = 0;
                }
            }
        }
        if ((s8)gBattleResult >= 0) {
            if (partyIsDown != 0) {
                if (gDefendStarts != 0) {
                    gDefendStarts = 0;
                    gEndFrames = 0xF0;
                    gMessage = &gMessages[gMessageNext & 0xF];
                    if (gBattleParty[1] != 0xFF) {
                        gMessage->text = 7;
                    } else {
                        gMessage->text = 8;
                    }
                    if (gPartyKind & 1) {
                        gMessage->who = gMonsterParty[0] + 0x40;
                    } else {
                        gMessage->who = gBattleParty[0];
                    }
                    gMessage->stage = 1;
                    gMessageNext++;
                } else if (gEndFrames == 0) {
                    r = 0;
                    gBattleResult = 1;
                } else if (gEndFrames == 0x3C) {
                    if (gMessageNext != gMessageShown) {
                        gMessages[gMessageShown & 0xF].ready = 1;
                    }
                }
            } else if (enemiesGone != 0) {
                gBattleResult = 0;
                r = 0;
            } else if (gBattle.runsAway != 0) {
                if (gElementField.endWait == 0) {
                    gBattleResult = 2;
                    r = 0;
                } else if (gElementField.endWait == 0x28) {
                    if (gMessageNext != gMessageShown) {
                        gMessages[gMessageShown & 0xF].ready = 1;
                    }
                }
            }
        } else {
            gBattleResult += 0x80;
            r = 0;
        }
    }
    return r;
}

/* The battle, from the first frame to the last. */
void battleMain(void) {
    u8 starting = 1;

    ((void (*)(s32))toolsNotify)(3);
    gFlashEndsNext = 1;
    vblankCallAdd(gBattleVblankCall1);
    actionSetEndFunc(actionOverAll);
    vblankCallAdd(gBattleVblankCall2);
    vblankCallAdd(gBattleVblankCall3);
    gDisplayOn = 1;
    gBattle.menuMember = 0;
    gEndFrames = 0;
    do {
        if (starting && cameraScriptRunning(0) == 0 && timelineIsRunning(0) == 0) {
            starting = battleBegin();
        }
        frameBegin();
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        SetStack(0x1F8003FC);
        drawPanels();
        if (gDevMachine != 0) {
            func_803412F0();
        }
        ResetStack();
        if (gElementField.endWait == 0 && gEndFrames == 0) {
            aiRunScripts();
            ordersRun();
            menuParty();
            fighterLoad();
        }
        messageLoad();
        textToVram();
        messageOpen();
        if (gElementField.endWait == 0) {
            if (gEndFrames == 0) {
                if (gBattle.running != 0) {
                    menuCamera();
                }
            } else {
                gEndFrames--;
            }
        } else {
            gElementField.endWait--;
        }
        frameEnd();
    } while ((u8)battleGoesOn() != 0);
    keepStolen();
    targetFadeNobody();
    battleEnd();
    while (filesLoading() != 0) {
        frameBegin();
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        frameEnd();
    }
}
