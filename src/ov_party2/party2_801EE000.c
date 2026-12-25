#include "field.h"

/* The picture behind the party screen: texture page, sprite. */
typedef struct {
    DR_MODE mode;
    SPRT sprite;
    RECT tw;
    u8 pad28[0x1C];
} Background;
typedef struct { s32 w[0x2200]; } ModelData;

extern u8 D_800719AF;             /* D_8006EBC8.b2DE4[3] */
extern s32 D_801F2078;            /* character under the cursor, 0xFF: none */
extern s32 D_801F207C;            /* scroll position in pixels */
extern s16 D_801F2080[];          /* layout of the sprites, 11 values each */
extern s16 D_801F211C[];          /* layout of the name quads */
extern u8 D_801F2160[];           /* colour of each element */
extern FileLoad D_801F2178[];
extern void *D_801F22E8[];        /* loaded portraits */
extern POLY_FT4 *D_801F2398[2];   /* portraits in the list */
extern POLY_FT4 *D_801F23A0[2];   /* portraits of the party */
extern POLY_FT4 D_801F23A8[][2][3];
extern SPRT D_801F2B28[2][7];
extern POLY_FT4 D_801F2C48[2][3][6]; /* letters of the name, drawn three times */
extern LINE_F3 D_801F31E8[][2][2];   /* cursor frames */
extern POLY_FT4 D_801F32A8[2];
extern POLY_FT4 D_801F32F8[2];
extern TILE D_801F3348[2];        /* fade */
extern DR_MODE D_801F3368[2];
extern Window D_801F3388[];
extern u8 D_801F4C28[][0x60];     /* images of the letters */
extern Background D_801F4EC8[2] asm("D_801F4ED4-12");
extern s32 D_801F4F50;            /* 1: choosing, -1: leave */
extern u8 D_801F4F58[0x2C];       /* characters in the list, 0xFF: none */
extern s32 D_801F4F84;            /* how many */
extern DR_AREA D_801F4F88[2];
extern DR_AREA D_801F4FA8[2];
extern RECT D_801F4FC8[2];
extern RECT D_801F4FD8[2];
extern s32 D_801F4FE8;            /* party slot */
extern s32 D_801F4FEC;            /* cursor column */
extern s32 D_801F4FF0;            /* cursor row on the screen */
extern s32 D_801F4FF4;            /* first row on the screen */
extern s32 D_801F4FF8;            /* scrolling: 1 down, 2 up */
extern s32 D_801F4FFC;            /* frames of scrolling left */
extern s32 D_801F5008[];          /* width of each letter */

void standInPortraitLoad(void *image, s32 x, s32 y, s32 clutX, s32 clutY);
void standInDrawNumber(s32 num, s32 type, s32 x, s32 y, u32 *ot);
void standInNameMake(s32 a);
void standInSpritesMake(void);
void standInDrawCursor(s32 a0, u32 *ot, s32 x, s32 y);
void standInPicturesLoad(void);
s32 standInIsChosen(s32 arg0);
s32 standInListPlace(s32 arg0);
void standInListRun(u32 *ot);
void standInDrawWindow(u32 *ot, s32 who);
void standInWindowMake(s32 who, s32 x, s32 y, s32 w, s32 h);

/* Is this character one that has to stay in the party? */
s32 standInHasToStay(s32 arg0) {
    s32 mask;

    if (!(D_8006EBC8.w3794[arg0 >> 5] & (mask = 1 << (arg0 & 0x1F)))) {
        return 0;
    }
    return -1;
}

/* Has this character left? */
s32 standInIsGone(s32 arg0) {
    s32 mask;

    if (!(D_8006EBC8.gone[arg0 >> 5] & (mask = 1 << (arg0 & 0x1F)))) {
        return 0;
    }
    return -1;
}

/* Put a portrait and its colors into the VRAM. */
void standInPortraitLoad(void *image, s32 x, s32 y, s32 clutX, s32 clutY) {
    u16 *clut;

    vramLoad(x, y, 0x20, 0x40, (u8 *)image + 0x220);
    clut = (u16 *)((u8 *)image + 0x14);
    clutClearStp(clut, 0x100);
    vramLoad(clutX, clutY, 0x100, 1, clut);
}

/* Draw a level (types 0-1: three large digits) or a small two-digit number, blanking leading zeros. */
void standInDrawNumber(s32 num, s32 type, s32 x, s32 y, u32 *ot) {
    u8 d[8];
    s32 i;
    POLY_FT4 *p;

    numberToDigits(num, d);
    for (i = 0; i < 5; i++) {
        if (d[i] != 0) {
            break;
        }
        d[i] = 10;
    }
    if (type < 2) {
        for (i = 0; i < 3; i++) {
            p = &D_801F23A8[type][D_800E3A44][i];
            func_80011574(p);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->x0 = x + i * 16;
            p->y0 = y;
            p->x1 = x + i * 16 + 16;
            p->y1 = y;
            p->x2 = x + i * 16;
            p->y2 = y + 12;
            p->x3 = x + i * 16 + 16;
            p->y3 = y + 12;
            p->u0 = d[i + 3] * 16;
            p->v0 = 0x94;
            p->u1 = d[i + 3] * 16 + 16;
            p->v1 = 0x94;
            p->u2 = d[i + 3] * 16;
            p->v2 = 0xA0;
            p->u3 = d[i + 3] * 16 + 16;
            p->v3 = 0xA0;
            p->clut = GetClut(0x3C0, 0xF2);
            p->tpage = GetTPage(0, 0, 0x3C0, 0);
            addPrim(ot, p);
        }
    } else {
        for (i = 0; i < 2; i++) {
            p = &D_801F23A8[type][D_800E3A44][i];
            func_80011574(p);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->x0 = x + i * 14;
            p->y0 = y;
            p->x1 = x + i * 14 + 14;
            p->y1 = y;
            p->x2 = x + i * 14;
            p->y2 = y + 12;
            p->x3 = x + i * 14 + 14;
            p->y3 = y + 12;
            p->u0 = d[i + 4] * 14;
            p->v0 = 0xA2;
            p->u1 = d[i + 4] * 14 + 14;
            p->v1 = 0xA2;
            p->u2 = d[i + 4] * 14;
            p->v2 = 0xAE;
            p->u3 = d[i + 4] * 14 + 14;
            p->v3 = 0xAE;
            p->clut = GetClut(0x3C0, 0xF2);
            p->tpage = GetTPage(0, 0, 0x3C0, 0);
            addPrim(ot, p);
        }
    }
}

/* Make the picture of the name of a character, 6 letters; 0x2C and up: empty. */
void standInNameMake(s32 a) {
    RECT r;
    s32 i;
    s32 j;
    u8 *s;

    i = 0;
    if (a < 0x2C) {
        if (D_8006EBC8.chars[a].portrait == 0x31) {
            s = fieldTextGet(1, 0x31);
        } else {
            s = fieldTextGet(1, a);
        }
        for (i = 0; i < 6; i++) {
            Glyph *g;
            s32 t;
            if (*s < 0x20) {
                break;
            }
            D_801F5008[i] = D_80072580[*s - 0x20];
            t = *s++ - 0x20;
            g = &D_8007E6D0[t];
            for (j = 0; j < 0x60; j++) {
                D_801F4C28[i][j] = 0;
            }
            glyphToPicture(D_801F4C28[i], g, 0);
            r.x = i * 3 + 0x3C0;
            r.y = 0xF3;
            r.w = 4;
            r.h = 12;
            LoadImage(&r, D_801F4C28[i]);
        }
    }
    for (; i < 6; i++) {
        D_801F5008[i] = 0;
        for (j = 0; j < 0x60; j++) {
            D_801F4C28[i][j] = 0;
        }
        r.x = i * 3 + 0x3C0;
        r.y = 0xF3;
        r.w = 4;
        r.h = 12;
        LoadImage(&r, D_801F4C28[i]);
    }
}

/* Build the double-buffered sprites and quads of the party screen from their layout tables. */
void standInSpritesMake(void) {
    s32 i, n;
    SPRT *s;
    Background *w;
    RECT *r, *r2;

    for (i = 0; i < 7; i++) {
        SPRT *p = &D_801F2B28[0][i];
        SPRT *q = &D_801F2B28[1][i];

        func_80011614(p);
        p->x0 = D_801F2080[i * 11];
        p->y0 = D_801F2080[i * 11 + 1];
        p->w = D_801F2080[i * 11 + 2];
        p->h = D_801F2080[i * 11 + 3];
        p->u0 = D_801F2080[i * 11 + 4];
        p->v0 = D_801F2080[i * 11 + 5];
        p->r0 = D_801F2080[i * 11 + 10];
        p->g0 = D_801F2080[i * 11 + 10];
        p->b0 = D_801F2080[i * 11 + 10];
        p->clut = GetClut(D_801F2080[i * 11 + 8], D_801F2080[i * 11 + 9]);
        *q = *p;
    }
    for (i = 0; i < 18; i++) {
        POLY_FT4 *p = &D_801F2C48[0][0][i];
        POLY_FT4 *q = &D_801F2C48[1][0][i];

        func_80011574(p);
        p->x0 = D_801F211C[0];
        p->y0 = D_801F211C[1];
        p->x1 = D_801F211C[0] + D_801F211C[2];
        p->y1 = D_801F211C[1];
        p->x2 = D_801F211C[0];
        p->y2 = D_801F211C[1] + D_801F211C[3];
        p->x3 = D_801F211C[0] + D_801F211C[2];
        p->y3 = D_801F211C[1] + D_801F211C[3];
        p->u0 = D_801F211C[4];
        p->v0 = D_801F211C[5];
        p->u1 = D_801F211C[4] + D_801F211C[6];
        p->v1 = D_801F211C[5];
        p->u2 = D_801F211C[4];
        p->v2 = D_801F211C[5] + D_801F211C[7];
        p->u3 = D_801F211C[4] + D_801F211C[6];
        p->v3 = D_801F211C[5] + D_801F211C[7];
        p->r0 = D_801F211C[10];
        p->g0 = D_801F211C[10];
        p->b0 = D_801F211C[10];
        p->clut = GetClut(D_801F211C[8], D_801F211C[9]);
        p->tpage = GetTPage(0, 0, 0x3C0, 0);
        *q = *p;
    }
    s = &D_801F4EC8[0].sprite;
    func_80011614(s);
    /* FAKE: w is the first entry, the start of the struct that holds s, written as -(12 - s) so that gcc does not fold later addresses into s */
    n = 12 - (s32)s;
    w = (Background *)-n;
    s->r0 = 0x80;
    s->g0 = 0x80;
    s->b0 = 0x80;
    w->sprite.v0 = 0;
    w->sprite.u0 = 0;
    w->sprite.x0 = 0;
    w->sprite.y0 = 0;
    w->sprite.w = 0x280;
    w->sprite.h = 0xDC;
    w->sprite.clut = GetClut(0x280, 0xFF);
    w[1].sprite = D_801F4EC8[0].sprite;
    r = (RECT *)(s + 1); /* &w->tw */
    w->tw.x = 0;
    r->y = 0;
    r->w = 0x40;
    r->h = 0x20;
    SetDrawMode(&w->mode, 0, 0, GetTPage(0, 0, 0x280, 0), r);
    r2 = (RECT *)((u8 *)s + 88); /* &w[1].tw */
    w[1].tw.x = 0;
    r2->y = 0;
    r2->w = 0x40;
    r2->h = 0x20;
    /* w[1].mode */
    SetDrawMode((DR_MODE *)((u8 *)s + 56), 0, 0, GetTPage(0, 0, 0x280, 0), r2);
}

/* Draw the frame around a portrait: light at the top and left, dark at the bottom and right. */
void standInDrawCursor(s32 a0, u32 *ot, s32 x, s32 y) {
    s32 x0 = x - 3;
    s32 y0 = y - 2;

    SetLineF3(D_801F31E8[a0][0] + D_800E3A44);
    SetLineF3(D_801F31E8[a0][1] + D_800E3A44);
    (D_801F31E8[a0][0] + D_800E3A44)->r0 = 0x40;
    (D_801F31E8[a0][0] + D_800E3A44)->g0 = 0x40;
    (D_801F31E8[a0][0] + D_800E3A44)->b0 = 0x40;
    (D_801F31E8[a0][1] + D_800E3A44)->r0 = 0xFF;
    (D_801F31E8[a0][1] + D_800E3A44)->g0 = 0xFF;
    (D_801F31E8[a0][1] + D_800E3A44)->b0 = 0xFF;
    D_801F31E8[a0][0][D_800E3A44].x0 = x + 0x41;
    (D_801F31E8[a0][0] + D_800E3A44)->y0 = y0;
    (D_801F31E8[a0][0] + D_800E3A44)->x1 = x + 0x41;
    (D_801F31E8[a0][0] + D_800E3A44)->y1 = y + 0x20;
    (D_801F31E8[a0][0] + D_800E3A44)->x2 = x0;
    (D_801F31E8[a0][0] + D_800E3A44)->y2 = y + 0x20;
    D_801F31E8[a0][1][D_800E3A44].x0 = x + 0x41;
    D_801F31E8[a0][1][D_800E3A44].y0 = y0;
    D_801F31E8[a0][1][D_800E3A44].x1 = x0;
    D_801F31E8[a0][1][D_800E3A44].y1 = y0;
    D_801F31E8[a0][1][D_800E3A44].x2 = x0;
    D_801F31E8[a0][1][D_800E3A44].y2 = y + 0x20;
    addPrim(ot, D_801F31E8[a0][0] + D_800E3A44);
    addPrim(ot, D_801F31E8[a0][1] + D_800E3A44);
}

/* Load the portraits of every recruited character plus the three screen images, and set up their quads. */
void standInPicturesLoad(void) {
    u8 ids[0x2C];
    s32 i, n, j;
    void *a, *b, *c;

    fadeCopyBegin();
    for (n = 0; n < 0x2C; n++) {
        ids[n] = 0xFF;
        D_801F4F58[n] = 0xFF;
    }
    n = 0;
    for (i = 0; i < 0x2C; i++) {
        s32 m;

        if ((D_8006EBC8.recruited[i >> 5] & (m = 1 << (i & 0x1F))) && !(D_8006EBC8.gone[i >> 5] & m)) {
            D_801F4F58[n] = i;
            ids[n] = D_8006EBC8.chars[i].portrait;
            if (ids[n] == 0xFF) {
                ids[n] = 0;
            }
            n++;
        }
    }
    D_801F4F84 = n;
    fileSetDirectory(5);
    memFree(memAlloc(fileSize(0x736) * 44, 1, 2));
    for (i = 0; i < D_801F4F84; i++) {
        D_801F2178[i].file = D_800E157C[ids[i]][0] + 0x736;
        D_801F2178[i].dst = D_801F22E8[i] = memAlloc(fileSize(D_800E157C[ids[i]][0] + 0x736), 1, 2);
    }
    D_801F2178[i].file = 0;
    D_801F2178[i].dst = 0;
    fileListLoad(D_801F2178, 0);
    while (filesLoading()) {
        fadeCopyStep();
    }
    filesWait(0);
    for (i = 0; i < D_801F4F84; i++) {
        standInPortraitLoad(D_801F22E8[i], (i >> 2) * 32 + 0x280, (i & 3) * 64 + 0x100, 0x280, i + 0x80);
        DrawSync(0);
        memFree(D_801F22E8[i]);
    }
    D_801F2398[0] = memAlloc(0x6E0, 0, 2);
    D_801F2398[1] = memAlloc(0x6E0, 0, 2);
    D_801F23A0[0] = memAlloc(0x78, 0, 2);
    D_801F23A0[1] = memAlloc(0x78, 0, 2);
    for (i = 0; i < D_801F4F84; i++) {
        POLY_FT4 *p = &D_801F2398[0][i];
        POLY_FT4 *q = &D_801F2398[1][i];

        func_80011574(p);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->x0 = (i & 3) * 64;
        p->y0 = (i >> 2) * 32;
        p->x1 = (i & 3) * 64 + 0x40;
        p->y1 = (i >> 2) * 32;
        p->x2 = (i & 3) * 64;
        p->y2 = (i >> 2) * 32 + 0x20;
        p->x3 = (i & 3) * 64 + 0x40;
        p->y3 = (i >> 2) * 32 + 0x20;
        p->u0 = ((i >> 2) * 64) & 0x7F;
        p->v0 = (i & 3) * 64;
        p->u1 = (((i >> 2) * 64) & 0x7F) + 0x3F;
        p->v1 = (i & 3) * 64;
        p->u2 = ((i >> 2) * 64) & 0x7F;
        p->v2 = (i & 3) * 64 + 0x3F;
        p->u3 = (((i >> 2) * 64) & 0x7F) + 0x3F;
        p->v3 = (i & 3) * 64 + 0x3F;
        p->clut = GetClut(0x280, i + 0x80);
        p->tpage = GetTPage(1, 0, (i >> 2) * 32 + 0x280, (i & 3) * 64 + 0x100);
        *q = *p;
    }
    D_801F2178[0].file = 0x716;
    D_801F2178[0].dst = a = memAlloc(fileSize(0x716), 1, 2);
    D_801F2178[1].file = 0x717;
    D_801F2178[1].dst = b = memAlloc(fileSize(0x717), 1, 2);
    D_801F2178[2].file = 0x718;
    D_801F2178[2].dst = c = memAlloc(fileSize(0x718), 1, 2);
    D_801F2178[3].file = 0;
    D_801F2178[3].dst = 0;
    fileListLoad(D_801F2178, 0);
    while (filesLoading()) {
        fadeCopyStep();
    }
    imageClutLoad(a, 0x3C0, 0, 0x3C0, 0xF2);
    imageClutLoad(b, 0x280, 0, 0x280, 0xFF);
    imageClutLoad(c, 0x380, 0, 0x280, 0x7F);
    memFree(a);
    memFree(b);
    memFree(c);
    while (fadeCopyStep() == -1) {
    }
    fadeCopyStep();
    drawAndVblankWait();
    SetDispMask(0);
    vramClear(0, 0, 0x280, 0xE0);
    vramClear(0, 0x100, 0x280, 0xE0);
    fadeCopyFree();
}

/* Is it this character? */
s32 standInIsChosen(s32 arg0) {
    s32 i;

    for (i = 3; i < 4; i++) {
        if (D_8006EBC8.b2DE4[i] == arg0) {
            return -1;
        }
    }
    return 0;
}

/* Its place in the list of characters. */
s32 standInListPlace(s32 arg0) {
    s32 i;

    for (i = 0; i < D_801F4F84; i++) {
        if (D_801F4F58[i] == arg0) {
            return i;
        }
    }
    return 0;
}

/* The buttons and the portraits: Serge on the left, who fights in his place on the right. */
void standInListRun(u32 *ot) {
    s32 i, n, k;
    RECT r;

    if (D_800E4120 == 0) {
        return;
    }
    if (D_801F4F50 != 0) {
        if (D_801F4FF8 == 0) {
            if (D_800E5758 & 0x2000) {
                menuSoundPlay(1);
                if (D_801F4FEC == 3) {
                    D_801F4FEC = 0;
                } else {
                    D_801F4FEC++;
                }
            }
            if (D_800E5758 & 0x8000) {
                menuSoundPlay(1);
                if (D_801F4FEC == 0) {
                    D_801F4FEC = 3;
                } else {
                    D_801F4FEC--;
                }
            }
            if (D_800E5758 & 0x1000) {
                menuSoundPlay(1);
                if (D_801F4FF0 != 0) {
                    D_801F4FF0--;
                } else if (D_801F4FF4 != 0) {
                    D_801F4FF4--;
                    D_801F4FF8 = 2;
                    D_801F4FFC = 0x11;
                }
            }
            if (D_800E5758 & 0x4000) {
                menuSoundPlay(1);
                if (D_801F4FF0 != 4) {
                    D_801F4FF0++;
                } else if (D_801F4FF4 != 6) {
                    D_801F4FF4++;
                    D_801F4FF8 = 1;
                    D_801F4FFC = 0x11;
                }
            }
            D_801F2078 = D_801F4F58[D_801F4FF0 * 4 + D_801F4FEC + D_801F4FF4 * 4];
            if (D_800E5758 & 0x20) {
                if (D_801F2078 != 0xFF) {
                    if (standInIsChosen(D_801F2078) == 0) {
                        menuSoundPlay(8);
                        D_800719AF = D_801F2078;
                    } else if (D_801F2078 == D_800719AF) {
                        menuSoundPlay(0x18);
                    }
                } else {
                    menuSoundPlay(0x18);
                }
            }
            if (D_800E5758 & 0x40) {
                menuSoundPlay(6);
                D_801F4F50 = -1;
            }
        } else {
            if (D_801F4FF8 == 1) {
                if (D_801F4FFC != 0) {
                    D_801F207C -= 2;
                } else {
                    D_801F4FF8 = 0;
                }
            } else {
                if (D_801F4FFC != 0) {
                    D_801F207C += 2;
                } else {
                    D_801F4FF8 = 0;
                }
            }
            D_801F4FFC--;
        }
    }
    addPrim(ot, &D_801F4FA8[D_800E3A44]);
    if (D_801F4F50 == 1) {
        n = D_801F4FF0 * 4 + D_801F4FEC + D_801F4FF4 * 4;
        k = D_801F4F58[n];
        if (k != 0xFF) {
            if (D_801F4FF8 == 0) {
                standInNameMake(k);
            }
            if (standInIsChosen(k) == 0 || D_800719AF == k) {
                D_801F32F8[D_800E3A44] = D_801F2398[D_800E3A44][n];
                {
                    POLY_FT4 *q = D_801F32F8;

                    setXYWH(&q[D_800E3A44], (n & 3) * 68 + 0x14A, (n >> 2) * 34 + D_801F207C + 0x1B, 0x40, 0x20);
                    setRGB0(&q[D_800E3A44], 0x80, 0x80, 0x80);
                    addPrim(ot, &q[D_800E3A44]);
                }
            }
        }
        standInDrawCursor(1, ot, (n & 3) * 68 + 0x14C, (n >> 2) * 34 + D_801F207C + 0x1C);
    } else {
        standInNameMake(D_800719AF);
    }
    for (i = 0; i < D_801F4F84; i++) {
        setXYWH(&D_801F2398[D_800E3A44][i], (i & 3) * 68 + 0x14C, (i >> 2) * 34 + D_801F207C + 0x1C, 0x40, 0x20);
        if (i == D_801F4FF0 * 4 + D_801F4FEC + D_801F4FF4 * 4 && D_801F4F50 == 1) {
            setRGB0(&D_801F2398[D_800E3A44][i], 0x40, 0, 0);
        } else {
            setRGB0(&D_801F2398[D_800E3A44][i], 0x40, 0x40, 0x40);
        }
        if (i >> 2 >= D_801F4FF4 - 1 && i >> 2 <= D_801F4FF4 + 5) {
            addPrim(ot, &D_801F2398[D_800E3A44][i]);
        }
    }
    addPrim(ot, &D_801F4F88[D_800E3A44]);
    func_800267A4(D_8006B230);
    if (D_8006EBC8.b2DE4[3] != 0xFF) {
        POLY_FT4 *p = D_801F32A8;
        POLY_FT4 *q = &p[D_800E3A44];

        *q = D_801F2398[D_800E3A44][standInListPlace(D_8006EBC8.b2DE4[3])];
        {
            POLY_FT4 *q = D_801F32A8;

            setXYWH(&q[D_800E3A44], D_801F4FE8 * 68 + 0x3E, 0xA4, 0x40, 0x20);
            setRGB0(&q[D_800E3A44], 0x80, 0x80, 0x80);
            addPrim(ot, &q[D_800E3A44]);
        }
    }
    standInDrawCursor(0, ot, D_801F4FE8 * 68 + 0x40, 0xA5);
    *D_801F23A0[D_800E3A44] = *D_801F2398[D_800E3A44];
    setRGB0(D_801F23A0[D_800E3A44], 0x80, 0x80, 0x80);
    setXYWH(D_801F23A0[D_800E3A44], 0x40, 0xA5, 0x40, 0x20);
    addPrim(ot, D_801F23A0[D_800E3A44]);
    if (D_8006EBC8.b2DE4[3] != 0xFF) {
        POLY_FT4 *p = D_801F23A0[D_800E3A44];

        p[2] = D_801F2398[D_800E3A44][standInListPlace(D_8006EBC8.b2DE4[3])];
        setRGB0(&D_801F23A0[D_800E3A44][2], 0, 0, 0);
        setXYWH(&D_801F23A0[D_800E3A44][2], 0xC8, 0xA5, 0x40, 0x20);
        addPrim(ot, &D_801F23A0[D_800E3A44][2]);
    }
}

/* Draw one of the windows. */
void standInDrawWindow(u32 *ot, s32 who) {
    SVECTOR rot;
    VECTOR sc;
    MATRIX m;
    s32 p, flag;
    s32 i;

    func_80026784(0x140, 0x78);
    func_800267A4(0x80);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix_gte(&rot, &m);
    m.t[0] = D_801F3388[who].x - 0x140;
    m.t[1] = D_801F3388[who].y - 0x78;
    m.t[2] = 0x80;
    sc.vx = 0x2000;
    sc.vy = 0x1000;
    sc.vz = 0x1000;
    ScaleMatrix(&m, &sc);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    addPrim(ot, &D_801F3388[who].twinEnd[D_800E3A44]);
    for (i = 0; i < 10; i++) {
        RotTransPers4(&D_801F3388[who].v[i][0], &D_801F3388[who].v[i][1], &D_801F3388[who].v[i][2], &D_801F3388[who].v[i][3],
                        (s32 *)&D_801F3388[who].quad[D_800E3A44][i].x0, (s32 *)&D_801F3388[who].quad[D_800E3A44][i].x1,
                        (s32 *)&D_801F3388[who].quad[D_800E3A44][i].x2, (s32 *)&D_801F3388[who].quad[D_800E3A44][i].x3, &p, &flag);
        addPrim(ot, &D_801F3388[who].quad[D_800E3A44][i]);
        addPrim(ot, &D_801F3388[who].twin[D_800E3A44][i]);
    }
}

/* Build the ten pieces (corners, edges, middle, fill) of a party window of the given size. */
void standInWindowMake(s32 who, s32 x, s32 y, s32 w, s32 h) {
    s32 q, q2;
    s32 i, px, py, du, dv, dw, dh;

    D_801F3388[who].x = x;
    D_801F3388[who].y = y;
    D_801F3388[who].w = w;
    D_801F3388[who].h = h;
    for (i = 0; i < 10; i++) {
        (D_801F3388[who].tw[0] + i)->x = D_800E1DC4[i * 7];
        (D_801F3388[who].tw[0] + i)->y = D_800E1DC4[i * 7 + 1];
        (D_801F3388[who].tw[0] + i)->w = D_800E1DC4[i * 7 + 2];
        (D_801F3388[who].tw[0] + i)->h = D_800E1DC4[i * 7 + 3];
        func_80011574(D_801F3388[who].quad[0] + i);
        du = 0;
        dh = 0;
        dw = 0;
        (D_801F3388[who].quad[0] + i)->r0 = 0x80;
        (D_801F3388[who].quad[0] + i)->g0 = 0x80;
        (D_801F3388[who].quad[0] + i)->b0 = 0x80;
        D_801F3388[who].quad[0][i].clut = GetClut(0x280, 0x7F);
        D_801F3388[who].quad[0][i].tpage = GetTPage(1, 1, 0x380, 0);
        px = 0;
        py = -4;
        dv = 0;
        switch (D_800E1DC4[i * 7 + 6]) {
        case 0:
            (D_801F3388[who].tw[0] + i)->x = 0;
            (D_801F3388[who].tw[0] + i)->y = 0;
            (D_801F3388[who].tw[0] + i)->w = 0xFF;
            (D_801F3388[who].tw[0] + i)->h = 0xFF;
            break;
        case 1:
            du--;
            px = w;
            (D_801F3388[who].tw[0] + i)->x = 0;
            (D_801F3388[who].tw[0] + i)->y = 0;
            (D_801F3388[who].tw[0] + i)->w = 0xFF;
            (D_801F3388[who].tw[0] + i)->h = 0xFF;
            break;
        case 2:
            py = h + 4;
            (D_801F3388[who].tw[0] + i)->x = 0;
            (D_801F3388[who].tw[0] + i)->y = 0;
            (D_801F3388[who].tw[0] + i)->w = 0xFF;
            (D_801F3388[who].tw[0] + i)->h = 0xFF;
            break;
        case 3:
            du--;
            px = w;
            py = h + 4;
            (D_801F3388[who].tw[0] + i)->x = 0;
            (D_801F3388[who].tw[0] + i)->y = 0;
            (D_801F3388[who].tw[0] + i)->w = 0xFF;
            (D_801F3388[who].tw[0] + i)->h = 0xFF;
            break;
        case 4:
            px += 0x10;
            dw = w - D_800E1DC4[i * 7 + 2] - 0x20;
            break;
        case 5:
            px += 0x10;
            py = h + 4;
            dw = w - D_800E1DC4[i * 7 + 2] - 0x20;
            break;
        case 6:
            py += 0x10;
            dh = h - D_800E1DC4[i * 7 + 3] - 0x18;
            break;
        case 7:
            py += 0x10;
            du--;
            px = w;
            dh = h - D_800E1DC4[i * 7 + 3] - 0x18;
            break;
        case 8:
            px -= 4;
            py -= 4;
            dw = (w + 8) / 2 - D_800E1DC4[i * 7 + 2];
            dh = h - D_800E1DC4[i * 7 + 3] + 0x10;
            break;
        case 9:
            py -= 4;
            px = (w + 8) / 2 - 4;
            du = (w + 8) / 2;
            dw = du - D_800E1DC4[i * 7 + 2];
            dh = h - D_800E1DC4[i * 7 + 3] + 0x10;
            break;
        default:
            px = 0;
            py = 0;
            break;
        }
        rectCorners(D_801F3388[who].v[i], px + (D_800E1DC4[i * 7] - D_800E1DC4[i * 7 + 4]) - w / 2, py + (D_800E1DC4[i * 7 + 1] - D_800E1DC4[i * 7 + 5]) - h / 2, D_800E1DC4[i * 7 + 2] + dw, D_800E1DC4[i * 7 + 3] + dh);
        (D_801F3388[who].quad[0] + i)->u0 = D_800E1DC4[i * 7] + du;
        (D_801F3388[who].quad[0] + i)->v0 = D_800E1DC4[i * 7 + 1] + dv;
        (D_801F3388[who].quad[0] + i)->u1 = D_800E1DC4[i * 7] + D_800E1DC4[i * 7 + 2] + dw + du;
        (D_801F3388[who].quad[0] + i)->v1 = D_800E1DC4[i * 7 + 1] + dv;
        (D_801F3388[who].quad[0] + i)->u2 = D_800E1DC4[i * 7] + du;
        (D_801F3388[who].quad[0] + i)->v2 = D_800E1DC4[i * 7 + 1] + D_800E1DC4[i * 7 + 3] + dh + dv;
        (D_801F3388[who].quad[0] + i)->u3 = D_800E1DC4[i * 7] + D_800E1DC4[i * 7 + 2] + dw + du;
        (D_801F3388[who].quad[0] + i)->v3 = D_800E1DC4[i * 7 + 1] + D_800E1DC4[i * 7 + 3] + dh + dv;
        *(D_801F3388[who].tw[1] + i) = *(D_801F3388[who].tw[0] + i);
        *(D_801F3388[who].quad[1] + i) = *(D_801F3388[who].quad[0] + i);
        q = (D_801F3388[who].quad[1] + i)->u3;
        q2 = q; /* q is unused; the original was compiled with a dead reference here */
        q = q2;
        SetTexWindow(&D_801F3388[who].twin[0][i], D_801F3388[who].tw[0] + i);
        SetTexWindow(&D_801F3388[who].twin[1][i], D_801F3388[who].tw[1] + i);
    }
    (D_801F3388[who].twEnd + 0)->x = 0;
    (D_801F3388[who].twEnd + 0)->y = 0;
    (D_801F3388[who].twEnd + 0)->w = 0xFF;
    (D_801F3388[who].twEnd + 0)->h = 0xFF;
    (D_801F3388[who].twEnd + 1)->x = 0;
    (D_801F3388[who].twEnd + 1)->y = 0;
    (D_801F3388[who].twEnd + 1)->w = 0xFF;
    (D_801F3388[who].twEnd + 1)->h = 0xFF;
    SetTexWindow(&D_801F3388[who].twinEnd[0], D_801F3388[who].twEnd + 0);
    SetTexWindow(&D_801F3388[who].twinEnd[1], D_801F3388[who].twEnd + 1);
}

#define SetSpad(addr) __asm__ volatile("addu $8, %0, $0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\taddu $29, $8, $0" : : "r"(addr) : "$8", "memory")
#define ResetSpad() __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory")
/* Choose who fights in place of Serge (b2DE4[3], see enctBegin in ov_enct): set up, main loop, then load the party again and fade out. */
void standInMenuRun(void) {
    RECT unused; /* FAKE: unused stack slot */
    s32 tmp[3];
    s32 save[3];
    s32 i, j;
    void *hp;
    s32 st, sv, n, br, bits, x, x2;

    for (i = 0; i < 3; i++) {
        save[i] = D_800724F0[i];
    }
    sv = D_800E3C6C;
    DrawSync(0);
    packetBuffersFree();
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0[i] != 0xFF) {
            partyActorsFree(i);
            partyModelUnready(i);
        }
    }
    hp = memAlloc(0x10000, 0, 2);
    vramStore(0x380, 0, 0x80, 0x100, hp);
    standInPicturesLoad();
    D_800E4120 = 1;
    SetDefDrawEnv(&D_8007EE88[0].draw, 0, 0, 0x280, 0xE0);
    SetDefDrawEnv(&D_8007EE88[1].draw, 0, 0x100, 0x280, 0xE0);
    SetDefDispEnv(&D_8007EE88[0].disp, 0, 0x100, 0x280, 0xE0);
    SetDefDispEnv(&D_8007EE88[1].disp, 0, 0, 0x280, 0xE0);
    screenSetClip();
    setRECT(&D_801F4FC8[0], 0x146, 0x1A, 0x114, 0xAC);
    setRECT(&D_801F4FC8[1], 0x146, 0x11A, 0x114, 0xAC);
    SetDrawArea(&D_801F4F88[0], &D_801F4FC8[0]);
    SetDrawArea(&D_801F4F88[1], &D_801F4FC8[1]);
    setRECT(&D_801F4FD8[0], 0, 0, 0x280, 0xE0);
    setRECT(&D_801F4FD8[1], 0, 0, 0x280, 0x1E0);
    SetDrawArea(&D_801F4FA8[0], &D_801F4FD8[0]);
    SetDrawArea(&D_801F4FA8[1], &D_801F4FD8[1]);
    standInWindowMake(0, 0x1D0, 0x70, 0x88, 0xAA);
    standInWindowMake(1, 0xA0, 0x40, 0x66, 0x4A);
    standInWindowMake(2, 0xA0, 0xB5, 0x66, 0x20);
    func_80011694(&D_801F3348[0]);
    setRGB0(&D_801F3348[0], 0xFF, 0xFF, 0xFF);
    D_801F3348[0].x0 = D_801F3348[0].y0 = 0;
    D_801F3348[0].w = 0x280;
    D_801F3348[0].h = 0xE0;
    func_80011474(&D_801F3348[0], 1);
    D_801F3348[1] = D_801F3348[0];
    SetDrawMode(&D_801F3368[0], 0, 0, GetTPage(0, 2, 0, 0), 0);
    SetDrawMode(&D_801F3368[1], 0, 0, GetTPage(0, 2, 0, 0), 0);
    standInSpritesMake();
    br = 0x100;
    D_801F4FEC = 0;
    D_801F4FF0 = 0;
    D_801F4FF4 = 0;
    D_801F207C = 0;
    D_8006B3E8 = 3;
    D_801F4FE8 = 2;
    D_801F4F50 = 1;
    st = 0;
    n = 0;
    if (charHasJoined(D_8006EBC8.b2DE4[3]) != 0) {
        D_8006EBC8.b2DE4[3] = 0xFF;
    }
    if (D_8006EBC8.b2DE4[3] != 0xFF) {
        D_801F2078 = D_8006EBC8.b2DE4[3];
    } else {
        D_801F2078 = 0;
    }
    handSetClut(0x280, 0x7F);
    while (1) {
        screenBufferSwap();
        ClearOTagR(D_80086FB4->ot2, 8);
        controllersRead();
        fieldButtonsRead();
        switch (st) {
        case 0:
            br -= 0x20;
            if (br == 0) {
                st = 1;
            }
            setRGB0(&D_801F3348[D_800E3A44], br, br, br);
            addPrim(D_80086FB4->ot2, &D_801F3348[D_800E3A44]);
            addPrim(D_80086FB4->ot2, &D_801F3368[D_800E3A44]);
            break;
        case 2:
            if (br == 0) {
                st = 1;
            }
            break;
        }
        addPrim(D_80086FB4->ot2, &D_801F2B28[D_800E3A44][6 - D_801F4F50]);
        addPrim(D_80086FB4->ot2, &D_801F2B28[D_800E3A44][0]);
        addPrim(D_80086FB4->ot2, &D_801F2B28[D_800E3A44][2]);
        addPrim(D_80086FB4->ot2, &D_801F2B28[D_800E3A44][3]);
        if (D_801F2078 != 0xFF) {
            bits = D_8006EBC8.chars[D_801F2078].element >> 2;
            for (i = 0; i < 6; i++) {
                if (bits & 1) {
                    break;
                }
                bits >>= 1;
            }
            setRGB0(&D_801F2B28[D_800E3A44][4], D_801F2160[i * 3], D_801F2160[i * 3 + 1], D_801F2160[i * 3 + 2]);
            addPrim(D_80086FB4->ot2, &D_801F2B28[D_800E3A44][4]);
            x = 0x42;
            for (i = 0; i < 6; i++) {
                setXYWH(&D_801F2C48[D_800E3A44][0][i], x, 0x1D, 0x16, 0xB);
                setUVWH(&D_801F2C48[D_800E3A44][0][i], i * 12, 0xF3, 0xB, 0xB);
                addPrim(D_80086FB4->ot2, &D_801F2C48[D_800E3A44][0][i]);
                setXYWH(&D_801F2C48[D_800E3A44][1][i], x + 1, 0x1D, 0x16, 0xB);
                setUVWH(&D_801F2C48[D_800E3A44][1][i], i * 12, 0xF3, 0xB, 0xB);
                addPrim(D_80086FB4->ot2, &D_801F2C48[D_800E3A44][1][i]);
                setXYWH(&D_801F2C48[D_800E3A44][2][i], x + 3, 0x1D, 0x16, 0xB);
                setUVWH(&D_801F2C48[D_800E3A44][2][i], i * 12, 0xF3, 0xB, 0xB);
                setRGB0(&D_801F2C48[D_800E3A44][2][i], 0x40, 0x40, 0x40);
                addPrim(D_80086FB4->ot2, &D_801F2C48[D_800E3A44][2][i]);
                x2 = x + 2;
                x = x2 + D_801F5008[i] * 2;
            }
        }
        addPrim(&D_80086FB4->ot2[4], &D_801F4EC8[D_800E3A44].sprite);
        addPrim(&D_80086FB4->ot2[4], &D_801F4EC8[D_800E3A44].mode);
        standInDrawWindow(&D_80086FB4->ot2[1], 0);
        standInDrawWindow(&D_80086FB4->ot2[1], 1);
        standInDrawWindow(&D_80086FB4->ot2[1], 2);
        if (D_801F2078 == 0xFF) {
            standInDrawNumber(0, 0, 114, 46, D_80086FB4->ot2);
            standInDrawNumber(0, 1, 186, 46, D_80086FB4->ot2);
            standInDrawNumber(0, 2, 130, 57, D_80086FB4->ot2);
            standInDrawNumber(0, 3, 230, 57, D_80086FB4->ot2);
            standInDrawNumber(0, 4, 130, 69, D_80086FB4->ot2);
            standInDrawNumber(0, 5, 230, 69, D_80086FB4->ot2);
            standInDrawNumber(0, 6, 130, 81, D_80086FB4->ot2);
            standInDrawNumber(0, 7, 230, 81, D_80086FB4->ot2);
        } else {
            standInDrawNumber(D_8006EBC8.chars[D_801F2078].hB8, 0, 114, 46, D_80086FB4->ot2);
            standInDrawNumber(D_8006EBC8.chars[D_801F2078].h16, 1, 186, 46, D_80086FB4->ot2);
            standInDrawNumber(D_8006EBC8.chars[D_801F2078].b18, 2, 130, 57, D_80086FB4->ot2);
            standInDrawNumber(D_8006EBC8.chars[D_801F2078].b1A, 3, 230, 57, D_80086FB4->ot2);
            standInDrawNumber(D_8006EBC8.chars[D_801F2078].b19, 4, 130, 69, D_80086FB4->ot2);
            standInDrawNumber(D_8006EBC8.chars[D_801F2078].b1B, 5, 230, 69, D_80086FB4->ot2);
            standInDrawNumber(D_8006EBC8.chars[D_801F2078].b1C, 6, 130, 81, D_80086FB4->ot2);
            standInDrawNumber(D_8006EBC8.chars[D_801F2078].b1D, 7, 230, 81, D_80086FB4->ot2);
        }
        standInListRun(D_80086FB4->ot2);
        handDraw((n & 0x1F) + 0x84, 0xAD, D_80086FB4->ot2, D_800E3A44, ~(n >> 3) & 3, 0);
        drawAndVblankWait();
        PutDrawEnv(&D_80086FB4->draw);
        n++;
        PutDispEnv(&D_80086FB4->disp);
        SetDispMask(1);
        if (D_801F4F50 == -1) {
            break;
        }
        DrawOTag(&D_80086FB4->ot2[7]);
    }
    drawAndVblankWait();
    memFree(D_801F2398[0]);
    memFree(D_801F2398[1]);
    memFree(D_801F23A0[0]);
    memFree(D_801F23A0[1]);

    vramLoad(0x380, 0, 0x80, 0x100, hp);
    memFree(hp);
    fileSetDirectory(5);
    for (i = 0, j = 0; i < 3; i++) {
        tmp[i] = 0xFF;
        if (D_8007E6C0[i] != 0xFF) {
            tmp[j++] = D_8007E6C0[i];
        }
    }
    for (i = 0; i < 3; i++) {
        D_8007E6C0[i] = tmp[i];
    }
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0[i] == 0xFF) {
            break;
        }
        partyModelLoad(D_8007E6C0[i], i);
        filesWait(0);
        *(ModelData *)D_800E5598[D_800E647C].model = *(ModelData *)D_8007E6D8[D_800E647C];
        memFree(D_8007E6D8[D_800E647C]);
        imageClutLoad(D_8007E778[D_800E647C], D_800E5598[D_800E647C].x, D_800E5598[D_800E647C].y, D_800E5598[D_800E647C].clutX, D_800E5598[D_800E647C].clutY);
        memFree(D_8007E778[D_800E647C]);
        partyModelReady(D_800E647C);
        D_800E5464 = 0;
        partyObjectStart(D_800E6490);
        partyPlaceBeside();
    }
    br = 0;
    areaThirdFileLoad(D_8007E6E8);
    for (; br < 0x41; br++) {
        screenBufferSwap();
        ClearOTagR(D_80086FB4->ot2, 8);
        setRGB0(&D_801F3348[D_800E3A44], 8, 8, 8);
        addPrim(D_80086FB4->ot2, &D_801F3348[D_800E3A44]);
        addPrim(D_80086FB4->ot2, &D_801F3368[D_800E3A44]);
        drawAndVblankWait();
        PutDrawEnv(&D_80086FB4->draw);
        PutDispEnv(&D_80086FB4->disp);
        DrawOTag(&D_80086FB4->ot2[7]);
    }
    drawAndVblankWait();

    SetDispMask(0);
    vramClear(0, 0, 0x280, 0xE0);
    vramClear(0, 0x100, 0x280, 0xE0);
    D_8006B3E8 = 0;
    D_800E4120 = 0;
    while (areaThirdFileReady() == -1) {
    }
    SetSpad(0x1F8003FC);
    areaTexturesLoad();
    ResetSpad();
    packetBuffersMake(0x1C000, 0);
    func_80026784(0xA0, 0x78);
    func_800267A4(0x80);
    fieldFrameBegin();
    screenBuffersInit();
    D_800E3C6C = sv;
    handSetClut(0x100, 0xFD);
    fadeOutToBlack(0);
    fadeInFromBlack(0x20);
}
