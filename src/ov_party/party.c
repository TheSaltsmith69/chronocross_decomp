#include "field.h"

/* The picture behind the party screen: texture page, sprite. */
typedef struct {
    DR_MODE mode;
    SPRT sprite;
    RECT tw;
    u8 pad28[0x1C];
} Background;
typedef struct { s32 w[0x2200]; } ModelData;

extern s32 gPickCharacter;            /* character under the cursor, 0xFF: none */
extern s32 gPickScrollY;            /* scroll position in pixels */
extern s16 gPickSpriteLayout[];          /* layout of the sprites, 11 values each */
extern s16 gPickNameLayout[];          /* layout of the name quads */
extern u8 gPickElementColors[];           /* colour of each element */
extern FileLoad gPickLoads[];
extern void *gPickPortraitFiles[];        /* loaded portraits */
extern POLY_FT4 *gPickPortraits[2];   /* portraits in the list */
extern POLY_FT4 *gPickPartyPortraits[2];   /* portraits of the party */
extern POLY_FT4 gPickDigits[][2][3];
extern SPRT gPickSprites[2][7];
extern POLY_FT4 gPickNameLetters[2][3][6]; /* letters of the name, drawn three times */
extern LINE_F3 gPickCursor[][2][2];   /* cursor frames */
extern POLY_FT4 gPickPortraitInSlot[2];
extern POLY_FT4 gPickPortraitLit[2];
extern TILE gPickFade[2];        /* fade */
extern DR_MODE gPickFadeModes[2];
extern Window gPartyWindows[];
extern u8 gPickLetterImages[][0x60];     /* images of the letters */
extern Background gPickBack[2] asm("gPickBackPic-12");
extern s32 gPickState;            /* 0: choosing a slot, 1: a character, -1: leave */
extern u8 gPickList[0x2C];       /* characters in the list, 0xFF: none */
extern s32 gPickCount;            /* how many */
extern DR_AREA gPickListAreas[2];
extern DR_AREA gPickFullAreas[2];
extern RECT gPickListRects[2];
extern RECT gPickFullRects[2];
extern s32 gPickSlot;            /* party slot */
extern s32 gPickColumn;            /* cursor column */
extern s32 gPickRow;            /* cursor row on the screen */
extern s32 gPickTopRow;            /* first row on the screen */
extern s32 gPickScroll;            /* scrolling: 1 down, 2 up */
extern s32 gPickScrollFrames;            /* frames of scrolling left */
extern s32 gPickLetterWidths[];          /* width of each letter */

/* A portrait: a TIM with 256 colors. */
typedef struct {
    u8 header[0x14];
    u16 clut[0x100];
    u8 pixelHeader[0xC];
    u8 pixels[1];     /* 0x220 */
} PortraitTim;

void partyMenuPortraitLoad(PortraitTim *image, s32 x, s32 y, s32 clutX, s32 clutY);
void partyMenuDrawNumber(s32 num, s32 type, s32 x, s32 y, u32 *ot);
void partyMenuNameMake(s32 character);
void partyMenuSpritesMake(void);
void partyMenuDrawCursor(s32 cursor, u32 *ot, s32 x, s32 y);
void partyMenuPicturesLoad(void);
s32 partyMenuIsInParty(s32 character);
s32 partyMenuListPlace(s32 character);
void partyMenuListRun(u32 *ot);
void partyMenuDrawWindow(u32 *ot, s32 who);
void partyMenuWindowMake(s32 who, s32 x, s32 y, s32 w, s32 h);

/* Is this character one that has to stay in the party? */
s32 charHasToStay(s32 character) {
    s32 mask;

    if (!(gSave.pinned[character >> 5] & (mask = 1 << (character & 0x1F)))) {
        return 0;
    }
    return -1;
}

/* Has this character left? */
s32 charIsGone(s32 character) {
    s32 mask;

    if (!(gSave.gone[character >> 5] & (mask = 1 << (character & 0x1F)))) {
        return 0;
    }
    return -1;
}

/* Put a portrait and its colors into the VRAM. */
void partyMenuPortraitLoad(PortraitTim *image, s32 x, s32 y, s32 clutX, s32 clutY) {
    u16 *clut;

    vramLoad(x, y, 0x20, 0x40, image->pixels);
    clut = image->clut;
    clutClearStp(clut, 0x100);
    vramLoad(clutX, clutY, 0x100, 1, clut);
}

/* Draw a level (types 0-1: three large digits) or a small two-digit number, blanking leading zeros. */
void partyMenuDrawNumber(s32 num, s32 type, s32 x, s32 y, u32 *ot) {
    u8 digits[8];
    s32 i;
    POLY_FT4 *poly;

    numberToDigits(num, digits);
    for (i = 0; i < 5; i++) {
        if (digits[i] != 0) {
            break;
        }
        digits[i] = 10;
    }
    if (type < 2) {
        for (i = 0; i < 3; i++) {
            poly = &gPickDigits[type][gBufferIndex][i];
            SetPolyFT4(poly);
            poly->r0 = 0x80;
            poly->g0 = 0x80;
            poly->b0 = 0x80;
            poly->x0 = x + i * 16;
            poly->y0 = y;
            poly->x1 = x + i * 16 + 16;
            poly->y1 = y;
            poly->x2 = x + i * 16;
            poly->y2 = y + 12;
            poly->x3 = x + i * 16 + 16;
            poly->y3 = y + 12;
            poly->u0 = digits[i + 3] * 16;
            poly->v0 = 0x94;
            poly->u1 = digits[i + 3] * 16 + 16;
            poly->v1 = 0x94;
            poly->u2 = digits[i + 3] * 16;
            poly->v2 = 0xA0;
            poly->u3 = digits[i + 3] * 16 + 16;
            poly->v3 = 0xA0;
            poly->clut = GetClut(0x3C0, 0xF2);
            poly->tpage = GetTPage(0, 0, 0x3C0, 0);
            addPrim(ot, poly);
        }
    } else {
        for (i = 0; i < 2; i++) {
            poly = &gPickDigits[type][gBufferIndex][i];
            SetPolyFT4(poly);
            poly->r0 = 0x80;
            poly->g0 = 0x80;
            poly->b0 = 0x80;
            poly->x0 = x + i * 14;
            poly->y0 = y;
            poly->x1 = x + i * 14 + 14;
            poly->y1 = y;
            poly->x2 = x + i * 14;
            poly->y2 = y + 12;
            poly->x3 = x + i * 14 + 14;
            poly->y3 = y + 12;
            poly->u0 = digits[i + 4] * 14;
            poly->v0 = 0xA2;
            poly->u1 = digits[i + 4] * 14 + 14;
            poly->v1 = 0xA2;
            poly->u2 = digits[i + 4] * 14;
            poly->v2 = 0xAE;
            poly->u3 = digits[i + 4] * 14 + 14;
            poly->v3 = 0xAE;
            poly->clut = GetClut(0x3C0, 0xF2);
            poly->tpage = GetTPage(0, 0, 0x3C0, 0);
            addPrim(ot, poly);
        }
    }
}

/* Make the picture of the name of a character, 6 letters; 0x2C and up: empty. */
void partyMenuNameMake(s32 character) {
    RECT r;
    s32 i;
    s32 j;
    u8 *letter;

    i = 0;
    if (character < 0x2C) {
        if (gSave.chars[character].portrait == 0x31) {
            letter = fieldTextGet(1, 0x31);
        } else {
            letter = fieldTextGet(1, character);
        }
        for (i = 0; i < 6; i++) {
        Glyph *g;
        s32 t;
        if (*letter < 0x20) {
            break;
        }
        gPickLetterWidths[i] = gLetterWidths[*letter - 0x20];
        t = *letter++ - 0x20;
        g = &gFieldFont[t];
        for (j = 0; j < 0x60; j++) {
            gPickLetterImages[i][j] = 0;
        }
        glyphToPicture(gPickLetterImages[i], g, 0);
        r.x = i * 3 + 0x3C0;
        r.y = 0xF3;
        r.w = 4;
        r.h = 12;
        LoadImage(&r, gPickLetterImages[i]);
        }
    }
    for (; i < 6; i++) {
        gPickLetterWidths[i] = 0;
        for (j = 0; j < 0x60; j++) {
            gPickLetterImages[i][j] = 0;
        }
        r.x = i * 3 + 0x3C0;
        r.y = 0xF3;
        r.w = 4;
        r.h = 12;
        LoadImage(&r, gPickLetterImages[i]);
    }
}

/* Build the double-buffered sprites and quads of the party screen from their layout tables. */
void partyMenuSpritesMake(void) {
    s32 i, n;
    SPRT *back;
    Background *w;
    RECT *r, *rect2;

    for (i = 0; i < 7; i++) {
        SPRT *first = &gPickSprites[0][i];
        SPRT *second = &gPickSprites[1][i];

        SetSprt(first);
        first->x0 = gPickSpriteLayout[i * 11];
        first->y0 = gPickSpriteLayout[i * 11 + 1];
        first->w = gPickSpriteLayout[i * 11 + 2];
        first->h = gPickSpriteLayout[i * 11 + 3];
        first->u0 = gPickSpriteLayout[i * 11 + 4];
        first->v0 = gPickSpriteLayout[i * 11 + 5];
        first->r0 = gPickSpriteLayout[i * 11 + 10];
        first->g0 = gPickSpriteLayout[i * 11 + 10];
        first->b0 = gPickSpriteLayout[i * 11 + 10];
        first->clut = GetClut(gPickSpriteLayout[i * 11 + 8], gPickSpriteLayout[i * 11 + 9]);
        *second = *first;
    }
    for (i = 0; i < 18; i++) {
        POLY_FT4 *first = &gPickNameLetters[0][0][i];
        POLY_FT4 *second = &gPickNameLetters[1][0][i];

        SetPolyFT4(first);
        first->x0 = gPickNameLayout[0];
        first->y0 = gPickNameLayout[1];
        first->x1 = gPickNameLayout[0] + gPickNameLayout[2];
        first->y1 = gPickNameLayout[1];
        first->x2 = gPickNameLayout[0];
        first->y2 = gPickNameLayout[1] + gPickNameLayout[3];
        first->x3 = gPickNameLayout[0] + gPickNameLayout[2];
        first->y3 = gPickNameLayout[1] + gPickNameLayout[3];
        first->u0 = gPickNameLayout[4];
        first->v0 = gPickNameLayout[5];
        first->u1 = gPickNameLayout[4] + gPickNameLayout[6];
        first->v1 = gPickNameLayout[5];
        first->u2 = gPickNameLayout[4];
        first->v2 = gPickNameLayout[5] + gPickNameLayout[7];
        first->u3 = gPickNameLayout[4] + gPickNameLayout[6];
        first->v3 = gPickNameLayout[5] + gPickNameLayout[7];
        first->r0 = gPickNameLayout[10];
        first->g0 = gPickNameLayout[10];
        first->b0 = gPickNameLayout[10];
        first->clut = GetClut(gPickNameLayout[8], gPickNameLayout[9]);
        first->tpage = GetTPage(0, 0, 0x3C0, 0);
        *second = *first;
    }
    back = &gPickBack[0].sprite;
    SetSprt(back);
    /* FAKE: w is the first entry, the start of the struct that holds back, written as -(12 - back) so that gcc does not fold later addresses into back */
    n = 12 - (s32)back;
    w = (Background *)-n;
    back->r0 = 0x80;
    back->g0 = 0x80;
    back->b0 = 0x80;
    w->sprite.v0 = 0;
    w->sprite.u0 = 0;
    w->sprite.x0 = 0;
    w->sprite.y0 = 0;
    w->sprite.w = 0x280;
    w->sprite.h = 0xDC;
    w->sprite.clut = GetClut(0x280, 0xFF);
    w[1].sprite = gPickBack[0].sprite;
    r = (RECT *)(back + 1); /* &w->tw */
    w->tw.x = 0;
    r->y = 0;
    r->w = 0x40;
    r->h = 0x20;
    SetDrawMode(&w->mode, 0, 0, GetTPage(0, 0, 0x280, 0), r);
    rect2 = (RECT *)((u8 *)back + 88); /* &w[1].tw */
    w[1].tw.x = 0;
    rect2->y = 0;
    rect2->w = 0x40;
    rect2->h = 0x20;
    /* w[1].mode */
    SetDrawMode((DR_MODE *)((u8 *)back + 56), 0, 0, GetTPage(0, 0, 0x280, 0), rect2);
}

/* Draw the frame around a portrait: light at the top and left, dark at the bottom and right. */
void partyMenuDrawCursor(s32 cursor, u32 *ot, s32 x, s32 y) {
    s32 left = x - 3;
    s32 top = y - 2;

    SetLineF3(gPickCursor[cursor][0] + gBufferIndex);
    SetLineF3(gPickCursor[cursor][1] + gBufferIndex);
    (gPickCursor[cursor][0] + gBufferIndex)->r0 = 0x40;
    (gPickCursor[cursor][0] + gBufferIndex)->g0 = 0x40;
    (gPickCursor[cursor][0] + gBufferIndex)->b0 = 0x40;
    (gPickCursor[cursor][1] + gBufferIndex)->r0 = 0xFF;
    (gPickCursor[cursor][1] + gBufferIndex)->g0 = 0xFF;
    (gPickCursor[cursor][1] + gBufferIndex)->b0 = 0xFF;
    gPickCursor[cursor][0][gBufferIndex].x0 = x + 0x41;
    (gPickCursor[cursor][0] + gBufferIndex)->y0 = top;
    (gPickCursor[cursor][0] + gBufferIndex)->x1 = x + 0x41;
    (gPickCursor[cursor][0] + gBufferIndex)->y1 = y + 0x20;
    (gPickCursor[cursor][0] + gBufferIndex)->x2 = left;
    (gPickCursor[cursor][0] + gBufferIndex)->y2 = y + 0x20;
    gPickCursor[cursor][1][gBufferIndex].x0 = x + 0x41;
    gPickCursor[cursor][1][gBufferIndex].y0 = top;
    gPickCursor[cursor][1][gBufferIndex].x1 = left;
    gPickCursor[cursor][1][gBufferIndex].y1 = top;
    gPickCursor[cursor][1][gBufferIndex].x2 = left;
    gPickCursor[cursor][1][gBufferIndex].y2 = y + 0x20;
    addPrim(ot, gPickCursor[cursor][0] + gBufferIndex);
    addPrim(ot, gPickCursor[cursor][1] + gBufferIndex);
}

/* Load the portraits of every recruited character plus the three screen images, and set up their quads. */
void partyMenuPicturesLoad(void) {
    u8 ids[0x2C];
    s32 i, n;
    void *picture, *b, *picture2;

    fadeCopyBegin();
    for (n = 0; n < 0x2C; n++) {
        ids[n] = 0xFF;
        gPickList[n] = 0xFF;
    }
    n = 0;
    for (i = 0; i < 0x2C; i++) {
        s32 bit;

        if ((gSave.recruited[i >> 5] & (bit = 1 << (i & 0x1F))) && !(gSave.gone[i >> 5] & bit)) {
            gPickList[n] = i;
            ids[n] = gSave.chars[i].portrait;
            if (ids[n] == 0xFF) {
                ids[n] = 0;
            }
            n++;
        }
    }
    gPickCount = n;
    fileSetDirectory(5);
    memFree(memAlloc(fileSize(0x736) * 44, 1, 2));
    for (i = 0; i < gPickCount; i++) {
        gPickLoads[i].file = gFaceOfModel[ids[i]][0] + 0x736;
        gPickLoads[i].dst = gPickPortraitFiles[i] = memAlloc(fileSize(gFaceOfModel[ids[i]][0] + 0x736), 1, 2);
    }
    gPickLoads[i].file = 0;
    gPickLoads[i].dst = 0;
    fileListLoad(gPickLoads, 0);
    while (filesLoading()) {
        fadeCopyStep();
    }
    filesWait(0);
    for (i = 0; i < gPickCount; i++) {
        partyMenuPortraitLoad(gPickPortraitFiles[i], (i >> 2) * 32 + 0x280, (i & 3) * 64 + 0x100, 0x280, i + 0x80);
        DrawSync(0);
        memFree(gPickPortraitFiles[i]);
    }
    gPickPortraits[0] = memAlloc(0x6E0, 0, 2);
    gPickPortraits[1] = memAlloc(0x6E0, 0, 2);
    gPickPartyPortraits[0] = memAlloc(0x78, 0, 2);
    gPickPartyPortraits[1] = memAlloc(0x78, 0, 2);
    for (i = 0; i < gPickCount; i++) {
        POLY_FT4 *poly = &gPickPortraits[0][i];
        POLY_FT4 *poly2 = &gPickPortraits[1][i];

        SetPolyFT4(poly);
        poly->r0 = 0x80;
        poly->g0 = 0x80;
        poly->b0 = 0x80;
        poly->x0 = (i & 3) * 64;
        poly->y0 = (i >> 2) * 32;
        poly->x1 = (i & 3) * 64 + 0x40;
        poly->y1 = (i >> 2) * 32;
        poly->x2 = (i & 3) * 64;
        poly->y2 = (i >> 2) * 32 + 0x20;
        poly->x3 = (i & 3) * 64 + 0x40;
        poly->y3 = (i >> 2) * 32 + 0x20;
        poly->u0 = ((i >> 2) * 64) & 0x7F;
        poly->v0 = (i & 3) * 64;
        poly->u1 = (((i >> 2) * 64) & 0x7F) + 0x3F;
        poly->v1 = (i & 3) * 64;
        poly->u2 = ((i >> 2) * 64) & 0x7F;
        poly->v2 = (i & 3) * 64 + 0x3F;
        poly->u3 = (((i >> 2) * 64) & 0x7F) + 0x3F;
        poly->v3 = (i & 3) * 64 + 0x3F;
        poly->clut = GetClut(0x280, i + 0x80);
        poly->tpage = GetTPage(1, 0, (i >> 2) * 32 + 0x280, (i & 3) * 64 + 0x100);
        *poly2 = *poly;
    }
    gPickLoads[0].file = 0x716;
    gPickLoads[0].dst = picture = memAlloc(fileSize(0x716), 1, 2);
    gPickLoads[1].file = 0x717;
    gPickLoads[1].dst = b = memAlloc(fileSize(0x717), 1, 2);
    gPickLoads[2].file = 0x718;
    gPickLoads[2].dst = picture2 = memAlloc(fileSize(0x718), 1, 2);
    gPickLoads[3].file = 0;
    gPickLoads[3].dst = 0;
    fileListLoad(gPickLoads, 0);
    while (filesLoading()) {
        fadeCopyStep();
    }
    imageClutLoad(picture, 0x3C0, 0, 0x3C0, 0xF2);
    imageClutLoad(b, 0x280, 0, 0x280, 0xFF);
    imageClutLoad(picture2, 0x380, 0, 0x280, 0x7F);
    memFree(picture);
    memFree(b);
    memFree(picture2);
    while (fadeCopyStep() == -1) {
    }
    fadeCopyStep();
    drawAndVblankWait();
    SetDispMask(0);
    vramClear(0, 0, 0x280, 0xE0);
    vramClear(0, 0x100, 0x280, 0xE0);
    fadeCopyFree();
}

/* Is this character in the party? */
s32 partyMenuIsInParty(s32 character) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gParty[i] == character) {
            return -1;
        }
    }
    return 0;
}

/* Its place in the list of characters. */
s32 partyMenuListPlace(s32 character) {
    s32 i;

    for (i = 0; i < gPickCount; i++) {
        if (gPickList[i] == character) {
            return i;
        }
    }
    return 0;
}

/* The buttons and the portraits: choose a place in the party, then who gets it. */
void partyMenuListRun(u32 *ot) {
    s32 i, n, k;
    RECT r;

    if (gPartyScreenOpen == 0) {
        return;
    }
    if (gPickState == 0) {
        if (gPressed & 0x8000) {
            menuSoundPlay(1);
            if (gPickSlot == 0) {
                gPickSlot = 2;
            } else {
                gPickSlot--;
            }
        }
        if (gPressed & 0x2000) {
            menuSoundPlay(1);
            if (gPickSlot == 2) {
                gPickSlot = 0;
            } else {
                gPickSlot++;
            }
        }
        if (gPressed & 0x20) {
            if (gParty[gPickSlot] == 0xFF || charHasToStay(gParty[gPickSlot]) == 0) {
                gPickState = 1;
                gPickScroll = 0;
                menuSoundPlay(8);
            } else {
                menuSoundPlay(0x18);
            }
        }
        if (gPressed & 0x40) {
            if (gParty[0] != 0xFF && gParty[1] != 0xFF && gParty[2] != 0xFF) {
            leave:
                menuSoundPlay(6);
                gPickState = -1;
            } else {
                s32 place = 0, taken = 0;
                u32 recruitedBits = gSave.recruited[0] & ~gSave.gone[0];
                u32 b = gSave.recruited[1] & ~gSave.gone[0]; /* gone[0] again, not gone[1]: a bug of the original */

                for (i = 0; i < 32; i++) {
                    if (recruitedBits & 1) {
                        place++;
                    }
                    if (b & 1) {
                        place++;
                    }
                    recruitedBits >>= 1;
                    b >>= 1;
                }
                for (i = 0; i < 3; i++) {
                    if (gParty[i] != 0xFF) {
                        taken++;
                    }
                }
                if (place == taken) {
                    goto leave;
                }
                menuSoundPlay(0x18);
            }
        }
        gPickCharacter = gParty[gPickSlot];
    } else {
        if (gPickScroll == 0) {
            if (gPressed & 0x2000) {
                menuSoundPlay(1);
                if (gPickColumn == 3) {
                    gPickColumn = 0;
                } else {
                    gPickColumn++;
                }
            }
            if (gPressed & 0x8000) {
                menuSoundPlay(1);
                if (gPickColumn == 0) {
                    gPickColumn = 3;
                } else {
                    gPickColumn--;
                }
            }
            if (gPressed & 0x1000) {
                menuSoundPlay(1);
                if (gPickRow != 0) {
                    gPickRow--;
                } else if (gPickTopRow != 0) {
                    gPickTopRow--;
                    gPickScroll = 2;
                    gPickScrollFrames = 0x11;
                }
            }
            if (gPressed & 0x4000) {
                menuSoundPlay(1);
                if (gPickRow != 4) {
                    gPickRow++;
                } else if (gPickTopRow != 6) {
                    gPickTopRow++;
                    gPickScroll = 1;
                    gPickScrollFrames = 0x11;
                }
            }
            gPickCharacter = k = gPickList[gPickRow * 4 + gPickColumn + gPickTopRow * 4];
            if (gPressed & 0x20) {
                if (k != 0xFF) {
                    if (partyMenuIsInParty(k) == 0) {
                        menuSoundPlay(8);
                        gParty[gPickSlot] = gPickCharacter;
                    } else if (gPickCharacter == gParty[gPickSlot]) {
                        menuSoundPlay(0x18);
                    } else {
                        for (i = 0; i < 3; i++) {
                            if (gParty[i] == gPickCharacter) {
                                s32 t = gParty[gPickSlot];

                                gParty[gPickSlot] = gParty[i];
                                gParty[i] = t;
                                gPickSlot = i;
                                break;
                            }
                        }
                        menuSoundPlay(8);
                    }
                } else {
                    menuSoundPlay(0x18);
                }
            }
            if (gPressed & 0x40) {
                menuSoundPlay(6);
                gPickState = 0;
            }
        } else {
            if (gPickScroll == 1) {
                if (gPickScrollFrames != 0) {
                    gPickScrollY -= 2;
                } else {
                    gPickScroll = 0;
                }
            } else {
                if (gPickScrollFrames != 0) {
                    gPickScrollY += 2;
                } else {
                    gPickScroll = 0;
                }
            }
            gPickScrollFrames--;
        }
    }
    addPrim(ot, &gPickFullAreas[gBufferIndex]);
    if (gPickState == 1) {
        n = gPickRow * 4 + gPickColumn + gPickTopRow * 4;
        k = gPickList[n];
        if (k != 0xFF) {
            if (gPickScroll == 0) {
                partyMenuNameMake(k);
            }
            if (partyMenuIsInParty(k) == 0 || gParty[gPickSlot] == k) {
                gPickPortraitLit[gBufferIndex] = gPickPortraits[gBufferIndex][n];
                {
                    POLY_FT4 *poly = gPickPortraitLit;

                    setXYWH(&poly[gBufferIndex], (n & 3) * 68 + 0x14A, (n >> 2) * 34 + gPickScrollY + 0x1B, 0x40, 0x20);
                }
                setRGB0(&gPickPortraitLit[gBufferIndex], 0x80, 0x80, 0x80);
                addPrim(ot, &gPickPortraitLit[gBufferIndex]);
            }
        }
        partyMenuDrawCursor(1, ot, (n & 3) * 68 + 0x14C, (n >> 2) * 34 + gPickScrollY + 0x1C);
    } else {
        partyMenuNameMake(gParty[gPickSlot]);
    }
    for (i = 0; i < gPickCount; i++) {
        setXYWH(&gPickPortraits[gBufferIndex][i], (i & 3) * 68 + 0x14C, (i >> 2) * 34 + gPickScrollY + 0x1C, 0x40, 0x20);
        if (i == gPickRow * 4 + gPickColumn + gPickTopRow * 4 && gPickState == 1) {
            setRGB0(&gPickPortraits[gBufferIndex][i], 0x40, 0, 0);
        } else {
            setRGB0(&gPickPortraits[gBufferIndex][i], 0x40, 0x40, 0x40);
        }
        if (i >> 2 >= gPickTopRow - 1 && i >> 2 <= gPickTopRow + 5) {
            addPrim(ot, &gPickPortraits[gBufferIndex][i]);
        }
    }
    addPrim(ot, &gPickListAreas[gBufferIndex]);
    SetGeomScreen(gCameraLens);
    if (gParty[gPickSlot] != 0xFF) {
        POLY_FT4 *polys = gPickPortraitInSlot;
        POLY_FT4 *sprite = &polys[gBufferIndex];

        *sprite = gPickPortraits[gBufferIndex][partyMenuListPlace(gParty[gPickSlot])];
        {
            POLY_FT4 *sprite = gPickPortraitInSlot;

            setXYWH(&sprite[gBufferIndex], gPickSlot * 68 + 0x3E, 0xA4, 0x40, 0x20);
            setRGB0(&sprite[gBufferIndex], 0x80, 0x80, 0x80);
            addPrim(ot, &sprite[gBufferIndex]);
        }
    }
    partyMenuDrawCursor(0, ot, gPickSlot * 68 + 0x40, 0xA5);
    for (k = 0; k < 3; k++) {
        if (gParty[k] != 0xFF) {
            POLY_FT4 *poly = (POLY_FT4 *)(k * sizeof(POLY_FT4) + (u32)gPickPartyPortraits[gBufferIndex]);

            *poly = gPickPortraits[gBufferIndex][partyMenuListPlace(gParty[k])];
            if (k == gPickSlot) {
                setRGB0(&gPickPartyPortraits[gBufferIndex][k], 0, 0, 0);
            } else {
                setRGB0(&gPickPartyPortraits[gBufferIndex][k], 0x40, 0x40, 0x40);
            }
            setXYWH(&gPickPartyPortraits[gBufferIndex][k], k * 68 + 0x40, 0xA5, 0x40, 0x20);
            addPrim(ot, &gPickPartyPortraits[gBufferIndex][k]);
        }
    }
}

/* Draw one of the windows. */
void partyMenuDrawWindow(u32 *ot, s32 who) {
    SVECTOR rot;
    VECTOR scale;
    MATRIX matrix;
    s32 depthPart, flag;
    s32 i;

    SetGeomOffset(0x140, 0x78);
    SetGeomScreen(0x80);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix_gte(&rot, &matrix);
    matrix.t[0] = gPartyWindows[who].x - 0x140;
    matrix.t[1] = gPartyWindows[who].y - 0x78;
    matrix.t[2] = 0x80;
    scale.vx = 0x2000;
    scale.vy = 0x1000;
    scale.vz = 0x1000;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    addPrim(ot, &gPartyWindows[who].twinEnd[gBufferIndex]);
    for (i = 0; i < 10; i++) {
        RotTransPers4(&gPartyWindows[who].v[i][0], &gPartyWindows[who].v[i][1], &gPartyWindows[who].v[i][2], &gPartyWindows[who].v[i][3],
                        (s32 *)&gPartyWindows[who].quad[gBufferIndex][i].x0, (s32 *)&gPartyWindows[who].quad[gBufferIndex][i].x1,
                        (s32 *)&gPartyWindows[who].quad[gBufferIndex][i].x2, (s32 *)&gPartyWindows[who].quad[gBufferIndex][i].x3, &depthPart, &flag);
        addPrim(ot, &gPartyWindows[who].quad[gBufferIndex][i]);
        addPrim(ot, &gPartyWindows[who].twin[gBufferIndex][i]);
    }
}

/* Build the ten pieces (corners, edges, middle, fill) of a party window of the given size. */
void partyMenuWindowMake(s32 who, s32 x, s32 y, s32 w, s32 h) {
    s32 right, rightCopy;
    s32 i, pieceX, pieceY, uAdd, vAdd, growW, growH;

    gPartyWindows[who].x = x;
    gPartyWindows[who].y = y;
    gPartyWindows[who].w = w;
    gPartyWindows[who].h = h;
    for (i = 0; i < 10; i++) {
        (gPartyWindows[who].tw[0] + i)->x = gWindowPieces[i * 7];
        (gPartyWindows[who].tw[0] + i)->y = gWindowPieces[i * 7 + 1];
        (gPartyWindows[who].tw[0] + i)->w = gWindowPieces[i * 7 + 2];
        (gPartyWindows[who].tw[0] + i)->h = gWindowPieces[i * 7 + 3];
        SetPolyFT4(gPartyWindows[who].quad[0] + i);
        uAdd = 0;
        growH = 0;
        growW = 0;
        (gPartyWindows[who].quad[0] + i)->r0 = 0x80;
        (gPartyWindows[who].quad[0] + i)->g0 = 0x80;
        (gPartyWindows[who].quad[0] + i)->b0 = 0x80;
        gPartyWindows[who].quad[0][i].clut = GetClut(0x280, 0x7F);
        gPartyWindows[who].quad[0][i].tpage = GetTPage(1, 1, 0x380, 0);
        pieceX = 0;
        pieceY = -4;
        vAdd = 0;
        switch (gWindowPieces[i * 7 + 6]) {
        case 0:
            (gPartyWindows[who].tw[0] + i)->x = 0;
            (gPartyWindows[who].tw[0] + i)->y = 0;
            (gPartyWindows[who].tw[0] + i)->w = 0xFF;
            (gPartyWindows[who].tw[0] + i)->h = 0xFF;
            break;
        case 1:
            uAdd--;
            pieceX = w;
            (gPartyWindows[who].tw[0] + i)->x = 0;
            (gPartyWindows[who].tw[0] + i)->y = 0;
            (gPartyWindows[who].tw[0] + i)->w = 0xFF;
            (gPartyWindows[who].tw[0] + i)->h = 0xFF;
            break;
        case 2:
            pieceY = h + 4;
            (gPartyWindows[who].tw[0] + i)->x = 0;
            (gPartyWindows[who].tw[0] + i)->y = 0;
            (gPartyWindows[who].tw[0] + i)->w = 0xFF;
            (gPartyWindows[who].tw[0] + i)->h = 0xFF;
            break;
        case 3:
            uAdd--;
            pieceX = w;
            pieceY = h + 4;
            (gPartyWindows[who].tw[0] + i)->x = 0;
            (gPartyWindows[who].tw[0] + i)->y = 0;
            (gPartyWindows[who].tw[0] + i)->w = 0xFF;
            (gPartyWindows[who].tw[0] + i)->h = 0xFF;
            break;
        case 4:
            pieceX += 0x10;
            growW = w - gWindowPieces[i * 7 + 2] - 0x20;
            break;
        case 5:
            pieceX += 0x10;
            pieceY = h + 4;
            growW = w - gWindowPieces[i * 7 + 2] - 0x20;
            break;
        case 6:
            pieceY += 0x10;
            growH = h - gWindowPieces[i * 7 + 3] - 0x18;
            break;
        case 7:
            pieceY += 0x10;
            uAdd--;
            pieceX = w;
            growH = h - gWindowPieces[i * 7 + 3] - 0x18;
            break;
        case 8:
            pieceX -= 4;
            pieceY -= 4;
            growW = (w + 8) / 2 - gWindowPieces[i * 7 + 2];
            growH = h - gWindowPieces[i * 7 + 3] + 0x10;
            break;
        case 9:
            pieceY -= 4;
            pieceX = (w + 8) / 2 - 4;
            uAdd = (w + 8) / 2;
            growW = uAdd - gWindowPieces[i * 7 + 2];
            growH = h - gWindowPieces[i * 7 + 3] + 0x10;
            break;
        default:
            pieceX = 0;
            pieceY = 0;
            break;
        }
        rectCorners(gPartyWindows[who].v[i], pieceX + (gWindowPieces[i * 7] - gWindowPieces[i * 7 + 4]) - w / 2, pieceY + (gWindowPieces[i * 7 + 1] - gWindowPieces[i * 7 + 5]) - h / 2, gWindowPieces[i * 7 + 2] + growW, gWindowPieces[i * 7 + 3] + growH);
        (gPartyWindows[who].quad[0] + i)->u0 = gWindowPieces[i * 7] + uAdd;
        (gPartyWindows[who].quad[0] + i)->v0 = gWindowPieces[i * 7 + 1] + vAdd;
        (gPartyWindows[who].quad[0] + i)->u1 = gWindowPieces[i * 7] + gWindowPieces[i * 7 + 2] + growW + uAdd;
        (gPartyWindows[who].quad[0] + i)->v1 = gWindowPieces[i * 7 + 1] + vAdd;
        (gPartyWindows[who].quad[0] + i)->u2 = gWindowPieces[i * 7] + uAdd;
        (gPartyWindows[who].quad[0] + i)->v2 = gWindowPieces[i * 7 + 1] + gWindowPieces[i * 7 + 3] + growH + vAdd;
        (gPartyWindows[who].quad[0] + i)->u3 = gWindowPieces[i * 7] + gWindowPieces[i * 7 + 2] + growW + uAdd;
        (gPartyWindows[who].quad[0] + i)->v3 = gWindowPieces[i * 7 + 1] + gWindowPieces[i * 7 + 3] + growH + vAdd;
        *(gPartyWindows[who].tw[1] + i) = *(gPartyWindows[who].tw[0] + i);
        *(gPartyWindows[who].quad[1] + i) = *(gPartyWindows[who].quad[0] + i);
        right = (gPartyWindows[who].quad[1] + i)->u3;
        rightCopy = right; /* the copy does nothing; the original was compiled with a dead reference here */
        right = rightCopy;
        SetTexWindow(&gPartyWindows[who].twin[0][i], gPartyWindows[who].tw[0] + i);
        SetTexWindow(&gPartyWindows[who].twin[1][i], gPartyWindows[who].tw[1] + i);
    }
    (gPartyWindows[who].twEnd + 0)->x = 0;
    (gPartyWindows[who].twEnd + 0)->y = 0;
    (gPartyWindows[who].twEnd + 0)->w = 0xFF;
    (gPartyWindows[who].twEnd + 0)->h = 0xFF;
    (gPartyWindows[who].twEnd + 1)->x = 0;
    (gPartyWindows[who].twEnd + 1)->y = 0;
    (gPartyWindows[who].twEnd + 1)->w = 0xFF;
    (gPartyWindows[who].twEnd + 1)->h = 0xFF;
    SetTexWindow(&gPartyWindows[who].twinEnd[0], gPartyWindows[who].twEnd + 0);
    SetTexWindow(&gPartyWindows[who].twinEnd[1], gPartyWindows[who].twEnd + 1);
}

#define SetSpad(addr) __asm__ volatile("addu $8, %0, $0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\taddu $29, $8, $0" : : "r"(addr) : "$8", "memory")
#define ResetSpad() __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory")
/* Party screen: set up, main loop, then load the chosen members and fade out. */
void partyMenuRun(void) {
    RECT unused; /* FAKE: unused stack slot */
    s32 tmp[3];
    s32 save[3];
    s32 i, j;
    void *savedVram;
    s32 step, fieldLeader, brightness, bits, x, nextX, k;

    for (i = 0; i < 3; i++) {
        save[i] = gPartyObjects[i];
    }
    fieldLeader = gFieldLeader;
    DrawSync(0);
    packetBuffersFree();
    for (i = 0; i < 3; i++) {
        if (gParty[i] != 0xFF) {
            partyActorsFree(i);
            partyModelUnready(i);
        }
    }
    savedVram = memAlloc(0x10000, 0, 2);
    vramStore(0x380, 0, 0x80, 0x100, savedVram);
    partyMenuPicturesLoad();
    gPartyScreenOpen = 1;
    SetDefDrawEnv(&gDrawBuffers[0].draw, 0, 0, 0x280, 0xE0);
    SetDefDrawEnv(&gDrawBuffers[1].draw, 0, 0x100, 0x280, 0xE0);
    SetDefDispEnv(&gDrawBuffers[0].disp, 0, 0x100, 0x280, 0xE0);
    SetDefDispEnv(&gDrawBuffers[1].disp, 0, 0, 0x280, 0xE0);
    screenSetClip();
    setRECT(&gPickListRects[0], 0x146, 0x1A, 0x114, 0xAC);
    setRECT(&gPickListRects[1], 0x146, 0x11A, 0x114, 0xAC);
    SetDrawArea(&gPickListAreas[0], &gPickListRects[0]);
    SetDrawArea(&gPickListAreas[1], &gPickListRects[1]);
    setRECT(&gPickFullRects[0], 0, 0, 0x280, 0xE0);
    setRECT(&gPickFullRects[1], 0, 0, 0x280, 0x1E0);
    SetDrawArea(&gPickFullAreas[0], &gPickFullRects[0]);
    SetDrawArea(&gPickFullAreas[1], &gPickFullRects[1]);
    partyMenuWindowMake(0, 0x1D0, 0x70, 0x88, 0xAA);
    partyMenuWindowMake(1, 0xA0, 0x40, 0x66, 0x4A);
    partyMenuWindowMake(2, 0xA0, 0xB5, 0x66, 0x20);
    SetTile(&gPickFade[0]);
    setRGB0(&gPickFade[0], 0xFF, 0xFF, 0xFF);
    gPickFade[0].x0 = gPickFade[0].y0 = 0;
    gPickFade[0].w = 0x280;
    gPickFade[0].h = 0xE0;
    SetSemiTrans(&gPickFade[0], 1);
    gPickFade[1] = gPickFade[0];
    SetDrawMode(&gPickFadeModes[0], 0, 0, GetTPage(0, 2, 0, 0), 0);
    SetDrawMode(&gPickFadeModes[1], 0, 0, GetTPage(0, 2, 0, 0), 0);
    partyMenuSpritesMake();
    brightness = 0x100;
    gPickColumn = 0;
    gPickRow = 0;
    gPickTopRow = 0;
    gPickScrollY = 0;
    gPickSlot = 0;
    gPickState = 0;
    step = 0;
    gRepeatMask = 3;
    gPickCharacter = gParty[0];
    while (1) {
        screenBufferSwap();
        ClearOTagR(gDrawBuffer->ot2, 8);
        controllersRead();
        fieldButtonsRead();
        switch (step) {
        case 0:
            brightness -= 0x20;
            if (brightness == 0) {
                step = 1;
            }
            setRGB0(&gPickFade[gBufferIndex], brightness, brightness, brightness);
            addPrim(gDrawBuffer->ot2, &gPickFade[gBufferIndex]);
            addPrim(gDrawBuffer->ot2, &gPickFadeModes[gBufferIndex]);
            break;
        case 2:
            if (brightness == 0) {
                step = 1;
            }
            break;
        }
        addPrim(gDrawBuffer->ot2, &gPickSprites[gBufferIndex][6 - gPickState]);
        for (i = 0; i < 4; i++) {
            addPrim(gDrawBuffer->ot2, &gPickSprites[gBufferIndex][i]);
        }
        if (gPickCharacter != 0xFF) {
            bits = gSave.chars[gPickCharacter].element >> 2;
            for (i = 0; i < 6; i++) {
                if (bits & 1) {
                    break;
                }
                bits >>= 1;
            }
            k = i * 3;
            setRGB0(&gPickSprites[gBufferIndex][4], gPickElementColors[k], gPickElementColors[k + 1], gPickElementColors[k + 2]);
            addPrim(gDrawBuffer->ot2, &gPickSprites[gBufferIndex][4]);
            x = 0x42;
            for (i = 0; i < 6; i++) {
                setXYWH(&gPickNameLetters[gBufferIndex][0][i], x, 0x1D, 0x16, 0xB);
                setUVWH(&gPickNameLetters[gBufferIndex][0][i], i * 12, 0xF3, 0xB, 0xB);
                addPrim(gDrawBuffer->ot2, &gPickNameLetters[gBufferIndex][0][i]);
                setXYWH(&gPickNameLetters[gBufferIndex][1][i], x + 1, 0x1D, 0x16, 0xB);
                setUVWH(&gPickNameLetters[gBufferIndex][1][i], i * 12, 0xF3, 0xB, 0xB);
                addPrim(gDrawBuffer->ot2, &gPickNameLetters[gBufferIndex][1][i]);
                setXYWH(&gPickNameLetters[gBufferIndex][2][i], x + 3, 0x1D, 0x16, 0xB);
                setUVWH(&gPickNameLetters[gBufferIndex][2][i], i * 12, 0xF3, 0xB, 0xB);
                setRGB0(&gPickNameLetters[gBufferIndex][2][i], 0x40, 0x40, 0x40);
                addPrim(gDrawBuffer->ot2, &gPickNameLetters[gBufferIndex][2][i]);
                nextX = x + 2;
                x = nextX + gPickLetterWidths[i] * 2;
            }
        }
        addPrim(&gDrawBuffer->ot2[4], &gPickBack[gBufferIndex].sprite);
        addPrim(&gDrawBuffer->ot2[4], &gPickBack[gBufferIndex].mode);
        partyMenuDrawWindow(&gDrawBuffer->ot2[1], 0);
        partyMenuDrawWindow(&gDrawBuffer->ot2[1], 1);
        partyMenuDrawWindow(&gDrawBuffer->ot2[1], 2);
        if (gPickCharacter == 0xFF) {
            partyMenuDrawNumber(0, 0, 114, 46, gDrawBuffer->ot2);
            partyMenuDrawNumber(0, 1, 186, 46, gDrawBuffer->ot2);
            partyMenuDrawNumber(0, 2, 130, 57, gDrawBuffer->ot2);
            partyMenuDrawNumber(0, 3, 230, 57, gDrawBuffer->ot2);
            partyMenuDrawNumber(0, 4, 130, 69, gDrawBuffer->ot2);
            partyMenuDrawNumber(0, 5, 230, 69, gDrawBuffer->ot2);
            partyMenuDrawNumber(0, 6, 130, 81, gDrawBuffer->ot2);
            partyMenuDrawNumber(0, 7, 230, 81, gDrawBuffer->ot2);
        } else {
            partyMenuDrawNumber(gSave.chars[gPickCharacter].hp, 0, 114, 46, gDrawBuffer->ot2);
            partyMenuDrawNumber(gSave.chars[gPickCharacter].maxHp, 1, 186, 46, gDrawBuffer->ot2);
            partyMenuDrawNumber(gSave.chars[gPickCharacter].strength, 2, 130, 57, gDrawBuffer->ot2);
            partyMenuDrawNumber(gSave.chars[gPickCharacter].accuracy, 3, 230, 57, gDrawBuffer->ot2);
            partyMenuDrawNumber(gSave.chars[gPickCharacter].resistance, 4, 130, 69, gDrawBuffer->ot2);
            partyMenuDrawNumber(gSave.chars[gPickCharacter].agility, 5, 230, 69, gDrawBuffer->ot2);
            partyMenuDrawNumber(gSave.chars[gPickCharacter].magic, 6, 130, 81, gDrawBuffer->ot2);
            partyMenuDrawNumber(gSave.chars[gPickCharacter].magicResistance, 7, 230, 81, gDrawBuffer->ot2);
        }
        partyMenuListRun(gDrawBuffer->ot2);
        drawAndVblankWait();
        PutDrawEnv(&gDrawBuffer->draw);
        PutDispEnv(&gDrawBuffer->disp);
        SetDispMask(1);
        if (gPickState == -1) {
            break;
        }
        DrawOTag(&gDrawBuffer->ot2[7]);
    }
    drawAndVblankWait();
    memFree(gPickPortraits[0]);
    memFree(gPickPortraits[1]);
    memFree(gPickPartyPortraits[0]);
    memFree(gPickPartyPortraits[1]);

    vramLoad(0x380, 0, 0x80, 0x100, savedVram);
    memFree(savedVram);
    fileSetDirectory(5);
    for (i = 0, j = 0; i < 3; i++) {
        tmp[i] = 0xFF;
        if (gParty[i] != 0xFF) {
            tmp[j++] = gParty[i];
        }
    }
    for (i = 0; i < 3; i++) {
        gParty[i] = tmp[i];
    }
    for (i = 0; i < 3; i++) {
        if (gParty[i] == 0xFF) {
            break;
        }
        partyModelLoad(gParty[i], i);
        filesWait(0);
        *(ModelData *)gCharSlots[gLoadingSlot].model = *(ModelData *)gPartyModelFiles[gLoadingSlot];
        memFree(gPartyModelFiles[gLoadingSlot]);
        imageClutLoad(gPartyMotionFiles[gLoadingSlot], gCharSlots[gLoadingSlot].x, gCharSlots[gLoadingSlot].y, gCharSlots[gLoadingSlot].clutX, gCharSlots[gLoadingSlot].clutY);
        memFree(gPartyMotionFiles[gLoadingSlot]);
        partyModelReady(gLoadingSlot);
        gPartyModelLoading = 0;
        partyObjectStart(gLoadingCharacter);
        partyPlaceBeside();
    }
    brightness = 0;
    areaThirdFileLoad(gArea);
    for (; brightness < 0x41; brightness++) {
        screenBufferSwap();
        ClearOTagR(gDrawBuffer->ot2, 8);
        setRGB0(&gPickFade[gBufferIndex], 8, 8, 8);
        addPrim(gDrawBuffer->ot2, &gPickFade[gBufferIndex]);
        addPrim(gDrawBuffer->ot2, &gPickFadeModes[gBufferIndex]);
        drawAndVblankWait();
        PutDrawEnv(&gDrawBuffer->draw);
        PutDispEnv(&gDrawBuffer->disp);
        DrawOTag(&gDrawBuffer->ot2[7]);
    }
    drawAndVblankWait();

    SetDispMask(0);
    vramClear(0, 0, 0x280, 0xE0);
    vramClear(0, 0x100, 0x280, 0xE0);
    gRepeatMask = 0;
    gPartyScreenOpen = 0;
    while (areaThirdFileReady() == -1) {
    }
    SetSpad(0x1F8003FC);
    areaTexturesLoad();
    ResetSpad();
    packetBuffersMake(0x1C000, 0);
    SetGeomOffset(0xA0, 0x78);
    SetGeomScreen(0x80);
    fieldFrameBegin();
    screenBuffersInit();
    gFieldLeader = fieldLeader;
    fadeOutToBlack(0);
    fadeInFromBlack(0x20);
}
