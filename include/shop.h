/* The element shop, the trader and the smith (src/ov_shop). */
#ifndef SHOP_H
#define SHOP_H

#include "field.h"

/* A thing of the list of items: 0x00-0x1F are materials, then weapons, armor, accessories. */
typedef struct {
    u32 users[2];             /* characters that can use it */
    s16 price;                /* / 10 */
    u8 kind;                  /* low half: 0: weapon, 1: armor, 2: accessory, 4: material */
    u8 flags;                 /* 0x20: cannot be taken apart, 0x80: cannot be sold */
} Item;

/* What a trader gives for elements. */
typedef struct {
    u8 item;
    u8 color;                 /* the elements must have one of these colors (Element.color), 0: any */
    u16 levels;               /* sum of the levels of all elements given */
} Trade;

/* all three */
extern volatile s32 gShopUploading;   /* no drawing while textures are uploaded */
extern s32 gShopBrightness;            /* brightness, 0x80: full */
extern s16 gShopCursorRed;            /* red of the cursor */
extern s16 gShopCursorRedStep;            /* and its direction */
extern s32 gShopNeedleLine;            /* line the needle points to */
extern s32 gShopNeedleAngle;            /* its angle */
extern s32 gShopNeedleSteps;            /* steps done on the way to the next line */
extern s32 gSmithNeedleLine, gSmithNeedleAngle, gSmithNeedleSteps;   /* the same for the second column */
extern u8 gShopSjisCodes[];           /* Shift-JIS for each letter of the game */
extern void *gShopWindowParts[8];       /* window parts: main, gree, whit, kuro, red, yell, blue, roll */
extern s32 *gShopExtraLetters;           /* "gaij", extra letters */
extern Model *gShopOrnament;         /* "deco" */
extern Model *gShopNeedle;         /* "hari", the needle */
extern void *gShopDigits;          /* "suji", digits */

/* the element shop */
extern s32 gShopSells;            /* 0: buy, 1: sell */
extern volatile s32 gShopPictureReady;   /* a new picture is ready */
extern volatile s32 gShopPictureField;   /* field (odd or even) of the last picture */
extern s32 gShopDrawTime;            /* time it took to draw */
extern s32 gShopDrawStart;
extern s32 gShopPage;            /* page: 0: buy or sell?, 1: buy, 2: sell */
extern s32 gShopMessageX, gShopMessageY;   /* place of the messages */
extern s32 gShopLine;            /* line of the cursor */
extern s32 gShopCharacter;            /* character the cursor is on */
extern s32 gShopOnButton;            /* it is on the button below them */
extern s32 gShopBuyCount;            /* how many to buy */
extern s32 gShopSellCount;            /* how many to sell */
extern s32 gShopSellFromGrids;            /* and those taken from characters */
extern s32 gShopSellFrames;            /* frames */
extern DrawBuffer *gShopBuffer;    /* buffer being filled */
extern s16 *gShopTables;           /* what the shops sell, 0x20 elements each */
extern s16 *gShopTable;           /* this one */
extern s32 gShopStep;            /* step in the page */
extern s32 gShopNamesDrawn;            /* names drawn so far, of 11, then a delay */
extern s32 gShopListTop;            /* first line shown */
extern s16 *gShopList;           /* the list, -1: empty */
extern Element *gShopElements;
extern ElementUse *gShopElementUses;
extern s16 gShopListLength;            /* its length, at least 11 */
extern s32 gShopFreeCount;            /* how many of the chosen element are left */
extern s32 gShopUsedCount;            /* how many are in use */
extern s32 gShopUsedBy[0x2C];      /* by each character */
extern s32 gShopListHidden, gShopUnused008C;

/* the trader */
extern s32 gTraderNeedleLine;            /* line of the needle, always 0 */
extern volatile s32 gTraderPictureReady, gTraderPictureField;   /* as gShopPictureReady ... */
extern s32 gTraderDrawTime, gTraderDrawStart;
extern s32 gTraderColors[6];         /* a color for each kind of element */
extern s32 gTraderPage;            /* page: 0: start, 1: choose an item, 2: give elements */
extern s32 gTraderMessageX, gTraderMessageY;   /* place of the messages */
extern s32 gTraderItem;            /* item chosen */
extern s32 gTraderLine;            /* line of the cursor */
extern s32 gTraderFrames;            /* frames */
extern DrawBuffer *gTraderBuffer;
extern void *gTraderTexts;          /* texts about the items */
extern Trade *gTraderTables;         /* all traders, 0x10 items each */
extern Trade *gTraderTable;         /* this one */
extern s32 gTraderAsksSure;            /* 1: sure? */
extern s32 gTraderNamesDrawn;            /* names drawn so far */
extern s32 gTraderListTop;            /* first line shown */
extern s32 gTraderAnswerNo;            /* 0: yes, 1: no */
extern u8 *gTraderGiven;            /* how many of each element are given */
extern s16 *gTraderElementList;           /* list of elements */
extern s16 *gTraderItemList;           /* list of items */
extern Element *gTraderElements;
extern ElementUse *gTraderElementUses;
extern s16 gTraderListLength;            /* length of the list */
extern s32 gTraderUsedCount;            /* sum of gTraderUsedBy */
extern s32 gTraderUsedBy[0x2C];

/* the smith */
extern s32 gSmithJob;            /* 0: forge, 1: take apart, 2: sell */
extern volatile s32 gSmithPictureReady, gSmithPictureField;   /* as gShopPictureReady ... */
extern s32 gSmithDrawTime, gSmithDrawStart;
extern s32 gSmithPage;            /* page: 0: start, 1-3: choose a kind, 0x10: forge, 0x20: take apart, 0x30: sell */
extern s32 gSmithKind;            /* 0: weapons, 1: armor, 2: accessories */
extern s32 gSmithMessageX, gSmithMessageY;   /* place of the messages */
extern s32 gSmithLine;            /* line of the cursor */
extern s32 gSmithSellCount;            /* how many to sell */
extern s32 gSmithMessageFrames;            /* frames left for a message */
extern s32 gSmithSoldRest;            /* materials beyond 99 were sold */
extern DrawBuffer *gSmithBuffer;
extern void *gSmithTexts;          /* texts about the items */
extern Resource *gSmithFaceFile;      /* a file with "face" */
extern void *gSmithFaces;          /* "face", small portraits */
extern Equipment *gSmithEquipment;
extern s16 *gSmithTables;           /* what the smiths can make, 0x40 items each */
extern s16 *gSmithTable;           /* this one */
extern u8 *gSmithRecipes;            /* materials for each item, 0x20 numbers each */
extern Item *gSmithItems;
extern s32 gSmithMaterials[0x20];      /* materials the player has */
extern s32 gSmithStep;            /* step in the page */
extern s32 gSmithNamesDrawn;            /* names drawn so far */
extern s32 gSmithListTop;            /* first line shown */
extern s32 gSmithAnswerNo;            /* 0: yes, 1: no */
extern s16 *gSmithList;           /* the list, -1: empty */
extern s16 gSmithListLength;            /* its length, at least 11 */
extern s32 gShopPortraitX[], gShopPortraitY[];   /* offset of each portrait */

/* functions */
void shopMain(s32 mode);
void traderMain(s32 mode);
void smithMain(s32 mode);
void shopShowPicture(void);
void shopDrawDone(void);
void shopLoop(s32 mode);
void shopLoadTables(s32 mode);
s32 shopCountInGrid(s32 character, s32 item, Element *tab);
s32 shopCountUsed(s32 item, Element *elements);
s32 shopCountFree(s32 id);
s32 shopChosen(void);
s32 shopListItem(s32 i);
s32 shopPrice(s32 n);
void shopFillUsed(s32 item, Element *element);
s32 shopSumUsed(void);
void shopTakeFromGrid(s32 character, s32 item, Element *tbl, s32 cnt);
void shopTakeFromAll(void);
void shopMakeBuyList(s16 *stock, s16 *list);
s32 shopMakeSellList(s16 *list);
void shopDrawMoney(s32 x, s32 y, s32 n);
void shopDrawInfo(void);
s32 shopDrawList(s32 sel, s32 mode);
void shopDrawTimes(s32 x, s32 y, s32 n, s32 col);
void shopBuy(void);
void shopSell(void);
s32 shopFrame(s32 unused);
void traderShowPicture(void);
void traderDrawDone(void);
void traderLoop(s32 mode);
void traderLoadTables(s32 mode);
s32 traderCountInGrid(s32 character, s32 item, Element *tab);
s32 traderCountUsed(s32 item, Element *elements);
s32 traderCountFree(s32 id);
s32 traderCountItem(s32 id);
s32 traderChosenElement(void);
s32 traderChosenItem(void);
s32 traderListElement(s32 i);
s32 traderPrice(s32 n);
void traderFillUsed(s32 item, Element *element);
s32 traderColorNumber(u8 color);
s32 traderSumUsed(void);
void traderTakeElements(u8 *counts);
void traderMakeItemList(Trade *trades, s16 *list);
void traderMakeElementList(s16 *list);
void traderClearGiven(u8 *counts);
s32 traderSumLevels(u8 *counts);
void traderDrawTimes(s32 x, s32 y, s32 n, s32 col);
void traderDrawNumber(s32 x, s32 y, s32 n, s32 col);
void traderDrawInfo(void);
s32 traderDrawElements(s32 sel, s32 unusedArg);
s32 traderDrawItems(s32 sel, s32 unused);
void traderGive(void);
void traderChoose(void);
s32 traderFrame(s32 unused);
void smithShowPicture(void);
void smithDrawDone(void);
void smithLoop(s32 mode);
void smithSayJapanese(s32 message);
void smithLoadTables(s32 mode);
void smithDrawMoney(s32 x, s32 y, s32 n);
s32 smithCountOnCharacter(s32 who, s32 id);
s32 smithCountUsed(s32 item);
s32 smithCountFree(s32 item);
s32 smithChosen(void);
s32 smithForgePrice(void);
s32 smithListItem(s32 i);
void smithMakeForgeList(s16 *stock, s16 *list, s32 kind);
s32 smithMakeItemList(s16 *list, s32 kind);
void smithDrawTimes(s32 x, s32 y, s32 n, s32 col);
void smithDrawNumber(s32 x, s32 y, s32 n, s32 col);
void smithDrawNeeded(s32 x, s32 y, s32 needed, s32 there, s32 color);
void smithDrawList(s32 kind);
void smithDrawMaterials(s32 showNeeded);
s32 smithWeaponOf(s32 character);
s32 smithArmorOf(s32 character);
s32 smithAccessoryOf(s32 character, s32 n);
void smithDrawCharacters(s32 x, s32 y);
void smithCountMaterials(void);
s32 smithCheckForge(void);
s32 smithDoForge(void);
void smithForge(void);
s32 smithCheckTakeApart(void);
s32 smithDoTakeApart(void);
void smithTakeApart(void);
s32 smithPrice(s32 n);
s32 smithDrawSellList(s32 kind);
void smithDrawInfo(void);
void smithSell(void);
s32 smithFrame(s32 unused);
void shopExtraLetter(s32 col, u8 *dst, s32 blk);
void shopMakeGlyph(s32 col, u16 *buf, u16 *src);
void shopLoadPalette(void);
s32 shopNameWidth(u8 *text);
void shopGreyPalette(void);
void shopDrawLetter(s32 x, s32 y, FontLetter *letter, void *ot, s32 paletteRow, s32 col);
s32 shopDrawName(u8 *text, s32 x, s32 y, u32 col);
s32 shopTextWidth(const u8 *str);
s32 shopDrawText(const u8 *text, s32 x, s32 y, u32 col);
s32 shopUploadText(u8 *text, s32 pos);
void shopDrawTiles(s32 x, s32 y, s32 n, s32 tile, u32 col);
void shopDrawTilesSel(s32 x, s32 y, s32 n, s32 sel);
void shopDrawTile(s32 x, s32 y, s32 n, s32 tile, u32 col);
void shopTextToSjis(u8 *dst, u8 *src);
void shopDrawDigits(s32 x, s32 y, u8 *text, void *ot, s32 col);
void shopDrawDigitsWhite(s32 x, s32 y, u8 *text, void *ot);
void shopDrawSmallDigits(s32 x, s32 y, u8 *text, s32 col, void *ot);
void shopDrawSmallDigitsWhite(s32 x, s32 y, u8 *text, void *ot);
void shopDrawFontDigits(s32 x, s32 y, u8 *text, void *w, s32 color);
u8 *shopArchiveText(s32 table, s32 number);
u8 *shopMessage(void *messages, s32 n);
void shopDrawPart(s32 x, s32 y, void *parts, s32 n, void *ot, s32 blend, s32 col);
void shopDrawCursor(s32 x, s32 y, s32 flag, void *ot);
void shopDrawPortrait(s32 i, s32 x, s32 y, void *ot, u32 color);
void shopDrawNeedle(s32 x, s32 y, s16 angle, void *ot);
void shopDrawColumn(s32 line, void *pri, s32 parts);
void smithDrawColumn(s32 line, s32 page, void *pri, s32 parts);
void shopDrawBackground(void *ot);
void shopDrawOrnament(s32 x, s32 y, s32 size, void *ot);
void shopDrawModel(s32 x, s32 y, s32 size, s32 turn, s32 narrow, s32 anim, Model *model, void *unused, u32 rgb);
void shopLoadPicture(s32 n);
void shopSound(s32 sound);
void shopSoundVoices(s32 sound, s32 voices);

#endif
