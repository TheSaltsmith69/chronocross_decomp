/* What the files of the menu (src/ov_menu) share: memory card and saved games so far. */
#ifndef MENU_H
#define MENU_H

#include "field.h"

/* The first 0x180 bytes of a file on the memory card, as the PlayStation wants them. */
typedef struct {
    u16 magic;                /* "SC" */
    u8 type, blocks;
    u8 title[0x20];           /* Shift-JIS */
    u8 info[0x20];            /* 0x24, for the list of files: name of character 0, party, time,
                               * money, stars, place, New Game+ (bits, see saveWrite) */
    u8 info20[0xC];
    u16 npocketIcons;         /* 0x50, pictures for the PocketStation, see image */
    u8 id[4];                 /* "CRD0" */
    u8 pad56[0xA];
    u16 clut[16];             /* 0x60 */
    u8 icon[0x80];            /* 0x80 */
    u8 image[0x80];           /* 0x100, black and white, for the PocketStation, from resource "bwNN" */
} CardHeader;

/* The game's own part: what does not fit in whole bytes is packed in bits (savePack). */
typedef struct {
    s32 keyItems0, keyItems1;               /* 0x00, as in SaveData */
    u16 story[0x200];            /* 0x08 */
    s32 time;                 /* 0x408, frames */
    s32 money;
    s32 recruited[2];
    s32 growthPoints;                 /* 0x418 */
    u8 party[4];               /* 0x41C */
    s32 settings;                 /* 0x420 */
    u8 stars, summonStars;            /* 0x424 */
    u8 pad426[2];
    u8 bits[0x1A50];          /* 0x428 */
    s32 version;              /* 0x1E78 */
    s32 checksum;             /* 0x1E7C */
} CardData;

typedef struct {
    CardHeader header;
    CardData data;            /* 0x180 */
} CardFile;                   /* 0x2000, one block */

typedef struct { u8 b[0x80]; } CardSector;

/* Results of a card operation (cardSync). */
typedef enum { CARD_OK, CARD_TIMEOUT, CARD_ERROR, CARD_NEW, CARD_UNFORMATTED } CardResult;

extern s32 gCardLoadResult;            /* 1: loaded, 2: wrong checksum */
extern s32 gCardBusyWith;            /* what the card is busy with, 0: nothing */
extern s32 gCardStep;            /* 1: asked for the card, 2: its file table, 3: read, 4: write */
extern s32 gCardError;            /* what went wrong */
extern s32 gCard;            /* card, 0 or 1 */
extern s32 gCardUnused3CB4; /* only cleared */
extern s32 gCardTriesLeft;            /* tries left */
extern s32 gCardStates[2];         /* state of each card: 1: there, 4: file table read, 8: not
                                   * formatted, 0x10: files listed, 0x20: headers read */
extern s32 gCardFailures;            /* failures in a row */
extern s32 gCardWriteStep;            /* writing: 1: data, 2: the last part */
extern s32 gCardLoadsGame;            /* a saved game is being loaded */
extern CardData *gCardData;      /* while loading, the whole CardFile */
extern char gCardNumbersSjis[][5];      /* numbers for the titles, Shift-JIS */
extern s32 gCardEventsForgotten;
extern u16 gRealPortrait0, gRealPortrait1 asm("gRealPortrait0+2"), gRealPortrait2;   /* real portraits of the party while others are shown */
extern u8 gCardPortraits[3];          /* portraits of the file shown */
extern s32 gCardPlusState;            /* its story[0x3F]: neither 1 nor 2 may be chosen for Continue+ */
extern s32 *gBitsStart;           /* the stream of bits: start, */
extern u8 *gBitsData;            /* data after its length, */
extern u32 gBitsCount;            /* bits so far */
extern s32 gCardPartSize;            /* size of the part being written */
extern s32 gCardEventsArrived[4];         /* events that arrived: done, error, timeout, new card */
extern s32 gCardHeaderFile;            /* file whose header is read */
extern CardHeader *gCardHeaders;    /* headers of all files */
extern CardHeader gCardHeader;
extern s32 gCardOpenFile;            /* open file */
extern s32 gCardFileCounts[2];         /* files on each card */
extern s32 gCardSwDone, gCardSwError, gCardSwTimeout, gCardSwNew;   /* events */
extern char gCardFileName[];         /* file name */
extern s32 gCardBlocksUsed[2];         /* blocks in use on each card */
extern DIRENTRY gCardFiles[15][2];
extern s32 gCardHwDone, gCardHwError, gCardHwTimeout, gCardHwNew;   /* events */
extern s32 gCardWritten;            /* bytes written */
extern s32 gCardWrittenBefore;            /* and before the last part */
extern s32 gCardFileOfBlock[][2];       /* file in each block */

/* Pages of the memory card screen. */
typedef enum {
    PAGE_START,               /* save or load? */
    PAGE_SLOT,                /* which card? */
    PAGE_CHECK,
    PAGE_SAVE = 0x10,         /* choose a file */
    PAGE_SAVING,
    PAGE_OVERWRITE,           /* sure? */
    PAGE_LOAD = 0x20,
    PAGE_LOADING,
    PAGE_FORMAT = 0x30,       /* sure? */
    PAGE_FORMATTING,
    PAGE_FORMATTED,
    PAGE_NO_CARD = 0x40,
    PAGE_SAVE_FAILED,
    PAGE_LOAD_FAILED,
    PAGE_DAMAGED,
    PAGE_NO_DATA = 0x50,
    PAGE_FORMAT_FAILED = 0x60,
    PAGE_FULL = 0x70
} CardPage;

typedef struct {
    s32 mainMember, mainLine; /* 0x00, cursor of the main page */
    s32 item;                 /* 0x08 */
    s32 lastItem;     /* 0x0C */
    s32 page;                 /* 0x10 */
    s32 member, mainLineKept, slide, listFrames, levelFrames, top, unused2C; /* 0x14, member: the chosen one; slide, ...Frames: frames of moving parts; top: first line that is seen */
    s32 line[4];      /* 0x30, cursor on each page */
    s32 last[2];              /* 0x40, lowest line of the cursor on each page */
    s32 count;                /* 0x48, lines in the list */
    s32 frames;               /* 0x4C, a counter */
    s32 delay;                /* 0x50, until buttons work again */
    s32 unused54, pageChanges, nextPage, pageWait;
    s32 firstPage;            /* 0x64, for the next time the menu opens */
    s32 unusedSlots[5]; /* 0x68 */
    s32 texts[0x40];  /* 0x7C */
    char *end;                /* 0x17C, for strtoul */
    Equipment *equipment;     /* 0x180 */
} Menu;

#define pressedAlone(b) ((PAD.pressed & (b)) && (PAD.held & (0xFFFF ^ (b))) == 0)

extern Menu gMenu;
extern s32 gPortraitsLoaded;            /* the portraits are loaded */
extern s32 gPortraitsReady;            /* how many are, while loading */
extern s32 gMenuBrightness;            /* brightness of the menu, 0x80: full */
extern s32 gMemberX[4], gMemberY[4];
extern s32 gPortraitX[4], gPortraitY[4];   /* offset of each portrait */
extern s16 gMainAsksTakeOff, gMainAnswerNo;
extern s32 gFirstMemberBefore;            /* first party member to put back, -1: none */
extern s32 gPartyCount;            /* members of the party */
extern s32 gMenuLeavesPage;            /* a page is being left */
extern s32 gMenuBlackFrames;            /* frames until the next one comes */
extern s32 gMenuButtonsOn;            /* buttons work */
extern volatile s32 gMenuPictureReady;   /* a new picture is ready */
extern volatile s32 gMenuPictureField;   /* field (odd or even) of the last picture */
extern s32 gMenuDrawTime;            /* time it took to draw */
extern s32 gMenuDrawStart;
extern s32 gLetterClutOffset; /* which palettes the letters use */
extern void (*gPageInits[8])(void);        /* set a page up */
extern s32 (*gPageRunners[8])(s32 buffer);   /* a frame of it; the next page + 1, or -1: leave the menu */
extern DrawBuffer *gMenuBuffer;    /* buffer being filled */
extern void *gMenuExtraLetters;          /* "gaij", extra letters */
extern void *gMenuIcons;          /* "icon" */
extern s32 gMenuVblankCall[2];         /* callback for each VSync */
extern Model *gMenuOrnament;         /* "deco" */
extern Model *gMenuNeedle;         /* "hari", the needle */
extern Model *gMenuOrnament1;         /* "dec1" */
extern void *gPortraitFile;
extern void *gMenuDigits;          /* "suji", digits */
extern s32 gMenuGameLoaded;            /* a game was loaded */
extern volatile s32 gMenuUploading;   /* no drawing while textures are uploaded */
extern s32 gMenuKind;            /* 0: the menu, 1: New Game or Continue, 2: New Game+ or Continue+,
                                   * 3: a place to save */
extern void *gMenuWindowParts[9];       /* window parts: main, gree, whit, kuro, red, yell, blue, roll, nije */
extern s32 *gStoryNames;           /* "stbl", names of the story's parts for the list of files */

/* the memory card screen */
extern u8 gBitMasksHigh[8];          /* 0xFF << n */
extern u8 gBitMasksLow[8];          /* 0xFF >> (8 - n) */
extern s32 gCardBlock;            /* block the cursor is on */
extern s32 gCardSaves;            /* to be saved: 1: new file, 2: over an old one */
extern s32 gCardLoads;            /* to be loaded */
extern s32 gCardPackedSize;            /* size of the packed data */
extern s32 gCardFrames;            /* frames */
extern s32 gCardTextsShown;            /* the file's texts: 2: shown */
extern s32 gCardPortraitsLeft;            /* portraits to upload */
extern s32 gCardFileChanged;            /* another file: load its portraits */
extern s32 gCardPageBack;            /* page to go back to */
extern s32 gCardSoundPlayed;            /* the sound at the end was played */
extern s32 gCardFormatStarted;            /* formatting was started */
extern s32 gCardProgress;            /* progress shown, * 0x100 */
extern s32 gCardSyncCount; /* only counted */
extern s32 gCardDelay;
extern s32 gCardPortraitsStop;            /* loading of portraits is being stopped */
extern s32 gCardPortraitCount;            /* portraits to draw */
extern void *gCardPortraitFiles[3];       /* buffers for them */
extern FileLoad gCardPortraitLoads[];
extern void *gCardTitleParts;          /* "titl", window parts */
extern void *gCardVramKept;          /* what was in VRAM where the menu's textures went */
extern u8 gCardProgressShown;             /* progress shown, 0xFF: done */

/* the menu's pages */
extern void (*gPageLoaders[8])(void);
extern s32 gMainPageChosen; /* page of the main menu on which OK was pressed; 4: the list of all characters */
extern s32 gMainListTop; /* list of all characters: first line shown */
extern s32 gMainListLine; /* and the cursor's line */
extern s32 gMainListArrow; /* arrows that move to and fro, * 0x10000 */
extern s32 gMainArrow1;
extern s32 gMainArrow3;
extern VECTOR gShadowPlane;
extern s32 gShadowUnused; /* only cleared */
extern s32 gStatusDistance; /* distance of the camera */
extern s32 gStatusNearest; /* and the smallest one, from the character's text file */
extern s32 gStatusTurns; /* the model turns by itself */
extern s32 gStatusMotionOn; /* 0: the page is being left */
extern s32 gStatusLeaves; /* 1: back, 2, 3: the character before or after */
extern s32 gStatusTextLines; /* lines of the text about the character, 7 at most */
extern s32 gStatusBlinkFrames; /* frames until the eyes shut or open */
extern s32 gStatusEyesShut;
extern s32 gElemDrawsGrid; /* the two halves of the page are drawn in turns: the grid */
extern s32 gElemDrawsList; /* and the list */
extern s32 gItemScrollArrow;
extern s32 gItemUseArrow;
extern s32 gItemListArrow;
extern s32 gElemGridCursorOff; /* the cursor in the grid waits */
extern s32 gElemListCursorOff; /* the cursor in the list waits */
extern s32 gElemFromList; /* an element of the list was chosen first */
extern s32 gElemFromGrid; /* a place in the grid was chosen first */
extern s32 gElemSlide; /* the column of the grid slides to another level: pixels */
extern s32 gElemSliding;
extern s32 gElemSlideStep; /* 0, 1: out, 2, 3: in */
extern s32 gElemSlideSpeed;
extern s32 gElemSlideEnd;
extern s32 gElemListWaits; /* draw the list again soon */
extern s32 gElemListDelay;
extern s32 gElemGridEntered;
extern s32 gElemListX;
extern s32 gElemListY;
extern s32 gElemGridX;
extern s32 gElemGridY;
extern s32 gElemInfoX;
extern s32 gElemInfoY;
extern s32 gElemWasPut; /* show the element that was put last */
extern s32 gElemQuestion; /* 1: remove all?, 2: fill, 3: fill the blanks, 4: sort by */
extern s32 gElemSwapping; /* two places of the grid change */
extern s32 gElemSwapLevel; /* level of the first */
extern s32 gElemSwapElement; /* and what is in it */
extern s32 gElemAutoSide; /* the first lines are "Auto Allocate" and "Fill Blanks", not "Remove All" and "Remove" */
extern s32 gElemFlipDelay;
extern s32 gElemFlipsSides; /* draw the halves in turns all the time: nothing sets it */
extern s32 gElemSideArrow;
extern s32 gElemScrollArrow;
extern s32 gEquipListNew; /* the list has to be made again */
extern s32 gEquipShowsChange; /* show in colours what the item would change */
extern s32 gEquipCanPut;
extern s32 gEquipDrawsLeft;
extern s32 gEquipDrawsRight;
extern s32 gEquipScrollArrow;
extern s32 gFrameLoading; /* a window frame is being loaded */
extern s32 gFrameChanging;
extern s32 gFrameChangeStep; /* 0, 1: to the left, 2, 3: to the right */
extern s32 gFramePreviewX;
extern s32 gFrameJustLoaded; /* do not draw the preview in this frame */
extern u8 gSettingsJapanese[][0x12];
extern u8 gButtonsJapanese[][0x12];
extern u8 gFrameNamesJapanese[][0x14];
extern s32 gLoadingPicture;
extern s32 gLoadingFrames;
extern s32 gButtonsArrow;
extern s32 gFrameArrow;
extern s32 gCardUnused3C80; /* only cleared */
extern SVECTOR *gStatusVertBuffer;
extern s32 gMainPageBefore; /* page to go back to */
extern s32 gShadowModelH26;
extern s32 *gStatusTables;
extern Actor *gMenuActor; /* the character that the menu shows */
extern s32 gStatusArg;
extern s32 gStatusAngleY;
extern s32 gStatusAngleX;
extern SVECTOR gStatusCamera;
extern s32 gStatusMotion; /* motion shown, 0 to 2 */
extern s32 gStatusShowsText;
extern u32 *gStatusWeaponFile;
extern s32 gStatusTablesSize;
extern void *gStatusElementFile;
extern BattleChar gStatusCaster;
extern BattleCharFunc gStatusFinderBefore; /* the finder that was set before */
extern FileLoad gStatusLoads[4];
extern u8 *gStatusTexts[8];
extern Element *gElements; /* table of all elements */
extern ElementUse *gMenuElementUses;
extern s16 *gMenuElementList;
extern void *gItemVramKept; /* what was in VRAM where the page's textures went */
extern FileLoad gElementLoads[4];
extern s32 gItemListTop; /* list of characters: first line shown */
extern s32 gItemNamesDrawn; /* names drawn so far, of 12 */
extern s32 gItemFirstMember; /* first party member before */
extern void *gElemFile;
extern s16 gElemLevelNow[16]; /* elements of the level shown, -1: no place */
extern s16 gElemLevelNext[12]; /* and of the one that slides in */
extern void *gElemSmallGrid;
extern void *gElemParts;
extern s32 gElemLevel; /* level shown */
extern void *gElemVramKept; /* what was in VRAM where the page's textures went */
extern s16 *gElemFillLists[8]; /* elements to fill a grid with, a list for each kind */
extern u8 gElemFillCounts[8];
extern void *gEquipUses;
extern s16 *gEquipList;
extern void *gEquipTexts;
extern FileLoad gEquipLoads[4];
extern s32 gEquipHalfWanted; /* half of the page to draw again */
extern s32 gEquipHalfDelay; /* and in how many frames */
extern void *gKeyItemTexts;
extern s16 *gKeyItemLines;
extern s32 gKeyItemPictureNew; /* another picture has to be loaded */
extern s32 gKeyItemPictureState; /* 1: loading, 2: shown */
extern void *gKeyItemPicture;
extern u32 gKeyItemPictureSize;
extern s32 gKeyItemLoadOld; /* the picture being loaded is not wanted any more */
extern void *gFrameFile;

void menuLoop(void);              /* the menu */
void menuPictureOff(void);
void menuPictureOn(void);
void menuEmpty(void);
void startScreen(void);           /* the start screen */
void menuSavePoint(void);         /* a place to save */
void menuExtraLetter(s32 col, u16 *dst, s32 blk);
void menuMakeGlyph(s32 col, u16 *buf, u16 *src);
void menuLoadPalette(void);
s32 menuUploadText(u8 *text, s32 pos);
s32 menuNameWidth(u8 *text);         /* width of a name */
void menuGreyPalette(void);
void menuDrawLetter(s32 x, s32 y, FontLetter *letter, void *ot, s32 paletteRow, s32 col);
s32 menuTextWidth(const u8 *str);         /* width of a text */
void menuDrawTiles(s32 x, s32 y, s32 n, s32 tile, u32 col);
void menuTextToSjis(u8 *dst, u8 *src);
void menuDrawSmallDigits(s32 x, s32 y, u8 *text, s32 col, void *ot);
void menuDrawFontDigits(s32 x, s32 y, u8 *text, s32 unused, s32 col);
void menuPortraitKeep(s32 first);
u8 *menuArchiveText(s32 table, s32 number);
void menuDrawCursorLeft(s32 x, s32 y, s32 lit, void *ot);
void menuDrawCursorFaint(s32 x, s32 y, s32 lit, void *ot);
void menuDrawParts(u32 *list, void *ot, s32 col, s32 blend);
void menuDrawPortrait(s32 i, s32 x, s32 y, void *ot, u32 color);
void menuDrawNeedle(s32 x, s32 y, s16 angle, void *ot);
void menuDrawMember(s32 boxX, s32 boxY, s32 member, s32 type, void *ot);
void menuDrawColumn(s32 n, void *ot, s32 parts, s32 page);
void menuDrawSmallGrid(s32 x, s32 y, s32 n, void *ot);
void menuClearOffsets(void);
void menuDrawModelTurned(s32 x, s32 y, s32 size, s32 turn, s32 narrow, s32 anim, Model *model, void *unused, u32 rgb);
s32 menuPortraitOf(s32 character);
void menuDrawLineFrame(s32 x, s32 y, void *ot);
void menuLoadFirstPortrait(s32 load);
s32 menuFirstMember(void);
void menuFirstMemberBack(s32 load);
void mainPageOpenCharacters(void);
void menuPortraitRestore(void);
void menuSetLine(s32 line);
void menuDrawBackground(u32 *ot);
void menuDrawBackgroundWide(u32 *ot);
void menuDrawModel(s32 x, s32 y, s32 size, Model *model, u32 *ot);
void menuDarken(s32 amount, u32 *ot);
void menuPortraitsLoad(void);
s32 menuPortraitsLoaded(void);
void mainPageInit(void);
void itemRestoreVram(void);
void cardPageInit(void);
void cardPageRestoreVram(void);
s32 _card_format(s32 channel);       /* format a card */
s32 menuDrawName(u8 *text, s32 x, s32 y, u32 col);    /* draw a name */
s32 menuDrawText(const u8 *text, s32 x, s32 y, u32 col);    /* draw a text */
void menuDrawDigits(s32 x, s32 y, u8 *text, void *ot, s32 col);  /* draw numbers */
void menuDrawDigitsWhite(s32 x, s32 y, u8 *text, void *ot);
void menuDrawSmallDigitsWhite(s32 x, s32 y, u8 *text, void *ot);
u8 *menuMessage(void *messages, s32 n);
void menuDrawPart(s32 x, s32 y, void *parts, s32 n, void *ot, s32, s32 col);    /* draw a window part */
void menuDrawCursor(s32 x, s32 y, s32, void *ot);  /* draw the cursor */
void cardDrawColumn(s32 sel, void *ot, s32, s32 kind);
void menuPlaySound(s32 sound);
void menuPlaySoundVoices(s32 sound, s32 voices);
void cardDrawFileIcon(s32 x, s32 y, s32 n, void *ot, s32 col); /* draw the icon of file n */
void cardButtonsOn(void);
void cardButtonsOff(void);
void cardSetMessages(s32 page);
void cardDrawBlockFrame(s32 left, s32 top, s32 n, void *ot);
s32 cardBlockIsOurs(s32 block);
s32 cardFreeNumber(void);
void cardDrawBlocks(s32 x, s32 y, s32 sel, void *ot);
void cardDrawProgress(s32 x, s32 y, void *ot);
void cardDrawSummary(s32 x, s32 y, s32 block, void *ot);
void cardLoadPortraits(s32 first, s32 second, s32 third);
s32 cardUploadPortraits(void);
void cardDrawPortraits(s32 x, s32 y, void *ot);
void cardMoveCursor(void);
s32 cardPage(s32 buffer);
void cardHandle(s32 op, s32 event);
void cardStop(void);
void cardCheck(void);
void cardReadTable(void);
void cardListFiles(void);
void cardReadHeader(void);
void saveLoad(s32 file);
void saveWrite(s32 file, s32 exists);
s32 menuCharacterOf(s32 character);
void cardReadFileIcon(s32 num, void *icon, void *clut);
void elemLockPlaces(s32 character);
typedef struct { u8 pad0[6]; s16 v2; s32 v01; } ActorFT3;    /* offsets of the vertices; < 0: one of the last faces' */
typedef struct { u8 pad0[8]; s32 v01, v23; } ActorFT4;
void cardStart(void);
void mainPageDrawCharacters(s32 left, s32 top);
s32 mainPage(void);
void shadowOfCharacter(Actor *actor, u32 *ot);
void shadowFlatten(Actor *actor, s16 *verts);
void shadowDrawActor(Actor *actor, u32 *ot);
void shadowActorTriangles(u8 *v, s16 n, ActorFT3 *face, void *ot);
void shadowActorQuads(u8 *v, s16 n, ActorFT4 *face, void *ot);
void shadowOfWeapon(Actor *actor, s32 n, u32 *ot);
void shadowDrawModel(Model *model, u32 *ot);
void shadowModelTriangles(SVECTOR *v, u16 n, ModelGT3 *face, void *ot);
void shadowModelQuads(SVECTOR *v, u16 n, ModelGT4 *face, void *ot);
BattleChar *statusCharacter();
void statusBeginLoad(void);
void statusRemoveEffects(void);
void statusPageInit(void);
void statusDraw(void);
s32 statusPage(s32 arg);
void itemBeginLoad(void);
void itemPageInit(void);
void itemOpenCharacters(void);
void itemDrawCharacters(s32 left, s32 top);
s32 itemPage(void);
void elemBeginLoad(void);
s32 elemLowestLevel(s32 character);
void elemPageInit(void);
void elemLeave(void);
s32 elemUnderCursor(void);
s32 elemInHand(void);
s32 elemCountUnderCursor(void);
s32 elemOnLine(s32 line);
s32 elemCountOnLine(s32 line);
s32 elemLevelsUp(s32 element);
s32 elemLevel(s32 element);
void elemTakeAll(s32 character);
void elemDrawSmallGrid(s32 x, s32 y, s32 lit, void *parts, u32 *ot);
s32 elemHighestLevel(s32 character);
s32 elemCanUse(s32 character, s32 element);
s32 elemFitsLevel(s32 i, s32 n);
s32 elemCountInGrid(s16 character, s16 id);
s32 elemFillValue(s16 character, s16 element);
void elemFillSort(s16 character, s16 list);
void elemFillMakeLists(void);
s16 elemFillFind(s16 character, s16 level, s16 otherLevels);
s32 elemFillLevel(s16 character, s16 level, s16 otherLevels);
void elemFillCharacter(s32 keep);
void elemFillParty(s32 keep);
void elemRazzlyName(u8 *text);
void elemShowList(void);
void elemShowListLater(void);
void elemShowListCount(void);
s32 elemNextLevel(s32 level, s32 upward);
void elemGoToLevel(s32 level, s32 direction);
void elemDrawLevel(void);
void elemDraw(void);
void elemDrawColumn(void);
s32 elemPage(void);
void equipBeginLoad(void);
void equipPageInit(void);
void equipDrawLeft(void);
void equipDrawRight(void);
void equipDrawAll(void);
void equipDrawHalfLater(s32 half, s32 delay);
void equipDrawHalfCount(void);
void equipDrawLeftEnd(void);
void equipDrawRightEnd(void);
void equipGlennSwords(s32 portrait);
void equipAddEffects(s32 character);
s32 equipPage(void);
void keyItemMakeList(void);
s32 keyItemOnLine(s32 line);
void keyItemPageInit(void);
void keyItemDrawPicture(s32 x, s32 y, void *ot, s32 col);
s32 keyItemPage(void);
void settingsJapanese(s32 which);
s32 settingsHasMotors(void);
s32 settingsHasSticks(void);
s32 settingsGet(s32 setting);
void settingsToggle(s32 setting);
void buttonsSet(s32 table, s32 place, s32 button);
void buttonsSwap(s32 table, s32 place1, s32 place2);
void buttonsDefault(s32 where);
void settingsPageInit(void);
void settingsDrawWindow(s32 x, s32 y, s32 w, s32 h);
void settingsDrawLoading(s32 x, s32 y);
void settingsDrawPreview(s32 x);
void settingsDrawBar(s32 x, s32 y, void *ot);
void settingsDrawLine(s32 message, s32 x, s32 y, s32 w, s32 nameColor, s32 firstColor, s32 secondColor);
void settingsDrawList(s32 x, s32 y);
void buttonsDrawHead(s32 n, s32 x, s32 y);
void buttonsDrawField(s32 x, s32 y);
void buttonsDrawFieldMore(s32 x, s32 y, s32 color);
void buttonsDrawBattle(s32 x, s32 y);
void buttonsDrawBattleMore(s32 x, s32 y, s32 color);
void buttonsDrawHelp(s32 x, s32 y);
void buttonsDrawPage(s32 page);
void settingsFrameLoad(s32 frame);
void settingsFrameLoaded(void);
void settingsFrameChange(void);
s32 settingsPage(void);
/* a stream of bits */
void bitsBegin(void *data);          /* start */
void bitsEnd(void *unused);            /* end */
s32 bitsRead(s32 count);              /* read n bits */
void bitsWrite(s32 v, s32 n); /* write n bits */
void cardEventDone();
void cardEventError();
void cardEventNew();
void cardEventTimeout();
s32 cardEventGet(void);           /* event that arrived */
void cardEventsForget(void);      /* forget old events */
s32 cardEventWait(void);          /* wait for the card */
void cardEventsClear(void);
s32 cardSync(s32 noWait, s32 *operation, s32 *result);
s32 cardExist(s32 port);
s32 cardAccept(s32 port);
s32 cardGetFiles(s32 port, char *name, DIRENTRY *entry, s32 *count);
s32 cardWriteFile(s32 port, char *name, void *buf, s32 offset, s32 size);
s32 cardReadFile(s32 port, char *name, void *buf, s32 offset, s32 size);
void cardClose(void);
s32 cardCreateFile(s32 port, char *name, s32 blocks);
s32 saveSum(void *data, s32 n);
void saveSeal(void);
s32 savePack(void);
void saveUnpack(void);
void saveFree(void);

#endif
