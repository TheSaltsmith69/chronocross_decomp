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
extern s32 D_801DFDFC;            /* brightness, 0x80: full */
extern s16 D_801DFE00;            /* red of the cursor */
extern s16 D_801DFE02;            /* and its direction */
extern s32 D_801DFE04;            /* line the needle points to */
extern s32 D_801DFE08;            /* its angle */
extern s32 D_801DFE0C;            /* steps done on the way to the next line */
extern s32 D_801DFE14, D_801DFE18, D_801DFE1C;   /* the same for the second column */
extern u8 D_801DFE24[];           /* Shift-JIS for each letter of the game */
extern void *D_801DFE30[8];       /* window parts: main, gree, whit, kuro, red, yell, blue, roll */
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
void func_801D2804(s32 mode);
void func_801D2C1C(s32 mode);
void func_801D3034(s32 mode);
void func_801D344C(void);
void func_801D3540(void);
void func_801D3570(s32 mode);
void func_801D37F0(s32 mode);
s32 func_801D391C(s32 ch, s32 item, Element *tab);
s32 func_801D3A78(s32 item, Element *elements);
s32 func_801D3AEC(s32 id);
s32 func_801D3B2C(void);
s32 func_801D3B70(s32 i);
s32 func_801D3B9C(s32 arg0);
void func_801D3BE0(s32 item, Element *elements);
s32 func_801D3C4C(void);
void func_801D3CC0(s32 a, s32 item, Element *tbl, s32 cnt);
void func_801D3E6C(void);
void func_801D3EFC(s16 *a0, s16 *a1);
s32 func_801D3F80(s16 *o);
void func_801D4200(s32 x, s32 y, s32 n);
void func_801D4408(void);
s32 func_801D4884(s32 sel, s32 md);
void func_801D4BEC(s32 x, s32 y, s32 n, s32 arg3);
void func_801D4CF0(void);
void func_801D53DC(void);
s32 func_801D6230(s32 a);
void func_801D65C4(void);
void func_801D66B8(void);
void func_801D66E8(s32 mode);
void func_801D69A8(s32 mode);
s32 func_801D6AE0(s32 ch, s32 item, Element *tab);
s32 func_801D6C3C(s32 item, Element *elements);
s32 func_801D6CB0(s32 id);
s32 func_801D6CF0(s32 id);
s32 func_801D6D30(void);
s32 func_801D6D74(void);
s32 func_801D6DA8(s32 i);
s32 func_801D6DD4(s32 arg0);
void func_801D6E18(s32 item, Element *elements);
s32 func_801D6E84(u8 a0);
s32 func_801D6EBC(void);
void func_801D6F30(u8 *a0);
void func_801D6FC8(Trade *a0, s16 *a1);
void func_801D7044(s16 *a0);
void func_801D70FC(u8 *counts);
s32 func_801D711C(u8 *counts);
void func_801D71C4(s32 x, s32 y, s32 n, s32 arg3);
void func_801D72C8(s32 x, s32 y, s32 n, s32 arg3);
void func_801D73CC(void);
s32 func_801D7678(s32 sel, s32 a);
s32 func_801D7A64(s32 sel, s32 a);
void func_801D7CD8(void);
void func_801D82D8(void);
s32 func_801D84CC(s32 a);
void func_801D8720(void);
void func_801D8814(void);
void func_801D8844(s32 mode);
void func_801D8B80(s32 a);
void func_801D8F48(s32 mode);
void func_801D9088(s32 x, s32 y, s32 n);
s32 func_801D9290(s32 who, s32 id);
s32 func_801D9310(s32 arg0);
s32 func_801D9374(s32 a0);
s32 func_801D93C0(void);
s32 func_801D9404(void);
s32 func_801D94F4(s32 i);
void func_801D9520(s16 *a0, s16 *a1, s32 a2);
s32 func_801D95D4(s16 *o, s32 m);
void func_801D9884(s32 x, s32 y, s32 n, s32 arg3);
void func_801D9988(s32 x, s32 y, s32 n, s32 arg3);
void func_801D9A8C(s32 x, s32 y, s32 a, s32 b, s32 c);
void func_801D9BB0(s32 a0);
void func_801D9E18(s32 f);
s32 func_801DA074(s32 c);
s32 func_801DA0A0(s32 c);
s32 func_801DA0CC(s32 c, s32 n);
void func_801DA100(s32 x, s32 y);
void func_801DA46C(void);
s32 func_801DA4B8(void);
s32 func_801DA570(void);
void func_801DA640(void);
s32 func_801DABB0(void);
s32 func_801DABD8(void);
void func_801DAD08(void);
s32 func_801DB340(s32 n);
s32 func_801DB394(s32 a0);
void func_801DB5B8(void);
void func_801DB768(void);
s32 func_801DBDE4(s32 a);
void func_801DC3CC(s32 col, u8 *dst, s32 blk);
void func_801DC420(s32 col, u16 *buf, u16 *src);
void func_801DC6A8(void);
s32 func_801DC714(u8 *s);
void func_801DC7CC(void);
void func_801DC900(s32 x, s32 y, FontLetter *e, void *ot, s32 cy, s32 col);
s32 func_801DCA78(u8 *s, s32 x, s32 y, u32 col);
s32 func_801DCC60(const u8 *str);
s32 func_801DCEB8(const u8 *s, s32 x, s32 y, u32 col);
s32 func_801DD220(u8 *s, s32 pos);
void func_801DD450(s32 x, s32 y, s32 n, s32 tile, u32 col);
void func_801DD628(s32 x, s32 y, s32 n, s32 sel);
void func_801DD7FC(s32 x, s32 y, s32 n, s32 tile, u32 col);
void func_801DD968(u8 *dst, u8 *src);
void func_801DDA04(s32 x, s32 y, u8 *s, void *ot, s32 col);
void func_801DDB38(s32 x, s32 y, u8 *s, void *ot);
void func_801DDB60(s32 x, s32 y, u8 *s, s32 col, void *ot);
void func_801DDCC8(s32 x, s32 y, u8 *s, void *ot);
void func_801DDCF0(s32 x, s32 y, u8 *s, void *unused, s32 c);
u8 *func_801DDE48(s32 a, s32 b);
u8 *func_801DDE90(void *messages, s32 n);
void func_801DDEA4(s32 x, s32 y, void *parts, s32 n, void *ot, s32 a5, s32 col);
void func_801DDF5C(s32 x, s32 y, s32 flag, void *ot);
void func_801DE058(s32 i, s32 x, s32 y, void *ot, u32 c);
void func_801DE23C(s32 x, s32 y, s16 angle, void *ot);
void func_801DE288(s32 a, void *ot, s32 fl);
void func_801DE804(s32 a, s32 b, void *ot, s32 fl);
void func_801DED8C(void *ot);
void func_801DEF10(s32 x, s32 y, s32 size, void *ot);
void func_801DF0F8(s32 x, s32 y, s32 size, s32 rz, s32 narrow, s32 anim, Model *model, void *unused, u32 rgb);
void func_801DF32C(s32 n);
void func_801DF3C4(s32 sound);
void func_801DF3EC(s32 sound, s32 volume);

#endif
