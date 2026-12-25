#include "menu.h"
#include "ov_menu/menu_parts.h"

/* The page of the items. */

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

INCLUDE_RODATA("asm/ov_menu/nonmatchings/page_items", gElementTextureArea);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/page_items", gLynxName);

static const u8 fmt_801F23BC[] = "%3d";

/* The list of characters on the item page, 12 lines at a time. */
void itemDrawCharacters(s32 left, s32 top) {
    u8 buf[0x10];
    s32 i, z, y;

    menuDrawPart(left, top, gMenuWindowParts[0], 0x8F, gOt + 5, 0, 0x808080);
    menuDrawCursor(left - 8, top + gMenu.line[2] * 20 + 10, 1, gOt + 4);
    if (gItemListTop + 12 < 0x2C) {
        listArrowDraw(left + 0xE5, top + 0xE3, 0, 1, gMenuWindowParts[7]);
    }
    if (gItemListTop > 0) {
        listArrowDraw(left + 0xE5, top + 0x12, 1, 0, gMenuWindowParts[7]);
    }
    for (i = 0; i < 12; i++) {
        if (charIsAvailable(i + gItemListTop) != 0) {
            if (i + gItemListTop == 0 && (gSave.chars[0].element & 0x10)) {
                s32 y = i * 20 + 8;

                menuDrawText(gLynxName, left + 0x10, top + y, 0x808080);
            } else {
                s32 y = i * 20 + 8;

                menuDrawName((u8 *)&gSave.names[i + gItemListTop], left + 0x10, top + y, 0x808080);
            }
            z = i * 20 + 10;
            menuDrawPart(left + 0x74, top + z, gMenuWindowParts[0], 0x8E, gOt + 5, 0, 0x808080);
            formatText(buf, fmt_801F23BC, gSave.chars[i + gItemListTop].hp);
            menuDrawDigitsWhite(left + 0x90, top + z, buf, gOt);
            formatText(buf, fmt_801F23BC, gSave.chars[i + gItemListTop].maxHp);
            menuDrawDigitsWhite(left + 0xC0, top + z, buf, gOt);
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
    s32 i, j, n, barCount, arrow, idx, item, who, listX, listY, infoX, infoY, textX, textY, color, target, entry, chosen, nextPage;

    listX = 0xFD;
    listY = 0x1B;
    infoX = 0xFD;
    infoY = 0x14C;
    gMenu.frames++;
    if (gMenu.delay != 0) {
        gMenu.delay--;
    }
    if ((gMenu.page == 0) & (gMenu.frames >= 3)) {
        DrawBuffer *buffer;

        setRECT(&gDrawBuffers[0].draw.clip, 0xFA, 0, 0x106, 0x1C0);
        buffer = &gDrawBuffers[1];
        setRECT(&buffer->draw.clip, 0xFA, 0, 0x106, 0x1C0);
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
            DrawBuffer *buffer;

            setRECT(&gDrawBuffers[0].draw.clip, 0, 0, 0xFA, 0x1C0);
            buffer = &gDrawBuffers[1];
            setRECT(&buffer->draw.clip, 0, 0, 0xFA, 0x1C0);
            nextPage = gMenu.nextPage;
            gMenu.pageChanges = 0;
            gMenu.nextPage = 0;
            gMenu.page = nextPage;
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
        menuDrawPart(listX, listY, gMenuWindowParts[0], 0xBA, gOt + 5, 0, 0x808080);
        for (i = 0; i < 11; i++) {
            s32 kind = 0;
            s32 col = 0x909090;
            s32 x = listX + 0x30;
            s32 y = listY + i * 24 + 0x14;
            s32 lineY = i * 24 + 0xF;

            if (gMenu.top + i >= gMenu.count) {
                break;
            }
            if (gMenu.frames < 3) {
                break;
            }
            if (i == gMenu.line[gMenu.page]) {
                col = 0x7A6AA5;
            }
            entry = gMenuElementList[gMenu.top + i];
            if (entry != -1) {
                s32 id = entry & 0x3FFF;
                s32 cnt = gSave.elementCounts[id];
                s32 element = gSave.elements[id];

                if (element != 0) {
                    menuDrawName(menuArchiveText(4, element), x + (0x80 - menuNameWidth(menuArchiveText(4, element))) / 2, y, col);
                    formatText(buf, gFormat2, cnt);
                    menuDrawFontDigits(x + 0x98, y, buf, (s32)(gOt + 5), col);
                    color = gElements[element].color;
                    for (j = 2; j < 8; j++) {
                        if ((color >> j) & 1) {
                            kind = j - 2;
                        }
                    }
                    menuDrawPart(listX + 0x16, listY + lineY, gMenuWindowParts[kind + 1], 3, gOt + 5, 0, 0x707070);
                }
            }
        }
        if (gMenu.frames >= 3) {
            textX = infoX + 8;
            textY = infoY + 8;
            if (gMenu.top + gMenu.line[gMenu.page] < gMenu.count) {
                chosen = gMenuElementList[gMenu.top + gMenu.line[gMenu.page]];
                if (chosen != -1) {
                    s32 element = gSave.elements[chosen & 0x3FFF];

                    menuDrawName(menuArchiveText(2, element * 3 + 1), textX, textY + 0x24, 0x808080);
                    menuDrawName(menuArchiveText(2, element * 3 + 2), textX, textY + 0x36, 0x808080);
                    if (gElements[element].flags & 0x10) {
                        menuDrawText(menuMessage(gMenuTexts, 0xA3), textX, textY + 0x12, 0x808080);
                    }
                    menuDrawText(gLevelText, textX, textY, 0x808080);
                    formatText(num, gFormat1, gElements[element].level);
                    menuDrawFontDigits(textX + 0x20, textY, num, (s32)(gOt + 5), 0x808080);
                    menuDrawPart(textX + 0x34, textY - 2, gMenuDigits, 1, gOt + 5, 0, 0x808080);
                    menuDrawPart(textX + 0x34, textY + 4, gMenuDigits, 2, gOt + 5, 0, 0x808080);
                    formatText(num, gFormat1, gElements[element].range & 0xF);
                    menuDrawFontDigits(textX + 0x3C, textY, num, (s32)(gOt + 5), 0x808080);
                    textX = infoX + 0x5C;
                    target = gElements[element].target;
                    if ((target & 0xC0) == 0xC0) {
                        if (target & 0x10) {
                            menuDrawText(menuMessage(gMenuTexts, 0x9F), textX, textY, 0x808080);
                        } else {
                            menuDrawText(menuMessage(gMenuTexts, 0xA0), textX, textY, 0x808080);
                        }
                    } else if (target & 0x80) {
                        if (target & 0x10) {
                            menuDrawText(menuMessage(gMenuTexts, 0x9B), textX, textY, 0x808080);
                        } else {
                            menuDrawText(menuMessage(gMenuTexts, 0x9D), textX, textY, 0x808080);
                        }
                    } else {
                        if (target & 0x10) {
                            menuDrawText(menuMessage(gMenuTexts, 0x9C), textX, textY, 0x808080);
                        } else {
                            menuDrawText(menuMessage(gMenuTexts, 0x9E), textX, textY, 0x808080);
                        }
                    }
                }
            }
            barCount = gMenu.count;
            if (barCount < 11) {
                barCount = 11;
            }
            arrow = gItemScrollArrow >> 16;
            if (gMenu.top > 0) {
                s32 offset = arrow - 8;

                menuDrawPart(listX + 0xE8, listY - offset, gMenuWindowParts[7], 5, gOt + 4, 0, 0x808080);
            }
            if (gMenu.top < barCount - 11) {
                s32 offset = arrow + 0x11C;

                menuDrawPart(listX + 0xE8, listY + offset, gMenuWindowParts[7], 7, gOt + 4, 0, 0x808080);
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
        menuDrawPart(infoX, infoY, gMenuWindowParts[0], 0x36, gOt + 5, 0, 0x808080);
        menuDrawCursor(listX - 2, listY + gMenu.line[0] * 24 + 0x14, 1, gOt + 4);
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
