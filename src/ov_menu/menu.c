#include "menu.h"
#include "ov_menu/menu_parts.h"

/* The menu: main loops and the start screen. */

extern s32 gMenuUnused317C; /* only cleared */

/* Set the menu up: screen, fonts, window parts, then the page that was asked for. */
void menuMain(s32 mode) {
    Resource *res;
    s32 i;
    DrawBuffer *buffer;

    gDepthShift = 1;
    if (gSave.story[0xB8]) {
        gRealPortrait0 = gSave.chars[gSave.party[0]].portrait;
        gSave.chars[gSave.party[0]].portrait = gSave.story[0xB8];
        gRealPortrait1 = gSave.chars[gSave.party[1]].portrait;
        gSave.chars[gSave.party[1]].portrait = gSave.story[0xB9];
        gRealPortrait2 = gSave.chars[gSave.party[2]].portrait;
        gSave.chars[gSave.party[2]].portrait = gSave.story[0xBA];
    }
    if (mode == 3) {
        gMenuKind = 1;
    }
    if (mode == 0x30) {
        gMenuKind = 2;
    }
    if (mode == 4) {
        gMenuKind = 3;
    }
    gPauseAllowed = 0;
    SetDefDrawEnv(&gDrawBuffers[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&gDrawBuffers[0].disp, 0, 0, 0x200, 0x1C0);
    buffer = &gDrawBuffers[1];
    SetDefDrawEnv(&buffer->draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&gDrawBuffers[1].disp, 0, 0, 0x200, 0x1C0);
    gDrawBuffers[1].disp.screen.w = gDrawBuffers[0].disp.screen.w = 0x100;
    gDrawBuffers[1].disp.screen.h = gDrawBuffers[0].disp.screen.h = 0xD8;
    gDrawBuffers[1].disp.screen.y = gDrawBuffers[0].disp.screen.y = 0xA;
    gDrawBuffers[1].disp.screen.x = gDrawBuffers[0].disp.screen.x = 0;
    SetGeomOffset(0x140, 0xF0);
    SetGeomScreen(0x200);
    gDrawBuffers[0].draw.isbg = gDrawBuffers[1].draw.isbg = 0;
    gDrawBuffers[0].draw.dfe = gDrawBuffers[1].draw.dfe = 0;
    gDrawBuffers[0].draw.r0 = 0x48;
    gDrawBuffers[0].draw.g0 = 0x40;
    gDrawBuffers[0].draw.b0 = 0x38;
    buffer->draw.r0 = 0x48;
    buffer->draw.g0 = 0x40;
    buffer->draw.b0 = 0x38;
    packetBuffersMake(0x9C40, 1);
    res = 0;
    while ((res = resourceFindNext(res, 14, 0x6F636564))) { /* "deco" */
        gMenuOrnament = resourceData(res);
    }
    while ((res = resourceFindNext(res, 14, 0x31636564))) { /* "dec1" */
        gMenuOrnament1 = resourceData(res);
    }
    while ((res = resourceFindNext(res, 14, 0x69726168))) { /* "hari" */
        gMenuNeedle = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6E69616D))) { /* "main" */
        gMenuWindowParts[0] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x65657267))) { /* "gree" */
        gMenuWindowParts[1] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x74696877))) { /* "whit" */
        gMenuWindowParts[2] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6F72756B))) { /* "kuro" */
        gMenuWindowParts[3] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x646572))) { /* "red" */
        gMenuWindowParts[4] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6C6C6579))) { /* "yell" */
        gMenuWindowParts[5] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x65756C62))) { /* "blue" */
        gMenuWindowParts[6] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x656A696E))) { /* "nije" */
        gMenuWindowParts[8] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6C6C6F72))) { /* "roll" */
        gMenuWindowParts[7] = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6E6F6369))) { /* "icon" */
        gMenuIcons = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x696A7573))) { /* "suji" */
        gMenuDigits = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6F667375))) { /* "usfo" */
        gMenuFont = resourceData(res);
    }
    gMenuExtraLetters = resourceData(resourceFind(7, 0x6A696167));     /* "gaij" */
    gStoryNames = resourceData(resourceFind(7, 0x6C627473));     /* "stbl" */
    gMenuTexts = resourceData(resourceFind(7, 0x7373656D));     /* "mess" */
    switch (mode) {
    case 4:
        menuSavePoint();
        break;
    case 3:
    case 0x30:
        startScreen();
        break;
    default:
        gPartyCount = 0;
        for (i = 0; i < 3; i++) {
            if (gSave.party[i] < 0x2C) {
                gPartyCount++;
            }
        }
        menuPortraitsLoad();
        menuLoop();
        break;
    }
    menuEmpty();
    gDepthShift = 2;
    gPauseAllowed = 1;
    if (gMenuGameLoaded == 0 && gSave.story[0xB8]) {
        gSave.chars[gSave.party[0]].portrait = gRealPortrait0;
        gSave.chars[gSave.party[1]].portrait = gRealPortrait1;
        gSave.chars[gSave.party[2]].portrait = gRealPortrait2;
    }
}

/* Show the picture that is ready; run at each VSync. */
void menuShowPicture(void) {
    s32 oldField;

    if (gMenuUploading != 0) {
        gMenuPictureReady = 0;
        return;
    }
    if (DrawSync(1) != 0) {
        return;
    }
    do {
        oldField = GetODE();
    } while (gMenuPictureField == oldField);
    gMenuPictureField = oldField;
    PutDispEnv(&gMenuBuffer->disp);
    PutDrawEnv(&gMenuBuffer->draw);
    if (gMenuPictureReady != 0) {
        DrawOTag(&gMenuBuffer->ot[0x1FF]);
        gMenuDrawStart = VSync(1);
        gMenuPictureReady = 0;
    } else {
        DrawOTag(gMenuBuffer == &gDrawBuffers[0] ? &gDrawBuffers[1].ot[0x1FF] : &gDrawBuffers[0].ot[0x1FF]);
        gMenuDrawStart = VSync(1);
    }
}

/* Call menuShowPicture at each VSync. */
void menuPictureOn(void) {
    gMenuVblankCall[0] = (s32)menuShowPicture;
    VSync(0);
    gMenuPictureField = GetODE() == 0;
    vblankCallAdd(gMenuVblankCall);
}

/* Stop calling menuShowPicture. */
void menuPictureOff(void) {
    VSync(0);
    vblankCallRemove(gMenuVblankCall);
}

/* Measure how long a frame took. */
void menuDrawDone(void) {
    gMenuDrawTime = VSync(1) - gMenuDrawStart;
}

/* The menu itself: runs one page after another until one returns -1. */
void menuLoop(void) {
    s32 n = 0;
    s32 unused[2]; /* FAKE: unused stack slot */
    MATRIX matrix = gMenuNoTurn;
    RECT r;
    s32 i;
    s32 mode = 0;
    s32 k;

    if (gSaveSettings & 1) {
        gMenu.item = gMenuItemLast;
    } else {
        gMenu.item = 0;
    }
    menuSetLine(gMenu.item);
    menuLoadPalette();
    mainPageInit();
    ClearOTagR(gDrawBuffers[0].ot, 0x1008);
    ClearOTagR(gDrawBuffers[1].ot, 0x1008);
    gMenuBuffer = &gDrawBuffers[0];
    DrawSync(0);
    VSync(0);
    while (1) {
        i = n & 1;
        gMenuBuffer = &gDrawBuffers[i];
        ClearOTagR(gMenuBuffer->ot, 0x200);
        packetBufferUse(i);
        gOt = gMenuBuffer->ot;
        gOtFront = gMenuBuffer->ot;
        dbgSetOt(gMenuBuffer->ot + 2);
        cameraUse(&matrix);
        frameUpdate();
        if (gMenuButtonsOn == 0) {
            PAD.held = 0;
            PAD.repeat = 0;
            PAD.pressed = 0;
        }
        if (gMenuLeavesPage == 0) {
            if (mode != 6) {
                menuDrawBackground(gOt + 0x1FF);
                menuDrawModel(0x48, 0x187, 0x1000, gMenuOrnament, gOt + 9);
                menuDrawModel(0xD9, -0x10, 0xCCC, gMenuOrnament1, gOt + 9);
            } else {
                menuDrawBackgroundWide(gOt + 0x1FF);
            }
            k = gPageRunners[mode](i);
            if (k == -1) {
                break;
            }
            if (gMenuLeavesPage == 0) {
                if (k > 0) {
                    menuPortraitRestore();
                    mode = k - 1;
                    gMenuUploading = 1;
                    gPageInits[mode]();
                    gMenuUploading = 0;
                }
            } else {
                gMenuBlackFrames = 0x1E;
            }
        } else if (gMenuBlackFrames == 0) {
            if (mode == 6) {
                SetDispMask(0);
                cardPageRestoreVram();
                {
                    DrawBuffer *buffer;

                    gDrawBuffers[0].draw.clip.x = 0;
                    gDrawBuffers[0].draw.clip.y = 0;
                    gDrawBuffers[0].draw.clip.w = 0x200;
                    gDrawBuffers[0].draw.clip.h = 0x1C0;
                    buffer = &gDrawBuffers[1];
                    buffer->draw.clip.x = 0;
                    buffer->draw.clip.y = 0;
                    buffer->draw.clip.w = 0x200;
                    buffer->draw.clip.h = 0x1C0;
                }
                r.x = 0x280;
                r.y = 0;
                r.w = 0x40;
                r.h = 0x100;
                MoveImage2(&r, 0x200, 0);
                DrawSync(0);
                gLetterClutOffset = 0;
                menuPortraitsLoad();
            } else if (mode == 2) {
                SetDispMask(0);
                itemRestoreVram();
            }
            mode = k - 1;
            gMenuLeavesPage = 0;
            menuPortraitRestore();
            gMenuUploading = 1;
            gPageInits[mode]();
            gMenuUploading = 0;
        } else if (gMenuLeavesPage < 0x1C) {
            if (mode != 6) {
                {
                    DrawBuffer *buffer;

                    gDrawBuffers[0].draw.clip.x = 0;
                    gDrawBuffers[0].draw.clip.y = 0;
                    gDrawBuffers[0].draw.clip.w = 0x200;
                    gDrawBuffers[0].draw.clip.h = 0x1C0;
                    buffer = &gDrawBuffers[1];
                    buffer->draw.clip.x = 0;
                    buffer->draw.clip.y = 0;
                    buffer->draw.clip.w = 0x200;
                    buffer->draw.clip.h = 0x1C0;
                }
            }
            menuDarken(0x10, gOt);
            gMenuBlackFrames--;
        }
        if (gMenuLeavesPage == 0 || gMenuBlackFrames < 0x1C) {
            menuPortraitsLoaded();
        }
        dbgTextReset();
        if (mode != 1 || gMenuLeavesPage != 0) {
            VSync(0);
            DrawSync(0);
            PutDispEnv(&gMenuBuffer->disp);
            PutDrawEnv(&gMenuBuffer->draw);
            DrawOTag(&gMenuBuffer->ot[0x1FF]);
        } else {
            gMenuPictureReady = mode;
            while (gMenuPictureReady != 0) {
            }
            VSync(1);
        }
        n++;
    }
    filesWait(0);
    if (gPortraitFile != 0) {
        memFree(gPortraitFile);
    }
    DrawSync(0);
    ResetGraph(1);
    packetBuffersFree();
    gMenuItemLast = gMenu.item;
}

/* Nothing; called when the menu has been left. */
void menuEmpty(void) {
}

/* Draw the picture of the start screen, 640 x 448 in ten pieces. */
void startDrawPicture(void) {
    s32 i, j;
    SPRT *sprite;
    DR_TPAGE *t;

    for (j = 0; j < 2; j++) {
        for (i = 0; i < 5; i++) {
            sprite = (SPRT *)gPacket;
            gPacket = (u8 *)(sprite + 1);
            if (j <= 0) {
                sprite->x0 = i << 7;
                sprite->y0 = 0;
                sprite->w = 0x80;
                sprite->h = 0x100;
                sprite->clut = GetClut(0x280, 0x1FE);
            } else {
                sprite->x0 = i << 7;
                sprite->y0 = 0x100;
                sprite->w = 0x80;
                sprite->h = 0xC0;
                sprite->clut = GetClut(0x280, 0x1FF);
            }
            setlen(sprite, 4);
            sprite->u0 = 0;
            sprite->v0 = 0;
            setRGB0(sprite, 0x80, 0x80, 0x80);
            sprite->code = 0x64;
            AddPrim(gOt + 10, sprite);
            t = (DR_TPAGE *)gPacket;
            gPacket = (u8 *)(t + 1);
            setlen(t, 1);
            t->code[0] = 0xE1000000 | getTPage(1, 0, (i << 6) + 0x280, j << 8);
            AddPrim(gOt + 10, t);
        }
    }
}

/* Draw line n of the start screen's texts. */
void startDrawText(s32 x, s32 y, s32 n) {
    SPRT *sprite;
    DR_TPAGE *t;
    s32 lowerPage = 0;

    if (n >= 8) {
        lowerPage = 1;
        n -= 8;
    }
    sprite = (SPRT *)gPacket;
    gPacket = (u8 *)(sprite + 1);
    sprite->w = 0x100;
    sprite->h = 0x20;
    sprite->x0 = x;
    sprite->y0 = y;
    sprite->u0 = 0;
    sprite->v0 = n << 5;
    sprite->clut = GetClut(0, 0x1F8);
    setRGB0(sprite, 0x80, 0x80, 0x80);
    setlen(sprite, 4);
    sprite->code = 0x64;
    AddPrim(gOt + 9, sprite);
    t = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(t + 1);
    setlen(t, 1);
    t->code[0] = 0xE1000000 | 0x200 | (getTPage(0, 0, 0x3C0, lowerPage << 8) & 0x9FF);
    AddPrim(gOt + 9, t);
}

/* Draw two choices; the chosen one has its own picture. */
void startDrawChoices(s32 sel, s32 group) {
    s32 i;
    s32 v;

    for (i = 0; i < 2; i++) {
        if (i == sel) {
            v = i * 2 + 1;
        } else {
            v = i * 2;
        }
        startDrawText(0, i * 0x20 + 0x10E, v + group * 4);
    }
}

/* Draw "Vibration Function", On and Off. */
void startDrawVibration(s32 sel, s32 unused) {
    startDrawText(0x13A, 0xC8, 8);
    startDrawText(0x23A, 0xC8, 9);
    startDrawChoices(sel, 1);
}

/* Upload a TIM. */
void startLoadTim(s32 *tim) {
    u8 unused[8]; /* FAKE: unused stack slot */
    u8 *block = (u8 *)(tim + 2);

    if (tim[1] & 8) {
        block += tim[2];
        LoadImage((RECT *)(tim + 3), tim + 5);
        DrawSync(0);
    }
    tim = (s32 *)block;
    LoadImage((RECT *)(tim + 1), tim + 3);
    DrawSync(0);
}

/* Load the pictures of the start screen; New Game+ and Continue+ have their own texts. */
void startLoadPictures(void) {
    void *pictures;

    fileSetDirectory(9);
    pictures = memAlloc(fileSize(0xB9), 0, 6);
    fileLoad(0xB9, pictures, 0);
    filesWait(0);
    startLoadTim(pictures);
    memFree(pictures);
    pictures = memAlloc(fileSize(0xBA), 0, 6);
    fileLoad(0xBA, pictures, 0);
    filesWait(0);
    startLoadTim(pictures);
    memFree(pictures);
    if (gMenuKind == 2) {
        pictures = memAlloc(fileSize(0xC4), 0, 6);
        fileLoad(0xC4, pictures, 0);
    } else {
        pictures = memAlloc(fileSize(0xBB), 0, 6);
        fileLoad(0xBB, pictures, 0);
    }
    filesWait(0);
    startLoadTim(pictures);
    memFree(pictures);
    DrawSync(0);
}

/* The start screen: New Game or Continue, then "Vibration Function" On or Off. The question is
 * left out if the controller is ready and has motors, which looks the wrong way round. */
void startScreen(void) {
    s32 n = 0;
    s32 mode = 0;
    s32 sel = 0;
    s32 framesLeft = 0;
    s32 lock = 0;
    s32 unused[2]; /* FAKE: unused stack slot */
    void *call[2]; /* set but not used */
    MATRIX matrix = gMenuNoTurn;
    s32 del = 0;
    s32 continueChosen = 0;
    void *oldFile;
    void *pictures;
    s32 i, k;
    DrawBuffer *b;

    gCardBlockLast = 0;
    settingsReset();
    settingsUse(0);
    DrawSync(0);
    b = gDrawBuffers;
    SetDefDrawEnv(&b[0].draw, 0, 0, 0x280, 0x1C0);
    SetDefDispEnv(&b[0].disp, 0, 0, 0x280, 0x1C0);
    SetDefDrawEnv(&b[1].draw, 0, 0, 0x280, 0x1C0);
    SetDefDispEnv(&b[1].disp, 0, 0, 0x280, 0x1C0);
    b[1].disp.screen.h = b[0].disp.screen.h = 0xD8;
    b[1].disp.screen.y = b[0].disp.screen.y = 0xA;
    call[0] = menuShowPicture;
    gMenuUnused317C = 0;
    menuLoadPalette();
    ClearOTagR(b[0].ot, 0x1008);
    ClearOTagR(b[1].ot, 0x1008);
    gMenuBuffer = &b[0];
    startLoadPictures();
    gMenu.page = 0;
    DrawSync(0);
    VSync(0);
    while (1) {
        if (n >= 3) {
            SetDispMask(1);
        }
        i = n & 1;
        gMenuBuffer = &gDrawBuffers[i];
        ClearOTagR(gMenuBuffer->ot, 0x100);
        packetBufferUse(i);
        gOt = gMenuBuffer->ot;
        gOtFront = gMenuBuffer->ot;
        dbgSetOt(gMenuBuffer->ot + 2);
        cameraUse(&matrix);
        frameUpdate();
        if (gMenuButtonsOn == 0) {
            PAD.held = 0;
            PAD.repeat = 0;
            PAD.pressed = 0;
        }
        if (lock != 0) {
            lock--;
        }
        if (mode == 1) {
            k = cardPage(i);
            if (k != 0) {
                if (k == -1) {
                    fileClose(oldFile);
                    memFree(oldFile);
                    break;
                }
                if (k == mode) {
                    fileClose(oldFile);
                    memFree(oldFile);
                    mode = 2;
                    framesLeft = 4;
                    {
                        DrawBuffer *buffer;

                        gDrawBuffers[0].draw.clip.x = 0;
                        gDrawBuffers[0].draw.clip.y = 0;
                        gDrawBuffers[0].draw.clip.w = 0;
                        gDrawBuffers[0].draw.clip.h = 0;
                        buffer = &gDrawBuffers[1];
                        buffer->draw.clip.x = 0;
                        buffer->draw.clip.y = 0;
                        buffer->draw.clip.w = 0;
                        buffer->draw.clip.h = 0;
                    }
                }
            }
        } else if (mode == 0) {
            if (framesLeft != 0) {
                framesLeft--;
            }
            if (continueChosen == 0) {
                startDrawPicture();
                if (gMenu.page == 0) {
                    startDrawChoices(sel, 0);
                    if ((PAD.repeat & PAD_UP) && n >= 3) {
                        sel--;
                        if (sel < 0) {
                            sel = 1;
                        }
                        menuPlaySound(1);
                        lock = 4;
                    }
                    if ((PAD.repeat & PAD_DOWN) && n >= 3) {
                        sel++;
                        if (sel >= 2) {
                            sel = 0;
                        }
                        menuPlaySound(1);
                        lock = 4;
                    }
                    if ((PAD.pressed & PAD_OK) && framesLeft == 0 && n >= 3 && lock == 0) {
                        lock = 4;
                        menuPlaySound(8);
                        if (sel == 1) {
                            continueChosen = 1;
                            del = 3;
                        } else {
                            gMenu.page = 1;
                            sel = 0;
                            if (PadGetState(0) == 6 && PadInfoAct(0, -1, 1) != 0) {
                                if (gMenuKind == 1) {
                                    startModeSet(0);
                                } else {
                                    startModeSet(2);
                                }
                                break;
                            }
                        }
                    }
                } else {
                    startDrawVibration(sel, 0);
                    if ((PAD.repeat & PAD_UP) && n >= 3) {
                        sel--;
                        if (sel < 0) {
                            sel = 1;
                        }
                        menuPlaySound(1);
                    }
                    if ((PAD.repeat & PAD_DOWN) && n >= 3) {
                        sel++;
                        if (sel >= 2) {
                            sel = 0;
                        }
                        menuPlaySound(1);
                    }
                    if ((PAD.pressed & PAD_OK) && n >= 3 && lock == 0) {
                        menuPlaySound(8);
                        if (sel == 0) {
                            controllerSetVibration(1);
                        } else {
                            controllerSetVibration(0);
                        }
                        if (gMenuKind == 1) {
                            startModeSet(0);
                        } else {
                            startModeSet(2);
                        }
                        break;
                    }
                    if ((PAD.pressed & PAD_CANCEL) && n >= 3) {
                        menuPlaySound(6);
                        gMenu.page = 0;
                        sel = 0;
                    }
                }
            }
        } else if (mode == 2) {
            if (framesLeft == 0) {
                startLoadPictures();
                mode = 0;
                framesLeft = 2;
                gMenu.page = 0;
                {
                    DrawBuffer *buffer;

                    gDrawBuffers[0].draw.clip.x = 0;
                    gDrawBuffers[0].draw.clip.y = 0;
                    gDrawBuffers[0].draw.clip.w = 0x280;
                    gDrawBuffers[0].draw.clip.h = 0x1C0;
                    buffer = &gDrawBuffers[1];
                    buffer->draw.clip.x = 0;
                    buffer->draw.clip.y = 0;
                    buffer->draw.clip.w = 0x280;
                    buffer->draw.clip.h = 0x1C0;
                }
            } else {
                framesLeft--;
            }
        }
        if (continueChosen != 0) {
            if (del == 0) {
                fileSetDirectory(9);
                pictures = memAlloc(fileSize(0xC5), 0, 6);
                fileLoad(0xC5, pictures, 0);
                filesWait(0);
                fileOpen(pictures);
                fileUseAll(pictures);
                fileClose(pictures);
                memFree(pictures);
                oldFile = memAlloc(fileSize(0xBC), 0, 6);
                fileLoad(0xBC, oldFile, 0);
                filesWait(0);
                fileOpen(oldFile);
                fileUseAll(oldFile);
                menuLoadPalette();
                cardPageInit();
                mode = 1;
                continueChosen = 0;
            } else {
                del--;
            }
        }
        dbgTextReset();
        n++;
        DrawSync(0);
        VSync(0);
        PutDispEnv(&gMenuBuffer->disp);
        PutDrawEnv(&gMenuBuffer->draw);
        DrawOTag(&gMenuBuffer->ot[0x1FF]);
    }
    while (soundIsPlaying(0x40) != 0) {
    }
    cardStop();
    filesWait(0);
    DrawSync(0);
    ResetGraph(1);
    packetBuffersFree();
    DrawSync(0);
}

/* A place to save: only the memory card screen. */
void menuSavePoint(void) {
    s32 n = 0;
    s32 unused[2]; /* FAKE: unused stack slot */
    MATRIX matrix = gMenuNoTurn;
    void *call[2]; /* set but not used */
    s32 i;

    call[0] = menuShowPicture;
    if (gSaveSettings & 1) {
        gMenu.item = gMenuItemLast;
    } else {
        gMenu.item = 0;
    }
    menuSetLine(gMenu.item);
    menuLoadPalette();
    SetDefDrawEnv(&gDrawBuffers[0].draw, 0, 0, 0x280, 0x1C0);
    SetDefDispEnv(&gDrawBuffers[0].disp, 0, 0, 0x280, 0x1C0);
    SetDefDrawEnv(&gDrawBuffers[1].draw, 0, 0, 0x280, 0x1C0);
    SetDefDispEnv(&gDrawBuffers[1].disp, 0, 0, 0x280, 0x1C0);
    gDrawBuffers[1].disp.screen.w = gDrawBuffers[0].disp.screen.w = 0x100;
    gDrawBuffers[1].disp.screen.h = gDrawBuffers[0].disp.screen.h = 0xD8;
    gDrawBuffers[1].disp.screen.y = gDrawBuffers[0].disp.screen.y = 0xA;
    gDrawBuffers[1].disp.screen.x = gDrawBuffers[0].disp.screen.x = 0;
    cardPageInit();
    ClearOTagR(gDrawBuffers[0].ot, 0x1008);
    ClearOTagR(gDrawBuffers[1].ot, 0x1008);
    gMenuBuffer = &gDrawBuffers[0];
    DrawSync(0);
    VSync(0);
    while (1) {
        i = n & 1;
        gMenuBuffer = &gDrawBuffers[i];
        ClearOTagR(gMenuBuffer->ot, 0x200);
        packetBufferUse(i);
        gOt = gMenuBuffer->ot;
        gOtFront = gMenuBuffer->ot;
        dbgSetOt(gMenuBuffer->ot + 2);
        cameraUse(&matrix);
        frameUpdate();
        if (gMenuButtonsOn == 0) {
            PAD.held = 0;
            PAD.repeat = 0;
            PAD.pressed = 0;
        }
        dbgPadDraw(gDrawBuffers[0].draw.clip.x, gDrawBuffers[0].draw.clip.y, gMenuWindowParts[0]);
        menuDrawBackgroundWide(gOt + 0x1FF);
        if (cardPage(i) != 0) {
            break;
        }
        dbgTextReset();
        n++;
        DrawSync(0);
        VSync(0);
        PutDispEnv(&gMenuBuffer->disp);
        PutDrawEnv(&gMenuBuffer->draw);
        DrawOTag(&gMenuBuffer->ot[0x1FF]);
    }
    filesWait(0);
    DrawSync(0);
    ResetGraph(1);
    packetBuffersFree();
    gMenuItemLast = gMenu.item;
}
