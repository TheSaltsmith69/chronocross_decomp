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
                               * money, h30AC, place, New Game+ (bits, see func_801F0058) */
    u8 info20[0xC];
    u16 h50;                  /* 0x50 */
    u8 id[4];                 /* "CRD0" */
    u8 pad56[0xA];
    u16 clut[16];             /* 0x60 */
    u8 icon[0x80];            /* 0x80 */
    u8 image[0x80];           /* 0x100, from resource "bwNN" */
} CardHeader;

/* The game's own part: what does not fit in whole bytes is packed in bits (func_801F0608). */
typedef struct {
    s32 w0, w4;               /* SaveData w2710, w2714 */
    u16 h8[0x200];            /* h2310 */
    s32 time;                 /* 0x408, frames */
    s32 money;
    s32 recruited[2];
    s32 w418;                 /* w30A8 */
    u8 b41C[4];               /* b2DE4 */
    s32 w420;                 /* w30B0 */
    u8 b424, b425;            /* h30AC, h30AE */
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

/* Results of a card operation (func_801EEC58). */
typedef enum { CARD_OK, CARD_TIMEOUT, CARD_ERROR, CARD_NEW, CARD_UNFORMATTED } CardResult;

extern s32 D_801F3C94;            /* 1: loaded, 2: wrong checksum */
extern s32 D_801F3CA4;            /* what the card is busy with, 0: nothing */
extern s32 D_801F3CA8;            /* 1: asked for the card, 2: its file table, 3: read, 4: write */
extern s32 D_801F3CAC;            /* what went wrong */
extern s32 D_801F3CB0;            /* card, 0 or 1 */
extern s32 D_801F3CB4;
extern s32 D_801F3CB8;            /* tries left */
extern s32 D_801F3CBC[2];         /* state of each card: 1: there, 4: file table read, 8: not
                                   * formatted, 0x10: files listed, 0x20: headers read */
extern s32 D_801F3CC4;            /* failures in a row */
extern s32 D_801F3CC8;            /* writing: 1: data, 2: the last part */
extern s32 D_801F3CCC;            /* a saved game is being loaded */
extern CardData *D_801F3CD0;      /* while loading, the whole CardFile */
extern char D_801F3CD4[][5];      /* numbers for the titles, Shift-JIS */
extern s32 D_801F3D30;
extern u16 D_801F4054, D_801F4056 asm("D_801F4054+2"), D_801F4058;   /* real portraits of the party while others are shown */
extern u8 D_801F44B0[3];          /* portraits of the file shown */
extern s32 D_801F44BC;            /* its h2310[0x3F]: neither 1 nor 2 may be chosen for Continue+ */
extern s32 *D_801F44C0;           /* the stream of bits: start, */
extern u8 *D_801F44C4;            /* data after its length, */
extern u32 D_801F44C8;            /* bits so far */
extern s32 D_801F44CC;            /* size of the part being written */
extern s32 D_801F44D0[4];         /* events that arrived: done, error, timeout, new card */
extern s32 D_801F44E0;            /* file whose header is read */
extern CardHeader *D_801F44E4;    /* headers of all files */
extern CardHeader D_801F44E8;
extern s32 D_801F4668;            /* open file */
extern s32 D_801F4680[2];         /* files on each card */
extern s32 D_801F468C, D_801F4690, D_801F4694, D_801F4698;   /* events */
extern char D_801F46A0[];         /* file name */
extern s32 D_801F46C8[2];         /* blocks in use on each card */
extern DIRENTRY D_801F46D0[15][2];
extern s32 D_801F4B80, D_801F4B84, D_801F4B88, D_801F4B8C;   /* events */
extern s32 D_801F4B90;            /* bytes written */
extern s32 D_801F4B94;            /* and before the last part */
extern s32 D_801F4B98[][2];       /* file in each block */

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
    s32 w0, w4;
    s32 item;                 /* 0x08 */
    s32 wC;
    s32 page;                 /* 0x10 */
    s32 w14, w18, w1C, w20, w24, w28, w2C;
    s32 w30[4];
    s32 last[2];              /* 0x40, lowest line of the cursor on each page */
    s32 count;                /* 0x48, lines in the list */
    s32 frames;               /* 0x4C, a counter */
    s32 delay;                /* 0x50, until buttons work again */
    s32 w54, w58, w5C, w60;
    s32 firstPage;            /* 0x64, for the next time the menu opens */
    s32 w68[5];
    s32 w7C[0x40];
    char *end;                /* 0x17C, for strtoul */
    Equipment *equipment;     /* 0x180 */
} Menu;

typedef struct { u16 held, pressed, h4, repeat; } Pad;
#define PAD (*(Pad *)&D_8007E9E8)
#define PAD_OK 0x20
#define PAD_CANCEL 0x40
#define PAD_UP 0x1000
#define PAD_RIGHT 0x2000
#define PAD_DOWN 0x4000
#define PAD_LEFT 0x8000
#define pressedAlone(b) ((PAD.pressed & (b)) && (PAD.held & (0xFFFF ^ (b))) == 0)

extern Menu D_801F4100;
extern s32 D_801F3180;            /* the portraits are loaded */
extern s32 D_801F31A0;            /* how many are, while loading */
extern s32 D_801F40D4;            /* brightness of the menu, 0x80: full */
extern s32 D_801F40B8[4], D_801F40C8[4];
extern s32 D_801F40D8[4], D_801F40E8[4];   /* offset of each portrait */
extern s16 D_801F40FC, D_801F40FE;
extern s32 D_801F3258;            /* first party member to put back, -1: none */
extern s32 D_801F3188;            /* members of the party */
extern s32 D_801F3190;            /* a page is being left */
extern s32 D_801F3194;            /* frames until the next one comes */
extern s32 D_801F3198;            /* buttons work */
extern volatile s32 D_801F31AC;   /* a new picture is ready */
extern volatile s32 D_801F31B0;   /* field (odd or even) of the last picture */
extern s32 D_801F31B4;            /* time it took to draw */
extern s32 D_801F31B8;
extern s32 D_801F31C4;
extern void (*D_801F3218[8])(void);        /* set a page up */
extern s32 (*D_801F3238[8])(s32 buffer);   /* a frame of it; the next page + 1, or -1: leave the menu */
extern DrawBuffer *D_801F405C;    /* buffer being filled */
extern void *D_801F4060;          /* "gaij", extra letters */
extern void *D_801F4070;          /* "icon" */
extern s32 D_801F4078[2];         /* callback for each VSync */
extern Model *D_801F4080;         /* "deco" */
extern Model *D_801F4084;         /* "hari", the needle */
extern Model *D_801F408C;         /* "dec1" */
extern void *D_801F4090;
extern void *D_801F409C;          /* "suji", digits */
extern s32 D_801F319C;            /* a game was loaded */
extern volatile s32 D_801F3184;   /* no drawing while textures are uploaded */
extern s32 D_801F31A4;            /* 0: the menu, 1: New Game or Continue, 2: New Game+ or Continue+,
                                   * 3: a place to save */
extern void *D_801F4000[9];       /* window parts: main, gree, whit, kuro, red, yell, blue, roll, nije */
extern s32 *D_801F4050;           /* "stbl", names of the story's parts for the list of files */

/* the memory card screen */
extern u8 D_801F3D20[8];          /* 0xFF << n */
extern u8 D_801F3D28[8];          /* 0xFF >> (8 - n) */
extern s32 D_801F3C68;            /* block the cursor is on */
extern s32 D_801F3C6C;            /* to be saved: 1: new file, 2: over an old one */
extern s32 D_801F3C70;            /* to be loaded */
extern s32 D_801F3C74;            /* size of the packed data */
extern s32 D_801F3C78;            /* frames */
extern s32 D_801F3C7C;            /* the file's texts: 2: shown */
extern s32 D_801F3C84;            /* portraits to upload */
extern s32 D_801F3C88;            /* another file: load its portraits */
extern s32 D_801F3C8C;            /* page to go back to */
extern s32 D_801F3C90;            /* the sound at the end was played */
extern s32 D_801F3C98;            /* formatting was started */
extern s32 D_801F3C9C;            /* progress shown, * 0x100 */
extern s32 D_801F3CA0;
extern s32 D_801F4470;
extern s32 D_801F4474;            /* loading of portraits is being stopped */
extern s32 D_801F4478;            /* portraits to draw */
extern void *D_801F4480[3];       /* buffers for them */
extern FileLoad D_801F4490[];
extern void *D_801F44B4;          /* "titl", window parts */
extern void *D_801F44B8;          /* what was in VRAM where the menu's textures went */
extern u8 D_801F4688;             /* progress shown, 0xFF: done */

/* the menu's pages */
extern void (*D_801F31F8[8])(void);
extern s32 D_801F325C;
extern s32 D_801F3260;
extern s32 D_801F3264;
extern s32 D_801F3268;
extern s32 D_801F326C;
extern s32 D_801F3270;
extern VECTOR D_801F3274;
extern s32 D_801F3284;
extern s32 D_801F3288;
extern s32 D_801F328C;
extern s32 D_801F3290;
extern s32 D_801F3294;
extern s32 D_801F3298;
extern s32 D_801F329C;
extern s32 D_801F32A0;
extern s32 D_801F32A4;
extern s32 D_801F32A8;
extern s32 D_801F32AC;
extern s32 D_801F32B0;
extern s32 D_801F32B4;
extern s32 D_801F32B8;
extern s32 D_801F32BC;
extern s32 D_801F32C0;
extern s32 D_801F32C4;
extern s32 D_801F32C8;
extern s32 D_801F32CC;
extern s32 D_801F32D0;
extern s32 D_801F32D4;
extern s32 D_801F32D8;
extern s32 D_801F32DC;
extern s32 D_801F32E0;
extern s32 D_801F32E4;
extern s32 D_801F32E8;
extern s32 D_801F32EC;
extern s32 D_801F32F0;
extern s32 D_801F32F4;
extern s32 D_801F32F8;
extern s32 D_801F32FC;
extern s32 D_801F3300;
extern s32 D_801F3304;
extern s32 D_801F3308;
extern s32 D_801F330C;
extern s32 D_801F3310;
extern s32 D_801F3314;
extern s32 D_801F3318;
extern s32 D_801F331C;
extern s32 D_801F3320;
extern s32 D_801F36C8;
extern s32 D_801F36CC;
extern s32 D_801F36D0;
extern s32 D_801F36D4;
extern s32 D_801F36D8;
extern s32 D_801F36DC;
extern s32 D_801F36E0;
extern s32 D_801F36E8;
extern s32 D_801F36EC;
extern s32 D_801F36F0;
extern s32 D_801F36F4;
extern s32 D_801F36F8;
extern s32 D_801F36FC;
extern u8 D_801F3700[][0x12];
extern u8 D_801F391C[][0x12];
extern u8 D_801F3B28[][0x14];
extern s32 D_801F3C54;
extern s32 D_801F3C58;
extern s32 D_801F3C5C;
extern s32 D_801F3C60;
extern s32 D_801F3C80;
extern SVECTOR *D_801F3FFC;
extern s32 D_801F40F8;
extern s32 D_801F4288;
extern s32 *D_801F4290;
extern Actor *D_801F4298;
extern s32 D_801F429C;
extern s32 D_801F42A0;
extern s32 D_801F42A4;
extern SVECTOR D_801F42A8;
extern s32 D_801F42B0;
extern s32 D_801F42B4;
extern u32 *D_801F42B8;
extern s32 D_801F42BC;
extern void *D_801F42C0;
extern BattleChar D_801F42C8;
extern BattleCharFunc D_801F42F8;
extern FileLoad D_801F4308[4];
extern u8 *D_801F4328[8];
extern Element *D_801F4350;
extern ElementUse *D_801F4354;
extern s16 *D_801F4358;
extern void *D_801F435C;
extern FileLoad D_801F4360[4];
extern s32 D_801F4380;
extern s32 D_801F4384;
extern s32 D_801F4388;
extern void *D_801F438C;
extern s16 D_801F4390[16];
extern s16 D_801F43B0[12];
extern void *D_801F43C8;
extern void *D_801F43CC;
extern s32 D_801F43D0;
extern void *D_801F43D4;
extern s16 *D_801F43E0[8];
extern u8 D_801F4400[8];
extern void *D_801F4408;
extern s16 *D_801F440C;
extern void *D_801F4410;
extern FileLoad D_801F4418[4];
extern s32 D_801F4438;
extern s32 D_801F443C;
extern void *D_801F4440;
extern s16 *D_801F4444;
extern s32 D_801F4448;
extern s32 D_801F444C;
extern void *D_801F4450;
extern u32 D_801F445C;
extern s32 D_801F4460;
extern void *D_801F4468;

void func_801D3A74(void);         /* the menu */
void func_801D3A18(void);
void func_801D39C0(void);
void func_801D3F7C(void);
void func_801D4460(void);         /* the start screen */
void func_801D4BE4(void);         /* a place to save */
void func_801D4EC8(s32 col, u16 *dst, s32 blk);
void func_801D4F1C(s32 col, u16 *buf, u16 *src);
void func_801D51A4(void);
s32 func_801D5210(u8 *s, s32 pos);
s32 func_801D5440(u8 *s);         /* width of a name */
void func_801D54F8(void);
void func_801D562C(s32 x, s32 y, FontLetter *g, void *ot, s32 cy, s32 col);
s32 func_801D59AC(const u8 *s);         /* width of a text */
void func_801D5F58(s32 x, s32 y, s32 n, s32 tile, u32 col);
void func_801D6130(u8 *dst, u8 *src);
void func_801D6328(s32 x, s32 y, u8 *s, s32 col, void *ot);
void func_801D64B8(s32 x, s32 y, u8 *s, s32 unused, s32 col);
void func_801D6618(s32 a);
u8 *func_801D6860(s32 a, s32 b);
void func_801D6A70(s32 x, s32 y, s32 lit, void *ot);
void func_801D6B6C(s32 x, s32 y, s32 lit, void *ot);
void func_801D6C98(u32 *p, void *ot, s32 col, s32 a3);
void func_801D6D60(s32 i, s32 x, s32 y, void *ot, u32 c);
void func_801D6F44(s32 x, s32 y, s16 angle, void *ot);
void func_801D6F90(s32 x, s32 y, s32 n, s32 type, void *ot);
void func_801D79D0(s32 n, void *ot, s32 fl, s32 page);
void func_801D836C(s32 x, s32 y, s32 n, void *ot);
void func_801D85A8(void);
void func_801D8B14(s32 x, s32 y, s32 size, s32 rz, s32 narrow, s32 anim, Model *model, void *unused, u32 rgb);
s32 func_801D8E54(s32 character);
void func_801D9080(s32 x, s32 y, void *ot);
void func_801D958C(s32 a0);
s32 func_801D9620(void);
void func_801D9630(s32 load);
void func_801D96D0(void);
void func_801D6740(void);
void func_801D79C4(s32 item);
void func_801D8600(u32 *ot);
void func_801D8784(u32 *ot);
void func_801D8930(s32 x, s32 y, s32 size, Model *model, u32 *ot);
void func_801D8D48(s32 c, u32 *ot);
void func_801D8E98(void);
s32 func_801D8F28(void);
void func_801D9430(void);
void func_801DDC00(void);
void func_801EA648(void);
void func_801EAA28(void);
s32 func_801D2EE4(s32 port);      /* format a card */
s32 func_801D57C4(u8 *s, s32 x, s32 y, u32 col);   /* draw a name */
s32 func_801D5C04(const u8 *s, s32 x, s32 y, u32 col);   /* draw a text */
void func_801D61CC(s32 x, s32 y, u8 *s, void *ot, s32 col);   /* draw numbers */
void func_801D6300(s32 x, s32 y, u8 *s, void *ot);
void func_801D6490(s32 x, s32 y, u8 *s, void *ot);
u8 *func_801D68A8(void *messages, s32 n);
void func_801D68BC(s32 x, s32 y, void *parts, s32 n, void *ot, s32, s32 col);   /* draw a window part */
void func_801D6974(s32 x, s32 y, s32, void *ot);   /* draw the cursor */
void func_801D8044(s32 sel, void *ot, s32, s32 kind);
void func_801D9220(s32 sound);
void func_801D9248(s32 sound, s32);
void func_801D926C(s32 x, s32 y, s32 n, void *ot, s32 col);   /* draw the icon of file n */
void func_801EAA90(void);
void func_801EAAB0(void);
void func_801EAABC(s32 page);
void func_801EB080(s32 x, s32 y, s32 n, void *ot);
s32 func_801EB1B8(s32 block);
s32 func_801EB224(void);
void func_801EB36C(s32 x, s32 y, s32 sel, void *ot);
void func_801EB530(s32 x, s32 y, void *ot);
void func_801EB7C0(s32 x, s32 y, s32 block, void *ot);
void func_801EBD44(s32 a, s32 b, s32 c);
s32 func_801EBE98(void);
void func_801EBF68(s32 x, s32 y, void *ot);
void func_801EC158(void);
s32 func_801EC2D0(s32 buffer);
void func_801EF26C(s32 op, s32 ev);
void func_801EFA44(void);
void func_801EFAF4(void);
void func_801EFB3C(void);
void func_801EFBB0(void);
void func_801EFE24(void);
void func_801EFF3C(s32 file);
void func_801F0058(s32 num, s32 exists);
s32 func_801D8E10(s32 character);
void func_801D937C(s32 num, void *icon, void *clut);
void func_801E02F4(s32 character);
typedef struct { u8 pad0[6]; s16 v2; s32 v01; } ActorFT3;    /* offsets of the vertices; < 0: one of the last faces' */
typedef struct { u8 pad0[8]; s32 v01, v23; } ActorFT4;
void func_801EF820(void);
void func_801D9700(s32 a, s32 b);
s32 func_801D9A1C(void);
void func_801DB088(Actor *a, u32 *ot);
void func_801DB154(Actor *o, s16 *p);
void func_801DB34C(Actor *a, u32 *ot);
void func_801DB470(u8 *v, s16 n, ActorFT3 *f, void *ot);
void func_801DB6C0(u8 *v, s16 n, ActorFT4 *f, void *ot);
void func_801DB9B0(Actor *o, s32 n, u32 *ot);
void func_801DBBD0(Model *a, u32 *ot);
void func_801DBCB4(SVECTOR *v, u16 n, ModelGT3 *f, void *ot);
void func_801DBEE4(SVECTOR *v, u16 n, ModelGT4 *f, void *ot);
BattleChar *func_801DC170();
void func_801DC17C(void);
void func_801DC270(void);
void func_801DC2E8(void);
void func_801DCC20(void);
s32 func_801DD30C(s32 arg);
void func_801DDB6C(void);
void func_801DDC68(void);
void func_801DDDBC(void);
void func_801DDDFC(s32 a, s32 b);
s32 func_801DE0E8(void);
void func_801DF710(void);
s32 func_801DF7DC(s32 c);
void func_801DF874(void);
void func_801DFB2C(void);
s32 func_801DFBDC(void);
s32 func_801DFC38(void);
s32 func_801DFD00(void);
s32 func_801DFD58(s32 a0);
s32 func_801DFD9C(s32 a0);
s32 func_801DFDDC(s32 arg0);
s32 func_801DFE08(s32 arg0);
void func_801DFE34(s32 a);
void func_801DFFE0(s32 x, s32 y, s32 level, void *parts, u32 *ot);
s32 func_801E03B0(s32 c);
s32 func_801E044C(s32 a0, s32 a1);
s32 func_801E0518(s32 i, s32 n);
s32 func_801E057C(s16 c, s16 id);
s32 func_801E0630(s16 a, s16 b);
void func_801E08D8(s16 a, s16 b);
void func_801E0A54(void);
s16 func_801E0B28(s16 a, s16 b, s16 c);
s32 func_801E0D34(s16 a, s16 lv, s16 f);
void func_801E0F34(s32 a);
void func_801E1088(s32 a);
void func_801E1254(u8 *s);
void func_801E12DC(void);
void func_801E134C(void);
void func_801E1368(void);
s32 func_801E13B4(s32 a0, s32 a1);
void func_801E1470(s32 a0, s32 a1);
void func_801E150C(void);
void func_801E1DC8(void);
void func_801E2F24(void);
s32 func_801E2F58(void);
void func_801E5318(void);
void func_801E53E8(void);
void func_801E554C(void);
void func_801E559C(void);
void func_801E55E8(void);
void func_801E5630(s32 arg0, s32 arg1);
void func_801E5644(void);
void func_801E56C0(void);
void func_801E5730(void);
void func_801E5794(s32 a0);
void func_801E5888(s32 a);
s32 func_801E59BC(void);
void func_801E7318(void);
s32 func_801E73F4(s32 a0);
void func_801E742C(void);
void func_801E7534(s32 x, s32 y, void *ot, s32 col);
s32 func_801E75D8(void);
void func_801E7D00(s32 a0);
s32 func_801E7DD0(void);
s32 func_801E7DF8(void);
s32 func_801E7E08(s32 a0);
void func_801E7E78(s32 a0);
void func_801E7EF0(s32 a0, s32 a1, s32 a2);
void func_801E7F84(s32 a0, s32 a1, s32 a2);
void func_801E7FF8(s32 arg0);
void func_801E804C(void);
void func_801E8110(s32 x, s32 y, s32 w, s32 h);
void func_801E8878(s32 x, s32 y);
void func_801E89A4(s32 x);
void func_801E8AD0(s32 x, s32 y, void *ot);
void func_801E8B50(s32 a, s32 x, s32 y, s32 w, s32 c0, s32 c1, s32 c2);
void func_801E8C84(s32 x, s32 y);
void func_801E904C(s32 n, s32 x, s32 y);
void func_801E91A8(s32 x, s32 y);
void func_801E9390(s32 x, s32 y, s32 c);
void func_801E9544(s32 x, s32 y);
void func_801E9718(s32 x, s32 y, s32 c);
void func_801E98CC(s32 arg0, s32 arg1);
void func_801E99F4(s32 a);
void func_801E9AE8(s32 a0);
void func_801E9B80(void);
void func_801E9BEC(void);
s32 func_801E9D38(void);
/* a stream of bits */
void func_801EE910(void *p);      /* start */
void func_801EE930(void *p);      /* end */
s32 func_801EE950(s32 n);         /* read n bits */
void func_801EE9EC(s32 v, s32 n); /* write n bits */
void func_801EEA68();
void func_801EEA78();
void func_801EEA88();
void func_801EEA98();
s32 func_801EEAA8(void);          /* event that arrived */
void func_801EEAE8(void);         /* forget old events */
s32 func_801EEB68(void);          /* wait for the card */
void func_801EEC00(void);
s32 func_801EEC58(s32 a, s32 *op, s32 *result);
s32 func_801EEE38(s32 port);
s32 func_801EEE98(s32 port);
s32 func_801EEEF8(s32 port, char *name, DIRENTRY *d, s32 *n);
s32 func_801EEFD4(s32 port, char *name, void *buf, s32 offset, s32 size);
s32 func_801EF0CC(s32 port, char *name, void *buf, s32 offset, s32 size);
void func_801EF1C4(void);
s32 func_801EF1FC(s32 port, char *name, s32 blocks);
s32 func_801F057C(void *p, s32 n);
void func_801F05AC(void);
s32 func_801F0608(void);
void func_801F1188(void);
void func_801F1B44(void);

#endif
