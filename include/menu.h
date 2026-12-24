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
    s32 w40, w44, w48;
    s32 frames;               /* 0x4C, since the page was set up */
    s32 delay;                /* 0x50, until buttons work again */
    s32 w54, w58, w5C, w60, w64;
    u8 pad68[0x114];
    char *end;                /* 0x17C, for strtoul */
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
extern s32 D_801F3188;            /* members of the party */
extern s32 D_801F3190;
extern s32 D_801F319C;            /* a game was loaded */
extern s32 D_801F31A4;            /* 0: from the menu, 1: load, 2: load for Continue+, 3: save */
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

s32 func_801D2EE4(s32 port);      /* format a card */
s32 func_801D57C4(u8 *s, s32 x, s32 y, u32 col);   /* draw a name */
s32 func_801D5C04(u8 *s, s32 x, s32 y, u32 col);   /* draw a text */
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
s32 func_801EC2D0(void);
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
