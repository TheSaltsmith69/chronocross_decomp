/* What the overlays that run on top of the field program (party screens, menus) share with
 * it and with the main EXE. Fields and functions without a known meaning keep their offset
 * or address. */
#ifndef FIELD_H
#define FIELD_H

#include "effect.h"

/* A playable character in the save data. */
typedef struct {
    u8 b0;
    u8 element;       /* one bit, from bit 2 */
    u8 pad2[0x14];
    s16 h16;
    u8 b18, b19, b1A, b1B, b1C, b1D;
    u8 pad1E[2];
    u16 h20, h22, h24[3];
    u8 pad2A[3];
    u8 portrait;      /* 0x2D */
    u8 pad2E[0x12];
    u16 h40[0x30];
    u8 padA0[0x10];
    u32 wB0;
    u8 padB4[4];
    s16 hB8;
    u8 padBA[0x12];
} Character;

typedef struct {
    Character chars[44];
    u16 h2310[0x202];
    u32 w2714;
    u8 pad2718[0x300];
    u8 b2A18[0x300];
    u8 b2D18[0xC0];
    s32 recruited[2]; /* 0x2DD8, a bit for each character */
    s32 w2DE0;
    u8 b2DE4[4];      /* [3]: the chosen party member in ov_party2 */
    u8 i2DE8[0x2C][16];
    u8 pad30A8[4];
    u16 h30AC, h30AE;
    u8 pad30B0[4];
    u16 h30B4[0x160];
    u8 pad3374[0x420];
    s32 w3794[2];     /* bits for each character, as recruited */
    s32 gone[2];      /* 0x379C */
    u8 pad37A4[0x18];
    u32 w37BC[2];
    u16 h37C4, h37C6;
    u32 w37C8[2];
} SaveData;

/* Everything for one of the two frame buffers. */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u32 ot[0x1000];   /* 0x70 */
    u32 ot2[8];       /* 0x4070, for menus */
} DrawBuffer;

/* A file to load: number in the archive, address. A list ends with 0. */
typedef struct {
    s32 file;
    void *dst;
} FileLoad;

/* Where a character's model and texture go. */
typedef struct {
    void *model;
    s32 w4;
    s16 x, y, clutX, clutY;
} CharSlot;

/* A window frame made of ten textured pieces, for both frame buffers. */
typedef struct {
    SVECTOR v[10][4];
    DR_TWIN twin[2][10];
    POLY_FT4 quad[2][10];
    RECT tw[2][10];
    DR_TWIN twinEnd[2];
    RECT twEnd[2];
    s32 x, y, w, h;
} Window;

typedef struct { u8 b[22]; } Glyph;

/* main EXE */
extern s16 D_8006B230;
extern s32 D_8006B3E8;
extern SaveData D_8006EBC8;
extern s32 D_800724F0[];
extern u8 D_80072580[];        /* width of each letter */
extern s32 D_8007E6C0[3];      /* characters in the party, 0xFF: none */
extern Glyph *D_8007E6D0;      /* the font */
extern void *D_8007E6D8[];
extern s32 D_8007E6E8;
extern void *D_8007E778[];
extern DrawBuffer D_8007EE88[2];
extern DrawBuffer *D_80086FB4; /* the one being filled */

void func_80011614(void *p);   /* start a SPRT */
void func_80011694(void *p);   /* start a TILE */
s32 func_8001C09C(s32 character);
void func_80026784(s32 x, s32 y);  /* screen centre */
void func_800267A4(s32 h);         /* projection distance */
void func_8002B6C0(void);
void func_8003CB78(s32, s32);
void func_8003CCB0(void);
void func_80046698(FileLoad *list, s32);

/* field program */
extern u8 D_800E157C[][2];
extern s16 D_800E1DC4[];         /* window pieces, 7 values each */
extern s32 D_800E3A44;         /* index of the frame buffer being filled */
extern s16 D_800E3C6C;
extern u8 D_800E4120;          /* a party screen is open */
extern u8 D_800E5464;
extern CharSlot D_800E5598[];
extern u16 D_800E5758;         /* buttons just pressed */
extern s32 D_800E647C;
extern s32 D_800E6490;

void func_800A4DE4(void);
void func_800A4E0C(void);
s32 func_800A4F44(void);
void func_800A5150(void);
void func_800A5188(void);
void func_800A5490(u16 *clut, s32 n);
void func_800A54D4(void *image, s32 x, s32 y, s32 clutX, s32 clutY);
void func_800A550C(s32);
s32 func_800A5578(void);
void func_800A71F0(void);
void func_800A748C(void);
void func_800A74F0(void);
void func_800AB060(void);
void func_800AD3C0(s32);
void func_800AD420(s32);
void func_800B6C28(void);
void func_800BF798(s32 character, s32 slot);
void func_800BFC20(s32);
void func_800C0658(s32 slot);
void func_800C08AC(s32 slot);
void func_800C08F4(s32 slot);
void func_800CEFC4(s32 x, s32 y, u32 *ot, s32 buffer, s32, s32);
void func_800CF120(s32, s32);
void func_800CF5FC(s32 sound);
void func_800CF664(s32 num, u8 *digits);
u8 *func_800CF764(s32, s32);     /* a name as text */
void func_800D49D0(SVECTOR *v, s32 x, s32 y, s32 w, s32 h);
void func_800D65C4(void *dst, Glyph *glyph, s32);
void func_800D6900(void);
void func_800D6BD4(s32 x, s32 y, s32 w, s32 h);              /* clear part of the VRAM */
void func_800D6C58(s32 x, s32 y, s32 w, s32 h, void *p);     /* VRAM to memory */
void func_800D6C94(s32 x, s32 y, s32 w, s32 h, void *p);     /* memory to VRAM */

#endif
