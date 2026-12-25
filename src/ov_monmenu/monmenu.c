#include "field.h"

/* A screen for choosing three monsters: three slots, a list of names to scroll through and the
 * models of the chosen ones. The names are drawn over a running picture (BreakDraw). */

/* The list of names, in memory from memAlloc. */
typedef struct {
    DR_MODE mode0, mode1;
    RECT tw0, tw1;
    SPRT letters[0x60C];      /* 0x28, 12 for each name */
    TILE tiles[2];            /* 0x7918 */
    RECT clip[2];             /* 0x7938, where the list shows, for each buffer */
    RECT screen[2];           /* 0x7948 */
    u8 image[0x60];           /* 0x7958, a letter being made */
    s16 x, y;                 /* 0x79B8 */
    s16 penX, penY;           /* 0x79BC, where the next letter goes */
    s16 w, h;                 /* 0x79C0, in letters */
    s16 vramX, vramY;         /* 0x79C4, where its image goes */
    s16 count;                /* 0x79C8 */
    u16 column;               /* 0x79CA, four letters share a palette row */
    s16 vramLeft, h79CE;      /* 0x79CC */
    u8 *text;                 /* 0x79D0 */
    s32 w79D4;
} NameList;

/* A background picture: texture page, sprite, texture window. */
typedef struct {
    DR_MODE mode;
    SPRT sprite;
    RECT tw;
    u8 pad28[8];
    DR_TWIN twin;             /* 0x30, back to the whole texture page */
    RECT twEnd;
} Background;

/* addPrim, but with the top byte of the address cut off first, which gives other code */
#define addPrimMasked(ot, p) { setaddr(p, getaddr(ot)); setaddr(ot, (u32)(p) & 0xFFFFFF); }

typedef struct { SPRT s[12]; } NameRow;
typedef struct { SPRT s[252]; } NamePage;

extern u8 gMonsterParty[];           /* the choice, for the save data */
extern u8 gMonsterChoiceRow;             /* which row of three in gMonsterChoices */
extern u16 gMonsterChoices[9];         /* the three chosen (place in the list) of each, 0xFF: none */

extern s16 gMonsterFiles[][2];       /* for each monster: files, scale */
extern s32 gMonsterUnused1004;
extern s32 gMonsterVblankCall[];
extern s32 gMonsterAngle;            /* angle */
extern s32 gMonsterUnused1014;
extern NameList *gNameList;
extern u16 gMonsterList[];          /* monsters in the list, 0xFFFF: none, 0x8000: taken */
extern u8 gMonsterNameWidths[];           /* width of each name */
extern u8 gMonsterLetterWidths[];           /* width of each letter */
extern u32 *gMonsterPackets[2];        /* packet memory */
extern u32 *gMonsterNextPacket;           /* next free packet */
extern s32 gMonsterBuffer;            /* buffer being filled */
extern u32 gMonsterOts[][4];       /* ordering tables */
extern u16 gMonsterChosen[];          /* place in the list of the three chosen, 0xFF: none */
extern u16 gMonsterLoaded[];          /* the same, for the models loaded */
extern u16 gMonsterOfModel[];          /* monsters of the models */
extern POLY_FT4 gMonsterCursor[2];    /* cursor */
extern TILE gMonsterFade[];         /* fade */
extern DR_MODE gMonsterFadeModes[];
extern s32 gMonsterUnused18CC;
extern s32 gMonsterUnused18D0;
extern Background gMonsterBackLeft[2] asm("gMonsterBackLeftPic-0xC");
extern Background gMonsterBackList[2] asm("gMonsterBackListPic-0xC");
extern DR_AREA gMonsterListAreas[];
extern RECT gMonsterListRects[];
extern DR_OFFSET gMonsterListOffsets[];
extern DR_ENV gMonsterListEnvs[];
extern DVECTOR gMonsterListOrigins[];
extern s32 gMonsterScroll;            /* scrolling: 1 down, 2 up */
extern s32 gMonsterChoosing;            /* 0: choosing a slot, 1: a monster */
extern s32 gMonsterSlot;            /* slot */
extern s32 gMonsterColumn;            /* cursor column */
extern s32 gMonsterRow;            /* cursor row on the screen */
extern s32 gMonsterScrolled;            /* pixels scrolled */
extern s32 gMonsterTopRow;            /* first row on the screen */
extern s32 gMonsterLeave;            /* leave */
extern s16 gMonsterPictureOn;            /* show the picture */
extern s32 gMonsterLoading;            /* a model is being loaded */
extern u8 gMonsterHasActor[];           /* slot has an actor */
extern u8 gMonsterModelReady[];           /* its model is ready */
extern Actor *gMonsterActors[];
extern void *gMonsterModelFiles[];        /* model files */
extern void *gMonsterTextureFiles[];        /* texture files */
extern FileLoad gMonsterLoads[];
extern s32 gMonsterLoadPlace;            /* place in the list of the model to load */
extern s32 gMonsterLoadSlot;            /* and its slot */
extern MATRIX gMonsterMatrix;
extern volatile s32 gMonsterBufferShown;   /* buffer shown */

void monsterMenuControl(void);
void monsterMenuRun(void);

/* The cursor: frame n of the animation. */
void monsterDrawCursor(s32 x, s32 y, u32 *ot, s32 i, s32 n) {
    POLY_FT4 *poly;
    POLY_FT4 *b = gMonsterCursor;

    poly = &b[i];
    y += 4;
    setXYWH(poly, x, y, 8, 8);
    poly->u0 = 0x80;
    poly->v0 = n * 12 - 0x80;
    poly->u1 = 0x88;
    poly->v1 = n * 12 - 0x80;
    poly->u2 = 0x80;
    poly->v2 = n * 12 - 0x73;
    poly->u3 = 0x88;
    poly->v3 = n * 12 - 0x73;
    addPrim(ot, poly);
}

/* The packets of the cursor. */
void monsterCursorMake(void) {
    POLY_FT4 *poly = gMonsterCursor;

    SetPolyFT4(poly);
    setRGB0(poly, 0x80, 0x80, 0x80);
    poly->clut = GetClut(0x100, 0xF4);
    poly->tpage = GetTPage(0, 0, 0x3A0, 0x80);
    poly[1] = poly[0];
}

/* Switch to the other packet memory and ordering table. */
void monsterPacketsSwap(void) {
    gMonsterBuffer = (gMonsterBuffer + 1) & 1;
    gMonsterNextPacket = gMonsterPackets[gMonsterBuffer];
    ClearOTag(gMonsterOts[gMonsterBuffer], 4);
}

/* Memory for a packet of this size. */
void *monsterPacketAlloc(s32 size) {
    u32 *packet = gMonsterNextPacket;

    gMonsterNextPacket = packet + size / 4;
    return packet;
}

/* Is this monster still free? */
s32 monsterIsFree(s32 monster) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (gMonsterChoices[i] == monster) {
            return 0;
        }
    }
    for (i = 0; i < 3; i++) {
        if (gMonsterChosen[i] == monster) {
            return 0;
        }
    }
    return 1;
}

/* Memory and packets of the list, which monsters are in it (a bit for each in story[0x1F0...]), and the first three that are free are chosen. */
void monsterListSetUp(s32 x, s32 y, s32 w, s32 h) {
    s32 i, j, n, b;
    u32 k;

    monsterCursorMake();
    gMonsterPackets[0] = memAlloc(0x5000, 0, 2);
    gMonsterPackets[1] = memAlloc(0x5000, 0, 2);
    gNameList = memAlloc(0x79D8, 0, 2);
    n = 0xFFFF;
    for (i = 0x83; i >= 0; i--) {
        gMonsterList[i] = n;
    }
    i = n = b = 0;
    for (; i < 16; i++) {
        k = gSave.story[i + 0x1F0];
        for (j = 15; j >= 0; j--) {
            if (k & 1) {
                gMonsterList[n] = b;
                n++;
            }
            k >>= 1;
            b++;
        }
        if (n >= 0x82) {
            break;
        }
    }
    for (i = gMonsterChoiceRow * 3; i < 9; i++) {
        gMonsterChoices[i] = 0xFF;
    }
    for (i = 0; i < 3; i++) {
        gMonsterChosen[i] = 0xFF;
        gMonsterLoaded[i] = 0xFE;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 0x81; j++) {
            if (gMonsterList[j] != 0xFFFF && monsterIsFree(j)) {
                gMonsterChosen[i] = j;
                gMonsterList[j] |= 0x8000;
                break;
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if (gMonsterChoices[i] != 0xFF) {
            gMonsterList[gMonsterChoices[i]] |= 0x8000;
        }
    }
    gNameList->penX = x;
    gNameList->penY = y;
    gNameList->x = x;
    gNameList->y = y;
    gNameList->w = w;
    gNameList->h = h;
    gNameList->count = 0;
    gNameList->vramLeft = 0x280;
    gNameList->vramX = 0x280;
    gNameList->vramY = 0;
    gNameList->column = 0;
    gNameList->tw0.x = 0;
    gNameList->tw0.y = 0;
    gNameList->tw0.w = 0xFF;
    gNameList->tw0.h = 0xFF;
    gNameList->tw1.x = 0;
    gNameList->tw1.y = 0;
    gNameList->tw1.w = 0xFF;
    gNameList->tw1.h = 0xFF;
    SetDrawMode(&gNameList->mode0, 0, 0, GetTPage(0, 0, 0x280, 0), &gNameList->tw0);
    SetDrawMode(&gNameList->mode1, 1, 0, GetTPage(0, 0, 0x280, 0), &gNameList->tw1);
    gNameList->clip[0].x = x;
    gNameList->clip[0].y = y;
    gNameList->clip[0].w = w * 12;
    gNameList->clip[0].h = h * 13;
    gNameList->clip[1].x = x + 0x140;
    gNameList->clip[1].y = y;
    gNameList->clip[1].w = w * 12;
    gNameList->clip[1].h = h * 13;
    gNameList->screen[0].x = 0;
    gNameList->screen[0].y = 0;
    gNameList->screen[0].w = 0x140;
    gNameList->screen[0].h = 0xE0;
    gNameList->screen[1].x = 0x140;
    gNameList->screen[1].y = 0;
    gNameList->screen[1].w = 0x140;
    gNameList->screen[1].h = 0xE0;
    rectClip(&gNameList->clip[0], &gNameList->screen[0]);
    rectClip(&gNameList->clip[1], &gNameList->screen[1]);
    SetTile(&gNameList->tiles[0]);
    gNameList->tiles[0].r0 = 0;
    gNameList->tiles[0].g0 = 0;
    gNameList->tiles[0].b0 = 0;
    gNameList->tiles[0].x0 = gNameList->clip[0].x;
    gNameList->tiles[0].y0 = gNameList->clip[0].y;
    gNameList->tiles[0].w = gNameList->clip[0].w;
    gNameList->tiles[0].h = gNameList->clip[0].h;
    gNameList->tiles[1] = gNameList->tiles[0];
    SetTile(&gMonsterFade[0]);
    gMonsterFade[0].r0 = 0xFF;
    gMonsterFade[0].g0 = 0xFF;
    gMonsterFade[0].b0 = 0xFF;
    gMonsterFade[0].x0 = 0;
    gMonsterFade[0].y0 = 0;
    gMonsterFade[0].w = 0x140;
    gMonsterFade[0].h = 0xE0;
    SetSemiTrans(&gMonsterFade[0], 1);
    gMonsterFade[1] = gMonsterFade[0];
    SetDrawMode(&gNameList->mode1, 1, 0, GetTPage(0, 0, 0x280, 0), &gNameList->tw1);
    SetDrawMode(&gMonsterFadeModes[0], 0, 0, GetTPage(2, 0, 0, 0), 0);
    SetDrawMode(&gMonsterFadeModes[1], 0, 0, GetTPage(2, 0, 0, 0), 0);
    gMonsterUnused18CC = 0;
    gMonsterUnused18D0 = 0xF8;
    for (j = 0; j < 0x60C; j++) {
        SetSprt(&gNameList->letters[j]);
        (gNameList->letters + j)->r0 = 0x80;
        (gNameList->letters + j)->g0 = 0x80;
        (gNameList->letters + j)->b0 = 0x80;
        gNameList->letters[j].w = gNameList->letters[j].h = 11;
    }
    SetSprt(&gMonsterBackLeft[0].sprite);
    setRGB0(&gMonsterBackLeft[0].sprite, 0x80, 0x80, 0x80);
    gMonsterBackLeft[0].sprite.u0 = gMonsterBackLeft[0].sprite.v0 = 0;
    gMonsterBackLeft[0].sprite.x0 = 0;
    gMonsterBackLeft[0].sprite.y0 = 0;
    gMonsterBackLeft[0].sprite.w = 0x280;
    gMonsterBackLeft[0].sprite.h = 0xDC;
    gMonsterBackLeft[0].sprite.clut = GetClut(0x380, 0xC0);
    {
        Background *background = &gMonsterBackLeft[1];

        background->sprite = gMonsterBackLeft[0].sprite;
    }
    setRECT(&gMonsterBackLeft[0].tw, 0, 0x80, 0x40, 0x40);
    setRECT(&gMonsterBackLeft[1].tw, 0, 0x80, 0x40, 0x40);
    SetDrawMode(&gMonsterBackLeft[0].mode, 0, 0, GetTPage(0, 0, 0x380, 0x80), &gMonsterBackLeft[0].tw);
    SetDrawMode(&gMonsterBackLeft[1].mode, 0, 0, GetTPage(0, 0, 0x380, 0x80), &gMonsterBackLeft[1].tw);
    setRECT(&gMonsterBackLeft[0].twEnd, 0, 0, 0xFF, 0xFF);
    setRECT(&gMonsterBackLeft[1].twEnd, 0, 0, 0xFF, 0xFF);
    SetTexWindow(&gMonsterBackLeft[0].twin, &gMonsterBackLeft[0].twEnd);
    SetTexWindow(&gMonsterBackLeft[1].twin, &gMonsterBackLeft[1].twEnd);
    SetSprt(&gMonsterBackList[0].sprite);
    setRGB0(&gMonsterBackList[0].sprite, 0x80, 0x80, 0x80);
    gMonsterBackList[0].sprite.x0 = gNameList->clip[0].x;
    gMonsterBackList[0].sprite.y0 = gNameList->clip[0].y;
    gMonsterBackList[0].sprite.u0 = gMonsterBackList[0].sprite.v0 = 0;
    gMonsterBackList[0].sprite.w = gNameList->clip[0].w;
    gMonsterBackList[0].sprite.h = gNameList->clip[0].h;
    gMonsterBackList[0].sprite.clut = GetClut(0x380, 0xC0);
    {
        Background *background = &gMonsterBackList[1];

        background->sprite = gMonsterBackList[0].sprite;
    }
    setRECT(&gMonsterBackList[0].tw, 0, 0x80, 0x40, 0x40);
    setRECT(&gMonsterBackList[1].tw, 0, 0x80, 0x40, 0x40);
    SetDrawMode(&gMonsterBackList[0].mode, 0, 0, GetTPage(0, 0, 0x380, 0x80), &gMonsterBackList[0].tw);
    SetDrawMode(&gMonsterBackList[1].mode, 0, 0, GetTPage(0, 0, 0x380, 0x80), &gMonsterBackList[1].tw);
    setRECT(&gMonsterBackList[0].twEnd, 0, 0, 0xFF, 0xFF);
    setRECT(&gMonsterBackList[1].twEnd, 0, 0, 0xFF, 0xFF);
    SetTexWindow(&gMonsterBackList[0].twin, &gMonsterBackList[0].twEnd);
    SetTexWindow(&gMonsterBackList[1].twin, &gMonsterBackList[1].twEnd);
}

/* Make the letters of the next name, 12 places; returns its width. */
s32 monsterNameMake(void) {
    RECT r;
    s32 sum = 0;
    s32 i, j, n;
    Glyph *g;
    u8 *t;

    for (i = 0; i < 12; i++) {
        n = 0;
        if (!(gNameList->column & 3)) {
            for (j = 0; j < 0x60; j++) {
                gNameList->image[j] = 0;
            }
        }
        if (*gNameList->text < 0x20) {
            g = gFieldFont;
        } else {
            s32 k = *gNameList->text - 0x20;
            t = gLetterWidths;
            g = &gFieldFont[k];
            n = t[k];
            gNameList->text++;
            sum += n;
        }
        glyphToPicture(gNameList->image, g, gNameList->column & 3);
        r.x = gNameList->vramX;
        r.y = gNameList->vramY;
        r.w = 4;
        r.h = 12;
        LoadImage(&r, gNameList->image);
        gNameList->letters[gNameList->count].u0 = gNameList->vramX * 4;
        gNameList->letters[gNameList->count].v0 = gNameList->vramY;
        gNameList->letters[gNameList->count].clut = GetClut(((gNameList->column & 3) << 4) | 0x380, 0xF8);
        gNameList->letters[gNameList->count].x0 = gNameList->penX;
        gNameList->letters[gNameList->count].y0 = gNameList->penY;
        gNameList->penX += n;
        if (!(++gNameList->column & 3)) {
            gNameList->vramX += 3;
        }
        if (gNameList->vramX > gNameList->vramLeft + 0x3B) {
            gNameList->vramX = gNameList->vramLeft;
            gNameList->vramY += 12;
        }
        gMonsterLetterWidths[gNameList->count] = n;
        gNameList->count++;
    }
    return sum;
}

/* All names, three in a row. */
void monsterNamesMake(void) {
    s32 i;

    monsterListSetUp(0x10, 0x80, 0x18, 6);
    for (i = 0; i < 42; i++) {
        gNameList->penX = 0x1C;
        gNameList->text = fieldTextGet(6, (u8)gMonsterList[i * 3]);
        gMonsterNameWidths[i * 3] = monsterNameMake();
        gNameList->penX = 0x7C;
        gNameList->text = fieldTextGet(6, (u8)gMonsterList[i * 3 + 1]);
        gMonsterNameWidths[i * 3 + 1] = monsterNameMake();
        gNameList->penX = 0xDC;
        gNameList->text = fieldTextGet(6, (u8)gMonsterList[i * 3 + 2]);
        gMonsterNameWidths[i * 3 + 2] = monsterNameMake();
        gNameList->penY += 13;
    }
}

/* Everything at the start. */
void monsterMenuReset(void) {
    gMonsterLeave = 0;
    gMonsterChoosing = 0;
    gMonsterScroll = 0;
    gMonsterSlot = 0;
    gMonsterColumn = 0;
    gMonsterRow = 0;
    gMonsterTopRow = 0;
    gMonsterScrolled = 0;
    gRepeatDelay = 0x14;
    gRepeatMask = 3;
    gHandFrame = 0;
}

/* The buttons: choose one of the three places, then a monster from the list. */
void monsterMenuControl(void) {
    s32 i, k;

    if (gMonsterLeave != 0) {
        return;
    }
    if (gMonsterChoosing == 0) {
        gMonsterUnused1004 = 0;
        if (gPressed & 0x8000) {
            menuSoundPlay(1);
            if (gMonsterSlot == 0) {
                gMonsterSlot = 2;
            } else {
                gMonsterSlot--;
            }
        }
        if (gPressed & 0x2000) {
            menuSoundPlay(1);
            if (gMonsterSlot != 2) {
                gMonsterSlot++;
            } else {
                gMonsterSlot = 0;
            }
        }
        if (gJustPressed & 0x20) {
            menuSoundPlay(8);
            gMonsterChoosing = 1;
        }
        if (gJustPressed & 0x40) {
            menuSoundPlay(8);
            gMonsterLeave = gMonsterUnused18CC = 1;
            for (k = 0; k < 3; k++) {
                gMonsterChoices[k + gMonsterChoiceRow * 3] = gMonsterChosen[k];
                gMonsterParty[k] = gMonsterList[gMonsterChosen[k]];
            }
        }
    } else {
        gRepeatMask = 3;
        for (i = 0; i < 2; i++) {
            switch (gMonsterScroll) {
            case 0:
                if ((gPressed & 0x8000) && i == 0) {
                    if (gMonsterColumn != 0) {
                        menuSoundPlay(1);
                        gMonsterColumn--;
                    } else if (gMonsterTopRow != 0) {
                        menuSoundPlay(1);
                        gMonsterColumn = 2;
                        goto up;
                    } else if (gMonsterRow != 0) {
                        menuSoundPlay(1);
                        gMonsterColumn = 2;
                        gMonsterRow--;
                    }
                }
                if ((gPressed & 0x2000) && i == 0) {
                    if (gMonsterColumn != 2) {
                        menuSoundPlay(1);
                        gMonsterColumn++;
                    } else if (gMonsterTopRow != 0x24) {
                        menuSoundPlay(1);
                        gMonsterColumn = 0;
                        goto down;
                    } else if (gMonsterRow != 5) {
                        menuSoundPlay(1);
                        gMonsterColumn = 0;
                        gMonsterRow++;
                    }
                }
                if (gPressed & 0x4000) {
                down:
                    if (gMonsterRow == 5) {
                        if (gMonsterTopRow < 0x24) {
                            menuSoundPlay(1);
                            gMonsterScroll = 1;
                            goto one;
                        }
                    } else {
                        menuSoundPlay(1);
                        gPressed = 0;
                        if (i == 0) {
                            gMonsterRow++;
                        }
                    }
                }
                if (gPressed & 0x1000) {
                up:
                    if (gMonsterRow == 0) {
                        if (gMonsterTopRow != 0) {
                            menuSoundPlay(1);
                            gMonsterTopRow--;
                            gMonsterScrolled = 0xC;
                            gMonsterScroll = 2;
                            goto two;
                        }
                    } else {
                        menuSoundPlay(1);
                        gPressed = 0;
                        if (i == 0) {
                            gMonsterRow--;
                        }
                    }
                }
                break;
            case 1:
            one:
                gMonsterScrolled++;
                if (gMonsterScrolled >= 0xD) {
                    gMonsterScrolled = 0;
                    gMonsterScroll = 0;
                    gMonsterTopRow++;
                } else {
                    gRepeatMask = 0;
                }
                break;
            case 2:
            two:
                if (gMonsterScrolled <= 0) {
                    gMonsterScrolled = 0;
                    gMonsterScroll = 0;
                } else {
                    gRepeatMask = 0;
                }
                gMonsterScrolled--;
                break;
            }
        }
        if (gMonsterScroll == 0) {
            if (gJustPressed & 0x20) {
                if ((gMonsterList[gMonsterColumn + gMonsterRow * 3 + gMonsterTopRow * 3] & 0x8000) == 0) {
                    menuSoundPlay(8);
                    gMonsterList[gMonsterChosen[gMonsterSlot]] &= 0xFF;
                    gMonsterChosen[gMonsterSlot] = gMonsterColumn + (gMonsterTopRow + gMonsterRow) * 3;
                    gMonsterList[gMonsterChosen[gMonsterSlot]] |= 0x8000;
                } else {
                    menuSoundPlay(0x18);
                }
            }
            if (gJustPressed & 0x40) {
                menuSoundPlay(8);
                gMonsterChoosing = 0;
            }
        }
    }
}

/* At each vertical blank: stop what the GPU draws, draw the names and the cursor, then let it go on (so the list is smooth even when the models are slow). */
void monsterMenuVblank(void) {
    DRAWENV env;
    RECT unused; /* FAKE: unused stack slot */
    RECT *r;
    DVECTOR *origin;
    s32 buf;
    s32 ret;
    u32 *ot;
    s32 i, j, k, n, x, y, t, u;
    DVECTOR *origins;
    s32 monsterBuffer;
    DR_AREA *area;
    DR_ENV *drawEnv;
    SPRT *sprite, *b;
    DR_AREA *areaBack;
    DR_MODE *mode;

    ret = BreakDraw();
    if (ret == -1) {
        return;
    }
    monsterPacketsSwap();
    ot = gMonsterOts[gMonsterBuffer];
    if (++gHandFrame >= 0x28) {
        gHandFrame = 0;
    }
    while (IsIdleGPU(1) == 1);
    if (gPictureReady) {
        PutDrawEnv(&gDrawBuffer->draw);
        PutDispEnv(&gDrawBuffer->disp);
        gMonsterBufferShown = gBufferIndex;
        gPictureReady = 0;
        SetDispMask(gMonsterPictureOn);
    }
    while (IsIdleGPU(1) == 1);
    GetDrawEnv(&env);
    SetDrawEnv(&gMonsterListEnvs[gMonsterBuffer], &env);
    monsterBuffer = gMonsterBuffer;
    area = &gMonsterListAreas[monsterBuffer];
    drawEnv = &gMonsterListEnvs[monsterBuffer];
    r = &gMonsterListRects[monsterBuffer];
    origins = gMonsterListOrigins;
    origin = &origins[monsterBuffer];
    addPrim(ot, drawEnv);
    buf = 1 - gMonsterBufferShown;
    r->x = buf * 320;
    r->y = 0;
    r->w = 0x140;
    r->h = 0xE0;
    origin->vx = buf * 320;
    origin->vy = 0;
    SetDrawArea(area, r);
    SetDrawOffset(&gMonsterListOffsets[gMonsterBuffer], (u16 *)&gMonsterListOrigins[gMonsterBuffer]);
    y = 100;
    if (gMonsterChoosing) {
        monsterDrawCursor(gNameList->x + gMonsterColumn * 96, gNameList->y + gMonsterRow * 13 - 2, ot, gMonsterBuffer, gHandFrame >> 3);
    } else {
        s32 cursorX = gMonsterSlot * 96 + 0x10;

        cursorX = cursorX - (gMonsterNameWidths[gMonsterChosen[gMonsterSlot]] >> 1) + 0x22;
        monsterDrawCursor(cursorX, y - 2, ot, gMonsterBuffer, gHandFrame >> 3);
    }
    for (i = 0; i < 3; i++) {
        x = i * 96 + 0x16;
        sprite = monsterPacketAlloc(0xF0);
        b = monsterPacketAlloc(0xF0);
        if (gMonsterChosen[i] != 0xFF) {
            s32 letterAt;
            letterAt = gMonsterChosen[i] * 12;
            *(NameRow *)sprite = *(NameRow *)&gNameList->letters[gMonsterChosen[i] * 12];
            *(NameRow *)b = *(NameRow *)&gNameList->letters[gMonsterChosen[i] * 12];
            t = 0x2A - (gMonsterNameWidths[gMonsterChosen[i]] >> 1);
            u = t + 1;
            for (j = 0; j < 12; j++) {
                sprite->x0 = x + t;
                sprite->y0 = y;
                b->x0 = x + u;
                b->y0 = y + 1;
                if (gMonsterSlot == i) {
                    sprite->r0 = 0x80;
                    sprite->g0 = 0x50;
                    sprite->b0 = 0x28;
                }
                addPrimMasked(ot, sprite);
                sprite++;
                b->r0 = 0;
                b->g0 = 0;
                b->b0 = 0;
                addPrimMasked(ot, b);
                b++;
                {
                    u8 w = gMonsterLetterWidths[letterAt];
                    x += w;
                    letterAt++;
                }
            }
        }
    }
    areaBack = monsterPacketAlloc(0xC);
    SetDrawArea(areaBack, &gNameList->screen[buf]);
    addPrim(ot, areaBack);
    sprite = monsterPacketAlloc(0x13B0);
    b = monsterPacketAlloc(0x13B0);
    *(NamePage *)sprite = *(NamePage *)&gNameList->letters[gMonsterTopRow * 3 * 12];
    *(NamePage *)b = *(NamePage *)&gNameList->letters[gMonsterTopRow * 3 * 12];
    for (k = 0; k < 21; k++) {
        for (i = 0; i < 12; i++) {
            sprite->y0 -= gMonsterTopRow * 13 + gMonsterScrolled;
            if (gMonsterList[gMonsterTopRow * 3 + k] & 0x8000) {
                sprite->r0 = 0x80;
                sprite->g0 = 0;
                sprite->b0 = 0;
            }
            if (gMonsterChoosing && gMonsterColumn + gMonsterRow * 3 == k) {
                sprite->r0 = 0x80;
                sprite->g0 = 0x50;
                sprite->b0 = 0x28;
            }
            addPrim(ot, sprite);
            sprite++;
        }
    }
    for (k = 0; k < 252; k++) {
        b->x0++;
        b->y0++;
        n = gMonsterTopRow;
        b->y0 -= gMonsterScrolled + n * 13;
        b->r0 = 0;
        b->g0 = 0;
        b->b0 = 0;
        addPrim(ot, b);
        b++;
    }
    mode = monsterPacketAlloc(0xC);
    *mode = gNameList->mode0;
    addPrim(ot, mode);
    areaBack = monsterPacketAlloc(0xC);
    SetDrawArea(areaBack, &gNameList->clip[buf]);
    addPrim(ot, areaBack);
    sprite = monsterPacketAlloc(0xC);
    *(DR_MODE *)sprite = gNameList->mode1;
    addPrim(ot, sprite);
    {
        DR_TWIN *twin = monsterPacketAlloc(0xC);
        *twin = *(DR_TWIN *)((u32)&gMonsterBackList->twin + buf * sizeof(Background));
        addPrim(ot, twin);
    }
    sprite = monsterPacketAlloc(0x14);
    *sprite = *(SPRT *)((u32)&gMonsterBackList->sprite + buf * sizeof(Background));
    addPrim(ot, sprite);
    mode = monsterPacketAlloc(0xC);
    *mode = gMonsterBackList[buf].mode;
    addPrim(ot, mode);
    {
        s32 monsterBuffer = gMonsterBuffer;

        addPrim(ot, &gMonsterListOffsets[monsterBuffer]);
        addPrim(ot, &gMonsterListAreas[monsterBuffer]);
    }
    while (IsIdleGPU(1) == -1);
    ContinueDraw(ot, ret);
    if (PadChkVsync()) {
        controllersRead();
        fieldButtonsRead();
    }
    monsterMenuControl();
}

/* When its files are there: make the monster. */
void monsterModelArrived(void) {
    if (filesWait(1) == 0 && gMonsterLoading != 0) {
        filesWait(0);
        imagesLoad(gMonsterTextureFiles[gMonsterLoadSlot], 1, gMonsterLoadSlot * 64 + 0x240, 0x100, 1, 0, gMonsterLoadSlot * 2 + 0xE8);
        DrawSync(0);
        memFree(gMonsterTextureFiles[gMonsterLoadSlot]);
        actorFileToPointers(gMonsterModelFiles[gMonsterLoadSlot]);
        gMonsterActors[gMonsterLoadSlot] = actorCreate(gMonsterModelFiles[gMonsterLoadSlot], 0);
        actorClearFlags(gMonsterActors[gMonsterLoadSlot], ACTOR_SHADOW);
        actorSetTexture(gMonsterActors[gMonsterLoadSlot], 1, 0, (s16)(gMonsterLoadSlot * 64 + 0x240), 0x100);
        actorSetClut(gMonsterActors[gMonsterLoadSlot], 0, (s16)(gMonsterLoadSlot * 2 + 0xE8));
        actorMoveUvDown(gMonsterActors[gMonsterLoadSlot]);
        actorSetMotionSpeed(gMonsterActors[gMonsterLoadSlot], 0x80);
        actorStartMotion(gMonsterActors[gMonsterLoadSlot], 1, 0);
        actorUpdateMotion(gMonsterActors[gMonsterLoadSlot]);
        gMonsterHasActor[gMonsterLoadSlot] = 1;
        gMonsterModelReady[gMonsterLoadSlot] = 1;
        gMonsterLoading = 0;
    }
}

/* Is the file of a model small enough? Nothing calls it. */
s32 monsterModelFits(s32 model) {
    fileSetDirectory(0xE);
    return fileSize((model * 3) + 0xC3) <= 0xFFFF;
}

/* Load the monster that was chosen. */
void monsterModelLoad(void) {
    s32 n;

    if (gMonsterHasActor[gMonsterLoadSlot] != 0) {
        DrawSync(0);
        actorFree(gMonsterActors[gMonsterLoadSlot]);
    }
    fileSetDirectory(0xE);
    gMonsterOfModel[gMonsterLoadSlot] = (u8)gMonsterList[gMonsterLoadPlace];
    n = gMonsterFiles[(u8)gMonsterList[gMonsterLoadPlace]][0] * 3;
    gMonsterLoads[0].file = n + 2;
    gMonsterLoads[0].dst = gMonsterTextureFiles[gMonsterLoadSlot] = memAlloc(fileSize(n + 2), 1, 2);
    gMonsterLoads[1].file = n + 3;
    gMonsterLoads[1].dst = gMonsterModelFiles[gMonsterLoadSlot];
    gMonsterLoads[2].file = 0;
    gMonsterLoads[2].dst = 0;
    fileListLoad(gMonsterLoads, 0);
    gMonsterLoading = 1;
    fileSetDirectory(5);
}

/* Load the first one that is not the one that was chosen. */
void monsterModelLoadChanged(void) {
    s32 i;

    monsterModelArrived();
    if (filesWait(1) == 0 && gMonsterLoading != 1) {
        for (i = 0; i < 3; i++) {
            s32 v = gMonsterChosen[i];

            if (v != gMonsterLoaded[i] && v != 0xFF) {
                filesWait(0);
                gMonsterModelReady[i] = 0;
                gMonsterLoadPlace = gMonsterLoaded[i] = v;
                gMonsterLoadSlot = i;
                monsterModelLoad();
                break;
            }
        }
    }
}

/* Draw the three monsters. */
void monsterModelsDraw(void) {
    SVECTOR r;
    MATRIX matrix;
    VECTOR t, scale;
    SVECTOR eye, target, b, upward;
    s32 i, z;

    gMonsterAngle += 0x10;
    RotMatrix_gte(&r, &gMonsterMatrix);
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    scale.vx = 0x1000;
    scale.vy = 0x1000;
    scale.vz = 0x1000;
    r.vx = 0x1000;
    r.vy = ((rsin(gMonsterAngle) << 7) >> 12) + 0x1000;
    r.vz = 0x1000;
    SetGeomOffset(0xA0, 0x70);
    target.vx = 0;
    target.vy = 0;
    target.vz = 0;
    b.vx = 0;
    b.vy = 0;
    b.vz = -0x1000;
    upward.vx = 0;
    upward.vy = 0x1000;
    upward.vz = 0;
    cameraLookAt(&gMonsterMatrix, &b, &target, &upward);
    gActorCamera = &gMonsterMatrix;
    SetGeomScreen(0x100);
    SetRotMatrix(&gMonsterMatrix);
    SetTransMatrix(&gMonsterMatrix);
    gFrames = 4;
    for (i = 0; i < 3; i++) {
        if (gMonsterModelReady[i] == 1) {
            RotMatrix_gte(&r, &matrix);
            scale.vx = gMonsterFiles[0][(gMonsterOfModel[i] * 2) | 1];
            scale.vy = gMonsterFiles[0][(gMonsterOfModel[i] * 2) | 1];
            scale.vz = gMonsterFiles[0][(gMonsterOfModel[i] * 2) | 1];
            gMonsterUnused1004 = 0;
            ScaleMatrix(&matrix, &scale);
            SetGeomOffset(i * 0x60 + 0x40, 0x70);
            actorSetMotionSpeed(gMonsterActors[i], (z = gFrames, z << 5));
            eye.vx = 0;
            eye.vy = 0;
            eye.vz = 0;
            t.vx = 0;
            t.vy = 0;
            t.vz = 0;
            actorSetPos(gMonsterActors[i], &t);
            actorSetRot(gMonsterActors[i], &eye);
            gParentMatrix = &matrix;
            scriptRun(gMonsterActors[i]);
            actorUpdateMotion(gMonsterActors[i]);
            actorBoneMatrices(gMonsterActors[i]);
            actorWorldMatrices(gMonsterActors[i]);
            gte_SetRotMatrix(gActorCamera);
            gte_SetTransMatrix(gActorCamera);
            actorSetDraw(gMonsterActors[i], actorDrawNormal);
            actorDraw(gMonsterActors[i], &gDrawBuffer->ot[2]);
        }
    }
    SetGeomOffset(0xA0, 0x78);
}

#define SetSpad(addr) __asm__ volatile("addu $8, %0, $0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\taddu $29, $8, $0" : : "r"(addr) : "$8", "memory")
#define ResetSpad() __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory")
/* The screen: set up, run it until three monsters are chosen and loaded, clean up. */
void monsterMenuRun(void) {
    RECT r;
    s32 x, y, i, t;

    DrawSync(0);
    VSync(0);
    SetDispMask(0);
    packetBuffersFree();
    packetBuffersMake(0x14000, 0);
    gMonsterUnused1014 = 0;
    gMonsterPictureOn = 0;
    screenBuffersInit();
    gMonsterLeave = 0;
    gMonsterLoading = 0;
    x = gLayerScroll[0];
    y = gLayerScroll[1];
    gField.flags[0] |= 1;
    gField.flags[0] &= ~2;
    gLayerScroll[0] = 0;
    gLayerScroll[1] = 0;
    gMonsterBufferShown = gBufferIndex;
    for (i = 0; i < 3; i++) {
        gMonsterOfModel[i] = 0;
        gMonsterHasActor[i] = 0;
        gMonsterModelReady[i] = 0;
        gMonsterModelFiles[i] = memAlloc(0x12000, 0, 2);
    }
    t = VSync(-1);
    monsterNamesMake();
    monsterMenuReset();
    DrawSync(0);
    VSync(0);
    vblankCallAdd(gMonsterVblankCall);
    gMonsterMenuRuns = 1;
    allocVertexBuffer(0x1000, 0);
    do {
        fieldFrameBegin();
        fieldResetCheck();
        addPrim(&gDrawBuffer->ot[0xFFE], &gMonsterBackLeft[gBufferIndex].twin);
        addPrim(&gDrawBuffer->ot[0xFFF], &gMonsterBackLeft[gBufferIndex].sprite);
        addPrim(&gDrawBuffer->ot[0xFFF], &gMonsterBackLeft[gBufferIndex].mode);
        SetSpad(0x1F8003FC);
        monsterModelsDraw();
        bgDraw(gDrawBuffer->ot);
        ResetSpad();
        DrawSync(0);
        while (VSync(-1) < t + 1) {
        }
        gPictureReady = 1;
        VSync(0);
        gMonsterPictureOn = 1;
        t = VSync(-1);
        ClearImage(&gDrawBuffer->draw.clip, 0, 0, 0);
        DrawOTag(&gDrawBuffer->ot[0xFFF]);
        DrawOTag(&gDrawBuffer->ot2[7]);
        monsterModelLoadChanged();
    } while (gMonsterLeave != 1 || gMonsterLoading != 0 || gMonsterModelReady[0] != 1 || gMonsterModelReady[1] != 1 || gMonsterModelReady[2] != 1);
    gPictureReady = 1;
    gMonsterPictureOn = 0;
    DrawSync(0);
    VSync(0);
    freeVertexBuffer();
    gMonsterMenuRuns = 0;
    vblankCallRemove(gMonsterVblankCall);
    VSync(0);
    DrawSync(0);
    r.x = 0;
    r.y = 0;
    r.w = 0x280;
    r.h = 0xE0;
    ClearImage(&r, 0, 0, 0);
    memFree(gMonsterPackets[0]);
    memFree(gMonsterPackets[1]);
    memFree(gNameList);
    for (i = 0; i < 3; i++) {
        if (gMonsterHasActor[i] != 0) {
            actorFree(gMonsterActors[i]);
        }
        memFree(gMonsterModelFiles[i]);
    }
    gLayerScroll[0] = x;
    gRepeatMask = 0;
    gRepeatDelay = 0x14;
    gLayerScroll[1] = y;
    gField.flags[0] &= ~1;
    gField.flags[0] |= 2;
    drawAndVblankWait();
    packetBuffersFree();
    packetBuffersMake(0x1C000, 0);
}
