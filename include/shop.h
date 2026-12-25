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
extern volatile s32 D_801DFD04;   /* no drawing while textures are uploaded */
extern s32 gShopBrightness;            /* brightness, 0x80: full */
extern s16 D_801DFE00;            /* red of the cursor */
extern s16 D_801DFE02;            /* and its direction */
extern s32 D_801DFE04;            /* line the needle points to */
extern s32 D_801DFE08;            /* its angle */
extern s32 D_801DFE0C;            /* steps done on the way to the next line */
extern s32 D_801DFE14, D_801DFE18, D_801DFE1C;   /* the same for the second column */
extern u8 D_801DFE24[];           /* Shift-JIS for each letter of the game */
extern void *gShopWindowParts[8];       /* window parts: main, gree, whit, kuro, red, yell, blue, roll */
extern s32 *D_801DFE80;           /* "gaij", extra letters */
extern Model *D_801DFE88;         /* "deco" */
extern Model *D_801DFE8C;         /* "hari", the needle */
extern void *D_801DFE90;          /* "suji", digits */

/* the element shop */
extern s32 D_801DFD08;            /* 0: buy, 1: sell */
extern volatile s32 D_801DFD0C;   /* a new picture is ready */
extern volatile s32 D_801DFD10;   /* field (odd or even) of the last picture */
extern s32 D_801DFD14;            /* time it took to draw */
extern s32 D_801DFD18;
extern s32 D_801DFD1C;            /* page: 0: buy or sell?, 1: buy, 2: sell */
extern s32 D_801DFD20, D_801DFD24;   /* place of the messages */
extern s32 D_801DFD28;            /* line of the cursor */
extern s32 D_801DFD2C;            /* character the cursor is on */
extern s32 D_801DFD30;            /* it is on the button below them */
extern s32 D_801DFD34;            /* how many to buy */
extern s32 D_801DFD38;            /* how many to sell */
extern s32 D_801DFD3C;            /* and those taken from characters */
extern s32 D_801DFD40;            /* frames */
extern DrawBuffer *D_801DFE98;    /* buffer being filled */
extern s16 *D_801DFE9C;           /* what the shops sell, 0x20 elements each */
extern s16 *D_801DFEA0;           /* this one */
extern s32 D_801DFEA4;            /* step in the page */
extern s32 D_801DFEA8;            /* names drawn so far, of 11, then a delay */
extern s32 D_801DFEAC;            /* first line shown */
extern s16 *D_801DFFB8;           /* the list, -1: empty */
extern Element *D_801DFFBC;
extern ElementUse *D_801DFFC0;
extern s16 D_801DFFC4;            /* its length, at least 11 */
extern s32 D_801DFFC8;            /* how many of the chosen element are left */
extern s32 D_801DFFCC;            /* how many are in use */
extern s32 D_801DFFD8[0x2C];      /* by each character */
extern s32 D_801E0088, D_801E008C;

/* the trader */
extern s32 D_801DFD44;            /* line of the needle, always 0 */
extern volatile s32 D_801DFD48, D_801DFD4C;   /* as D_801DFD0C ... */
extern s32 D_801DFD50, D_801DFD54;
extern s32 D_801DFD58[6];         /* a color for each kind of element */
extern s32 D_801DFD70;            /* page: 0: start, 1: choose an item, 2: give elements */
extern s32 D_801DFD74, D_801DFD78;   /* place of the messages */
extern s32 D_801DFD7C;            /* item chosen */
extern s32 D_801DFD80;            /* line of the cursor */
extern s32 D_801DFD98;            /* frames */
extern DrawBuffer *D_801E0098;
extern void *D_801E009C;          /* texts about the items */
extern Trade *D_801E00A0;         /* all traders, 0x10 items each */
extern Trade *D_801E00A4;         /* this one */
extern s32 D_801E00A8;            /* 1: sure? */
extern s32 D_801E00AC;            /* names drawn so far */
extern s32 D_801E00B0;            /* first line shown */
extern s32 D_801E01B8;            /* 0: yes, 1: no */
extern u8 *D_801E01BC;            /* how many of each element are given */
extern s16 *D_801E01C0;           /* list of elements */
extern s16 *D_801E01C4;           /* list of items */
extern Element *D_801E01C8;
extern ElementUse *D_801E01CC;
extern s16 D_801E01D0;            /* length of the list */
extern s32 D_801E01D8;            /* sum of D_801E01E8 */
extern s32 D_801E01E8[0x2C];

/* the smith */
extern s32 D_801DFD9C;            /* 0: forge, 1: take apart, 2: sell */
extern volatile s32 D_801DFDA0, D_801DFDA4;   /* as D_801DFD0C ... */
extern s32 D_801DFDA8, D_801DFDAC;
extern s32 D_801DFDC8;            /* page: 0: start, 1-3: choose a kind, 0x10: forge, 0x20: take apart, 0x30: sell */
extern s32 D_801DFDCC;            /* 0: weapons, 1: armor, 2: accessories */
extern s32 D_801DFDD0, D_801DFDD4;   /* place of the messages */
extern s32 D_801DFDD8;            /* line of the cursor */
extern s32 D_801DFDEC;            /* how many to sell */
extern s32 D_801DFDF4;            /* frames left for a message */
extern s32 D_801DFDF8;            /* materials beyond 99 were sold */
extern DrawBuffer *D_801E0298;
extern void *D_801E029C;          /* texts about the items */
extern Resource *D_801E02A0;      /* a file with "face" */
extern void *D_801E02A4;          /* "face", small portraits */
extern Equipment *D_801E02A8;
extern s16 *D_801E02AC;           /* what the smiths can make, 0x40 items each */
extern s16 *D_801E02B0;           /* this one */
extern u8 *D_801E02B4;            /* materials for each item, 0x20 numbers each */
extern Item *D_801E02B8;
extern s32 D_801E02C8[0x20];      /* materials the player has */
extern s32 D_801E0348;            /* step in the page */
extern s32 D_801E034C;            /* names drawn so far */
extern s32 D_801E0350;            /* first line shown */
extern s32 D_801E0458;            /* 0: yes, 1: no */
extern s16 *D_801E045C;           /* the list, -1: empty */
extern s16 D_801E0460;            /* its length, at least 11 */
extern s32 D_801E0538[], D_801E0548[];   /* offset of each portrait */

/* functions */
void shopMain(s32 mode);
void traderMain(s32 mode);
void smithMain(s32 mode);
void shopShowPicture(void);
void shopDrawDone(void);
void shopLoop(s32 mode);
void shopLoadTables(s32 mode);
s32 shopCountInGrid(s32 ch, s32 item, Element *tab);
s32 shopCountUsed(s32 item, Element *elements);
s32 shopCountFree(s32 id);
s32 shopChosen(void);
s32 shopListItem(s32 i);
s32 shopPrice(s32 arg0);
void shopFillUsed(s32 item, Element *elements);
s32 shopSumUsed(void);
void shopTakeFromGrid(s32 a, s32 item, Element *tbl, s32 cnt);
void shopTakeFromAll(void);
void shopMakeBuyList(s16 *a0, s16 *a1);
s32 shopMakeSellList(s16 *o);
void shopDrawMoney(s32 x, s32 y, s32 n);
void shopDrawInfo(void);
s32 shopDrawList(s32 sel, s32 md);
void shopDrawTimes(s32 x, s32 y, s32 n, s32 arg3);
void shopBuy(void);
void shopSell(void);
s32 shopFrame(s32 a);
void traderShowPicture(void);
void traderDrawDone(void);
void traderLoop(s32 mode);
void traderLoadTables(s32 mode);
s32 traderCountInGrid(s32 ch, s32 item, Element *tab);
s32 traderCountUsed(s32 item, Element *elements);
s32 traderCountFree(s32 id);
s32 traderCountItem(s32 id);
s32 traderChosenElement(void);
s32 traderChosenItem(void);
s32 traderListElement(s32 i);
s32 traderPrice(s32 arg0);
void traderFillUsed(s32 item, Element *elements);
s32 traderColorNumber(u8 a0);
s32 traderSumUsed(void);
void traderTakeElements(u8 *a0);
void traderMakeItemList(Trade *a0, s16 *a1);
void traderMakeElementList(s16 *a0);
void traderClearGiven(u8 *counts);
s32 traderSumLevels(u8 *counts);
void traderDrawTimes(s32 x, s32 y, s32 n, s32 arg3);
void traderDrawNumber(s32 x, s32 y, s32 n, s32 arg3);
void traderDrawInfo(void);
s32 traderDrawElements(s32 sel, s32 a);
s32 traderDrawItems(s32 sel, s32 a);
void traderGive(void);
void traderChoose(void);
s32 traderFrame(s32 a);
void smithShowPicture(void);
void smithDrawDone(void);
void smithLoop(s32 mode);
void smithSayJapanese(s32 a);
void smithLoadTables(s32 mode);
void smithDrawMoney(s32 x, s32 y, s32 n);
s32 smithCountOnCharacter(s32 who, s32 id);
s32 smithCountUsed(s32 arg0);
s32 smithCountFree(s32 a0);
s32 smithChosen(void);
s32 smithForgePrice(void);
s32 smithListItem(s32 i);
void smithMakeForgeList(s16 *a0, s16 *a1, s32 a2);
s32 smithMakeItemList(s16 *o, s32 m);
void smithDrawTimes(s32 x, s32 y, s32 n, s32 arg3);
void smithDrawNumber(s32 x, s32 y, s32 n, s32 arg3);
void smithDrawNeeded(s32 x, s32 y, s32 a, s32 b, s32 c);
void smithDrawList(s32 a0);
void smithDrawMaterials(s32 f);
s32 smithWeaponOf(s32 c);
s32 smithArmorOf(s32 c);
s32 smithAccessoryOf(s32 c, s32 n);
void smithDrawCharacters(s32 x, s32 y);
void smithCountMaterials(void);
s32 smithCheckForge(void);
s32 smithDoForge(void);
void smithForge(void);
s32 smithCheckTakeApart(void);
s32 smithDoTakeApart(void);
void smithTakeApart(void);
s32 smithPrice(s32 n);
s32 smithDrawSellList(s32 a0);
void smithDrawInfo(void);
void smithSell(void);
s32 smithFrame(s32 a);
void shopExtraLetter(s32 col, u8 *dst, s32 blk);
void shopMakeGlyph(s32 col, u16 *buf, u16 *src);
void shopLoadPalette(void);
s32 shopNameWidth(u8 *s);
void shopGreyPalette(void);
void shopDrawLetter(s32 x, s32 y, FontLetter *e, void *ot, s32 cy, s32 col);
s32 shopDrawName(u8 *s, s32 x, s32 y, u32 col);
s32 shopTextWidth(const u8 *str);
s32 shopDrawText(const u8 *s, s32 x, s32 y, u32 col);
s32 shopUploadText(u8 *s, s32 pos);
void shopDrawTiles(s32 x, s32 y, s32 n, s32 tile, u32 col);
void shopDrawTilesSel(s32 x, s32 y, s32 n, s32 sel);
void shopDrawTile(s32 x, s32 y, s32 n, s32 tile, u32 col);
void shopTextToSjis(u8 *dst, u8 *src);
void shopDrawDigits(s32 x, s32 y, u8 *s, void *ot, s32 col);
void shopDrawDigitsWhite(s32 x, s32 y, u8 *s, void *ot);
void shopDrawSmallDigits(s32 x, s32 y, u8 *s, s32 col, void *ot);
void shopDrawSmallDigitsWhite(s32 x, s32 y, u8 *s, void *ot);
void shopDrawFontDigits(s32 x, s32 y, u8 *s, void *unused, s32 c);
u8 *shopArchiveText(s32 a, s32 b);
u8 *shopMessage(void *messages, s32 n);
void shopDrawPart(s32 x, s32 y, void *parts, s32 n, void *ot, s32 a5, s32 col);
void shopDrawCursor(s32 x, s32 y, s32 flag, void *ot);
void shopDrawPortrait(s32 i, s32 x, s32 y, void *ot, u32 c);
void shopDrawNeedle(s32 x, s32 y, s16 angle, void *ot);
void shopDrawColumn(s32 a, void *ot, s32 fl);
void smithDrawColumn(s32 a, s32 b, void *ot, s32 fl);
void shopDrawBackground(void *ot);
void shopDrawOrnament(s32 x, s32 y, s32 size, void *ot);
void shopDrawModel(s32 x, s32 y, s32 size, s32 rz, s32 narrow, s32 anim, Model *model, void *unused, u32 rgb);
void shopLoadPicture(s32 n);
void shopSound(s32 sound);
void shopSoundVolume(s32 sound, s32 volume);

#endif
