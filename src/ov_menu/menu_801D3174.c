#include "menu.h"

/* The menu: main loops, the start screen, texts, and all pages but the memory card's. */

extern const MATRIX gMenuNoTurn;   /* no rotation */
extern s32 gMenuUnused317C; /* only cleared */
extern s32 gPortraitIsKept;            /* a portrait is put aside (menuPortraitKeep) ... */
extern s32 gKeptPortrait;            /* ... and which one */
extern s16 gCursorRed, gCursorRedStep;   /* red of the arrows, and its direction */
extern s16 gCursorLeftRed, gCursorLeftRedStep;
extern s16 gCursorFaintRed, gCursorFaintRedStep;
extern s32 gNeedleAngle;            /* the needle of the side column: angle */
extern s32 gNeedleLine;            /* line it points to */
extern s32 gNeedleSteps;            /* steps done on the way to the next line */
extern s32 gNeedlePage;            /* page */
extern s32 gCardNeedleLine, gCardNeedleAngle, gCardNeedleSteps, gCardNeedlePage;   /* the same for cardDrawColumn */
extern u8 gMenuSjisCodes[];           /* Shift-JIS for each letter of the game */
extern const RECT gElementTextureArea, gElementVramArea;
extern const u8 gLynxName[], gFormat2[], gLevelText[], gFormat1[], gRightStickText[], gLeftStickText[];
extern u8 gElemRemoveTexts[][0x14], gElemFillTexts[][0x14];

#define SLOT(x) __asm__("" : "=m"(x))   /* FAKE: x gets a place in the stack */

typedef struct { s32 w[8]; } Table8;
typedef struct { s32 prims, verts, normals, count, corners; s32 data[1]; } VertGroup;
extern const Table8 gSettingBits, gButtonTextIds;

/* Set the menu up: screen, fonts, window parts, then the page that was asked for. */
void menuMain(s32 mode) {
    Resource *s;
    s32 i;
    DrawBuffer *d;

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
    d = &gDrawBuffers[1];
    SetDefDrawEnv(&d->draw, 0, 0, 0x200, 0x1C0);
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
    d->draw.r0 = 0x48;
    d->draw.g0 = 0x40;
    d->draw.b0 = 0x38;
    packetBuffersMake(0x9C40, 1);
    s = 0;
    while ((s = resourceFindNext(s, 14, 0x6F636564))) { /* "deco" */
        gMenuOrnament = resourceData(s);
    }
    while ((s = resourceFindNext(s, 14, 0x31636564))) { /* "dec1" */
        gMenuOrnament1 = resourceData(s);
    }
    while ((s = resourceFindNext(s, 14, 0x69726168))) { /* "hari" */
        gMenuNeedle = resourceData(s);
    }
    while ((s = resourceFindNext(s, 3, 0x6E69616D))) { /* "main" */
        gMenuWindowParts[0] = resourceData(s);
    }
    while ((s = resourceFindNext(s, 3, 0x65657267))) { /* "gree" */
        gMenuWindowParts[1] = resourceData(s);
    }
    while ((s = resourceFindNext(s, 3, 0x74696877))) { /* "whit" */
        gMenuWindowParts[2] = resourceData(s);
    }
    while ((s = resourceFindNext(s, 3, 0x6F72756B))) { /* "kuro" */
        gMenuWindowParts[3] = resourceData(s);
    }
    while ((s = resourceFindNext(s, 3, 0x646572))) { /* "red" */
        gMenuWindowParts[4] = resourceData(s);
    }
    while ((s = resourceFindNext(s, 3, 0x6C6C6579))) { /* "yell" */
        gMenuWindowParts[5] = resourceData(s);
    }
    while ((s = resourceFindNext(s, 3, 0x65756C62))) { /* "blue" */
        gMenuWindowParts[6] = resourceData(s);
    }
    while ((s = resourceFindNext(s, 3, 0x656A696E))) { /* "nije" */
        gMenuWindowParts[8] = resourceData(s);
    }
    while ((s = resourceFindNext(s, 3, 0x6C6C6F72))) { /* "roll" */
        gMenuWindowParts[7] = resourceData(s);
    }
    while ((s = resourceFindNext(s, 3, 0x6E6F6369))) { /* "icon" */
        gMenuIcons = resourceData(s);
    }
    while ((s = resourceFindNext(s, 3, 0x696A7573))) { /* "suji" */
        gMenuDigits = resourceData(s);
    }
    while ((s = resourceFindNext(s, 3, 0x6F667375))) { /* "usfo" */
        gMenuFont = resourceData(s);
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
    s32 o;

    if (gMenuUploading != 0) {
        gMenuPictureReady = 0;
        return;
    }
    if (DrawSync(1) != 0) {
        return;
    }
    do {
        o = GetODE();
    } while (gMenuPictureField == o);
    gMenuPictureField = o;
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
    MATRIX m = gMenuNoTurn;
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
        cameraUse(&m);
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
                    DrawBuffer *q;

                    gDrawBuffers[0].draw.clip.x = 0;
                    gDrawBuffers[0].draw.clip.y = 0;
                    gDrawBuffers[0].draw.clip.w = 0x200;
                    gDrawBuffers[0].draw.clip.h = 0x1C0;
                    q = &gDrawBuffers[1];
                    q->draw.clip.x = 0;
                    q->draw.clip.y = 0;
                    q->draw.clip.w = 0x200;
                    q->draw.clip.h = 0x1C0;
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
                    DrawBuffer *q;

                    gDrawBuffers[0].draw.clip.x = 0;
                    gDrawBuffers[0].draw.clip.y = 0;
                    gDrawBuffers[0].draw.clip.w = 0x200;
                    gDrawBuffers[0].draw.clip.h = 0x1C0;
                    q = &gDrawBuffers[1];
                    q->draw.clip.x = 0;
                    q->draw.clip.y = 0;
                    q->draw.clip.w = 0x200;
                    q->draw.clip.h = 0x1C0;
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
    SPRT *p;
    DR_TPAGE *t;

    for (j = 0; j < 2; j++) {
        for (i = 0; i < 5; i++) {
            p = (SPRT *)gPacket;
            gPacket = (u8 *)(p + 1);
            if (j <= 0) {
                p->x0 = i << 7;
                p->y0 = 0;
                p->w = 0x80;
                p->h = 0x100;
                p->clut = GetClut(0x280, 0x1FE);
            } else {
                p->x0 = i << 7;
                p->y0 = 0x100;
                p->w = 0x80;
                p->h = 0xC0;
                p->clut = GetClut(0x280, 0x1FF);
            }
            setlen(p, 4);
            p->u0 = 0;
            p->v0 = 0;
            setRGB0(p, 0x80, 0x80, 0x80);
            p->code = 0x64;
            AddPrim(gOt + 10, p);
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
    SPRT *p;
    DR_TPAGE *t;
    s32 hi = 0;

    if (n >= 8) {
        hi = 1;
        n -= 8;
    }
    p = (SPRT *)gPacket;
    gPacket = (u8 *)(p + 1);
    p->w = 0x100;
    p->h = 0x20;
    p->x0 = x;
    p->y0 = y;
    p->u0 = 0;
    p->v0 = n << 5;
    p->clut = GetClut(0, 0x1F8);
    setRGB0(p, 0x80, 0x80, 0x80);
    setlen(p, 4);
    p->code = 0x64;
    AddPrim(gOt + 9, p);
    t = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(t + 1);
    setlen(t, 1);
    t->code[0] = 0xE1000000 | 0x200 | (getTPage(0, 0, 0x3C0, hi << 8) & 0x9FF);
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
    u8 *p = (u8 *)(tim + 2);

    if (tim[1] & 8) {
        p += tim[2];
        LoadImage((RECT *)(tim + 3), tim + 5);
        DrawSync(0);
    }
    tim = (s32 *)p;
    LoadImage((RECT *)(tim + 1), tim + 3);
    DrawSync(0);
}

/* Load the pictures of the start screen; New Game+ and Continue+ have their own texts. */
void startLoadPictures(void) {
    void *p;

    fileSetDirectory(9);
    p = memAlloc(fileSize(0xB9), 0, 6);
    fileLoad(0xB9, p, 0);
    filesWait(0);
    startLoadTim(p);
    memFree(p);
    p = memAlloc(fileSize(0xBA), 0, 6);
    fileLoad(0xBA, p, 0);
    filesWait(0);
    startLoadTim(p);
    memFree(p);
    if (gMenuKind == 2) {
        p = memAlloc(fileSize(0xC4), 0, 6);
        fileLoad(0xC4, p, 0);
    } else {
        p = memAlloc(fileSize(0xBB), 0, 6);
        fileLoad(0xBB, p, 0);
    }
    filesWait(0);
    startLoadTim(p);
    memFree(p);
    DrawSync(0);
}

/* The start screen: New Game or Continue, then "Vibration Function" On or Off. The question is
 * left out if the controller is ready and has motors, which looks the wrong way round. */
void startScreen(void) {
    s32 n = 0;
    s32 mode = 0;
    s32 sel = 0;
    s32 wt = 0;
    s32 lock = 0;
    s32 unused[2]; /* FAKE: unused stack slot */
    void *cb[2]; /* set but not used */
    MATRIX m = gMenuNoTurn;
    s32 del = 0;
    s32 go = 0;
    void *f;
    void *p;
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
    cb[0] = menuShowPicture;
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
        cameraUse(&m);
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
                    fileClose(f);
                    memFree(f);
                    break;
                }
                if (k == mode) {
                    fileClose(f);
                    memFree(f);
                    mode = 2;
                    wt = 4;
                    {
                        DrawBuffer *q;

                        gDrawBuffers[0].draw.clip.x = 0;
                        gDrawBuffers[0].draw.clip.y = 0;
                        gDrawBuffers[0].draw.clip.w = 0;
                        gDrawBuffers[0].draw.clip.h = 0;
                        q = &gDrawBuffers[1];
                        q->draw.clip.x = 0;
                        q->draw.clip.y = 0;
                        q->draw.clip.w = 0;
                        q->draw.clip.h = 0;
                    }
                }
            }
        } else if (mode == 0) {
            if (wt != 0) {
                wt--;
            }
            if (go == 0) {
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
                    if ((PAD.pressed & PAD_OK) && wt == 0 && n >= 3 && lock == 0) {
                        lock = 4;
                        menuPlaySound(8);
                        if (sel == 1) {
                            go = 1;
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
            if (wt == 0) {
                startLoadPictures();
                mode = 0;
                wt = 2;
                gMenu.page = 0;
                {
                    DrawBuffer *q;

                    gDrawBuffers[0].draw.clip.x = 0;
                    gDrawBuffers[0].draw.clip.y = 0;
                    gDrawBuffers[0].draw.clip.w = 0x280;
                    gDrawBuffers[0].draw.clip.h = 0x1C0;
                    q = &gDrawBuffers[1];
                    q->draw.clip.x = 0;
                    q->draw.clip.y = 0;
                    q->draw.clip.w = 0x280;
                    q->draw.clip.h = 0x1C0;
                }
            } else {
                wt--;
            }
        }
        if (go != 0) {
            if (del == 0) {
                fileSetDirectory(9);
                p = memAlloc(fileSize(0xC5), 0, 6);
                fileLoad(0xC5, p, 0);
                filesWait(0);
                fileOpen(p);
                fileUseAll(p);
                fileClose(p);
                memFree(p);
                f = memAlloc(fileSize(0xBC), 0, 6);
                fileLoad(0xBC, f, 0);
                filesWait(0);
                fileOpen(f);
                fileUseAll(f);
                menuLoadPalette();
                cardPageInit();
                mode = 1;
                go = 0;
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
    MATRIX m = gMenuNoTurn;
    void *cb[2]; /* set but not used */
    s32 i;

    cb[0] = menuShowPicture;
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
        cameraUse(&m);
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

/* Copies 15 rows of 8 bytes from block `blk` of the buffer at gMenuExtraLetters (+0x40) into a 64-byte
 * stride destination, starting at column `col`. */
void menuExtraLetter(s32 col, u16 *dst, s32 blk) {
    s32 i;
    s32 *d;
    s32 *s;

    s = gMenuExtraLetters;
    d = (s32 *)(dst + col * 4);
    i = 0;
    s += 0x10;
    s = (s32 *)((u8 *)s + (blk << 7));
    do {
        *d++ = *s++;
        i++;
        *d = *s++;
        d += 15;
    } while (i < 15);
}

/* Expand a 16 x 15 1-bit glyph (big-endian rows in `src`) into a 4-bit texture with 64-byte
 * rows at column `col`: first a colour-2 shadow one pixel right and one row down, then the glyph
 * itself in colour 1. */
void menuMakeGlyph(s32 col, u16 *buf, u16 *src) {
    u16 *d;
    u16 *s;
    s32 i;
    s32 j;
    s32 k;

    s = src;
    d = buf + col * 4;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            *d++ = 0;
        }
        d += 28;
    }
    d = buf + col * 4;
    d += 32;
    for (i = 0; i < 15; i++) {
        for (j = 7; j >= 4; j--) {
            k = j + 1;
            *d |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 3; j >= 0; j--) {
            k = j + 1;
            *d |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 15; j >= 12; j--) {
            k = j + 1;
            if (j == 15) {
                k = 0;
            }
            *d |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 11; j >= 8; j--) {
            k = j + 1;
            *d |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        d += 29;
        src++;
    }
    src = s;
    d = buf + col * 4;
    for (i = 0; i < 15; i++) {
        for (j = 7; j >= 4; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 3; j >= 0; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 15; j >= 12; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 11; j >= 8; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d += 29;
        src++;
    }
}

/* Upload a 4-colour CLUT to (0x310, 0xC8) and redraw. */
void menuLoadPalette(void) {
    u16 clut[64];
    RECT r;

    r.x = 0x310;
    r.y = 0xC8;
    r.w = 4;
    r.h = 1;
    clut[0] = 0;
    clut[1] = 0x5694;
    clut[2] = 0x2529;
    clut[3] = 0x5694;
    LoadImage(&r, clut);
    DrawSync(0);
    menuGreyPalette();
}

/* Make a texture of a Shift-JIS text with the BIOS font, at line pos (16 lines in each column);
 * returns the number of letters. */
s32 menuUploadText(u8 *s, s32 pos) {
    RECT r;
    u16 buf[0x200];
    s32 n = 0;
    s32 x, i, g;
    u16 code;

    x = (pos >> 4) * 32;
    pos &= 0xF;
    for (i = 0x1FF; i >= 0; i--) {
        buf[i] = 0;
    }
    while (*s != 0) {
        if ((s8)*s < 0 || *s == ' ' || (*s >= '0' && *s <= '9')) {
            if (*s == ' ') {
                code = 0x4081;
                s++;
            } else if (*s >= '0' && *s <= '9') {
                code = ((*s++ + 0x1F) << 8) | 0x82;
            } else {
                code = s[0] | (s[1] << 8);
                s += 2;
            }
            code = (code >> 8) | ((code & 0xFF) << 8);
            switch (code) {
            case 0x83BF:   /* Greek letters stand for the four extra ones */
            case 0x83C0:
            case 0x83C1:
            case 0x83C2:
                menuExtraLetter((u8)(n & 7), buf, code - 0x83BF);
                break;
            default:
                g = biosFontGet(code);
                menuMakeGlyph((u8)(n & 7), buf, (u16 *)g);
                break;
            }
            n++;
            if (n == 8 || n == 16) {
                r.x = (n - 8) * 4 + (s32)((u32)x + 0x200);
                r.y = pos * 16;
                r.w = 0x20;
                r.h = 0x10;
                LoadImage(&r, buf);
                DrawSync(0);
            }
        } else {
            s++;
        }
    }
    if (n & 7) {
        i = 8;
        if (n > 8) {
            i = 0x10;
        }
        r.x = (i - 8) * 4 + (s32)((u32)x + 0x200);
        r.y = pos * 16;
        r.w = 0x20;
        r.h = 0x10;
        LoadImage(&r, buf);
        DrawSync(0);
    }
    DrawSync(0);
    return n;
}

/* Pixel width of a text string: printable characters (0x21..0xBD) and 0xDB use their glyph's
 * widths plus one; anything else (or a glyph with no data) counts 4. */
s32 menuNameWidth(u8 *s) {
    s32 w;
    u8 c;
    FontLetter *g;

    w = 0;
    c = *s;
    if (c != 0) {
        do {
            if ((u8)(c - 0x21) < 0x9D || c == 0xDB) {
                if (c == 0xDB) {
                    g = (FontLetter *)(gMenuFont->letters[3] + (s32)gMenuFont);
                } else {
                    g = (FontLetter *)(gMenuFont->letters[*s - 0x21] + (s32)gMenuFont);
                }
                if (g->pieces != 0) {
                    w += g->x + g->w + 1;
                } else {
                    w += 4;
                }
            } else {
                w += 4;
            }
            s++;
            c = *s;
        } while (c != 0);
    }
    return w;
}

/* Read the current model's 16-entry CLUT back from VRAM and write a copy one line below it in
 * which every entry past the first two is flattened to grey (10, 10, 10). */
void menuGreyPalette(void) {
    RECT rect;
    u16 clut;
    u16 *src;
    u16 *dst;
    u16 *s;
    u16 *d;
    s32 i;
    s32 r;
    s32 g;
    s32 b;

    clut = ((FontLetter *)(gMenuFont->letters[0] + (u32)gMenuFont))->clut;
    rect.x = (clut & 0x3F) * 16;
    rect.y = clut >> 6;
    src = memAlloc(0x20, 1, 6);
    dst = memAlloc(0x20, 1, 6);
    rect.w = 16;
    rect.h = 1;
    StoreImage(&rect, src);
    DrawSync(0);
    i = 0;
    d = dst;
    s = src;
    for (; i < 16; i++) {
        b = (*s >> 10) & 0x1F;
        g = (*s >> 5) & 0x1F;
        r = *s & 0x1F;
        if (i >= 2) {
            b = 10;
            g = 10;
            r = 10;
        }
        *d = (b << 10) | (g << 5) | r;
        d++;
        s++;
    }
    rect.y++;
    LoadImage(&rect, dst);
    DrawSync(0);
    memFree(src);
    memFree(dst);
}

/* Draw a letter of the font, with the palette cy lines below its own. */
void menuDrawLetter(s32 x, s32 y, FontLetter *g, void *ot, s32 cy, s32 col) {
    u32 cl = g->clut;
    POLY_FT4 *p = (POLY_FT4 *)gPacket;
    s32 t, h;

    gPacket = (u8 *)(p + 1);
    p->x0 = g->x + x;
    p->y0 = g->y + y;
    p->x1 = g->x + x + g->w;
    p->y1 = g->y + y;
    p->x2 = g->x + x;
    p->y2 = g->y + y + g->h;
    p->x3 = g->x + x + g->w;
    p->y3 = g->y + y + g->h;
    setUVWH(p, g->u, g->v, g->w, g->h);
    *(s32 *)&p->r0 = col;
    t = gLetterClutOffset;
    setPolyFT4(p);
    h = ((s32)((cl & 0x3F) << 4) + t) >> 4 & 0x3F;
    p->clut = (((cl >> 6) + cy) << 6) | h;
    p->tpage = ((t + 0x200) & 0x3FF) >> 6;
    AddPrim(ot, p);
}

/* Draw a string with the variable-width font; returns its width. */
s32 menuDrawName(u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    FontLetter *g;
    s32 w = 0;
    s32 grey = 0;
    s32 t;

    if (col == 0x404041) {
        col = 0x808080;
        grey = 1;
    }
    *(u8 *)&col = *(u8 *)&col * gMenuBrightness / 128;
    c = (u8 *)&col;
    c[1] = c[1] * gMenuBrightness / 128;
    c[2] = c[2] * gMenuBrightness / 128;
    while (*s != 0) {
        if ((u8)(*s - 0x21) < 0x9D || *s == 0xDB) {
            if (*s == 0xDB) {
                g = (FontLetter *)(gMenuFont->letters[3] + (u32)gMenuFont);
            } else {
                g = (FontLetter *)(gMenuFont->letters[*s - 0x21] + (u32)gMenuFont);
            }
            if (g->pieces != 0) {
                menuDrawLetter(x + w, y, g, gOt + 4, grey, col);
                t = w + 1;
                w = t + (g->x + g->w);
            } else {
                w += 4;
            }
        } else {
            w += 4;
        }
        if (*s >= 0xF1) {
            s++;
        }
        s++;
    }
    return w;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", gMenuNoTurn);

/* Pixel width of a string, stepping over the control characters. */
s32 menuTextWidth(const u8 *str) {
    const u8 *s = str;
    FontLetter *p;
    s32 w = 0;
    s32 g, t;

    while (*s != 0) {
        if (*s == 9) {
            s++;
            w = 0x80;
        } else {
            if (*s != 0xD && *s != 0xA) {
            g = -1;
            if (*s == 0x81 && s[1] == 0x67) {
                g = 0x5E;
                s++;
            } else if (*s == 0x81 && s[1] == 0x68) {
                g = 0x5F;
                s++;
            } else if (*s == 0x81 && s[1] == 0x9B) {
                g = 0xA0;
                s++;
            } else if ((*s == 0x81 && s[1] == 0x7E) || (*s == 0x82 && s[1] == 0x77)) {
                g = 0x96;
                s++;
            } else if ((u8)(*s - 0x30) < 10) {
                g = *s - 0x28;
            } else if ((u8)(*s - 0x41) < 26) {
                g = *s - 0x2F;
            } else if ((u8)(*s - 0x61) < 26) {
                g = *s - 0x35;
            } else {
                switch (*s) {
                case 0x3D:
                    g = 0x46;
                    break;
                case 0x21:
                    g = 0x47;
                    break;
                case 0x22:
                    g = 0x48;
                    break;
                case 0x24:
                    g = 0x49;
                    break;
                case 0x25:
                    g = 0x4A;
                    break;
                case 0x26:
                    g = 0x4B;
                    break;
                case 0x2A:
                    g = 0x4C;
                    break;
                case 0x3A:
                    g = 0x4D;
                    break;
                case 0x3F:
                    g = 0x4E;
                    break;
                case 0x5F:
                    g = 0x4F;
                    break;
                case 0x5B:
                    g = 0x50;
                    break;
                case 0x5D:
                    g = 0x51;
                    break;
                case 0xA1:
                    g = 0x52;
                    break;
                case 0x27:
                    g = 0x53;
                    break;
                case 0x28:
                    g = 1;
                    break;
                case 0x29:
                    g = 2;
                    break;
                case 0x2D:
                    g = 3;
                    break;
                case 0x2C:
                    g = 4;
                    break;
                case 0x2B:
                    g = 5;
                    break;
                case 0x2E:
                    g = 6;
                    break;
                case 0x2F:
                    g = 7;
                    break;
                }

            }
            if (g >= 0) {
                p = (FontLetter *)(gMenuFont->letters[g - 1] + (u32)gMenuFont);
                if (p->pieces != 0) {
                    t = w + 1;
                    w = t + (p->x + p->w);
                } else {
                    w += 4;
                }
            } else {
                w += 4;
            }
            }
            s++;
        }
    }
    return w;
}

const s32 D_801F_pad59AC = 0; /* aligns the next jump table */

/* Draw a string with the menu font (tabs, line breaks and the 0x81 xx symbols included). */
s32 menuDrawText(const u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    FontLetter *p;
    s32 w = 0;
    s32 h = 0;
    s32 g, t;

    *(u8 *)&col = *(u8 *)&col * gMenuBrightness / 128;
    c = (u8 *)&col;
    c[1] = c[1] * gMenuBrightness / 128;
    c[2] = c[2] * gMenuBrightness / 128;
    while (*s != 0) {
        if (*s == 9) {
            s++;
            w = 0x80;
        } else if (*s == 0xD || *s == 0xA) {
            s++;
            w = 0;
            h += 0x12;
        } else {
            g = -1;
            if (*s == 0x81 && s[1] == 0x67) {
                g = 0x5E;
                s++;
            } else if (*s == 0x81 && s[1] == 0x68) {
                g = 0x5F;
                s++;
            } else if (*s == 0x81 && s[1] == 0x9B) {
                g = 0x9F;
                s++;
            } else if ((*s == 0x81 && s[1] == 0x7E) || (*s == 0x82 && s[1] == 0x77)) {
                g = 0x96;
                s++;
            } else if ((u8)(*s - 0x30) < 10) {
                g = *s - 0x28;
            } else if ((u8)(*s - 0x41) < 26) {
                g = *s - 0x2F;
            } else if ((u8)(*s - 0x61) < 26) {
                g = *s - 0x35;
            } else {
                switch (*s) {
                case 0x3D:
                    g = 0x46;
                    break;
                case 0x21:
                    g = 0x47;
                    break;
                case 0x22:
                    g = 0x48;
                    break;
                case 0x24:
                    g = 0x49;
                    break;
                case 0x25:
                    g = 0x4A;
                    break;
                case 0x26:
                    g = 0x4B;
                    break;
                case 0x2A:
                    g = 0x4C;
                    break;
                case 0x3A:
                    g = 0x4D;
                    break;
                case 0x3F:
                    g = 0x4E;
                    break;
                case 0x5F:
                    g = 0x4F;
                    break;
                case 0x5B:
                    g = 0x50;
                    break;
                case 0x5D:
                    g = 0x51;
                    break;
                case 0xA1:
                    g = 0x52;
                    break;
                case 0x27:
                    g = 0x53;
                    break;
                case 0x28:
                    g = 1;
                    break;
                case 0x29:
                    g = 2;
                    break;
                case 0x2D:
                    g = 3;
                    break;
                case 0x2C:
                    g = 4;
                    break;
                case 0x2B:
                    g = 5;
                    break;
                case 0x2E:
                    g = 6;
                    break;
                case 0x2F:
                    g = 7;
                    break;
                }
            }
            if (g >= 0) {
                p = (FontLetter *)(gMenuFont->letters[g - 1] + (u32)gMenuFont);
                if (p->pieces != 0) {
                    menuDrawLetter(x + w, y + h, p, gOt + 4, 0, col);
                    t = w + 1;
                    w = t + (p->x + p->w);
                } else {
                    w += 4;
                }
            } else {
                w += 4;
            }
            s++;
        }
    }
    return w;
}

/* Draw a row of `n` 16x16 character tiles, dimmed by the menu fade level. */
void menuDrawTiles(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *c;
    SPRT_16 *p;
    DR_TPAGE *m;
    s32 tu, i;
    u32 page;
    s32 w = 16, h = 16;

    *(u8 *)&col = *(u8 *)&col * gMenuBrightness / 128;
    c = (u8 *)&col;
    c[1] = c[1] * gMenuBrightness / 128;
    c[2] = c[2] * gMenuBrightness / 128;
    tu = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    for (i = 0; i < n; i++) {
        p = (SPRT_16 *)gPacket;
        gPacket = (u8 *)(p + 1);
        setSprt16(p);
        p->x0 = x + i * 16;
        p->y0 = y;
        p->u0 = tu + i * w;
        p->v0 = tile * h;
        p->clut = 0x3231;
        setRGB0(p, col, col >> 8, col >> 16);
        AddPrim(gOt + 5, p);
    }
    m = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(m + 1);
    setlen(m, 1);
    m->code[0] = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim(gOt + 5, m);
}

/* Convert a game-encoded string to Shift-JIS: control bytes become a full-width space, bytes
 * from 0xF8 start a two-byte code, and every code is looked up in the 2-byte glyph table. */
void menuTextToSjis(u8 *dst, u8 *src) {
    s32 c;

    while (*src != 0) {
        c = *src++;
        if (c >= 0x20) {
            if (c >= 0xF8) {
                c = *src++ + ((c - 0xF7) << 8);
            }
            c -= 0x20;
            *dst++ = gMenuSjisCodes[c * 2];
            *dst = gMenuSjisCodes[c * 2 + 1];
        } else {
            *dst++ = 0x81;
            *dst = 0x40;
        }
        dst++;
    }
    *dst = 0;
}

/* Draw the digits of `str` 12 pixels apart (other characters leave a gap), in `col` dimmed by
 * the menu fade level. */
void menuDrawDigits(s32 x, s32 y, u8 *s, void *ot, s32 col) {
    u8 *c;
    s32 d;

    *(u8 *)&col = *(u8 *)&col * gMenuBrightness / 128;
    c = (u8 *)&col;
    c[1] = c[1] * gMenuBrightness / 128;
    c[2] = c[2] * gMenuBrightness / 128;
    for (; *s != 0; s++, x += 12) {
        if (*s >= '0' && *s <= '9') {
            d = 0;
            if (*s != '0') {
                d = *s - '0';
            }
            shapeDraw(x, y, gMenuWindowParts[0], d + 9, ot, 0, col);
        }
    }
}

/* The same in white. */
void menuDrawDigitsWhite(s32 x, s32 y, u8 *s, void *ot) {
    menuDrawDigits(x, y, s, ot, 0x808080);
}

/* The same with small digits, 8 pixels apart; also ':' and ','. */
void menuDrawSmallDigits(s32 x, s32 y, u8 *s, s32 col, void *ot) {
    u8 *p;
    s32 c;
    s32 glyph;

    *(u8 *)&col = *(u8 *)&col * gMenuBrightness / 128;
    p = (u8 *)&col;
    p[1] = p[1] * gMenuBrightness / 128;
    p[2] = p[2] * gMenuBrightness / 128;
    c = *s;
    if (c != 0) {
        do {
            if ((u32)(c - '0') < 11 || c == ',') {
                if ((u8)c == '0') {
                    glyph = 0;
                } else if ((u8)c == ':') {
                    glyph = 14;
                } else if ((u8)c == ',') {
                    glyph = 11;
                } else {
                    glyph = *s - '0';
                }
                shapeDraw(x, y, gMenuWindowParts[0], glyph + 0x15, ot, 0, col);
            }
            s++;
            c = *s;
            x += 8;
        } while (c != 0);
    }
}

/* The same in white. */
void menuDrawSmallDigitsWhite(s32 x, s32 y, u8 *s, void *ot) {
    menuDrawSmallDigits(x, y, s, 0x808080, ot);
}

/* Draw the digits of s with the font of the texts. */
void menuDrawFontDigits(s32 x, s32 y, u8 *s, s32 unused, s32 col) {
    s32 n = 0;
    FontLetter *g;
    s32 t;

    ((CVECTOR *)&col)->r = ((CVECTOR *)&col)->r * gMenuBrightness / 128;
    ((CVECTOR *)&col)->g = ((CVECTOR *)&col)->g * gMenuBrightness / 128;
    ((CVECTOR *)&col)->b = ((CVECTOR *)&col)->b * gMenuBrightness / 128;
    while (*s != 0) {
        if (*s >= '0' && *s <= '9') {
            g = (FontLetter *)(gMenuFont->letters[*s - 0x29] + (s32)gMenuFont);
            shapeDraw((s16)(x + n + 4), y, gMenuFont, *s - 0x28, gOt + 5, 0, col);
            t = n + 2;
            n = t + (g->x + g->w);
        }
        s++;
    }
}

/* Keep the texture of a portrait (0: the second, else the first) in the unused VRAM below the
 * screen, so that texts can be put there. */
void menuPortraitKeep(s32 a) {
    RECT r;
    s32 i;
    s32 k = (a == 0) << 6;

    gPortraitIsKept = 1;
    gKeptPortrait = a;
    for (i = 0; i < 4; i++) {
        r.x = k + 0x240;
        r.y = i << 5;
        r.w = 0x40;
        r.h = 0x20;
        MoveImage2(&r, i * 0x40 + 0x100, 0x1C0);
    }
    for (i = 0; i < 4; i++) {
        r.x = k + 0x240;
        r.y = i * 0x18 + 0x80;
        r.w = 0x40;
        r.h = 0x18;
        MoveImage2(&r, i << 6, 0x1C8);
    }
    if (a == 0) {
        r.x = 0x240;
        r.y = 0;
        r.w = 0x40;
        r.h = 0xE0;
        MoveImage2(&r, 0x280, 0);
    }
}

/* Bring it back. */
void menuPortraitRestore(void) {
    RECT r;
    s32 i, k, n;

    if (gPortraitIsKept != 0) {
        n = gKeptPortrait;
        gPortraitIsKept = 0;
        k = (n == 0) << 6;
        if (n == 0) {
            r.x = 0x280;
            r.y = 0;
            r.w = 0x40;
            r.h = 0xE0;
            MoveImage2(&r, 0x240, 0);
        }
        for (i = 0; i < 4; i++) {
            r.x = i << 6;
            r.y = 0x1C8;
            r.w = 0x40;
            r.h = 0x18;
            MoveImage2(&r, k + 0x240, i * 0x18 + 0x80);
        }
        for (i = 0; i < 4; i++) {
            r.x = i * 0x40 + 0x100;
            r.y = 0x1C0;
            r.w = 0x40;
            r.h = 0x20;
            MoveImage2(&r, k + 0x240, i << 5);
        }
    }
}

/* Text b of table a: table 1 is the names in the save data, the others are in the archive. */
u8 *menuArchiveText(s32 a, s32 b) {
    u8 *base = gTextArchive;
    u8 *t;

    if (a == 1) {
        return gSave.names[b].b;
    }
    t = base + ((s32 *)base)[a + 1];
    return t + ((u16 *)t)[b];
}

/* Message n. */
u8 *menuMessage(void *messages, s32 n) {
    return (u8 *)messages + ((u16 *)messages)[n];
}

/* Draw window part n, dimmed by the menu's fade level. */
void menuDrawPart(s32 x, s32 y, void *parts, s32 n, void *ot, s32 blend, s32 col) {
    u8 *c;

    *(u8 *)&col = *(u8 *)&col * gMenuBrightness / 128;
    c = (u8 *)&col;
    c[1] = c[1] * gMenuBrightness / 128;
    c[2] = c[2] * gMenuBrightness / 128;
    shapeDraw(x, y, parts, n, ot, blend, col);
}

/* An arrow pointing right; its red goes up and down while it is lit. */
void menuDrawCursor(s32 x, s32 y, s32 lit, void *ot) {
    POLY_F3 *p = (POLY_F3 *)gPacket;

    gPacket = (u8 *)(p + 1);
    setPolyF3(p);
    p->x0 = x;
    p->y0 = y;
    p->x1 = x;
    p->y1 = y + 0xC;
    p->x2 = x + 0x17;
    p->y2 = y + 6;
    if (lit) {
        setRGB0(p, gCursorRed, gCursorRed - 0x80, gCursorRed - 0x80);
        if (gCursorRed > 0xF0) {
            gCursorRedStep = -1;
        } else if (gCursorRed < 0x90) {
            gCursorRedStep = 1;
        }
        gCursorRed += gCursorRedStep * 2;
    } else {
        setRGB0(p, 0x80, 0, 0);
    }
    AddPrim(ot, p);
}

/* An arrow pointing left. */
void menuDrawCursorLeft(s32 x, s32 y, s32 lit, void *ot) {
    POLY_F3 *p = (POLY_F3 *)gPacket;

    gPacket = (u8 *)(p + 1);
    setPolyF3(p);
    p->x0 = x + 0x17;
    p->x1 = x + 0x17;
    p->y0 = y;
    p->y1 = y + 0xC;
    p->x2 = x;
    p->y2 = y + 6;
    if (lit) {
        setRGB0(p, gCursorLeftRed, gCursorLeftRed - 0x80, gCursorLeftRed - 0x80);
        if (gCursorLeftRed > 0xF0) {
            gCursorLeftRedStep = -1;
        } else if (gCursorLeftRed < 0x90) {
            gCursorLeftRedStep = 1;
        }
        gCursorLeftRed += gCursorLeftRedStep * 2;
    } else {
        setRGB0(p, 0x80, 0, 0);
    }
    AddPrim(ot, p);
}

/* The same, half transparent. */
void menuDrawCursorFaint(s32 x, s32 y, s32 lit, void *ot) {
    POLY_F3 *p = (POLY_F3 *)gPacket;

    gPacket = (u8 *)(p + 1);
    setPolyF3(p);
    p->x0 = x + 0x17;
    p->y0 = y;
    p->x1 = x + 0x17;
    p->y1 = y + 0xC;
    p->x2 = x;
    p->y2 = y + 6;
    SetSemiTrans(p, 1);
    if (lit) {
        setRGB0(p, gCursorFaintRed, gCursorFaintRed - 0x80, gCursorFaintRed - 0x80);
        if (gCursorFaintRed > 0xF0) {
            gCursorFaintRedStep = -1;
        } else if (gCursorFaintRed < 0x90) {
            gCursorFaintRedStep = 1;
        }
        gCursorFaintRed += gCursorFaintRedStep * 2;
    } else {
        setRGB0(p, 0x80, 0, 0);
    }
    AddPrim(ot, p);
}

/* Draw a list of window parts: how many, then position and number of each. */
void menuDrawParts(u32 *p, void *ot, s32 col, s32 blend) {
    u32 n = *p++;
    u32 i;

    n &= 0xFFFF;
    for (i = 0; i < n; i++) {
        u32 v = *p++;
        s16 x = v;
        s16 y = v >> 16;

        v = *p++;
        menuDrawPart(x, y, gMenuWindowParts[0], (s16)v, ot, blend, col);
    }
}

/* The third byte of a color. */
static __inline__ u8 ColB(u32 c) { return c >> 16; }
static __inline__ u8 ColG(u32 c) { return c >> 8; }
/* Draw the portrait of party member i, 128 x 224 on the screen. */
void menuDrawPortrait(s32 i, s32 x, s32 y, void *ot, u32 c) {
    CVECTOR *q;
    SPRT *p, *o;
    DR_TPAGE *m;
    s32 k = i;
    u8 r, g, b;

    ((CVECTOR *)&c)->r = ((CVECTOR *)&c)->r * gMenuBrightness / 128;
    q = (CVECTOR *)&c;
    q->g = q->g * gMenuBrightness / 128;
    q->b = q->b * gMenuBrightness / 128;
    if (i >= 3) {
        k = i - 3;
        i = 1;
    }
    x += gPortraitX[i];
    y += gPortraitY[i];
    p = (SPRT *)gPacket;
    o = p + 1;
    gPacket = (u8 *)(p + 2);
    setSprt(p);
    setSprt(o);
    p->x0 = x;
    p->y0 = y;
    o->x0 = x;
    o->y0 = y + 0xE0;
    p->u0 = 0;
    p->v0 = 0;
    o->u0 = 0x40;
    o->v0 = 0;
    p->w = 0x40;
    r = ColB(c);
    g = ColG(c);
    b = c;
    p->h = 0xE0;
    o->w = 0x40;
    o->h = 0xE0;
    p->r0 = r;
    p->g0 = g;
    p->b0 = b;
    o->r0 = r;
    o->g0 = g;
    o->b0 = b;
    p->clut = (k + 0x1C0) << 6;
    o->clut = (k + 0x1C0) << 6;
    AddPrim(ot, p);
    AddPrim(ot, o);
    m = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(m + 1);
    setlen(m, 1);
    m->code[0] = (((i * 64 + 0x240) & 0x3FF) >> 6) | 0xE1000280;
    AddPrim(ot, m);
}

/* The needle, turned by angle. */
void menuDrawNeedle(s32 x, s32 y, s16 angle, void *ot) {
    menuDrawModelTurned(x, y, 0x1000, angle, 0, 0, gMenuNeedle, ot, 0x707070);
}

/* The box with name, HP, stats and element of party member n. type: which parts of it. */
void menuDrawMember(s32 x_, s32 y_, s32 n_, s32 type, void *ot) {
    u8 buf[16];
    s32 n = n_;
    s32 x = x_;
    s32 y = y_;
    s32 sum, i, col, hp, mhp, a, b, d, e, f, g, t;
    Character *c;

    sum = 0;
    if (type != 0x10) {
        if (gSave.party[n] == 0 && (gSave.chars[0].element & 0x10)) {
            menuDrawText("Lynx", x + 8, y + 8, 0x808080);
        } else {
            menuDrawName(gSave.names[gSave.party[n]].b, x + 8, y + 8, 0x808080);
        }
    }
    c = &gSave.chars[gSave.party[n]];
    if (c->hp < c->maxHp / 8) {
        col = 0x4E77;
    } else {
        col = 0x808080;
    }
    hp = c->hp;
    mhp = c->maxHp;
    a = c->strength;
    b = c->accuracy;
    d = c->magic;
    e = c->resistance;
    f = c->agility;
    g = c->magicResistance;
    t = 999;
    if (hp < 1000) {
        t = hp;
    }
    hp = t;
    t = 999;
    if (mhp < 1000) {
        t = mhp;
    }
    mhp = t;
    t = 99;
    if (a < 100) {
        t = a;
    }
    a = t;
    t = 99;
    if (b < 100) {
        t = b;
    }
    b = t;
    t = 99;
    if (d < 100) {
        t = d;
    }
    d = t;
    t = 99;
    if (e < 100) {
        t = e;
    }
    e = t;
    t = 99;
    if (f < 100) {
        t = f;
    }
    f = t;
    t = 99;
    if (g < 100) {
        t = g;
    }
    g = t;
    formatText(buf, "%3d", hp);
    menuDrawDigits(x + 0x24, y + 0x1D, buf, ot, col);
    formatText(buf, "%3d", mhp);
    menuDrawDigitsWhite(x + 0x54, y + 0x1D, buf, ot);
    col = 0;
    if (type < 3 || type == 0x10) {
        formatText(buf, "%2d", a);
        menuDrawSmallDigitsWhite(x + 0x28, y + 0x2F, buf, ot);
        formatText(buf, "%2d", b);
        menuDrawSmallDigitsWhite(x + 0x60, y + 0x2F, buf, ot);
        formatText(buf, "%2d", d);
        menuDrawSmallDigitsWhite(x + 0x98, y + 0x2F, buf, ot);
        formatText(buf, "%2d", e);
        menuDrawSmallDigitsWhite(x + 0x28, y + 0x3F, buf, ot);
        formatText(buf, "%2d", f);
        menuDrawSmallDigitsWhite(x + 0x60, y + 0x3F, buf, ot);
        formatText(buf, "%2d", g);
        menuDrawSmallDigitsWhite(x + 0x98, y + 0x3F, buf, ot);
    }
    switch (gSave.chars[gSave.party[n]].element >> 1) {
    case 2:
        col = 0xFF00;
        break;
    case 4:
        col = 0xFFFFFF;
        break;
    case 1:
    case 8:
        col = 0;
        break;
    case 16:
        col = 0xFF;
        break;
    case 32:
        col = 0xFFFF;
        break;
    case 64:
        col = 0xFF0000;
        break;
    }
    menuDrawPart(x + 0xA2, y + 0x1F, gMenuWindowParts[0], 0x59, ot, 0, col);
    menuDrawSmallGrid(x + 0x83, y + 6, n, ot);
    for (i = 0; i < 3; i++) {
        if (gSave.chars[gSave.party[n]].accessories[i] == 0xE2) {          /* Stamina Ring */
            sum += 1;
        } else if (gSave.chars[gSave.party[n]].accessories[i] == 0xE3) {   /* Stamina Belt */
            sum += 2;
        }
    }
    switch (type) {
    case 0:
        menuDrawPart(x, y, gMenuWindowParts[0], 7, ot, 0, 0x808080);
        if (gSave.chars[gSave.party[n]].status & 1) {
            menuDrawPart(x, y, gMenuWindowParts[0], 0xAF, ot, 0, 0x808080);
        }
        if (gSave.chars[gSave.party[n]].status & 0x10) {
            menuDrawPart(x, y, gMenuWindowParts[0], 0xB1, ot, 0, 0x808080);
        }
        if (gSave.chars[gSave.party[n]].status & 0x20) {
            menuDrawPart(x, y, gMenuWindowParts[0], 0xB0, ot, 0, 0x808080);
        }
        if (gSave.chars[gSave.party[n]].status & 8) {
            menuDrawPart(x, y, gMenuWindowParts[0], 0xAE, ot, 0, 0x808080);
        }
        break;
    case 1:
    case 0x10:
        menuDrawPart(x, y, gMenuWindowParts[0], 0x34, ot, 0, 0x808080);
        formatText(buf, "%2d", gSave.chars[gSave.party[n]].staminaRecovery + sum);
        menuDrawSmallDigitsWhite(x + 0x96, y + 0x4F, buf, ot);
        if (gSave.chars[gSave.party[n]].status & 1) {
            menuDrawPart(x + 0x10, y + 0x66, gMenuWindowParts[0], 0x5B, ot, 0, 0x808080);
            menuDrawPart(x + 0x10, y + 0x66, gMenuWindowParts[0], 0x5A, ot, 0, 0x3F1A);
        }
        if (gSave.chars[gSave.party[n]].status & 0x10) {
            menuDrawPart(x + 0x38, y + 0x66, gMenuWindowParts[0], 0x5C, ot, 0, 0x808080);
            menuDrawPart(x + 0x38, y + 0x66, gMenuWindowParts[0], 0x5A, ot, 0, 0x4880);
        }
        if (gSave.chars[gSave.party[n]].status & 0x20) {
            menuDrawPart(x + 0x60, y + 0x66, gMenuWindowParts[0], 0x5D, ot, 0, 0x808080);
            menuDrawPart(x + 0x60, y + 0x66, gMenuWindowParts[0], 0x5A, ot, 0, 0x905800);
        }
        if (gSave.chars[gSave.party[n]].status & 8) {
            menuDrawPart(x + 0x88, y + 0x66, gMenuWindowParts[0], 0x5E, ot, 0, 0x808080);
            menuDrawPart(x + 0x88, y + 0x66, gMenuWindowParts[0], 0x5A, ot, 0, 0x76);
        }
        break;
    case 2:
        menuDrawPart(x, y, gMenuWindowParts[0], 0x2F, ot, 0, 0x808080);
        menuDrawPart(x, y, gMenuWindowParts[0], 0x30, ot, 0, 0x808080);
        formatText(buf, "%2d", gSave.chars[gSave.party[n]].staminaRecovery + sum);
        menuDrawSmallDigitsWhite(x + 0x96, y + 0x4F, buf, ot);
        break;
    case 3:
        menuDrawPart(x, y, gMenuWindowParts[0], 0x6E, ot, 0, 0x808080);
        break;
    }
}

/* The line of the side column the needle points to. */
void menuSetLine(s32 line) {
    gNeedleLine = line;
}

/* Draw the menu's side column (page `page`, line `n`), its title and the status box, as selected by `fl`. */
void menuDrawColumn(s32 n, void *ot, s32 fl, s32 page) {
    s32 tbl[4][6] = {
        {-0x240, -0x300, -0x3C0, -0x450, -0x4E0, -0x59A},
        {-0x240, -0x3C0, 0, 0, 0, 0},
        {-0x450, -0x4E0, -0x59A, 0, 0, 0},
        {-0x300, -0x450, 0, 0, 0, 0},
    };
    u8 buf[16], b1[8], b2[8], b3[8];
    s32 i, v, c, a, base, cnt, h, m, s, lo, mid, hi;

    if (fl & 1) {
        if (page != gNeedlePage) {
            gNeedleAngle = tbl[page][0];
        }
        if (n != gNeedleLine) {
            v = (tbl[page][n] - gNeedleAngle) / 10 * gNeedleSteps + gNeedleAngle;
            gNeedleAngle = v;
            if (gNeedleSteps < 10) {
                gNeedleSteps++;
            } else {
                gNeedleSteps = 0;
                gNeedleLine = n;
            }
        } else {
            gNeedleAngle = v = tbl[page][n];
        }
        menuDrawNeedle(0x1BE, 0x16F, v, gOt + 4);
        switch (page) {
        case 0:
            a = 4;
            base = 0x5F;
            cnt = 6;
            break;
        case 1:
            a = 0x25;
            base = 0x65;
            cnt = 2;
            break;
        case 2:
            a = 0x26;
            base = 0x67;
            cnt = 3;
            break;
        case 3:
            a = 0x27;
            base = 0x7A;
            cnt = 2;
            break;
        }
        menuDrawPart(0x1BE, 0x16F, gMenuWindowParts[0], a, ot, 0, 0x808080);
        menuDrawModel(0x1BE, 0x16F, 0x800, gMenuOrnament, ot);
        for (i = 0; i < cnt; i++) {
            c = 0x808080;
            if (i == n) {
                c = 0x4E77;
            }
            menuDrawPart(0x1BE, 0x16F, gMenuWindowParts[0], base + i, ot, 0, c);
        }
        gNeedlePage = page;
    }
    if (fl & 2) {
        if (page == 0) {
            menuDrawPart(0x1EA, 0x23, gMenuWindowParts[0], n + 0x29, ot, 0, 0x808080);
        } else {
            menuDrawPart(0x1EA, 0x23, gMenuWindowParts[0], 0x2A, ot, 0, 0x808080);
        }
    }
    if (fl & 4) {
        menuDrawPart(0x1E, 0x186, gMenuWindowParts[0], 6, ot, 0, 0x808080);
        formatText(buf, "%2d", (s16)gSave.summonStars < 100 ? (s16)gSave.summonStars : 99);
        menuDrawDigitsWhite(0x2C, 0x188, buf, ot);
        menuDrawPart(0x42, 0x188, gMenuWindowParts[0], 0x13, ot, 0, 0x808080);
        formatText(buf, "%2d", (s16)gSave.stars < 100 ? (s16)gSave.stars : 99);
        menuDrawDigitsWhite(0x4E, 0x188, buf, ot);
        s = (u32)gPlayTime / 60;
        m = s / 60;
        s = s % 60;
        h = m / 60;
        m = m % 60;
        menuDrawPart(0x74, 0x17E, gMenuWindowParts[0], 0x24, ot, 0, 0x808080);
        formatText(buf, "%03d:%02d:%02d", h, m, s);
        menuDrawSmallDigitsWhite(0x94, 0x17E, buf, ot);
        formatText(buf, "%9d", gSave.money);
        lo = gSave.money % 1000;
        mid = gSave.money / 1000 % 1000;
        hi = gSave.money / 1000 / 1000 % 1000;
        __builtin_strcpy(buf, "           ");
        if (mid == 0 && hi == 0) {
            formatText(b1, "%3d", lo);
        } else {
            formatText(b1, "%03d", lo);
        }
        if (hi == 0) {
            formatText(b2, "%3d", mid);
        } else {
            formatText(b2, "%03d", mid);
        }
        formatText(b3, "%3d", hi);
        buf[8] = b1[0];
        buf[9] = b1[1];
        buf[10] = b1[2];
        if (mid > 0 || hi > 0) {
            buf[4] = b2[0];
            buf[5] = b2[1];
            buf[6] = b2[2];
            buf[7] = ',';
        }
        if (hi > 0) {
            buf[0] = b3[0];
            buf[1] = b3[1];
            buf[2] = b3[2];
            buf[3] = ',';
        }
        menuDrawSmallDigitsWhite(0x7C, 0x190, buf, ot);
        menuDrawPart(0xD4, 0x190, gMenuWindowParts[0], 0x21, ot, 0, 0x808080);
    }
}

/* The side column of the memory card screen, with the needle; its first line is grey where
 * saving is not allowed. */
void cardDrawColumn(s32 sel, void *ot, s32 fl, s32 kind) {
    s32 a[][6] = {{-640, -930, -1104, 0, 0, 0}}; /* only for kind 0 */
    s32 sv = gMenuBrightness;
    s32 bx = 0x40;
    s32 x, t, m, n, i;
    u32 col;

    if (kind != gCardNeedlePage) {
        gCardNeedleAngle = a[kind][0];
    }
    if (fl & 1) {
        if (sel != gCardNeedleLine) {
            x = (a[kind][sel] - gCardNeedleAngle) / 10 * gCardNeedleSteps + gCardNeedleAngle;
            gCardNeedleAngle = x;
            if (gCardNeedleSteps < 10) {
                gCardNeedleSteps++;
            } else {
                gCardNeedleSteps = 0;
                gCardNeedleLine = sel;
            }
        } else {
            x = a[kind][sel];
        }
        menuDrawModelTurned(bx + 0x1B4, 0x89, 0x800, 0, 0, 4, gMenuOrnament, ot, 0x808080);
        switch (kind) {
        case 0:
            t = 3;
            m = 0x6A;
            n = 2;
            break;
        case 1:
            t = 0x29;
            m = 0x6B;
            n = 2;
            break;
        case 2:
            t = 0x2A;
            m = 0x6D;
            n = 3;
            break;
        }
        if (gColumnIsActive == 0) {
            gMenuBrightness = 0x40;
        }
        menuDrawPart(bx + 0x1B4, 0x89, gMenuWindowParts[0], t, ot, 0, 0x808080);
        menuDrawNeedle(bx + 0x1B4, 0x89, (s16)x, gOt + 4);
        for (i = 0; i < n; i++) {
            col = 0x808080;
            if (i == sel) {
                col = 0x4E77;
            }
            if (i == 0 && gSaveForbidden != 0) {
                col = 0x404040;
            }
            menuDrawPart(bx + 0x1B4, 0x86, gMenuWindowParts[0], m + i, ot, 0, col);
        }
        gMenuBrightness = sv;
    }
    gCardNeedlePage = kind;
}

/* A small picture of the element grid of party member n: a dot for each slot with an element. */
void menuDrawSmallGrid(s32 x, s32 y, s32 n, void *ot) {
    u32 col = 0x808080;
    s32 k = 0;
    s32 i, j;
    u16 *slots, *elements;
    DR_TPAGE *t;

    ((u8 *)&col)[0] = ((u8 *)&col)[0] * gMenuBrightness / 128;
    ((u8 *)&col)[1] = ((u8 *)&col)[1] * gMenuBrightness / 128;
    ((u8 *)&col)[2] = ((u8 *)&col)[2] * gMenuBrightness / 128;
    elements = gSave.chars[gSave.party[n]].grid;
    slots = gSave.chars[gSave.party[n]].gridOpen;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((slots[i] >> j) & 1) {
                if (!(elements[k] & 0x4000)) {
                    SPRT *p = (SPRT *)gPacket;

                    gPacket = (u8 *)(p + 1);
                    setSprt(p);
                    p->u0 = 0xF0;
                    p->v0 = 0xB0;
                    p->x0 = x + i * 4;
                    p->y0 = y + j * 2;
                    p->w = 5;
                    p->h = 3;
                    p->clut = GetClut(0x360, 0xDB);
                    setRGB0(p, col, col >> 8, col >> 16);
                    AddPrim(ot, p);
                }
                k++;
            }
        }
    }
    t = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(t + 1);
    setlen(t, 1);
    t->code[0] = 0xE100020D;
    AddPrim(ot, t);
}

/* Put the boxes and portraits of the party back in their places. */
void menuClearOffsets(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        gMemberX[i] = 0;
        gMemberY[i] = 0;
        gPortraitX[i] = 0;
        gPortraitY[i] = 0;
    }
}

/* Tile the screen with an 8 x 7 grid of 64 x 64 sprites (the menu backdrop), tinted grey by the
 * menu fade level, then queue the texture-page setting they use. */
void menuDrawBackground(u32 *ot) {
    s32 col;
    u8 *c;
    s32 x;
    s32 y;
    SPRT *p;
    DR_TPAGE *m;

    col = 0x808080;
    *(u8 *)&col = *(u8 *)&col * gMenuBrightness / 128;
    c = (u8 *)&col;
    c[1] = c[1] * gMenuBrightness / 128;
    c[2] = c[2] * gMenuBrightness / 128;
    for (y = 0; y < 7; y++) {
        for (x = 0; x < 8; x++) {
            p = (SPRT *)gPacket;
            gPacket = (u8 *)(p + 1);
            p->y0 = y << 6;
            p->x0 = x << 6;
            p->u0 = 0;
            p->v0 = 0x80;
            p->w = 0x40;
            p->h = 0x40;
            p->clut = GetClut(0x380, 0xC0);
            *(s32 *)&p->r0 = col;
            setSprt(p);
            AddPrim(ot, p);
        }
    }
    m = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(m + 1);
    setlen(m, 1);
    m->code[0] = 0xE100020E;
    AddPrim(ot, m);
}

/* The same for a screen 640 pixels wide: tiles of 80 x 64. */
void menuDrawBackgroundWide(u32 *ot) {
    u32 col;
    s32 i, j;
    POLY_FT4 *p;

    col = 0x808080;
    ((u8 *)&col)[0] = ((u8 *)&col)[0] * gMenuBrightness / 128;
    ((u8 *)&col)[1] = ((u8 *)&col)[1] * gMenuBrightness / 128;
    ((u8 *)&col)[2] = ((u8 *)&col)[2] * gMenuBrightness / 128;
    for (j = 0; j < 7; j++) {
        for (i = 0; i < 8; i++) {
            p = (POLY_FT4 *)gPacket;
            gPacket = (u8 *)(p + 1);
            p->x0 = i * 0x50;
            p->y0 = j << 6;
            p->x1 = i * 0x50 + 0x50;
            p->y1 = j << 6;
            p->x2 = i * 0x50;
            p->y2 = (j + 1) << 6;
            p->x3 = i * 0x50 + 0x50;
            p->y3 = (j + 1) << 6;
            p->u0 = 0;
            p->v0 = 0x80;
            p->u1 = 0x40;
            p->v1 = 0x80;
            p->u2 = 0;
            p->u3 = 0x40;
            p->v2 = 0xC0;
            p->v3 = 0xC0;
            p->tpage = 0xE;
            p->clut = GetClut(0x380, 0xC0);
            *(u32 *)&p->r0 = col;
            SetPolyFT4(p);
            AddPrim(ot, p);
        }
    }
}

/* Draw a model in the menu, without turning it. */
void menuDrawModel(s32 x, s32 y, s32 size, Model *model, u32 *ot) {
    VECTOR t;
    SVECTOR rot = {0};
    VECTOR sc = {0xD99, 0x1000, 0x1000};
    CVECTOR col = {0x80, 0x80, 0x80};
    MATRIX m;

    t.vx = x - 0x140;
    t.vy = y - 0xF0;
    t.vz = 0x200;
    sc.vx = sc.vx * size >> 12;
    sc.vy = sc.vy * size >> 12;
    sc.vz = sc.vz * size >> 12;
    RotMatrix(&rot, &m);
    ScaleMatrix(&m, &sc);
    TransMatrix(&m, &t);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    modelSetFlags(model, 2);
    modelSetBlend(model, 3);
    modelSetDepth(model, 0xFE00);
    col.r = col.r * gMenuBrightness / 128;
    col.g = col.g * gMenuBrightness / 128;
    col.b = col.b * gMenuBrightness / 128;
    modelSetColor(model, &col);
    modelDraw(model, ot);
}

/* Draw a model in the menu, turned by rz. */
void menuDrawModelTurned(s32 x, s32 y, s32 size, s32 rz, s32 narrow, s32 anim, Model *model, void *unused, u32 rgb) {
    VECTOR t;
    SVECTOR rot = {0};
    VECTOR sc = {0x1000, 0x1000, 0x1000};
    CVECTOR col = *(CVECTOR *)&rgb;
    MATRIX m;

    t.vx = x - 0x140;
    t.vy = y - 0xF0;
    t.vz = 0x200;
    if (narrow) {
        sc.vx = 0xCCC;
    }
    rot.vz = rz;
    sc.vx = sc.vx * size >> 12;
    sc.vy = sc.vy * size >> 12;
    sc.vz = sc.vz * size >> 12;
    RotMatrix(&rot, &m);
    ScaleMatrix(&m, &sc);
    TransMatrix(&m, &t);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    if (anim) {
        modelSetFlags(model, 2);
    }
    modelSetBlend(model, anim - 1);
    modelSetDepth(model, 0xFE00);
    col.r = col.r * gMenuBrightness / 128;
    col.g = col.g * gMenuBrightness / 128;
    col.b = col.b * gMenuBrightness / 128;
    modelSetColor(model, &col);
    modelDraw(model, gOt + 5);
}

/* Darken the whole screen by c. */
void menuDarken(s32 c, u32 *ot) {
    POLY_F4 *p = (POLY_F4 *)gPacket;
    DR_TPAGE *d;

    gPacket = (u8 *)(p + 1);
    setlen(p, 5);
    p->code = 0x28;
    p->x0 = 0;
    p->y0 = 0;
    p->x1 = 0x280;
    p->y1 = 0;
    p->x2 = 0;
    p->y2 = 0x1C0;
    p->x3 = 0x280;
    p->y3 = 0x1C0;
    setRGB0(p, c, c, c);
    SetSemiTrans(p, 1);
    AddPrim(ot, p);
    d = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(d + 1);
    setlen(d, 1);
    d->code[0] = 0xE1000240;
    AddPrim(ot, d);
}

/* The character slot `i` stands for: its link field when that names a real slot (< 50),
 * otherwise `i` itself. */
s32 menuCharacterOf(s32 i) {
    s32 link;

    link = gSave.chars[i].portrait;
    if (link >= 0x32) {
        link = i;
    }
    return link;
}

/* The same, but 50 counts as a portrait too. */
s32 menuPortraitOf(s32 i) {
    s32 v = gSave.chars[i].portrait;

    if (v >= 0x33) {
        v = i;
    }
    return v;
}

/* Start loading the portraits of the party. */
void menuPortraitsLoad(void) {
    fileSetDirectory(9);
    gPortraitFile = memAlloc(0x7220, 0, 6);
    if (menuCharacterOf(gSave.party[0]) != 0 || gPortraitsLoaded != 0) {
        fileLoad(menuCharacterOf(gSave.party[0]) + 0xD, gPortraitFile, 0);
    }
    gPortraitsReady = 0;
}

/* Go on loading the portraits; returns 1 when all are there. */
s32 menuPortraitsLoaded(void) {
    if (gPortraitsReady < gPartyCount) {
        if (filesLoading() == 0) {
            if (menuCharacterOf(gSave.party[gPortraitsReady]) != 0 || gPortraitsLoaded != 0) {
                timToVram(gPortraitFile, 0, gPortraitsReady + 0x1C0, gPortraitsReady * 64 + 0x240, 0);
            }
            gPortraitsReady++;
            if (gPortraitsReady < gPartyCount) {
                if (menuCharacterOf(gSave.party[gPortraitsReady]) != 0 || gPortraitsLoaded != 0) {
                    fileLoad(menuCharacterOf(gSave.party[gPortraitsReady]) + 0xD, gPortraitFile, 0);
                }
            } else {
                memFree(gPortraitFile);
                gPortraitFile = 0;
                gPortraitsLoaded = 1;
            }
        }
    } else {
        return 1;
    }
    return 0;
}

/* A grey frame around one line of a list, two pixels thick. */
void menuDrawLineFrame(s32 x, s32 y, void *ot) {
    LINE_F4 *p;
    LINE_F2 *q;

    p = (LINE_F4 *)gPacket;
    gPacket = (u8 *)(p + 1);
    SetLineF4(p);
    p->x0 = x + 4;
    p->y0 = y;
    p->x1 = x + 0xB1;
    p->y1 = y;
    p->x2 = x + 0xB1;
    p->y2 = y + 0x18;
    p->x3 = x + 4;
    p->y3 = y + 0x18;
    setRGB0(p, 0x80, 0x80, 0x80);
    AddPrim(ot, p);
    q = (LINE_F2 *)gPacket;
    gPacket = (u8 *)(q + 1);
    SetLineF2(q);
    q->x0 = x + 4;
    q->y0 = y;
    q->x1 = x + 4;
    q->y1 = y + 0x18;
    setRGB0(q, 0x80, 0x80, 0x80);
    AddPrim(ot, q);
    p = (LINE_F4 *)gPacket;
    gPacket = (u8 *)(p + 1);
    SetLineF4(p);
    p->x0 = x + 5;
    p->y0 = y + 1;
    p->x1 = x + 0xB0;
    p->y1 = y + 1;
    p->x2 = x + 0xB0;
    p->y2 = y + 0x17;
    p->x3 = x + 5;
    p->y3 = y + 0x17;
    setRGB0(p, 0x80, 0x80, 0x80);
    AddPrim(ot, p);
    q = (LINE_F2 *)gPacket;
    gPacket = (u8 *)(q + 1);
    SetLineF2(q);
    q->x0 = x + 5;
    q->y0 = y + 1;
    q->x1 = x + 5;
    q->y1 = y + 0x17;
    setRGB0(q, 0x80, 0x80, 0x80);
    AddPrim(ot, q);
}

/* Play a sound. */
void menuPlaySound(s32 sound) {
    soundPlay(sound, 0x40, 0x80, 0x7F);
}

/* Play a sound with these voices. */
void menuPlaySoundVoices(s32 sound, s32 voices) {
    soundPlay(sound, voices, 0x80, 0x7F);
}

/* Draw the icon of file n, 32 x 32. */
void cardDrawFileIcon(s32 x, s32 y, s32 n, void *ot, s32 col) {
    s32 u;
    s32 v = 0;
    POLY_FT4 *p;

    if (n >= 8) {
        v = 0x10;
        u = (n - 8) * 16;
    } else {
        u = n * 16;
    }
    p = (POLY_FT4 *)gPacket;
    gPacket += sizeof(POLY_FT4);
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 0x20;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 0x20;
    p->x3 = x + 0x20;
    p->y3 = y + 0x20;
    p->u0 = u + 0x7C;
    p->v0 = v + 0xDF;
    p->u1 = u + 0x8B;
    p->v1 = v + 0xDF;
    p->u2 = u + 0x7C;
    p->v2 = v + 0xEE;
    p->u3 = u + 0x8B;
    p->v3 = v + 0xEE;
    p->tpage = GetTPage(0, 0, 0x340, 0);
    p->clut = GetClut(0x370, n + 0xCF);
    *(s32 *)&p->r0 = col;
    setPolyFT4(p);
    AddPrim(ot, p);
}

/* Read the icon of file num and its palette back from the VRAM. */
void cardReadFileIcon(s32 num, void *icon, void *clut) {
    RECT r;
    s32 y = 0;
    s32 x;

    num++;
    if (num >= 8) {
        y = 0x10;
        x = (num - 8) * 16;
    } else {
        x = num * 16;
    }
    r.x = (x + 0x7C) / 4 + 0x340;
    r.y = y + 0xDF;
    r.w = 4;
    r.h = 16;
    StoreImage2(&r, icon);
    r.x = 0x370;
    r.y = num + 0xCF;
    r.w = 16;
    r.h = 1;
    StoreImage2(&r, clut);
}

/* Set up the menu's state and its two frame buffers. */
void mainPageInit(void) {
    s32 unused[14]; /* FAKE: unused stack slot */

    menuFirstMemberBack(1);
    menuClearOffsets();
    gMenu.page = gMenu.firstPage;
    if (gMenu.firstPage == 3) {
        gMenu.item = 6;
    }
    gMenu.lastItem = 5;
    gMenu.firstPage = 0;
    gMenuBrightness = 0x80;
    SetDefDrawEnv(&gDrawBuffers[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&gDrawBuffers[0].disp, 0, 0, 0x200, 0x1C0);
    SetDefDrawEnv(&gDrawBuffers[1].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&gDrawBuffers[1].disp, 0, 0, 0x200, 0x1C0);
    gDrawBuffers[0].disp.screen.w = 0x100;
    gDrawBuffers[1].disp.screen.w = 0x100;
    gDrawBuffers[0].disp.screen.h = 0xD8;
    gDrawBuffers[1].disp.screen.h = 0xD8;
    gDrawBuffers[0].disp.screen.y = 0xA;
    gDrawBuffers[1].disp.screen.y = 0xA;
    gDrawBuffers[0].disp.screen.x = 0;
    gDrawBuffers[1].disp.screen.x = 0;
    gMainAsksTakeOff = 0;
    gMenu.frames = 3;
    gMainAnswerNo = 0;
    ResetGraph(1);
    packetBuffersFree();
    packetBuffersMake(0x6D60, 1);
    ClearOTagR(gDrawBuffers[0].ot, 0x1008);
    ClearOTagR(gDrawBuffers[1].ot, 0x1008);
}

/* Load the portrait of the first party member again. */
void menuLoadFirstPortrait(s32 load) {
    void *h;
    u8 unused[0x18]; /* FAKE: unused stack slot */

    if (gFirstMemberBefore != -1 && load != 0) {
        fileSetDirectory(9);
        h = memAlloc(0x7220, 0, 6);
        fileLoad(menuCharacterOf(gSave.party[0]) + 0xD, h, 0);
        filesWait(0);
        timToVram(h, 0, 0x1C0, 0x240, 0);
        memFree(h);
    }
}

/* Who was the first party member before (gFirstMemberBefore), -1: nothing to put back. */
s32 menuFirstMember(void) {
    return gFirstMemberBefore;
}

/* Put the first party member back (gFirstMemberBefore) and, if load is set, the portrait too. */
void menuFirstMemberBack(s32 load) {
    void *h;

    if (gFirstMemberBefore != -1) {
        gSave.party[0] = gFirstMemberBefore;
        gFirstMemberBefore = -1;
        if (load != 0) {
            fileSetDirectory(9);
            h = memAlloc(0x7220, 0, 6);
            fileLoad(menuCharacterOf(gSave.party[0]) + 0xD, h, 0);
            filesWait(0);
            timToVram(h, 0, 0x1C0, 0x240, 0);
            memFree(h);
        }
    }
}

/* Open the list of all characters. */
void mainPageOpenCharacters(void) {
    lineListStart(5, 0x11);
    lineListAllNew();
    gMenu.listFrames = 0;
}

static const u8 str_801D9700[] = "Lynx";

static const u8 fmt_801D9700[] = "%3d";

/* The list of all characters: names and HP, 17 lines at a time. */
void mainPageDrawCharacters(s32 a, s32 b) {
    u8 buf[0x10];
    s32 i, z, y;

    menuDrawPart(a, b, gMenuWindowParts[0], 0x8D, gOt + 5, 0, 0x808080);
    menuDrawPart((gMainListArrow >> 16) + 0xF0, b + 0xAA, gMenuWindowParts[7], 1, gOt + 4, 0, 0x808080);
    if (gMainListArrow > 0x40000) {
        gMainListArrow = 0;
    } else {
        gMainListArrow += 0x3000;
    }
    if (gMainListTop + 17 < 0x2C) {
        listArrowDraw(a + 0xE5, b + 0x142, 0, 1, gMenuWindowParts[7]);
    }
    if (gMainListTop > 0) {
        listArrowDraw(a + 0xE5, b + 0x12, 1, 0, gMenuWindowParts[7]);
    }
    for (i = 0; i < 17; i++) {
        if (charIsAvailable(i + gMainListTop) != 0) {
            if (i + gMainListTop == 0 && (gSave.chars[0].element & 0x10)) {
                s32 y = i * 20 + 8;

                menuDrawText(str_801D9700, a + 0x10, b + y, 0x808080);
            } else {
                s32 y = i * 20 + 8;

                menuDrawName((u8 *)&gSave.names[i + gMainListTop], a + 0x10, b + y, 0x808080);
            }
            z = i * 20 + 10;
            menuDrawPart(a + 0x74, b + z, gMenuWindowParts[0], 0x8E, gOt + 5, 0, 0x808080);
            formatText(buf, fmt_801D9700, gSave.chars[i + gMainListTop].hp);
            menuDrawDigitsWhite(a + 0x90, b + z, buf, gOt);
            formatText(buf, fmt_801D9700, gSave.chars[i + gMainListTop].maxHp);
            menuDrawDigitsWhite(a + 0xC0, b + z, buf, gOt);
        }
    }
    if (gMenu.listFrames < 17) {
        lineListChange();
        lineListChange();
        if (lineListNext(buf) == 0) {
            gMenu.listFrames = 17;
        } else {
            gMenu.listFrames = gMenu.listFrames + 1;
        }
    }
}

/* Main menu page: slide animations, drawing, pad input and picking a sub page.
 * -1: leave, 0: stay, otherwise the page to go to. */
s32 mainPage(void) {
    s32 xa = -0xF6;
    s32 xb = 4;
    s32 dir[2] = { 1, -1 };
    s32 i, k, x, xm, ym, c, t, o;

    x = 0xFA;
    xm = 8;
    ym = 0x20;
    if (gMenu.frames == 1 && gMainPageChosen == 4) {
        gMenu.page = 4;
        mainPageOpenCharacters();
        {
            DrawBuffer *q;

            setRECT(&gDrawBuffers[0].draw.clip, 0, 0, 0xFA, 0x1C0);
            q = &gDrawBuffers[1];
            setRECT(&q->draw.clip, 0, 0, 0xFA, 0x1C0);
        }
    }
    if (gMenu.frames == 0) {
        SetDispMask(1);
    } else {
        gMenu.frames--;
    }
    switch (gMenu.page) {
    case 0x10:
    case 0x12:
        if (gMenu.slide != 0) {
            k = 0;
            for (i = 0; i < gPartyCount; i++) {
                gMemberX[i] = ((30 - gMenu.slide) * 256) / 30;
                if (i != gMenu.mainMember) {
                    {
                        s32 *p = &dir[k];
                        s32 a = (30 - gMenu.slide) * 480;
                        s32 b = *p;

                        gPortraitY[i] = (b * a) / 30;
                    }
                    k++;
                }
            }
            gPortraitX[gMenu.mainMember] = (-(gMenu.mainMember * 72) * (30 - gMenu.slide)) / 30;
            t = gMenu.slide - 1;
            if (t < 0) {
                t = 0;
            }
            gMenuBrightness = (t * 128) / 30;
            gMenu.slide--;
            gMenuButtonsOn = 0;
        } else {
            gMenuButtonsOn = 1;
            return gMenu.item + 2;
        }
        break;
    case 0x11:
    case 0x13:
    case 0x14:
        if (gMenu.slide != 0) {
            for (i = 0; i < gPartyCount; i++) {
                gMemberX[i] = ((30 - gMenu.slide) * 256) / 30;
            }
            t = gMenu.slide - 1;
            if (t < 0) {
                t = 0;
            }
            gMenuBrightness = (t * 128) / 30;
            gMenu.slide--;
            gMenuButtonsOn = 0;
        } else {
            gMenuButtonsOn = 1;
            return gMenu.item + 2;
        }
        break;
    case 0x20:
        if (gMenu.slide != 0) {
            xa = ((20 - gMenu.slide) * 250) / 20 - 0xFA;
            gMenu.slide--;
            gMenuButtonsOn = 0;
        } else {
            gMenuButtonsOn = 1;
            gMenu.page = 4;
            mainPageOpenCharacters();
        }
        break;
    case 0x21:
        if (gMenu.slide != 0) {
            xb = -((20 - gMenu.slide) * 250) / 20;
            gMenu.slide--;
            gMenuButtonsOn = 0;
        } else {
            gMenuButtonsOn = 1;
            gMenu.page = gMainPageBefore;
            menuClearOffsets();
            {
                DrawBuffer *q;

                setRECT(&gDrawBuffers[0].draw.clip, 0, 0, 0x200, 0x1C0);
                q = &gDrawBuffers[1];
                setRECT(&q->draw.clip, 0, 0, 0x200, 0x1C0);
            }
        }
        break;
    }
    if (gMenu.page != 4) {
        s32 y0 = 0x2A;

        for (i = 0; i < gPartyCount; i++) {
            menuDrawMember(x + i * 16 + gMemberX[i], i * 0x54 + y0 + gMemberY[i], i, 0, gOt + 5);
        }
    }
    switch (gMenu.page) {
    case 0:
    case 0x14:
        for (i = 0; i < gPartyCount; i++) {
            if (i < gPortraitsReady) {
                menuDrawPortrait(i, i * 72 + 16, 0, gOt + 0xA, 0x404040);
            }
        }
        menuDrawColumn(gMenu.item, gOt + 5, 7, 0);
        break;
    case 1:
        menuDrawPart(8 - (gMainArrow1 >> 16), 0xE0, gMenuWindowParts[7], 3, gOt + 4, 0, 0x808080);
        if (gMainArrow1 > 0x40000) {
            gMainArrow1 = 0;
        } else {
            gMainArrow1 += 0x3000;
        }
    case 0x10:
        for (i = 0; i < gPartyCount; i++) {
            s32 col = 0x404040;

            if (i == gMenu.mainMember && gMainPageChosen != 4) {
                col = 0x808080;
            }
            if (i < gPortraitsReady) {
                menuDrawPortrait(i, i * 72 + 16, 0, gOt + 0xA, col);
            }
        }
        menuDrawColumn(gMenu.item, gOt + 5, 7, 0);
        break;
    case 2:
    case 0x11:
        for (i = 0; i < gPartyCount; i++) {
            if (i < gPortraitsReady) {
                menuDrawPortrait(i, i * 72 + 16, 0, gOt + 0xA, 0x404040);
            }
        }
        menuDrawColumn(gMenu.mainLine, gOt + 5, 7, 1);
        break;
    case 3:
        menuDrawPart(8 - (gMainArrow3 >> 16), 0xE0, gMenuWindowParts[7], 3, gOt + 4, 0, 0x808080);
        if (gMainArrow3 > 0x40000) {
            gMainArrow3 = 0;
        } else {
            gMainArrow3 += 0x3000;
        }
    case 0x12:
        for (i = 0; i < gPartyCount; i++) {
            s32 col = 0x404040;

            if (i == gMenu.mainMember && gMainPageChosen != 4) {
                col = 0x808080;
            }
            if (i < gPortraitsReady) {
                menuDrawPortrait(i, i * 72 + 16, 0, gOt + 0xA, col);
            }
        }
        menuDrawColumn(gMenu.mainLine, gOt + 5, 7, 1);
        break;
    case 0x13:
        for (i = 0; i < gPartyCount; i++) {
            if (i < gPortraitsReady) {
                menuDrawPortrait(i, i * 72 + 16, 0, gOt + 0xA, 0x404040);
            }
        }
        menuDrawColumn(gMenu.item, gOt + 5, 7, 0);
        break;
    case 0x20:
        for (i = 0; i < gPartyCount; i++) {
            if (i < gPortraitsReady) {
                menuDrawPortrait(i, i * 72 + 16, 0, gOt + 0xA, 0x404040);
            }
        }
        menuDrawPart(xa, ym, gMenuWindowParts[0], 0x8D, gOt + 5, 0, 0x808080);
        break;
    case 0x21:
        for (i = 0; i < gPartyCount; i++) {
            if (i < gPortraitsReady) {
                menuDrawPortrait(i, i * 72 + 16, 0, gOt + 0xA, 0x404040);
            }
        }
        menuDrawPart(xb, ym, gMenuWindowParts[0], 0x8D, gOt + 5, 0, 0x808080);
        break;
    case 4:
        for (i = 0; i < gPartyCount; i++) {
            if (i < gPortraitsReady) {
                menuDrawPortrait(i, i * 72 + 16, 0, gOt + 0xA, 0x404040);
            }
        }
        mainPageDrawCharacters(xm, ym);
        if (gMenu.item != 0) {
            if (gMainAsksTakeOff == 0) {
                menuDrawPart(xm + 8, ym + 0x162, gMenuWindowParts[0], buttonForAction(0, 0) + 0x7C, gOt + 5, 0, 0x808080);
                menuDrawText(menuMessage(gMenuTexts, 0x81), xm + 0x20, ym + 0x164, 0x808080);
                menuDrawCursor(xm - 8, ym + gMainListLine * 20 + 0xA, 1, gOt + 4);
                menuDrawPart(xm + 8, ym + 0x17A, gMenuWindowParts[0], buttonForAction(0, 3) + 0x7C, gOt + 5, 0, 0x808080);
                if (gMenu.item == 2) {
                    menuDrawText(menuMessage(gMenuTexts, 0x83), xm + 0x20, ym + 0x17C, 0x808080);
                } else {
                    menuDrawText(menuMessage(gMenuTexts, 0x82), xm + 0x20, ym + 0x17C, 0x808080);
                }
            } else {
                menuDrawCursor(xm - 8, ym + gMainListLine * 20 + 0xA, 0, gOt + 4);
                o = gMainAnswerNo * 80 + 0x30;
                menuDrawCursor(xm + o, ym + 0x17C, 1, gOt + 4);
                menuDrawText("Alright to proceed?", xm + 0x10, ym + 0x164, 0x808080);
                menuDrawText("Yes", xm + 0x50, ym + 0x17C, 0x808080);
                menuDrawText("No", xm + 0xA0, ym + 0x17C, 0x808080);
            }
        } else {
            menuDrawCursor(xm - 8, ym + gMainListLine * 20 + 0xA, 1, gOt + 4);
            menuDrawPart(xm + 8, ym + 0x162, gMenuWindowParts[0], buttonForAction(0, 0) + 0x7C, gOt + 5, 0, 0x808080);
            menuDrawText(menuMessage(gMenuTexts, 0x81), xm + 0x20, ym + 0x164, 0x808080);
        }
        break;
    }
    if ((PAD.pressed & PAD_CANCEL) && gPortraitsReady > gPartyCount - 1 && gMenu.slide == 0 && gMenu.frames == 0) {
        menuPlaySound(6);
        if (gMenu.page == 4) {
            if (gMainAsksTakeOff == 0) {
                gMainPageChosen = 0;
                gMenu.page = 0x21;
                gMenu.slide = 0x14;
                gMenu.mainMember = 0;
            }
        } else if (gMenu.page == 1 || gMenu.page == 2) {
            gMenu.page = 0;
            gMenu.lastItem = 5;
            menuSetLine(gMenu.item);
        } else if (gMenu.page == 3) {
            gMenu.page = 2;
            gMenu.item = 1;
            gMenu.lastItem = 2;
        } else {
            return -1;
        }
    }
    switch (gMenu.page) {
    case 0:
        if (gMenu.frames == 0 && !(PAD.held & PAD_OK)) {
            if (PAD.repeat & PAD_UP) {
                gMenu.item--;
                menuPlaySound(1);
            }
            if (PAD.repeat & PAD_DOWN) {
                gMenu.item++;
                menuPlaySound(1);
            }
            if (gMenu.item < 0) {
                gMenu.item = gMenu.lastItem;
            } else if (gMenu.item > gMenu.lastItem) {
                gMenu.item = 0;
            }
        }
        break;
    case 1:
    case 3:
        if (PAD.repeat & PAD_LEFT) {
            gMenu.mainMember--;
            menuPlaySound(1);
        }
        if (PAD.repeat & PAD_RIGHT) {
            gMenu.mainMember++;
            menuPlaySound(1);
        }
        if (gMenu.mainMember < 0) {
            if (gMenu.frames == 0) {
                gMainPageBefore = gMenu.page;
                gMenu.page = 0x20;
                gMenu.slide = 0x14;
                {
                    DrawBuffer *q;

                    setRECT(&gDrawBuffers[0].draw.clip, 0, 0, 0xFA, 0x1C0);
                    q = &gDrawBuffers[1];
                    setRECT(&q->draw.clip, 0, 0, 0xFA, 0x1C0);
                }
            } else {
                gMenu.mainMember = 0;
            }
        }
        if (gMenu.mainMember > gPartyCount - 1) {
            gMenu.mainMember = 0;
        }
        break;
    case 2:
        if (PAD.repeat & PAD_UP) {
            gMenu.mainLine--;
            menuPlaySound(1);
        }
        if (PAD.repeat & PAD_DOWN) {
            gMenu.mainLine++;
            menuPlaySound(1);
        }
        if (gMenu.mainLine < 0) {
            gMenu.mainLine = 1;
        } else if (gMenu.mainLine >= 2) {
            gMenu.mainLine = 0;
        }
        break;
    case 4:
        if ((PAD.pressed & 0x10) && gMenu.listFrames >= 0x11 && charIsAvailable(gMainListTop + gMainListLine) != 0 && gMenu.item != 0) {
            menuPlaySound(1);
            gMainAsksTakeOff = 1;
        }
        if (gMainAsksTakeOff != 0) {
            if (PAD.repeat & (PAD_LEFT | PAD_RIGHT)) {
                gMainAnswerNo = (gMainAnswerNo + 1) & 1;
                menuPlaySound(1);
            }
        } else {
            if ((PAD.repeat & PAD_UP) && gMenu.listFrames >= 0x11) {
                gMainListLine--;
                menuPlaySound(1);
            }
            if ((PAD.repeat & PAD_DOWN) && gMenu.listFrames >= 0x11) {
                gMainListLine++;
                menuPlaySound(1);
            }
            if (gMainListLine < 0) {
                gMainListTop--;
                if (gMainListTop < 0) {
                    gMainListTop = 0;
                } else {
                    gMenu.listFrames = 0;
                    lineListUp();
                }
                gMainListLine = 0;
            }
            if (gMainListLine >= 0x11) {
                gMainListTop++;
                if (gMainListTop >= 0x1C) {
                    gMainListTop = 0x1B;
                } else {
                    gMenu.listFrames = 0;
                    lineListDown();
                }
                gMainListLine = 0x10;
            }
            if (PAD.repeat & PAD_RIGHT) {
                menuPlaySound(1);
                if (gMenu.page == 4) {
                    gMainPageChosen = 0;
                    gMenu.page = 0x21;
                    gMenu.slide = 0x14;
                    gMenu.mainMember = 0;
                }
            }
        }
        break;
    }
    if ((PAD.pressed & PAD_OK) && gPortraitsReady > gPartyCount - 1 && gMenu.frames == 0) {
        gMainPageChosen = gMenu.page;
        menuPlaySound(8);
        switch (gMenu.page) {
        case 0:
            switch (gMenu.item) {
            case 0:
            case 2:
                gMenu.page = 1;
                break;
            case 1:
                gMenu.page = 2;
                break;
            case 3:
            case 4:
                gMenu.page = 0x14;
                gMenu.slide = 0x1E;
                break;
            case 5:
                gMenu.page = 0x13;
                gMenu.slide = 0x1E;
                break;
            }
            break;
        case 1:
            gMenu.page = 0x10;
            gMenu.slide = 0x1E;
            gMenu.member = gMenu.mainMember;
            gPageLoaders[gMenu.item + 1]();
            break;
        case 2:
            gMenu.mainLineKept = gMenu.mainLine;
            if (gMenu.mainLine != 0) {
                gMenu.item = 6;
                gMenu.page = 3;
            } else {
                gMenu.page = 0x11;
                gMenu.slide = 0x1E;
                gPageLoaders[gMenu.item + 1]();
            }
            break;
        case 3:
            gMenu.item = 6;
            gMenu.page = 0x12;
            gMenu.slide = 0x1E;
            gMenu.member = gMenu.mainMember;
            gPageLoaders[gMenu.item + 1]();
            break;
        case 4:
            if (charIsAvailable(gMainListTop + gMainListLine) != 0) {
                c = gMainListTop + gMainListLine;
                if (gMainAsksTakeOff != 0) {
                    if (gMainAnswerNo != 0) {
                        menuPlaySound(1);
                    } else if (gMenu.item == 2) {
                        menuPlaySound(0x48);
                        equipmentAddOne(gSave.chars[c].accessories[0]);
                        equipmentAddOne(gSave.chars[c].accessories[1]);
                        equipmentAddOne(gSave.chars[c].accessories[2]);
                        gSave.chars[c].accessories[0] = 0;
                        gSave.chars[c].accessories[1] = 0;
                        gSave.chars[c].accessories[2] = 0;
                    } else {
                        menuPlaySound(0x17);
                        elemTakeAll(c);
                    }
                    gMainAsksTakeOff = 0;
                } else {
                    gMenu.mainMember = 0;
                    gMenu.member = 0;
                    gMenuLeavesPage = 1;
                    gFirstMemberBefore = gSave.party[0];
                    gSave.party[0] = gMainListTop + gMainListLine;
                    gPageLoaders[gMenu.item + 1]();
                    return gMenu.item + 2;
                }
            } else {
                menuPlaySound(0x18);
            }
            break;
        }
    }
    return 0;
}

/* Draw a character's shadow and that of the weapons. */
void shadowOfCharacter(Actor *actor, u32 *ot) {
    SVECTOR *verts;
    u32 *shadowOt;

    ((void (*)(void))actorBoneMatrices)(); /* its argument is missing */
    actorWorldMatrices(actor);
    verts = gVertBuffer;
    actorTransformVerts(actor, &verts);
    SetRotMatrix(gActorCamera);
    shadowOt = ot + 0x64;
    SetTransMatrix(gActorCamera);
    actorDrawMeshes(actor, ot);
    shadowFlatten(actor, (s16 *)gVertBuffer);
    shadowDrawActor(actor, shadowOt);
    actorDrawWeapons(actor, ot);
    shadowOfWeapon(actor, 0, shadowOt);
    shadowOfWeapon(actor, 1, shadowOt);
}

/* Flatten the vertices onto the ground, along the light. */
void shadowFlatten(Actor *o, s16 *p) {
    s32 nw0;
    VertGroup *e;
    SVECTOR r;
    MATRIX m;
    VECTOR v;
    s32 unused[4]; /* FAKE: unused stack slot */
    s32 n, c, k, a, *q, *g;

    v = gShadowPlane;
    v.vy = 0x1000 / gShadowPlane.vy;
    r.vx = 0;
    r.vy = 0;
    r.vz = 0;
    RotMatrix(&r, &m);
    q = o->model->meshes;
    n = *q++;
    while (n--) {
        e = (VertGroup *)*q++;
        nw0 = e->count;
        g = e->data;
        while (nw0--) {
            k = *g++;
            k &= 0xFFFF;
            do {
                a = p[1] * v.vy;
                p[0] += (a * v.vx) >> 12;
                p[2] += (a * v.vz) >> 12;
                p[1] = 0;
                p += 4;
            } while (--k);
        }
        do { /* FAKE: these loops only steer register allocation */
            do {
                c = *g;
                do {
                    do {
                        do {
                            do {
                                g += 2;
                            } while (0);
                        } while (0);
                    } while (0);
                } while (0);
            } while (0);
        } while (0);
        while (c--) {
            do {
                do {
                    do {
                        do {
                            k = *g;
                        } while (0);
                    } while (0);
                } while (0);
            } while (0);
            do {
                do {
                    do {
                        do {
                            g += 3;
                        } while (0);
                    } while (0);
                } while (0);
            } while (0);
            do {
                a = p[1] * v.vy;
                p[0] += (a * v.vx) >> 12;
                p[2] += (a * v.vz) >> 12;
                p[1] = 0;
                p += 4;
            } while (--k);
        }
    }
}

/* Go through the actor's lists of faces. */
void shadowDrawActor(Actor *a, u32 *b) {
    PrimList *p;
    s32 *h = a->model->meshes;
    s32 i, j, n, m;

    gShadowUnused = 0;
    n = *h;
    for (i = 0; i < n; i++) {
        actorMeshPrims(a, i, &p);
        m = *(s32 *)p;
        p = (PrimList *)((s32 *)p + 1);
        for (j = 0; j < m; j++) {
            switch ((s16)p->type) {
            case 0x24:
                shadowActorTriangles((u8 *)gVertBuffer, p->count, p->data, b);
                break;
            case 0x2C:
                shadowActorQuads((u8 *)gVertBuffer, p->count, p->data, b);
                break;
            }
            p++;
        }
    }
}

/* Shadow of an actor's triangles. */
void shadowActorTriangles(u8 *v, s16 n, ActorFT3 *f, void *ot) {
    s32 unused[6]; /* FAKE: unused stack slot */
    u8 buf[0x100];
    s32 otz, flg, x;
    POLY_F3 *p = (POLY_F3 *)gPacket;
    s32 i;
    s32 k = 0;
    s32 w, t;
    s16 a, b, c;

    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    for (i = n; i != 0; i--, f++) {
        w = f->v01;
        a = (s16)w >> 1;
        b = w >> 17;
        c = f->v2;
        if (a < 0) {
            gte_ldv0(buf + ((k + a) & 0xF8));
        } else {
            gte_ldv0(v + a);
        }
        if (b < 0) {
            t = b + 0x8;
            gte_ldv1(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv1(v + b);
        }
        if (c < 0) {
            t = c + 0x10;
            gte_ldv2(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv2(v + c);
        }
        gte_rtpt();
        gte_stv012c(buf + (k & 0xF8));
        k += 0x20;
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0)
            continue;
        gte_stflg(&flg);
        if (flg < 0)
            continue;
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= gDepthShift;
        SLOT(x);
        gte_stsxy3(&p->x0, &p->x1, &p->x2);
        *(u32 *)&p->r0 = 0x20202020;
        {
            u32 *q = (u32 *)((otz << 2) + (u32)ot);

            *(u32 *)p = (*q & 0xFFFFFF) | 0x4000000;
            *q = (u32)p & 0xFFFFFF;
        }
        p++;
    }
    gPacket = (u8 *)p;
}

/* Shadow of an actor's quads. */
void shadowActorQuads(u8 *v, s16 n, ActorFT4 *f, void *ot) {
    s32 unused[8]; /* FAKE: unused stack slot */
    DVECTOR sxy[3];
    u8 buf[0x100];
    s32 otz, flg, x;
    POLY_F4 *p = (POLY_F4 *)gPacket;
    s32 i;
    s32 k = 0;
    s32 w, t;
    u32 w2;
    s16 a, b, c, d;

    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    for (i = n; i != 0; i--, f++) {
        w = f->v01;
        w2 = f->v23;
        c = w2;
        a = (s16)w >> 1;
        b = w >> 17;
        if (a < 0) {
            gte_ldv0(buf + ((k + a) & 0xF8));
        } else {
            gte_ldv0(v + a);
        }
        if (b < 0) {
            t = b + 0x8;
            gte_ldv1(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv1(v + b);
        }
        if (c < 0) {
            t = c + 0x10;
            gte_ldv2(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv2(v + c);
        }
        gte_rtpt();
        gte_stv012c(buf + (k & 0xF8));
        d = w2 >> 16;
        gte_nclip();
        gte_stopz(&otz);
        gte_stsxy3c(sxy);
        if (d < 0) {
            t = d + 0x18;
            gte_ldv0(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv0(v + d);
        }
        gte_rtps();
        gte_stv0(buf + ((k + 0x18) & 0xF8));
        k += 0x20;
        gte_nclip();
        if (otz <= 0) {
            gte_stopz(&otz);
            if (otz > 0)
                continue;
        }
        gte_stflg(&flg);
        if (flg < 0)
            continue;
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= gDepthShift;
        SLOT(x);
        *(u32 *)&p->x0 = *(u32 *)&sxy[0];
        *(u32 *)&p->x1 = *(u32 *)&sxy[1];
        *(u32 *)&p->x2 = *(u32 *)&sxy[2];
        gte_stsxy(&p->x3);
        *(u32 *)&p->r0 = 0x28202020;
        {
            u32 *q = (u32 *)((otz << 2) + (u32)ot);

            *(u32 *)p = (*q & 0xFFFFFF) | 0x5000000;
            *q = (u32)p & 0xFFFFFF;
        }
        p++;
    }
    gPacket = (u8 *)p;
}

/* The shadow of held model n: flatten its vertices, then draw. */
void shadowOfWeapon(Actor *o, s32 n, u32 *f) {
    MATRIX m, k;
    VECTOR v = gShadowPlane;
    VECTOR r;
    SVECTOR *a;
    MATRIX *b;
    s32 g, i;
    SVECTOR *s, *d, *sv;
    HeldItem *e;
    Model *q;
    s32 t, p, q2;

    v.vy = 0x1000 / gShadowPlane.vy;
    q = o->held[n].model;
    if (q != 0) {
        e = &o->held[n];
        d = gVertBuffer;
        i = q->nverts;
        sv = s = q->verts;
        RotMatrixZYX_gte(&e->rot, &m);
        actorGetPoint(o, e->bone, (s32 *)&a, &b);
        m.t[0] = a->vx + (e->x >> 12);
        m.t[1] = a->vy + (e->y >> 12);
        m.t[2] = a->vz + (e->z >> 12);
        CompMatrix(b, &m, &k);
        SetRotMatrix(&k);
        SetTransMatrix(&k);
        while (--i != -1) {
            RotTrans(s, &r, &g);
            t = r.vy * v.vy;
            p = (t * v.vx) >> 12;
            d->vx = p + r.vx;
            q2 = (t * v.vz) >> 12;
            d->vz = r.vz + q2;
            d->vy = 0;
            s++;
            d++;
        }
        q->verts = gVertBuffer;
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        shadowDrawModel(q, f);
        q->verts = sv;
    }
}

/* Go through a model's lists of faces. */
void shadowDrawModel(Model *a, u32 *b) {
    PrimList *s;
    s32 n, t;
    s32 unused[2]; /* FAKE: unused stack slot */

    if (a->flags == 0) {
        s = (PrimList *)a->prims;
        t = (s32)a->verts;
        gShadowModelH26 = (s16)a->depth;
        n = *(s32 *)s;
        s = (PrimList *)((s32 *)s + 1);
        while (n != 0) {
            switch (s->type) {
            case 0x34:
                shadowModelTriangles((SVECTOR *)t, s->count, s->data, b);
                break;
            case 0x3C:
                shadowModelQuads((SVECTOR *)t, s->count, s->data, b);
                break;
            }
            s++;
            n--;
        }
    }
}

/* Shadow of a model's triangles. */
void shadowModelTriangles(SVECTOR *v, u16 n, ModelGT3 *f, void *ot) {
    SVECTOR a[3];
    s32 unused[0xC]; /* FAKE: unused stack slot */
    s32 flg, otz, x, i;
    POLY_F3 *p;
    s16 d = gShadowModelH26;

    if (gPacket + n * 0x20 > gPacketEnd)
        return;
    p = (POLY_F3 *)gPacket;
    for (i = n; i != 0; i--, f++) {
        a[0] = v[f->i0];
        a[1] = v[f->i1];
        a[2] = v[f->i2];
        gte_ldv3(&a[0], &a[1], &a[2]);
        gte_rtpt();
        gte_stflg(&flg);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0)
            continue;
        if (flg < 0)
            continue;
        gte_stsxy3_f3(p);
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= gDepthShift;
        SLOT(x);
        setPolyF3(p);
        setRGB0(p, 0x20, 0x20, 0x20);
        AddPrim(&((s32 *)ot)[otz] + d, p);
        p++;
    }
    gPacket = (u8 *)p;
}

/* Shadow of a model's quads. */
void shadowModelQuads(SVECTOR *v, u16 n, ModelGT4 *f, void *ot) {
    SVECTOR a[4];
    s32 unused[0xC]; /* FAKE: unused stack slot */
    s32 flg, otz, x, i;
    POLY_F4 *p;
    s16 d = gShadowModelH26;

    if (gPacket + n * 0x24 > gPacketEnd)
        return;
    p = (POLY_F4 *)gPacket;
    for (i = n; i != 0; i--, f++) {
        a[0] = v[f->i[0]];
        a[1] = v[f->i[1]];
        a[2] = v[f->i[2]];
        a[3] = v[f->i[3]];
        gte_ldv3(&a[0], &a[1], &a[2]);
        gte_rtpt();
        gte_stflg(&flg);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0)
            continue;
        if (flg < 0)
            continue;
        gte_stsxy3_f3(p);
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= gDepthShift;
        SLOT(x);
        gte_ldv0(&a[3]);
        gte_rtps();
        gte_stsxy(&p->x3);
        setPolyF4(p);
        setRGB0(p, 0x20, 0x20, 0x20);
        AddPrim(&((s32 *)ot)[otz] + d, p);
        p++;
    }
    gPacket = (u8 *)p;
}

/* The character of this page, for setCasterFinder. */
BattleChar *statusCharacter(void) {
    return &gStatusCaster;
}

/* Status page: start to load the equipment table and the character's model. */
void statusBeginLoad(void) {
    s32 a, b;

    menuLoadFirstPortrait(0);
    fileSetDirectory(9);
    a = menuPortraitOf(gSave.party[gMenu.member]);
    b = fileSize(8);
    memNameNext("WAA DATA");
    gMenu.equipment = memAlloc(b, 1, 6);
    gStatusTablesSize = 0x12C00;
    memNameNext("MODEL PACK");
    gStatusTables = memAlloc(gStatusTablesSize, 0, 6);
    gStatusLoads[0].file = 8;
    gStatusLoads[0].dst = gMenu.equipment;
    gStatusLoads[1].file = a + 0x40;
    gStatusLoads[1].dst = gStatusTables;
    gStatusLoads[2].dst = 0;
    fileListLoad(gStatusLoads, 0);
}

/* Remove the effects of the four states ("d01", "d02", "kaze", "yake"). */
void statusRemoveEffects(void) {
    genStop(resourceFind(0xA, 0x313064)); /* "d01" */
    genStop(resourceFind(0xA, 0x323064)); /* "d02" */
    genStop(resourceFind(0xA, 0x657A616B)); /* "kaze" */
    genStop(resourceFind(0xA, 0x656B6179)); /* "yake" */
}

/* Status page: set up the model with its weapons, the light, and the text about the character. */
void statusPageInit(void) {
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 sa, sb, sc, txt;
    u8 *clut, *end;
    s32 mdl, tim, sx, kind, nn, n, m, size, i;
    u8 *anim;
    void *p;
    u8 *s;

    filesWait(0);
    ResetGraph(1);
    packetBuffersFree();
    nn = menuCharacterOf(gSave.party[gMenu.member]);
    fileSetDirectory(9);
    kind = gMenu.equipment[gSave.chars[gSave.party[gMenu.member]].weapon].kind & 0xF;
    memFree(gMenu.equipment);
    txt = gStatusTables[1];
    clut = (u8 *)gStatusTables[2];
    end = (u8 *)gStatusTables[3];
    mdl = gStatusTables[4];
    tim = gStatusTables[5];
    txt += (s32)gStatusTables;
    clut += (s32)gStatusTables;
    end += (s32)gStatusTables;
    mdl += (s32)gStatusTables;
    tim += (s32)gStatusTables;
    imagesLoad((void *)(gStatusTables[6] + (s32)gStatusTables), 1, 0x240, 0, 1, 0, 0x1C3);
    gStatusNearest = strtoul(end, &gMenu.end, 0);
    {
        RECT r = { 0x240, 0, 0x40, 0x100 };

        MoveImage2(&r, 0x280, 0);
        timToVram((void *)tim, 0, 0x1C4, 0x2C0, 0);
        setRECT(&r, 0x2E0, 0, 0x10, 0x20);
        MoveImage2(&r, clut[0] + 0x280, clut[1]);
        setRECT(&r, 0x2F0, 0, 0x10, 0x20);
        MoveImage2(&r, clut[2] + 0x280, clut[3]);
    }
    memShrink(gStatusTables, 0xA000);
    taskMemoryMake(0x700, 0);
    size = fileSize(0xC1);
    memNameNext("ELEM RESOURCE");
    gStatusElementFile = memAlloc(size, 0, 6);
    fileLoad(0xC1, gStatusElementFile, 0);
    filesWait(0);
    fileOpen(gStatusElementFile);
    fileUseAll(gStatusElementFile);
    fileDropAfterDraw(gStatusElementFile);
    fileSetDirectory(0xE);
    m = nn * 3 + 4;
    size = fileSize(m);
    memNameNext("WEP PACK");
    gStatusWeaponFile = memAlloc(size, 1, 6);
    fileLoad(m, gStatusWeaponFile, 0);
    filesWait(0);
    sx = gStatusWeaponFile[kind * 2 + 1];
    anim = (u8 *)gStatusWeaponFile[kind * 2 + 2];
    sx += (s32)gStatusWeaponFile;
    anim += (s32)gStatusWeaponFile;
    timToVram((void *)sx, 0x300, 0xFF, 0x2C0, 0);
    if ((kind + 1) * 2 >= gStatusWeaponFile[0]) {
        n = size - gStatusWeaponFile[kind * 2 + 2];
    } else {
        n = gStatusWeaponFile[kind * 2 + 3] - gStatusWeaponFile[kind * 2 + 2];
    }
    memNameNext("WEP KMD DATA");
    p = memAlloc(0x1400, 0, 6);
    memcpy(p, anim, n);
    memFree(gStatusWeaponFile);
    gStatusWeaponFile = p;
    anim = p;
    actorFileToPointers((void *)mdl);
    gMenuActor = actorCreate((void *)mdl, 0);
    actorSetTexture(gMenuActor, 1, 0, 0x240, 0);
    actorSetClut(gMenuActor, 0, 0x1C3);
    actorSetMotionSpeed(gMenuActor, 0x40);
    actorMoveUvDown(gMenuActor);
    actorClearFlags(gMenuActor, ACTOR_SHADOW);
    if (kind == 5) {
        actorSetFlags(gMenuActor, ACTOR_COLOR_LIGHTS);
    }
    if ((gSave.chars[gSave.party[gMenu.member]].status & 0x39) || gSave.chars[gSave.party[gMenu.member]].hp < gSave.chars[gSave.party[gMenu.member]].maxHp / 8) {
        actorStartMotion(gMenuActor, 3, 0);
    } else {
        actorStartMotion(gMenuActor, 0, 0);
    }
    actorUpdateMotion(gMenuActor);
    actorBoneMatrices(gMenuActor);
    actorWorldMatrices(gMenuActor);
    actorSetWeapon(gMenuActor, anim, 0);
    if (menuPortraitOf(gSave.party[gMenu.member]) == 0x32) {
        actorSetWeapon(gMenuActor, anim, 1);
    }
    actorMakeWeapons(gMenuActor, 0);
    gMenuActor->held[0].model->flags = 0;
    modelMoveTexture(gMenuActor->held[0].model, 0x140, -0x100);
    modelSetClut(gMenuActor->held[0].model, 0x300, 0xFF);
    if (gSave.party[gMenu.member] == 0x19 || gSave.party[gMenu.member] == 0x16 || gSave.party[gMenu.member] == 0xB || gSave.party[gMenu.member] == 0x25) {
        gMenuActor->held[0].model->flags = MODEL_HIDDEN;
    }
    gLightDirection.vx = 1000;
    gLightDirection.vy = -700;
    gLightDirection.vz = 300;
    VectorNormalSS(&gLightDirection, &gLightDirection);
    s = strtok((u8 *)txt, "\n");
    gStatusTextLines = 0;
    for (; s != 0; s = strtok(0, "\n")) {
        if (end < s) {
            break;
        }
        gStatusTexts[gStatusTextLines] = s;
        gStatusTextLines++;
        if (gStatusTextLines >= 7) {
            break;
        }
    }
    gParentMatrix = 0;
    menuClearOffsets();
    gMenuBrightness = 0x80;
    gStatusTurns = 1;
    gStatusAngleY = 0;
    gStatusAngleX = 0;
    gStatusDistance = 2000;
    gStatusMotion = 0;
    gStatusShowsText = 1;
    gMenuActor->scale.vx = 0xCCC;
    gStatusCamera.vx = 0;
    gStatusCamera.vy = 0;
    gStatusCamera.vz = 0;
    gMenu.frames = 0;
    gMenu.delay = 0;
    actorPlainOn();
    toolsNotify(1);
    gStatusFinderBefore = gCasterFinder;
    memClear(&gStatusCaster, 0x30);
    gStatusCaster.actor = gMenuActor;
    gStatusCaster.flags &= ~0x80;
    setCasterFinder((BattleCharFunc)statusCharacter);
    if (!(gSave.chars[gSave.party[gMenu.member]].status & 1)) {
        genStop(resourceFind(0xA, 0x313064)); /* "d01" */
        genStop(resourceFind(0xA, 0x323064)); /* "d02" */
    }
    if (!(gSave.chars[gSave.party[gMenu.member]].status & 0x20)) {
        genStop(resourceFind(0xA, 0x657A616B)); /* "kaze" */
    }
    if (!(gSave.chars[gSave.party[gMenu.member]].status & 8)) {
        genStop(resourceFind(0xA, 0x656B6179)); /* "yake" */
    }
    actorCountFaces(gMenuActor, &sa);
    modelCountFaces(gMenuActor->held[0].model, &sb);
    modelCountFaces(gMenuActor->held[0].model, &sc);
    packetBuffersMake(0x9C40, 1);
    ClearOTagR(gDrawBuffers[0].ot, 0x1008);
    ClearOTagR(gDrawBuffers[1].ot, 0x1008);
    gStatusMotionOn = 1;
    gStatusLeaves = 0;
    if (gStatusDistance < gStatusNearest) {
        gStatusDistance = gStatusNearest;
    }
    if (gStatusDistance > 0x960) {
        gStatusDistance = 0x960;
    }
    if (gSave.party[gMenu.member] == 0x29) {
        actorSetMeshFlags(gMenuActor, 3, 1);
        for (i = 0; i < 3; i++) {
            if (gSave.chars[0x29].accessories[i] == 0xC1) {
                actorClearMeshFlags(gMenuActor, 3, 1);
            }
        }
    }
    menuPictureOn();
}

/* Draw the status page of one character. */
void statusDraw(void) {
    s32 x = 0x2A;
    s32 xs[2] = { x, 0xFD };
    s32 ys[6] = { 0x2A, 0xB4, 0xE4, 0x114, 0x12C, 0x144 };
    SVECTOR r;
    MATRIX m1, m2;
    s32 i, y, dy, *p;

    menuDrawMember(0x2A, 0x2A, gMenu.member, 1, gOt + 5);
    if (menuFirstMember() == -1) {
        menuDrawPart(0xE1, 0x172, gMenuWindowParts[0], buttonForAction(0, 4) + 0x7C, gOt + 5, 0, 0x808080);
        menuDrawPart(0x1C9, 0x172, gMenuWindowParts[0], buttonForAction(0, 5) + 0x7C, gOt + 5, 0, 0x808080);
    }
    if (gStatusShowsText) {
        menuDrawPart(0x2A, 0xB4, gMenuWindowParts[0], 0x3F, gOt + 5, 0, 0x808080);
        for (i = 0, y = 0xB4, p = (s32 *)gStatusTexts; i < 7; p++, y += 0x18, i++) {
            menuDrawText((u8 *)*p, x + 0xC, y + 0x10, 0x808080);
        }
    } else {
        menuDrawPart(xs[0], ys[1], gMenuWindowParts[0], 0x31, gOt + 5, 0, 0x808080);
        menuDrawPart(xs[0], ys[2], gMenuWindowParts[0], 0x32, gOt + 5, 0, 0x808080);
        menuDrawPart(xs[0], ys[3], gMenuWindowParts[0], 0x6F, gOt + 5, 0, 0x808080);
        menuDrawName(menuArchiveText(0, gSave.chars[gSave.party[gMenu.member]].weapon), xs[0] + 0x28, ys[1] + 0x10, 0x808080);
        menuDrawName(menuArchiveText(0, gSave.chars[gSave.party[gMenu.member]].armor), xs[0] + 0x28, ys[2] + 0x10, 0x808080);
        for (i = 0; i < 3; i++) {
            dy = i * 24 + 0x10;
            menuDrawName(menuArchiveText(0, gSave.chars[gSave.party[gMenu.member]].accessories[i]), xs[0] + 0x28, ys[3] + dy, 0x808080);
        }
    }
    if (gStatusTurns == 0) {
        menuDrawPart(0x1D6, 0x32, gMenuWindowParts[0], 1, gOt + 5, 0, 0x808080);
        menuDrawPart(0x1BE, 0x4A, gMenuWindowParts[0], buttonForAction(0, 6) + 0xB2, gOt + 5, 0, 0x808080);
        menuDrawPart(0x1BE, 0x53, gMenuWindowParts[0], buttonForAction(0, 7) + 0xB2, gOt + 5, 0, 0x808080);
    }
    r.vx = 0;
    r.vy = -(gStatusAngleY & 0xFFF);
    r.vz = 0;
    RotMatrix(&r, &m1);
    r.vx = -(gStatusAngleX & 0xFFF);
    r.vy = 0;
    r.vz = 0;
    RotMatrix(&r, &m2);
    CompMatrix(&m2, &m1, gCameraMatrix);
    gCameraMatrix->t[0] = gStatusCamera.vx + 0x64;
    gCameraMatrix->t[1] = gStatusCamera.vy + 0x1F4;
    gCameraMatrix->t[2] = gStatusDistance;
    gEyePlace.vx = (rsin(gStatusAngleY) * gStatusDistance) >> 12;
    gEyePlace.vy = (rcos(gStatusAngleY) * gStatusDistance) >> 12;
    gEyePlace.vz = 0;
    gActorCamera = gCameraMatrix;
    actorSetMotionSpeed(gMenuActor, gFrames * 64);
    if (gStatusMotionOn) {
        actorUpdateMotion(gMenuActor);
    }
    if (gStatusEyesShut == 0) {
        if (gStatusBlinkFrames == 0) {
            gStatusEyesShut = 1;
            gStatusBlinkFrames = 4;
        }
    } else if (gStatusBlinkFrames == 0) {
        gStatusEyesShut = 0;
        gStatusBlinkFrames = rand() % 20 + 40;
    }
    gStatusBlinkFrames--;
    menuDrawColumn(0, gOt + 5, 6, 0);
    {
        static const CVECTOR c0 = { 0x80, 0x80, 0x80 }; /* gcc must not share it: probably another source file in the original */
        CVECTOR c = c0;
        VECTOR v = { -1000, -500, 600 };
        u8 unused[8]; /* FAKE: unused stack slot */

        gVertBuffer = gStatusVertBuffer;
        allocVertexBuffer(0x320, 1);
    }
    if (gStatusEyesShut == 0) {
        actorSetTexture(gMenuActor, 1, 0, 0x240, 0);
    } else {
        actorSetTexture(gMenuActor, 1, 0, 0x280, 0);
    }
    gMenuActor->color.r = 0x80;
    gMenuActor->color.g = 0x80;
    gMenuActor->color.b = 0x80;
    shadowOfCharacter(gMenuActor, gOt);
    freeVertexBuffer();
}

/* Run the character status page for one frame; 0 = stay, 1 = left, 2 = next character. */
s32 statusPage(s32 arg) {
    s32 unused[2]; /* FAKE: unused stack slot */
    u8 buf[0x18];
    Character *p;

    gStatusArg = arg;
    __asm__ volatile("move $8, %0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\tmove $29, $8" : : "r"(0x1F8003FC) : "$8", "memory");
    statusDraw();
    __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory");
    if (gMenu.frames) {
        gMenu.frames--;
    }
    if (gMenu.delay) {
        gMenu.delay--;
    }
    if (gStatusTurns) {
        gStatusAngleY += 8;
    } else {
        if (PAD.held & 1) {
            gMenu.frames = 2;
            if (PAD.held & PAD_LEFT) {
                gStatusCamera.vx -= 8;
            }
            if (PAD.held & PAD_RIGHT) {
                gStatusCamera.vx += 8;
            }
            if (PAD.held & PAD_UP) {
                gStatusCamera.vy -= 8;
            }
            if (PAD.held & PAD_DOWN) {
                gStatusCamera.vy += 8;
            }
            if (gStatusCamera.vx < -170) {
                gStatusCamera.vx = -170;
            }
            if (gStatusCamera.vx > 170) {
                gStatusCamera.vx = 170;
            }
            if (gStatusCamera.vy < -170) {
                gStatusCamera.vy = -170;
            }
            if (gStatusCamera.vy > 170) {
                gStatusCamera.vy = 170;
            }
        } else if (PAD.held & 2) {
            gMenu.frames = 2;
            if (PAD.held & PAD_UP) {
                gStatusAngleX -= 0x10;
            }
            if (PAD.held & PAD_DOWN) {
                gStatusAngleX += 0x10;
            }
            if (gStatusAngleX < -0x200) {
                gStatusAngleX = -0x200;
            }
            if (gStatusAngleX > 0) {
                gStatusAngleX = 0;
            }
        } else {
            if (PAD.held & PAD_LEFT) {
                gStatusAngleY -= 0x10;
            }
            if (PAD.held & PAD_RIGHT) {
                gStatusAngleY += 0x10;
            }
            if (PAD.held & PAD_UP) {
                gStatusDistance -= 0x20;
            }
            if (PAD.held & PAD_DOWN) {
                gStatusDistance += 0x20;
            }
        }
        if (PAD.pressed & 0x80) {
            gMenu.frames = 2;
            gStatusMotion++;
            if (gStatusMotion >= 3) {
                gStatusMotion = 0;
            }
            p = &gSave.chars[gSave.party[gMenu.member]];
            if ((((s32)p->status & 0x39) || p->hp < p->maxHp / 8) && gStatusMotion == 0) {
                actorStartMotion(gMenuActor, 3, 0x18);
            } else {
                actorStartMotion(gMenuActor, gStatusMotion, 0x18);
            }
        }
    }
    if (gStatusDistance < gStatusNearest) {
        gStatusDistance = gStatusNearest;
    }
    if (gStatusDistance > 0x960) {
        gStatusDistance = 0x960;
    }
    if (PAD.pressed & 0x10) {
        statusRemoveEffects();
        gMenu.frames = 2;
        if (gStatusTurns) {
            gStatusTurns = 0;
        } else {
            gStatusTurns = 1;
        }
    }
    if (PAD.pressed & PAD_OK) {
        gMenu.frames = 2;
        if (gStatusShowsText) {
            gStatusShowsText = 0;
        } else {
            gStatusShowsText = 1;
        }
    }
    if (menuFirstMember() == -1) {
        if ((PAD.pressed & 4) && gStatusLeaves == 0) {
            gMenu.delay = 4;
            gStatusMotionOn = 0;
            gStatusLeaves = 2;
        }
        if ((PAD.pressed & 8) && gStatusLeaves == 0) {
            gMenu.delay = 4;
            gStatusMotionOn = 0;
            gStatusLeaves = 3;
        }
    }
    if ((PAD.pressed & PAD_CANCEL) && gStatusLeaves == 0) {
        gMenu.delay = 4;
        gStatusMotionOn = 0;
        gStatusLeaves = 1;
    }
    if (gStatusLeaves == 1 && gMenu.delay == 0) {
        menuPlaySound(6);
        setCasterFinder(gStatusFinderBefore);
        actorFreeWeapons(gMenuActor);
        actorFree(gMenuActor);
        memFree(gStatusTables);
        memFree(gStatusWeaponFile);
        fileClose(gStatusElementFile);
        memFree(gStatusElementFile);
        taskMemoryFree();
        menuFirstMemberBack(0);
        menuPortraitsLoad();
        gMenuLeavesPage = 1;
        gMenu.firstPage = 0;
        actorPlainOff();
        toolsNotify(1);
        menuPictureOff();
        return 1;
    }
    if (gStatusLeaves == 2 && gMenu.delay == 0) {
        menuPlaySound(1);
        setCasterFinder(gStatusFinderBefore);
        actorFreeWeapons(gMenuActor);
        actorFree(gMenuActor);
        memFree(gStatusTables);
        memFree(gStatusWeaponFile);
        fileClose(gStatusElementFile);
        memFree(gStatusElementFile);
        taskMemoryFree();
        ResetGraph(1);
        packetBuffersFree();
        packetBuffersMake(0x4650, 1);
        ClearOTagR(gDrawBuffers[0].ot, 0x1008);
        ClearOTagR(gDrawBuffers[1].ot, 0x1008);
        gMenu.member--;
        if (gMenu.member < 0) {
            gMenu.member = gPartyCount - 1;
        }
        statusBeginLoad();
        gMenuLeavesPage = 1;
        menuPictureOff();
        return 2;
    }
    if (gStatusLeaves == 3 && gMenu.delay == 0) {
        menuPlaySound(1);
        setCasterFinder(gStatusFinderBefore);
        actorFreeWeapons(gMenuActor);
        actorFree(gMenuActor);
        memFree(gStatusTables);
        memFree(gStatusWeaponFile);
        fileClose(gStatusElementFile);
        memFree(gStatusElementFile);
        taskMemoryFree();
        ResetGraph(1);
        packetBuffersFree();
        packetBuffersMake(0x4650, 1);
        ClearOTagR(gDrawBuffers[0].ot, 0x1008);
        ClearOTagR(gDrawBuffers[1].ot, 0x1008);
        gMenu.member++;
        if (gMenu.member >= gPartyCount) {
            gMenu.member = 0;
        }
        statusBeginLoad();
        gMenuLeavesPage = 1;
        menuPictureOff();
        return 2;
    }
    if (gDevMachine | gDevEndlessElements) {
        formatText(buf, "%4d", gStatusDistance);
        menuDrawDigitsWhite(0x10, 0x10, buf, gOtFront);
    }
    return 0;
}

/* Item page: start to load the two tables about elements. */
void itemBeginLoad(void) {
    s32 uses;

    fileSetDirectory(9);
    gElements = memAlloc(fileSize(6), 0, 6);
    uses = (s32)memAlloc(fileSize(7), 0, 6);
    gMenuElementUses = (ElementUse *)uses;
    gElementLoads[0].file = 6;
    gElementLoads[1].file = 7;
    gElementLoads[1].dst = (void *)uses;
    gElementLoads[2].dst = 0;
    gElementLoads[0].dst = gElements;
    ((void (*)(FileLoad *, s32, Element *))fileListLoad)(gElementLoads, 0, gElements);
}

/* Put back the part of VRAM that itemPageInit saved. */
void itemRestoreVram(void) {
    RECT r = { 0x3C0, 0, 0x20, 0xE0 };

    LoadImage(&r, gItemVramKept);
    DrawSync(0);
    memFree(gItemVramKept);
}

/* Set up the item page. */
void itemPageInit(void) {
    s32 unused[8]; /* FAKE: unused stack slot */
    RECT r = gElementTextureArea;

    gMenuElementList = memAlloc(0x180, 0, 6);
    fileSetDirectory(9);
    filesWait(0);
    menuClearOffsets();
    gItemVramKept = memAlloc(0x3800, 0, 6);
    setRECT(&r, 0x3C0, 0, 0x20, 0xE0);
    StoreImage(&r, gItemVramKept);
    DrawSync(0);
    gMenu.last[0] = 0xA;
    gMenuBrightness = 0x80;
    gMenu.delay = 2;
    gMenu.last[1] = gPartyCount - 1;
    gMenu.item = 0;
    gMenu.top = 0;
    gMenu.unused2C = 0;
    gMenu.listFrames = 0;
    gMenu.page = 0;
    gMenu.line[1] = 0;
    gMenu.line[0] = 0;
    gMenu.frames = 0;
    gMenu.pageChanges = 0;
    gMenu.nextPage = 0;
    gMenu.count = elementListMake(0, gSave.party[gMenu.member], gMenuElementUses, gElements, gMenuElementList);
}

/* Open the list of characters on the item page. */
void itemOpenCharacters(void) {
    lineListStart(0xE0, 0xC);
    lineListAllNew();
    gItemNamesDrawn = 0;
    gMenu.line[2] = 0;
    gItemListTop = 0;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", gElementTextureArea);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", gLynxName);

static const u8 fmt_801F23BC[] = "%3d";

/* The list of characters on the item page, 12 lines at a time. */
void itemDrawCharacters(s32 a, s32 b) {
    u8 buf[0x10];
    s32 i, z, y;

    menuDrawPart(a, b, gMenuWindowParts[0], 0x8F, gOt + 5, 0, 0x808080);
    menuDrawCursor(a - 8, b + gMenu.line[2] * 20 + 10, 1, gOt + 4);
    if (gItemListTop + 12 < 0x2C) {
        listArrowDraw(a + 0xE5, b + 0xE3, 0, 1, gMenuWindowParts[7]);
    }
    if (gItemListTop > 0) {
        listArrowDraw(a + 0xE5, b + 0x12, 1, 0, gMenuWindowParts[7]);
    }
    for (i = 0; i < 12; i++) {
        if (charIsAvailable(i + gItemListTop) != 0) {
            if (i + gItemListTop == 0 && (gSave.chars[0].element & 0x10)) {
                s32 y = i * 20 + 8;

                menuDrawText(gLynxName, a + 0x10, b + y, 0x808080);
            } else {
                s32 y = i * 20 + 8;

                menuDrawName((u8 *)&gSave.names[i + gItemListTop], a + 0x10, b + y, 0x808080);
            }
            z = i * 20 + 10;
            menuDrawPart(a + 0x74, b + z, gMenuWindowParts[0], 0x8E, gOt + 5, 0, 0x808080);
            formatText(buf, fmt_801F23BC, gSave.chars[i + gItemListTop].hp);
            menuDrawDigitsWhite(a + 0x90, b + z, buf, gOt);
            formatText(buf, fmt_801F23BC, gSave.chars[i + gItemListTop].maxHp);
            menuDrawDigitsWhite(a + 0xC0, b + z, buf, gOt);
        }
    }
    if (gItemNamesDrawn < 12) {
        lineListChange();
        lineListChange();
        if (lineListNext(buf) == 0) {
            gItemNamesDrawn = 12;
        } else {
            gItemNamesDrawn = gItemNamesDrawn + 1;
        }
    }
}

/* Item page: list input, using an item on a character, drawing. */
s32 itemPage(void) {
    u8 buf[8];
    u8 num[8];
    s32 i, j, n, m, d, idx, item, who, x0, y0, x1, y1, px, py, fl, f3, v1, v2, a;

    x0 = 0xFD;
    y0 = 0x1B;
    x1 = 0xFD;
    y1 = 0x14C;
    gMenu.frames++;
    if (gMenu.delay != 0) {
        gMenu.delay--;
    }
    if ((gMenu.page == 0) & (gMenu.frames >= 3)) {
        DrawBuffer *q;

        setRECT(&gDrawBuffers[0].draw.clip, 0xFA, 0, 0x106, 0x1C0);
        q = &gDrawBuffers[1];
        setRECT(&q->draw.clip, 0xFA, 0, 0x106, 0x1C0);
    }
    switch (gMenu.page) {
    case 0:
        if (gMenu.pageChanges == 0) {
            n = gMenu.count;
            if (n < 11) {
                n = 11;
            }
            if ((PAD.repeat & PAD_UP) && gMenu.listFrames >= 13) {
                gMenu.line[gMenu.page]--;
                gMenu.listFrames = 10;
                menuPlaySound(1);
            }
            if ((PAD.repeat & PAD_DOWN) && gMenu.listFrames >= 13) {
                gMenu.line[gMenu.page]++;
                gMenu.listFrames = 10;
                menuPlaySound(1);
            }
            if (gMenu.line[gMenu.page] < 0) {
                gMenu.line[gMenu.page] = 0;
                if (gMenu.listFrames >= 10) {
                    gMenu.listFrames = 0;
                    gMenu.top--;
                }
            } else if (gMenu.line[gMenu.page] > gMenu.last[gMenu.page]) {
                gMenu.line[gMenu.page] = gMenu.last[gMenu.page];
                if (gMenu.listFrames >= 10) {
                    gMenu.listFrames = 0;
                    gMenu.top++;
                }
            }
            if (gMenu.top < 0) {
                gMenu.top = 0;
            } else if (gMenu.top > n - 11) {
                gMenu.top = n - 11;
            }
        }
        break;
    case 1:
        if (PAD.repeat & PAD_UP) {
            gMenu.line[gMenu.page]--;
            menuPlaySound(1);
        }
        if (PAD.repeat & PAD_DOWN) {
            gMenu.line[gMenu.page]++;
            menuPlaySound(1);
        }
        if (PAD.repeat & PAD_LEFT) {
            gMenu.page = 2;
            itemOpenCharacters();
            gItemFirstMember = gSave.party[0];
            menuPlaySound(1);
        }
        if (gMenu.line[gMenu.page] < 0) {
            gMenu.line[gMenu.page] = 0;
        } else if (gMenu.line[gMenu.page] > gMenu.last[gMenu.page]) {
            gMenu.line[gMenu.page] = gMenu.last[gMenu.page];
        }
        break;
    case 2:
        if (PAD.repeat & PAD_UP) {
            gMenu.line[gMenu.page]--;
            menuPlaySound(1);
        }
        if (PAD.repeat & PAD_DOWN) {
            gMenu.line[gMenu.page]++;
            menuPlaySound(1);
        }
        if (gMenu.line[gMenu.page] < 0) {
            gItemListTop--;
            if (gItemListTop < 0) {
                gItemListTop = 0;
            } else {
                gItemNamesDrawn = 0;
                lineListUp();
            }
            gMenu.line[gMenu.page] = 0;
        }
        if (gMenu.line[gMenu.page] >= 12) {
            gItemListTop++;
            if (gItemListTop > 0x20) {
                gItemListTop = 0x20;
            } else {
                gItemNamesDrawn = 0;
                lineListDown();
            }
            gMenu.line[gMenu.page] = 11;
        }
        gSave.party[0] = gItemListTop + gMenu.line[gMenu.page];
        if (PAD.repeat & PAD_RIGHT) {
            gMenu.page = 1;
            gSave.party[0] = gItemFirstMember;
            menuPlaySound(1);
        }
        break;
    }
    if (gMenu.pageChanges != 0) {
        if (gMenu.pageWait == 0) {
            DrawBuffer *q;

            setRECT(&gDrawBuffers[0].draw.clip, 0, 0, 0xFA, 0x1C0);
            q = &gDrawBuffers[1];
            setRECT(&q->draw.clip, 0, 0, 0xFA, 0x1C0);
            a = gMenu.nextPage;
            gMenu.pageChanges = 0;
            gMenu.nextPage = 0;
            gMenu.page = a;
        } else {
            gMenu.pageWait--;
        }
    }
    if ((PAD.pressed & PAD_OK) && gMenu.pageChanges == 0 && gMenu.frames >= 3 && gMenu.listFrames >= 13) {
        if (gMenu.page == 0) {
            if (elemUnderCursor() != 0) {
                menuPlaySound(1);
                gMenu.pageChanges = 1;
                gMenu.nextPage = 1;
                gMenu.pageWait = 2;
            }
        } else {
            idx = (u16)gMenuElementList[gMenu.top + gMenu.line[0]] & 0x3FFF;
            item = gSave.elements[idx];
            if (gMenu.page == 1) {
                who = gSave.party[gMenu.line[1]];
            } else {
                who = gSave.party[0];
            }
            if (charIsAvailable(who) != 0) {
                if (gMenuElementUses[item].icon & 0x40) {
                    if (gSave.chars[who].hp < gSave.chars[who].maxHp) {
                        menuPlaySoundVoices(0x12, 0x40);
                        menuPlaySoundVoices(0x13, 0x80);
                        switch (gMenuElementUses[item].heals & 3) {
                        case 0:
                            gSave.chars[who].hp += 0x32;
                            break;
                        case 1:
                            gSave.chars[who].hp += 0x64;
                            break;
                        case 2:
                            gSave.chars[who].hp += 0xC8;
                            break;
                        }
                        if (gSave.chars[who].hp > gSave.chars[who].maxHp) {
                            gSave.chars[who].hp = gSave.chars[who].maxHp;
                        }
                        if (--gSave.elementCounts[idx] == 0) {
                            gSave.elements[idx] = 0;
                            gMenu.count = elementListMake(0, gSave.party[gMenu.member], gMenuElementUses, gElements, gMenuElementList);
                            gMenu.listFrames = 0;
                            if (gMenu.page == 2) {
                                gSave.party[0] = gItemFirstMember;
                            }
                        } else {
                            gMenu.pageChanges = 1;
                            gMenu.pageWait = 5;
                            gMenu.nextPage = gMenu.page;
                        }
                        gMenu.frames = 0;
                        gMenu.page = 0;
                    } else {
                        menuPlaySound(0x18);
                    }
                } else {
                    if (gSave.chars[who].status & (s32)gElements[item].cures) {
                        menuPlaySoundVoices(0xBE, 0x40);
                        gSave.chars[who].status &= ~(s32)gElements[item].cures;
                        if (--gSave.elementCounts[idx] == 0) {
                            gSave.elements[idx] = 0;
                            gMenu.count = elementListMake(0, gSave.party[gMenu.member], gMenuElementUses, gElements, gMenuElementList);
                            gMenu.listFrames = 0;
                            if (gMenu.page == 2) {
                                gSave.party[0] = gItemFirstMember;
                            }
                        } else {
                            gMenu.pageChanges = 1;
                            gMenu.pageWait = 5;
                            gMenu.nextPage = gMenu.page;
                        }
                        gMenu.frames = 0;
                        gMenu.page = 0;
                    } else {
                        menuPlaySound(0x18);
                    }
                }
            } else {
                menuPlaySound(0x18);
            }
        }
    }
    switch (gMenu.page) {
    case 0:
        if (gMenu.frames < 3) {
            if (gMenu.nextPage != 2) {
                for (i = 0; i < gPartyCount; i++) {
                    menuDrawMember(0x2F, i * 0x84 + 0x1B, i, 1, gOt + 5);
                    menuDrawPortrait(i, i * 72 + 16, 0, gOt + 0xA, 0x404040);
                }
                if (gMenu.pageChanges != 0) {
                    menuDrawCursor(0x1E, gMenu.line[1] * 0x84 + 0x25, 1, gOt + 4);
                }
            } else {
                for (i = 0; i < gPartyCount; i++) {
                    menuDrawPortrait(i, i * 72 + 16, 0, gOt + 0xA, 0x404040);
                }
                if (gMenu.line[2] + gItemListTop == 0 && (gSave.chars[0].element & 0x10)) {
                    menuDrawText(gLynxName, 0x37, 0x23, 0x808080);
                } else {
                    menuDrawName(gSave.names[gMenu.line[2] + gItemListTop].b, 0x37, 0x23, 0x808080);
                }
                menuDrawMember(0x2F, 0x1B, 0, 0x10, gOt + 5);
                itemDrawCharacters(8, 0xA7);
            }
        }
        menuDrawPart(x0, y0, gMenuWindowParts[0], 0xBA, gOt + 5, 0, 0x808080);
        for (i = 0; i < 11; i++) {
            s32 kind = 0;
            s32 col = 0x909090;
            s32 x = x0 + 0x30;
            s32 y = y0 + i * 24 + 0x14;
            s32 yo = i * 24 + 0xF;

            if (gMenu.top + i >= gMenu.count) {
                break;
            }
            if (gMenu.frames < 3) {
                break;
            }
            if (i == gMenu.line[gMenu.page]) {
                col = 0x7A6AA5;
            }
            v1 = gMenuElementList[gMenu.top + i];
            if (v1 != -1) {
                s32 id = v1 & 0x3FFF;
                s32 cnt = gSave.elementCounts[id];
                s32 it = gSave.elements[id];

                if (it != 0) {
                    menuDrawName(menuArchiveText(4, it), x + (0x80 - menuNameWidth(menuArchiveText(4, it))) / 2, y, col);
                    formatText(buf, gFormat2, cnt);
                    menuDrawFontDigits(x + 0x98, y, buf, (s32)(gOt + 5), col);
                    fl = gElements[it].color;
                    for (j = 2; j < 8; j++) {
                        if ((fl >> j) & 1) {
                            kind = j - 2;
                        }
                    }
                    menuDrawPart(x0 + 0x16, y0 + yo, gMenuWindowParts[kind + 1], 3, gOt + 5, 0, 0x707070);
                }
            }
        }
        if (gMenu.frames >= 3) {
            px = x1 + 8;
            py = y1 + 8;
            if (gMenu.top + gMenu.line[gMenu.page] < gMenu.count) {
                v2 = gMenuElementList[gMenu.top + gMenu.line[gMenu.page]];
                if (v2 != -1) {
                    s32 it = gSave.elements[v2 & 0x3FFF];

                    menuDrawName(menuArchiveText(2, it * 3 + 1), px, py + 0x24, 0x808080);
                    menuDrawName(menuArchiveText(2, it * 3 + 2), px, py + 0x36, 0x808080);
                    if (gElements[it].flags & 0x10) {
                        menuDrawText(menuMessage(gMenuTexts, 0xA3), px, py + 0x12, 0x808080);
                    }
                    menuDrawText(gLevelText, px, py, 0x808080);
                    formatText(num, gFormat1, gElements[it].level);
                    menuDrawFontDigits(px + 0x20, py, num, (s32)(gOt + 5), 0x808080);
                    menuDrawPart(px + 0x34, py - 2, gMenuDigits, 1, gOt + 5, 0, 0x808080);
                    menuDrawPart(px + 0x34, py + 4, gMenuDigits, 2, gOt + 5, 0, 0x808080);
                    formatText(num, gFormat1, gElements[it].range & 0xF);
                    menuDrawFontDigits(px + 0x3C, py, num, (s32)(gOt + 5), 0x808080);
                    px = x1 + 0x5C;
                    f3 = gElements[it].target;
                    if ((f3 & 0xC0) == 0xC0) {
                        if (f3 & 0x10) {
                            menuDrawText(menuMessage(gMenuTexts, 0x9F), px, py, 0x808080);
                        } else {
                            menuDrawText(menuMessage(gMenuTexts, 0xA0), px, py, 0x808080);
                        }
                    } else if (f3 & 0x80) {
                        if (f3 & 0x10) {
                            menuDrawText(menuMessage(gMenuTexts, 0x9B), px, py, 0x808080);
                        } else {
                            menuDrawText(menuMessage(gMenuTexts, 0x9D), px, py, 0x808080);
                        }
                    } else {
                        if (f3 & 0x10) {
                            menuDrawText(menuMessage(gMenuTexts, 0x9C), px, py, 0x808080);
                        } else {
                            menuDrawText(menuMessage(gMenuTexts, 0x9E), px, py, 0x808080);
                        }
                    }
                }
            }
            m = gMenu.count;
            if (m < 11) {
                m = 11;
            }
            d = gItemScrollArrow >> 16;
            if (gMenu.top > 0) {
                s32 o = d - 8;

                menuDrawPart(x0 + 0xE8, y0 - o, gMenuWindowParts[7], 5, gOt + 4, 0, 0x808080);
            }
            if (gMenu.top < m - 11) {
                s32 o = d + 0x11C;

                menuDrawPart(x0 + 0xE8, y0 + o, gMenuWindowParts[7], 7, gOt + 4, 0, 0x808080);
            }
            if (gItemScrollArrow > 0x40000) {
                gItemScrollArrow = 0;
            } else {
                gItemScrollArrow += 0x3000;
            }
        }
        if (gMenu.frames >= 5) {
            if (gMenu.listFrames < 11) {
                gMenu.listFrames++;
            } else if (gMenu.listFrames < 13) {
                gMenu.listFrames++;
            }
        }
        menuDrawPart(x1, y1, gMenuWindowParts[0], 0x36, gOt + 5, 0, 0x808080);
        menuDrawCursor(x0 - 2, y0 + gMenu.line[0] * 24 + 0x14, 1, gOt + 4);
        break;
    case 1:
        for (i = 0; i < gPartyCount; i++) {
            menuDrawMember(0x2F, i * 0x84 + 0x1B, i, 1, gOt + 5);
            menuDrawPortrait(i, i * 72 + 16, 0, gOt + 0xA, 0x404040);
        }
        menuDrawCursor(0x1E, gMenu.line[1] * 0x84 + 0x25, 1, gOt + 4);
        menuDrawPart(0x26 - (gItemUseArrow >> 16), 0xE0, gMenuWindowParts[7], 3, gOt + 4, 0, 0x808080);
        if (gItemUseArrow > 0x40000) {
            gItemUseArrow = 0;
        } else {
            gItemUseArrow += 0x3000;
        }
        break;
    case 2:
        for (i = 0; i < gPartyCount; i++) {
            menuDrawPortrait(i, i * 72 + 16, 0, gOt + 0xA, 0x404040);
        }
        if (charIsAvailable(gSave.party[0]) != 0) {
            if (gSave.party[0] == 0 && (gSave.chars[0].element & 0x10)) {
                menuDrawText(gLynxName, 0x37, 0x23, 0x808080);
            } else {
                menuDrawName(gSave.names[gSave.party[0]].b, 0x37, 0x23, 0x808080);
            }
            menuDrawMember(0x2F, 0x1B, 0, 0x10, gOt + 5);
        } else {
            menuDrawPart(0x2F, 0x1B, gMenuWindowParts[0], 0x34, gOt + 5, 0, 0x808080);
        }
        itemDrawCharacters(8, 0xA7);
        menuDrawPart((gItemListArrow >> 16) + 0xF0, 0xE0, gMenuWindowParts[7], 1, gOt + 4, 0, 0x808080);
        if (gItemListArrow > 0x40000) {
            gItemListArrow = 0;
        } else {
            gItemListArrow += 0x3000;
        }
        break;
    }
    if ((PAD.pressed & PAD_CANCEL) && gMenu.delay == 0) {
        menuPlaySound(6);
        if (gMenu.page == 0) {
            memFree(gElements);
            memFree(gMenuElementUses);
            memFree(gMenuElementList);
            gMenu.item = 1;
            menuSetLine(1);
            gMenuLeavesPage = 1;
            gMenu.firstPage = 0;
            return 1;
        }
        if (gMenu.page == 2) {
            gSave.party[0] = gItemFirstMember;
        }
        gMenu.page--;
        gMenu.frames = 0;
    }
    return 0;
}

/* Element page: start to load the tables and the pictures. */
void elemBeginLoad(void) {
    fileSetDirectory(9);
    gElements = memAlloc(fileSize(6), 0, 6);
    gMenuElementUses = memAlloc(fileSize(7), 0, 6);
    gElemFile = memAlloc(fileSize(2), 0, 6);
    gElementLoads[0].file = 2;
    gElementLoads[0].dst = gElemFile;
    gElementLoads[1].file = 6;
    gElementLoads[1].dst = gElements;
    gElementLoads[2].file = 7;
    gElementLoads[2].dst = gMenuElementUses;
    gElementLoads[3].dst = 0;
    fileListLoad(gElementLoads, 0);
}

/* Lowest level of character c's grid that has an open slot. */
s32 elemLowestLevel(s32 c) {
    s32 n = 0;
    s32 i, k;
    u16 *a = gSave.chars[c].gridOpen;
    u16 *b = &gSave.chars[c].grid[0];

    for (i = 0; i < 8; i++) {
        for (k = 0; k < 11; k++) {
            if ((a[i] >> k) & 1) {
                if (!(b[n] & 0x4000)) {
                    return i;
                }
                n++;
            }
        }
    }
}

/* Set up the element page. */
void elemPageInit(void) {
    s32 unused[8]; /* FAKE: unused stack slot */
    RECT a = gElementTextureArea;
    RECT b;
    Resource *r;

    menuLoadFirstPortrait(1);
    menuClearOffsets();
    r = 0;
    menuPortraitKeep(gMenu.member);
    b = gElementVramArea;
    gElemVramKept = memAlloc(0x8000, 1, 6);
    StoreImage2(&b, gElemVramKept);
    while (filesLoading() != 0) {
    }
    fileOpen(gElemFile);
    fileUseAll(gElemFile);
    fileDropAfterDraw(gElemFile);
    while ((r = resourceFindNext(r, 3, 0x69626C65)) != 0) { /* "elbi" */
        gElemSmallGrid = resourceData(r);
    }
    while ((r = resourceFindNext(r, 3, 0x6C706C65)) != 0) { /* "elpl" */
        gElemParts = resourceData(r);
    }
    gMenuElementList = memAlloc(0x182, 0, 6);
    gMenu.last[0] = 10;
    gMenuBrightness = 0x80;
    gMenu.item = 0;
    gMenu.top = 0;
    gMenu.unused2C = 0;
    gMenu.listFrames = 0;
    gMenu.levelFrames = 0;
    gMenu.line[1] = 0;
    gMenu.line[0] = 0;
    gMenu.frames = 0;
    gMenu.count = elementListMake(1, gSave.party[gMenu.member], gMenuElementUses, gElements, gMenuElementList);
    gElemLevel = elemLowestLevel(gSave.party[gMenu.member]);
    gridLevelList(gMenu.member, gElemLevel, gElemLevelNow);
    gridLevelList(gMenu.member, gElemLevel, gElemLevelNext);
    gElemDrawsGrid = 1;
    gElemDrawsList = 1;
    gElemSliding = 0;
    gElemSlide = 0;
    gElemFromGrid = 0;
    gElemFromList = 0;
    gElemListCursorOff = 0;
    gElemGridCursorOff = 0;
    gElemListDelay = 0;
    gElemListWaits = 0;
    gMenu.pageChanges = 0;
    PAD.held = 0;
    PAD.pressed = 0;
    PAD.repeat = 0;
    lineListStart(0x10, 0xB);
    lineListAllNew();
    gElemSwapping = 0;
    gElemQuestion = 0;
    gMenu.page = 0;
    gElemAutoSide = 0;
    SetDispMask(0);
}

/* Leave the element page: put back VRAM, free the memory. */
void elemLeave(void) {
    RECT r = gElementVramArea;

    LoadImage(&r, gElemVramKept);
    DrawSync(0);
    memFree(gElemVramKept);
    memFree(gElements);
    memFree(gMenuElementUses);
    memFree(gMenuElementList);
    fileClose(gElemFile);
    memFree(gElemFile);
}

/* Element under the cursor in the stock, 0: none. */
s32 elemUnderCursor(void) {
    s32 a0 = gMenuElementList[gMenu.top + gMenu.line[0]];

    if (a0 != -1)
        return gSave.elements[a0 & 0x3FFF];
    return 0;
}

/* Element that is being placed or moved, 0: none. */
s32 elemInHand(void) {
    if (gElemFromList != 0) {
        s32 a0 = gMenuElementList[gMenu.top + gMenu.line[0]];

        if (a0 == -1)
            return 0;
        return gSave.elements[a0 & 0x3FFF];
    }
    if (gElemFromGrid != 0) {
        if (gElemSwapping != 0)
            return gElemSwapElement;
        return gElemLevelNow[gMenu.line[1]];
    }
    return 0;
}

/* How many there are of the element under the cursor. */
s32 elemCountUnderCursor(void) {
    s32 a0 = gMenuElementList[gMenu.top + gMenu.line[0]];

    if (a0 != -1)
        return gSave.elementCounts[a0 & 0x3FFF];
    return 0;
}

/* Element on a line of the list. */
s32 elemOnLine(s32 line) {
    line = gMenuElementList[line];
    if (line != -1)
        return gSave.elements[line & 0x3FFF];
    return 0;
}

/* ... and how many there are. */
s32 elemCountOnLine(s32 line) {
    line = gMenuElementList[line];
    if (line != -1)
        return gSave.elementCounts[line & 0x3FFF];
    return 0;
}

/* How many levels up an element can go. */
s32 elemLevelsUp(s32 element) {
    return gElements[element].range & 0xF;
}

/* Level of an element, from 0. */
s32 elemLevel(s32 element) {
    return gElements[element].level - 1;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", gFormat2);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", gLevelText);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", gFormat1);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", gElementVramArea);

/* Take all elements out of character a's grid and put them back in stock. The ones that belong to
 * a character (0x80 and up) stay. */
void elemTakeAll(s32 a) {
    s32 k = 0;
    s32 t[6] = { 3, 6, 7, 2, 5, 4 };
    s32 i, j, n, id;
    u16 v;
    u16 *f = gSave.chars[a].gridOpen;
    u16 *h = gSave.chars[a].grid;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((f[i] >> j) & 1) {
                v = h[k];
                if (!(v & 0x4000)) {
                    id = v & 0x3FFF;
                    if (id != 0 && id < 0x80) {
                        h[k] = v & 0xC000;
                        if (!((gSave.elementsSeen[id >> 3] >> (id & 7)) & 1)) {
                            elementAddOne(id);
                        } else {
                            n = 0;
                            while (n < gridUsesGet(a, k)) {
                                elementAddOne(id);
                                n++;
                            }
                            gridUsesSet(a, k, 0);
                        }
                    }
                }
                k++;
            }
        }
    }
}

/* The small picture of the whole grid: a dot for each slot in the color of its element; the levels
 * where the element in hand can go are lit up. */
void elemDrawSmallGrid(s32 a, s32 b, s32 c, void *d, u32 *e) {
    s32 t[7] = { 3, 6, 7, 2, 5, 4, 9 };
    u16 *p, *q;
    s32 n = 0;
    s32 u, v, i, j, k, m, f, id, col, w;

    p = gSave.chars[gSave.party[gMenu.member]].gridOpen;
    q = gSave.chars[gSave.party[gMenu.member]].grid;
    u = elemLevel(elemInHand());
    v = elemLevelsUp(elemInHand());
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((p[i] >> j) & 1) {
                w = q[n];
                if (!(w & 0x4000)) {
                    col = 0x303030;
                    id = w & 0x3FFF;
                    if (elemInHand() != 0 && i >= u - v && i <= u + v) {
                        col = 0x4040A0;
                    }
                    if (i == c) {
                        col = 0xA0A0A0;
                    }
                    if (id != 0) {
                        if (gElements[id].flags & 0x200) {
                            m = gSave.chars[gSave.party[gMenu.member]].element;
                        } else {
                            m = gElements[id].color;
                        }
                        for (k = 2; k < 8; k++) {
                            if ((m >> k) & 1) {
                                f = k - 2;
                            }
                        }
                        if ((m & 0xFC) == 0xFC) {
                            f = 6;
                        }
                        menuDrawPart(i * 18 + a, b + j * 9, d, t[f], e, 0, col);
                    } else {
                        menuDrawPart(i * 18 + a, b + j * 9, d, 8, e, 0, col);
                    }
                }
                n++;
            }
        }
    }
}

/* Flag every element slot of character c that is no longer unlocked. */
void elemLockPlaces(s32 c) {
    s32 n = 0;
    s32 i, k;
    s32 z = c * 204;
    u16 *p = gSave.chars[0].gridOpen;
    u16 *b = (u16 *)(z + (s32)&gSave.chars[0].grid[0]);
    u16 *k0, *a;

    for (i = 0, k0 = &gSave.gridOpen[c * 8], a = (u16 *)(z + (s32)p); i < 8; k0++, i++, a++) {
        for (k = 0; k < 11; k++) {
            if ((*a >> k) & 1) {
                if (!((*k0 >> k) & 1)) {
                    b[n] |= 0x4000;
                }
                n++;
            }
        }
    }
}

/* Highest level of character c's grid that has an open slot. */
s32 elemHighestLevel(s32 c) {
    s32 n = 0;
    s32 r = 0;
    s32 i, k;
    u16 *a = &gSave.chars[c].gridOpen[0];
    u16 *b = &gSave.chars[c].grid[0];

    for (i = 0; i < 8; i++) {
        for (k = 0; k < 11; k++) {
            if ((a[i] >> k) & 1) {
                if (!(b[n] & 0x4000)) {
                    r = i;
                }
                n++;
            }
        }
    }
    return r;
}

/* Can this character use the element? */
s32 elemCanUse(s32 character, s32 element) {
    s32 r = 0;

    if (character < 32) {
        r = (gMenuElementUses[element].users[0] >> character) & 1;
    } else if ((gMenuElementUses[element].users[1] >> (character - 32)) & 1) {
        r = 1;
    }
    if (gElements[element].flags < 0 && gElements[element].color != gSave.chars[character].element)
        r = 0;
    return r;
}

/* Can element i go in a slot of level n? The range has levels up in its low half, down in its high half. */
s32 elemFitsLevel(s32 i, s32 n) {
    if (i != 0) {
        s32 m = gElements[i].level;
        u8 v = gElements[i].range;

        if (n + 1 < m - (v >> 4) || m + (v & 0xF) < n + 1) {
            return 0;
        }
    }
    return 1;
}

/* How many of an element there are in the grid of character c. */
s32 elemCountInGrid(s16 c, s16 id) {
    s32 n = 0;
    s32 r = 0;
    s32 i, k;
    u16 *a = &gSave.chars[c].gridOpen[0];
    u16 *b = &gSave.chars[c].grid[0];

    for (i = 0; i < 8; i++) {
        for (k = 0; k < 11; k++) {
            if ((a[i] >> k) & 1) {
                if (!(b[n] & 0x4000) && (b[n] & 0x3FFF) == id) {
                    r++;
                }
                n++;
            }
        }
    }
    return r;
}

/* How good element b is for character a, for filling the grid: 10 more for the character's own color,
 * 10 less for the opposite one, and another value for the second one of a kind. No third one. */
s32 elemFillValue(s16 a, s16 b) {
    s32 n = 0;
    u32 r;
    s32 t;

    if (b == 0) {
        return -200;
    }
    r = elemCountInGrid(a, b);
    switch (gSave.chars[a].element & 0xFC) {
    case 0x4:
        t = gElements[b].color;
        if (t & 0x4) {
            n = 10;
        }
        if (t & 0x40) {
            n = -10;
        }
        break;
    case 0x8:
        t = gElements[b].color;
        if (t & 0x8) {
            n = 10;
        }
        if (t & 0x10) {
            n = -10;
        }
        break;
    case 0x10:
        t = gElements[b].color;
        if (t & 0x10) {
            n = 10;
        }
        if (t & 0x8) {
            n = -10;
        }
        break;
    case 0x20:
        t = gElements[b].color;
        if (t & 0x20) {
            n = 10;
        }
        if (t & 0x80) {
            n = -10;
        }
        break;
    case 0x40:
        t = gElements[b].color;
        if (t & 0x40) {
            n = 10;
        }
        if (t & 0x4) {
            n = -10;
        }
        break;
    case 0x80:
        t = gElements[b].color;
        if (t & 0x80) {
            n = 10;
        }
        if (t & 0x20) {
            n = -10;
        }
        break;
    }
    if (r == 0) {
        return gMenuElementUses[b].value[0] + n;
    }
    if (r == 1) {
        if (gElements || r) {
            return gMenuElementUses[b].value[1] + n;
        } else {
            return gMenuElementUses[b].value[1] + n;
        }
    }
    return -100;
}

/* Sort list b by value, largest first. */
void elemFillSort(s16 a, s16 b) {
    s32 i, j;
    s16 u, v;
    s32 x, y;
    s16 t;

    for (i = 0; i < gElemFillCounts[b] - 1; i++) {
        for (j = i; j < gElemFillCounts[b]; j++) {
            u = elemOnLine(gElemFillLists[b][i]);
            v = elemOnLine(gElemFillLists[b][j]);
            x = elemFillValue(a, u);
            y = elemFillValue(a, v);
            if (x < y) {
                t = gElemFillLists[b][i];
                gElemFillLists[b][i] = gElemFillLists[b][j];
                gElemFillLists[b][j] = t;
            }
        }
    }
}

/* Sort the stock into a list for each level. */
void elemFillMakeLists(void) {
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        u16 v = elemOnLine(i);

        if ((u16)(v - 1) < 0x7F) {
            s32 k = gElements[(s16)v].level - 1;

            if (k >= 0) {
                gElemFillLists[k][gElemFillCounts[k]] = i;
                gElemFillCounts[k]++;
            }
        }
    }
}

/* Find an element that fits slot level b, searching neighbouring levels if c is set. */
s16 elemFillFind(s16 a, s16 b, s16 c) {
    s32 d = 0;
    s32 n = d;
    s32 idx = b;
    s32 i, k;
    s16 v;

    do {
        for (i = 0; i < gElemFillCounts[idx]; i++) {
            v = elemOnLine(gElemFillLists[idx][i]);
            if (elemCanUse(a, v) != 0 && elemFitsLevel(v, b) != 0) {
                k = 5;
                if (!(gElements[v].flags & 0x30)) {
                    k = 1;
                }
                if (elemCountOnLine(gElemFillLists[idx][i]) >= k && elemCountInGrid(a, v) < 2) {
                    return v;
                }
            }
        }
        if (c == 0) {
            break;
        }
        do {
            if (d == 0) {
                d = 1;
                n += d;
            } else if (d == 1) {
                d = -1;
            } else if (d == -1) {
                d = 1;
                n += d;
            }
            idx = b + d * n;
            if (idx >= 0 && idx < 8) {
                break;
            }
            if (n >= 9) {
                return 0;
            }
        } while (1);
    } while (1);
    return 0;
}

/* Fill the empty slots of level lv; f: also with elements of other levels. */
s32 elemFillLevel(s16 a, s16 lv, s16 f) {
    s32 n = 0;
    s32 i, j, k;
    s16 r;
    u16 *p, *q;

    elemLevel(r);
    elemLevelsUp(r);
    p = gSave.chars[a].gridOpen;
    q = gSave.chars[a].grid;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((p[i] >> j) & 1) {
                if (!(q[n] & 0x4000) && i == lv && !(q[n] & 0x3FFF)) {
                    ((void (*)(s32, s32))elemFillSort)(a, i); /* called as if their arguments were s32 */
                    r = ((s16 (*)(s32, s32, s16))elemFillFind)(a, i, f);
                    if (r != 0) {
                        q[n] |= r;
                        if (!(gElements[r].flags & 0x30)) {
                            elementTakeOne(r);
                        } else {
                            for (k = 0; k < 5; k++) {
                                if (elementTakeOne(r) == 0) {
                                    break;
                                }
                            }
                            gridUsesSet(a, n, k);
                        }
                    }
                }
                n++;
            }
        }
    }
    return 0;
}

/* Fill the grid of the character on this page; a == 0: empty it first. High levels go first, and
 * elements of other levels only get what is left. */
void elemFillCharacter(s32 a) {
    s32 i, n;

    for (i = 0; i < 8; i++) {
        gElemFillLists[i] = memAlloc(0x100, 0, 6);
        gElemFillCounts[i] = 0;
    }
    n = gSave.party[gMenu.member];
    if (a == 0) {
        elemTakeAll(n);
        gMenu.count = elementListMake(1, n, gMenuElementUses, gElements, gMenuElementList);
    }
    elemFillMakeLists();
    for (i = 7; i >= 0; i--) {
        elemFillLevel(n, i, 0);
    }
    for (i = 7; i >= 0; i--) {
        elemFillLevel(n, i, 1);
    }
    for (i = 0; i < 8; i++) {
        memFree(gElemFillLists[i]);
    }
    menuPlaySound(0x17);
}

/* The same for the whole party: each level goes around all three members, so that they share. */
void elemFillParty(s32 a) {
    s32 i, j, c;

    for (i = 0; i < 8; i++) {
        gElemFillLists[i] = memAlloc(0x100, 0, 6);
        gElemFillCounts[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        c = gSave.party[i];
        if (a == 0 && c != 0xFF) {
            elemTakeAll(c);
        }
    }
    c = gSave.party[0];
    gMenu.count = elementListMake(1, c, gMenuElementUses, gElements, gMenuElementList);
    elemFillMakeLists();
    for (i = 7; i >= 0; i--) {
        for (j = 0; j < 3; j++) {
            c = gSave.party[j];
            if (c != 0xFF) {
                elemFillLevel(c, i, 0);
            }
        }
    }
    for (i = 7; i >= 0; i--) {
        for (j = 0; j < 3; j++) {
            c = gSave.party[j];
            if (c != 0xFF) {
                elemFillLevel(c, i, 1);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        memFree(gElemFillLists[i]);
    }
    menuPlaySound(0x17);
}

/* Put the first three letters of Razzly's name before "-Star", "-Heart" or "-Flower", so these
 * elements follow the name that the player chose. */
void elemRazzlyName(u8 *s) {
    u8 a[8];
    u8 b[0x18];
    u8 c[0x20];

    do {
        a[0] = 0x81;
        a[1] = 0;
        strcpy(b, gSave.names[0xD].b);
        b[3] = 0;
        strcpy(c, a);
    } while (0);
    strcat(c, b);
    strcat(c, s);
    strcpy(s, c);
}

/* Show the list on the right again: only that part is drawn for some frames. */
void elemShowList(void) {
    gMenu.listFrames = 0xB;
    gElemDrawsList = 1;
    gElemDrawsGrid = 0;
    setRECT(&gDrawBuffers[0].draw.clip, 0xFA, 0, 0x106, 0x1C0);
    setRECT(&gDrawBuffers[1].draw.clip, 0xFA, 0, 0x106, 0x1C0);
    gMenu.pageChanges = 1;
    gMenu.nextPage = 1;
    gMenu.pageWait = 5;
}

/* Do elemShowList after three frames. */
void elemShowListLater(void) {
    gElemListDelay = 3;
    gElemListWaits = 1;
}

/* ... count them. */
void elemShowListCount(void) {
    if (gElemListWaits != 0) {
        if (gElemListDelay == 0) {
            gElemListWaits = 0;
            elemShowList();
        } else {
            gElemListDelay--;
        }
    }
}

/* The next level that has slots, from this one down (up == 0) or up, around the end. */
s32 elemNextLevel(s32 level, s32 up) {
    switch (up) {
    case 0:
        while (1) {
            if (gridLevelList(gMenu.member, level, gElemLevelNext) != 0)
                return level;
            if (--level < 0)
                level = 7;
        }
    case 1:
        while (1) {
            if (gridLevelList(gMenu.member, level, gElemLevelNext) != 0)
                return level;
            if (++level >= 8)
                level = 0;
        }
    }
    return level;
}

/* Go to a level of the grid; direction: which way to turn the page. */
void elemGoToLevel(s32 level, s32 direction) {
    s32 old = gElemLevel;

    gElemLevel = level;
    if (level != old) {
        gElemSliding = 1;
        gElemSlideStep = direction;
        menuPlaySound(0xC);
    } else {
        gridLevelList(gMenu.member, level, gElemLevelNow);
        menuPlaySound(1);
        gElemGridEntered = 1;
    }
    gMenu.pageChanges = 1;
    gMenu.nextPage = 1;
    gMenu.pageWait = 2;
    gMenu.levelFrames = 0;
}

const u8 gFormatLevel[4] = "%d\0\n"; /* text goes on after the terminator */

/* Draw the element list of the open character's grid column. */
void elemDrawLevel(void) {
    u8 lv[0x10];
    u8 name[0x70];
    s32 i, j, kind, x, y, pos, x2, y2, col, id, w, diff, cx, n, tens, ones, flags, k, yo, lvl, c, r, kk;
    Menu *p;

    if (gElemDrawsGrid == 0) {
        return;
    }
    if (menuFirstMember() == -1) {
        menuDrawPart(0x14, 0x195, gMenuWindowParts[0], buttonForAction(0, 4) + 0x7C, gOt + 5, 0, 0x808080);
        menuDrawPart(0xC6, 0x195, gMenuWindowParts[0], buttonForAction(0, 5) + 0x7C, gOt + 5, 0, 0x808080);
    }
    if (gMenu.member == 0) {
        menuDrawPortrait(3, 0x10, 0, gOt + 0xA, 0x404040);
    } else if (gMenu.member >= 0) {
        if (gMenu.member < 3) {
            menuDrawPortrait(gMenu.member, 0x10, 0, gOt + 0xA, 0x404040);
        }
    }
    formatText(lv, gFormatLevel, gElemLevel + 1);
    menuDrawPart(gElemGridX, gElemGridY, gMenuWindowParts[0], 0x38, gOt + 5, 0, 0x808080);
    menuDrawDigitsWhite(gElemGridX + 0x5C, gElemGridY - 2, lv, gOt + 5);
    elemDrawSmallGrid(gElemGridX + 0x28, gElemGridY + 0x12, gElemLevel, gElemSmallGrid, gOt + 5);
    for (i = 0; i < 11; i++) {
        kind = 0;
        yo = i * 24 + 0xF;
        x = gElemGridX + 0xC + gElemSlide;
        y = gElemGridY + yo + 0x6E;
        y2 = gElemGridY + yo + 0x73;
        r = gridPlaceIndex(gMenu.member, gElemLevel, i);
        kk = gMenu.page;
        x2 = x + 0x18;
        col = 0x909090;
        pos = r;
        if (i == gMenu.line[kk] && gElemGridCursorOff == 0) {
            col = 0x7A6AA5;
        }
        id = gElemLevelNow[i];
        if (id == 0) {
            menuDrawLineFrame(x, y, gOt + 5);
        }
        if (id > 0) {
            if (gElemFromList && elemFitsLevel(elemUnderCursor(), gElemLevel) == 0) {
                col = 0x404041;
            }
            if (gElemSwapping && elemFitsLevel(id, gElemSwapLevel) == 0) {
                col = 0x404041;
            }
            if (gElements[gSave.chars[gSave.party[gMenu.member]].grid[pos] & 0x3FFF].flags & 0x200) {
                col = 0x404041;
            }
            if (gElemSliding == 0 && gMenu.levelFrames >= i) {
                strcpy(name, menuArchiveText(4, id));
                if (id >= 0xC7 && id <= 0xC9) {
                    elemRazzlyName(name);
                }
                w = menuNameWidth(name);
                lvl = gElements[id].level - 1;
                diff = gElemLevel - lvl;
                if (id == 0xEE) {
                    diff = 0;
                }
                if (diff) {
                    k = 1;
                    if (diff < 0) {
                        k = 2;
                    }
                    w += 0x10;
                    cx = x2 + (0x80 - w) / 2;
                    cx += w;
                    menuDrawPart(cx - 0x10, y2, gMenuDigits, k, gOt + 5, 0, col);
                    menuDrawPart(cx - 8, y2, gMenuDigits, (diff >= 0) ? (diff + 2) : (-diff + 2), gOt + 5, 0, col);
                }
                if ((gElements[id].flags & 0x30) == 0x10) {
                    n = gridUsesGet(gSave.party[gMenu.member], pos);
                    tens = n / 10;
                    ones = n - tens * 10;
                    menuDrawPart(x2 + 0x80, y2, gMenuDigits, 0xA, gOt + 4, 0, col);
                    if (tens) {
                        menuDrawPart(x2 + 0x88, y2, gMenuDigits, tens + 0xB, gOt + 4, 0, col);
                    }
                    menuDrawPart(x2 + 0x90, y2, gMenuDigits, ones + 0xB, gOt + 4, 0, col);
                }
                menuDrawName(name, x2 + (0x80 - w) / 2, y2, col);
            }
            if (gElements[id].flags & 0x200) {
                flags = gSave.chars[gSave.party[gMenu.member]].element;
            } else {
                flags = gElements[id].color;
            }
            for (j = 2; j < 8; j++) {
                if ((flags >> j) & 1) {
                    kind = j - 2;
                }
            }
            if ((flags & 0xFC) == 0xFC) {
                kind = 7;
            }
            c = col;
            if (c == 0x7A6AA5) { /* FAKE: both arms give the same color */
                c = 0x808080;
            } else {
                c = 0x808080;
            }
            menuDrawPart(x, y, gMenuWindowParts[kind + 1], 3, gOt + 5, 0, c);
        }
    }
    if (gMenu.levelFrames < 11) {
        gMenu.levelFrames++;
    }
    p = &gMenu;
    do { /* FAKE: scheduling barrier */
    } while (0);
    if (p->page && gElemGridCursorOff == 0 && gElemSliding == 0) {
        if (gElemSwapping) {
            menuDrawCursorLeft(gElemListX - 0x2A, gElemListY + p->line[1] * 24 + 0x7C, 1, gOt + 4);
            if (gElemLevel == gElemSwapLevel) {
                menuDrawCursorFaint(gElemListX - 0x30, gElemListY + p->line[2] * 24 + 0x82, 1, gOt + 4);
            }
        } else {
            menuDrawCursorLeft(gElemListX - 0x30, gElemListY + p->line[1] * 24 + 0x82, 1, gOt + 4);
        }
    }
}

/* Room for a name and the space behind it. */
static __inline__ s32 wd(s32 w) {
    return w + 0x10;
}

/* Draw the element page: the grid, the stock, and the text about the element. */
void elemDraw(void) {
    u8 buf[8];
    u8 name[0x20];
    u8 num[0x20];
    u8 tmp[0x90];
    s32 j2, c2, w2, w4, lvl, f2, f3, k2, i, j, kind, x, y, col, c, idx, y2, px, py, eid, id, n, lv, flags, k, d;
    u8 *s3;

    if (gElemSideArrow > 0x40000) {
        gElemSideArrow = 0;
    } else {
        gElemSideArrow += 0x3000;
    }
    if (gElemDrawsList != 0) {
        menuDrawPart(gElemListX, gElemListY, gMenuWindowParts[0], 0x35, gOt + 5, 0, 0x808080);
        for (i = 0; i < 11; i++) {
            kind = 0;
            x = gElemListX + 0x30;
            y2 = i * 24 + 0x16;
            y = gElemListY + i * 24 + 0x14;
            col = 0x909090;
            if (gMenu.top + i >= gMenu.count) {
                break;
            }
            if (i == gMenu.line[0] && gElemListCursorOff == 0) {
                col = 0x7A6AA5;
            }
            if (gMenu.top + i < 2) {
                s32 ya = i * 24 + 0xF;

                idx = gMenu.top + i;
                menuDrawLineFrame(gElemListX + 0x16, gElemListY + ya, gOt + 5);
                if (gMenu.top + i == 0 || gElemAutoSide != 0) {
                    if (gElemListCursorOff != 0 || gElemFromGrid != 0) {
                        col = 0x404040;
                    }
                }
                if (gElemAutoSide != 0) {
                    menuDrawText(gElemFillTexts[idx], x + (0x80 - menuTextWidth(gElemFillTexts[idx])) / 2, y, col);
                } else {
                    menuDrawText(gElemRemoveTexts[idx], x + (0x80 - menuTextWidth(gElemRemoveTexts[idx])) / 2, y, col);
                }
                if (gElemListCursorOff == 0) {
                    s32 h = gElemSideArrow >> 16;

                    if (gElemAutoSide != 0) {
                        s32 o = h - 0x22;

                        menuDrawPart(gElemListX - o, gElemListY + y2, gMenuWindowParts[7], 3, gOt + 4, 0, 0x808080);
                    } else {
                        s32 o = h + 0xBE;

                        menuDrawPart(gElemListX + o, gElemListY + y2, gMenuWindowParts[7], 1, gOt + 4, 0, 0x808080);
                    }
                }
            } else {
                id = elemOnLine(gMenu.top + i);
                if (id > 0) {
                    if (elemCanUse(gSave.party[gMenu.member], id) == 0) {
                        col = 0x404041;
                    }
                    if (gElemFromGrid != 0 && gElemSwapping == 0 && elemFitsLevel(id, gElemLevel) == 0) {
                        col = 0x404041;
                    }
                    if (elemHighestLevel(gSave.party[gMenu.member]) < elemLevel(id) - elemLevelsUp(id)) {
                        col = 0x404041;
                    }
                    if (elemLowestLevel(gSave.party[gMenu.member]) > elemLevel(id) + elemLevelsUp(id)) {
                        col = 0x404041;
                    }
                    formatText(buf, gFormat2, elemCountOnLine(gMenu.top + i));
                    menuDrawFontDigits(x + 0x98, y, buf, (s32)(gOt + 5), col);
                    strcpy(name, menuArchiveText(4, id));
                    if (id >= 0xC7 && id <= 0xC9) {
                        elemRazzlyName(name);
                    }
                    w2 = menuNameWidth(name);
                    menuDrawName(name, x + (0x80 - w2) / 2, y, col);
                    flags = gElements[id].color;
                    for (j = 2; j < 8; j++) {
                        if ((flags >> j) & 1) {
                            kind = j - 2;
                        }
                    }
                    if ((flags & 0xFC) == 0xFC) {
                        kind = 7;
                    }
                    c = col;
                    if (c == 0x7A6AA5) { /* FAKE: both arms give the same color */
                        c = 0x808080;
                    } else {
                        c = 0x808080;
                    }
                    {
                        s32 yb = i * 24 + 0xF;

                        menuDrawPart(gElemListX + 0x16, gElemListY + yb, gMenuWindowParts[kind + 1], 3, gOt + 5, 0, c);
                    }
                }
            }
        }
        px = gElemInfoX + 8;
        py = gElemInfoY + 8;
        if (gMenu.page == 0) {
            eid = elemUnderCursor();
        } else {
            eid = gElemLevelNow[gMenu.line[gMenu.page]];
        }
        if (gElemWasPut != 0) {
            eid = gElemLevelNow[gMenu.line[1]];
        }
        if (gMenu.frames >= 0x1A && gMenu.pageChanges == 0 && gMenu.page == 0 && (gElemQuestion != 0 || gMenu.top + gMenu.line[0] < 2)) {
            if (gMenu.listFrames >= 0xF) {
                if (gElemQuestion == 0) {
                    k = gElemAutoSide * 2 + gMenu.top + gMenu.line[0];
                } else {
                    k = gElemQuestion + 3;
                }
                if (gElemQuestion == 1) {
                    menuDrawText(menuMessage(gMenuTexts, 0x86), px, py, 0x808080);
                } else if (gElemQuestion == 4) {
                    menuDrawText(menuMessage(gMenuTexts, 0x4D), px, py, 0x808080);
                } else if (gElemQuestion == 2 || gElemQuestion == 3) {
                    if (gSave.party[gMenu.member] == 0 && (gSave.chars[0].element & 0x10)) {
                        menuDrawText(gLynxName, px + 0x14, py, 0x808080);
                        menuDrawText(menuMessage(gMenuTexts, 0x4B), px + wd(menuTextWidth(gLynxName)), py, 0x808080);
                    } else {
                        u8 *nm = gSave.names[gSave.party[gMenu.member]].b;

                        menuDrawName(nm, px + 0x14, py, 0x808080);
                        menuDrawText(menuMessage(gMenuTexts, 0x4B), px + wd(menuNameWidth(nm)), py, 0x808080);
                    }
                    if (menuFirstMember() != -1) {
                        menuDrawText(menuMessage(gMenuTexts, 0x4C), px + 0x14, py + 0x24, 0x404040);
                    } else {
                        menuDrawText(menuMessage(gMenuTexts, 0x4C), px + 0x14, py + 0x24, 0x808080);
                    }
                } else {
                    menuDrawText(menuMessage(gMenuTexts, k + 0x47), px, py, 0x808080);
                }
            }
        } else if (eid > 0) {
            menuDrawName(menuArchiveText(2, eid * 3 + 1), px, py + 0x24, 0x808080);
            menuDrawName(menuArchiveText(2, eid * 3 + 2), px, py + 0x36, 0x808080);
            if (gElements[eid].flags < 0) {
                f2 = gElements[eid].color;
                for (j2 = 2; j2 < 8; j2++) {
                    if ((f2 >> j2) & 1) {
                        lv = j2 - 2;
                    }
                }
                if ((f2 & 0xFC) == 0xFC) {
                    lv = 7;
                }
                menuDrawText(menuMessage(gMenuTexts, 0xA4), px, py + 0x12, 0x808080);
                s3 = menuMessage(gMenuTexts, lv + 0xA5);
                w4 = menuTextWidth(menuMessage(gMenuTexts, 0xA4));
                menuDrawText(s3, px + w4, py + 0x12, 0x808080);
            } else if (gElements[eid].flags & 0x10) {
                menuDrawText(menuMessage(gMenuTexts, 0xA3), px, py + 0x12, 0x808080);
            }
            if (eid == 0xEE) {
                lvl = 5;
            } else {
                lvl = gElements[eid].level;
            }
            menuDrawText(gLevelText, px, py, 0x808080);
            formatText(num, gFormat1, lvl);
            menuDrawFontDigits(px + 0x20, py, num, (s32)(gOt + 5), 0x808080);
            menuDrawPart(px + 0x34, py - 2, gMenuDigits, 1, gOt + 5, 0, 0x808080);
            menuDrawPart(px + 0x34, py + 4, gMenuDigits, 2, gOt + 5, 0, 0x808080);
            formatText(num, gFormat1, gElements[eid].range & 0xF);
            menuDrawFontDigits(px + 0x3C, py, num, (s32)(gOt + 5), 0x808080);
            px = gElemInfoX + 0x5C;
            f3 = gElements[eid].target;
            if (f3 & 4) {
                menuDrawText(menuMessage(gMenuTexts, 0xA1), px, py, 0x808080);
            } else if ((f3 & 0xC0) == 0xC0) {
                if (f3 & 0x10) {
                    menuDrawText(menuMessage(gMenuTexts, 0x9F), px, py, 0x808080);
                } else {
                    menuDrawText(menuMessage(gMenuTexts, 0xA0), px, py, 0x808080);
                }
            } else if (f3 & 0x80) {
                if (f3 & 0x10) {
                    menuDrawText(menuMessage(gMenuTexts, 0x9B), px, py, 0x808080);
                } else {
                    menuDrawText(menuMessage(gMenuTexts, 0x9D), px, py, 0x808080);
                }
            } else {
                if (f3 & 0x10) {
                    menuDrawText(menuMessage(gMenuTexts, 0x9C), px, py, 0x808080);
                } else {
                    menuDrawText(menuMessage(gMenuTexts, 0x9E), px, py, 0x808080);
                }
            }
        }
        n = gMenu.count;
        if (n < 11) {
            n = 11;
        }
        d = gElemScrollArrow >> 16;
        if (gMenu.top > 0) {
            s32 yb = gElemListY;
            s32 o = d - 8;

            menuDrawPart(gElemListX + 0xE8, yb - o, gMenuWindowParts[7], 5, gOt + 4, 0, 0x808080);
        }
        if (gMenu.top < n - 11) {
            s32 yb = gElemListY;
            s32 o = d + 0x11C;

            menuDrawPart(gElemListX + 0xE8, yb + o, gMenuWindowParts[7], 7, gOt + 4, 0, 0x808080);
        }
        if (gElemScrollArrow > 0x40000) {
            gElemScrollArrow = 0;
        } else {
            gElemScrollArrow += 0x3000;
        }
        if (gMenu.listFrames < 11) {
            k2 = gMenu.listFrames;
            if (lineListChange() == 1) {
                k2 = 0;
            }
            if (lineListChange() == 2) {
                k2 = 10;
            }
            elemOnLine(gMenu.top + k2);
            if (lineListNext(tmp) == 0) {
                gMenu.listFrames = 11;
            } else {
                gMenu.listFrames++;
            }
        } else if (gMenu.listFrames < 0xF) {
            if (gMenu.pageChanges != 0 && gMenu.page == 0) {
            } else if (gMenu.frames >= 0x1A && gMenu.pageChanges == 0 && gMenu.page == 0 && (gElemQuestion != 0 || gMenu.top + gMenu.line[0] < 2)) {
            } else if (gMenu.page == 0) {
                elemUnderCursor();
            }
            gMenu.listFrames++;
        }
        if (gElemQuestion != 0) {
            switch (gElemQuestion) {
            case 1:
                menuDrawCursor(gElemInfoX + 0x10, gElemInfoY + gMenu.line[3] * 18 + 0x1E, 1, gOt + 4);
                menuDrawCursor(gElemListX - 2, gElemListY + gMenu.line[0] * 24 + 0x14, 0, gOt + 4);
                break;
            case 2:
            case 3:
                menuDrawCursor(gElemInfoX + 4, gElemInfoY + gMenu.line[3] * 36 + 8, 1, gOt + 4);
                menuDrawCursor(gElemListX - 2, gElemListY + gMenu.line[0] * 24 + 0x14, 0, gOt + 4);
                break;
            case 4:
                menuDrawCursor(gElemInfoX + 4, gElemInfoY + gMenu.line[3] * 18 + 0x1E, 1, gOt + 4);
                menuDrawCursor(gElemListX - 2, gElemListY + gMenu.line[0] * 24 + 0x14, 0, gOt + 4);
                break;
            }
        } else if ((gMenu.page == 0 && gElemListCursorOff == 0) || gElemFromList != 0) {
            menuDrawCursor(gElemListX - 2, gElemListY + gMenu.line[0] * 24 + 0x14, 1, gOt + 4);
        }
        menuDrawPart(gElemInfoX, gElemInfoY, gMenuWindowParts[0], 0x36, gOt + 5, 0, 0x808080);
    }
    c2 = 0x808080;
    if (gMenu.page != 0 || gElemListCursorOff != 0 || gElemSliding != 0 || gMenu.pageChanges != 0) {
        c2 = 0x404040;
    }
    menuDrawPart(gElemListX + 0x84, gElemListY + 0x11C, gMenuWindowParts[0], buttonForAction(0, 3) + 0x7C, gOt + 5, 0, c2);
    menuDrawPart(gElemListX, gElemListY, gMenuWindowParts[0], 0x68, gOt + 5, 0, c2);
}

/* Draw the side column of the element page. */
void elemDrawColumn(void) {
    menuDrawColumn(0, gOt + 5, 1, 3);
}

/* Element allocation page: grid and list cursors, page turning, placing, swapping and removing Elements. */
s32 elemPage(void) {
    s32 i, j, n, k, a, b, item, id, lo, hi, tmp, cnt;
    u16 *p;

    gMenu.frames++;
    elemShowListCount();
    if (gElemSliding != 0) {
        PAD.pressed = PAD.held = PAD.repeat = 0;
        if (gMenu.page != 0) {
            switch (gElemSlideStep) {
            case 1:
                if (gElemSlide < -gElemSlideEnd) {
                    gElemSlide = gElemSlideEnd;
                    for (j = 0; j < 11; j++) {
                        gElemLevelNow[j] = gElemLevelNext[j];
                    }
                    gElemSlideStep = 2;
                } else {
                    gElemSlide -= gElemSlideSpeed;
                }
                break;
            case 0:
                if (gElemSlide > gElemSlideEnd) {
                    gElemSlide = -gElemSlideEnd;
                    for (j = 0; j < 11; j++) {
                        gElemLevelNow[j] = gElemLevelNext[j];
                    }
                    gElemSlideStep = 3;
                } else {
                    gElemSlide += gElemSlideSpeed;
                }
                break;
            case 2:
                if (gElemSlide <= 0) {
                    gElemSlide = 0;
                    gElemSliding = 0;
                    for (j = 0; j < 11; j++) {
                        gElemLevelNow[j] = gElemLevelNext[j];
                    }
                } else {
                    gElemSlide -= gElemSlideSpeed;
                }
                elemShowListLater();
                break;
            case 3:
                if (gElemSlide >= 0) {
                    gElemSlide = 0;
                    gElemSliding = 0;
                    for (j = 0; j < 11; j++) {
                        gElemLevelNow[j] = gElemLevelNext[j];
                    }
                } else {
                    gElemSlide += gElemSlideSpeed;
                }
                elemShowListLater();
                break;
            }
        }
    }
    if (gMenu.frames >= 4) {
        SetDispMask(1);
    }
    if (gMenu.frames == 3 || gMenu.frames == 26) {
        if (gMenu.frames == 26) {
            gMenu.listFrames = 11;
        }
        gElemDrawsList = 1;
        gElemDrawsGrid = 0;
        {
            DrawBuffer *r0 = &gDrawBuffers[0];
            DrawBuffer *r1 = &gDrawBuffers[1];

            r0->draw.clip.x = 0xFA;
            r0->draw.clip.y = 0;
            r0->draw.clip.w = 0x106;
            r0->draw.clip.h = 0x1C0;
            r1->draw.clip.x = 0xFA;
            r1->draw.clip.y = 0;
            r1->draw.clip.w = 0x106;
            r1->draw.clip.h = 0x1C0;
        }
    }
    if (gMenu.frames == 14) {
        gElemDrawsList = 0;
        gElemDrawsGrid = 1;
        {
            DrawBuffer *r0 = &gDrawBuffers[0];
            DrawBuffer *r1 = &gDrawBuffers[1];

            r0->draw.clip.x = 0;
            r0->draw.clip.y = 0;
            r0->draw.clip.w = gElemListX;
            r0->draw.clip.h = 0x1C0;
            r1->draw.clip.x = 0;
            r1->draw.clip.y = 0;
            r1->draw.clip.w = gElemListX;
            r1->draw.clip.h = 0x1C0;
        }
    }
    if (gMenu.pageChanges != 0) {
        if (gMenu.pageWait == 0) {
            gMenu.pageChanges = 0;
            gMenu.page = gMenu.nextPage;
            gElemWasPut = 0;
            switch (gMenu.page) {
            case 0:
                gElemDrawsList = 1;
                gElemDrawsGrid = 0;
                gElemListCursorOff = 0;
                {
                    DrawBuffer *r0 = &gDrawBuffers[0];
                    DrawBuffer *r1 = &gDrawBuffers[1];

                    r0->draw.clip.x = 0xFA;
                    r0->draw.clip.y = 0;
                    r0->draw.clip.w = 0x106;
                    r0->draw.clip.h = 0x1C0;
                    r1->draw.clip.x = 0xFA;
                    r1->draw.clip.y = 0;
                    r1->draw.clip.w = 0x106;
                    r1->draw.clip.h = 0x1C0;
                }
                if (gMenu.listFrames != 0) {
                    gMenu.listFrames = 11;
                }
                break;
            case 1:
                gElemDrawsList = 0;
                gElemDrawsGrid = 1;
                gElemGridCursorOff = 0;
                {
                    DrawBuffer *r0 = &gDrawBuffers[0];
                    DrawBuffer *r1 = &gDrawBuffers[1];

                    r0->draw.clip.x = gElemGridX + 3;
                    r0->draw.clip.y = gElemGridX + 8;
                    r0->draw.clip.w = 0xDA;
                    r0->draw.clip.h = 0x185;
                    r1->draw.clip.x = gElemGridX + 3;
                    r1->draw.clip.y = gElemGridX + 8;
                    r1->draw.clip.w = 0xDA;
                    r1->draw.clip.h = 0x185;
                }
                if (gElemGridEntered != 0) {
                    gElemGridEntered = 0;
                    elemShowListLater();
                }
                if (gElemSliding != 0) {
                    while (gElemLevelNext[gMenu.line[gMenu.page]] < 0) {
                        gMenu.line[gMenu.page]++;
                        if (gMenu.line[gMenu.page] >= 11) {
                            gMenu.line[gMenu.page] = 0;
                        }
                    }
                } else {
                    while (gElemLevelNow[gMenu.line[gMenu.page]] < 0) {
                        gMenu.line[gMenu.page]++;
                        if (gMenu.line[gMenu.page] >= 11) {
                            gMenu.line[gMenu.page] = 0;
                        }
                    }
                }
                break;
            }
        } else {
            gMenu.pageWait--;
        }
    }
    if (gElemFlipsSides != 0) {
        if (gElemFlipDelay == 0) {
            if (gElemDrawsGrid != 0) {
                gElemDrawsList = 1;
                gElemDrawsGrid = 0;
                {
                    DrawBuffer *r0 = &gDrawBuffers[0];
                    DrawBuffer *r1 = &gDrawBuffers[1];

                    r0->draw.clip.x = 0xFA;
                    r0->draw.clip.y = 0;
                    r0->draw.clip.w = 0x106;
                    r0->draw.clip.h = 0x1C0;
                    r1->draw.clip.x = 0xFA;
                    r1->draw.clip.y = 0;
                    r1->draw.clip.w = 0x106;
                    r1->draw.clip.h = 0x1C0;
                }
            } else {
                gElemDrawsList = 0;
                gElemDrawsGrid = 1;
                {
                    DrawBuffer *r0 = &gDrawBuffers[0];
                    DrawBuffer *r1 = &gDrawBuffers[1];

                    r0->draw.clip.x = 0;
                    r0->draw.clip.y = 0;
                    r0->draw.clip.w = 0xFA;
                    r0->draw.clip.h = 0x1C0;
                    r1->draw.clip.x = 0;
                    r1->draw.clip.y = 0;
                    r1->draw.clip.w = 0xFA;
                    r1->draw.clip.h = 0x1C0;
                }
            }
            gElemFlipDelay = 1;
        } else {
            gElemFlipDelay--;
        }
    }
    switch (gMenu.page) {
    case 0:
        switch (gElemQuestion) {
        case 1:
            if (PAD.repeat & (PAD_UP | PAD_DOWN)) {
                menuPlaySound(1);
                gMenu.line[3] = (gMenu.line[3] + 1) & 1;
            }
            if (PAD.pressed & PAD_OK) {
                gElemQuestion = 0;
                if (gMenu.line[3] == 0) {
                    elemTakeAll(gSave.party[gMenu.member]);
                    gElemFromGrid = 0;
                    gElemFromList = 0;
                    lineListAllNew();
                    gMenu.listFrames = 0;
                    gMenu.levelFrames = 0;
                    gMenu.top = 0;
                    gridLevelList(gMenu.member, gElemLevel, gElemLevelNext);
                    gridLevelList(gMenu.member, gElemLevel, gElemLevelNow);
                    gMenu.count = elementListMake(1, gSave.party[gMenu.member], gMenuElementUses, gElements, gMenuElementList);
                    gMenu.frames = 0;
                    menuPlaySound(23);
                } else {
                    gMenu.listFrames = 11;
                }
                goto draw;
            }
            break;
        case 2:
        case 3:
            if (PAD.repeat & PAD_UP) {
                menuPlaySound(1);
                gMenu.line[3]--;
                if (gMenu.line[3] < 0) {
                    gMenu.line[3] = 1;
                }
            }
            if (PAD.repeat & PAD_DOWN) {
                menuPlaySound(1);
                gMenu.line[3]++;
                if (gMenu.line[3] >= 2) {
                    gMenu.line[3] = 0;
                }
            }
            if (PAD.pressed & PAD_OK) {
                if (menuFirstMember() != -1 && gMenu.line[3] == 1) {
                    menuPlaySound(24);
                    PAD.pressed = 0;
                } else {
                    menuPlaySound(1);
                    if (gMenu.line[3] == 0 || gMenu.line[3] == 1) {
                        if (gMenu.line[3] == 0) {
                            elemFillCharacter(gElemQuestion - 2);
                        }
                        if (gMenu.line[3] == 1) {
                            elemFillParty(gElemQuestion - 2);
                        }
                        gElemFromGrid = 0;
                        gElemFromList = 0;
                        lineListAllNew();
                        gMenu.listFrames = 0;
                        gMenu.levelFrames = 0;
                        gMenu.top = 0;
                        gridLevelList(gMenu.member, gElemLevel, gElemLevelNext);
                        gridLevelList(gMenu.member, gElemLevel, gElemLevelNow);
                        gMenu.count = elementListMake(1, gSave.party[gMenu.member], gMenuElementUses, gElements, gMenuElementList);
                        gMenu.frames = 0;
                    } else {
                        gMenu.listFrames = 11;
                    }
                    gElemQuestion = 0;
                    goto draw;
                }
            }
            break;
        case 4:
            if (PAD.repeat & PAD_UP) {
                menuPlaySound(1);
                gMenu.line[3]--;
                if (gMenu.line[3] < 0) {
                    gMenu.line[3] = 2;
                }
            }
            if (PAD.repeat & PAD_DOWN) {
                menuPlaySound(1);
                gMenu.line[3]++;
                if (gMenu.line[3] >= 3) {
                    gMenu.line[3] = 0;
                }
            }
            if (PAD.pressed & PAD_CANCEL) {
                menuPlaySound(6);
                gElemQuestion = 0;
                PAD.pressed = 0;
                gMenu.listFrames = 11;
                goto draw;
            } else if (PAD.pressed & PAD_OK) {
                menuPlaySound(1);
                elementsSort(gMenu.line[3], gSave.party[gMenu.member], gElements);
                gElemFromGrid = 0;
                gElemFromList = 0;
                lineListAllNew();
                gMenu.listFrames = 0;
                gMenu.levelFrames = 0;
                gMenu.top = 0;
                gridLevelList(gMenu.member, gElemLevel, gElemLevelNext);
                gridLevelList(gMenu.member, gElemLevel, gElemLevelNow);
                gMenu.count = elementListMake(1, gSave.party[gMenu.member], gMenuElementUses, gElements, gMenuElementList);
                gMenu.frames = 0;
                gElemQuestion = 0;
                menuPlaySound(8);
                goto draw;
            }
            break;
        }
        if (gElemQuestion == 0 && gElemSliding == 0 && gMenu.pageChanges == 0 && gMenu.frames >= 27) {
            n = gMenu.count;
            if (n < 11) {
                gMenu.last[gMenu.page] = n - 1;
                n = 11;
            } else {
                gMenu.last[gMenu.page] = 10;
            }
            if ((PAD.repeat & PAD_UP) && gMenu.listFrames >= 13) {
                gMenu.line[gMenu.page]--;
                gMenu.listFrames = 11;
                menuPlaySound(1);
            }
            if ((PAD.repeat & PAD_DOWN) && gMenu.listFrames >= 13) {
                gMenu.line[gMenu.page]++;
                gMenu.listFrames = 11;
                menuPlaySound(1);
            }
            if (gMenu.line[gMenu.page] < 0) {
                gMenu.line[gMenu.page] = 0;
                if (gMenu.listFrames >= 10) {
                    gMenu.top--;
                    if (gMenu.top >= 0) {
                        gMenu.listFrames = 0;
                        lineListUp();
                    } else {
                        gMenu.top = 0;
                    }
                }
            } else if (gMenu.line[gMenu.page] > gMenu.last[gMenu.page]) {
                gMenu.line[gMenu.page] = gMenu.last[gMenu.page];
                if (gMenu.listFrames >= 10) {
                    gMenu.top++;
                    if (gMenu.top <= n - 11) {
                        gMenu.listFrames = 0;
                        lineListDown();
                    } else {
                        gMenu.top = n - 11;
                    }
                }
            }
            if (gMenu.top < 0) {
                gMenu.top = 0;
            } else if (gMenu.top > n - 11) {
                gMenu.top = n - 11;
            }
            if ((PAD.repeat & PAD_LEFT) && gMenu.listFrames >= 13) {
                if (gElemAutoSide == 0) {
                    if (gElemFromList == 0) {
                        gElemListCursorOff = 1;
                    } else {
                        gElemListCursorOff = 0;
                    }
                    if (gElemFromGrid != 0) {
                        gElemSwapElement = elemInHand();
                        gMenu.line[2] = gMenu.line[1];
                        gElemSwapping = 1;
                        gElemSwapLevel = gElemLevel;
                    }
                    elemGoToLevel(gElemLevel, 0);
                } else {
                    gElemAutoSide = 0;
                    gMenu.listFrames = 11;
                    menuPlaySound(1);
                }
            }
            if ((PAD.repeat & PAD_RIGHT) && gElemFromGrid == 0 && gMenu.listFrames >= 13) {
                if (gElemAutoSide != 0) {
                    if (gElemFromList == 0) {
                        gElemListCursorOff = 1;
                    } else {
                        gElemListCursorOff = 0;
                    }
                    if (gElemFromGrid != 0) {
                        gElemSwapElement = elemInHand();
                        gMenu.line[2] = gMenu.line[1];
                        gElemSwapping = 1;
                        gElemSwapLevel = gElemLevel;
                    }
                    elemGoToLevel(gElemLevel, 0);
                    gElemAutoSide = 0;
                } else {
                    gElemAutoSide = 1;
                    gMenu.listFrames = 11;
                    menuPlaySound(1);
                }
            }
        }
        break;
    case 1:
        if (gMenu.frames >= 27 && gMenu.pageChanges == 0) {
            if ((PAD.repeat & PAD_UP) && gMenu.levelFrames >= 11) {
                do { /* FAKE: only steers register allocation */
                    gMenu.line[gMenu.page]--;
                    if (gMenu.line[gMenu.page] < 0) {
                        gMenu.line[gMenu.page] = 10;
                    }
                } while (gElemLevelNow[gMenu.line[gMenu.page]] < 0);
                menuPlaySound(1);
                elemShowListLater();
            }
            if ((PAD.repeat & PAD_DOWN) && gMenu.levelFrames >= 11) {
                do { /* FAKE: only steers register allocation */
                    gMenu.line[gMenu.page]++;
                    if (gMenu.line[gMenu.page] >= 11) {
                        gMenu.line[gMenu.page] = 0;
                    }
                } while (gElemLevelNow[gMenu.line[gMenu.page]] < 0);
                menuPlaySound(1);
                elemShowListLater();
            }
            if ((PAD.repeat & PAD_LEFT) && gElemSliding == 0 && gMenu.levelFrames >= 11) {
                n = elemNextLevel(gElemLevel - 1, 0);
                if ((gElemFromList != 0 || gElemFromGrid != 0) && elemFitsLevel(elemInHand(), n) == 0) {
                    break;
                }
                if (gElemLevel < n && gElemFromList == 0) {
                    if (gElemSwapping == 0) {
                        gMenu.pageChanges = 1;
                        gMenu.nextPage = 0;
                        gMenu.pageWait = 2;
                        gMenu.listFrames = 11;
                        menuPlaySound(1);
                        if (gElemFromGrid == 0) {
                            gElemGridCursorOff = 1;
                        } else {
                            gElemGridCursorOff = 0;
                        }
                        break;
                    }
                } else {
                    gElemLevel = n;
                }
                gridLevelList(gMenu.member, gElemLevel, gElemLevelNext);
                gElemSliding = 1;
                gElemSlide = 0;
                gElemSlideStep = 0;
                gMenu.levelFrames = 0;
                gMenu.line[gMenu.page] = 0;
                do { /* FAKE: only steers register allocation */
                    gMenu.line[gMenu.page]++;
                    if (gMenu.line[gMenu.page] >= 11) {
                        gMenu.line[gMenu.page] = 0;
                    }
                } while (gElemLevelNext[gMenu.line[gMenu.page]] < 0);
                menuPlaySound(12);
            }
            if ((PAD.repeat & PAD_RIGHT) && gElemSliding == 0 && gMenu.levelFrames >= 11) {
                n = elemNextLevel(gElemLevel + 1, 1);
                if ((gElemFromList != 0 || gElemFromGrid != 0) && elemFitsLevel(elemInHand(), n) == 0) {
                    break;
                }
                if (gElemLevel > n && gElemFromList == 0) {
                    if (gElemSwapping == 0) {
                        gMenu.pageChanges = 1;
                        gMenu.nextPage = 0;
                        gMenu.pageWait = 2;
                        gMenu.listFrames = 11;
                        menuPlaySound(1);
                        if (gElemFromGrid == 0) {
                            gElemGridCursorOff = 1;
                        } else {
                            gElemGridCursorOff = 0;
                        }
                        break;
                    }
                } else {
                    gElemLevel = n;
                }
                gridLevelList(gMenu.member, gElemLevel, gElemLevelNext);
                gElemSliding = 1;
                gElemSlide = 0;
                gElemSlideStep = 1;
                gMenu.levelFrames = 0;
                gMenu.line[gMenu.page] = 0;
                do { /* FAKE: only steers register allocation */
                    gMenu.line[gMenu.page]++;
                    if (gMenu.line[gMenu.page] >= 11) {
                        gMenu.line[gMenu.page] = 0;
                    }
                } while (gElemLevelNext[gMenu.line[gMenu.page]] < 0);
                menuPlaySound(12);
            }
        }
        break;
    }
    if ((PAD.pressed & 0x10) && gMenu.page == 0 && (PAD.held & 0xFFEF) == 0 && gMenu.frames >= 27 && gElemQuestion == 0) {
        menuPlaySound(1);
        gElemQuestion = 4;
        gMenu.line[3] = 0;
        gMenu.listFrames = 11;
    }
    if ((PAD.pressed & PAD_OK) && gMenu.pageChanges == 0 && gElemListWaits == 0 && gElemSliding == 0 && gMenu.frames >= 27) {
        switch (gMenu.page) {
        case 0:
            if (gMenu.listFrames < 11) {
                break;
            }
            if (gElemFromGrid != 0) {
                k = gMenu.top + gMenu.line[0];
                if (k == 0 || (gElemAutoSide != 0 && k < 2)) {
                    goto deny;
                }
                goto put;
            }
            if (elemUnderCursor() != 0) {
                hi = elemHighestLevel(gSave.party[gMenu.member]);
                lo = elemLowestLevel(gSave.party[gMenu.member]);
                id = elemUnderCursor();
                if (elemCanUse(gSave.party[gMenu.member], id) == 0) {
                    break;
                }
                if (hi < elemLevel(id) - elemLevelsUp(id)) {
                    break;
                }
                if (elemLevel(id) + elemLevelsUp(id) < lo) {
                    break;
                }
                n = elemLevel(id);
                if (n > hi) {
                    n = hi;
                }
                if (n < lo) {
                    n = lo;
                }
                gridLevelList(gMenu.member, n, gElemLevelNext);
                elemGoToLevel(n, 0);
                gElemFromList = 1;
            } else {
                k = gMenu.top + gMenu.line[0];
                if (k == 0) {
                    if (gElemAutoSide != 0) {
                        gElemQuestion = 2;
                        gMenu.line[3] = 0;
                        gMenu.listFrames = 11;
                    } else {
                        gElemQuestion = 1;
                        gMenu.line[3] = 1;
                        gMenu.listFrames = 11;
                    }
                } else if (k == 1 && gElemAutoSide != 0) {
                    gElemQuestion = 3;
                    gMenu.line[3] = 0;
                    gMenu.listFrames = 11;
                } else {
                    gMenu.pageChanges = 1;
                    gMenu.nextPage = 1;
                    gMenu.pageWait = 2;
                    gElemGridEntered = 1;
                    gElemFromList = 1;
                }
            }
            break;
        case 1:
            if (gMenu.levelFrames < 11) {
                break;
            }
            {
                s32 e = gridPlaceIndex(gMenu.member, gElemLevel, gMenu.line[1]);

                gridPlaceIndex(gMenu.member, gElemSwapLevel, gMenu.line[2]);
                if (gElements[gSave.chars[gSave.party[gMenu.member]].grid[e] & 0x3FFF].flags & 0x200) {
                    goto deny;
                }
            }
            if (gElemSwapping == 0) {
                gElemFromGrid = 1;
                if (gElemFromList == 0) {
                    gMenu.pageChanges = 1;
                    gMenu.nextPage = 0;
                    gMenu.pageWait = 2;
                    break;
                }
            }
            goto put;
        }
        menuPlaySound(1);
        goto draw;
    put:
        menuPlaySound(23);
        a = gridPlaceIndex(gMenu.member, gElemLevel, gMenu.line[1]);
        if (gElemSwapping != 0) {
            b = gridPlaceIndex(gMenu.member, gElemSwapLevel, gMenu.line[2]);
            p = gSave.chars[gSave.party[gMenu.member]].grid;
            if (elemFitsLevel(p[a] & 0x3FFF, gElemSwapLevel) == 0) {
                goto deny;
            }
            item = p[a];
            tmp = gridUsesGet(gSave.party[gMenu.member], a);
            cnt = gridUsesGet(gSave.party[gMenu.member], b);
            p[a] = p[b];
            gridUsesSet(gSave.party[gMenu.member], a, cnt);
            p[b] = item;
            gridUsesSet(gSave.party[gMenu.member], b, tmp);
            gridLevelList(gMenu.member, gElemLevel, gElemLevelNow);
            gMenu.levelFrames = 0;
            gElemSwapping = 0;
            gElemFromGrid = 0;
            gElemFromList = 0;
        } else if (gMenu.top + gMenu.line[0] == 1) {
            p = gSave.chars[gSave.party[gMenu.member]].grid;
            item = p[a];
            if (gElements[item & 0x3FFF].flags & 0x200) {
                gElemFromGrid = 0;
                goto deny;
            }
            p[a] = item & 0xC000;
            item &= 0x3FFF;
            if (!(gElements[item].flags & 0x30)) {
                elementAddOne(item);
            } else {
                for (i = 0; i < gridUsesGet(gSave.party[gMenu.member], a); i++) {
                    elementAddOne(item);
                }
                gridUsesSet(gSave.party[gMenu.member], a, 0);
            }
            gElemFromGrid = 0;
            gElemFromList = 0;
            lineListAllNew();
            gMenu.listFrames = 0;
            gMenu.top = 0;
            gridLevelList(gMenu.member, gElemLevel, gElemLevelNow);
            gMenu.count = elementListMake(1, gSave.party[gMenu.member], gMenuElementUses, gElements, gMenuElementList);
            if (gMenu.page != 0) {
                gMenu.pageChanges = 1;
                gMenu.nextPage = 0;
                gMenu.pageWait = 2;
                gElemGridCursorOff = 1;
            } else {
                gMenu.pageChanges = 1;
                gMenu.nextPage = 1;
                gMenu.pageWait = 16;
                gElemListCursorOff = 1;
            }
        } else {
            n = elemUnderCursor();
            if (n == 0) {
                goto draw;
            }
            if (gElements[n].level - (gElements[n].range >> 4) <= gElemLevel + 1 && gElements[n].level + (gElements[n].range & 0xF) >= gElemLevel + 1 && elemCanUse(gSave.party[gMenu.member], n) != 0) {
                p = gSave.chars[gSave.party[gMenu.member]].grid;
                item = p[a];
                if (gElements[item & 0x3FFF].flags & 0x200) {
                    gElemFromGrid = 0;
                deny:
                    menuPlaySound(24);
                    goto draw;
                }
                p[a] = (item & 0xC000) | (n & 0x3FFF);
                item &= 0x3FFF;
                if (!(gElements[n].flags & 0x30)) {
                    elementTakeOne(n);
                    if (!(gElements[item].flags & 0x30)) {
                        if (item != 0) {
                            elementAddOne(item);
                        }
                    } else {
                        if (item != 0) {
                            for (i = 0; i < gridUsesGet(gSave.party[gMenu.member], a); i++) {
                                elementAddOne(item);
                            }
                        }
                        gridUsesSet(gSave.party[gMenu.member], a, 0);
                    }
                } else {
                    for (cnt = 0; cnt < 5; cnt++) {
                        if (elementTakeOne(n) == 0) {
                            break;
                        }
                    }
                    if (!(gElements[item].flags & 0x30)) {
                        if (item != 0) {
                            elementAddOne(item);
                        }
                        gridUsesSet(gSave.party[gMenu.member], a, cnt);
                    } else {
                        if (item != 0) {
                            for (i = 0; i < gridUsesGet(gSave.party[gMenu.member], a); i++) {
                                elementAddOne(item);
                            }
                        }
                        gridUsesSet(gSave.party[gMenu.member], a, cnt);
                    }
                }
                gElemFromGrid = 0;
                gElemFromList = 0;
                gridLevelList(gMenu.member, gElemLevel, gElemLevelNow);
                gMenu.count = elementListMake(1, gSave.party[gMenu.member], gMenuElementUses, gElements, gMenuElementList);
                if (gMenu.top + gMenu.line[0] > gMenu.count) {
                    gMenu.line[0]--;
                    if (gMenu.line[0] < 0) {
                        gMenu.top--;
                        gMenu.line[0] = 0;
                    }
                    if (gMenu.top < 0) {
                        gMenu.top = 0;
                    }
                }
                if (gMenu.top + 11 > gMenu.count && gMenu.top != 0) {
                    gMenu.top--;
                }
                lineListAllNew();
                gMenu.listFrames = 0;
                if (gMenu.page != 0) {
                    gMenu.pageChanges = 1;
                    gMenu.nextPage = 0;
                    gMenu.pageWait = 2;
                    gElemGridCursorOff = 1;
                    gElemWasPut = 0;
                } else {
                    gMenu.pageChanges = 1;
                    gMenu.nextPage = 1;
                    gMenu.pageWait = 16;
                    gElemListCursorOff = 1;
                    gElemWasPut = 1;
                }
            } else {
                menuPlaySound(24);
                if (gMenu.page != 0) {
                    gElemFromGrid = 0;
                } else {
                    gElemFromList = 0;
                }
            }
        }
    }
draw:
    elemDrawLevel();
    elemDraw();
    if ((PAD.pressed & PAD_CANCEL) && gElemSliding == 0) {
        menuPlaySound(6);
        if (gElemFromGrid != 0) {
            gMenu.pageChanges = 1;
            gMenu.nextPage = 1;
            gMenu.pageWait = 2;
            gElemListCursorOff = 1;
            gElemFromGrid = 0;
            gElemSwapping = 0;
            elemShowListLater();
        } else if (gElemFromList != 0 || gMenu.page == 1) {
            if (gElemFromList != 0 || gMenu.levelFrames >= 11) {
                gMenu.pageChanges = 1;
                gMenu.nextPage = 0;
                gMenu.pageWait = 2;
                gElemGridCursorOff = 1;
                gElemSwapping = 0;
                gElemFromList = 0;
                gMenu.listFrames = 11;
            }
        } else if (gElemQuestion == 0) {
            elemLeave();
            gMenuLeavesPage = 1;
            gMenu.item = 1;
            gMenu.firstPage = 3;
            return 1;
        } else {
            gElemQuestion = 0;
            gMenu.listFrames = 11;
        }
    }
    if (menuFirstMember() == -1) {
        if ((PAD.pressed & 4) && gMenu.frames >= 27 && gElemSliding == 0 && gElemListWaits == 0) {
            menuPlaySound(1);
            elemLeave();
            elemBeginLoad();
            gMenu.item = 1;
            gMenuLeavesPage = 1;
            gMenu.member--;
            if (gMenu.member < 0) {
                gMenu.member = gPartyCount - 1;
            }
            return 8;
        }
        if ((PAD.pressed & 8) && gMenu.frames >= 27 && gElemSliding == 0 && gElemListWaits == 0) {
            menuPlaySound(1);
            elemLeave();
            elemBeginLoad();
            gMenu.item = 1;
            gMenuLeavesPage = 1;
            gMenu.member++;
            if (gMenu.member >= gPartyCount) {
                gMenu.member = 0;
            }
            return 8;
        }
    }
    return 0;
}

/* Equip page: start to load the tables. */
void equipBeginLoad(void) {
    fileSetDirectory(9);
    gMenu.equipment = memAlloc(fileSize(8), 0, 6);
    gEquipUses = memAlloc(fileSize(0xA), 0, 6);
    gEquipTexts = memAlloc(fileSize(0xB), 0, 6);
    gEquipLoads[0].file = 8;
    gEquipLoads[0].dst = gMenu.equipment;
    gEquipLoads[1].file = 0xA;
    gEquipLoads[1].dst = gEquipUses;
    gEquipLoads[2].file = 0xB;
    gEquipLoads[2].dst = gEquipTexts;
    gEquipLoads[3].dst = 0;
    fileListLoad(gEquipLoads, 0);
}

/* Set up the equip page. */
void equipPageInit(void) {
    s32 unused[8]; /* FAKE: unused stack slot */
    RECT r = { 0x220, 0, 0x20, 0x100 };
    s32 i;

    menuLoadFirstPortrait(1);
    gEquipList = memAlloc(0x300, 0, 6);
    filesWait(0);
    menuClearOffsets();
    menuPortraitKeep(gMenu.member);
    gMenu.top = 0;
    gMenu.listFrames = 0;
    lineListStart(0x10, 0xB);
    lineListAllNew();
    gMenu.last[0] = 4;
    gMenu.last[1] = 0xA;
    gMenu.delay = 2;
    gMenuBrightness = 0x80;
    gMenu.listFrames = 0;
    gMenu.page = 0;
    gMenu.line[1] = 0;
    gMenu.line[0] = 0;
    gMenu.frames = 0;
    gMenu.count = equipmentListMake(0, 0, gSave.party[gMenu.member], gEquipUses, gMenu.equipment, gEquipList, 0);
    for (i = 0; i < 3; i++) {
        gMenu.texts[i + 0xC] = 0;
        gMenu.texts[i + 0x1C] = 0;
    }
    equipDrawAll();
    equipDrawHalfLater(2, 2);
}

/* Draw only the left half for two frames. */
void equipDrawLeft(void) {
    gEquipDrawsLeft = 1;
    gMenu.frames = 2;
    setRECT(&gDrawBuffers[0].draw.clip, 0, 0, 0x100, 0x1C0);
    setRECT(&gDrawBuffers[1].draw.clip, 0, 0, 0x100, 0x1C0);
}

/* Draw only the right half, until equipDrawRightEnd. */
void equipDrawRight(void) {
    gEquipDrawsRight = 1;
    gMenu.frames = 0;
    setRECT(&gDrawBuffers[0].draw.clip, 0x100, 0, 0x100, 0x1C0);
    setRECT(&gDrawBuffers[1].draw.clip, 0x100, 0, 0x100, 0x1C0);
}

/* Draw the whole screen again. */
void equipDrawAll(void) {
    gEquipDrawsRight = 0;
    gEquipDrawsLeft = 0;
    setRECT(&gDrawBuffers[0].draw.clip, 0, 0, 0x200, 0x1C0);
    setRECT(&gDrawBuffers[1].draw.clip, 0, 0, 0x200, 0x1C0);
}

/* Draw only one half (half 1: left, 2: right) after delay frames. */
void equipDrawHalfLater(s32 half, s32 delay) {
    gEquipHalfWanted = half;
    gEquipHalfDelay = delay;
}

/* ... count them. */
void equipDrawHalfCount(void) {
    s32 v = gEquipHalfWanted;

    if (v != 0) {
        if (gEquipHalfDelay == 0) {
            switch (v) {
            case 1:
                equipDrawLeft();
                break;
            case 2:
                equipDrawRight();
                break;
            }
            gEquipHalfWanted = 0;
        } else {
            gEquipHalfDelay--;
        }
    }
}

/* End of equipDrawLeft. */
void equipDrawLeftEnd(void) {
    if (gEquipDrawsLeft != 0) {
        if (gMenu.frames == 0) {
            gEquipDrawsLeft = 0;
            setRECT(&gDrawBuffers[0].draw.clip, 0, 0, 0x200, 0x1C0);
            setRECT(&gDrawBuffers[1].draw.clip, 0, 0, 0x200, 0x1C0);
        } else {
            gMenu.frames--;
        }
    }
}

/* End of equipDrawRight: when the list is complete. */
void equipDrawRightEnd(void) {
    if (gEquipDrawsRight != 0 && gMenu.listFrames >= 0x11) {
        gEquipDrawsRight = 0;
        setRECT(&gDrawBuffers[0].draw.clip, 0, 0, 0x200, 0x1C0);
        setRECT(&gDrawBuffers[1].draw.clip, 0, 0, 0x200, 0x1C0);
    }
}

/* Glenn with the second Einlanzer (0x40): he gets another portrait and model, and his own
 * SonicSword and Dive&Drive are swapped with the versions for two swords (and back without it). */
void equipGlennSwords(s32 portrait) {
    u16 *p = gSave.chars[0x13].grid;
    s32 i;

    if (portrait != 0x13)
        return;
    if (gSave.chars[0x13].weapon == 0x40) {
        gSave.chars[0x13].portrait = 0x32;
        for (i = 0; i < 0x30; i++) {
            if ((p[i] & 0x3FFF) == 0xDA)
                p[i] = (p[i] & 0x4000) | 0x9A;
            if ((p[i] & 0x3FFF) == 0xDB)
                p[i] = (p[i] & 0x4000) | 0x9B;
        }
    } else {
        gSave.chars[0x13].portrait = portrait;
        for (i = 0; i < 0x30; i++) {
            if ((p[i] & 0x3FFF) == 0x9A)
                p[i] = (p[i] & 0x4000) | 0xDA;
            if ((p[i] & 0x3FFF) == 0x9B)
                p[i] = (p[i] & 0x4000) | 0xDB;
        }
    }
}

/* Put together what the character's five pieces of equipment do. */
void equipAddEffects(s32 a) {
    s32 t[3];
    s32 i;
    u32 n, m;
    s32 h, l;

    n = gSave.chars[a].weapon;
    m = gSave.chars[a].armor;
    t[0] = gSave.chars[a].accessories[0];
    t[1] = gSave.chars[a].accessories[1];
    t[2] = gSave.chars[a].accessories[2];
    h = 0;
    l = 0;
    if (n != 0) {
        h = gMenu.equipment[n].status;
        l = gMenu.equipment[n].status2;
    }
    if (m != 0) {
        h |= gMenu.equipment[m].status;
        l |= gMenu.equipment[m].status2;
    }
    for (i = 0; i < 3; i++) {
        if (t[i] != 0) {
            h |= gMenu.equipment[t[i]].status;
            l |= gMenu.equipment[t[i]].status2;
        }
    }
    gSave.chars[a].itemStatus = (gSave.chars[a].itemStatus & 0x400400) | h;
    gSave.chars[a].itemStatus2 = l;
}

/* Equip page: stats before and after, item list, pad input. */
s32 equipPage(void) {
    s32 px[2] = { 0x2A, 0xFD };
    s32 py[6] = { 0x2A, 0xC4, 0xF4, 0x124, 0x13C, 0x154 };
    static const u8 fmt3[] = "%3d"; /* own copy: this was a separate object file */
    s32 old[3];
    s32 nw[3];
    u8 buf[0x10];
    u8 buf2[0x10];
    s32 i, a0, b0, a1, b1, os18, os19, os1C, os1D, os1A, os1B, c1, c2, ns18, ns19, ns1A, ns1B, ns1C, ns1D, k, n, d, t, it, item, y, *p, t1, t2, col, e, m, q;

    equipDrawHalfCount();
    equipDrawLeftEnd();
    equipDrawRightEnd();
    if (gMenu.delay != 0) {
        gMenu.delay--;
    }
    a0 = gSave.chars[gSave.party[gMenu.member]].weapon;
    b0 = gSave.chars[gSave.party[gMenu.member]].armor;
    old[0] = gSave.chars[gSave.party[gMenu.member]].accessories[0];
    old[1] = gSave.chars[gSave.party[gMenu.member]].accessories[1];
    old[2] = gSave.chars[gSave.party[gMenu.member]].accessories[2];
    os18 = gSave.chars[gSave.party[gMenu.member]].strength;
    os19 = gSave.chars[gSave.party[gMenu.member]].resistance;
    os1A = gSave.chars[gSave.party[gMenu.member]].accuracy;
    os1B = gSave.chars[gSave.party[gMenu.member]].agility;
    os1C = gSave.chars[gSave.party[gMenu.member]].magic;
    os1D = gSave.chars[gSave.party[gMenu.member]].magicResistance;
    for (i = 0; i < 3; i++) {
        s32 e = old[i];
        Equipment *p = (Equipment *)(e * 28 + (s32)gMenu.equipment);
        s32 f = p->bonuses;

        if (e != 0) {
            if (f & 0x20) {
                os18 += p->power;
                os1C += p->magic;
                os1A += p->aim / 3;
            } else if (f & 0x40) {
                os19 += p->power;
                os1D += p->magic;
                os1B += p->aim;
            }
        }
    }
    os18 += gMenu.equipment[a0].power;
    os19 += gMenu.equipment[b0].power;
    os1C += gMenu.equipment[a0].magic;
    os1D += gMenu.equipment[b0].magic;
    os1A = (os1A * 2) / 3 + gMenu.equipment[a0].aim / 3;
    os1B += gMenu.equipment[b0].aim;
    gEquipShowsChange = 0;
    gEquipCanPut = 0;
    it = gEquipList[gMenu.top + gMenu.line[1]];
    item = gSave.items[it & 0x3FFF];
    if (it & 0x8000) {
        gEquipShowsChange = 1;
        gEquipCanPut = 1;
    } else if (it & 0x4000) {
        item = 0;
    }
    a1 = a0;
    b1 = b0;
    nw[0] = old[0];
    nw[1] = old[1];
    nw[2] = old[2];
    switch (gMenu.line[0]) {
    case 0:
        a1 = item;
        break;
    case 1:
        b1 = item;
        break;
    case 2:
    case 3:
    case 4:
        nw[gMenu.line[0] - 2] = item;
        if (item == 0 && old[gMenu.line[0] - 2] != 0) {
            gEquipShowsChange = 1;
            gEquipCanPut = 1;
        }
        break;
    }
    ns18 = gSave.chars[gSave.party[gMenu.member]].strength;
    ns19 = gSave.chars[gSave.party[gMenu.member]].resistance;
    ns1A = gSave.chars[gSave.party[gMenu.member]].accuracy;
    ns1B = gSave.chars[gSave.party[gMenu.member]].agility;
    ns1C = gSave.chars[gSave.party[gMenu.member]].magic;
    ns1D = gSave.chars[gSave.party[gMenu.member]].magicResistance;
    for (i = 0; i < 3; i++) {
        s32 e = nw[i];
        Equipment *p = (Equipment *)(e * 28 + (s32)gMenu.equipment);
        s32 f = p->bonuses;

        if (e != 0) {
            if (f & 0x20) {
                ns18 += p->power;
                ns1C += p->magic;
                ns1A += p->aim / 3;
            } else if (f & 0x40) {
                ns19 += p->power;
                ns1D += p->magic;
                ns1B += p->aim;
            }
        }
    }
    ns18 += gMenu.equipment[a1].power;
    ns19 += gMenu.equipment[b1].power;
    ns1C += gMenu.equipment[a1].magic;
    ns1D += gMenu.equipment[b1].magic;
    ns1A = (ns1A * 2) / 3 + gMenu.equipment[a1].aim / 3;
    ns1B += gMenu.equipment[b1].aim;
    if ((PAD.repeat & PAD_UP) && gMenu.listFrames >= 11) {
        gMenu.line[gMenu.page]--;
        if (gMenu.page == 0) {
            gEquipListNew = 1;
        } else {
            gMenu.listFrames = 11;
            equipDrawHalfLater(2, 0);
        }
        menuPlaySound(1);
    }
    if ((PAD.repeat & PAD_DOWN) && gMenu.listFrames >= 11) {
        gMenu.line[gMenu.page]++;
        if (gMenu.page == 0) {
            gEquipListNew = 1;
        } else {
            gMenu.listFrames = 11;
            equipDrawHalfLater(2, 0);
        }
        menuPlaySound(1);
    }
    if (gEquipListNew != 0) {
        equipDrawAll();
        equipDrawHalfLater(2, 2);
        gMenu.listFrames = 0;
        lineListAllNew();
    }
    if (gMenu.page != 0) {
        n = gMenu.count;
        if (n < 11) {
            n = 11;
        }
        if (gMenu.line[gMenu.page] < 0) {
            gMenu.line[gMenu.page] = 0;
            if (gMenu.listFrames >= 11 && gMenu.top > 0) {
                gMenu.top--;
                gMenu.listFrames = 0;
                lineListUp();
            }
        } else if (gMenu.line[gMenu.page] > gMenu.last[gMenu.page]) {
            gMenu.line[gMenu.page] = gMenu.last[gMenu.page];
            if (gMenu.listFrames >= 11 && gMenu.top < n - 11) {
                gMenu.top++;
                gMenu.listFrames = 0;
                lineListDown();
            }
        }
    } else {
        if (gMenu.line[gMenu.page] < 0) {
            gMenu.line[gMenu.page] = gMenu.last[gMenu.page];
        } else if (gMenu.line[gMenu.page] > gMenu.last[gMenu.page]) {
            gMenu.line[gMenu.page] = 0;
        }
    }
    if (gEquipDrawsRight == 0) {
        c1 = 99;
        if (os1A < 100) {
            c1 = os1A;
        }
        c2 = 99;
        if (os1B < 100) {
            c2 = os1B;
        }
        formatText(buf, fmt3, os18);
        menuDrawSmallDigitsWhite(px[0] + 0x3A, py[0] + 0x5F, buf, gOt + 5);
        formatText(buf, fmt3, os19);
        menuDrawSmallDigitsWhite(px[0] + 0x3A, py[0] + 0x6F, buf, gOt + 5);
        formatText(buf, fmt3, os1C);
        menuDrawSmallDigitsWhite(px[0] + 0x3A, py[0] + 0x7F, buf, gOt + 5);
        formatText(buf, fmt3, os1D);
        menuDrawSmallDigitsWhite(px[0] + 0x88, py[0] + 0x7F, buf, gOt + 5);
        formatText(buf, fmt3, c1);
        menuDrawSmallDigitsWhite(px[0] + 0x88, py[0] + 0x5F, buf, gOt + 5);
        formatText(buf, fmt3, c2);
        menuDrawSmallDigitsWhite(px[0] + 0x88, py[0] + 0x6F, buf, gOt + 5);
        if (gMenu.page != 0 && gEquipShowsChange != 0) {
            s32 cl[6] = { 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080 };
            u8 unused[0x18]; /* FAKE: unused stack slot */

            if (os18 < ns18) {
                cl[0] = 0x4E77;
            } else if (ns18 < os18) {
                cl[0] = 0x9F6D00;
            }
            if (os19 < ns19) {
                cl[1] = 0x4E77;
            } else if (ns19 < os19) {
                cl[1] = 0x9F6D00;
            }
            if (os1C < ns1C) {
                cl[2] = 0x4E77;
            } else if (ns1C < os1C) {
                cl[2] = 0x9F6D00;
            }
            if (os1D < ns1D) {
                cl[3] = 0x4E77;
            } else if (ns1D < os1D) {
                cl[3] = 0x9F6D00;
            }
            if (os1A < ns1A) {
                cl[4] = 0x4E77;
            } else if (ns1A < os1A) {
                cl[4] = 0x9F6D00;
            }
            if (os1B < ns1B) {
                cl[5] = 0x4E77;
            } else if (ns1B < os1B) {
                cl[5] = 0x9F6D00;
            }
            t1 = 99;
            if (ns1A < 100) {
                t1 = ns1A;
            }
            ns1A = t1;
            t2 = 99;
            if (ns1B < 100) {
                t2 = ns1B;
            }
            ns1B = t2;
            formatText(buf2, fmt3, ns18);
            menuDrawSmallDigits(px[0] + 0x3A, py[0] + 0x2F, buf2, cl[0], gOt + 5);
            formatText(buf2, fmt3, ns19);
            menuDrawSmallDigits(px[0] + 0x3A, py[0] + 0x3F, buf2, cl[1], gOt + 5);
            formatText(buf2, fmt3, ns1C);
            menuDrawSmallDigits(px[0] + 0x3A, py[0] + 0x4F, buf2, cl[2], gOt + 5);
            formatText(buf2, fmt3, ns1D);
            menuDrawSmallDigits(px[0] + 0x88, py[0] + 0x4F, buf2, cl[3], gOt + 5);
            formatText(buf2, fmt3, ns1A);
            menuDrawSmallDigits(px[0] + 0x88, py[0] + 0x2F, buf2, cl[4], gOt + 5);
            formatText(buf2, fmt3, ns1B);
            menuDrawSmallDigits(px[0] + 0x88, py[0] + 0x3F, buf2, cl[5], gOt + 5);
        }
        i = 0;
        y = 0x10;
        p = old;
        menuDrawMember(px[0], py[0], gMenu.member, gMenu.page + 2, gOt + 5);
        menuDrawName(menuArchiveText(0, a0), px[0] + 0x28, py[1] + y, 0x808080);
        menuDrawName(menuArchiveText(0, b0), px[0] + 0x28, py[2] + y, 0x808080);
        for (; i < 3; i++) {
            menuDrawName(menuArchiveText(0, *p), px[0] + 0x28, py[3] + y, 0x808080);
            p++;
            y += 0x18;
        }
        menuDrawCursor(px[0] + 0xA, py[gMenu.line[0] + 1] + 0x10, gMenu.page == 0, gOt + 4);
        menuDrawPart(px[0], py[1], gMenuWindowParts[0], 0x31, gOt + 5, 0, 0x808080);
        menuDrawPart(px[0], py[2], gMenuWindowParts[0], 0x32, gOt + 5, 0, 0x808080);
        menuDrawPart(px[0], py[3], gMenuWindowParts[0], 0x33, gOt + 5, 0, 0x808080);
        switch (gMenu.member) {
        case 0:
            menuDrawPortrait(3, 0x10, 0, gOt + 0xA, 0x404040);
            break;
        case 1:
        case 2:
            menuDrawPortrait(gMenu.member, 0x10, 0, gOt + 0xA, 0x404040);
            break;
        }
    }
    if (gMenu.page == 1) {
        menuDrawCursor(px[1] + 0x14, gMenu.line[1] * 24 + 0x2B, 1, gOt + 4);
    }
    k = gMenu.line[0];
    if (k >= 3) {
        k = 2;
    }
    if (gEquipListNew != 0) {
        s32 u = gMenu.line[0] - 2;

        t = gMenu.count = equipmentListMake(k, 0, gSave.party[gMenu.member], gEquipUses, gMenu.equipment, gEquipList, u);
        gEquipListNew = 0;
        if (gMenu.page != 0) {
            if (gMenu.top + gMenu.line[1] > t) {
                gMenu.line[1]--;
                if (gMenu.line[1] < 0) {
                    gMenu.top--;
                    gMenu.line[1] = 0;
                }
                if (gMenu.top < 0) {
                    gMenu.top = 0;
                }
            }
        } else if (gMenu.top + gMenu.line[1] > t) {
            if (t < 11) {
                gMenu.top = 0;
                gMenu.line[1] = t;
            } else {
                gMenu.line[1] = 10;
                gMenu.top = t - 10;
            }
        }
    }
    menuDrawPart(px[1], 0x1B, gMenuWindowParts[0], k + 0x3A, gOt + 5, 0, 0x808080);
    menuDrawPart(0xFD, 0x14C, gMenuWindowParts[0], 0x36, gOt + 5, 0, 0x808080);
    if (menuFirstMember() == -1) {
        menuDrawPart(0x32, 0x182, gMenuWindowParts[0], buttonForAction(0, 4) + 0x7C, gOt + 5, 0, 0x808080);
        menuDrawPart(0xB9, 0x182, gMenuWindowParts[0], buttonForAction(0, 5) + 0x7C, gOt + 5, 0, 0x808080);
    }
    menuDrawColumn(gMenu.item, gOt + 5, 0, 0);
    m = gMenu.count;
    if (m < 11) {
        m = 11;
    }
    d = gEquipScrollArrow >> 16;
    if (gMenu.top > 0) {
        menuDrawPart(px[1] + 0xE8, 0x23 - d, gMenuWindowParts[7], 5, gOt + 4, 0, 0x808080);
    }
    if (gMenu.top + 11 < m) {
        menuDrawPart(px[1] + 0xE8, d + 0x137, gMenuWindowParts[7], 7, gOt + 4, 0, 0x808080);
    }
    if (gEquipScrollArrow > 0x40000) {
        gEquipScrollArrow = 0;
    } else {
        gEquipScrollArrow += 0x3000;
    }
    if ((PAD.pressed & PAD_OK) && gMenu.delay == 0) {
        switch (gMenu.page) {
        case 0:
            menuPlaySound(1);
            gMenu.page++;
            if (gMenu.listFrames >= 12) {
                gMenu.listFrames = 11;
            }
            equipDrawHalfLater(2, 0);
            break;
        case 1:
            if (gEquipCanPut != 0) {
                if (gMenu.listFrames >= 17) {
                    switch (gMenu.line[0]) {
                    case 0:
                        gSave.chars[gSave.party[gMenu.member]].weapon = a1;
                        equipGlennSwords(gSave.party[gMenu.member]);
                        equipmentTakeOne(a1);
                        equipmentAddOne(a0);
                        menuPlaySound(0x48);
                        break;
                    case 1:
                        gSave.chars[gSave.party[gMenu.member]].armor = b1;
                        equipmentTakeOne(b1);
                        equipmentAddOne(b0);
                        menuPlaySound(0x48);
                        break;
                    case 2:
                    case 3:
                    case 4:
                        q = gMenu.line[0] - 2;
                        gSave.chars[gSave.party[gMenu.member]].accessories[q] = nw[q];
                        if (nw[q] != 0) {
                            equipmentTakeOne(nw[q]);
                        } else {
                            gMenu.unusedSlots[gMenu.line[0]] = 0;
                        }
                        if (old[q] != 0) {
                            equipmentAddOne(old[q]);
                        }
                        menuPlaySound(0x48);
                        break;
                    }
                    equipAddEffects(gSave.party[gMenu.member]);
                    gEquipListNew = 1;
                    gMenu.page--;
                }
            } else if (gMenu.listFrames >= 17) {
                menuPlaySound(0x18);
            }
            break;
        }
    }
    if (gEquipDrawsLeft == 0) {
        u8 buf3[0x18];
        static const u8 fmt2[] = "%2d"; /* own copy, as fmt3 */
        u8 tmp[0x70];

        for (i = 0; i < 11; i++) {
            col = 0x808080;
            if (gMenu.top + i >= gMenu.count) {
                break;
            }
            m = gEquipList[gMenu.top + i];
            if (!(m & 0x4000)) {
                s32 id = m & 0x7FFF;

                if (!(m & 0x8000)) {
                    col = 0x404040;
                }
                menuDrawName(menuArchiveText(0, gSave.items[id]), px[1] + 0x34, i * 24 + 0x2B, col);
                if (gSave.items[id] == 0x40) {
                    formatText(buf3, fmt2, 2);
                } else {
                    formatText(buf3, fmt2, gSave.itemCounts[id]);
                }
                menuDrawFontDigits(px[1] + 0xC4, i * 24 + 0x2B, buf3, (s32)(gOt + 5), col);
            }
        }
        e = 0;
        if (gMenu.page == 0) {
            switch (gMenu.line[0]) {
            case 0:
                e = a0;
                break;
            case 1:
                e = b0;
                break;
            case 2:
            case 3:
            case 4:
                e = old[gMenu.line[0] - 2];
                break;
            }
        } else {
            e = gEquipList[gMenu.top + gMenu.line[1]];
            if (e & 0x4000) {
                e = 0;
            } else {
                e = gSave.items[e & 0x3FFF];
            }
        }
        if (e != 0) {
            menuDrawName(menuMessage(gEquipTexts, e * 3), 0x120, 0x154, 0x808080);
            menuDrawName(menuMessage(gEquipTexts, e * 3 + 1), 0x120, 0x164, 0x808080);
            menuDrawName(menuMessage(gEquipTexts, e * 3 + 2), 0x120, 0x174, 0x808080);
        }
        if (gEquipDrawsRight != 0) {
            if (gMenu.listFrames < 11) {
                lineListChange();
                lineListChange();
                tmp[0] = 0;
                if (lineListNext(tmp) == 0) {
                    gMenu.listFrames = 11;
                } else {
                    gMenu.listFrames++;
                }
            } else if (gMenu.listFrames < 17) {
                gMenu.listFrames++;
            }
        }
    }
    if (gMenu.frames == 0 && gMenu.delay == 0 && gMenu.listFrames == 17) {
        if (PAD.pressed & PAD_CANCEL) {
            menuPlaySound(6);
            if (gMenu.page == 0) {
                memFree(gEquipUses);
                memFree(gMenu.equipment);
                memFree(gEquipList);
                memFree(gEquipTexts);
                gMenu.item = 2;
                gMenuLeavesPage = 1;
                gMenu.firstPage = 1;
                return 1;
            }
            gMenu.page = 0;
            gMenu.listFrames = 11;
            equipDrawHalfLater(2, 2);
        }
        if (menuFirstMember() == -1) {
            if (PAD.pressed & 4) {
                menuPlaySound(1);
                memFree(gEquipUses);
                memFree(gMenu.equipment);
                memFree(gEquipList);
                memFree(gEquipTexts);
                equipBeginLoad();
                gMenuLeavesPage = 1;
                gMenu.member--;
                if (gMenu.member < 0) {
                    gMenu.member = gPartyCount - 1;
                }
                return 4;
            }
            if (PAD.pressed & 8) {
                menuPlaySound(1);
                memFree(gEquipUses);
                memFree(gMenu.equipment);
                memFree(gEquipList);
                memFree(gEquipTexts);
                equipBeginLoad();
                gMenuLeavesPage = 1;
                gMenu.member++;
                if (gMenu.member >= gPartyCount) {
                    gMenu.member = 0;
                }
                return 4;
            }
        }
    }
    return 0;
}

/* Make the list of key items; at least 15 lines. */
void keyItemMakeList(void) {
    s32 i;

    gMenu.count = 0;
    for (i = 0x3F; i >= 0; i--)
        gKeyItemLines[i] = 0;
    for (i = 0; i < 0x40; i++) {
        s32 w, b;

        if (i < 32) {
            w = 0;
            b = i;
        } else {
            w = 1;
            b = i - 32;
        }
        if (gSave.keyItems[w] & (1 << b)) {
            gKeyItemLines[gMenu.count] = i + 1;
            gMenu.count++;
        }
    }
    if (gMenu.count < 0xF)
        gMenu.count = 0xF;
}

/* Key item on this line, 0: none. */
s32 keyItemOnLine(s32 line) {
    if (line < gMenu.count)
        return gKeyItemLines[line];
    return 0;
}

/* Set up the key item page. */
void keyItemPageInit(void) {
    u8 unused[0x20]; /* FAKE: unused stack slot */
    static const RECT r0 = { 0x220, 0, 0x20, 0x100 }; /* gcc must not share it: probably another source file in the original */
    RECT r = r0;
    s32 b;

    gKeyItemLines = memAlloc(0x80, 0, 6);
    fileSetDirectory(9);
    b = (s32)memAlloc(fileSize(0xB5), 0, 6);
    gKeyItemTexts = (void *)b;
    fileLoad(0xB5, (void *)b, 0);
    filesWait(0);
    menuClearOffsets();
    gMenu.frames = 0;
    gMenu.top = 0;
    gMenu.listFrames = 0;
    gKeyItemPictureNew = 1;
    gKeyItemPictureState = 0;
    gKeyItemPicture = 0;
    gMenu.delay = 4;
    keyItemMakeList();
    gMenu.page = 0;
    gMenu.line[1] = 0;
    gMenu.line[0] = 0;
    gKeyItemPicture = 0;
    gKeyItemLoadOld = 0;
    gMenuBrightness = 0x80;
}

/* The picture of a key item, 256 x 256. */
void keyItemDrawPicture(s32 x, s32 y, void *ot, s32 col) {
    POLY_FT4 *p = (POLY_FT4 *)gPacket;

    gPacket = (u8 *)(p + 1);
    setXY4(p, x, y, x + 0xFF, y, x, y + 0xFF, x + 0xFF, y + 0xFF);
    setUV4(p, 0, 0, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF);
    p->tpage = 0x89;
    p->clut = 0x7000;
    *(s32 *)&p->r0 = col;
    setPolyFT4(p);
    AddPrim(ot, p);
}

/* Run the key item page for one frame. The picture of the item is loaded when the cursor stands still.
 * Time Shifter (0x3E) also shows its two buttons. */
s32 keyItemPage(void) {
    s32 ids[6] = { 13, 29, 14, 30, 15, 31 };
    s32 unused[6]; /* FAKE: unused stack slot */
    u8 name[0x90];
    s32 x1 = 0x23;
    s32 y1 = 0x1E;
    s32 x2 = 0xEE;
    s32 y2 = 0x13E;
    s32 i, n, dy, dy2;

    if (gMenu.frames) {
        gMenu.frames--;
    }
    menuDrawPart(x1, y1, gMenuWindowParts[0], 0x3D, gOt + 4, 0, 0x808080);
    menuDrawPart(x2, y2, gMenuWindowParts[0], 0x3E, gOt + 4, 0, 0x808080);
    menuDrawCursor(0x33, gMenu.line[0] * 24 + 0x2E, 1, gOt + 1);
    for (i = 0; i < 15; i++) {
        s32 no;

        if (gMenu.top + i >= gMenu.count) {
            break;
        }
        no = keyItemOnLine(gMenu.top + i);
        if (no) {
            dy = i * 24 + 0x10;
            menuDrawName(menuArchiveText(5, no), x1 + 0x28, y1 + dy, 0x808080);
        }
    }
    if (gMenu.listFrames >= 21) {
        s32 id;

        id = keyItemOnLine(gMenu.top + gMenu.line[0]);
        if (id) {
            for (i = 0; i < 3; i++) {
                dy2 = i * 24 + 0x10;
                menuDrawName(menuMessage(gKeyItemTexts, id * 3 + i), x2 + 8, y2 + dy2, 0x808080);
            }
        }
        if (id == 0x3E) {
            menuDrawPart(x2 + 0x20, y2 + 0x24, gMenuWindowParts[0], buttonForAction(0, 7) + 0x7C, gOt + 5, 0, 0x808080);
            menuDrawPart(x2 + 0x20, y2 + 0x3C, gMenuWindowParts[0], buttonForAction(0, 6) + 0x7C, gOt + 5, 0, 0x808080);
        }
    }
    if (PAD.repeat & PAD_UP) {
        menuPlaySound(1);
        gMenu.listFrames = 15;
        gKeyItemPictureNew = 1;
        gMenu.line[0]--;
        if (gMenu.line[0] < 0) {
            gMenu.line[0] = 0;
            gMenu.top--;
            if (gMenu.top < 0) {
                gMenu.top = 0;
            } else {
                gMenu.listFrames = 0;
                lineListUp();
            }
        }
    }
    if (PAD.repeat & PAD_DOWN) {
        menuPlaySound(1);
        gMenu.listFrames = 15;
        gKeyItemPictureNew = 1;
        gMenu.line[0]++;
        if (gMenu.line[0] >= 15) {
            gMenu.line[0] = 14;
            gMenu.top++;
            if (gMenu.top > gMenu.count - 15) {
                gMenu.top = gMenu.count - 15;
            } else {
                gMenu.listFrames = 0;
                lineListDown();
            }
        }
    }
    if (gKeyItemPictureNew) {
        s32 id;

        id = keyItemOnLine(gMenu.top + gMenu.line[0]);
        if (id) {
            if (gKeyItemPictureState == 1) {
                if (gKeyItemLoadOld) {
                    if (filesWait(1) == 0) {
                        gKeyItemLoadOld = 0;
                        gKeyItemPictureState = 0;
                    }
                } else {
                    if (filesWait(1)) {
                        filesCancel();
                    }
                    gKeyItemLoadOld = 1;
                }
            } else {
                fileSetDirectory(9);
                if (gKeyItemPicture) {
                    memFree(gKeyItemPicture);
                    gKeyItemPicture = 0;
                }
                gKeyItemPictureSize = fileSize(id + 0x73);
                gKeyItemPicture = memAlloc(gKeyItemPictureSize, 0, 6);
                fileLoad(id + 0x73, gKeyItemPicture, 0);
                gKeyItemPictureState = 1;
                gKeyItemPictureNew = 0;
            }
        }
    }
    if (gKeyItemPictureNew == 0 && gKeyItemPictureState == 2 && keyItemOnLine(gMenu.top + gMenu.line[0]) && gMenu.frames == 0 && gMenu.listFrames >= 21) {
        keyItemDrawPicture(0xEA, 0x24, gOt + 4, 0x808080);
    }
    if (gKeyItemPictureState == 1 && gKeyItemLoadOld == 0 && filesWait(1) == 0 && gMenu.listFrames >= 21) {
        gMenu.frames = 2;
        gKeyItemPictureState = 2;
        if (gKeyItemPictureSize >= 0x33) {
            timToVram(gKeyItemPicture, 0, 0x1C0, 0x240, 0);
        }
    }
    if (gMenu.listFrames < 15) {
        n = gMenu.listFrames;
        if (lineListChange() == 1) {
            n = 0;
        }
        if (lineListChange() == 2) {
            n = 14;
        }
        keyItemOnLine(gMenu.top + n);
        name[0] = 0;
        if (lineListNext(name) == 0) {
            gMenu.listFrames = 15;
        } else {
            gMenu.listFrames++;
        }
    } else if (gMenu.listFrames < 21) {
        gMenu.listFrames++;
    }
    if (PAD.pressed & PAD_CANCEL) {
        if (gMenu.delay == 0) {
            menuPlaySound(6);
            if (filesWait(1)) {
                filesCancel();
            }
            filesWait(0);
            memFree(gKeyItemLines);
            memFree(gKeyItemTexts);
            if (gKeyItemPicture) {
                memFree(gKeyItemPicture);
                gKeyItemPicture = 0;
            }
            menuPortraitsLoad();
            gMenu.item = 3;
            return gMenuLeavesPage = 1;
        }
        goto count;
    }
    if (gMenu.delay) {
    count:
        gMenu.delay--;
    }
    return 0;
}

/* Make textures of the Japanese texts of the settings (0) or of the buttons (1). Not called: the US
 * version uses the messages in gMenuTexts. */
void settingsJapanese(s32 which) {
    s32 i;

    switch (which) {
    case 0:
        for (i = 0; i < 0x1E; i++)
            gMenu.texts[i + 5] = menuUploadText(gSettingsJapanese[i], i + 5);
        break;
    case 1:
        for (i = 0; i < 0x1D; i++)
            gMenu.texts[i + 5] = menuUploadText(gButtonsJapanese[i], i + 5);
        break;
    }
}

/* Does the controller have motors? */
s32 settingsHasMotors(void) {
    return PadInfoAct(0, -1, 1) != 0;
}

/* Does the controller have sticks? */
s32 settingsHasSticks(void) {
    return gPadHasSticks != 0;
}

/* Is this setting on? */
s32 settingsGet(s32 setting) {
    Table8 t = gSettingBits;

    return gSaveSettings & t.w[setting];
}

/* Change this setting. */
void settingsToggle(s32 setting) {
    Table8 t = gSettingBits;

    gSave.settings ^= t.w[setting];
}

/* Put a button on a place of one of the tables of buttons. */
void buttonsSet(s32 table, s32 place, s32 button) {
    u32 *p;

    switch (table) {
    case 0:
        p = &gButtonsField;
        break;
    case 1:
        p = &gButtonsBattle;
        break;
    case 2:
        p = &gButtonsFieldMore;
        break;
    case 3:
        p = &gButtonsBattleMore;
        break;
    }
    *p = (*p & ~(0xF << (place * 4))) | ((button & 0xF) << (place * 4));
}

/* Swap two buttons. */
void buttonsSwap(s32 table, s32 place1, s32 place2) {
    s32 t = buttonForAction(table, place1);

    buttonsSet(table, place1, buttonForAction(table, place2));
    buttonsSet(table, place2, t);
}

/* Default buttons: 0 for the field, 1 for battle. */
void buttonsDefault(s32 where) {
    switch (where) {
    case 0:
        gButtonsField = 0x76543201;
        gButtonsBattle = 0x3210;
        return;
    case 1:
        gButtonsFieldMore = 0x76543201;
        gButtonsBattleMore = 0x3210;
        return;
    }
}

/* Set up the settings page. */
void settingsPageInit(void) {
    menuClearOffsets();
    menuPortraitKeep(0);
    gMenu.texts[0x24] = menuUploadText(gFrameNamesJapanese[gWindowFrame], 0x24);
    gMenu.frames = 0;
    gMenu.top = 0;
    gMenu.listFrames = 0;
    gMenu.line[0] = 0;
    gMenuBrightness = 0x80;
    gMenu.page = 0;
    if (gVibrationOn)
        gSave.settings |= 0x400;
    else
        gSave.settings &= ~0x400;
    gMenu.delay = 4;
}

/* Draw a window: four corners, the edges, then the see-through middle. */
void settingsDrawWindow(s32 x, s32 y, s32 w, s32 h) {
    CVECTOR c, d;
    POLY_FT4 *p;
    POLY_F4 *q;
    s32 k, m;
    DR_TPAGE *t;
    s32 tp = 0xAE;
    s32 cl = 0x7F50;
    s32 i, dx, dy, u, v;

    for (i = 0; i < 4; i++) {
        v = u = dy = dx = 0;
        p = (POLY_FT4 *)gPacket;
        gPacket = (u8 *)(p + 1);
        switch (i) {
        case 0:
            dx = -0x28;
            dy = -0x28;
            u = 0;
            v = 0;
            break;
        case 1:
            dx = w - 0x28;
            dy = -0x28;
            u = 0x28;
            v = 0;
            break;
        case 2:
            dx = -0x28;
            dy = h - 0x28;
            u = 0;
            v = 0x28;
            break;
        case 3:
            dx = w - 0x28;
            dy = h - 0x28;
            u = 0x28;
            v = 0x28;
            break;
        }
        setPolyFT4(p);
        setXY4(p, x + dx, y + dy, x + dx + 0x50, y + dy, x + dx, y + dy + 0x50, x + dx + 0x50, y + dy + 0x50);
        setUV4(p, u + 0x28, v, u + 0x4F, v, u + 0x28, v + 0x27, u + 0x4F, v + 0x27);
        setRGB0(p, 0x80, 0x80, 0x80);
        p->tpage = tp;
        p->clut = cl;
        AddPrim(gOt + 7, p);
    }
    for (i = 0; i < (w - 0x40) / 32; i++) {
        p = (POLY_FT4 *)gPacket;
        gPacket = (u8 *)(p + 1);
        setPolyFT4(p);
        setXY4(p, x + i * 0x20 + 0x28, y - 0x18, x + i * 0x20 + 0x48, y - 0x18, x + i * 0x20 + 0x28, y + 8, x + i * 0x20 + 0x48, y + 8);
        setUV4(p, 0, 0, 0xF, 0, 0, 0xF, 0xF, 0xF);
        setRGB0(p, 0x80, 0x80, 0x80);
        p->tpage = tp;
        p->clut = cl;
        AddPrim(gOt + 7, p);
        p = (POLY_FT4 *)gPacket;
        gPacket = (u8 *)(p + 1);
        setPolyFT4(p);
        setXY4(p, x + i * 0x20 + 0x28, y + h - 8, x + i * 0x20 + 0x48, y + h - 8, x + i * 0x20 + 0x28, y + h + 0x18, x + i * 0x20 + 0x48, y + h + 0x18);
        setUV4(p, 0, 0x10, 0xF, 0x10, 0, 0x1F, 0xF, 0x1F);
        setRGB0(p, 0x80, 0x80, 0x80);
        p->tpage = tp;
        p->clut = cl;
        AddPrim(gOt + 7, p);
    }
    for (i = 0; i < (h - 0x40) / 32; i++) {
        p = (POLY_FT4 *)gPacket;
        gPacket = (u8 *)(p + 1);
        setPolyFT4(p);
        setXY4(p, x - 0x18, y + i * 0x20 + 0x20, x + 8, y + i * 0x20 + 0x20, x - 0x18, y + i * 0x20 + 0x40, x + 8, y + i * 0x20 + 0x40);
        setUV4(p, 0x10, 0, 0x1F, 0, 0x10, 0xF, 0x1F, 0xF);
        setRGB0(p, 0x80, 0x80, 0x80);
        p->tpage = tp;
        p->clut = cl;
        AddPrim(gOt + 7, p);
        p = (POLY_FT4 *)gPacket;
        gPacket = (u8 *)(p + 1);
        setPolyFT4(p);
        setXY4(p, x + w - 8, y + i * 0x20 + 0x20, x + w + 0x18, y + i * 0x20 + 0x20, x + w - 8, y + i * 0x20 + 0x40, x + w + 0x18, y + i * 0x20 + 0x40);
        setUV4(p, 0x10, 0x10, 0x1F, 0x10, 0x10, 0x1F, 0x1F, 0x1F);
        setRGB0(p, 0x80, 0x80, 0x80);
        p->tpage = tp;
        p->clut = cl;
        AddPrim(gOt + 7, p);
    }
    c.r = 0x80;
    c.g = 0x80;
    c.b = 0x80;
    colorDarken(gWindowFrame, &c.r, &c.g, &c.b);
    d.r = (c.r * 255) / 128;
    d.g = (c.g * 255) / 128;
    d.b = (c.b * 255) / 128;
    for (k = 0; k < h / 64; k++) {
        for (m = 0; m < w / 64;) {
            p = (POLY_FT4 *)gPacket;
            gPacket = (u8 *)(p + 1);
            setXY4(p, x + m * 0x40, y + k * 0x40, x + m * 0x40 + 0x40, y + k * 0x40, x + m * 0x40, y + k * 0x40 + 0x40, x + m * 0x40 + 0x40, y + k * 0x40 + 0x40);
            setUV4(p, 0, 0x20, 0x1F, 0x20, 0, 0x3F, 0x1F, 0x3F);
            p->tpage = tp;
            p->clut = cl;
            *(u32 *)&p->r0 = *(u32 *)&c;
            setPolyFT4(p);
            SetSemiTrans(p, 1);
            AddPrim(gOt + 7, p);
            q = (POLY_F4 *)gPacket;
            {
                register POLY_F4 *r __asm__("$4") = q; /* FAKE: the original copies the pointer to a0 before the corners */
                q->x0 = x + m * 0x40;
                q->x2 = x + m * 0x40;
                m++;
                q->y0 = y + k * 0x40;
                q->x1 = x + m * 0x40;
                q->y1 = y + k * 0x40;
                q->y2 = y + k * 0x40 + 0x40;
                q->x3 = x + m * 0x40;
                q->y3 = y + k * 0x40 + 0x40;
                gPacket = (u8 *)(q + 1);
                *(u32 *)&q->r0 = *(u32 *)&d;
                setPolyF4(q);
                SetSemiTrans(r, 1);
            }
            AddPrim(gOt + 8, q);
        }
    }
    t = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(t + 1);
    setlen(t, 1);
    t->code[0] = 0xE1000240;
    AddPrim(gOt + 8, t);
}

/* The turning icon that shows loading. */
void settingsDrawLoading(s32 x, s32 y) {
    POLY_FT4 *p = (POLY_FT4 *)gPacket;

    gPacket = (u8 *)(p + 1);
    setPolyFT4(p);
    setXY4(p, x, y, x + 0x20, y, x, y + 0x20, x + 0x20, y + 0x20);
    setUV4(p, (gLoadingPicture + 4) * 16, 0x50, (gLoadingPicture + 4) * 16 + 0xF, 0x50, (gLoadingPicture + 4) * 16, 0x5F, (gLoadingPicture + 4) * 16 + 0xF, 0x5F);
    p->tpage = 0x8E;
    p->clut = 0x7F50;
    setRGB0(p, 0x80, 0x80, 0x80);
    AddPrim(gOt, p);
    gLoadingFrames++;
    if (gLoadingFrames >= 9) {
        gLoadingFrames = 0;
        gLoadingPicture = (gLoadingPicture + 1) & 3;
    }
}

/* Where a text of this width begins if it is in the middle. */
static __inline__ s32 ctr(s32 w) {
    return (0xB0 - w) / 2 + 0x36;
}

/* The preview of the chosen window frame, and its name. */
void settingsDrawPreview(s32 x) {
    s32 w;
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 q = x + 0x82;

    if (gFrameChanging == 0) {
        w = menuTextWidth(menuMessage(gMenuTexts, 0x5B));
        menuDrawText(menuMessage(gMenuTexts, 0x5B), q + ctr(w), 0x14A, 0x808080);
        w = menuTextWidth(menuMessage(gMenuTexts, gWindowFrame + 0x5C));
        menuDrawText(menuMessage(gMenuTexts, gWindowFrame + 0x5C), q + ctr(w), 0x162, 0x808080);
    }
    settingsDrawLoading(x + 0x14A, 0x172);
    settingsDrawWindow(x + 0xB2, 0x11A, 0xC0, 0x80);
}

/* The bar behind a choice. */
void settingsDrawBar(s32 x, s32 y, void *ot) {
    POLY_F4 *p = (POLY_F4 *)gPacket;

    gPacket = (u8 *)(p + 1);
    setPolyF4(p);
    setXY4(p, x, y, x + 0x52, y, x, y + 0x14, x + 0x52, y + 0x14);
    setRGB0(p, 0xA0, 0x60, 0);
    AddPrim(ot, p);
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", gSettingBits);

/* A line of the settings: name and two choices, with tabs between them in the text. */
void settingsDrawLine(s32 a, s32 x, s32 y, s32 w, s32 c0, s32 c1, s32 c2) {
    u8 buf[0x68];
    u8 sep[] = "\t\n";
    s32 i = 0;
    u8 *p;

    strcpy(buf, menuMessage(gMenuTexts, a));
    p = strtok(buf, sep);
    while (p != 0) {
        s32 c = 0x808080;

        if (i == 0) {
            c = c0;
        }
        if (i == 1) {
            c = c1;
            x = w + 0xCE;
        }
        if (i == 2) {
            c = c2;
            x += 0x62;
        }
        menuDrawText(p, x, y, c);
        i++;
        p = strtok(0, sep);
        if (i >= 3) {
            break;
        }
    }
}

/* The list of settings. The choices for vibration and the stick are dark if the controller has none. */
void settingsDrawList(s32 x, s32 y) {
    s32 i, d, c0, c1, c2, yy, oy;
    u8 buf[0x14];

    menuDrawPart(x, y, gMenuWindowParts[0], 0x40, gOt + 0xC, 0, 0x808080);
    for (i = 0, oy = 0x10; i < 5; i++) {
        d = 0;
        c1 = 0x808080;
        c2 = 0x808080;
        if (settingsGet(i) != 0) {
            c1 = 0x707070;
            d = 0x62;
        } else {
            c2 = 0x707070;
        }
        {
            s32 e1 = d + 0xE5;
            s32 X1 = x + e1;

            yy = y + oy;
            settingsDrawBar(X1, yy - 2, gOt + 0xB);
        }
        settingsDrawLine(i + 0x53, x + 0x18, yy, x + 0x18, 0x808080, c2, c1);
        oy += 24;
    }
    d = 0;
    c1 = 0x808080;
    c2 = 0x808080;
    if (settingsGet(5) != 0) {
        c1 = 0x707070;
        d = 0x62;
    } else {
        c2 = 0x707070;
    }
    {
        s32 e2 = d + 0xE5;
        s32 X2 = x + e2;

        settingsDrawBar(X2, y + 0x86, gOt + 0xB);
    }
    menuDrawPart(x + 0x18, y + 0x84, gMenuWindowParts[0], buttonForAction(0, 1) + 0x7C, gOt + 4, 0, 0x808080);
    settingsDrawLine(0x58, x + 0x30, y + 0x88, x + 0x18, 0x808080, c2, c1);
    d = 0;
    c0 = 0x808080;
    c1 = 0x808080;
    c2 = 0x808080;
    if (settingsGet(6) != 0) {
        c1 = 0x707070;
        d = 0x62;
    } else {
        c2 = 0x707070;
    }
    if (settingsHasMotors() == 0) {
        c1 = 0x404040;
        c2 = 0x404040;
        c0 = 0x404040;
    }
    if (c0 != 0x404040) {
        {
            s32 e3 = d + 0xE5;
            s32 X3 = x + e3;

            settingsDrawBar(X3, y + 0x9E, gOt + 0xB);
        }
    }
    settingsDrawLine(0x59, x + 0x18, y + 0xA0, x + 0x18, c0, c2, c1);
    d = 0;
    c0 = 0x808080;
    c1 = 0x808080;
    c2 = 0x808080;
    if (settingsGet(7) != 0) {
        c1 = 0x707070;
        d = 0x62;
    } else {
        c2 = 0x707070;
    }
    if (settingsHasSticks() == 0) {
        c1 = 0x404040;
        c2 = 0x404040;
        c0 = 0x404040;
    }
    if (buttonForAction(1, 0) == 0) {
        __builtin_strcpy(buf, "Left ");
    } else {
        __builtin_strcpy(buf, "Right ");
    }
    if (c0 != 0x404040) {
        {
            s32 e4 = d + 0xE5;
            s32 X4 = x + e4;

            settingsDrawBar(X4, y + 0xB6, gOt + 0xB);
        }
    }
    menuDrawText(buf, x + 0x18, y + 0xB8, c0);
    {
        s32 e5 = menuTextWidth(buf) + 0x18;

        settingsDrawLine(0x5A, x + e5, y + 0xB8, x + 0x18, c0, c2, c1);
    }
}

/* Head of the pages for the buttons, with arrows on both sides. */
void buttonsDrawHead(s32 n, s32 x, s32 y) {
    s32 t[2] = { 0x6B, 0x76 };
    s32 k, k2;
    s32 c = 0x808080;

    menuDrawPart(x, y, gMenuWindowParts[0], 0x43, gOt + 4, 0, c);
    menuDrawText(menuMessage(gMenuTexts, t[n]), x + 0x20, y + 0x12, 0x808080);
    y += 0x16;
    k = gButtonsArrow >> 16;
    k2 = k - 0x10;
    menuDrawPart(x - k2, y, gMenuWindowParts[7], 3, gOt + 4, 0, c);
    k += 0x130;
    menuDrawPart(x + k, y, gMenuWindowParts[7], 1, gOt + 4, 0, c);
    if (gButtonsArrow > 0x40000) {
        gButtonsArrow = 0;
    } else {
        gButtonsArrow += 0x3000;
    }
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", gButtonTextIds);

/* A text of the menu. */
static __inline__ u8 *msg(s32 n) {
    return menuMessage(gMenuTexts, n);
}

/* Buttons in the field. The last two say "Slow Motion" and "Fast Forward" with the Time Shifter, else "Not used". */
void buttonsDrawField(s32 x, s32 y) {
    Table8 a = gButtonTextIds;
    s32 b[8] = { 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71, 0x7E, 0x7E };
    s32 p0 = 0x10;
    s32 q0 = 0x14;
    s32 i, p, q;

    menuDrawPart(x, y, gMenuWindowParts[0], 0x41, gOt + 4, 0, 0x808080);
    if (gSave.keyItems[1] & 0x20000000) {
        b[6] = 0x72;
        b[7] = 0x73;
    }
    if (settingsGet(5) != 0) {
        b[1] = 0xB1;
    }
    for (i = 0; i < 8; i++) {
        q = i * 0x18 + 0x14;
        p = i * 0x18 + 0x10;
        menuDrawText(msg(b[i]), x + 0x54, y + q, 0x808080);
        menuDrawPart(x + 0x10, y + p, gMenuWindowParts[0], a.w[buttonForAction(0, i)], gOt + 4, 0, 0x808080);
    }
}

/* Sticks and more buttons in the field. */
void buttonsDrawFieldMore(s32 x, s32 y, s32 c) {
    s32 t[4] = { 0x74, 0x75, 0x6C, 0x6D };
    s32 i, h, h2, k, id;

    menuDrawPart(x, y, gMenuWindowParts[0], 0x42, gOt + 4, 0, c);
    for (i = 0; i < 4; i++) {
        k = i * 0x18 + 0x10;
        h = i * 0x18 + 0x14;
        if (i >= 2) {
            id = t[i];
            h = i * 0x18 + 0x14;
            menuDrawText(menuMessage(gMenuTexts, id), x + 0x64, y + h, c);
            menuDrawPart(x + 0x10, y + k, gMenuWindowParts[0], buttonForAction(1, i) + 0x4C, gOt + 4, 0, c);
        } else {
            id = t[i];
            h2 = i * 0x18 + 0x14;
            menuDrawText(menuMessage(gMenuTexts, id), x + 0x64, y + h2, c);
            if (buttonForAction(1, i)) {
                menuDrawText(gRightStickText, x + 0x10, y + h2, c);
            } else {
                menuDrawText(gLeftStickText, x + 0x10, y + h2, c);
            }
        }
    }
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", gRightStickText);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", gLeftStickText);

/* Buttons in battle. */
void buttonsDrawBattle(s32 x, s32 y) {
    Table8 a = gButtonTextIds;
    s32 b[8] = { 0x77, 0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7E, 0x7E };
    s32 p0 = 0x10;
    s32 q0 = 0x14;
    s32 i, id, p, q;

    menuDrawPart(x, y, gMenuWindowParts[0], 0x41, gOt + 4, 0, 0x808080);
    if (gSave.keyItems[1] & 0x20000000) {
        b[6] = 0x72;
        b[7] = 0x73;
    }
    for (i = 0; i < 8; i++) {
        q = i * 0x18 + 0x14;
        p = i * 0x18 + 0x10;
        id = b[i];
        menuDrawText(menuMessage(gMenuTexts, id), x + 0x54, y + q, 0x808080);
        menuDrawPart(x + 0x10, y + p, gMenuWindowParts[0], a.w[buttonForAction(2, i)], gOt + 4, 0, 0x808080);
    }
}

/* Sticks and more buttons in battle. */
void buttonsDrawBattleMore(s32 x, s32 y, s32 c) {
    s32 t[4] = { 0x7D, 0x7E, 0x77, 0x78 };
    s32 i, h, h2, k, id;

    menuDrawPart(x, y, gMenuWindowParts[0], 0x42, gOt + 4, 0, c);
    for (i = 0; i < 4; i++) {
        k = i * 0x18 + 0x10;
        h = i * 0x18 + 0x14;
        if (i >= 2) {
            id = t[i];
            h = i * 0x18 + 0x14;
            menuDrawText(menuMessage(gMenuTexts, id), x + 0x64, y + h, c);
            menuDrawPart(x + 0x10, y + k, gMenuWindowParts[0], buttonForAction(3, i) + 0x4C, gOt + 4, 0, c);
        } else {
            id = t[i];
            h2 = i * 0x18 + 0x14;
            menuDrawText(menuMessage(gMenuTexts, id), x + 0x64, y + h2, c);
            if (buttonForAction(3, i)) {
                menuDrawText(gRightStickText, x + 0x10, y + h2, c);
            } else {
                menuDrawText(gLeftStickText, x + 0x10, y + h2, c);
            }
        }
    }
}

/* The window that says which buttons quit and set the defaults. */
void buttonsDrawHelp(s32 x, s32 y) {
    s32 textX, innerX;

    menuDrawPart(x, y, gMenuWindowParts[0], 0x50, gOt + 4, 0, 0x808080);
    innerX = x + 0xC;
    menuDrawPart(innerX, y + 8, gMenuWindowParts[0], 0x48, gOt + 4, 0, 0x808080);
    menuDrawText(menuMessage(gMenuTexts, 0x7F), textX = x + 0x18, y + 0x28, 0x808080);
    menuDrawPart(innerX, y + 0x38, gMenuWindowParts[0], 0x49, gOt + 4, 0, 0x808080);
    menuDrawText(menuMessage(gMenuTexts, 0x80), textX, y + 0x58, 0x808080);
}

/* Draw page a of the buttons, with the cursor. */
void buttonsDrawPage(s32 a) {
    s32 col, x, y, n, m;

    col = (((s32 (*)(s32))settingsHasSticks)(a) == 0) ? (0x404040) : (0x808080);
    buttonsDrawHead(a, 0x20, 0x18);
    if (a == 0) {
        buttonsDrawField(0x20, 0x50);
        buttonsDrawFieldMore(0x20, 0x132, col);
    } else {
        buttonsDrawBattle(0x20, 0x50);
        buttonsDrawBattleMore(0x20, 0x132, col);
    }
    buttonsDrawHelp(0x178, 0x132);
    if (gMenu.line[1] >= 8) {
        x = 0x20;
        y = 0x132;
        n = gMenu.line[1] - 8;
    } else {
        x = 0x20;
        y = 0x50;
        n = gMenu.line[1];
    }
    m = n * 24 + 0x14;
    y += m;
    menuDrawCursor(x - 0x10, y, 1, gOt + 1);
}

/* Start to load a window frame. */
void settingsFrameLoad(s32 frame) {
    s32 h;

    fileSetDirectory(5);
    h = (s32)memAlloc(fileSize(frame + 0x725), 0, 6);
    gFrameFile = (void *)h;
    fileLoad(frame + 0x725, (void *)h, 0);
    gFrameLoading = 1;
    gMenu.texts[0x24] = menuUploadText(gFrameNamesJapanese[frame], 0x24);
}

/* If it is loaded: put it in VRAM. */
void settingsFrameLoaded(void) {
    if (filesWait(1) == 0 && gFrameLoading != 0) {
        gFrameLoading = 0;
        timToVram(gFrameFile, 0x100, 0x1FD, 0x380, 0);
        gFrameJustLoaded = 1;
        memFree(gFrameFile);
    }
}

/* The window preview slides out, the next frame is loaded, and it slides in from the other side. */
void settingsFrameChange(void) {
    if (gFrameChanging != 0) {
        switch (gFrameChangeStep) {
        case 0:
            if (gFramePreviewX < -0x190) {
                settingsFrameLoaded();
                if (gFrameLoading == 0) {
                    gFramePreviewX = 0x190;
                    gFrameChangeStep++;
                }
            } else {
                gFramePreviewX -= 0x1E;
            }
            break;
        case 1:
            if (gFramePreviewX < 0) {
                gFramePreviewX = 0;
                gFrameChangeStep = 0;
                gFrameChanging = 0;
            } else {
                gFramePreviewX -= 0x1E;
            }
            break;
        case 2:
            if (gFramePreviewX > 0x190) {
                settingsFrameLoaded();
                if (gFrameLoading == 0) {
                    gFramePreviewX = -0x190;
                    gFrameChangeStep++;
                }
            } else {
                gFramePreviewX += 0x1E;
            }
            break;
        case 3:
            if (gFramePreviewX > 0) {
                gFramePreviewX = 0;
                gFrameChangeStep = 0;
                gFrameChanging = 0;
            } else {
                gFramePreviewX += 0x1E;
            }
            break;
        }
    }
}

/* Run the settings page for one frame. */
s32 settingsPage(void) {
    s32 x = 0x30;
    s32 y = 0x2C;
    s32 i, k, t;

    switch (gMenu.page) {
    case 0:
        if (settingsGet(4)) {
            gButtonsStandard = 0;
        } else {
            gButtonsStandard = 1;
        }
        if (settingsGet(0)) {
            soundSetMono(1);
        } else {
            soundSetMono(0);
        }
        settingsDrawList(x, y);
        {
            s32 h = gMenu.line[0] * 24 + 0x10;

            menuDrawCursor(x - 8, y + h, 1, gOt + 1);
        }
        if (PAD.pressed & PAD_OK) {
            if (gMenu.line[0] == 1 && settingsGet(1)) {
                menuPlaySound(8);
                gMenu.page = 1;
            }
            if (gMenu.line[0] == 4 && settingsGet(4)) {
                menuPlaySound(8);
                gMenu.page = 2;
                gButtonsUnmapped = 1;
            }
        }
        if (gMenu.line[0] == 6 && !settingsHasMotors()) {
            gMenu.line[0]++;
        }
        if (gMenu.line[0] == 7 && !settingsHasSticks()) {
            gMenu.line[0] = 0;
        }
        if (PAD.repeat & PAD_UP) {
            menuPlaySound(1);
            gMenu.line[0]--;
            if (gMenu.line[0] < 0) {
                gMenu.line[0] = 7;
            }
            if (gMenu.line[0] == 7 && !settingsHasSticks()) {
                gMenu.line[0]--;
            }
            if (gMenu.line[0] == 6 && !settingsHasMotors()) {
                gMenu.line[0]--;
            }
            gMenu.delay = 3;
        }
        if (PAD.repeat & PAD_DOWN) {
            menuPlaySound(1);
            gMenu.line[0]++;
            if (gMenu.line[0] == 6 && !settingsHasMotors()) {
                gMenu.line[0]++;
            }
            if (gMenu.line[0] == 7 && !settingsHasSticks()) {
                gMenu.line[0]++;
            }
            if (gMenu.line[0] >= 8) {
                gMenu.line[0] = 0;
            }
            gMenu.delay = 3;
        }
        if (*(s32 *)&PAD & 0xA0000000) {
            menuPlaySound(1);
            settingsToggle(gMenu.line[0]);
            gMenu.delay = 3;
        }
        if (PAD.pressed & PAD_CANCEL) {
            if (gMenu.delay == 0) {
                menuPlaySound(6);
                settingsUse(1);
                gMenuLeavesPage = 1;
                gMenu.item = 4;
                gButtonsUnmapped = 0;
                return 1;
            }
            break;
        }
        break;
    case 1:
        settingsDrawList(0x30, 0x2C);
        t = gFrameArrow >> 16;
        menuDrawPart(0x5E - t, 0x152, gMenuWindowParts[7], 3, gOt + 4, 0, 0x808080);
        menuDrawPart(t + 0x1AE, 0x152, gMenuWindowParts[7], 1, gOt + 4, 0, 0x808080);
        if (gFrameArrow > 0x40000) {
            gFrameArrow = 0;
        } else {
            gFrameArrow += 0x3000;
        }
        if ((PAD.pressed & PAD_OK) && gFrameChanging == 0) {
            gMenu.page = 0;
            menuPlaySound(8);
        }
        if ((PAD.repeat & PAD_LEFT) && gFrameChanging == 0) {
            menuPlaySound(1);
            do {
                if (gWindowFrame == 0) {
                    gWindowFrame = 14;
                } else {
                    gWindowFrame--;
                }
            } while (!((gSave.windowPictures >> gWindowFrame) & 1));
            settingsFrameLoad(gWindowFrame);
            gFrameChanging = 1;
            gFrameChangeStep = 2;
        }
        if ((PAD.repeat & PAD_RIGHT) && gFrameChanging == 0) {
            menuPlaySound(1);
            do {
                if (gWindowFrame == 14) {
                    gWindowFrame = 0;
                } else {
                    gWindowFrame++;
                }
            } while (!((gSave.windowPictures >> gWindowFrame) & 1));
            settingsFrameLoad(gWindowFrame);
            gFrameChanging = 1;
            gFrameChangeStep = 0;
        }
        if (gFrameJustLoaded == 0) {
            settingsDrawPreview(gFramePreviewX);
        }
        gFrameJustLoaded = 0;
        settingsFrameChange();
        break;
    case 2:
    case 3:
        buttonsDrawPage(gMenu.page - 2);
        if (PAD.pressed & (PAD_LEFT | PAD_RIGHT)) {
            if (gMenu.page == 2) {
                gMenu.page = 3;
            } else {
                gMenu.page = 2;
            }
        }
        if ((PAD.pressed & 0x800) && !(PAD.held & 0xF7FF)) {
            menuPlaySound(8);
            gMenu.page = 0;
            gButtonsUnmapped = 0;
            break;
        }
        if (PAD.pressed & 0x100) {
            menuPlaySound(1);
            buttonsDefault(gMenu.page - 2);
        }
        if (settingsHasSticks()) {
            gMenu.last[1] = 11;
        } else {
            gMenu.last[1] = 7;
        }
        if (gMenu.line[1] > gMenu.last[1]) {
            gMenu.line[1] = gMenu.last[1];
        }
        if (PAD.repeat & PAD_UP) {
            menuPlaySound(1);
            gMenu.line[1]--;
            if (gMenu.line[1] < 0) {
                gMenu.line[1] = gMenu.last[1];
            }
        }
        if (PAD.repeat & PAD_DOWN) {
            menuPlaySound(1);
            gMenu.line[1]++;
            if (gMenu.line[1] > gMenu.last[1]) {
                gMenu.line[1] = 0;
            }
        }
        if (gMenu.line[1] < 8) {
            k = -1;
            if (PAD.repeat & PAD_OK) {
                k = 0;
            }
            if (PAD.repeat & PAD_CANCEL) {
                k = 1;
            }
            if (PAD.repeat & 0x80) {
                k = 2;
            }
            if (PAD.repeat & 0x10) {
                k = 3;
            }
            if (PAD.repeat & 4) {
                k = 4;
            }
            if (PAD.repeat & 8) {
                k = 5;
            }
            if (PAD.repeat & 1) {
                k = 6;
            }
            if (PAD.repeat & 2) {
                k = 7;
            }
            if (k >= 0) {
                menuPlaySound(1);
                for (i = 0; buttonForAction((gMenu.page - 2) * 2, i) != k; i++) {
                }
                buttonsSwap((gMenu.page - 2) * 2, i, gMenu.line[1]);
            }
        } else if (PAD.repeat & PAD_OK) {
            menuPlaySound(1);
            if (gMenu.line[1] < 10) {
                buttonsSwap((gMenu.page - 2) * 2 | 1, 0, 1);
            } else {
                buttonsSwap((gMenu.page - 2) * 2 | 1, 2, 3);
            }
        }
        break;
    }
    if (gMenu.delay != 0) {
        gMenu.delay--;
    }
    return 0;
}

/* Go from the menu to the memory card pages: save the VRAM, set up their screen. */
void cardPageInit(void) {
    u8 unused[0x20]; /* FAKE: unused stack slot */
    static const RECT r0 = { 0x220, 0, 0x20, 0x100 }; /* gcc must not share it: probably another source file in the original */
    RECT r = r0;
    DRAWENV *d;

    ResetGraph(1);
    packetBuffersFree();
    packetBuffersMake(0x3E80, 1);
    ClearOTagR(gDrawBuffers[0].ot, 0x1008);
    ClearOTagR(gDrawBuffers[1].ot, 0x1008);
    cardStart();
    menuClearOffsets();
    menuPortraitKeep(gMenu.member);
    gMenu.last[0] = 4;
    gMenu.top = 0;
    gMenu.listFrames = 0;
    gMenu.item = 0;
    gMenu.page = 0;
    gMenu.line[1] = 0;
    gMenu.line[0] = 0;
    gMenu.last[1] = 10;
    gMenuBrightness = 0x80;
    if (gMenuKind == 0) {
        SetDispMask(0);
        gCardVramKept = memAlloc(0xE000, 0, 6);
        setRECT(&r, 0x200, 0xE0, 0x80, 0xE0);
        StoreImage2(&r, gCardVramKept);
        DrawSync(0);
        ClearImage2(&r, 0, 0, 0);
        cardSetMessages(0);
        SetDefDrawEnv(&gDrawBuffers[0].draw, 0, 0, 0x280, 0x1C0);
        SetDefDispEnv(&gDrawBuffers[0].disp, 0, 0, 0x280, 0x1C0);
        d = &gDrawBuffers[1].draw;
        SetDefDrawEnv(d, 0, 0, 0x280, 0x1C0);
        SetDefDispEnv(&gDrawBuffers[1].disp, 0, 0, 0x280, 0x1C0);
        gDrawBuffers[1].disp.screen.w = gDrawBuffers[0].disp.screen.w = 0x100;
        gDrawBuffers[1].disp.screen.h = gDrawBuffers[0].disp.screen.h = 0xD8;
        gDrawBuffers[1].disp.screen.y = gDrawBuffers[0].disp.screen.y = 10;
        gDrawBuffers[1].disp.screen.x = gDrawBuffers[0].disp.screen.x = 0;
        gDrawBuffers[0].draw.isbg = gDrawBuffers[1].draw.isbg = 0;
        gDrawBuffers[0].draw.dfe = gDrawBuffers[1].draw.dfe = 0;
        gDrawBuffers[0].draw.r0 = 0;
        gDrawBuffers[0].draw.g0 = 0;
        gDrawBuffers[0].draw.b0 = 0;
        setRGB0(d, 0, 0, 0);
        gCardPageBack = 0;
    } else {
        if (gMenuKind == 3) {
            gMenu.item = 0;
        } else {
            gCardTitleParts = resourceData(resourceFind(3, 0x6C746974)); /* "titl" */
            gMenu.item = 1;
        }
        gMenu.page = 1;
        cardSetMessages(1);
        gCardPageBack = 1;
    }
    if (gMenuKind != 1 && gMenuKind != 2) {
        r.x = 0x200;
        r.w = 0x40;
        r.y = 0;
        r.h = 0x100;
        MoveImage2(&r, 0x280, 0);
        DrawSync(0);
        gLetterClutOffset = 0x80;
    } else {
        gLetterClutOffset = 0x1C0;
    }
    gCardHeaders = memAlloc(0x1680, 0, 6);
    gCardPortraitFiles[0] = memAlloc(0x1220, 0, 6);
    gCardPortraitFiles[1] = memAlloc(0x1220, 0, 6);
    gCardPortraitFiles[2] = memAlloc(0x1220, 0, 6);
    if (gSaveSettings & 1) {
        gCardBlock = gCardBlockLast;
        gCard = gCardLast;
    } else {
        gCardBlock = 0;
        gCard = 0;
    }
    gCardSaves = 0;
    gCardLoads = 0;
    gCardPackedSize = 0;
    gCardTextsShown = 0;
    gCardUnused3C80 = 0;
    gCardPortraitsLeft = 0;
    gCardPortraitsStop = 0;
    gCardFileChanged = 0;
    gMenu.frames = 0;
    gMenu.delay = 10;
}

/* Put back the VRAM that cardPageInit saved. */
void cardPageRestoreVram(void) {
    RECT r;

    if (gMenuKind == 0) {
        setRECT(&r, 0x200, 0xE0, 0x80, 0xE0);
        LoadImage(&r, gCardVramKept);
        DrawSync(0);
        memFree(gCardVramKept);
    }
}

/* Collect the buttons at each VSync too: saving and loading take long. */
void cardButtonsOn(void) {
    gVblankReadsButtons = 1;
    gPadVibration = 0;
    gVblankButtons = 0;
}

/* Stop that. */
void cardButtonsOff(void) {
    gVblankReadsButtons = 0;
}
