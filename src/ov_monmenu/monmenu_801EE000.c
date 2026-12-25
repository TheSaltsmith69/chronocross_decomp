#include "field.h"

/* A screen for choosing three monsters: three slots, a list of names to scroll through and the
 * models of the chosen ones. The names are drawn over a running picture (BreakDraw). */

/* The list of names, in memory from memAlloc. */
typedef struct {
    DR_MODE mode0, mode1;
    RECT tw0, tw1;
    SPRT letters[0x60C];      /* 0x28, 12 for each name */
    TILE tiles[2];            /* 0x7918 */
    RECT clip[2];             /* 0x7938, where the list shows, for each buffer */
    RECT screen[2];           /* 0x7948 */
    u8 image[0x60];           /* 0x7958, a letter being made */
    s16 x, y;                 /* 0x79B8 */
    s16 penX, penY;           /* 0x79BC, where the next letter goes */
    s16 w, h;                 /* 0x79C0, in letters */
    s16 vramX, vramY;         /* 0x79C4, where its image goes */
    s16 count;                /* 0x79C8 */
    u16 column;               /* 0x79CA, four letters share a palette row */
    s16 vramLeft, h79CE;      /* 0x79CC */
    u8 *text;                 /* 0x79D0 */
    s32 w79D4;
} NameList;

/* A background picture: texture page, sprite, texture window. */
typedef struct {
    DR_MODE mode;
    SPRT sprite;
    RECT tw;
    u8 pad28[8];
    DR_TWIN twin;             /* 0x30, back to the whole texture page */
    RECT twEnd;
} Background;

/* addPrim, but with the top byte of the address cut off first, which gives other code */
#define addPrimMasked(ot, p) { setaddr(p, getaddr(ot)); setaddr(ot, (u32)(p) & 0xFFFFFF); }

typedef struct { SPRT s[12]; } NameRow;
typedef struct { SPRT s[252]; } NamePage;

extern u8 D_8007239C[];           /* the choice, for the save data */
extern u8 D_800724E5;             /* which row of three in D_8007E790 */
extern u16 D_8007E790[9];         /* the three chosen (place in the list) of each, 0xFF: none */

extern s16 D_801F0C94[][2];       /* for each monster: files, scale */
extern s32 D_801F1004;
extern s32 D_801F1008[];
extern s32 D_801F1010;            /* angle */
extern s32 D_801F1014;
extern NameList *D_801F1018;
extern u16 D_801F1024[];          /* monsters in the list, 0xFFFF: none, 0x8000: taken */
extern u8 D_801F1134[];           /* width of each name */
extern u8 D_801F11C4[];           /* width of each letter */
extern u32 *D_801F17F4[2];        /* packet memory */
extern u32 *D_801F17FC;           /* next free packet */
extern s32 D_801F1800;            /* buffer being filled */
extern u32 D_801F1804[][4];       /* ordering tables */
extern u16 D_801F1824[];          /* place in the list of the three chosen, 0xFF: none */
extern u16 D_801F182C[];          /* the same, for the models loaded */
extern u16 D_801F1834[];          /* monsters of the models */
extern POLY_FT4 D_801F1844[2];    /* cursor */
extern TILE D_801F1894[];         /* fade */
extern DR_MODE D_801F18B4[];
extern s32 D_801F18CC;
extern s32 D_801F18D0;
extern Background D_801F18D4[2] asm("D_801F18E0-0xC");
extern Background D_801F1964[2] asm("D_801F1970-0xC");
extern DR_AREA D_801F19F4[];
extern RECT D_801F1A34[];
extern DR_OFFSET D_801F1A54[];
extern DR_ENV D_801F1A94[];
extern DVECTOR D_801F1B2C[];
extern s32 D_801F1B3C;            /* scrolling: 1 down, 2 up */
extern s32 D_801F1B40;            /* 0: choosing a slot, 1: a monster */
extern s32 D_801F1B44;            /* slot */
extern s32 D_801F1B48;            /* cursor column */
extern s32 D_801F1B4C;            /* cursor row on the screen */
extern s32 D_801F1B50;            /* pixels scrolled */
extern s32 D_801F1B54;            /* first row on the screen */
extern s32 D_801F1B58;            /* leave */
extern s16 D_801F1B5C;            /* show the picture */
extern s32 D_801F1B60;            /* a model is being loaded */
extern u8 D_801F1B64[];           /* slot has an actor */
extern u8 D_801F1B68[];           /* its model is ready */
extern Actor *D_801F1B74[];
extern void *D_801F1B84[];        /* model files */
extern void *D_801F1B94[];        /* texture files */
extern FileLoad D_801F1BA4[];
extern s32 D_801F1BC4;            /* place in the list of the model to load */
extern s32 D_801F1BC8;            /* and its slot */
extern MATRIX D_801F1BD4;
extern volatile s32 D_801F1BF4;   /* buffer shown */

void monsterMenuControl(void);
void monsterMenuRun(void);

/* The cursor: frame n of the animation. */
void monsterDrawCursor(s32 x, s32 y, u32 *ot, s32 i, s32 n) {
    POLY_FT4 *p;
    POLY_FT4 *b = D_801F1844;

    p = &b[i];
    y += 4;
    setXYWH(p, x, y, 8, 8);
    p->u0 = 0x80;
    p->v0 = n * 12 - 0x80;
    p->u1 = 0x88;
    p->v1 = n * 12 - 0x80;
    p->u2 = 0x80;
    p->v2 = n * 12 - 0x73;
    p->u3 = 0x88;
    p->v3 = n * 12 - 0x73;
    addPrim(ot, p);
}

/* The packets of the cursor. */
void monsterCursorMake(void) {
    POLY_FT4 *p = D_801F1844;

    func_80011574(p);
    setRGB0(p, 0x80, 0x80, 0x80);
    p->clut = GetClut(0x100, 0xF4);
    p->tpage = GetTPage(0, 0, 0x3A0, 0x80);
    p[1] = p[0];
}

/* Switch to the other packet memory and ordering table. */
void monsterPacketsSwap(void) {
    D_801F1800 = (D_801F1800 + 1) & 1;
    D_801F17FC = D_801F17F4[D_801F1800];
    ClearOTag(D_801F1804[D_801F1800], 4);
}

/* Memory for a packet of this size. */
void *monsterPacketAlloc(s32 size) {
    u32 *p = D_801F17FC;

    D_801F17FC = p + size / 4;
    return p;
}

/* Is this monster still free? */
s32 monsterIsFree(s32 a0) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (D_8007E790[i] == a0) {
            return 0;
        }
    }
    for (i = 0; i < 3; i++) {
        if (D_801F1824[i] == a0) {
            return 0;
        }
    }
    return 1;
}

/* Memory and packets of the list, which monsters are in it (a bit for each in h2310[0x1F0...]), and the first three that are free are chosen. */
void monsterListSetUp(s32 x, s32 y, s32 w, s32 h) {
    s32 i, j, n, b;
    u32 k;

    monsterCursorMake();
    D_801F17F4[0] = memAlloc(0x5000, 0, 2);
    D_801F17F4[1] = memAlloc(0x5000, 0, 2);
    D_801F1018 = memAlloc(0x79D8, 0, 2);
    n = 0xFFFF;
    for (i = 0x83; i >= 0; i--) {
        D_801F1024[i] = n;
    }
    i = n = b = 0;
    for (; i < 16; i++) {
        k = D_8006EBC8.h2310[i + 0x1F0];
        for (j = 15; j >= 0; j--) {
            if (k & 1) {
                D_801F1024[n] = b;
                n++;
            }
            k >>= 1;
            b++;
        }
        if (n >= 0x82) {
            break;
        }
    }
    for (i = D_800724E5 * 3; i < 9; i++) {
        D_8007E790[i] = 0xFF;
    }
    for (i = 0; i < 3; i++) {
        D_801F1824[i] = 0xFF;
        D_801F182C[i] = 0xFE;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 0x81; j++) {
            if (D_801F1024[j] != 0xFFFF && monsterIsFree(j)) {
                D_801F1824[i] = j;
                D_801F1024[j] |= 0x8000;
                break;
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if (D_8007E790[i] != 0xFF) {
            D_801F1024[D_8007E790[i]] |= 0x8000;
        }
    }
    D_801F1018->penX = x;
    D_801F1018->penY = y;
    D_801F1018->x = x;
    D_801F1018->y = y;
    D_801F1018->w = w;
    D_801F1018->h = h;
    D_801F1018->count = 0;
    D_801F1018->vramLeft = 0x280;
    D_801F1018->vramX = 0x280;
    D_801F1018->vramY = 0;
    D_801F1018->column = 0;
    D_801F1018->tw0.x = 0;
    D_801F1018->tw0.y = 0;
    D_801F1018->tw0.w = 0xFF;
    D_801F1018->tw0.h = 0xFF;
    D_801F1018->tw1.x = 0;
    D_801F1018->tw1.y = 0;
    D_801F1018->tw1.w = 0xFF;
    D_801F1018->tw1.h = 0xFF;
    SetDrawMode(&D_801F1018->mode0, 0, 0, GetTPage(0, 0, 0x280, 0), &D_801F1018->tw0);
    SetDrawMode(&D_801F1018->mode1, 1, 0, GetTPage(0, 0, 0x280, 0), &D_801F1018->tw1);
    D_801F1018->clip[0].x = x;
    D_801F1018->clip[0].y = y;
    D_801F1018->clip[0].w = w * 12;
    D_801F1018->clip[0].h = h * 13;
    D_801F1018->clip[1].x = x + 0x140;
    D_801F1018->clip[1].y = y;
    D_801F1018->clip[1].w = w * 12;
    D_801F1018->clip[1].h = h * 13;
    D_801F1018->screen[0].x = 0;
    D_801F1018->screen[0].y = 0;
    D_801F1018->screen[0].w = 0x140;
    D_801F1018->screen[0].h = 0xE0;
    D_801F1018->screen[1].x = 0x140;
    D_801F1018->screen[1].y = 0;
    D_801F1018->screen[1].w = 0x140;
    D_801F1018->screen[1].h = 0xE0;
    rectClip(&D_801F1018->clip[0], &D_801F1018->screen[0]);
    rectClip(&D_801F1018->clip[1], &D_801F1018->screen[1]);
    func_80011694(&D_801F1018->tiles[0]);
    D_801F1018->tiles[0].r0 = 0;
    D_801F1018->tiles[0].g0 = 0;
    D_801F1018->tiles[0].b0 = 0;
    D_801F1018->tiles[0].x0 = D_801F1018->clip[0].x;
    D_801F1018->tiles[0].y0 = D_801F1018->clip[0].y;
    D_801F1018->tiles[0].w = D_801F1018->clip[0].w;
    D_801F1018->tiles[0].h = D_801F1018->clip[0].h;
    D_801F1018->tiles[1] = D_801F1018->tiles[0];
    func_80011694(&D_801F1894[0]);
    D_801F1894[0].r0 = 0xFF;
    D_801F1894[0].g0 = 0xFF;
    D_801F1894[0].b0 = 0xFF;
    D_801F1894[0].x0 = 0;
    D_801F1894[0].y0 = 0;
    D_801F1894[0].w = 0x140;
    D_801F1894[0].h = 0xE0;
    func_80011474(&D_801F1894[0], 1);
    D_801F1894[1] = D_801F1894[0];
    SetDrawMode(&D_801F1018->mode1, 1, 0, GetTPage(0, 0, 0x280, 0), &D_801F1018->tw1);
    SetDrawMode(&D_801F18B4[0], 0, 0, GetTPage(2, 0, 0, 0), 0);
    SetDrawMode(&D_801F18B4[1], 0, 0, GetTPage(2, 0, 0, 0), 0);
    D_801F18CC = 0;
    D_801F18D0 = 0xF8;
    for (j = 0; j < 0x60C; j++) {
        func_80011614(&D_801F1018->letters[j]);
        (D_801F1018->letters + j)->r0 = 0x80;
        (D_801F1018->letters + j)->g0 = 0x80;
        (D_801F1018->letters + j)->b0 = 0x80;
        D_801F1018->letters[j].w = D_801F1018->letters[j].h = 11;
    }
    func_80011614(&D_801F18D4[0].sprite);
    setRGB0(&D_801F18D4[0].sprite, 0x80, 0x80, 0x80);
    D_801F18D4[0].sprite.u0 = D_801F18D4[0].sprite.v0 = 0;
    D_801F18D4[0].sprite.x0 = 0;
    D_801F18D4[0].sprite.y0 = 0;
    D_801F18D4[0].sprite.w = 0x280;
    D_801F18D4[0].sprite.h = 0xDC;
    D_801F18D4[0].sprite.clut = GetClut(0x380, 0xC0);
    {
        Background *p = &D_801F18D4[1];

        p->sprite = D_801F18D4[0].sprite;
    }
    setRECT(&D_801F18D4[0].tw, 0, 0x80, 0x40, 0x40);
    setRECT(&D_801F18D4[1].tw, 0, 0x80, 0x40, 0x40);
    SetDrawMode(&D_801F18D4[0].mode, 0, 0, GetTPage(0, 0, 0x380, 0x80), &D_801F18D4[0].tw);
    SetDrawMode(&D_801F18D4[1].mode, 0, 0, GetTPage(0, 0, 0x380, 0x80), &D_801F18D4[1].tw);
    setRECT(&D_801F18D4[0].twEnd, 0, 0, 0xFF, 0xFF);
    setRECT(&D_801F18D4[1].twEnd, 0, 0, 0xFF, 0xFF);
    SetTexWindow(&D_801F18D4[0].twin, &D_801F18D4[0].twEnd);
    SetTexWindow(&D_801F18D4[1].twin, &D_801F18D4[1].twEnd);
    func_80011614(&D_801F1964[0].sprite);
    setRGB0(&D_801F1964[0].sprite, 0x80, 0x80, 0x80);
    D_801F1964[0].sprite.x0 = D_801F1018->clip[0].x;
    D_801F1964[0].sprite.y0 = D_801F1018->clip[0].y;
    D_801F1964[0].sprite.u0 = D_801F1964[0].sprite.v0 = 0;
    D_801F1964[0].sprite.w = D_801F1018->clip[0].w;
    D_801F1964[0].sprite.h = D_801F1018->clip[0].h;
    D_801F1964[0].sprite.clut = GetClut(0x380, 0xC0);
    {
        Background *p = &D_801F1964[1];

        p->sprite = D_801F1964[0].sprite;
    }
    setRECT(&D_801F1964[0].tw, 0, 0x80, 0x40, 0x40);
    setRECT(&D_801F1964[1].tw, 0, 0x80, 0x40, 0x40);
    SetDrawMode(&D_801F1964[0].mode, 0, 0, GetTPage(0, 0, 0x380, 0x80), &D_801F1964[0].tw);
    SetDrawMode(&D_801F1964[1].mode, 0, 0, GetTPage(0, 0, 0x380, 0x80), &D_801F1964[1].tw);
    setRECT(&D_801F1964[0].twEnd, 0, 0, 0xFF, 0xFF);
    setRECT(&D_801F1964[1].twEnd, 0, 0, 0xFF, 0xFF);
    SetTexWindow(&D_801F1964[0].twin, &D_801F1964[0].twEnd);
    SetTexWindow(&D_801F1964[1].twin, &D_801F1964[1].twEnd);
}

/* Make the letters of the next name, 12 places; returns its width. */
s32 monsterNameMake(void) {
    RECT r;
    s32 sum = 0;
    s32 i, j, n;
    Glyph *g;
    u8 *t;

    for (i = 0; i < 12; i++) {
        n = 0;
        if (!(D_801F1018->column & 3)) {
            for (j = 0; j < 0x60; j++) {
                D_801F1018->image[j] = 0;
            }
        }
        if (*D_801F1018->text < 0x20) {
            g = D_8007E6D0;
        } else {
            s32 k = *D_801F1018->text - 0x20;
            t = D_80072580;
            g = &D_8007E6D0[k];
            n = t[k];
            D_801F1018->text++;
            sum += n;
        }
        glyphToPicture(D_801F1018->image, g, D_801F1018->column & 3);
        r.x = D_801F1018->vramX;
        r.y = D_801F1018->vramY;
        r.w = 4;
        r.h = 12;
        LoadImage(&r, D_801F1018->image);
        D_801F1018->letters[D_801F1018->count].u0 = D_801F1018->vramX * 4;
        D_801F1018->letters[D_801F1018->count].v0 = D_801F1018->vramY;
        D_801F1018->letters[D_801F1018->count].clut = GetClut(((D_801F1018->column & 3) << 4) | 0x380, 0xF8);
        D_801F1018->letters[D_801F1018->count].x0 = D_801F1018->penX;
        D_801F1018->letters[D_801F1018->count].y0 = D_801F1018->penY;
        D_801F1018->penX += n;
        if (!(++D_801F1018->column & 3)) {
            D_801F1018->vramX += 3;
        }
        if (D_801F1018->vramX > D_801F1018->vramLeft + 0x3B) {
            D_801F1018->vramX = D_801F1018->vramLeft;
            D_801F1018->vramY += 12;
        }
        D_801F11C4[D_801F1018->count] = n;
        D_801F1018->count++;
    }
    return sum;
}

/* All names, three in a row. */
void monsterNamesMake(void) {
    s32 i;

    monsterListSetUp(0x10, 0x80, 0x18, 6);
    for (i = 0; i < 42; i++) {
        D_801F1018->penX = 0x1C;
        D_801F1018->text = fieldTextGet(6, (u8)D_801F1024[i * 3]);
        D_801F1134[i * 3] = monsterNameMake();
        D_801F1018->penX = 0x7C;
        D_801F1018->text = fieldTextGet(6, (u8)D_801F1024[i * 3 + 1]);
        D_801F1134[i * 3 + 1] = monsterNameMake();
        D_801F1018->penX = 0xDC;
        D_801F1018->text = fieldTextGet(6, (u8)D_801F1024[i * 3 + 2]);
        D_801F1134[i * 3 + 2] = monsterNameMake();
        D_801F1018->penY += 13;
    }
}

/* Everything at the start. */
void monsterMenuReset(void) {
    D_801F1B58 = 0;
    D_801F1B40 = 0;
    D_801F1B3C = 0;
    D_801F1B44 = 0;
    D_801F1B48 = 0;
    D_801F1B4C = 0;
    D_801F1B54 = 0;
    D_801F1B50 = 0;
    D_8006B3E4 = 0x14;
    D_8006B3E8 = 3;
    D_800E64EC = 0;
}

/* The buttons: choose one of the three places, then a monster from the list. */
void monsterMenuControl(void) {
    s32 i, k;

    if (D_801F1B58 != 0) {
        return;
    }
    if (D_801F1B40 == 0) {
        D_801F1004 = 0;
        if (D_800E5758 & 0x8000) {
            menuSoundPlay(1);
            if (D_801F1B44 == 0) {
                D_801F1B44 = 2;
            } else {
                D_801F1B44--;
            }
        }
        if (D_800E5758 & 0x2000) {
            menuSoundPlay(1);
            if (D_801F1B44 != 2) {
                D_801F1B44++;
            } else {
                D_801F1B44 = 0;
            }
        }
        if (D_800E5620 & 0x20) {
            menuSoundPlay(8);
            D_801F1B40 = 1;
        }
        if (D_800E5620 & 0x40) {
            menuSoundPlay(8);
            D_801F1B58 = D_801F18CC = 1;
            for (k = 0; k < 3; k++) {
                D_8007E790[k + D_800724E5 * 3] = D_801F1824[k];
                D_8007239C[k] = D_801F1024[D_801F1824[k]];
            }
        }
    } else {
        D_8006B3E8 = 3;
        for (i = 0; i < 2; i++) {
            switch (D_801F1B3C) {
            case 0:
                if ((D_800E5758 & 0x8000) && i == 0) {
                    if (D_801F1B48 != 0) {
                        menuSoundPlay(1);
                        D_801F1B48--;
                    } else if (D_801F1B54 != 0) {
                        menuSoundPlay(1);
                        D_801F1B48 = 2;
                        goto up;
                    } else if (D_801F1B4C != 0) {
                        menuSoundPlay(1);
                        D_801F1B48 = 2;
                        D_801F1B4C--;
                    }
                }
                if ((D_800E5758 & 0x2000) && i == 0) {
                    if (D_801F1B48 != 2) {
                        menuSoundPlay(1);
                        D_801F1B48++;
                    } else if (D_801F1B54 != 0x24) {
                        menuSoundPlay(1);
                        D_801F1B48 = 0;
                        goto down;
                    } else if (D_801F1B4C != 5) {
                        menuSoundPlay(1);
                        D_801F1B48 = 0;
                        D_801F1B4C++;
                    }
                }
                if (D_800E5758 & 0x4000) {
                down:
                    if (D_801F1B4C == 5) {
                        if (D_801F1B54 < 0x24) {
                            menuSoundPlay(1);
                            D_801F1B3C = 1;
                            goto one;
                        }
                    } else {
                        menuSoundPlay(1);
                        D_800E5758 = 0;
                        if (i == 0) {
                            D_801F1B4C++;
                        }
                    }
                }
                if (D_800E5758 & 0x1000) {
                up:
                    if (D_801F1B4C == 0) {
                        if (D_801F1B54 != 0) {
                            menuSoundPlay(1);
                            D_801F1B54--;
                            D_801F1B50 = 0xC;
                            D_801F1B3C = 2;
                            goto two;
                        }
                    } else {
                        menuSoundPlay(1);
                        D_800E5758 = 0;
                        if (i == 0) {
                            D_801F1B4C--;
                        }
                    }
                }
                break;
            case 1:
            one:
                D_801F1B50++;
                if (D_801F1B50 >= 0xD) {
                    D_801F1B50 = 0;
                    D_801F1B3C = 0;
                    D_801F1B54++;
                } else {
                    D_8006B3E8 = 0;
                }
                break;
            case 2:
            two:
                if (D_801F1B50 <= 0) {
                    D_801F1B50 = 0;
                    D_801F1B3C = 0;
                } else {
                    D_8006B3E8 = 0;
                }
                D_801F1B50--;
                break;
            }
        }
        if (D_801F1B3C == 0) {
            if (D_800E5620 & 0x20) {
                if ((D_801F1024[D_801F1B48 + D_801F1B4C * 3 + D_801F1B54 * 3] & 0x8000) == 0) {
                    menuSoundPlay(8);
                    D_801F1024[D_801F1824[D_801F1B44]] &= 0xFF;
                    D_801F1824[D_801F1B44] = D_801F1B48 + (D_801F1B54 + D_801F1B4C) * 3;
                    D_801F1024[D_801F1824[D_801F1B44]] |= 0x8000;
                } else {
                    menuSoundPlay(0x18);
                }
            }
            if (D_800E5620 & 0x40) {
                menuSoundPlay(8);
                D_801F1B40 = 0;
            }
        }
    }
}

/* At each vertical blank: stop what the GPU draws, draw the names and the cursor, then let it go on (so the list is smooth even when the models are slow). */
void monsterMenuVblank(void) {
    DRAWENV env;
    RECT unused; /* FAKE: unused stack slot */
    RECT *r;
    DVECTOR *o;
    s32 buf;
    s32 ret;
    u32 *ot;
    s32 i, j, k, n, x, y, t, u;
    DVECTOR *ob;
    s32 m;
    DR_AREA *q;
    DR_ENV *e;
    SPRT *a, *b;
    DR_AREA *c;
    DR_MODE *d;

    ret = BreakDraw();
    if (ret == -1) {
        return;
    }
    monsterPacketsSwap();
    ot = D_801F1804[D_801F1800];
    if (++D_800E64EC >= 0x28) {
        D_800E64EC = 0;
    }
    while (IsIdleGPU(1) == 1);
    if (D_800E579A) {
        PutDrawEnv(&D_80086FB4->draw);
        PutDispEnv(&D_80086FB4->disp);
        D_801F1BF4 = D_800E3A44;
        D_800E579A = 0;
        SetDispMask(D_801F1B5C);
    }
    while (IsIdleGPU(1) == 1);
    GetDrawEnv(&env);
    SetDrawEnv(&D_801F1A94[D_801F1800], &env);
    m = D_801F1800;
    q = &D_801F19F4[m];
    e = &D_801F1A94[m];
    r = &D_801F1A34[m];
    ob = D_801F1B2C;
    o = &ob[m];
    addPrim(ot, e);
    buf = 1 - D_801F1BF4;
    r->x = buf * 320;
    r->y = 0;
    r->w = 0x140;
    r->h = 0xE0;
    o->vx = buf * 320;
    o->vy = 0;
    SetDrawArea(q, r);
    SetDrawOffset(&D_801F1A54[D_801F1800], (u16 *)&D_801F1B2C[D_801F1800]);
    y = 100;
    if (D_801F1B40) {
        monsterDrawCursor(D_801F1018->x + D_801F1B48 * 96, D_801F1018->y + D_801F1B4C * 13 - 2, ot, D_801F1800, D_800E64EC >> 3);
    } else {
        s32 x2 = D_801F1B44 * 96 + 0x10;

        x2 = x2 - (D_801F1134[D_801F1824[D_801F1B44]] >> 1) + 0x22;
        monsterDrawCursor(x2, y - 2, ot, D_801F1800, D_800E64EC >> 3);
    }
    for (i = 0; i < 3; i++) {
        x = i * 96 + 0x16;
        a = monsterPacketAlloc(0xF0);
        b = monsterPacketAlloc(0xF0);
        if (D_801F1824[i] != 0xFF) {
            s32 nn;
            nn = D_801F1824[i] * 12;
            *(NameRow *)a = *(NameRow *)&D_801F1018->letters[D_801F1824[i] * 12];
            *(NameRow *)b = *(NameRow *)&D_801F1018->letters[D_801F1824[i] * 12];
            t = 0x2A - (D_801F1134[D_801F1824[i]] >> 1);
            u = t + 1;
            for (j = 0; j < 12; j++) {
                a->x0 = x + t;
                a->y0 = y;
                b->x0 = x + u;
                b->y0 = y + 1;
                if (D_801F1B44 == i) {
                    a->r0 = 0x80;
                    a->g0 = 0x50;
                    a->b0 = 0x28;
                }
                addPrimMasked(ot, a);
                a++;
                b->r0 = 0;
                b->g0 = 0;
                b->b0 = 0;
                addPrimMasked(ot, b);
                b++;
                {
                    u8 w = D_801F11C4[nn];
                    x += w;
                    nn++;
                }
            }
        }
    }
    c = monsterPacketAlloc(0xC);
    SetDrawArea(c, &D_801F1018->screen[buf]);
    addPrim(ot, c);
    a = monsterPacketAlloc(0x13B0);
    b = monsterPacketAlloc(0x13B0);
    *(NamePage *)a = *(NamePage *)&D_801F1018->letters[D_801F1B54 * 3 * 12];
    *(NamePage *)b = *(NamePage *)&D_801F1018->letters[D_801F1B54 * 3 * 12];
    for (k = 0; k < 21; k++) {
        for (i = 0; i < 12; i++) {
            a->y0 -= D_801F1B54 * 13 + D_801F1B50;
            if (D_801F1024[D_801F1B54 * 3 + k] & 0x8000) {
                a->r0 = 0x80;
                a->g0 = 0;
                a->b0 = 0;
            }
            if (D_801F1B40 && D_801F1B48 + D_801F1B4C * 3 == k) {
                a->r0 = 0x80;
                a->g0 = 0x50;
                a->b0 = 0x28;
            }
            addPrim(ot, a);
            a++;
        }
    }
    for (k = 0; k < 252; k++) {
        b->x0++;
        b->y0++;
        n = D_801F1B54;
        b->y0 -= D_801F1B50 + n * 13;
        b->r0 = 0;
        b->g0 = 0;
        b->b0 = 0;
        addPrim(ot, b);
        b++;
    }
    d = monsterPacketAlloc(0xC);
    *d = D_801F1018->mode0;
    addPrim(ot, d);
    c = monsterPacketAlloc(0xC);
    SetDrawArea(c, &D_801F1018->clip[buf]);
    addPrim(ot, c);
    a = monsterPacketAlloc(0xC);
    *(DR_MODE *)a = D_801F1018->mode1;
    addPrim(ot, a);
    {
        DR_TWIN *d = monsterPacketAlloc(0xC);
        *d = *(DR_TWIN *)((u32)&D_801F1964->twin + buf * sizeof(Background));
        addPrim(ot, d);
    }
    a = monsterPacketAlloc(0x14);
    *a = *(SPRT *)((u32)&D_801F1964->sprite + buf * sizeof(Background));
    addPrim(ot, a);
    d = monsterPacketAlloc(0xC);
    *d = D_801F1964[buf].mode;
    addPrim(ot, d);
    {
        s32 m = D_801F1800;

        addPrim(ot, &D_801F1A54[m]);
        addPrim(ot, &D_801F19F4[m]);
    }
    while (IsIdleGPU(1) == -1);
    ContinueDraw(ot, ret);
    if (PadChkVsync()) {
        controllersRead();
        fieldButtonsRead();
    }
    monsterMenuControl();
}

/* When its files are there: make the monster. */
void monsterModelArrived(void) {
    if (filesWait(1) == 0 && D_801F1B60 != 0) {
        filesWait(0);
        imagesLoad(D_801F1B94[D_801F1BC8], 1, D_801F1BC8 * 64 + 0x240, 0x100, 1, 0, D_801F1BC8 * 2 + 0xE8);
        DrawSync(0);
        memFree(D_801F1B94[D_801F1BC8]);
        actorFileToPointers(D_801F1B84[D_801F1BC8]);
        D_801F1B74[D_801F1BC8] = actorCreate(D_801F1B84[D_801F1BC8], 0);
        actorClearFlags(D_801F1B74[D_801F1BC8], ACTOR_SHADOW);
        actorSetTexture(D_801F1B74[D_801F1BC8], 1, 0, (s16)(D_801F1BC8 * 64 + 0x240), 0x100);
        actorSetClut(D_801F1B74[D_801F1BC8], 0, (s16)(D_801F1BC8 * 2 + 0xE8));
        actorMoveUvDown(D_801F1B74[D_801F1BC8]);
        actorSetMotionSpeed(D_801F1B74[D_801F1BC8], 0x80);
        actorStartMotion(D_801F1B74[D_801F1BC8], 1, 0);
        actorUpdateMotion(D_801F1B74[D_801F1BC8]);
        D_801F1B64[D_801F1BC8] = 1;
        D_801F1B68[D_801F1BC8] = 1;
        D_801F1B60 = 0;
    }
}

/* Is the file of a model small enough? Nothing calls it. */
s32 monsterModelFits(s32 arg0) {
    fileSetDirectory(0xE);
    return fileSize((arg0 * 3) + 0xC3) <= 0xFFFF;
}

/* Load the monster that was chosen. */
void monsterModelLoad(void) {
    s32 n;

    if (D_801F1B64[D_801F1BC8] != 0) {
        DrawSync(0);
        actorFree(D_801F1B74[D_801F1BC8]);
    }
    fileSetDirectory(0xE);
    D_801F1834[D_801F1BC8] = (u8)D_801F1024[D_801F1BC4];
    n = D_801F0C94[(u8)D_801F1024[D_801F1BC4]][0] * 3;
    D_801F1BA4[0].file = n + 2;
    D_801F1BA4[0].dst = D_801F1B94[D_801F1BC8] = memAlloc(fileSize(n + 2), 1, 2);
    D_801F1BA4[1].file = n + 3;
    D_801F1BA4[1].dst = D_801F1B84[D_801F1BC8];
    D_801F1BA4[2].file = 0;
    D_801F1BA4[2].dst = 0;
    fileListLoad(D_801F1BA4, 0);
    D_801F1B60 = 1;
    fileSetDirectory(5);
}

/* Load the first one that is not the one that was chosen. */
void monsterModelLoadChanged(void) {
    s32 i;

    monsterModelArrived();
    if (filesWait(1) == 0 && D_801F1B60 != 1) {
        for (i = 0; i < 3; i++) {
            s32 v = D_801F1824[i];

            if (v != D_801F182C[i] && v != 0xFF) {
                filesWait(0);
                D_801F1B68[i] = 0;
                D_801F1BC4 = D_801F182C[i] = v;
                D_801F1BC8 = i;
                monsterModelLoad();
                break;
            }
        }
    }
}

/* Draw the three monsters. */
void monsterModelsDraw(void) {
    SVECTOR r;
    MATRIX m;
    VECTOR t, sc;
    SVECTOR s, a, b, c;
    s32 i, z;

    D_801F1010 += 0x10;
    RotMatrix_gte(&r, &D_801F1BD4);
    m.t[0] = m.t[1] = m.t[2] = 0;
    sc.vx = 0x1000;
    sc.vy = 0x1000;
    sc.vz = 0x1000;
    r.vx = 0x1000;
    r.vy = ((func_80025044(D_801F1010) << 7) >> 12) + 0x1000;
    r.vz = 0x1000;
    func_80026784(0xA0, 0x70);
    a.vx = 0;
    a.vy = 0;
    a.vz = 0;
    b.vx = 0;
    b.vy = 0;
    b.vz = -0x1000;
    c.vx = 0;
    c.vy = 0x1000;
    c.vz = 0;
    cameraLookAt(&D_801F1BD4, &b, &a, &c);
    D_800A1274 = &D_801F1BD4;
    func_800267A4(0x100);
    SetRotMatrix(&D_801F1BD4);
    SetTransMatrix(&D_801F1BD4);
    D_1F800010 = 4;
    for (i = 0; i < 3; i++) {
        if (D_801F1B68[i] == 1) {
            RotMatrix_gte(&r, &m);
            sc.vx = D_801F0C94[0][(D_801F1834[i] * 2) | 1];
            sc.vy = D_801F0C94[0][(D_801F1834[i] * 2) | 1];
            sc.vz = D_801F0C94[0][(D_801F1834[i] * 2) | 1];
            D_801F1004 = 0;
            ScaleMatrix(&m, &sc);
            func_80026784(i * 0x60 + 0x40, 0x70);
            actorSetMotionSpeed(D_801F1B74[i], (z = D_1F800010, z << 5));
            s.vx = 0;
            s.vy = 0;
            s.vz = 0;
            t.vx = 0;
            t.vy = 0;
            t.vz = 0;
            actorSetPos(D_801F1B74[i], &t);
            actorSetRot(D_801F1B74[i], &s);
            D_800A1258 = &m;
            scriptRun(D_801F1B74[i]);
            actorUpdateMotion(D_801F1B74[i]);
            actorBoneMatrices(D_801F1B74[i]);
            actorWorldMatrices(D_801F1B74[i]);
            gte_SetRotMatrix(D_800A1274);
            gte_SetTransMatrix(D_800A1274);
            actorSetDraw(D_801F1B74[i], actorDrawNormal);
            actorDraw(D_801F1B74[i], &D_80086FB4->ot[2]);
        }
    }
    func_80026784(0xA0, 0x78);
}

#define SetSpad(addr) __asm__ volatile("addu $8, %0, $0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\taddu $29, $8, $0" : : "r"(addr) : "$8", "memory")
#define ResetSpad() __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory")
/* The screen: set up, run it until three monsters are chosen and loaded, clean up. */
void monsterMenuRun(void) {
    RECT r;
    s32 x, y, i, t;

    DrawSync(0);
    VSync(0);
    SetDispMask(0);
    packetBuffersFree();
    packetBuffersMake(0x14000, 0);
    D_801F1014 = 0;
    D_801F1B5C = 0;
    screenBuffersInit();
    D_801F1B58 = 0;
    D_801F1B60 = 0;
    x = D_800E39E4[0];
    y = D_800E39E4[1];
    D_800E3A50.flags[0] |= 1;
    D_800E3A50.flags[0] &= ~2;
    D_800E39E4[0] = 0;
    D_800E39E4[1] = 0;
    D_801F1BF4 = D_800E3A44;
    for (i = 0; i < 3; i++) {
        D_801F1834[i] = 0;
        D_801F1B64[i] = 0;
        D_801F1B68[i] = 0;
        D_801F1B84[i] = memAlloc(0x12000, 0, 2);
    }
    t = VSync(-1);
    monsterNamesMake();
    monsterMenuReset();
    DrawSync(0);
    VSync(0);
    vblankCallAdd(D_801F1008);
    D_800E3A12 = 1;
    allocVertexBuffer(0x1000, 0);
    do {
        fieldFrameBegin();
        fieldResetCheck();
        addPrim(&D_80086FB4->ot[0xFFE], &D_801F18D4[D_800E3A44].twin);
        addPrim(&D_80086FB4->ot[0xFFF], &D_801F18D4[D_800E3A44].sprite);
        addPrim(&D_80086FB4->ot[0xFFF], &D_801F18D4[D_800E3A44].mode);
        SetSpad(0x1F8003FC);
        monsterModelsDraw();
        bgDraw(D_80086FB4->ot);
        ResetSpad();
        DrawSync(0);
        while (VSync(-1) < t + 1) {
        }
        D_800E579A = 1;
        VSync(0);
        D_801F1B5C = 1;
        t = VSync(-1);
        ClearImage(&D_80086FB4->draw.clip, 0, 0, 0);
        DrawOTag(&D_80086FB4->ot[0xFFF]);
        DrawOTag(&D_80086FB4->ot2[7]);
        monsterModelLoadChanged();
    } while (D_801F1B58 != 1 || D_801F1B60 != 0 || D_801F1B68[0] != 1 || D_801F1B68[1] != 1 || D_801F1B68[2] != 1);
    D_800E579A = 1;
    D_801F1B5C = 0;
    DrawSync(0);
    VSync(0);
    freeVertexBuffer();
    D_800E3A12 = 0;
    vblankCallRemove(D_801F1008);
    VSync(0);
    DrawSync(0);
    r.x = 0;
    r.y = 0;
    r.w = 0x280;
    r.h = 0xE0;
    ClearImage(&r, 0, 0, 0);
    memFree(D_801F17F4[0]);
    memFree(D_801F17F4[1]);
    memFree(D_801F1018);
    for (i = 0; i < 3; i++) {
        if (D_801F1B64[i] != 0) {
            actorFree(D_801F1B74[i]);
        }
        memFree(D_801F1B84[i]);
    }
    D_800E39E4[0] = x;
    D_8006B3E8 = 0;
    D_8006B3E4 = 0x14;
    D_800E39E4[1] = y;
    D_800E3A50.flags[0] &= ~1;
    D_800E3A50.flags[0] |= 2;
    drawAndVblankWait();
    packetBuffersFree();
    packetBuffersMake(0x1C000, 0);
}
