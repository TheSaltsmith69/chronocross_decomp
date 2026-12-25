/* The results screen after a battle: money, elements and items found, how much the characters
 * grow, a new level star after a boss, and healing with the elements that are left. */
#include "battle.h"

/* What a level star brings, by the number of stars (table "grow data"). */
typedef struct {
    u8 battles;       /* how many battles count until the next star */
    u8 tenths;        /* how much of the next star's growth they bring on top of it */
    s16 points;       /* for each of those battles */
} GrowthStep;

/* The stats a character is heading for (table "lv99 data"). */
typedef struct { u16 hp; u8 strength, resistance, accuracy, agility, magic, magicResistance; } MostStats;

/* How a member of the party has grown. */
typedef struct {
    double d[7];
    u16 learned[8];   /* 0x38, new places in the grid, a row for each level */
} Growth;

typedef struct { u8 pad0[10]; u8 icon, flags; } ItemInfo;

/* the main EXE */
extern u8 *programPlace;
extern u8 gTextArchive[];                       /* archive of texts */
extern u8 gHealTried; /* only set */
extern Resource *gResultPictures, *gResultFont;
extern void *gPartyModel0, *gPartyModel1, *gPartyModel2, *gMonsterModelMemory;
extern u8 gFieldBattle;
extern u32 gSaveGrowthPoints;                        /* gSave.growthPoints */
extern s16 gSaveStars;                        /* gSave.stars, the stars */
extern Actor *gMonsterActor0, *gMonsterActor1, *gMonsterActor2, *gMonsterActor3, *gMonsterActor4, *gMonsterActor5;
double sqrt(double);
double __adddf3(double, double);
void areaLoadAfterBattle(void);
void controllerClear(void *);
void clearFinders(void);
void taskMemoryMake(s32, s32);
void taskMemoryFree(void);
void memSetStart(void *);
void instructionCacheClear(void);

/* the battle */
extern u8 gEquipmentBit2;
extern void *gEncounterFile;
void actorTaskEndAll(void);

/* own data */
extern s32 gMoneyFound;                        /* money found */
extern u8 gGrowthShown;
extern u32 gResultFrames;                        /* frames */
extern s16 gHealLine;                        /* line of the menu for healing */
extern u8 gHealGridCount, gHealStockCount;             /* kinds of elements for healing: from the grids, from the stock */
extern u8 gResultSoundOn, gResultPaused;
extern u8 gNewStar;                         /* 1: a new star, 2: the last one */
extern u8 gStarGained;                         /* there is a new star */
extern u8 gResultEnds, gHealKinds[];
extern u16 gResultBits[];                      /* 1 << n */
extern u8 gIconFonts[];
extern u8 gResultFontNames[];
extern u8 gResultButtonBefore, gResultRepeatFrames, gResultLoadStep;
extern s16 gResultX, gResultY;
extern u8 gResultCornerSign;
extern u8 gResultPage;                         /* page: 1: growth, 3: heal?, 4: elements used, 5: things found, 6: done */
extern u8 gResultSlideReady, gResultSlides;
extern s16 gResultSlideX, gResultSlideY;
extern u16 gGainPlacesX[], gGainPlacesY[], gMoneyPlacesX[], gStatPlacesX[], gStatPlacesY[], gHealTextsX[], gHealTextsY[];
extern s16 gHealLinesY[];
extern s16 gStarBrightness;
extern u8 gStarDarkens;
extern u16 gDropBits[];                      /* 1 << n */
extern u16 gColorDrops[];                      /* what a monster leaves that went down by an element of each color */
extern u8 gHurtCount;                         /* how many are hurt */
extern u16 gHealAmounts[];                      /* HP that an element brings back */
extern s16 gResultWait;
extern u8 gFadeOutStarts, gFadeOutFrames asm("gFadeOutStarts + 1");
extern s32 gGrowthFrames, gResultSkipSlide;
extern u8 gResultGridSource[3][8 * 10];
extern u8 gResultButtons[2];                      /* what was pressed, 5: OK */
extern s32 gResultBuffer;                        /* which frame buffer */
extern Fighter gResultFighters[9];                 /* the fighters at the end of the battle */
extern FileLoad gResultLoads[];
extern u8 gResultParty[];                       /* the characters of the party, 0xFF: none */
extern u8 gResultDigits[9];                      /* digits, 0xFF: not shown */
extern s16 gGains[3 * 7];                 /* what each one gains: HP and six stats */
extern u8 gGrowthTurns[];                       /* who has gained something, in turn */
extern u8 gGrowthDone[], gGainsShown[];
extern GrowthStep *gGrowthSteps;
extern u8 *gStarPlaces;                        /* place in the grid that each star opens, for 8 kinds of grids, 0xFF: none */
extern u16 *gDropTable;                       /* what monsters leave: 4 numbers each: often, seldom, ... */
extern u8 *gResultTexts;                        /* texts */
extern ElementUse *gElementUses;
extern ItemInfo *gItemInfos;
extern MostStats *gMostStats;
extern u16 gFound[], gFoundFonts[];        /* things found, 0x8000: an element */
extern u8 gFoundWidths[], gHealWidths[];
extern u16 gHealFonts[];
extern u16 *gResultMemory1[], *gResultMemory2[], *gResultMemory3[], *gResultMemory4[], *gResultMemory5[];   /* letters on the way to the video memory */
extern u16 gHealFound[], gHealFoundCounts[];
extern u16 gHealStock[], gHealStockLines[], gHealStockUsed[];   /* elements from the stock: which, line, how many */
extern u16 gHealGrid[], gHealGridCounts[];        /* elements from the grids: which, how many */
extern Growth gGrowth[];
extern u8 gResultTextWidths[];
extern u8 gResultEquipmentBit2, gUnused5E94;
extern s32 gResultTemp;
extern u16 gStarsToGo;
extern s8 gGrowthTenths;                         /* GrowthStep.tenths */
extern s16 gGrowthPoints;                        /* points for all battles until the next star */
extern s32 gOldFrameMode;

/* the compiler's double routines, this overlay has its own copies */
double __floatsidf(s32);
double __muldf3(double, double);
double __subdf3(double, double);
double __divdf3(double, double);
s32 __gtdf2(double, double);
s32 __gedf2(double, double);

void resultFontSelect(u8 ofs);
void resultFontDraw(s16 x, s16 y, s32 sprite, s32 mode, s32 color);
void resultFontDrawPlain(s16 x, s16 y, s32 sprite);
u16 resultHasBit(u16 bits, u8 n);
void resultSplitDigits(u32 number);
u32 resultArchiveToPointers(u32 *archive);
void resultSound(u16 sound);
void resultReadButtons(s32 unused);
u8 *resultArchiveText(s32 kind, s32 n);
void resultSmallLetter(s32 letter, s32 shift, u16 *out);
u8 resultTextToVram(s32 number, u16 *picture0, u16 *picture1, s32 slot, u8 flag, u16 *picture2, u8 mode, u16 *picture3, u16 *picture4);
s32 resultTextToVram2(s32 number, u16 *picture0, u16 *picture1, s32 slot, u8 flag, u16 *picture2, u8 kind);
s32 resultTextToVram3(s32 number, u16 *picture0, u16 *picture1, s32 slot, u8 flag, u16 *picture2, u8 kind, u16 *picture3, u16 *picture4);
u16 resultDrawText(s16 x, s16 y, u8 line, u8 kind, u8 number);
void resultMakeTexts(void);
void resultFrameBegin(void);
void resultFrameEnd(void);
void resultWaitForYes(void);
s32 resultKeepBattle(void);
void resultLeaveBattle(void);
void resultLoadTables(void);
void resultLoadNext(void);
void resultNextLoaded(void);
void resultDrawBackground(void);
void resultDrawPortraits(void);
void resultDrawCornerSign(void);
void resultDrawParty(void);
void resultDrawMoney(void);
void resultDrawGains(void);
void resultDrawHealMenu(void);
void resultDrawFound(void);
void resultDrawStar(void);
void resultDrawHealUsed(void);
void resultDrawPage(void);
void resultMoveWindows(void);
void resultDrawPause(void);
void resultDrops(void);
void resultNameDrops(void);
void resultNameHealElements(void);
void gridOpenPlaces(u8 id);
void gridRebuildAll(void);
u32 growthRandom(s32 missing);
void growthNextStar(s32 id);
double growthOfBattles(s16 growth);
u16 growthOfBattle(s16 atStar, double most, s16 now);
void growthLimit(s32 member);
void growthWorkOut(void);
void resultWorkOut(void);
u8 healNobodyHurt(void);
void healSortElements(u16 *elements, u16 *counts);
void healCountEqual(void);
u16 healStockLine(u16 element);
s32 healFindElements(void);
u8 healOne(s32 points, u8 member);
void healUseElement(u16 element);
void healParty(u8 onlyGrids);
void growthAdd(u8 member);
void growthShowNext(void);
void resultPageGrowth(void);
s32 resultFadeOut(void);
void healMenu(void);
u8 resultPages(void);
u8 resultFrame(void);
u8 itemTake(u16 id, s16 n);
s32 resultSave(void);

/* Read a little-endian word from the table at byte offset `ofs`, open it with mode 3,
 * remember the handle and start it. */
void resultFontSelect(u8 ofs) {
    Resource *res;

    res = resourceFind(3, gResultFontNames[ofs] + (gResultFontNames[ofs + 1] << 8) + (gResultFontNames[ofs + 2] << 16) + (gResultFontNames[ofs + 3] << 24));
    gResultFont = res;
    resourceData(res);
}

/* Draw this sprite of the font that is set. */
void resultFontDraw(s16 x, s16 y, s32 sprite, s32 mode, s32 color) {
    shapeDrawResource(x, y, gResultFont, sprite, gDrawBuffer->ot, mode, color);
}

/* The same with the usual color. */
void resultFontDrawPlain(s16 x, s16 y, s32 sprite) {
    shapeDrawResource(x, y, gResultFont, sprite, gDrawBuffer->ot, 0, 0x80808080);
}

/* Is bit n set? */
u16 resultHasBit(u16 bits, u8 n) {
    return bits & gResultBits[n];
}

/* Digits of a number for gResultDigits, 0xFF for those in front that are not shown. */
void resultSplitDigits(u32 number) {
    u32 power = 100000000;
    s32 i;

    for (i = 0; i < 9; i++) {
        gResultDigits[i] = number / power;
        number %= power;
        power /= 10;
    }
    for (i = 1; i < 9; i++) {
        if (gResultDigits[i] != 0) {
            if (gResultDigits[i - 1] == 0)
                gResultDigits[i - 1] = 0xFF;
            return;
        }
        gResultDigits[i - 1] = 0xFF;
    }
}

/* Turn the offsets of an archive into addresses. */
u32 resultArchiveToPointers(u32 *archive) {
    u32 n = archive[0];
    u32 i;

    for (i = 0; i < n; i++) {
        archive[i + 1] = (u32)archive + archive[i + 1];
    }
    return n;
}

/* Play a sound, unless the screen is not to be seen. */
void resultSound(u16 sound) {
    u8 r = 1;

    if (!(gPartyKind & 1) && gResultSoundOn != 0) {
        if (gEncounter == 0x1D8) {
            r = gBattleResult == 2;
        }
        if (gEncounter == 0x1DD) {
            r = 0;
        }
        if (r) {
            soundPlay(sound, 1, 0x80, 0x7F);
        }
    }
}

/* Read the buttons; one that is held repeats every 16 frames. */
void resultReadButtons(s32 unused) {
    s32 i;
    s32 pad = gPadPressed;

    if (gBattleResult == 1 || gBattleResult == 3 || gBattleResult == 4 || gEncounter == 0x1DD) {
        gResultButtons[0] = 5;
        return;
    }
    if (PadChkVsync() != 0) {
        for (i = 0; i < 2; i++) {
            gResultButtons[i] = 0;
            if (pad & PAD_UP) {
                gResultButtons[i] = 4;
            } else if (pad & PAD_DOWN) {
                gResultButtons[i] = 2;
            } else if (pad & PAD_OK) {
                gResultButtons[i] = 5;
            } else if (pad & PAD_CANCEL) {
                gResultButtons[i] = 6;
            } else if (pad & 0x10) {
                gResultButtons[i] = 8;
            } else if (pad & 0x80) {
                gResultButtons[i] = 7;
            } else if (pad & 0x800) {
                gResultButtons[i] = 0xF;
            } else if (pad & 0x100) {
                gResultButtons[i] = 0x10;
            } else if (pad & 0x200) {
                if (gDevMachine != 0) {
                    gResultButtons[i] = 0xE;
                } else {
                    gResultButtons[i] = 5;
                }
            } else if (pad & 0x400) {
                if (gDevMachine != 0) {
                    gResultButtons[i] = 0xD;
                } else {
                    gResultButtons[i] = 6;
                }
            }
        }
    } else {
        u8 *button;

        i = 1;
        button = gResultButtons + i;
        for (; i >= 0; i--) {
            *button-- = 0;
        }
    }
    if (gResultButtonBefore == gResultButtons[0]) {
        if (--gResultRepeatFrames == 0) {
            gResultRepeatFrames = 0x10;
            gResultButtonBefore = 0;
        } else {
            gResultButtons[0] = 0;
        }
    } else {
        gResultButtonBefore = gResultButtons[0];
        gResultRepeatFrames = 0x10;
    }
}

/* A text from the archive: kind, number. */
u8 *resultArchiveText(s32 kind, s32 n) {
    u8 *base = gTextArchive;
    u8 *t = base + ((s32 *)base)[kind + 1];

    return t + ((u16 *)t)[n];
}

/* One letter of the small font, from bits to 4 bits per dot. */
void resultSmallLetter(s32 letter, s32 shift, u16 *out) {
    u8 *buf;
    u8 *dot;
    u16 *line;
    s32 i;
    s32 j;
    s32 k;

    k = letter * 11;
    buf = (u8 *)memAlloc(0x100, 0, 3);
    dot = buf;
    line = (u16 *)(gSmallFont + k * 2);
    for (i = 0; i < 16; i++, line++) {
        for (j = 15; j >= 8; j--) {
            *dot++ = (*line >> j) & 1;
        }
        for (j = 7; j >= 0; j--) {
            *dot++ = (*line >> j) & 1;
        }
    }
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 16; j++) {
            out[i * 4 + j / 4] |= buf[i * 16 + j] << ((j % 4) * 4 + shift);
        }
    }
    memFree(buf);
}

/* Put a text in the video memory, line slot; returns its width. mode: 0: own texts, 1, 4: elements, 2: items, 3: names. */
u8 resultTextToVram(s32 number, u16 *picture0, u16 *picture1, s32 slot, u8 flag, u16 *picture2, u8 mode, u16 *picture3, u16 *picture4) {
    RECT r;
    u8 buf[0x18];
    s32 i, j, n, length, letter;
    s32 w = 0;
    u8 *text;
    u8 more, other, k;
    u8 *src;

    switch (mode) {
    case 0:
        n = 5;
        text = gResultTexts + number * 8;
        text = gResultTexts + *(u16 *)text;
        k = 0;
        break;
    case 1:
    case 4:
        n = 3;
        text = resultArchiveText(4, number);
        k = 1;
        if (mode == 4) {
            k = 3;
        }
        break;
    case 2:
        n = 5;
        text = resultArchiveText(0, number);
        k = 1;
        break;
    case 3:
        n = 2;
        text = gSaveNames[gResultParty[number]];
        for (length = 0, src = text; length < 12; src++) {
            buf[length++] = *src;
        }
        if (gResultFighters[number].c.portrait == 0x31 || gResultFighters[number].c.portrait == 0x33) {
            text = resultArchiveText(1, 0x31);
        }
        if (gEncounter == 0x186 && gResultParty[number] == 1) {
            for (j = 0; j < 12; j++) {
                buf[j] = gGirlName[j];
            }
            text = buf;
        }
        k = 2;
        break;
    }
    other = flag ^ 1;
    for (i = 0; i < n; i++) {
        j = 0;
        more = 1;
        while (more && j < 4) {
            if (*text >= 0x20) {
                letter = *text - 0x20;
                w += gLetterWidths[letter];
                text++;
                switch (i) {
                case 0:
                    resultSmallLetter(letter, j, picture0);
                    break;
                case 1:
                    resultSmallLetter(letter, j, picture1);
                    break;
                case 2:
                    resultSmallLetter(letter, j, picture2);
                    break;
                case 3:
                    resultSmallLetter(letter, j, picture3);
                    break;
                case 4:
                    resultSmallLetter(letter, j, picture4);
                    break;
                }
                j++;
            } else {
                more = 0;
            }
        }
        r.w = 4;
        r.h = 12;
        r.x = k * 64 + (s32)((u32)(i * 4) + 0x200u) + other * 32 + slot / 20 * 32; /* FAKE: the unsigned cast fixes the order of the adds */
        r.y = slot % 20 * 12 + 0x100;
        switch (i) {
        case 0:
            LoadImage(&r, picture0);
            break;
        case 1:
            LoadImage(&r, picture1);
            break;
        case 2:
            LoadImage(&r, picture2);
            break;
        case 3:
            LoadImage(&r, picture3);
            break;
        case 4:
            LoadImage(&r, picture4);
            break;
        }
    }
    return w;
}

/* The same for one that is not an item, ... */
s32 resultTextToVram2(s32 number, u16 *picture0, u16 *picture1, s32 slot, u8 flag, u16 *picture2, u8 kind) {
    return ((s32 (*)(s32, u16 *, u16 *, s32, u8, u16 *, u8, u16 *, u16 *))resultTextToVram)(number, picture0, picture1, slot, flag, picture2, kind, 0, 0); /* FAKE: without the cast the result is cut to a byte once more */
}

/* ... and with two more places for it. */
s32 resultTextToVram3(s32 number, u16 *picture0, u16 *picture1, s32 slot, u8 flag, u16 *picture2, u8 kind, u16 *picture3, u16 *picture4) {
    return ((s32 (*)(s32, u16 *, u16 *, s32, u8, u16 *, u8, u16 *, u16 *))resultTextToVram)(number, picture0, picture1, slot, flag, picture2, kind, picture3, picture4); /* FAKE: as above */
}

/* Draw a line, with a shadow. kind: which kind of text, number: which one, for the width of the letters. */
u16 resultDrawText(s16 x, s16 y, u8 line, u8 kind, u8 number) {
    u8 *text;
    s32 n, i, w;
    s32 t = line;
    SPRT *sprite, *shadow;
    DR_TPAGE *tpage;

    switch (kind) {
    case 0:
        n = 20;
        text = gResultTexts + line * 8;
        text = gResultTexts + *(u16 *)text;
        break;
    case 3:
        n = 12;
        text = resultArchiveText(4, number);
        break;
    case 1:
        n = 20;
        text = resultArchiveText(0, number);
        break;
    case 4:
        n = 12;
        text = resultArchiveText(4, number);
        kind = 1;
        break;
    case 2:
        n = 6;
        if (gResultFighters[number].c.portrait == 0x31 || gResultFighters[line].c.portrait == 0x33) {
            text = resultArchiveText(1, 0x31);
        } else {
            text = gSaveNames[gResultParty[number]];
        }
        break;
    }
    for (i = 0, w = 0; i < n; i++, text++) {
        sprite = (SPRT *)gPacket;
        gPacket += sizeof(SPRT);
        setSprt(sprite);
        setRGB0(sprite, 0x80, 0x80, 0x80);
        sprite->x0 = x + w;
        sprite->y0 = y;
        sprite->w = 12;
        sprite->h = 12;
        sprite->u0 = i / 4 * 16 + t / 20 * 0x80;
        sprite->v0 = t % 20 * 12;
        sprite->clut = GetClut(i % 4 * 16 + 0x100, 0xFF);
        AddPrim(gDrawBuffer->ot, sprite);
        shadow = (SPRT *)gPacket;
        gPacket += sizeof(SPRT);
        memmove(shadow, sprite, sizeof(SPRT));
        shadow->x0 = x + w + 1;
        shadow->y0 = y + 1;
        shadow->clut = GetClut(i % 4 * 16 + 0x140, 0xFF);
        AddPrim(gDrawBuffer->ot, shadow);
        if (*text != 0) {
            w += gLetterWidths[*text - 0x20];
        }
    }
    tpage = (DR_TPAGE *)gPacket;
    gPacket += sizeof(DR_TPAGE);
    setDrawTPage(tpage, 0, 0, GetTPage(0, 0, kind * 64 + 0x200, 0x100));
    AddPrim(gDrawBuffer->ot, tpage);
    return w;
}

/* All own texts and the names. */
void resultMakeTexts(void) {
    s32 i;

    for (i = 0; i < 38; i++) {
        gResultMemory1[i] = memAlloc(0x100, 0, 3);
        gResultMemory2[i] = memAlloc(0x100, 0, 3);
        gResultMemory3[i] = memAlloc(0x100, 0, 3);
        gResultMemory4[i] = memAlloc(0x100, 0, 3);
        gResultMemory5[i] = memAlloc(0x100, 0, 3);
        bzero(gResultMemory1[i], 0x100);
        bzero(gResultMemory2[i], 0x100);
        bzero(gResultMemory3[i], 0x100);
        bzero(gResultMemory4[i], 0x100);
        bzero(gResultMemory5[i], 0x100);
        resultTextToVram3(i, gResultMemory1[i], gResultMemory2[i], i, 1, gResultMemory3[i], 0, gResultMemory4[i], gResultMemory5[i]);
    }
    DrawSync(0);
    for (i = 0; i < 38; i++) {
        memFree(gResultMemory1[i]);
        memFree(gResultMemory2[i]);
        memFree(gResultMemory3[i]);
        memFree(gResultMemory4[i]);
        memFree(gResultMemory5[i]);
    }
    for (i = 0; i < 3; i++) {
        gResultMemory1[i] = memAlloc(0x100, 0, 3);
        gResultMemory2[i] = memAlloc(0x100, 0, 3);
        bzero(gResultMemory1[i], 0x100);
        bzero(gResultMemory2[i], 0x100);
        gResultTextWidths[i] = resultTextToVram2(i, gResultMemory1[i], gResultMemory2[i], i, 1, gResultMemory3[i], 3);
    }
    DrawSync(0);
    for (i = 0; i < 3; i++) {
        memFree(gResultMemory1[i]);
        memFree(gResultMemory2[i]);
    }
}

/* Start a frame. */
void resultFrameBegin(void) {
    gDrawBuffer = (gDrawBuffer == &gDrawBuffers[0]) ? &gDrawBuffers[1] : &gDrawBuffers[0];
    ClearOTagR(gDrawBuffer->ot, 0x1000);
    ClearOTagR(gDrawBuffer->ot2, 8);
    gResultBuffer = gResultBuffer == 0;
    packetBufferUse(gResultBuffer);
    cameraUse(gBattleCameraMatrix);
    gOt = gDrawBuffer->ot;
    gOtFront = gDrawBuffer->ot;
    dbgSetOt(&gDrawBuffer->ot[2]);
    gOtFront = gDrawBuffer->ot2;
    dbgSetOt(&gDrawBuffer->ot2[2]);
    frameUpdate();
    resultReadButtons(0);
}

/* End a frame. */
void resultFrameEnd(void) {
    s16 cpuLines;
    s16 gpuLines;

    cpuLines = VSync(1);
    DrawSync(0);
    gpuLines = VSync(1);
    gCpuLines = cpuLines;
    gGpuLines = gpuLines;
    VSync(0);
    PutDispEnv(&gDrawBuffer->disp);
    PutDrawEnv(&gDrawBuffer->draw);
    DrawOTag(&gDrawBuffer->ot[0xFFF]);
    DrawOTag(&gDrawBuffer->ot2[7]);
}

/* Paint a red area, 128 x 256, and wait until the button for yes is pressed. Nothing here calls it. */
void resultWaitForYes(void) {
    RECT r;

    setRECT(&r, 0, 0, 0x80, 0x100);
    ClearImage(&r, 0xFF, 0, 0);
    gResultButtons[0] = 0;
    do {
        resultFrameBegin();
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        resultFrameEnd();
    } while (gResultButtons[0] != 5);
}

/* Keep what is needed of the battle and free the rest. */
s32 resultKeepBattle(void) {
    s32 i, j;
    Actor *actor;
    s32 n;

    if (!((*(struct { u8 v; } *)&gPartyKind).v & 1)) {
        for (i = 0; i < 8; i++) {
            gSave.story[i + 0x1E8] = gBattleScripts->vars[i];
        }
        for (i = 0; i < 16; i++) {
            gSave.story[i + 0x1F0] = gBattleScripts->vars[i + 0x30];
        }
    }
    if (gBattleParty[0] != 0xFF) {
        actorFreeResources(gPartyActor0);
    }
    if (gFighters[0].s.weaponDrawn) {
        resourceUnuse(gFighterFiles[0]);
    }
    memFree((void *)gFighterFiles[0]);
    if (gEncounter != 0x1DD) {
        if (gBattleParty[1] != 0xFF) {
            actorFreeResources(gPartyActor1);
        }
        if (gFighters[1].s.weaponDrawn) {
            resourceUnuse(gFighterFiles[1]);
        }
        memFree((void *)gFighterFiles[1]);
        if (gBattleParty[2] != 0xFF) {
            actorFreeResources(gPartyActor2);
        }
        if (gFighters[2].s.weaponDrawn) {
            resourceUnuse(gFighterFiles[2]);
        }
        memFree((void *)gFighterFiles[2]);
        memFree(gPartyModel1);
        memFree(gPartyModel2);
    }
    memFree(gPartyModel0);
    if (gFighterLoad.kept) {
        gResultTemp = gFighters[gFighterLoad.keptSlot].c.hp;
        if (gResultTemp >= 0) {
            n = 0; /* FAKE: overwritten below, only steers register allocation */
        }
        do { /* FAKE: only steers register allocation */
            n = gFighterLoad.keptSlot;
        } while (0);
        memmove(&gFighters[n], &gFighters[9], sizeof(Fighter));
        n = gFighterLoad.keptSlot;
        gFighters[n].c.hp = gResultTemp;
    }
    for (gResultTemp = 0; gResultTemp < 9; gResultTemp++) {
        memmove(&gResultFighters[gResultTemp], &gFighters[gResultTemp], sizeof(Fighter));
    }
    memmove(gResultGridSource, gGridSource, 0xF0);
    for (i = 0; i < 3; i++) {
        gResultParty[i] = gBattleParty[i];
        gGrowthDone[i] = 0;
        gGainsShown[i] = 0;
        gGrowthTurns[i] = 0xFF;
        for (j = 0; j < 7; j++) {
            gGains[i * 7 + j] = 0;
        }
        for (j = 0; j < 0x30; j++) {
            gHealFound[i * 0x30 + j] = gHealStock[i * 0x30 + j] = gHealStockUsed[i * 0x30 + j] = gHealGrid[i * 0x30 + j] = gHealGridCounts[i * 0x30 + j] = 0;
        }
        for (j = 0; j < 8; j++) {
            gGrowth[i].learned[j] = 0;
        }
    }
    for (i = 0; i < 6; i++) {
        gFoundFonts[i] = 0;
        gFound[i] = 0;
    }
    gResultEquipmentBit2 = gEquipmentBit2;
    gUnused5E94 = gFormationStar;
    memFree(gBattleTexts);
    memFree(gTextWindows[0].buffers[0]);
    memFree(gTextWindows[0].buffers[1]);
    memFree(gTextWindows[1].buffers[0]);
    memFree(gTextWindows[1].buffers[1]);
    for (i = 0; i < gScriptFile->n; i++) {
        memFree(gBattleScripts->scripts[i]);
    }
    memFree(gBattleScripts);
    memFree(gEncounterFile);
    for (i = 0; i < 3; i++) {
        if (gBattleParty[i] != 0xFF) {
            gFighterList[i] = i;
        }
    }
    gFighterList[3] = 0xFF;
    i = 7;
    while (i) {
        i--;
        frameBegin();
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        frameEnd();
    }
    for (i = 3; i < 9; i++) {
        if (resultHasBit(gStartFighters, i)) {
            switch (i) {
            case 3:
                actor = gMonsterActor0;
                break;
            case 4:
                actor = gMonsterActor1;
                break;
            case 5:
                actor = gMonsterActor2;
                break;
            case 6:
                actor = gMonsterActor3;
                break;
            case 7:
                actor = gMonsterActor4;
                break;
            case 8:
                actor = gMonsterActor5;
                break;
            }
            actorFreeResources(actor);
            actorFree(actor);
        }
    }
    memFree(gMonsterModelMemory);
    fileClose(gFontFile);
    frameBegin();
    frameEnd();
    frameBegin();
    frameEnd();
    memFree(gFontFile);
    memFree(gBattleElements);
    memFree((void *)gHudPackets);
    fileClose(gGroundFile);
    memFree(gGroundFile);
    memFree((void *)gStealFile);
    freeVertexBuffer();
    taskMemoryFree();
    packetBuffersFree();
}

/* The battle goes on drawing. */
#define FRAME()               \
    frameBegin();          \
    SetRotMatrix(gCameraMatrix); \
    SetTransMatrix(gCameraMatrix)
/* Load the portraits while the battle can still be seen, then end it. */
void resultLeaveBattle(void) {
    void *h[3];
    u16 id[3];
    s32 i;
    u8 r;

    frameBegin();
    frameEnd();
    frameBegin();
    frameEnd();
    id[0] = id[1] = id[2] = 0;
    for (i = 0; i < 3; i++) {
        if (gBattleParty[i] != 0xFF) {
            id[i] = gPartyFaces[i];
        }
    }
    fileSetDirectory(0x10);
    if ((gPartyKind & 3) == 0) {
        for (i = 0; i < 3; i++) {
            h[i] = memAlloc(fileSize(id[i] + 2), 0, 3);
            gResultLoads[i].file = id[i] + 2;
            gResultLoads[i].dst = h[i];
        }
        gResultLoads[3].file = 0;
        gResultLoads[3].dst = 0;
        fileListLoad(gResultLoads, 0x80);
    }
    r = 1;
    do {
        FRAME();
        if (filesLoading() == 0) {
            for (i = 0; i < 3; i++) {
                if ((gPartyKind & 3) == 0) {
                    timLoadAt(h[i], 0x100, i + 0xED, 0x1C0 + i * 0x10, 0x100);
                }
            }
            r = 0;
        }
        frameEnd();
    } while (r);
    FRAME();
    frameEnd();
    if ((gPartyKind & 3) == 0) {
        for (i = 0; i < 3; i++) {
            memFree(h[i]);
        }
    }
    while (timelineIsRunning(0) != 0) {
        FRAME();
        frameEnd();
    }
    actorTaskEndAll();
    clearFinders();
    FRAME();
    frameEnd();
    DrawSync(0);
    VSync(0);
    resultKeepBattle();
    DrawSync(0);
    VSync(0);
}

/* Load the tables. */
void resultLoadTables(void) {
    s32 n;
    s32 unused[2];

    memSetStart(programPlace);
    if (gFieldBattle != 0) {
        fileSetDirectory(8);
        n = fileSize(2) + 3;
        n &= ~3;
        memSetStart(programPlace + n);
    }
    packetBuffersMake(0x9C40, 0);
    taskMemoryMake(0x100, 0);
    fileSetDirectory(8);
    n = fileSize(9) + 3;
    n &= ~3;
    if ((gPartyKind & 3) == 0) {
        memNameNext("ovs resource");
        gResultPictures = memAlloc(n, 0, 3);
        memmove(gResultPictures, (void *)gResultPicturesFile, n);
        memFree((void *)gResultPicturesFile);
        fileOpen(gResultPictures);
        fileUseAll(gResultPictures);
        fileDropAfterDraw(gResultPictures);
        fileMakeAll(gResultPictures);
        resultArchiveToPointers((u32 *)gResultTablesFile);
        memNameNext("pg data");
        gElementUses = (void *)unpackNew(gResultTablesFile[5], 0);
        memNameNext("exit mes");
        gResultTexts = (void *)unpackNew(gResultTablesFile[4], 0);
        memNameNext("grow data");
        gGrowthSteps = (void *)unpackNew(gResultTablesFile[1], 0);
        memNameNext("elm mask");
        gStarPlaces = (void *)unpackNew(gResultTablesFile[2], 0);
        memNameNext("ditem data");
        gDropTable = (void *)unpackNew(gResultTablesFile[3], 0);
        memNameNext("item data");
        gItemInfos = (void *)unpackNew(gResultTablesFile[6], 0);
        memNameNext("lv99 data");
        gMostStats = (void *)unpackNew(gResultTablesFile[7], 0);
        memFree(gResultTablesFile);
        resultMakeTexts();
    }
    gResultLoadStep = 0;
    while (filesLoading() != 0) {
    }
}

/* Begin to load the program that comes after this one (file 2), ... */
void resultLoadNext(void) {
    if (gFieldBattle != 0) {
        fileSetDirectory(8);
        fileLoad(2, programPlace, 0);
        do {
        } while (filesLoading() != 0);
        gResultLoadStep += 1;
    }
}

/* ... and when it is there, start to load the area. */
void resultNextLoaded(void) {
    if (gFieldBattle != 0) {
        switch (gResultLoadStep) {
        case 1:
            if (filesLoading() == 0) {
                gResultLoadStep++;
            }
            break;
        case 2:
            VSync(0);
            instructionCacheClear();
            VSync(0);
            areaLoadAfterBattle();
            gResultLoadStep++;
            break;
        }
    }
}

/* The pattern behind everything: 10 x 8 pieces. */
void resultDrawBackground(void) {
    s32 i, j;

    for (i = 0; i < 8; i++) {
        s32 top, right;

        j = 0;
        top = i << 5;
        right = 0x20;
        for (; j < 10; j++) {
            POLY_FT4 *poly = (POLY_FT4 *)gPacket;

            gPacket = (u8 *)(poly + 1);
            setPolyFT4(poly);
            setRGB0(poly, 0x80, 0x80, 0x80);
            poly->clut = GetClut(0x1D0, 0xF1);
            poly->tpage = GetTPage(0, 0, 0x380, 0x110);
            poly->x1 = right;
            poly->x3 = right;
            poly->v2 = 0x30;
            poly->v3 = 0x30;
            poly->u0 = 0;
            poly->v0 = 0x10;
            poly->u1 = 0x20;
            poly->v1 = 0x10;
            poly->u2 = 0;
            poly->u3 = 0x20;
            poly->x0 = j << 5;
            poly->y0 = top;
            poly->y1 = top;
            poly->x2 = j << 5;
            poly->y2 = (i + 1) << 5;
            poly->y3 = (i + 1) << 5;
            AddPrim(gDrawBuffer->ot, poly);
            right += 0x20;
        }
    }
}

/* The portraits of the party, half transparent. */
void resultDrawPortraits(void) {
    s32 i;
    POLY_FT4 *poly;

    for (i = 0; i < 3; i++) {
        if (gResultParty[i] != 0xFF) {
            s32 h = 0xE0;

            poly = (POLY_FT4 *)gPacket;
            gPacket = (u8 *)(poly + 1);
            setPolyFT4(poly);
            setRGB0(poly, 0x80, 0x80, 0x80);
            SetSemiTrans(poly, 1);
            poly->clut = GetClut(0x100, i + 0xED);
            poly->tpage = GetTPage(1, 0, 0x1C0, 0x100) | 0x10;
            poly->x0 = i * 40 + 0x10;
            poly->y0 = 0;
            poly->x1 = i * 40 + 0x30;
            poly->y1 = 0;
            poly->x2 = i * 40 + 0x10;
            poly->y2 = h;
            poly->x3 = i * 40 + 0x30;
            poly->y3 = h;
            poly->u0 = i * 32;
            poly->v0 = 0;
            poly->u1 = i * 32 + 0x20;
            poly->v1 = 0;
            poly->u2 = i * 32;
            poly->v2 = h;
            poly->u3 = i * 32 + 0x20;
            poly->v3 = h;
            AddPrim(gDrawBuffer->ot, poly);
        }
    }
}

/* The sign in the corner at the top right. */
void resultDrawCornerSign(void) {
    if (gResultSlides == 0) {
        resultFontSelect(0x24);
        resultFontDraw(0x134, 0x10, gResultCornerSign, 2, 0x60606060);
    }
}

/* Draw the party's status columns on the result screen. */
void resultDrawParty(void) {
    s32 k, i, j, stat, font, w, shown;
    s32 digitX, digitY, rowY, hpX, maxX, letterX;
    u8 *strength;

    /* FAKE: the ({ }) sums below keep each offset apart from gResultX */
    for (k = 0; k < 3; k++) {
        if (gResultParty[k] == 0xFF)
            continue;
        if (gGrowthDone[k]) {
            resultFontSelect(0x2C);
            for (i = 0; i < 7; i++) {
                if (gGains[k * 7 + i]) {
                    resultFontDraw(gResultX + ({ gStatPlacesX[i] - 8; }), k * 0x3C + ({ gStatPlacesY[i] + 0x20; }), 1, 4, 0x808080);
                }
            }
            resultFontSelect(0x18);
            font = 3;
            if ((gResultFrames & 0x1F) >= 0x11) {
                font = 2;
            }
            for (i = 0; i < 8; i++) {
                digitX = i * 4 + 0x66;
                for (j = 0; j < 10; j++) {
                    digitY = j * 2 + 0x26;
                    if ((gGrowth[k].learned[i] >> j) & 1) {
                        resultFontDraw(gResultX + digitX, k * 0x3C + digitY, (u16)font, 1, -1);
                    }
                }
            }
        }
        resultFontSelect(0x18);
        for (i = 0; i < 8; i++) {
            font = 2;
            if (gResultFighters[k].s.gridRow >= i) {
                font = 3;
            }
            for (j = 0; j < 10; j++) {
                rowY = j * 2 + 0x26;
                if (gResultFighters[k].grid[i * 10 + j]) {
                    resultFontDraw(gResultX + ({ i * 4 + 0x66; }), k * 0x3C + rowY, (u16)font, 1, -1);
                }
            }
        }
        resultFontSelect(0x20);
        w = 0;
        for (i = 0; i < 6; i++) {
            letterX = w + 0xC;
            resultFontDrawPlain(gResultX + letterX, k * 0x3C + 0x28, gResultFighters[k].nameGlyphs[i]);
            w += gLetterWidths[gResultFighters[k].name[i] - 0x20];
        }
        resultSplitDigits(gResultFighters[k].c.hp);
        for (i = 0, shown = 0; i < 3; i++) {
            hpX = i * 8 + 0x20;
            if (gResultDigits[i + 6] != 0 || shown != 0 || i == 2) {
                resultFontDrawPlain(gResultX + hpX, k * 0x3C + 0x34, gResultDigits[i + 6] + 0x65);
                shown++;
            }
        }
        resultSplitDigits(gResultFighters[k].c.maxHp);
        for (i = 0, shown = 0; i < 3; i++) {
            maxX = i * 8 + 0x40;
            if (gResultDigits[i + 6] != 0xFF || shown != 0) {
                resultFontDrawPlain(gResultX + maxX, k * 0x3C + 0x34, gResultDigits[i + 6] + 0x65);
                shown++;
            }
        }
        strength = &gResultFighters[k].c.strength;
        for (stat = 0; stat < 6; stat++) {
            resultSplitDigits(strength[stat]);
            for (i = 0, shown = 0; i < 2; i++) {
                if (gResultDigits[i + 7] != 0 || shown != 0 || i == 1) {
                    resultFontDrawPlain(gResultX + ({ gGainPlacesX[stat] - 8; }) + i * 8 + 2, k * 0x3C + (gGainPlacesY[stat] + 0x20), gResultDigits[i + 7] + 0x65);
                    shown++;
                }
            }
        }
        resultFontSelect(0x2C);
        resultFontDrawPlain(gResultX, k * 0x3C + 0x20, 2);
    }
}

/* Money. */
void resultDrawMoney(void) {
    s32 i, n;

    resultFontSelect(0x20);
    resultSplitDigits(gMoneyFound);
    for (i = 0, n = 0; i < 7; i++) {
        if (gResultDigits[i + 2] != 0 || n != 0 || i == 6) {
            n++;
            resultFontDrawPlain(gMoneyPlacesX[i] + 0xD4, gResultY + 0x90, gResultDigits[i + 2] + 0x65);
        }
    }
    if (gResultDigits[2] != 0xFF) {
        resultFontDrawPlain(0xDC, gResultY + 0x90, 0x8A);
    }
    if (gResultDigits[5] != 0xFF) {
        resultFontDrawPlain(0xFC, gResultY + 0x90, 0x8A);
    }
}

/* What a character has gained. */
void resultDrawGains(void) {
    s32 i, j, k;
    s32 x, y;

    for (i = 0; i < 3; i++) {
        if (gGrowthDone[i] != 0 && gGainsShown[i] != 0) {
            resultDrawText(0xB4, 0x42, i, 2, (u8)i);
            y = 0;
            for (j = 0; j < 7; j++) {
                if (gGains[i * 7 + j] != 0) {
                    resultDrawText(0xC0, y * 14 + 0x52, j + 0xB, 0, 0);
                    resultSplitDigits(gGains[i * 7 + j]);
                    x = 0;
                    for (k = 0; k < 3; k++) {
                        if (gResultDigits[k + 6] != 0xFF) {
                            resultDrawText(x * 12 + 0xF0, y * 14 + 0x52, gResultDigits[k + 6] + 1, 0, 0);
                            x++;
                        }
                    }
                    y++;
                }
            }
        }
    }
}

/* The menu for healing. */
void resultDrawHealMenu(void) {
    s32 i;
    s32 blink = (gResultFrames >> 4) & 1;

    for (i = 0; i < 8; i++) {
        resultDrawText(gHealTextsX[i] + 0xA8, gHealTextsY[i] + 0x32, i + 0x12, 0, 0);
    }
    resultFontSelect(0x1C);
    resultFontDrawPlain(0xA8, gHealLinesY[gHealLine] * 16 + 0x72, blink + 1);
}

/* What was found. */
void resultDrawFound(void) {
    s32 i, n;

    resultDrawText(0xBA, 0x3E, 0x23, 0, 0);
    for (i = 0, n = 0; i < 6; i++) {
        if (gFound[i] != 0) {
            if (gFoundFonts[i] & 0x8000) {
                resultDrawText(gFoundWidths[i] + 0xB8, n * 18 + 0x51, n, 4, (u8)gFound[i]);
                ((void (*)(s32))resultFontSelect)((gFoundFonts[i] << 2) & 0xFC); /* FAKE: the argument is a byte */
                resultFontDrawPlain(0xAC, n * 18 + 0x4F, 3);
            } else {
                resultDrawText(0xC2, n * 18 + 0x50, n, 1, (u8)gFound[i]);
                resultFontSelect(0x28);
                resultFontDrawPlain(0xB0, n * 18 + 0x4E, gFoundFonts[i] + 1);
            }
            n++;
        }
    }
}

/* A new star: "reached a new growth level", with the stars that are left and all of them. */
void resultDrawStar(void) {
    s32 i;
    s32 x;

    if (gStarDarkens != 0) {
        gStarBrightness -= 4;
        if (gStarBrightness < 0x40) {
            gStarBrightness = 0x40;
            gStarDarkens = 0;
        }
    } else {
        gStarBrightness += 4;
        if (gStarBrightness > 0x80) {
            gStarBrightness = 0x80;
            gStarDarkens = 1;
        }
    }
    resultFontSelect(0x2C);
    resultFontDraw(0xEC, 0x3C, 4, 4, (gStarBrightness << 24) | (gStarBrightness << 16) | (gStarBrightness << 8) | gStarBrightness);
    resultDrawText(0xB4, 0x42, 0x1A, 0, 0);
    resultDrawText(0xD8, 0x52, 0x1B, 0, 0);
    resultDrawText(0x100, 0x52, 0x1C, 0, 0);
    resultSplitDigits(gSave.summonStars);
    if (gResultDigits[7] != 0xFF) {
        resultDrawText(0xE8, 0x52, gResultDigits[7] + 1, 0, 0);
    }
    resultDrawText(0xF4, 0x52, gResultDigits[8] + 1, 0, 0);
    resultSplitDigits(gSave.stars);
    i = 0;
    if (gResultDigits[7] != 0xFF) {
        resultDrawText(0x108, 0x52, gResultDigits[7] + 1, 0, 0);
        i = 1;
    }
    resultDrawText(i * 12 + 0x108, 0x52, gResultDigits[8] + 1, 0, 0);
    x = ((s32 (*)(s16, s16, u8, s32, s32))resultDrawText)(0xAC, 0x82, 0, 2, 0);
    if (gSave.party[1] != 0xFF) {
        resultDrawText(x + 0xAC, 0x82, 0x1D, 0, 0);
    } else {
        resultDrawText(x + 0xAC, 0x82, 0x24, 0, 0);
    }
    if (gSaveStars != 99) {
        for (i = 0; i < 2; i++) {
            resultDrawText(0xAC, i * 16 + 0x92, i + 0x1E, 0, 0);
        }
    } else {
        for (i = 0; i < 2; i++) {
            resultDrawText(0xAC, i * 16 + 0x92, i + 0x20, 0, 0);
        }
    }
}

/* The elements that were used for healing. */
void resultDrawHealUsed(void) {
    s32 i;
    s32 n;
    s32 k;
    s32 offset;
    u16 *usedCount;

    resultDrawText(0xC0, 0x3E, 0x22, 0, 0);
    n = (i = 0);
    for (; i < 0x90; i++) {
        if (gHealGrid[i] == 0) {
            continue;
        }
        offset = i * 2;
        usedCount = (u16 *)(((u8 *)gHealGridCounts) + offset);
        if ((*usedCount) != 0) {
            resultDrawText(gHealWidths[n] + 0xB8, (n * 0x12) + 0x50, n, 3, (u8)gHealGrid[i]);
            resultFontSelect(0x38);
            resultFontDrawPlain(0x118, (n * 0x12) + 0x52, 0xA);
            k = 0;
            resultSplitDigits(*usedCount);
            if (gResultDigits[7] != 0xFF) {
                resultFontDrawPlain(0x11E, (n * 0x12) + 0x52, gResultDigits[7] + 0xB);
                if (1) {
                    k = 1;
                }
            }
            resultFontDrawPlain(0x11E + (k * 6), (n * 0x12) + 0x52, gResultDigits[8] + 0xB);
            ((void (*)(s32))resultFontSelect)((gHealFonts[n] << 2) & 0xFC); /* FAKE: the argument is a byte */
            resultFontDrawPlain(0xAC, (n * 0x12) + 0x4E, 3);
            n++;
        }
    }
    if (gHealKinds[gHealLine] == 0) {
        for (i = 0; i < 0x90; i++) {
            if (gHealStock[i] == 0) {
                continue;
            }
            offset = 2;
            offset = i * offset;
            usedCount = (u16 *)(((u8 *)gHealStockUsed) + offset);
            if ((*usedCount) != 0) {
                resultDrawText(gHealWidths[n] + 0xB8, (n * 0x12) + 0x50, n, 3, (u8)gHealStock[i]);
                resultFontSelect(0x38);
                resultFontDrawPlain(0x118, (n * 0x12) + 0x52, 0xA);
                k = 0;
                resultSplitDigits(*usedCount);
                if (gResultDigits[7] != 0xFF) {
                    resultFontDrawPlain(0x11E, (n * 0x12) + 0x52, gResultDigits[7] + 0xB);
                    k = 1;
                }
                resultFontDrawPlain(0x11E + (k * 6), (n * 0x12) + 0x52, gResultDigits[8] + 0xB);
                ((void (*)(s32))resultFontSelect)((gHealFonts[n] << 2) & 0xFC); /* FAKE: the argument is a byte */
                resultFontDrawPlain(0xAC, (n * 0x12) + 0x4E, 3);
                n++;
            }
        }
    }
}

/* The windows of the page that is shown. */
void resultDrawPage(void) {
    if (gResultPage != 0) {
        resultDrawMoney();
    }
    switch (gResultPage) {
    case 1:
    case 2:
        if (gNewStar == 0) {
            resultDrawGains();
        } else {
            resultDrawStar();
        }
        break;
    case 3:
        resultDrawHealMenu();
        break;
    case 4:
        resultDrawHealUsed();
        break;
    case 5:
        resultDrawFound();
        break;
    }
    resultFontSelect(0x2C);
    resultFontDrawPlain(0xB0, gResultY, 3);
}

/* The windows come in or go out. */
void resultMoveWindows(void) {
    if (gResultSlides != 0) {
        if (gResultSlideReady != 0) {
            gResultX = gResultSlideX + 8;
            gResultY = gResultSlideY + 0x32;
            if (gResultSlideX / 8 != 0) {
                gResultSlideX -= gResultSlideX / 8;
                gResultSlideY -= gResultSlideY / 8;
            } else {
                gResultSlideX--;
                gResultSlideY++;
            }
            if (gResultSlideX == 0) {
                gResultX = 8;
                gResultY = 0x32;
                gResultSlideX = 0x18;
                gResultSlideY = -0x18;
                gResultSlides = 0;
                gResultSlideReady = 0;
                gResultPage = 1;
            }
        } else {
            gResultX = gResultSlideX + 8;
            gResultY = gResultSlideY + 0x32;
            gResultSlideX += gResultSlideX / 8;
            gResultSlideY += gResultSlideY / 8;
        }
    }
}

/* FAKE: gPacket, seen from the start of the scratchpad */
#define SCRATCH_PRIM (((struct { u8 pad[0x14]; u8 *prim; } *)0x1F800000)->prim)
/* The screen gets darker behind a sign, probably "PAUSE". Nothing sets gResultPaused, so it is never seen. */
void resultDrawPause(void) {
    POLY_F4 *poly;
    DR_TPAGE *t;

    resultFontSelect(0x34);
    resultFontDrawPlain(0xA0, 0x70, 1);
    poly = (POLY_F4 *)SCRATCH_PRIM;
    SCRATCH_PRIM = (u8 *)(poly + 1);
    SetPolyF4(poly);
    poly->x0 = 0;
    poly->y0 = 0;
    poly->x1 = 0x140;
    poly->y1 = 0;
    poly->x2 = 0;
    poly->y2 = 0xE0;
    poly->x3 = 0x140;
    poly->y3 = 0xE0;
    poly->r0 = 0x50;
    poly->g0 = 0x50;
    poly->b0 = 0x50;
    SetSemiTrans(poly, 1);
    AddPrim(gDrawBuffer->ot, poly);
    t = (DR_TPAGE *)SCRATCH_PRIM;
    SCRATCH_PRIM = (u8 *)(t + 1);
    SetDrawTPage(t, 0, 0, 0x40);
    AddPrim(gDrawBuffer->ot, t);
}

/* What the monsters leave. In a battle without a star, one that went down by an element leaves an element of that color.
 * Otherwise by chance: c.b2C / 20 percent for the seldom thing, c.b2C / 2 for either.
 * The test for 0x25 is never true: the number would have to have bit 15. */
void resultDrops(void) {
    u16 colorBits = 0;
    s32 i, j, n;
    u8 isFirst;
    s32 g;

    i = 0;
    g = gFormationStar;
    g &= 0x80;
    isFirst = g == 0;
    for (; i < 6; i++) {
        colorBits |= gBeatenByColor[i];
    }
    for (i = 3, n = 0; i < 9; i++) {
        if ((u16)resultHasBit(gMonstersBeaten, (u8)i) != 0) {
            if (gNothingDropped == 0) {
                u16 dropBit = gDropBits[i];
                u8 r = 1;
                u16 dropped;

                if (isFirst && (colorBits & dropBit)) {
                    for (j = 0; j < 6; j++) {
                        if (gBeatenByColor[j] & dropBit) {
                            break;
                        }
                    }
                    dropped = gColorDrops[j];
                    r = 0;
                }
                if (r) {
                    u16 luck = randomRange(0, 0x63);
                    s32 dropChance = gResultFighters[i].c.dropChance;
                    u16 w = gResultFighters[i].c.loot * 4;

                    dropped = 0;
                    if (luck < dropChance / 20) {
                        dropped = gDropTable[w + 1];
                    } else if (luck < dropChance / 2) {
                        dropped = gDropTable[w];
                    }
                }
                if (dropped != 0) {
                    if ((dropped & 0x8000) && dropped == 0x25) {
                        gSave.story[0x1E9] &= 0xFFDF;
                    }
                    gFound[n] = dropped & 0x7FFF;
                    gFoundFonts[n] = dropped & 0x8000;
                    n++;
                }
            }
            gMoneyFound += gResultFighters[i].c.money;
        }
    }
}

/* The names of what was found, into the video memory. */
void resultNameDrops(void) {
    s32 i, n, textKind, k;
    ElementUse *elementUse;
    ItemInfo *info;

    i = 0;
    n = i;
    for (; i < 6; i++) {
        if (gFound[i] != 0) {
            k = gFoundFonts[i];
            if (k & 0x8000) {
                textKind = 1;
                elementUse = &gElementUses[gFound[i]];
                gFoundFonts[i] = (gIconFonts[elementUse->icon & 0x3F] - 1) | k;
            } else {
                textKind = 2;
                info = &gItemInfos[gFound[i]];
                gFoundFonts[i] = (info->icon & 0xF) | k;
            }
            gResultMemory1[n] = memAlloc(0x100, 0, 3);
            gResultMemory2[n] = memAlloc(0x100, 0, 3);
            gResultMemory3[n] = memAlloc(0x100, 0, 3);
            gResultMemory4[n] = memAlloc(0x100, 0, 3);
            gResultMemory5[n] = memAlloc(0x100, 0, 3);
            bzero(gResultMemory1[n], 0x100);
            bzero(gResultMemory2[n], 0x100);
            bzero(gResultMemory3[n], 0x100);
            bzero(gResultMemory4[n], 0x100);
            bzero(gResultMemory5[n], 0x100);
            gFoundWidths[i] = resultTextToVram3(gFound[i], gResultMemory1[n], gResultMemory2[n], n, 1, gResultMemory3[n], textKind, gResultMemory4[i], gResultMemory5[i]);
            gFoundWidths[i] = (0x60 - gFoundWidths[i]) / 2;
            n++;
        }
    }
    DrawSync(0);
    for (i = 0; i < n; i++) {
        memFree(gResultMemory1[i]);
        memFree(gResultMemory2[i]);
        memFree(gResultMemory3[i]);
        memFree(gResultMemory4[i]);
        memFree(gResultMemory5[i]);
    }
}

/* The names of the elements for healing: first those of the grids, then those of the stock. */
void resultNameHealElements(void) {
    s32 i, n, firstEmpty;

    for (i = 0, n = 0; i < 0x90; i++) {
        if (gHealGrid[i] != 0) {
            ElementUse *t = gElementUses;

            t += gHealGrid[i];
            gHealFonts[n] |= gIconFonts[t->icon & 0x3F] - 1;
            gResultMemory1[n] = memAlloc(0x100, 0, 3);
            gResultMemory2[n] = memAlloc(0x100, 0, 3);
            gResultMemory3[n] = memAlloc(0x100, 0, 3);
            bzero(gResultMemory1[n], 0x100);
            bzero(gResultMemory2[n], 0x100);
            bzero(gResultMemory3[n], 0x100);
            gHealWidths[n] = resultTextToVram2(gHealGrid[i], gResultMemory1[n], gResultMemory2[n], n, 1, gResultMemory3[n], 4);
            gHealWidths[n] = (0x60 - gHealWidths[n]) / 2;
            n++;
        }
    }
    DrawSync(0);
    for (i = 0; i < n; i++) {
        memFree(gResultMemory1[i]);
        memFree(gResultMemory2[i]);
        memFree(gResultMemory3[i]);
    }
    firstEmpty = n;
    for (i = 0; i < 0x90; i++) {
        if (gHealStock[i] != 0) {
            ElementUse *t = gElementUses;

            t += gHealStock[i];
            gHealFonts[n] |= gIconFonts[t->icon & 0x3F] - 1;
            gResultMemory1[n] = memAlloc(0x100, 0, 3);
            gResultMemory2[n] = memAlloc(0x100, 0, 3);
            gResultMemory3[n] = memAlloc(0x100, 0, 3);
            bzero(gResultMemory1[n], 0x100);
            bzero(gResultMemory2[n], 0x100);
            bzero(gResultMemory3[n], 0x100);
            gHealWidths[n] = resultTextToVram2(gHealStock[i], gResultMemory1[n], gResultMemory2[n], n, 1, gResultMemory3[n], 4);
            gHealWidths[n] = (0x60 - gHealWidths[n]) / 2;
            n++;
        }
    }
    DrawSync(0);
    for (i = firstEmpty; i < n; i++) {
        memFree(gResultMemory1[i]);
        memFree(gResultMemory2[i]);
        memFree(gResultMemory3[i]);
    }
}

/* Open the places in the grid of one character for the stars so far. Nothing here calls it. */
void gridOpenPlaces(u8 id) {
    s32 i, j, k;
    u32 v;
    u8 r;
    Character *character = &gSave.chars[id];
    u16 *gridOpen = &gSave.gridOpen[id * 8];

    for (i = 0; i < gSave.stars; i++) {
        v = gStarPlaces[i * 8 + character->gridKind];
        if (v != 0xFF) {
            r = v / 10;
            gridOpen[r] |= 1 << (v % 10);
        }
    }
    for (i = 0; i < 0x30; i++) {
        character->grid[i] |= 0x4000;
    }
    for (i = 0, k = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            if ((character->gridOpen[i] >> j) & 1) {
                if ((gridOpen[i] >> j) & 1) {
                    character->grid[k] &= 0xBFFF;
                } else {
                    character->grid[k] |= 0x4000;
                }
                k++;
            }
        }
    }
}

/* Rebuild the learned-element bits, first for the party of three, then for everyone else. */
void gridRebuildAll(void) {
    s32 i, j, k, n;
    u8 v;
    Character *character;
    u16 *gridOpen;
    Fighter *fighter;

    for (i = 0; i < 3; i++) {
        if (gResultParty[i] != 0xFF) {
            character = &gSave.chars[gResultParty[i]];
            gridOpen = &gSave.gridOpen[gResultParty[i] * 8];
            fighter = &gResultFighters[i];
            memmove(gGrowth[i].learned, gridOpen, 0x10);
            for (j = 0; j < gSave.stars + 1; j++) {
                v = gStarPlaces[j * 8 + character->gridKind];
                if (v != 0xFF) {
                    if ((character->gridOpen[(u8)(v / 10U)] >> (u8)(v % 10U)) & 1) {
                        gridOpen[(u8)(v / 10U)] |= 1 << (u8)(v % 10U);
                    }
                }
            }
            for (j = 0; j < 8; j++) {
                gGrowth[i].learned[j] = ~gGrowth[i].learned[j];
                gGrowth[i].learned[j] &= gridOpen[j];
            }
            for (j = 0; j < 0x30; j++) {
                character->grid[j] |= 0x4000;
                fighter->c.grid[j] |= 0x4000;
            }
            for (j = 0, k = 0; j < 8; j++) {
                for (n = 0; n < 10; n++) {
                    if ((character->gridOpen[j] >> n) & 1) {
                        if ((gridOpen[j] >> n) & 1) {
                            character->grid[k] &= 0xBFFF;
                            fighter->c.grid[k] &= 0xBFFF;
                        } else {
                            character->grid[k] |= 0x4000;
                            fighter->c.grid[k] |= 0x4000;
                        }
                        k++;
                    }
                }
            }
        }
    }
    for (i = 0; i < 0x2C; i++) {
        if (gResultParty[0] != i && gResultParty[1] != i && gResultParty[2] != i) {
            character = &gSave.chars[i];
            gridOpen = &gSave.gridOpen[i * 8];
            for (j = 0; j < gSave.stars + 1; j++) {
                v = gStarPlaces[j * 8 + character->gridKind];
                if (v != 0xFF) {
                    if ((character->gridOpen[(u8)(v / 10U)] >> (u8)(v % 10U)) & 1) {
                        gridOpen[(u8)(v / 10U)] |= 1 << (u8)(v % 10U);
                    }
                }
            }
            for (j = 0; j < 0x30; j++) {
                character->grid[j] |= 0x4000;
            }
            for (j = 0, k = 0; j < 8; j++) {
                for (n = 0; n < 10; n++) {
                    if ((character->gridOpen[j] >> n) & 1) {
                        if ((gridOpen[j] >> n) & 1) {
                            character->grid[k] &= 0xBFFF;
                        } else {
                            character->grid[k] |= 0x4000;
                        }
                        k++;
                    }
                }
            }
        }
    }
}

/* What a stat gains at the next star, a is how far it is from its value at 99 stars: a / (101 - stars), times 0 to 2 by chance. */
u32 growthRandom(s32 missing) {
    u32 x;
    s32 k;

    x = (u16)randomRange(1, 999);
    k = missing * 1000;
    x *= k;
    x = x / gStarsToGo;
    x *= 2;
    if (x % 1000000 >= 500000) {
        x += 1000000;
    }
    return x / 1000000;
}

/* After a new star: whoever was not in the battle gets the growth of this star now (the others have it),
 * then the growth for the next star is chosen, for everybody. So it is known, and saved, one star ahead. */
void growthNextStar(s32 id) {
    Character *character = &gSave.chars[id];
    MostStats *stats = &gMostStats[id];

    if (gResultParty[0] != id && gResultParty[1] != id && gResultParty[2] != id) {
        character->maxHp += character->hpGrowth;
        character->hp += character->hpGrowth;
        character->strength += character->strengthGrowth;
        character->resistance += character->resistanceGrowth;
        character->accuracy += character->accuracyGrowth;
        character->agility += character->agilityGrowth;
        character->magic += character->magicGrowth;
        character->magicResistance += character->magicResistanceGrowth;
    }
    gStarsToGo = 0x65 - gSaveStars;
    character->strengthGrowth = character->accuracyGrowth = character->resistanceGrowth = character->agilityGrowth = character->magicGrowth = character->magicResistanceGrowth = character->hpGrowth = 0;
    character->hpBefore = character->maxHp;
    character->strengthBefore = character->strength;
    character->accuracyBefore = character->accuracy;
    character->resistanceBefore = character->resistance;
    character->agilityBefore = character->agility;
    character->magicBefore = character->magic;
    character->magicResistanceBefore = character->magicResistance;
    if (stats->hp > character->maxHp) {
        character->hpGrowth = growthRandom(stats->hp - character->maxHp) + 2;
        if (stats->hp < character->maxHp + character->hpGrowth) {
            character->hpGrowth = stats->hp - character->maxHp;
        }
    }
    if (stats->strength > character->strength) {
        character->strengthGrowth = growthRandom(stats->strength - character->strength);
        if (stats->strength < character->strength + character->strengthGrowth) {
            character->strengthGrowth = stats->strength - character->strength;
        }
    }
    if (stats->accuracy > character->accuracy) {
        character->accuracyGrowth = growthRandom(stats->accuracy - character->accuracy);
        if (stats->accuracy < character->accuracy + character->accuracyGrowth) {
            character->accuracyGrowth = stats->accuracy - character->accuracy;
        }
    }
    if (stats->resistance > character->resistance) {
        character->resistanceGrowth = growthRandom(stats->resistance - character->resistance);
        if (stats->resistance < character->resistance + character->resistanceGrowth) {
            character->resistanceGrowth = stats->resistance - character->resistance;
        }
    }
    if (stats->agility > character->agility) {
        character->agilityGrowth = growthRandom(stats->agility - character->agility);
        if (stats->agility < character->agility + character->agilityGrowth) {
            character->agilityGrowth = stats->agility - character->agility;
        }
    }
    if (stats->magic > character->magic) {
        character->magicGrowth = growthRandom(stats->magic - character->magic);
        if (stats->magic < character->magic + character->magicGrowth) {
            character->magicGrowth = stats->magic - character->magic;
        }
    }
    if (stats->magicResistance > character->magicResistance) {
        character->magicResistanceGrowth = growthRandom(stats->magicResistance - character->magicResistance);
        if (stats->magicResistance < character->magicResistance + character->magicResistanceGrowth) {
            character->magicResistanceGrowth = stats->magicResistance - character->magicResistance;
        }
    }
}

/* What the battles until the next star bring on top of the growth a of that star: a * gGrowthTenths / 10, rounded. */
double growthOfBattles(s16 growth) {
    u8 b[8];

    double v;
    double r;
    double w;
    double tenths;
    s32 i;

    short tenthsNow;
    v = __floatsidf(growth);
    tenthsNow = gGrowthTenths;
    w = 1.0;
    tenths = __floatsidf(tenthsNow);
    if (tenthsNow < 0) {
        tenths = __adddf3(tenths, 256.0);
    }
    r = __muldf3(v, __divdf3(tenths, 10.0));
    for (i = 0; i < 6; i++) {
        b[i] = 0;
        if (__gedf2(r, w) >= 0) {
            do {
                r = __subdf3(r, w);
                b[i]++;
            } while (__gtdf2(__subdf3(r, w), w) > 0);
        }
        w = __divdf3(w, 10.0);
    }
    for (i = 5; i > 0; i--) {
        if (b[i] >= 5) {
            b[i - 1]++;
        }
    }
    tenthsNow = (s8)b[0];
    tenths = __floatsidf(tenthsNow);
    if (tenthsNow < 0) {
        tenths = __adddf3(tenths, 256.0);
    }
    return tenths;
}

/* the double operators call this build's own copies of the libgcc routines */
/* What a battle without a star brings. atStar: the stat at the last star, most: what the battles can add until the
 * next one, now: the stat now. Half of what is missing, times the square root of points / all points, rounded. */
u16 growthOfBattle(s16 atStar, double most, s16 now) {
    double base, current, points, growthPoints, missing, r, x;
    base = atStar;
    current = now;
    points = gSaveGrowthPoints;
    growthPoints = gGrowthPoints;
    missing = (base + most) - current;
    r = missing * sqrt(points / growthPoints) * 0.5;
    x = r;
    if (x >= 1.0) {
        do {
            x -= 1.0;
        } while (x - 1.0 > 1.0);
    }
    if (x >= 0.5) {
        r += 1.0;
    }
    return (u32)r;
}

/* Not over the value for 99 stars. */
void growthLimit(s32 member) {
    Fighter *fighter = &gResultFighters[member];
    MostStats *stats = &gMostStats[gResultParty[member]];

    if (gGains[member * 7] != 0 && stats->hp < fighter->c.maxHp + gGains[member * 7]) {
        gGains[member * 7] = stats->hp - (u16)fighter->c.maxHp;
    }
    if (gGains[member * 7 + 1] != 0 && stats->strength < fighter->c.strength + gGains[member * 7 + 1]) {
        gGains[member * 7 + 1] = stats->strength - fighter->c.strength;
    }
    if (gGains[member * 7 + 2] != 0 && stats->resistance < fighter->c.resistance + gGains[member * 7 + 2]) {
        gGains[member * 7 + 2] = stats->resistance - fighter->c.resistance;
    }
    if (gGains[member * 7 + 3] != 0 && stats->accuracy < fighter->c.accuracy + gGains[member * 7 + 3]) {
        gGains[member * 7 + 3] = stats->accuracy - fighter->c.accuracy;
    }
    if (gGains[member * 7 + 4] != 0 && stats->agility < fighter->c.agility + gGains[member * 7 + 4]) {
        gGains[member * 7 + 4] = stats->agility - fighter->c.agility;
    }
    if (gGains[member * 7 + 5] != 0 && stats->magic < fighter->c.magic + gGains[member * 7 + 5]) {
        gGains[member * 7 + 5] = stats->magic - fighter->c.magic;
    }
    if (gGains[member * 7 + 6] != 0 && stats->magicResistance < fighter->c.magicResistance + gGains[member * 7 + 6]) {
        gGains[member * 7 + 6] = stats->magicResistance - fighter->c.magicResistance;
    }
}

/* Work out how much each party member's stats grow after the battle. */
void growthWorkOut(void) {
    s32 i, j, n;
    s16 gain, sum;

    double min;
    Fighter *fighter;

    if (!(gFormationStar & 0x80)) {
        if (gSaveStars < 99) {
            GrowthStep *step = &gGrowthSteps[gSaveStars];

            gGrowthPoints = step->points * step->battles;
            gain = step->points;
            gGrowthTenths = step->tenths;
            for (i = 0, min = 0.0; i < 3; i++) {
                if (gResultParty[i] != 0xFF) {
                    fighter = &gResultFighters[i];
                    gGrowth[i].d[0] = growthOfBattles(fighter->c.hpGrowth);
                    if (gGrowth[i].d[0] < min) {
                        gGrowth[i].d[0] = min;
                    }
                    gGrowth[i].d[1] = growthOfBattles(fighter->c.strengthGrowth);
                    if (gGrowth[i].d[1] < min) {
                        gGrowth[i].d[1] = min;
                    }
                    gGrowth[i].d[2] = growthOfBattles(fighter->c.accuracyGrowth);
                    if (gGrowth[i].d[2] < min) {
                        gGrowth[i].d[2] = min;
                    }
                    gGrowth[i].d[3] = growthOfBattles(fighter->c.resistanceGrowth);
                    if (gGrowth[i].d[3] < min) {
                        gGrowth[i].d[3] = min;
                    }
                    gGrowth[i].d[4] = growthOfBattles(fighter->c.agilityGrowth);
                    if (gGrowth[i].d[4] < min) {
                        gGrowth[i].d[4] = min;
                    }
                    gGrowth[i].d[5] = growthOfBattles(fighter->c.magicGrowth);
                    if (gGrowth[i].d[5] < min) {
                        gGrowth[i].d[5] = min;
                    }
                    gGrowth[i].d[6] = growthOfBattles(fighter->c.magicResistanceGrowth);
                    if (gGrowth[i].d[6] < min) {
                        gGrowth[i].d[6] = min;
                    }
                }
            }
            gSave.growthPoints += gain;
            if (gSave.growthPoints > gGrowthPoints) {
                gSave.growthPoints = gGrowthPoints;
            }
            for (i = 0; i < 3; i++) {
                if (gResultParty[i] != 0xFF) {
                    fighter = &gResultFighters[i];
                    if (!(fighter->c.status & 0x80)) {
                        gGains[i * 7] = growthOfBattle(fighter->c.hpBefore, gGrowth[i].d[0], fighter->c.maxHp);
                        if (gGains[i * 7] < 0) {
                            gGains[i * 7] = 0;
                        }
                        gGains[i * 7 + 1] = growthOfBattle(fighter->c.strengthBefore, gGrowth[i].d[1], fighter->c.strength);
                        if (gGains[i * 7 + 1] < 0) {
                            gGains[i * 7 + 1] = 0;
                        }
                        gGains[i * 7 + 2] = growthOfBattle(fighter->c.resistanceBefore, gGrowth[i].d[3], fighter->c.resistance);
                        if (gGains[i * 7 + 2] < 0) {
                            gGains[i * 7 + 2] = 0;
                        }
                        gGains[i * 7 + 3] = growthOfBattle(fighter->c.accuracyBefore, gGrowth[i].d[2], fighter->c.accuracy);
                        if (gGains[i * 7 + 3] < 0) {
                            gGains[i * 7 + 3] = 0;
                        }
                        gGains[i * 7 + 4] = growthOfBattle(fighter->c.agilityBefore, gGrowth[i].d[4], fighter->c.agility);
                        if (gGains[i * 7 + 4] < 0) {
                            gGains[i * 7 + 4] = 0;
                        }
                        gGains[i * 7 + 5] = growthOfBattle(fighter->c.magicBefore, gGrowth[i].d[5], fighter->c.magic);
                        if (gGains[i * 7 + 5] < 0) {
                            gGains[i * 7 + 5] = 0;
                        }
                        gGains[i * 7 + 6] = growthOfBattle(fighter->c.magicResistanceBefore, gGrowth[i].d[6], fighter->c.magicResistance);
                        if (gGains[i * 7 + 6] < 0) {
                            gGains[i * 7 + 6] = 0;
                        }
                        growthLimit(i);
                    }
                }
            }
        }
    } else if (gSaveStars < 99) {
        resultSound(0x14);
        gStarGained = 1;
        gNewStar = 1;
        for (i = 0; i < 3; i++) {
            if (gResultParty[i] != 0xFF && !(gResultFighters[i].c.status & 0x80)) {
                gGains[i * 7] = gResultFighters[i].c.hpGrowth;
                gGains[i * 7 + 1] = gResultFighters[i].c.strengthGrowth;
                gGains[i * 7 + 2] = gResultFighters[i].c.resistanceGrowth;
                gGains[i * 7 + 3] = gResultFighters[i].c.accuracyGrowth;
                gGains[i * 7 + 4] = gResultFighters[i].c.agilityGrowth;
                gGains[i * 7 + 5] = gResultFighters[i].c.magicGrowth;
                gGains[i * 7 + 6] = gResultFighters[i].c.magicResistanceGrowth;
                growthLimit(i);
            }
        }
        gSave.growthPoints = 0;
        gSave.stars++;
        gSave.summonStars++;
        if (gSave.stars < 99) {
            gridRebuildAll();
        } else {
            gNewStar = 2;
        }
    }
    for (n = i = 0; i < 3; i++) {
        sum = 0;
        for (j = 0; j < 7; j++) {
            sum |= gGains[i * 7 + j];
        }
        if (sum) {
            gGrowthTurns[n++] = i;
        }
    }
}

/* Work everything out, if the battle was won. */
void resultWorkOut(void) {
    if (gBattleResult == 0) {
        growthWorkOut();
        resultDrops();
        if (gResultEquipmentBit2 != 0) {
            gMoneyFound = (gMoneyFound * 0x7D) / 100;
        }
        resultNameDrops();
    }
    memFree(gGrowthSteps);
    memFree(gDropTable);
    memFree(gStarPlaces);
    memFree(gItemInfos);
    memFree(gMostStats);
    gResultLoadStep += 1;
}

/* Is nobody hurt? */
u8 healNobodyHurt(void) {
    u8 r = 1;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gResultParty[i] != 0xFF && !(gResultFighters[i].c.status & 0x80) && gResultFighters[i].c.hp < gResultFighters[i].c.maxHp) {
            r = 0;
            gHurtCount++;
        }
    }
    return r;
}

/* Put the elements in order: for more than one who is hurt first those that heal all, the strongest first. */
void healSortElements(u16 *elements, u16 *counts) {
    s32 cnt[6];
    s32 i, j, k, n;

    for (i = 0; i < 0x90; i++)
        gHealFound[i] = gHealFoundCounts[i] = 0;
    for (i = 5; i >= 0; i--)
        cnt[i] = 0;
    for (i = 0; i < gHealGridCount; i++) {
        u16 v = elements[i];
        ElementUse *g = &gElementUses[v];
        u8 heals = g->heals;

        k = heals & 3;
        if ((heals & 0x80) != 0) {
            gHealFound[k * 0x30 + cnt[k * 2]] = v;
            gHealFoundCounts[k * 0x30 + cnt[k * 2]] = counts[i];
            cnt[k * 2]++;
        } else {
            {
                s32 column = k * 2;
                s32 start = (column + k) * 0x10;
                s32 h = cnt[column + 1] + 0x18;

                gHealFound[start + h] = v;
            }
            {
                s32 h = cnt[k * 2 + 1] + 0x18;

                gHealFoundCounts[k * 0x30 + h] = counts[i];
            }
            cnt[k * 2 + 1]++;
        }
    }
    if (gHurtCount >= 2) {
        n = 0;
        for (i = 2; i >= 0; i--) {
            for (j = 0; j < cnt[i * 2]; j++) {
                elements[n] = gHealFound[i * 0x30 + j];
                counts[n] = gHealFoundCounts[i * 0x30 + j];
                n++;
            }
        }
        for (i = 2; i >= 0; i--) {
            for (j = 0; j < cnt[i * 2 + 1]; j++) {
                s32 h = j + 0x18;

                elements[n] = gHealFound[i * 0x30 + h];
                counts[n] = gHealFoundCounts[i * 0x30 + h];
                n++;
            }
        }
    } else {
        n = 0;
        for (i = 2; i >= 0; i--) {
            for (j = 0; j < cnt[i * 2 + 1]; j++) {
                s32 h = j + 0x18;

                elements[n] = gHealFound[i * 0x30 + h];
                counts[n] = gHealFoundCounts[i * 0x30 + h];
                n++;
            }
        }
        for (i = 2; i >= 0; i--) {
            for (j = 0; j < cnt[i * 2]; j++) {
                elements[n] = gHealFound[i * 0x30 + j];
                counts[n] = gHealFoundCounts[i * 0x30 + j];
                n++;
            }
        }
    }
}

/* Count equal ones. */
void healCountEqual(void) {
    u8 pad[0x18];
    s32 i, j, n = 0;

    for (i = 0; i < gHealGridCount; i++) {
        for (j = 0; j < 0x90; j++) {
            if (gHealGrid[j] == gHealFound[i]) {
                gHealGridCounts[j]++;
                break;
            }
            if (gHealGrid[j] == 0) {
                n++;
                gHealGrid[j] = gHealFound[i];
                gHealGridCounts[j] = 1;
                break;
            }
        }
    }
    gHealGridCount = n;
    healSortElements(gHealGrid, gHealGridCounts);
}

/* Line of an element in the stock, a new one if there is none. */
u16 healStockLine(u16 element) {
    u8 r = 1;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] == element) {
            r = 0;
            break;
        }
    }
    if (r) {
        for (i = 0; i < 0xC0; i++) {
            if (gSave.elements[i] == 0) {
                gSave.elements[i] = element;
                break;
            }
        }
    }
    return i;
}

/* Which elements can heal: those in the grids up to the level that is left, and those in the stock. */
s32 healFindElements(void) {
    s32 i, j;
    u8 r;

    if (gPartyKind & 3) {
        return 1;
    }
    r = healNobodyHurt();
    if (r == 0) {
        for (i = 0; i < 3; i++) {
            Fighter *fighter = &gResultFighters[i];
            s32 offset = i * sizeof(Fighter);

            if (gResultParty[i] != 0xFF && (fighter->c.status & 0x80) == 0 && fighter->s.gridRow >= 0) {
                j = (fighter->s.gridRow + 1) * 10 - 1;
                if (j >= 0) {
                    do {
                        if ((((Fighter *)((u8 *)gResultFighters + (j * 2 + offset)))->gridState[0] & 0xC1) == 0 && fighter->grid[j] < 0x80) {
                            s32 h = fighter->grid[j];
                            ElementUse *use = gElementUses;

                            use += h;
                            if (use->icon & 0x40) {
                                if ((use->heals & 0x40) == 0) {
                                    gHealFound[gHealGridCount] = h;
                                    gHealGridCount++;
                                } else {
                                    u32 save = ((Fighter *)((u8 *)gResultFighters + (j * 2 + offset)))->gridSave[0];

                                    if (save != 0xFFFF) {
                                        if ((save & 1) == 0) {
                                            s32 z = healStockLine(h);

                                            gSave.elementCounts[z] += gSave.gridUses[save >> 1] & 7;
                                            gSave.gridUses[(u16)(save >> 1)] &= 0xF0;
                                        } else {
                                            s32 z = healStockLine(h);
                                            s32 saveByte = save >> 1;

                                            gSave.elementCounts[z] += (gSave.gridUses[saveByte] & 0x70) >> 4;
                                            gSave.gridUses[(u16)saveByte] &= 0xF;
                                        }
                                    }
                                }
                            }
                        }
                    } while (--j >= 0);
                }
            }
        }
        for (i = 0; i < 0xC0; i++) {
            if (gSave.elements[i] != 0 && gSave.elementCounts[i] != 0) {
                s32 h = gSave.elements[i];
                ElementUse *elementUse = &gElementUses[h];

                if (elementUse->icon & 0x40) {
                    if (elementUse->heals & 0x40) {
                        gHealStock[gHealStockCount] = h;
                        gHealStockLines[gHealStockCount] = i;
                        gHealStockCount++;
                    }
                }
            }
        }
        if (gHealGridCount != 0) {
            healCountEqual();
        }
        if (gHealGridCount == 0 && gHealStockCount == 0) {
            r = 1;
        }
    }
    return r;
}

/* Heal one member by so many points. */
u8 healOne(s32 points, u8 member) {
    u8 r = 0;
    Fighter *fighter;

    if (gResultParty[member] != 0xFF) {
        fighter = &gResultFighters[member];
        if (!(fighter->c.status & 0x80) && fighter->c.hp < fighter->c.maxHp) {
            fighter->c.hp += points;
            r = 1;
            if (fighter->c.hp >= fighter->c.maxHp) {
                fighter->c.hp = fighter->c.maxHp;
            }
        }
    }
    return r;
}

/* Use one element. */
void healUseElement(u16 element) {
    ElementUse *elementUse;
    u8 b;
    s16 v;
    s32 i;

    elementUse = &gElementUses[element];
    b = elementUse->heals;
    v = gHealAmounts[b & 3];
    if (b & 0x80) {
        for (i = 0; i < 3; i++)
            healOne(v, i);
    } else {
        for (i = 0; i < 3; i++) {
            if (healOne(v, i))
                break;
        }
    }
}

/* Heal; onlyGrids: not with the elements from the stock. */
void healParty(u8 onlyGrids) {
    u8 r = 0;
    s32 i;
    u8 n;
    u8 usesLeft;

    if (((gBattleResult != 1) && (gBattleResult != 3)) && (gBattleResult != 4)) {
        gHealTried = 1;
        for (i = 0; i < gHealGridCount; i++) {
            if (gHealGrid[i] != 0) {
                usesLeft = gHealGridCounts[i];
                while (usesLeft != 0) {
                    healUseElement(gHealGrid[i]);
                    usesLeft--;
                    if (1) {
                        r = healNobodyHurt();
                        if (r) {
                            break;
                        }
                    }
                }
                gHealGridCounts[i] -= usesLeft;
                r = healNobodyHurt();
                if (r) {
                    break;
                }
            }
        }
        for (i++; i < gHealGridCount; i++) {
            gHealGridCounts[i] = 0;
        }
        if ((r == 0) && (onlyGrids == 0)) {
            for (i = 0; i < gHealStockCount; i++) {
                if (gHealStock[i] != 0) {
                    n = gSave.elementCounts[gHealStockLines[i]];
                    usesLeft = n;
                    while (n != 0) {
                        healUseElement(gHealStock[i]);
                        n--;
                        if ((--gSave.elementCounts[gHealStockLines[i]]) == 0) {
                            gSave.elements[gHealStockLines[i]] = 0;
                        }
                        if (healNobodyHurt()) {
                            break;
                        }
                    }
                    gHealStockUsed[i] = usesLeft - n;
                    if (healNobodyHurt()) {
                        break;
                    }
                }
            }
        }
    }
}

/* Add what a character has gained. */
void growthAdd(u8 member) {
    Fighter *fighter = &gResultFighters[member];

    fighter->c.maxHp += gGains[member * 7];
    if (fighter->c.maxHp >= 1000) {
        fighter->c.maxHp = 999;
    }
    fighter->c.hp += gGains[member * 7];
    if (fighter->c.hp >= 1000) {
        fighter->c.hp = 999;
    }
    fighter->c.strength += gGains[member * 7 + 1];
    fighter->c.resistance += gGains[member * 7 + 2];
    fighter->c.accuracy += gGains[member * 7 + 3];
    fighter->c.agility += gGains[member * 7 + 4];
    fighter->c.magic += gGains[member * 7 + 5];
    fighter->c.magicResistance += gGains[member * 7 + 6];
}

/* 30 frames without buttons. */
static __inline__ void waitFrames(void) {
    while (--gResultWait != 0) {
        frameUpdate();
        gResultButtons[0] = 0;
        DrawSync(0);
        VSync(0);
    }
    gResultWait = 0x1E;
}

/* One character after the other shows what it has gained; yes goes on. */
void growthShowNext(void) {
    if (gNewStar == 0) {
        if (gGrowthShown != 0) {
            if (gGrowthTurns[0] != 0xFF) {
                growthAdd(gGrowthTurns[0]);
            }
            gGrowthShown = 0;
            gResultButtons[0] = 0;
            waitFrames();
        }
        if (gResultButtons[0] == 5) {
            controllerClear(gControllers);
            gResultButtons[0] = 0;
            gGrowthTurns[0] = gGrowthTurns[1];
            gGrowthTurns[1] = gGrowthTurns[2];
            gGrowthTurns[2] = 0xFF;
            resultSound(8);
            if (gGrowthTurns[0] != 0xFF) {
                growthAdd(gGrowthTurns[0]);
            }
            if (gGrowthTurns[0] == 0xFF) {
                gResultPage = 2;
            }
            waitFrames();
        }
        gGainsShown[2] = 0;
        gGainsShown[1] = 0;
        gGainsShown[0] = 0;
        if (gGrowthTurns[0] != 0xFF) {
            gGrowthDone[gGrowthTurns[0]] = 1;
            gGainsShown[gGrowthTurns[0]] = 1;
            gResultButtons[0] = 0;
        }
    } else if (gResultButtons[0] == 5) {
        controllerClear(gControllers);
        gResultButtons[0] = 0;
        gNewStar = 0;
    }
}

/* The first page: work everything out, then show it. */
void resultPageGrowth(void) {
    if (gPartyKind & 3) {
        gResultPage = 2;
        return;
    }
    if (gGrowthShown == 1) {
        resultWorkOut();
        gResultButtons[0] = 0;
        gGrowthShown = 2;
        return;
    }
    growthShowNext();
}

/* Fade out. */
s32 resultFadeOut(void) {
    s32 r = 1;

    while (filesLoading() != 0) {
    }
    if (gFadeOutStarts != 0) {
        flashMask0(0xFF, 0xFF, 0xFF, -1, 0x1E);
        resultSound(0x41);
        gResultSlides = 1;
        gFadeOutStarts = 0;
    } else {
        gFadeOutFrames++;
        if (gFadeOutFrames >= 0x1E) {
            r = 0;
        }
    }
    return r;
}

/* The buttons in the menu for healing. */
void healMenu(void) {
    switch (gResultButtons[0]) {
    case 2:
        gHealLine++;
        if (gHealLine >= 3) {
            gHealLine = 0;
        }
        resultSound(1);
        break;
    case 4:
        gHealLine--;
        if (gHealLine < 0) {
            gHealLine = 2;
        }
        resultSound(1);
        break;
    case 5:
        controllerClear(gControllers);
        gResultButtons[0] = 0;
        if (gHealLine != 2) {
            if (gSave.settings & 1) {
                gSave.story[0x1E8] = gHealLine;
            }
            resultNameHealElements();
            healParty(gHealKinds[gHealLine]);
            resultSound(8);
            gResultPage = 4;
            gResultButtons[0] = 0;
        } else {
            resultSound(8);
            gResultPage = 5;
            gResultButtons[0] = 0;
            while (--gResultWait != 0) {
                frameUpdate();
                gResultButtons[0] = 0;
                DrawSync(0);
                VSync(0);
            }
            gResultWait = 0x1E;
        }
        break;
    case 6:
        resultSound(6);
        gResultPage = 5;
        gResultButtons[0] = 0;
        break;
    }
}

/* Always 1. */
static __inline__ s32 chk(u8 x) {
    s32 r = 1;

    if (x == 0) {
        r = 1;
    }
    if (x == 1) {
        r = 1;
    }
    return r;
}
/* The pages one after the other. */
u8 resultPages(void) {
    u8 r = 1;
    u8 k = 0;
    unsigned char new_var;

    new_var = chk(r);
    switch (gResultPage) {
    case 1:
        if ((++gGrowthFrames) >= 4) {
            resultPageGrowth();
        }
        break;
    case 2:
        if (new_var) {
            k = healFindElements();
            if (gSave.settings & 1) {
                gHealLine = gSave.story[0x1E8];
            }
        }
        gResultPage = (k * 2) + 3;
        break;
    case 3:
        healMenu();
        break;
    case 4:
        if (gPartyKind & 3) {
            gResultPage = 6;
        } else if (gResultButtons[0] == 5) {
            controllerClear(gControllers);
            gResultButtons[0] = 0;
            resultSound(8);
            gResultPage = 5;
        }
        break;
    case 5:
        if (gPartyKind & 3) {
            gResultPage = 6;
        } else {
            gResultCornerSign = 6;
            if (gResultButtons[0] == 5) {
                controllerClear(gControllers);
                gResultButtons[0] = 0;
                gResultPage = 6;
                resultSound(8);
                while ((--gResultWait) != 0) {
                    frameUpdate();
                    gResultButtons[0] = 0;
                    DrawSync(0);
                    VSync(0);
                }
                gResultWait = 0x1E;
            }
        }
        break;
    case 6:
        gResultButtons[0] = 0;
        gResultEnds = 1;
        r = resultFadeOut();
        break;
    }
    return r;
}

/* One frame of the screen; 0: it is over. */
u8 resultFrame(void) {
    s32 r = 1;

    if (gResultPaused != 0) {
        if (gPartyKind & 3)
            goto end;
        resultDrawPause();
    } else {
        r = ((s32 (*)(void))resultPages)(); /* FAKE: its result is a byte */
        if (!(gPartyKind & 3)) {
            resultMoveWindows();
        } else if (gResultSkipSlide != 0) {
            gResultPage = 1;
            gResultSkipSlide = 0;
        }
    }
    if (!(gPartyKind & 3)) {
        resultDrawCornerSign();
        resultDrawParty();
        resultDrawPage();
        resultDrawPortraits();
        resultDrawBackground();
    }
end:
    return r;
}

/* Take up to n of item id from the inventory; returns how many were taken. */
u8 itemTake(u16 id, s16 n) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] == id) {
            s16 elementCount = gSave.elementCounts[i];

            r = elementCount;
            if (r - n <= 0) {
                gSave.elementCounts[i] = 0;
                gSave.elements[i] = 0;
                /* FAKE: leaves no code; the nesting raises the weight of r, so it gets its register first */
                do {
                    do {
                        do {
                            do {
                                do {
                                    do {
                                        do {
                                            do {
                                                if (r)
                                                    elementCount = 1;
                                            } while (0);
                                        } while (0);
                                    } while (0);
                                } while (0);
                            } while (0);
                        } while (0);
                    } while (0);
                } while (0);
            } else {
                r = n;
                gSave.elementCounts[i] = elementCount - n;
            }
        }
    }
    return r;
}

/* Write everything to the save data. */
s32 resultSave(void) {
    u8 alive[8];
    s32 i, j;
    u32 v;
    u32 n;
    u8 isUsed;
    s32 offset, r;
    SaveData *g, *data;
    Fighter *fighter, *row;
    u32 low;

    DrawSync(0);
    VSync(0);
    for (i = 0, g = &gSave; i < 3; i++) {
        row = &gResultFighters[i];
        offset = i * sizeof(Fighter);
        if ((gPartyKind & 1) == 0 && gResultParty[i] != 0xFF) {
            alive[i] = 1;
            row->c.status2 = 0;
            row->c.status &= 0x39;
            if (gEncounter == 0x1D8 && gBattleResult != 2) {
                row->c.status = 0;
                fighter = row;
            } else {
                fighter = row;
            }
            if (fighter->c.hp > fighter->c.maxHp) {
                fighter->c.hp = fighter->c.maxHp;
            }
            if (fighter->c.status & 0x80) {
                alive[i] = 0;
            }
            if (fighter->c.hp == 0) {
                fighter->c.hp = 1;
            }
            for (j = 0; j < 0x50; j++) {
                ElementUse *elementUse = &gElementUses[fighter->grid[j]];

                if (elementUse->heals & 0x40) {
                    v = ((Fighter *)((u8 *)gResultFighters + (j * 2 + offset)))->gridSave[0];
                    if (v != 0xFFFF) {
                        /* top up the stack from the inventory, to at most 5 */
                        if ((v & 1) == 0) {
                            data = (SaveData *)((v >> 1) + (s32)g);
                            low = data->gridUses[0] & 7;
                            n = (u8)low;
                            if (low)
                                low = 1; /* FAKE: leaves no code, keeps low alive */
                            if (n < 5) {
                                r = 5;
                                r -= n;
                                r = ((s32 (*)(u16, s16))itemTake)(fighter->grid[j], r); /* FAKE: its result is a byte */
                                data->gridUses[0] = (data->gridUses[0] & 0x70) | (n + r);
                            }
                        } else {
                            data = (SaveData *)((v >> 1) + (s32)g);
                            low = data->gridUses[0] & 0x70;
                            n = (u8)low >> 4;
                            if (n < 5) {
                                r = 5;
                                r -= n;
                                r = ((s32 (*)(u16, s16))itemTake)(fighter->grid[j], r); /* FAKE: its result is a byte */
                                data->gridUses[0] = (data->gridUses[0] & 7) | ((n + r) << 4);
                            }
                        }
                    }
                }
            }
            memmove((u8 *)(gResultParty[i] * sizeof(Character) + (s32)g), fighter, sizeof(Character));
        }
    }
    if (gStarGained != 0 && gSaveStars < 99) {
        for (i = 0; i < 0x2C; i++) {
            growthNextStar(i);
        }
    }
    gSave.money += gMoneyFound;
    if (gSave.money > 9999999) {
        gSave.money = 9999999;
    }
    for (i = 0; i < 6; i++) {
        if (gFoundFonts[i] & 0x8000) {
            isUsed = 1;
            for (j = 0; j < 0xC0; j++) {
                if (gFound[i] != 0 && gFound[i] == gSave.elements[j]) {
                    gSave.elementCounts[j]++;
                    if (gSave.elementCounts[j] >= 100) {
                        gSave.elementCounts[j] = 99;
                    }
                    isUsed = 0;
                    break;
                }
            }
            if (isUsed) {
                for (j = 0; j < 0xC0; j++) {
                    if (gFound[i] != 0 && gSave.elements[j] == 0) {
                        gSave.elements[j] = gFound[i];
                        gSave.elementCounts[j] = 1;
                        break;
                    }
                }
            }
        } else {
            isUsed = 1;
            for (j = 0; j < 0x180; j++) {
                if (gFound[i] != 0 && gFound[i] == gSave.items[j]) {
                    gSave.itemCounts[j]++;
                    if (gSave.itemCounts[j] >= 100) {
                        gSave.itemCounts[j] = 99;
                    }
                    isUsed = 0;
                    break;
                }
            }
            if (isUsed) {
                for (j = 0; j < 0x180; j++) {
                    if (gFound[i] != 0 && gSave.items[j] == 0) {
                        gSave.items[j] = gFound[i];
                        gSave.itemCounts[j] = 1;
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] == 0) {
            gSave.elementCounts[i] = 0;
        }
        if (gSave.elementCounts[i] == 0) {
            gSave.elements[i] = 0;
        }
        if (gSave.elementCounts[i] >= 100) {
            gSave.elementCounts[i] = 99;
        }
    }
    DrawSync(0);
    VSync(0);
    packetBuffersFree();
    taskMemoryFree();
    if ((gPartyKind & 3) == 0) {
        memFree(gElementUses);
        memFree(gResultTexts);
        fileClose(gResultPictures);
        memFree(gResultPictures);
    }
    DrawSync(0);
    VSync(0);
    DrawSync(0);
    VSync(0);
    SetDispMask(1);
}

/* The whole screen; called from the battle. */
void resultMain(void) {
    RECT r;
    u8 k = 1;

    setRECT(&r, 0x200, 0x100, 0xC0, 0x100);
    ClearImage(&r, 0, 0, 0);
    gOldFrameMode = gRepeatMask;
    gRepeatMask = 0x3F;
    ((Controller *)gControllers)->holdTime = 0;
    controllerClear(gControllers);
    resultLeaveBattle();
    gPauseAllowed = 0;
    resultLoadTables();
    gResultButtons[0] = 0;
    if (gBattleResult == 1 || gBattleResult == 3 || gBattleResult == 4 || gEncounter == 0x1DD) {
        gResultSoundOn = 0;
        SetDispMask(0);
    }
    flashMask0(0x40, 0x40, 0x40, 3, 0);
    flashMask0(0, 0, 0, -1, 0x3C);
    flashMask1(0, 0, 0, -1, 0);
    resultLoadNext();
    resultSound(0x47);
    resultFrameBegin();
    resultFrameEnd();
    resultFrameBegin();
    resultFrameEnd();
    resultFrameBegin();
    resultFrameEnd();
    gResultEnds = 0;
    while (k) {
        resultFrameBegin();
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        resultNextLoaded();
        k = resultFrame();
        resultFrameEnd();
        gResultFrames++;
    }
    while (filesLoading() != 0) {
    }
    resultSave();
    gRepeatMask = gOldFrameMode;
}

INCLUDE_RODATA("asm/ov_result/nonmatchings/result", gResultRodata);
