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
extern u32 D_801F44C8;            /* bits written */
extern s32 D_801F44CC;            /* size of the part being written */
extern s32 D_801F44E0;            /* file whose header is read */
extern u8 *D_801F44E4;            /* headers of all files */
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
void func_801EEB68(void);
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
