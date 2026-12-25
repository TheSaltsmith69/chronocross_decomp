#include "field.h"

/* The screen for entering a name. Letters are kept as the game's own codes (0x32: A, 0x4C: a,
 * 0x28: 0, 0x20: space) and drawn with the Shift-JIS font of the BIOS. */

extern s32 gNameButton;            /* button: 0: back, 1: done, 2: the old name */
extern volatile s32 gNameUploading;   /* no drawing while textures are uploaded */
extern u8 gNameAsciiCodes[];           /* game code of each ASCII letter, from 0x20 */
extern volatile s32 gNamePictureReady;   /* a new picture is ready */
extern volatile s32 gNamePictureField;   /* field (odd or even) of the last picture */
extern s32 gNameDrawTime;            /* time it took to draw */
extern s32 gNameDrawStart;
extern s32 gNameOnButtons;            /* 0: choosing a letter, 1: a button */
extern s32 gNameColumn;            /* cursor column */
extern s32 gNameRow;            /* cursor row */
extern s32 gNameLength;            /* length of a name */
extern s32 gNamePlace;            /* place in the name */
extern s32 gNameLetterCount;            /* letters to draw */
extern u8 gNameSjisCodes[];           /* Shift-JIS code of each letter, two bytes */
extern s32 gNameBrightness;            /* brightness, 128: full */
extern s16 gNameCursorRed;            /* red of the arrow */
extern s16 gNameCursorRedStep;            /* and its direction */
extern s32 gNameNeedleButton;            /* button the needle points to */
extern s32 gNameNeedleAngle;            /* its angle */
extern s32 gNameNeedleSteps;            /* its step */
extern DrawBuffer *gNameBuffer;    /* buffer being filled */
extern s32 gNameLetters[];          /* the name, a letter in each */
extern u8 gNameText[];           /* the name as text */
extern Model *gNameOrnament;         /* "deco" */
extern Model *gNameNeedle;         /* "hari", the needle */
extern void *gNameTextures;          /* "main", the textures */
extern s32 gNamePortraitX[];          /* place of each portrait */
extern s32 gNamePortraitY[];

void nameShowPicture(void);
void nameDrawDone(void);
void nameLoop(s32 who);
s32 nameGet(s32 character);
s32 nameStore(s32 character);
void nameCutSpaces(void);
void nameMakeText(void);
void nameDrawLines(s32 x, s32 y, s32 n, u32 *ot);
s32 nameFrame(s32 character);
void nameGreyPalette(void);
void nameDrawLetter(s32 x, s32 y, FontLetter *letter, u32 *ot, s32 paletteRow, s32 col);
s32 nameDrawText(u8 *text, s32 x, s32 y, u32 col);
void nameLoadPalette(void);
s32 nameUploadText(u8 *text, s32 pos);
void nameDrawTilesSel(s32 x, s32 y, s32 n, s32 sel, s32 tile);
void nameDrawTile(s32 x, s32 y, s32 n, s32 tile, u32 col);
void nameDrawPart(s32 x, s32 y, void *parts, s32 n, u32 *ot, s32 blend, s32 col);
void nameDrawPortrait(s32 i, s32 x, s32 y, u32 *ot, u32 color);
void nameDrawButtons(s32 sel, u32 *ot, s32 flags);
void nameDrawBackground(u32 *ot);
void nameDrawOrnament(s32 x, s32 y, s32 size, u32 *ot);
void nameDrawModel(s32 x, s32 y, s32 size, s32 turn, s32 narrow, s32 anim, Model *model, u32 *unused, u32 rgb);
void nameLoadPortrait(s32 character);
void nameSound(s32 sound);
s32 func_801D6328(s32, s32, s32, s32, s32);   /* not in this program: that is where the menu has it. The function that calls it is not used. */

/* ASCII to game text. */
void nameFromAscii(u8 *dst, u8 *src) {
    while (*src != 0) {
        *dst++ = gNameAsciiCodes[*src++ - 0x20];
    }
    *dst = 0;
}

/* Game text to Shift-JIS. */
void nameToSjis(u8 *dst, u8 *src) {
    while (*src != 0) {
        u8 letter = *src;

        if (letter == 0x20) {
            *dst++ = 0x81;
            *dst = 0x40;
        } else if (letter >= 0x28 && letter < 0x32) {
            *dst++ = 0x82;
            *dst = *src + 0x27;
        } else if (letter >= 0x32 && letter < 0x4C) {
            *dst++ = 0x82;
            *dst = *src + 0x2E;
        } else if (letter >= 0x4C && letter < 0x66) {
            *dst++ = 0x82;
            *dst = *src + 0x35;
        }
        src++;
        dst++;
    }
    *dst = 0;
}

/* Let the player enter the name of a character. */
void nameEntry(s32 character) {
    Resource *res;
    DrawBuffer *buffer;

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
    packetBuffersMake(0xBB80, 0);
    nameLoadPortrait(character);
    res = 0;
    while ((res = resourceFindNext(res, 0xE, 0x6F636564 /* deco */)) != 0) {
        gNameOrnament = resourceData(res);
    }
    while ((res = resourceFindNext(res, 0xE, 0x69726168 /* hari */)) != 0) {
        gNameNeedle = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6E69616D /* main */)) != 0) {
        gNameTextures = resourceData(res);
    }
    while ((res = resourceFindNext(res, 3, 0x6F667375 /* usfo */)) != 0) {
        gMenuFont = resourceData(res);
    }
    gNameUploading = 1;
    nameUploadText("\x82\x60\x82\x61\x82\x62\x82\x63\x82\x64", 0x2D);
    nameUploadText("\x82\x6A\x82\x6B\x82\x6C\x82\x6D\x82\x6E", 0x2E);
    nameUploadText("\x82\x74\x82\x75\x82\x76\x82\x77\x82\x78", 0x2F);
    nameUploadText("\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85", 0x30);
    nameUploadText("\x82\x8B\x82\x8C\x82\x8D\x82\x8E\x82\x8F", 0x31);
    nameUploadText("\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99", 0x32);
    nameUploadText("\x82\x4F\x82\x50\x82\x51\x82\x52\x82\x53", 0x33);
    nameUploadText("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x34);
    nameUploadText("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x35);
    nameUploadText("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x36);
    nameUploadText("\x82\x65\x82\x66\x82\x67\x82\x68\x82\x69", 0x37);
    nameUploadText("\x82\x6F\x82\x70\x82\x71\x82\x72\x82\x73", 0x38);
    nameUploadText("\x82\x79\x81\x40\x81\x40\x81\x40\x81\x40", 0x39);
    nameUploadText("\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8A", 0x3A);
    nameUploadText("\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94", 0x3B);
    nameUploadText("\x82\x9A\x81\x40\x81\x40\x81\x40\x81\x40", 0x3C);
    nameUploadText("\x82\x54\x82\x55\x82\x56\x82\x57\x82\x58", 0x3D);
    nameUploadText("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x3E);
    nameUploadText("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x3F);
    nameUploadText("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x40);
    DrawSync(0);
    gNameUploading = 0;
    nameGet(character);
    nameMakeText();
    nameLoop(character);
    gPauseAllowed = 1;
}

/* Frame flip: unless blocked or the GPU is busy, waits for the field to change, puts the current
 * buffer's display/draw environments and draws an ordering table, then records the VSync count. */
void nameShowPicture(void) {
    s32 field;

    if (gNameUploading != 0 || DrawSync(1) != 0) {
        gNamePictureReady = 0;
        return;
    }
    do {
        field = GetODE();
    } while (gNamePictureField == field);
    gNamePictureField = field;
    PutDispEnv(&gNameBuffer->disp);
    PutDrawEnv(&gNameBuffer->draw);
    if (gNamePictureReady != 0) {
        DrawOTag(&gNameBuffer->ot[0xFF]);
        gNameDrawStart = VSync(1);
        gNamePictureReady = 0;
        return;
    }
    if (gNameBuffer == gDrawBuffers) {
        DrawOTag(&gDrawBuffers[1].ot[0xFF]);
    } else {
        DrawOTag(&gDrawBuffers[0].ot[0xFF]);
    }
    gNameDrawStart = VSync(1);
}

/* Drawing is done: measure the time it took. */
void nameDrawDone(void) {
    gNameDrawTime = VSync(1) - gNameDrawStart;
}

/* The main loop, until the name is accepted. */
void nameLoop(s32 who) {
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 camera[8] = {0x1000, 0, 0x1000, 0, 0x1000, 0, 0x1F4, 0x200};
    s32 call[2];
    void *old;
    s32 n, i, state;

    n = 0;
    state = 0;
    call[0] = (s32)nameShowPicture;
    gNameButton = 0;
    nameLoadPalette();
    ClearOTagR(gDrawBuffers[0].ot, 0x1008);
    ClearOTagR(gDrawBuffers[1].ot, 0x1008);
    gNameBuffer = gDrawBuffers;
    DrawSync(0);
    gNameUploading = 0;
    old = DrawSyncCallback(nameDrawDone);
    VSync(0);
    gNamePictureField = GetODE() == 0;
    vblankCallAdd(call);
    while (1) {
        if (n >= 3) {
            SetDispMask(1);
        }
        i = n & 1;
        gNameBuffer = &gDrawBuffers[i];
        ClearOTagR(gNameBuffer->ot, 0x100);
        packetBufferUse(i);
        gOt = gNameBuffer->ot;
        gOtFront = gNameBuffer->ot;
        dbgSetOt(&gNameBuffer->ot[2]);
        cameraUse(camera);
        frameUpdate();
        nameDrawBackground(gOt + 0xFF);
        if (state != 6) {
            nameDrawOrnament(0x48, 0x187, 0x1000, gOt + 9);
            nameDrawOrnament(0xD9, -0x10, 0xCCC, gOt + 9);
        }
        if (nameFrame(who) != 0) {
            break;
        }
        dbgPadDraw(gDrawBuffers[0].draw.clip.x, gDrawBuffers[0].draw.clip.y, gNameTextures);
        dbgTextReset();
        gNamePictureReady = 1;
        while (gNamePictureReady != 0) {
        }
        VSync(1);
        n++;
    }
    DrawSync(0);
    vblankCallRemove(call);
    DrawSyncCallback(old);
    DrawSync(0);
    ResetGraph(1);
    packetBuffersFree();
}

/* Take the name the character has now, filled up with spaces. It does not return a value though declared so. */
s32 nameGet(s32 character) {
    s32 i, n;
    u8 *letter;
    s32 v;
    s32 unused[6]; /* FAKE: unused stack slot */

    for (i = 0; i < 14; i++) {
        gNameText[i] = gSave.names[character].b[i];
    }
    for (i = 0; i < 6; i++) {
        gNameLetters[i] = 0;
    }
    n = 0;
    letter = gSave.names[character].b;
    while (*letter != 0) {
        if (*letter < 0xF8) {
            gNameLetters[n++] = *letter++;
        } else {
            v = *letter++ << 8;
            gNameLetters[n++] = v | *letter++;
        }
    }
    for (; n < 6; n++) {
        gNameLetters[n] = 0x20;
    }
}

/* Reject the two reserved names, else store the entered name for the character. */
s32 nameStore(s32 character) {
    u8 crono[5] = "4]ZYZ";       /* Crono */
    u8 chrono[6] = "4S]ZYZ";      /* Chrono */
    u8 unused[0x18]; /* FAKE: unused stack slot */
    s32 i;
    s32 same = 1;

    if (gNameText[0] == 0) {
        return 1;
    }
    for (i = 0; i < 5; i++) {
        if (gNameText[i] != crono[i]) {
            same = 0;
            break;
        }
    }
    if (same) {
        return 1;
    }
    same = 1;
    for (i = 0; i < 6; i++) {
        if (gNameText[i] != chrono[i]) {
            same = 0;
            break;
        }
    }
    if (same) {
        return 1;
    }
    for (i = 0; i < 0xE; i++) {
        gSave.names[character].b[i] = gNameText[i];
    }
    return 0;
}

/* Take away the spaces at the end. */
void nameCutSpaces(void) {
    s32 i;
    for (i = 5; i >= 0; i--) {
        if (gNameLetters[i] != 0) {
            if (gNameLetters[i] != 0x20) {
                break;
            }
            gNameLetters[i] = 0;
        }
    }
}

/* Make the text of the name and its picture. */
void nameMakeText(void) {
    u8 buf[0x18];
    s32 i;
    u8 *dst = gNameText;

    for (i = 0; i < 6; i++) {
        if (gNameLetters[i] < 0xF800) {
            *dst++ = gNameLetters[i];
        } else {
            *dst++ = (u32)gNameLetters[i] >> 8;
            *dst++ = gNameLetters[i];
        }
    }
    *dst = 0;
    nameToSjis(buf, gNameText);
    gNameUploading = 1;
    gNameLetterCount = nameUploadText(buf, 0);
    DrawSync(0);
    gNameUploading = 0;
}

/* The lines below the letters of the name, that of letter n in another color. */
void nameDrawLines(s32 x, s32 y, s32 n, u32 *ot) {
    s32 i, j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < gNameLength; j++) {
            LINE_F2 *line = (LINE_F2 *)gPacket;

            gPacket = (u8 *)(line + 1);
            line->x0 = x + j * 16 + 1;
            line->y0 = y + 0x10;
            line->x1 = x + j * 16 + 0xE;
            line->y1 = y + 0x10;
            setLineF2(line);
            if (j != n) {
                line->r0 = 0x80;
                line->g0 = 0x80;
                line->b0 = 0x80;
            } else {
                line->r0 = 0xEE;
                line->g0 = 0x9C;
                line->b0 = 0;
            }
            AddPrim(ot, line);
        }
        y++;
    }
}

/* Empty the name. */
void nameClear(void) {
    s32 i;

    for (i = 5; i >= 0; i--) {
        gNameLetters[i] = 0;
    }
    gNamePlace = 0;
    gNameLetterCount = 0;
}

/* Buttons and drawing for one picture; returns 1 when the name is accepted. */
s32 nameFrame(s32 character) {
    s32 x = 0x38, y = 0x168;
    s32 nameX = 0x78, nameY = 0x130;
    s32 lettersX = 0x96, lettersY = 0x32;
    s32 i, j, n;

    if (gNameOnButtons == 1) {
        if (gPadRepeat & 0x1000) {
            if (--gNameButton < 0) {
                gNameButton = 2;
            }
            nameSound(1);
        }
        if (gPadRepeat & 0x4000) {
            if (++gNameButton >= 3) {
                gNameButton = 0;
            }
            nameSound(1);
        }
        if (gPadPressed & 0x20) {
            if (gNameButton == 1) {
                nameCutSpaces();
                nameMakeText();
                if (nameStore(character) == 0) {
                    nameSound(8);
                    return 1;
                }
                nameSound(0x18);
                if (gNameLetters[0] == 0) {
                    s32 k;

                    for (k = 0; k < gNameLength; k++) {
                        gNameLetters[k] = 0x20;
                    }
                }
            } else if (gNameButton == 2) {
                nameGet(character);
                nameMakeText();
            } else {
                gNameOnButtons = 0;
            }
        }
    } else {
        if (gPadRepeat & 0x1000) {
            if (--gNameRow < 0) {
                gNameOnButtons = 1;
                gNameRow = 0;
            }
            nameSound(1);
        }
        if (gPadRepeat & 0x4000) {
            if (++gNameRow >= 10) {
                gNameOnButtons = 1;
                gNameRow = 9;
            }
            nameSound(1);
        }
        if (gPadRepeat & 0x8000) {
            if (--gNameColumn < 0) {
                gNameOnButtons = 1;
                gNameColumn = 0;
            }
            nameSound(1);
        }
        if (gPadRepeat & 0x2000) {
            if (++gNameColumn >= 10) {
                gNameOnButtons = 1;
                gNameColumn = 9;
            }
            nameSound(1);
        }
        nameDrawPart(gNameColumn % 5 * 0x20 + lettersX + gNameColumn / 5 * 0xA0, gNameRow * 0x18 + lettersY, gNameTextures, 0x78, gOt + 5, 0, 0x808080);
        if (gPadPressed & 0x20) {
            nameSound(1);
            if (gNameRow < 3) {
                n = gNameRow * 10 + gNameColumn;
                if (n < 0x1A) {
                    gNameLetters[gNamePlace] = n + 0x32;
                } else {
                    gNameLetters[gNamePlace] = 0x20;
                }
            } else if (gNameRow < 6) {
                n = (gNameRow - 3) * 10 + gNameColumn;
                if (n < 0x1A) {
                    gNameLetters[gNamePlace] = n + 0x4C;
                } else {
                    gNameLetters[gNamePlace] = 0x20;
                }
            } else if (gNameRow == 6) {
                gNameLetters[gNamePlace] = gNameColumn + 0x28;
            } else {
                gNameLetters[gNamePlace] = 0x20;
            }
            if (gNamePlace < gNameLength - 1) {
                gNamePlace++;
            }
            nameMakeText();
        }
    }
    if (gPadPressed & 4) {
        if (--gNamePlace < 0) {
            gNamePlace = 0;
        }
        nameSound(1);
    }
    if (gPadPressed & 8) {
        if (++gNamePlace >= gNameLength) {
            gNamePlace = gNameLength - 1;
        }
        nameSound(1);
    }
    if ((gControllers & 0x400020) == 0x400000 && gNameButton <= 0) {
        gNameLetters[gNamePlace] = 0x20;
        if (--gNamePlace < 0) {
            gNamePlace = 0;
        }
        nameMakeText();
        nameSound(1);
    }
    nameDrawPortrait(2, 0x10, 0, gOt + 10, 0x404040);
    nameDrawPart(0x82, 0x20, gNameTextures, 0x79, gOt + 5, 0, 0x808080);
    nameDrawPart(nameX, nameY, gNameTextures, 0x76, gOt + 5, 0, 0x808080);
    nameDrawPart(x, y, gNameTextures, 0x77, gOt + 5, 0, 0x808080);
    nameDrawText("Please select a name...", x + 0xC, y + 0x10, 0x808080);
    nameDrawTilesSel(nameX + 0xC, nameY + 0x10, gNameLetterCount, gNamePlace, 0);
    nameDrawLines(nameX + 0xC, nameY + 0x10, gNamePlace, gOt + 5);
    nameDrawButtons(gNameButton, gOt + 4, 1);
    for (i = 0; i < 10; i++) {
        s32 k;

        k = i + 0x2D;
        for (j = 0; j < 5; j++) {
            s32 color = 0x808080;

            if (j == gNameColumn && i == gNameRow && gNameOnButtons == 0) {
                color = 0x4E77;
            }
            nameDrawTile(j * 0x20 + lettersX, i * 0x18 + lettersY, j, k, color);
        }
        k = i + 0x37;
        for (j = 0; j < 5; j++) {
            s32 color = 0x808080;

            if (j == gNameColumn - 5 && i == gNameRow && gNameOnButtons == 0) {
                color = 0x4E77;
            }
            nameDrawTile(j * 0x20 + lettersX + 0xA0, i * 0x18 + lettersY, j, k, color);
        }
    }
    return 0;
}

/* Read the current model's 16-entry CLUT back from VRAM and write a copy one line below it in
 * which every entry past the first two is flattened to grey (10, 10, 10). */
void nameGreyPalette(void) {
    RECT rect;
    u16 clut;
    u16 *src;
    u16 *dst;
    u16 *from;
    u16 *to;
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
    to = dst;
    from = src;
    for (; i < 16; i++) {
        b = (*from >> 10) & 0x1F;
        g = (*from >> 5) & 0x1F;
        r = *from & 0x1F;
        if (i >= 2) {
            b = 10;
            g = 10;
            r = 10;
        }
        *to = (b << 10) | (g << 5) | r;
        to++;
        from++;
    }
    rect.y++;
    LoadImage(&rect, dst);
    DrawSync(0);
    memFree(src);
    memFree(dst);
}

/* Draw a letter of the font, with the palette so many lines (paletteRow) below its own. */
void nameDrawLetter(s32 x, s32 y, FontLetter *letter, u32 *ot, s32 paletteRow, s32 col) {
    u32 clut = letter->clut;
    POLY_FT4 *poly = (POLY_FT4 *)gPacket;

    gPacket = (u8 *)(poly + 1);
    poly->x0 = letter->x + x;
    poly->y0 = letter->y + y;
    poly->x1 = letter->w + (letter->x + x);
    poly->y1 = letter->y + y;
    poly->x2 = letter->x + x;
    poly->y2 = letter->h + (letter->y + y);
    poly->x3 = letter->w + (letter->x + x);
    poly->y3 = letter->h + (letter->y + y);
    setUVWH(poly, letter->u, letter->v, letter->w, letter->h);
    *(s32 *)&poly->r0 = col;
    poly->clut = (((clut >> 6) + paletteRow) << 6) | (clut & 0x3F);
    poly->tpage = letter->tpage;
    setPolyFT4(poly);
    AddPrim(ot, poly);
}

/* Draw a string with the menu font (tabs, line breaks and the 0x81 xx symbols included). */
s32 nameDrawText(u8 *text, s32 x, s32 y, u32 col) {
    u8 *rgb;
    FontLetter *letter;
    s32 w = 0;
    s32 h = 0;
    s32 g, t;

    *(u8 *)&col = *(u8 *)&col * gNameBrightness / 128;
    rgb = (u8 *)&col;
    rgb[1] = rgb[1] * gNameBrightness / 128;
    rgb[2] = rgb[2] * gNameBrightness / 128;
    while (*text != 0) {
        if (*text == 9) {
            text++;
            w = 0x80;
        } else if (*text == 0xD || *text == 0xA) {
            text++;
            w = 0;
            h += 0x12;
        } else {
            g = -1;
            if (*text == 0x81 && text[1] == 0x67) {
                g = 0x5E;
                text++;
            } else if (*text == 0x81 && text[1] == 0x68) {
                g = 0x5F;
                text++;
            } else if (*text == 0x81 && text[1] == 0x9B) {
                g = 0x9F;
                text++;
            } else if ((*text == 0x81 && text[1] == 0x7E) || (*text == 0x82 && text[1] == 0x77)) {
                g = 0x96;
                text++;
            } else if ((u8)(*text - 0x30) < 10) {
                g = *text - 0x28;
            } else if ((u8)(*text - 0x41) < 26) {
                g = *text - 0x2F;
            } else if ((u8)(*text - 0x61) < 26) {
                g = *text - 0x35;
            } else {
                switch (*text) {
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
                letter = (FontLetter *)(gMenuFont->letters[g - 1] + (u32)gMenuFont);
                if (letter->pieces != 0) {
                    nameDrawLetter(x + w, y + h, letter, gOt + 4, 0, col);
                    t = w + 1;
                    w = t + (letter->x + letter->w);
                } else {
                    w += 4;
                }
            } else {
                w += 4;
            }
            text++;
        }
    }
    return w;
}

/* Expand a 16 x 15 1-bit glyph (big-endian rows in `src`) into a 4-bit texture with 64-byte
 * rows at column `col`: first a colour-2 shadow one pixel right and one row down, then the glyph
 * itself in colour 1. */
void nameMakeGlyph(s32 col, u16 *buf, u16 *src) {
    u16 *out;
    u16 *line;
    s32 i;
    s32 j;
    s32 k;

    line = src;
    out = buf + col * 4;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            *out++ = 0;
        }
        out += 28;
    }
    out = buf + col * 4;
    out += 32;
    for (i = 0; i < 15; i++) {
        for (j = 7; j >= 4; j--) {
            k = j + 1;
            *out |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        out++;
        for (j = 3; j >= 0; j--) {
            k = j + 1;
            *out |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        out++;
        for (j = 15; j >= 12; j--) {
            k = j + 1;
            if (j == 15) {
                k = 0;
            }
            *out |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        out++;
        for (j = 11; j >= 8; j--) {
            k = j + 1;
            *out |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        out += 29;
        src++;
    }
    src = line;
    out = buf + col * 4;
    for (i = 0; i < 15; i++) {
        for (j = 7; j >= 4; j--) {
            *out |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        out++;
        for (j = 3; j >= 0; j--) {
            *out |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        out++;
        for (j = 15; j >= 12; j--) {
            *out |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        out++;
        for (j = 11; j >= 8; j--) {
            *out |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        out += 29;
        src++;
    }
}

/* Upload a 4-colour CLUT to (0x310, 0xC8) and redraw. */
void nameLoadPalette(void) {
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
    nameGreyPalette();
}

/* Draw a Shift-JIS text with the BIOS font into place pos of the video memory; returns the number of letters. */
s32 nameUploadText(u8 *text, s32 pos) {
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
    while (*text != 0) {
        if ((s8)*text < 0 || *text == ' ' || (*text >= '0' && *text <= '9')) {
            if (*text == ' ') {
                code = 0x4081;
                text++;
            } else if (*text >= '0' && *text <= '9') {
                code = ((*text++ + 0x1F) << 8) | 0x82;
            } else {
                code = text[0] | (text[1] << 8);
                text += 2;
            }
            g = biosFontGet((code >> 8) | ((code & 0xFF) << 8));
            if (g != -1) {
                nameMakeGlyph(n & 7, buf, (u16 *)g);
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
            text++;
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

/* Draw a row of `n` 16x16 character tiles, dimmed by the menu fade level. */
void nameDrawTiles(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *rgb;
    SPRT_16 *sprite;
    DR_TPAGE *tpage;
    s32 tileU, i;
    u32 page;
    s32 w = 16, h = 16;

    *(u8 *)&col = *(u8 *)&col * gNameBrightness / 128;
    rgb = (u8 *)&col;
    rgb[1] = rgb[1] * gNameBrightness / 128;
    rgb[2] = rgb[2] * gNameBrightness / 128;
    tileU = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tileU >> 8) << 6;
    tileU &= 0xFF;
    for (i = 0; i < n; i++) {
        sprite = (SPRT_16 *)gPacket;
        gPacket = (u8 *)(sprite + 1);
        setSprt16(sprite);
        sprite->x0 = x + i * 16;
        sprite->y0 = y;
        sprite->u0 = tileU + i * w;
        sprite->v0 = tile * h;
        sprite->clut = 0x3231;
        setRGB0(sprite, col, col >> 8, col >> 16);
        AddPrim(gOt + 5, sprite);
    }
    tpage = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(tpage + 1);
    setlen(tpage, 1);
    tpage->code[0] = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim(gOt + 5, tpage);
}

/* Draw a row of n letters, number sel in another color. */
void nameDrawTilesSel(s32 x, s32 y, s32 n, s32 sel, s32 tile) {
    SPRT_16 *sprite;
    DR_TPAGE *tpage;
    s32 tileU, i;
    u32 page;
    u32 col;

    s32 w = 16, h = 16;

    tileU = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tileU >> 8) << 6;
    tileU &= 0xFF;
    for (i = 0; i < n; i++) {
        col = 0x808080;
        if (i == sel) {
            col = 0x4E77;
        }
        *(u8 *)&col = *(u8 *)&col * gNameBrightness / 128;
        *((u8 *)&col + 1) = *((u8 *)&col + 1) * gNameBrightness / 128;
        *((u8 *)&col + 2) = *((u8 *)&col + 2) * gNameBrightness / 128;
        sprite = (SPRT_16 *)gPacket;
        gPacket = (u8 *)(sprite + 1);
        setSprt16(sprite);
        sprite->x0 = x + i * 16;
        sprite->y0 = y;
        sprite->u0 = tileU + i * w;
        sprite->v0 = tile * h;
        sprite->clut = 0x3231;
        setRGB0(sprite, col, col >> 8, col >> 16);
        AddPrim(gOt + 5, sprite);
    }
    tpage = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(tpage + 1);
    setlen(tpage, 1);
    tpage->code[0] = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim(gOt + 5, tpage);
}

/* Draw one 16x16 character tile, dimmed by the menu fade level. */
void nameDrawTile(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *rgb;
    SPRT_16 *sprite;
    DR_TPAGE *tpage;
    s32 tileU;
    u32 page;

    *(u8 *)&col = *(u8 *)&col * gNameBrightness / 128;
    rgb = (u8 *)&col;
    rgb[1] = rgb[1] * gNameBrightness / 128;
    rgb[2] = rgb[2] * gNameBrightness / 128;
    tileU = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tileU >> 8) << 6;
    tileU &= 0xFF;
    sprite = (SPRT_16 *)gPacket;
    gPacket = (u8 *)(sprite + 1);
    setSprt16(sprite);
    sprite->x0 = x;
    sprite->y0 = y;
    sprite->u0 = n * 16 + tileU;
    sprite->v0 = tile * 16;
    sprite->clut = 0x3231;
    setRGB0(sprite, col, col >> 8, col >> 16);
    AddPrim(gOt + 5, sprite);
    tpage = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(tpage + 1);
    setlen(tpage, 1);
    tpage->code[0] = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim(gOt + 5, tpage);
}

/* Convert game text to Shift-JIS. */
void nameTextToSjis(u8 *dst, u8 *src) {
    s32 letter, k;

    while (*src != 0) {
        letter = *src++;
        if (letter >= 0x20) {
            if (letter >= 0xF8) {
                letter = *src++ + ((letter - 0xF7) << 8);
            }
            letter -= 0x20;
            k = letter * 2;
            if (k < 0xDA2) {
                *dst++ = gNameSjisCodes[k];
                *dst = gNameSjisCodes[k + 1];
            } else {
                *dst++ = 0x81;
                *dst = 0x40;
            }
        } else {
            *dst++ = 0x81;
            *dst = 0x40;
        }
        dst++;
    }
    *dst = 0;
}

/* Draw digits, 12 pixels each. */
void nameDrawDigits(s32 x, s32 y, u8 *text, u32 *ot) {
    s32 n;
    s32 col;

    col = 0x808080;
    ((u8 *)&col)[0] = ((u8 *)&col)[0] * gNameBrightness / 128;
    ((u8 *)&col)[1] = ((u8 *)&col)[1] * gNameBrightness / 128;
    ((u8 *)&col)[2] = ((u8 *)&col)[2] * gNameBrightness / 128;
    while (*text != 0) {
        if (*text >= '0' && *text <= '9') {
            n = 0;
            if (*text != '0') {
                n = *text - '0';
            }
            shapeDraw(x, y, gNameTextures, n + 9, ot, 0, col);
        }
        text++;
        x += 0xC;
    }
}

/* Draw small digits, commas and colons, 8 pixels each. */
void nameDrawSmallDigits(s32 x, s32 y, u8 *text, s32 col, u32 *ot) {
    u8 *rgb;
    s32 letter;
    s32 glyph;

    *(u8 *)&col = *(u8 *)&col * gNameBrightness / 128;
    rgb = (u8 *)&col;
    rgb[1] = rgb[1] * gNameBrightness / 128;
    rgb[2] = rgb[2] * gNameBrightness / 128;
    letter = *text;
    if (letter != 0) {
        do {
            if ((u32)(letter - '0') < 11 || letter == ',') {
                if ((u8)letter == '0') {
                    glyph = 0;
                } else if ((u8)letter == ':') {
                    glyph = 14;
                } else if ((u8)letter == ',') {
                    glyph = 11;
                } else {
                    glyph = *text - '0';
                }
                shapeDraw(x, y, gNameTextures, glyph + 0x15, ot, 0, col);
            }
            text++;
            letter = *text;
            x += 8;
        } while (letter != 0);
    }
}

/* The same in white. Not used; it calls the function at its place in the menu. */
void nameDrawSmallDigitsWhite(s32 x, s32 y, s32 text, s32 ot) {
    func_801D6328(x, y, text, 0x808080, ot);
}

/* Draw digits with the letters in the video memory. */
void nameDrawFontDigits(s32 x, s32 y, u8 *text, u32 *ot, u32 color) {
    s32 w = 0x10;
    s32 h = 0x10;
    s32 n, row, i;
    CVECTOR *rgb;
    SPRT_16 *sprite;
    DR_TPAGE *t;

    ((CVECTOR *)&color)->r = ((CVECTOR *)&color)->r * gNameBrightness / 128;
    rgb = (CVECTOR *)&color;
    rgb->g = rgb->g * gNameBrightness / 128;
    rgb->b = rgb->b * gNameBrightness / 128;
    for (i = 0; *text != 0; i++) {
        row = 3;
        if (*text >= '0' && *text <= '9') {
            n = *text - '0';
            if (n >= 5) {
                n = *text - '5';
                row = 4;
            }
            sprite = (SPRT_16 *)gPacket;
            gPacket = (u8 *)(sprite + 1);
            setSprt16(sprite);
            sprite->u0 = n * w;
            sprite->v0 = row * h;
            sprite->r0 = color;
            sprite->g0 = color >> 8;
            sprite->b0 = color >> 16;
            sprite->x0 = x + i * w;
            sprite->y0 = y;
            sprite->clut = 0x3231;
            AddPrim(ot, sprite);
        }
        text++;
    }
    t = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(t + 1);
    setlen(t, 1);
    t->code[0] = 0xE1000208;
    AddPrim(ot, t);
}

/* A text of a table: table 1 is the names in the save data, the others are in the archive. */
u8 *nameArchiveText(s32 table, s32 number) {
    u8 *base = gTextArchive;
    u8 *t;

    if (table == 1) {
        return gSave.names[number].b;
    }
    t = base + ((s32 *)base)[table + 1];
    return t + ((u16 *)t)[number];
}

/* Message n of a list. */
s32 nameMessage(s32 list, s32 n) {
    return list + *(u16 *)(n * 2 + list);
}

/* Draw with the colour (packed r, g, b bytes) dimmed by the menu fade level (gNameBrightness / 128). */
void nameDrawPart(s32 x, s32 y, void *parts, s32 n, u32 *ot, s32 blend, s32 col) {
    u8 *rgb;

    *(u8 *)&col = *(u8 *)&col * gNameBrightness / 128;
    rgb = (u8 *)&col;
    rgb[1] = rgb[1] * gNameBrightness / 128;
    rgb[2] = rgb[2] * gNameBrightness / 128;
    shapeDraw(x, y, parts, n, ot, blend, col);
}

/* An arrow; its red goes up and down while it is active. */
void nameDrawCursor(s32 x, s32 y, s32 flag, u32 *ot) {
    POLY_F3 *poly = (POLY_F3 *)gPacket;

    gPacket = (u8 *)(poly + 1);
    setPolyF3(poly);
    poly->x0 = x;
    poly->y0 = y;
    poly->x1 = x;
    poly->y1 = y + 0xC;
    poly->x2 = x + 0x17;
    poly->y2 = y + 6;
    if (flag != 0) {
        setRGB0(poly, gNameCursorRed, gNameCursorRed - 0x80, gNameCursorRed - 0x80);
        if (gNameCursorRed > 0xF0) {
            gNameCursorRedStep = -1;
        } else if (gNameCursorRed < 0x90) {
            gNameCursorRedStep = 1;
        }
        gNameCursorRed += gNameCursorRedStep * 2;
    } else {
        setRGB0(poly, 0x80, 0, 0);
    }
    AddPrim(ot, poly);
}

/* The second byte of a color. */
static __inline__ u8 ColG(u32 color) { return color >> 8; }
static __inline__ u8 ColB(u32 color) { return color >> 16; }
/* Draw a large portrait (0x80 x 0xE0 pixels) in two halves. */
void nameDrawPortrait(s32 i, s32 x, s32 y, u32 *ot, u32 color) {
    CVECTOR *rgb;
    SPRT *left, *right;
    DR_TPAGE *tpage;
    s32 k = i;
    u8 r, g, b;

    ((CVECTOR *)&color)->r = ((CVECTOR *)&color)->r * gNameBrightness / 128;
    rgb = (CVECTOR *)&color;
    rgb->g = rgb->g * gNameBrightness / 128;
    rgb->b = rgb->b * gNameBrightness / 128;
    if (i >= 3) {
        k = i - 3;
        i = 1;
    }
    x += gNamePortraitX[i];
    y += gNamePortraitY[i];
    left = (SPRT *)gPacket;
    right = left + 1;
    gPacket = (u8 *)(left + 2);
    setSprt(left);
    setSprt(right);
    left->x0 = x;
    left->y0 = y;
    right->x0 = x;
    right->y0 = y + 0xE0;
    left->u0 = 0;
    left->v0 = 0;
    right->u0 = 0x40;
    right->v0 = 0;
    left->w = 0x40;
    r = ColB(color);
    g = ColG(color);
    b = color;
    left->h = 0xE0;
    right->w = 0x40;
    right->h = 0xE0;
    left->r0 = r;
    left->g0 = g;
    left->b0 = b;
    right->r0 = r;
    right->g0 = g;
    right->b0 = b;
    left->clut = (k + 0x1C0) << 6;
    right->clut = (k + 0x1C0) << 6;
    AddPrim(ot, left);
    AddPrim(ot, right);
    tpage = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(tpage + 1);
    setlen(tpage, 1);
    tpage->code[0] = (((i * 64 + 0x240) & 0x3FF) >> 6) | 0xE1000280;
    AddPrim(ot, tpage);
}

/* Draw the needle at this angle. */
void nameDrawNeedle(s32 x, s32 y, s16 angle, u32 *ot) {
    nameDrawModel(x, y, 0x1000, angle, 0, 0, gNameNeedle, ot, 0x707070);
}

/* The needle turning to the chosen button, and the buttons. */
void nameDrawButtons(s32 sel, u32 *ot, s32 flags) {
    s32 t[3] = {-0x3E8, -0x4E0, -0x578};
    s32 i;
    s32 y;
    s32 b;
    s32 n;
    s32 color;

    if (flags & 1) {
        if (sel != gNameNeedleButton) {
            y = (((t[sel] - gNameNeedleAngle) / 10) * gNameNeedleSteps) + gNameNeedleAngle;
            gNameNeedleAngle = y;
            if (gNameNeedleSteps < 10) {
                gNameNeedleSteps++;
            } else {
                gNameNeedleSteps = 0;
                gNameNeedleButton = sel;
            }
        } else {
            y = t[sel];
        }
        nameDrawNeedle(0x1BE, 0x16F, y, gOt + 4);
        b = 0x73;
        n = 3;
        nameDrawPart(0x1BE, 0x16F, gNameTextures, 0x70, ot, 0, 0x808080);
        nameDrawOrnament(0x1BE, 0x16F, 0x800, ot);
        for (i = 0; i < n; i++) {
            color = 0x808080;
            if (i == sel) {
                color = 0x4E77;
            }
            nameDrawPart(0x1BE, 0x16F, gNameTextures, b + i, ot, 0, color);
        }
    }
}

/* The background, 8 x 7 tiles. */
void nameDrawBackground(u32 *ot) {
    u32 col;
    s32 i, j;
    SPRT *sprite;
    DR_TPAGE *t;

    col = 0x808080;
    ((u8 *)&col)[0] = ((u8 *)&col)[0] * gNameBrightness / 128;
    ((u8 *)&col)[1] = ((u8 *)&col)[1] * gNameBrightness / 128;
    ((u8 *)&col)[2] = ((u8 *)&col)[2] * gNameBrightness / 128;
    for (j = 0; j < 7; j++) {
        for (i = 0; i < 8; i++) {
            sprite = (SPRT *)gPacket;
            gPacket = (u8 *)(sprite + 1);
            sprite->y0 = j << 6;
            sprite->x0 = i << 6;
            sprite->u0 = 0;
            sprite->v0 = 0x80;
            sprite->w = 0x40;
            sprite->h = 0x40;
            sprite->clut = GetClut(0x380, 0xC0);
            *(u32 *)&sprite->r0 = col;
            setSprt(sprite);
            AddPrim(ot, sprite);
        }
    }
    t = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(t + 1);
    setlen(t, 1);
    t->code[0] = 0xE100020E;
    AddPrim(ot, t);
}

/* Draw the ornament. */
void nameDrawOrnament(s32 x, s32 y, s32 size, u32 *ot) {
    VECTOR t;
    SVECTOR rot = {0};
    VECTOR scale = {0xD99, 0x1000, 0x1000};
    CVECTOR col = {0x80, 0x80, 0x80};
    MATRIX matrix;

    t.vx = x - 0x140;
    t.vy = y - 0xF0;
    t.vz = 0x200;
    scale.vx = scale.vx * size >> 12;
    scale.vy = scale.vy * size >> 12;
    scale.vz = scale.vz * size >> 12;
    RotMatrix(&rot, &matrix);
    ScaleMatrix(&matrix, &scale);
    TransMatrix(&matrix, &t);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    modelSetFlags(gNameOrnament, 2);
    modelSetBlend(gNameOrnament, 3);
    modelSetDepth(gNameOrnament, 0xFE00);
    col.r = col.r * gNameBrightness / 128;
    col.g = col.g * gNameBrightness / 128;
    col.b = col.b * gNameBrightness / 128;
    modelSetColor(gNameOrnament, &col);
    modelDraw(gNameOrnament, ot);
}

/* Draw a model at a place of the screen. */
void nameDrawModel(s32 x, s32 y, s32 size, s32 turn, s32 narrow, s32 anim, Model *model, u32 *unused, u32 rgb) {
    VECTOR t;
    SVECTOR rot = {0};
    VECTOR scale = {0x1000, 0x1000, 0x1000};
    CVECTOR col = *(CVECTOR *)&rgb;
    MATRIX matrix;

    t.vx = x - 0x140;
    t.vy = y - 0xF0;
    t.vz = 0x200;
    if (narrow) {
        scale.vx = 0xCCC;
    }
    rot.vz = turn;
    scale.vx = scale.vx * size >> 12;
    scale.vy = scale.vy * size >> 12;
    scale.vz = scale.vz * size >> 12;
    RotMatrix(&rot, &matrix);
    ScaleMatrix(&matrix, &scale);
    TransMatrix(&matrix, &t);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    if (anim) {
        modelSetFlags(model, 2);
    }
    modelSetBlend(model, anim - 1);
    modelSetDepth(model, 0xFE00);
    col.r = col.r * gNameBrightness / 128;
    col.g = col.g * gNameBrightness / 128;
    col.b = col.b * gNameBrightness / 128;
    modelSetColor(model, &col);
    modelDraw(model, gOt + 5);
}

/* Allocates a 0x7220-byte buffer, fills it from `character + 0xD`, uploads it (with gNameUploading set
 * while the transfer runs), then frees it. */
void nameLoadPortrait(s32 character) {
    void *buf;

    fileSetDirectory(9);
    buf = memAlloc(0x7220, 0, 6);
    fileLoad(character + 0xD, buf, 0);
    filesWait(0);
    gNameUploading = 1;
    timToVram(buf, 0, 0x1C2, 0x2C0, 0);
    DrawSync(0);
    gNameUploading = 0;
    memFree(buf);
}

/* Play a sound. */
void nameSound(s32 sound) {
    soundPlay(sound, 0x40, 0x80, 0x7F);
}

/* Play a sound with these voices. */
void nameSoundVoices(s32 sound, s32 voices) {
    soundPlay(sound, voices, 0x80, 0x7F);
}
