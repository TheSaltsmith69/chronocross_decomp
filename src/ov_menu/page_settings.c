#include "menu.h"
#include "ov_menu/menu_parts.h"

/* The pages of the settings and the buttons. */

typedef struct { s32 w[8]; } Table8;
extern const Table8 gSettingBits, gButtonTextIds;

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
    u32 *buttons;

    switch (table) {
    case 0:
        buttons = &gButtonsField;
        break;
    case 1:
        buttons = &gButtonsBattle;
        break;
    case 2:
        buttons = &gButtonsFieldMore;
        break;
    case 3:
        buttons = &gButtonsBattleMore;
        break;
    }
    *buttons = (*buttons & ~(0xF << (place * 4))) | ((button & 0xF) << (place * 4));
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
    CVECTOR frameColor, bright;
    POLY_FT4 *poly;
    POLY_F4 *middle;
    s32 k, count;
    DR_TPAGE *t;
    s32 tpage = 0xAE;
    s32 clut = 0x7F50;
    s32 i, dx, dy, u, v;

    for (i = 0; i < 4; i++) {
        v = u = dy = dx = 0;
        poly = (POLY_FT4 *)gPacket;
        gPacket = (u8 *)(poly + 1);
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
        setPolyFT4(poly);
        setXY4(poly, x + dx, y + dy, x + dx + 0x50, y + dy, x + dx, y + dy + 0x50, x + dx + 0x50, y + dy + 0x50);
        setUV4(poly, u + 0x28, v, u + 0x4F, v, u + 0x28, v + 0x27, u + 0x4F, v + 0x27);
        setRGB0(poly, 0x80, 0x80, 0x80);
        poly->tpage = tpage;
        poly->clut = clut;
        AddPrim(gOt + 7, poly);
    }
    for (i = 0; i < (w - 0x40) / 32; i++) {
        poly = (POLY_FT4 *)gPacket;
        gPacket = (u8 *)(poly + 1);
        setPolyFT4(poly);
        setXY4(poly, x + i * 0x20 + 0x28, y - 0x18, x + i * 0x20 + 0x48, y - 0x18, x + i * 0x20 + 0x28, y + 8, x + i * 0x20 + 0x48, y + 8);
        setUV4(poly, 0, 0, 0xF, 0, 0, 0xF, 0xF, 0xF);
        setRGB0(poly, 0x80, 0x80, 0x80);
        poly->tpage = tpage;
        poly->clut = clut;
        AddPrim(gOt + 7, poly);
        poly = (POLY_FT4 *)gPacket;
        gPacket = (u8 *)(poly + 1);
        setPolyFT4(poly);
        setXY4(poly, x + i * 0x20 + 0x28, y + h - 8, x + i * 0x20 + 0x48, y + h - 8, x + i * 0x20 + 0x28, y + h + 0x18, x + i * 0x20 + 0x48, y + h + 0x18);
        setUV4(poly, 0, 0x10, 0xF, 0x10, 0, 0x1F, 0xF, 0x1F);
        setRGB0(poly, 0x80, 0x80, 0x80);
        poly->tpage = tpage;
        poly->clut = clut;
        AddPrim(gOt + 7, poly);
    }
    for (i = 0; i < (h - 0x40) / 32; i++) {
        poly = (POLY_FT4 *)gPacket;
        gPacket = (u8 *)(poly + 1);
        setPolyFT4(poly);
        setXY4(poly, x - 0x18, y + i * 0x20 + 0x20, x + 8, y + i * 0x20 + 0x20, x - 0x18, y + i * 0x20 + 0x40, x + 8, y + i * 0x20 + 0x40);
        setUV4(poly, 0x10, 0, 0x1F, 0, 0x10, 0xF, 0x1F, 0xF);
        setRGB0(poly, 0x80, 0x80, 0x80);
        poly->tpage = tpage;
        poly->clut = clut;
        AddPrim(gOt + 7, poly);
        poly = (POLY_FT4 *)gPacket;
        gPacket = (u8 *)(poly + 1);
        setPolyFT4(poly);
        setXY4(poly, x + w - 8, y + i * 0x20 + 0x20, x + w + 0x18, y + i * 0x20 + 0x20, x + w - 8, y + i * 0x20 + 0x40, x + w + 0x18, y + i * 0x20 + 0x40);
        setUV4(poly, 0x10, 0x10, 0x1F, 0x10, 0x10, 0x1F, 0x1F, 0x1F);
        setRGB0(poly, 0x80, 0x80, 0x80);
        poly->tpage = tpage;
        poly->clut = clut;
        AddPrim(gOt + 7, poly);
    }
    frameColor.r = 0x80;
    frameColor.g = 0x80;
    frameColor.b = 0x80;
    colorDarken(gWindowFrame, &frameColor.r, &frameColor.g, &frameColor.b);
    bright.r = (frameColor.r * 255) / 128;
    bright.g = (frameColor.g * 255) / 128;
    bright.b = (frameColor.b * 255) / 128;
    for (k = 0; k < h / 64; k++) {
        for (count = 0; count < w / 64;) {
            poly = (POLY_FT4 *)gPacket;
            gPacket = (u8 *)(poly + 1);
            setXY4(poly, x + count * 0x40, y + k * 0x40, x + count * 0x40 + 0x40, y + k * 0x40, x + count * 0x40, y + k * 0x40 + 0x40, x + count * 0x40 + 0x40, y + k * 0x40 + 0x40);
            setUV4(poly, 0, 0x20, 0x1F, 0x20, 0, 0x3F, 0x1F, 0x3F);
            poly->tpage = tpage;
            poly->clut = clut;
            *(u32 *)&poly->r0 = *(u32 *)&frameColor;
            setPolyFT4(poly);
            SetSemiTrans(poly, 1);
            AddPrim(gOt + 7, poly);
            middle = (POLY_F4 *)gPacket;
            {
                register POLY_F4 *r __asm__("$4") = middle; /* FAKE: the original copies the pointer to a0 before the corners */
                middle->x0 = x + count * 0x40;
                middle->x2 = x + count * 0x40;
                count++;
                middle->y0 = y + k * 0x40;
                middle->x1 = x + count * 0x40;
                middle->y1 = y + k * 0x40;
                middle->y2 = y + k * 0x40 + 0x40;
                middle->x3 = x + count * 0x40;
                middle->y3 = y + k * 0x40 + 0x40;
                gPacket = (u8 *)(middle + 1);
                *(u32 *)&middle->r0 = *(u32 *)&bright;
                setPolyF4(middle);
                SetSemiTrans(r, 1);
            }
            AddPrim(gOt + 8, middle);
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
    POLY_FT4 *poly = (POLY_FT4 *)gPacket;

    gPacket = (u8 *)(poly + 1);
    setPolyFT4(poly);
    setXY4(poly, x, y, x + 0x20, y, x, y + 0x20, x + 0x20, y + 0x20);
    setUV4(poly, (gLoadingPicture + 4) * 16, 0x50, (gLoadingPicture + 4) * 16 + 0xF, 0x50, (gLoadingPicture + 4) * 16, 0x5F, (gLoadingPicture + 4) * 16 + 0xF, 0x5F);
    poly->tpage = 0x8E;
    poly->clut = 0x7F50;
    setRGB0(poly, 0x80, 0x80, 0x80);
    AddPrim(gOt, poly);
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
    s32 previewX = x + 0x82;

    if (gFrameChanging == 0) {
        w = menuTextWidth(menuMessage(gMenuTexts, 0x5B));
        menuDrawText(menuMessage(gMenuTexts, 0x5B), previewX + ctr(w), 0x14A, 0x808080);
        w = menuTextWidth(menuMessage(gMenuTexts, gWindowFrame + 0x5C));
        menuDrawText(menuMessage(gMenuTexts, gWindowFrame + 0x5C), previewX + ctr(w), 0x162, 0x808080);
    }
    settingsDrawLoading(x + 0x14A, 0x172);
    settingsDrawWindow(x + 0xB2, 0x11A, 0xC0, 0x80);
}

/* The bar behind a choice. */
void settingsDrawBar(s32 x, s32 y, void *ot) {
    POLY_F4 *poly = (POLY_F4 *)gPacket;

    gPacket = (u8 *)(poly + 1);
    setPolyF4(poly);
    setXY4(poly, x, y, x + 0x52, y, x, y + 0x14, x + 0x52, y + 0x14);
    setRGB0(poly, 0xA0, 0x60, 0);
    AddPrim(ot, poly);
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/page_settings", gSettingBits);

/* A line of the settings: name and two choices, with tabs between them in the text. */
void settingsDrawLine(s32 message, s32 x, s32 y, s32 w, s32 nameColor, s32 firstColor, s32 secondColor) {
    u8 buf[0x68];
    u8 sep[] = "\t\n";
    s32 i = 0;
    u8 *word;

    strcpy(buf, menuMessage(gMenuTexts, message));
    word = strtok(buf, sep);
    while (word != 0) {
        s32 color = 0x808080;

        if (i == 0) {
            color = nameColor;
        }
        if (i == 1) {
            color = firstColor;
            x = w + 0xCE;
        }
        if (i == 2) {
            color = secondColor;
            x += 0x62;
        }
        menuDrawText(word, x, y, color);
        i++;
        word = strtok(0, sep);
        if (i >= 3) {
            break;
        }
    }
}

/* The list of settings. The choices for vibration and the stick are dark if the controller has none. */
void settingsDrawList(s32 x, s32 y) {
    s32 i, shift, colorSticks, colorSecond, colorFirst, lineY, lineOffset;
    u8 buf[0x14];

    menuDrawPart(x, y, gMenuWindowParts[0], 0x40, gOt + 0xC, 0, 0x808080);
    for (i = 0, lineOffset = 0x10; i < 5; i++) {
        shift = 0;
        colorSecond = 0x808080;
        colorFirst = 0x808080;
        if (settingsGet(i) != 0) {
            colorSecond = 0x707070;
            shift = 0x62;
        } else {
            colorFirst = 0x707070;
        }
        {
            s32 barOffset = shift + 0xE5;
            s32 barX = x + barOffset;

            lineY = y + lineOffset;
            settingsDrawBar(barX, lineY - 2, gOt + 0xB);
        }
        settingsDrawLine(i + 0x53, x + 0x18, lineY, x + 0x18, 0x808080, colorFirst, colorSecond);
        lineOffset += 24;
    }
    shift = 0;
    colorSecond = 0x808080;
    colorFirst = 0x808080;
    if (settingsGet(5) != 0) {
        colorSecond = 0x707070;
        shift = 0x62;
    } else {
        colorFirst = 0x707070;
    }
    {
        s32 barOffset = shift + 0xE5;
        s32 barX = x + barOffset;

        settingsDrawBar(barX, y + 0x86, gOt + 0xB);
    }
    menuDrawPart(x + 0x18, y + 0x84, gMenuWindowParts[0], buttonForAction(0, 1) + 0x7C, gOt + 4, 0, 0x808080);
    settingsDrawLine(0x58, x + 0x30, y + 0x88, x + 0x18, 0x808080, colorFirst, colorSecond);
    shift = 0;
    colorSticks = 0x808080;
    colorSecond = 0x808080;
    colorFirst = 0x808080;
    if (settingsGet(6) != 0) {
        colorSecond = 0x707070;
        shift = 0x62;
    } else {
        colorFirst = 0x707070;
    }
    if (settingsHasMotors() == 0) {
        colorSecond = 0x404040;
        colorFirst = 0x404040;
        colorSticks = 0x404040;
    }
    if (colorSticks != 0x404040) {
        {
            s32 barOffset = shift + 0xE5;
            s32 barX = x + barOffset;

            settingsDrawBar(barX, y + 0x9E, gOt + 0xB);
        }
    }
    settingsDrawLine(0x59, x + 0x18, y + 0xA0, x + 0x18, colorSticks, colorFirst, colorSecond);
    shift = 0;
    colorSticks = 0x808080;
    colorSecond = 0x808080;
    colorFirst = 0x808080;
    if (settingsGet(7) != 0) {
        colorSecond = 0x707070;
        shift = 0x62;
    } else {
        colorFirst = 0x707070;
    }
    if (settingsHasSticks() == 0) {
        colorSecond = 0x404040;
        colorFirst = 0x404040;
        colorSticks = 0x404040;
    }
    if (buttonForAction(1, 0) == 0) {
        __builtin_strcpy(buf, "Left ");
    } else {
        __builtin_strcpy(buf, "Right ");
    }
    if (colorSticks != 0x404040) {
        {
            s32 barOffset = shift + 0xE5;
            s32 barX = x + barOffset;

            settingsDrawBar(barX, y + 0xB6, gOt + 0xB);
        }
    }
    menuDrawText(buf, x + 0x18, y + 0xB8, colorSticks);
    {
        s32 choiceOffset = menuTextWidth(buf) + 0x18;

        settingsDrawLine(0x5A, x + choiceOffset, y + 0xB8, x + 0x18, colorSticks, colorFirst, colorSecond);
    }
}

/* Head of the pages for the buttons, with arrows on both sides. */
void buttonsDrawHead(s32 n, s32 x, s32 y) {
    s32 t[2] = { 0x6B, 0x76 };
    s32 k, arrowX;
    s32 color = 0x808080;

    menuDrawPart(x, y, gMenuWindowParts[0], 0x43, gOt + 4, 0, color);
    menuDrawText(menuMessage(gMenuTexts, t[n]), x + 0x20, y + 0x12, 0x808080);
    y += 0x16;
    k = gButtonsArrow >> 16;
    arrowX = k - 0x10;
    menuDrawPart(x - arrowX, y, gMenuWindowParts[7], 3, gOt + 4, 0, color);
    k += 0x130;
    menuDrawPart(x + k, y, gMenuWindowParts[7], 1, gOt + 4, 0, color);
    if (gButtonsArrow > 0x40000) {
        gButtonsArrow = 0;
    } else {
        gButtonsArrow += 0x3000;
    }
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/page_settings", gButtonTextIds);

/* A text of the menu. */
static __inline__ u8 *msg(s32 n) {
    return menuMessage(gMenuTexts, n);
}

/* Buttons in the field. The last two say "Slow Motion" and "Fast Forward" with the Time Shifter, else "Not used". */
void buttonsDrawField(s32 x, s32 y) {
    Table8 buttonTextIds = gButtonTextIds;
    s32 b[8] = { 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71, 0x7E, 0x7E };
    s32 partStart = 0x10;
    s32 textStart = 0x14;
    s32 i, partOffset, textOffset;

    menuDrawPart(x, y, gMenuWindowParts[0], 0x41, gOt + 4, 0, 0x808080);
    if (gSave.keyItems[1] & 0x20000000) {
        b[6] = 0x72;
        b[7] = 0x73;
    }
    if (settingsGet(5) != 0) {
        b[1] = 0xB1;
    }
    for (i = 0; i < 8; i++) {
        textOffset = i * 0x18 + 0x14;
        partOffset = i * 0x18 + 0x10;
        menuDrawText(msg(b[i]), x + 0x54, y + textOffset, 0x808080);
        menuDrawPart(x + 0x10, y + partOffset, gMenuWindowParts[0], buttonTextIds.w[buttonForAction(0, i)], gOt + 4, 0, 0x808080);
    }
}

/* Sticks and more buttons in the field. */
void buttonsDrawFieldMore(s32 x, s32 y, s32 color) {
    s32 t[4] = { 0x74, 0x75, 0x6C, 0x6D };
    s32 i, h, textY, k, id;

    menuDrawPart(x, y, gMenuWindowParts[0], 0x42, gOt + 4, 0, color);
    for (i = 0; i < 4; i++) {
        k = i * 0x18 + 0x10;
        h = i * 0x18 + 0x14;
        if (i >= 2) {
            id = t[i];
            h = i * 0x18 + 0x14;
            menuDrawText(menuMessage(gMenuTexts, id), x + 0x64, y + h, color);
            menuDrawPart(x + 0x10, y + k, gMenuWindowParts[0], buttonForAction(1, i) + 0x4C, gOt + 4, 0, color);
        } else {
            id = t[i];
            textY = i * 0x18 + 0x14;
            menuDrawText(menuMessage(gMenuTexts, id), x + 0x64, y + textY, color);
            if (buttonForAction(1, i)) {
                menuDrawText(gRightStickText, x + 0x10, y + textY, color);
            } else {
                menuDrawText(gLeftStickText, x + 0x10, y + textY, color);
            }
        }
    }
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/page_settings", gRightStickText);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/page_settings", gLeftStickText);

/* Buttons in battle. */
void buttonsDrawBattle(s32 x, s32 y) {
    Table8 buttonTextIds = gButtonTextIds;
    s32 b[8] = { 0x77, 0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7E, 0x7E };
    s32 partStart = 0x10;
    s32 textStart = 0x14;
    s32 i, id, partOffset, textOffset;

    menuDrawPart(x, y, gMenuWindowParts[0], 0x41, gOt + 4, 0, 0x808080);
    if (gSave.keyItems[1] & 0x20000000) {
        b[6] = 0x72;
        b[7] = 0x73;
    }
    for (i = 0; i < 8; i++) {
        textOffset = i * 0x18 + 0x14;
        partOffset = i * 0x18 + 0x10;
        id = b[i];
        menuDrawText(menuMessage(gMenuTexts, id), x + 0x54, y + textOffset, 0x808080);
        menuDrawPart(x + 0x10, y + partOffset, gMenuWindowParts[0], buttonTextIds.w[buttonForAction(2, i)], gOt + 4, 0, 0x808080);
    }
}

/* Sticks and more buttons in battle. */
void buttonsDrawBattleMore(s32 x, s32 y, s32 color) {
    s32 t[4] = { 0x7D, 0x7E, 0x77, 0x78 };
    s32 i, h, textY, k, id;

    menuDrawPart(x, y, gMenuWindowParts[0], 0x42, gOt + 4, 0, color);
    for (i = 0; i < 4; i++) {
        k = i * 0x18 + 0x10;
        h = i * 0x18 + 0x14;
        if (i >= 2) {
            id = t[i];
            h = i * 0x18 + 0x14;
            menuDrawText(menuMessage(gMenuTexts, id), x + 0x64, y + h, color);
            menuDrawPart(x + 0x10, y + k, gMenuWindowParts[0], buttonForAction(3, i) + 0x4C, gOt + 4, 0, color);
        } else {
            id = t[i];
            textY = i * 0x18 + 0x14;
            menuDrawText(menuMessage(gMenuTexts, id), x + 0x64, y + textY, color);
            if (buttonForAction(3, i)) {
                menuDrawText(gRightStickText, x + 0x10, y + textY, color);
            } else {
                menuDrawText(gLeftStickText, x + 0x10, y + textY, color);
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

/* Draw a page of the buttons, with the cursor. */
void buttonsDrawPage(s32 page) {
    s32 col, x, y, n, cursorY;

    col = (((s32 (*)(s32))settingsHasSticks)(page) == 0) ? (0x404040) : (0x808080);
    buttonsDrawHead(page, 0x20, 0x18);
    if (page == 0) {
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
    cursorY = n * 24 + 0x14;
    y += cursorY;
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
