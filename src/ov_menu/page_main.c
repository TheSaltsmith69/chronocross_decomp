#include "menu.h"
#include "ov_menu/menu_parts.h"

/* The first page of the menu. */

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
void mainPageDrawCharacters(s32 left, s32 top) {
    u8 buf[0x10];
    s32 i, z, y;

    menuDrawPart(left, top, gMenuWindowParts[0], 0x8D, gOt + 5, 0, 0x808080);
    menuDrawPart((gMainListArrow >> 16) + 0xF0, top + 0xAA, gMenuWindowParts[7], 1, gOt + 4, 0, 0x808080);
    if (gMainListArrow > 0x40000) {
        gMainListArrow = 0;
    } else {
        gMainListArrow += 0x3000;
    }
    if (gMainListTop + 17 < 0x2C) {
        listArrowDraw(left + 0xE5, top + 0x142, 0, 1, gMenuWindowParts[7]);
    }
    if (gMainListTop > 0) {
        listArrowDraw(left + 0xE5, top + 0x12, 1, 0, gMenuWindowParts[7]);
    }
    for (i = 0; i < 17; i++) {
        if (charIsAvailable(i + gMainListTop) != 0) {
            if (i + gMainListTop == 0 && (gSave.chars[0].element & 0x10)) {
                s32 y = i * 20 + 8;

                menuDrawText(str_801D9700, left + 0x10, top + y, 0x808080);
            } else {
                s32 y = i * 20 + 8;

                menuDrawName((u8 *)&gSave.names[i + gMainListTop], left + 0x10, top + y, 0x808080);
            }
            z = i * 20 + 10;
            menuDrawPart(left + 0x74, top + z, gMenuWindowParts[0], 0x8E, gOt + 5, 0, 0x808080);
            formatText(buf, fmt_801D9700, gSave.chars[i + gMainListTop].hp);
            menuDrawDigitsWhite(left + 0x90, top + z, buf, gOt);
            formatText(buf, fmt_801D9700, gSave.chars[i + gMainListTop].maxHp);
            menuDrawDigitsWhite(left + 0xC0, top + z, buf, gOt);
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
    s32 leftX = -0xF6;
    s32 rightX = 4;
    s32 dir[2] = { 1, -1 };
    s32 i, k, x, menuX, menuY, chosen, t, answerX;

    x = 0xFA;
    menuX = 8;
    menuY = 0x20;
    if (gMenu.frames == 1 && gMainPageChosen == 4) {
        gMenu.page = 4;
        mainPageOpenCharacters();
        {
            DrawBuffer *buffer;

            setRECT(&gDrawBuffers[0].draw.clip, 0, 0, 0xFA, 0x1C0);
            buffer = &gDrawBuffers[1];
            setRECT(&buffer->draw.clip, 0, 0, 0xFA, 0x1C0);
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
                        s32 *direction = &dir[k];
                        s32 slidePart = (30 - gMenu.slide) * 480;
                        s32 way = *direction;

                        gPortraitY[i] = (way * slidePart) / 30;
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
            leftX = ((20 - gMenu.slide) * 250) / 20 - 0xFA;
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
            rightX = -((20 - gMenu.slide) * 250) / 20;
            gMenu.slide--;
            gMenuButtonsOn = 0;
        } else {
            gMenuButtonsOn = 1;
            gMenu.page = gMainPageBefore;
            menuClearOffsets();
            {
                DrawBuffer *buffer;

                setRECT(&gDrawBuffers[0].draw.clip, 0, 0, 0x200, 0x1C0);
                buffer = &gDrawBuffers[1];
                setRECT(&buffer->draw.clip, 0, 0, 0x200, 0x1C0);
            }
        }
        break;
    }
    if (gMenu.page != 4) {
        s32 listY = 0x2A;

        for (i = 0; i < gPartyCount; i++) {
            menuDrawMember(x + i * 16 + gMemberX[i], i * 0x54 + listY + gMemberY[i], i, 0, gOt + 5);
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
        menuDrawPart(leftX, menuY, gMenuWindowParts[0], 0x8D, gOt + 5, 0, 0x808080);
        break;
    case 0x21:
        for (i = 0; i < gPartyCount; i++) {
            if (i < gPortraitsReady) {
                menuDrawPortrait(i, i * 72 + 16, 0, gOt + 0xA, 0x404040);
            }
        }
        menuDrawPart(rightX, menuY, gMenuWindowParts[0], 0x8D, gOt + 5, 0, 0x808080);
        break;
    case 4:
        for (i = 0; i < gPartyCount; i++) {
            if (i < gPortraitsReady) {
                menuDrawPortrait(i, i * 72 + 16, 0, gOt + 0xA, 0x404040);
            }
        }
        mainPageDrawCharacters(menuX, menuY);
        if (gMenu.item != 0) {
            if (gMainAsksTakeOff == 0) {
                menuDrawPart(menuX + 8, menuY + 0x162, gMenuWindowParts[0], buttonForAction(0, 0) + 0x7C, gOt + 5, 0, 0x808080);
                menuDrawText(menuMessage(gMenuTexts, 0x81), menuX + 0x20, menuY + 0x164, 0x808080);
                menuDrawCursor(menuX - 8, menuY + gMainListLine * 20 + 0xA, 1, gOt + 4);
                menuDrawPart(menuX + 8, menuY + 0x17A, gMenuWindowParts[0], buttonForAction(0, 3) + 0x7C, gOt + 5, 0, 0x808080);
                if (gMenu.item == 2) {
                    menuDrawText(menuMessage(gMenuTexts, 0x83), menuX + 0x20, menuY + 0x17C, 0x808080);
                } else {
                    menuDrawText(menuMessage(gMenuTexts, 0x82), menuX + 0x20, menuY + 0x17C, 0x808080);
                }
            } else {
                menuDrawCursor(menuX - 8, menuY + gMainListLine * 20 + 0xA, 0, gOt + 4);
                answerX = gMainAnswerNo * 80 + 0x30;
                menuDrawCursor(menuX + answerX, menuY + 0x17C, 1, gOt + 4);
                menuDrawText("Alright to proceed?", menuX + 0x10, menuY + 0x164, 0x808080);
                menuDrawText("Yes", menuX + 0x50, menuY + 0x17C, 0x808080);
                menuDrawText("No", menuX + 0xA0, menuY + 0x17C, 0x808080);
            }
        } else {
            menuDrawCursor(menuX - 8, menuY + gMainListLine * 20 + 0xA, 1, gOt + 4);
            menuDrawPart(menuX + 8, menuY + 0x162, gMenuWindowParts[0], buttonForAction(0, 0) + 0x7C, gOt + 5, 0, 0x808080);
            menuDrawText(menuMessage(gMenuTexts, 0x81), menuX + 0x20, menuY + 0x164, 0x808080);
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
                    DrawBuffer *buffer;

                    setRECT(&gDrawBuffers[0].draw.clip, 0, 0, 0xFA, 0x1C0);
                    buffer = &gDrawBuffers[1];
                    setRECT(&buffer->draw.clip, 0, 0, 0xFA, 0x1C0);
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
                chosen = gMainListTop + gMainListLine;
                if (gMainAsksTakeOff != 0) {
                    if (gMainAnswerNo != 0) {
                        menuPlaySound(1);
                    } else if (gMenu.item == 2) {
                        menuPlaySound(0x48);
                        equipmentAddOne(gSave.chars[chosen].accessories[0]);
                        equipmentAddOne(gSave.chars[chosen].accessories[1]);
                        equipmentAddOne(gSave.chars[chosen].accessories[2]);
                        gSave.chars[chosen].accessories[0] = 0;
                        gSave.chars[chosen].accessories[1] = 0;
                        gSave.chars[chosen].accessories[2] = 0;
                    } else {
                        menuPlaySound(0x17);
                        elemTakeAll(chosen);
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
