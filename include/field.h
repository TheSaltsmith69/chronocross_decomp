/* What the overlays that run on top of the field program (party screens, menus) share with
 * it; the main EXE is in engine.h. Fields and functions without a known meaning keep their
 * offset or address. */
#ifndef FIELD_H
#define FIELD_H

#include "engine.h"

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

/* Part of the field program's state. */
typedef struct {
    u8 pad0[0x5C];
    u32 flags;
} FieldState;

/* A font made of textures: offsets of the letters. */
typedef struct {
    u8 pad0[0xC];
    u16 letters[1];
} Font;
typedef struct {
    u16 h0, h2;
    s16 x, y;
    u8 u, v;
    u16 clut;
    u8 w, h;
    u16 tpage;
} FontLetter;

/* main EXE; not in engine.h because some effects declare them with a type of their own */
extern MATRIX *D_800A1258;
void func_80011694(void *p);   /* start a TILE */
void func_80096178(Actor *, void *);
extern void *D_800E6968;         /* messages of the menus, "mess" */
extern s32 D_800E21F0;
extern s32 D_800E21F8;           /* saving is not allowed here */
extern s32 D_800641B8, D_800641BC;   /* place in the list of files and card, for next time */
extern s32 D_800641A4, D_800641A8, D_800641AC, D_800641B0;
extern u8 D_8006B456;
extern u8 D_8006B43D, D_8006B43F;
extern s32 D_8007E7A4;
extern u8 D_8005783C[];          /* archive of texts */
extern u32 *D_8007EDFC;
extern u32 D_8007E9E8;           /* buttons */
extern u16 D_8007E9EE;           /* buttons just pressed, repeating */
void func_8001AA04(s32);
void func_800458F4(void);
s32 func_80018D44(s32 port);     /* _card_info */
s32 func_80018D54(s32 port);     /* _card_load */
s32 func_800225A4(s32 sjis);     /* find a letter in the BIOS font, or -1 */
void func_80022964(void);        /* EnterCriticalSection */
void func_80022974(void);        /* ExitCriticalSection */
s32 func_80029684(char *dst, char *fmt, ...);   /* sprintf */
void func_80030680(void);
void func_800307F8(u32 *ot);
void func_80032FAC(void *);
void func_8003CC2C(s32 buffer);
void func_8003E444(void);
void func_8004A18C(s32 sound, s32 volume, s32, s32);
void func_8008EF24(Model *, s32);
void func_8008EF4C(Model *, CVECTOR *color);
void func_8008EF68(Model *, s32);
void func_8008EF78(Model *, s32);

/* field program */
extern u8 D_800E157C[][2];
extern s16 D_800E1DC4[];         /* window pieces, 7 values each */
extern s16 *D_800E39E4;
extern u8 D_800E39E1;          /* a New Game+ is starting */
extern u8 D_800E3A12;
extern s32 D_800E3A44;         /* index of the frame buffer being filled */
extern FieldState D_800E3A50;
extern s16 D_800E3C6C;
extern s16 D_800E581E;
extern u8 D_800E4120;          /* a party screen is open */
extern SaveData *D_800E4184;   /* the finished game a New Game+ starts from */
extern u8 D_800E5464;
extern CharSlot D_800E5598[];
extern u16 D_800E5620;         /* buttons just pressed, without repeat */
extern u16 D_800E5758;         /* buttons just pressed */
extern volatile u8 D_800E579A; /* a new picture is ready */
extern s32 D_800E647C;
extern s32 D_800E6490;
extern s32 D_800E64EC;
extern Font *D_800E6908;

void func_800A4DB0(void);
void func_800A4DE4(void);
void func_800A4E0C(void);
s32 func_800A4F44(void);
void func_800A5150(void);
void func_800A5188(void);
void func_800A52B0(MATRIX *m, SVECTOR *from, SVECTOR *at, SVECTOR *up);  /* camera */
void func_800A5490(u16 *clut, s32 n);
void func_800A54D4(void *image, s32 x, s32 y, s32 clutX, s32 clutY);
void func_800A550C(s32);
s32 func_800A5578(void);
void func_800A71F0(void);
void func_800A748C(void);
void func_800A74F0(void);
void func_800AB060(void);
void func_800ACACC(u32 *ot);
void func_800AD3C0(s32);
void func_800AD420(s32);
void func_800B6C28(void);
void func_800BB3EC(s32, s32 count, s32);
void func_800BB58C(s32 item, s32 count);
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
void func_800D489C(RECT *, RECT *);
void func_800D49D0(SVECTOR *v, s32 x, s32 y, s32 w, s32 h);
void func_800D65C4(void *dst, Glyph *glyph, s32);
void func_800D6900(void);
void func_800D6BD4(s32 x, s32 y, s32 w, s32 h);              /* clear part of the VRAM */
void func_800D6C58(s32 x, s32 y, s32 w, s32 h, void *p);     /* VRAM to memory */
void func_800D6C94(s32 x, s32 y, s32 w, s32 h, void *p);     /* memory to VRAM */
void func_800DC324(s32);
void func_800DC7EC(void *tim, s32 clutX, s32 clutY, s32 x, s32 y);   /* upload a texture */
void func_800DC308(void);
void func_800DC318(void);
/* A list of texts to turn into textures, one each frame. Only the menu's Japanese memory card
 * messages still use it, and the USA version just throws them away. */
void func_800DC8C8(void);        /* empty it */
void func_800DC8E8(char *sjis, s32 n);
s32 func_800DC930(void);         /* 1: all done */
s32 func_800DC950(void);         /* do one */
s32 func_800DCA94(s32 character, s32 n);
void func_800DCADC(s32 character, s32 n, s32 v);
void func_800DDF50(s32 x, s32 y, void *);

#endif
