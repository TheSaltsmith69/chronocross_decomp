#include "menu.h"
#include "ov_menu/menu_parts.h"

/* Start and end of the memory card page. */

/* Go from the menu to the memory card pages: save the VRAM, set up their screen. */
void cardPageInit(void) {
    u8 unused[0x20]; /* FAKE: unused stack slot */
    static const RECT r0 = { 0x220, 0, 0x20, 0x100 }; /* gcc must not share it: probably another source file in the original */
    RECT r = r0;
    DRAWENV *draw;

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
        draw = &gDrawBuffers[1].draw;
        SetDefDrawEnv(draw, 0, 0, 0x280, 0x1C0);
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
        setRGB0(draw, 0, 0, 0);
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
