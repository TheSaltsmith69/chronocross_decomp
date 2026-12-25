#include "menu.h"
#include "ov_menu/menu_parts.h"

/* The page of the key items. */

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
    POLY_FT4 *poly = (POLY_FT4 *)gPacket;

    gPacket = (u8 *)(poly + 1);
    setXY4(poly, x, y, x + 0xFF, y, x, y + 0xFF, x + 0xFF, y + 0xFF);
    setUV4(poly, 0, 0, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF);
    poly->tpage = 0x89;
    poly->clut = 0x7000;
    *(s32 *)&poly->r0 = col;
    setPolyFT4(poly);
    AddPrim(ot, poly);
}

/* Run the key item page for one frame. The picture of the item is loaded when the cursor stands still.
 * Time Shifter (0x3E) also shows its two buttons. */
s32 keyItemPage(void) {
    s32 ids[6] = { 13, 29, 14, 30, 15, 31 };
    s32 unused[6]; /* FAKE: unused stack slot */
    u8 name[0x90];
    s32 listX = 0x23;
    s32 listY = 0x1E;
    s32 infoX = 0xEE;
    s32 infoY = 0x13E;
    s32 i, n, dy, dy2;

    if (gMenu.frames) {
        gMenu.frames--;
    }
    menuDrawPart(listX, listY, gMenuWindowParts[0], 0x3D, gOt + 4, 0, 0x808080);
    menuDrawPart(infoX, infoY, gMenuWindowParts[0], 0x3E, gOt + 4, 0, 0x808080);
    menuDrawCursor(0x33, gMenu.line[0] * 24 + 0x2E, 1, gOt + 1);
    for (i = 0; i < 15; i++) {
        s32 number;

        if (gMenu.top + i >= gMenu.count) {
            break;
        }
        number = keyItemOnLine(gMenu.top + i);
        if (number) {
            dy = i * 24 + 0x10;
            menuDrawName(menuArchiveText(5, number), listX + 0x28, listY + dy, 0x808080);
        }
    }
    if (gMenu.listFrames >= 21) {
        s32 id;

        id = keyItemOnLine(gMenu.top + gMenu.line[0]);
        if (id) {
            for (i = 0; i < 3; i++) {
                dy2 = i * 24 + 0x10;
                menuDrawName(menuMessage(gKeyItemTexts, id * 3 + i), infoX + 8, infoY + dy2, 0x808080);
            }
        }
        if (id == 0x3E) {
            menuDrawPart(infoX + 0x20, infoY + 0x24, gMenuWindowParts[0], buttonForAction(0, 7) + 0x7C, gOt + 5, 0, 0x808080);
            menuDrawPart(infoX + 0x20, infoY + 0x3C, gMenuWindowParts[0], buttonForAction(0, 6) + 0x7C, gOt + 5, 0, 0x808080);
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
    }
    if (gMenu.delay) {
        gMenu.delay--;
    }
    return 0;
}
