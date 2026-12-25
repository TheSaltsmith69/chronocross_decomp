#include "menu.h"
#include "ov_menu/menu_parts.h"

/* Texts, pictures, portraits and models of the menu. */

extern s32 gPortraitIsKept;            /* a portrait is put aside (menuPortraitKeep) ... */
extern s32 gKeptPortrait;            /* ... and which one */
extern s16 gCursorRed, gCursorRedStep;   /* red of the arrows, and its direction */
extern s16 gCursorLeftRed, gCursorLeftRedStep;
extern s16 gCursorFaintRed, gCursorFaintRedStep;
extern s32 gNeedleAngle;            /* the needle of the side column: angle */
extern s32 gNeedleLine;            /* line it points to */
extern s32 gNeedleSteps;            /* steps done on the way to the next line */
extern s32 gNeedlePage;            /* page */
extern s32 gCardNeedleLine, gCardNeedleAngle, gCardNeedleSteps, gCardNeedlePage;   /* the same for cardDrawColumn */
extern u8 gMenuSjisCodes[];           /* Shift-JIS for each letter of the game */

/* Copies 15 rows of 8 bytes from block `blk` of the buffer at gMenuExtraLetters (+0x40) into a 64-byte
 * stride destination, starting at column `col`. */
void menuExtraLetter(s32 col, u16 *dst, s32 blk) {
    s32 i;
    s32 *d;
    s32 *s;

    s = gMenuExtraLetters;
    d = (s32 *)(dst + col * 4);
    i = 0;
    s += 0x10;
    s = (s32 *)((u8 *)s + (blk << 7));
    do {
        *d++ = *s++;
        i++;
        *d = *s++;
        d += 15;
    } while (i < 15);
}

/* Expand a 16 x 15 1-bit glyph (big-endian rows in `src`) into a 4-bit texture with 64-byte
 * rows at column `col`: first a colour-2 shadow one pixel right and one row down, then the glyph
 * itself in colour 1. */
void menuMakeGlyph(s32 col, u16 *buf, u16 *src) {
    u16 *d;
    u16 *s;
    s32 i;
    s32 j;
    s32 k;

    s = src;
    d = buf + col * 4;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            *d++ = 0;
        }
        d += 28;
    }
    d = buf + col * 4;
    d += 32;
    for (i = 0; i < 15; i++) {
        for (j = 7; j >= 4; j--) {
            k = j + 1;
            *d |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 3; j >= 0; j--) {
            k = j + 1;
            *d |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 15; j >= 12; j--) {
            k = j + 1;
            if (j == 15) {
                k = 0;
            }
            *d |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 11; j >= 8; j--) {
            k = j + 1;
            *d |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        d += 29;
        src++;
    }
    src = s;
    d = buf + col * 4;
    for (i = 0; i < 15; i++) {
        for (j = 7; j >= 4; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 3; j >= 0; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 15; j >= 12; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 11; j >= 8; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d += 29;
        src++;
    }
}

/* Upload a 4-colour CLUT to (0x310, 0xC8) and redraw. */
void menuLoadPalette(void) {
    u16 clut[64];
    RECT r;

    r.x = 0x310;
    r.y = 0xC8;
    r.w = 4;
    r.h = 1;
    clut[0] = 0;
    clut[1] = 0x5694;
    clut[2] = 0x2529;
    clut[3] = 0x5694;
    LoadImage(&r, clut);
    DrawSync(0);
    menuGreyPalette();
}

/* Make a texture of a Shift-JIS text with the BIOS font, at line pos (16 lines in each column);
 * returns the number of letters. */
s32 menuUploadText(u8 *s, s32 pos) {
    RECT r;
    u16 buf[0x200];
    s32 n = 0;
    s32 x, i, g;
    u16 code;

    x = (pos >> 4) * 32;
    pos &= 0xF;
    for (i = 0x1FF; i >= 0; i--) {
        buf[i] = 0;
    }
    while (*s != 0) {
        if ((s8)*s < 0 || *s == ' ' || (*s >= '0' && *s <= '9')) {
            if (*s == ' ') {
                code = 0x4081;
                s++;
            } else if (*s >= '0' && *s <= '9') {
                code = ((*s++ + 0x1F) << 8) | 0x82;
            } else {
                code = s[0] | (s[1] << 8);
                s += 2;
            }
            code = (code >> 8) | ((code & 0xFF) << 8);
            switch (code) {
            case 0x83BF:   /* Greek letters stand for the four extra ones */
            case 0x83C0:
            case 0x83C1:
            case 0x83C2:
                menuExtraLetter((u8)(n & 7), buf, code - 0x83BF);
                break;
            default:
                g = biosFontGet(code);
                menuMakeGlyph((u8)(n & 7), buf, (u16 *)g);
                break;
            }
            n++;
            if (n == 8 || n == 16) {
                r.x = (n - 8) * 4 + (s32)((u32)x + 0x200);
                r.y = pos * 16;
                r.w = 0x20;
                r.h = 0x10;
                LoadImage(&r, buf);
                DrawSync(0);
            }
        } else {
            s++;
        }
    }
    if (n & 7) {
        i = 8;
        if (n > 8) {
            i = 0x10;
        }
        r.x = (i - 8) * 4 + (s32)((u32)x + 0x200);
        r.y = pos * 16;
        r.w = 0x20;
        r.h = 0x10;
        LoadImage(&r, buf);
        DrawSync(0);
    }
    DrawSync(0);
    return n;
}

/* Pixel width of a text string: printable characters (0x21..0xBD) and 0xDB use their glyph's
 * widths plus one; anything else (or a glyph with no data) counts 4. */
s32 menuNameWidth(u8 *s) {
    s32 w;
    u8 c;
    FontLetter *letter;

    w = 0;
    c = *s;
    if (c != 0) {
        do {
            if ((u8)(c - 0x21) < 0x9D || c == 0xDB) {
                if (c == 0xDB) {
                    letter = (FontLetter *)(gMenuFont->letters[3] + (s32)gMenuFont);
                } else {
                    letter = (FontLetter *)(gMenuFont->letters[*s - 0x21] + (s32)gMenuFont);
                }
                if (letter->pieces != 0) {
                    w += letter->x + letter->w + 1;
                } else {
                    w += 4;
                }
            } else {
                w += 4;
            }
            s++;
            c = *s;
        } while (c != 0);
    }
    return w;
}

/* Read the current model's 16-entry CLUT back from VRAM and write a copy one line below it in
 * which every entry past the first two is flattened to grey (10, 10, 10). */
void menuGreyPalette(void) {
    RECT rect;
    u16 clut;
    u16 *src;
    u16 *dst;
    u16 *s;
    u16 *d;
    s32 i;
    s32 r;
    s32 g;
    s32 b;

    clut = ((FontLetter *)(gMenuFont->letters[0] + (u32)gMenuFont))->clut;
    rect.x = (clut & 0x3F) * 16;
    rect.y = clut >> 6;
    src = memAlloc(0x20, 1, 6);
    dst = memAlloc(0x20, 1, 6);
    rect.w = 16;
    rect.h = 1;
    StoreImage(&rect, src);
    DrawSync(0);
    i = 0;
    d = dst;
    s = src;
    for (; i < 16; i++) {
        b = (*s >> 10) & 0x1F;
        g = (*s >> 5) & 0x1F;
        r = *s & 0x1F;
        if (i >= 2) {
            b = 10;
            g = 10;
            r = 10;
        }
        *d = (b << 10) | (g << 5) | r;
        d++;
        s++;
    }
    rect.y++;
    LoadImage(&rect, dst);
    DrawSync(0);
    memFree(src);
    memFree(dst);
}

/* Draw a letter of the font, with the palette cy lines below its own. */
void menuDrawLetter(s32 x, s32 y, FontLetter *letter, void *ot, s32 cy, s32 col) {
    u32 cl = letter->clut;
    POLY_FT4 *p = (POLY_FT4 *)gPacket;
    s32 t, h;

    gPacket = (u8 *)(p + 1);
    p->x0 = letter->x + x;
    p->y0 = letter->y + y;
    p->x1 = letter->x + x + letter->w;
    p->y1 = letter->y + y;
    p->x2 = letter->x + x;
    p->y2 = letter->y + y + letter->h;
    p->x3 = letter->x + x + letter->w;
    p->y3 = letter->y + y + letter->h;
    setUVWH(p, letter->u, letter->v, letter->w, letter->h);
    *(s32 *)&p->r0 = col;
    t = gLetterClutOffset;
    setPolyFT4(p);
    h = ((s32)((cl & 0x3F) << 4) + t) >> 4 & 0x3F;
    p->clut = (((cl >> 6) + cy) << 6) | h;
    p->tpage = ((t + 0x200) & 0x3FF) >> 6;
    AddPrim(ot, p);
}

/* Draw a string with the variable-width font; returns its width. */
s32 menuDrawName(u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    FontLetter *letter;
    s32 w = 0;
    s32 grey = 0;
    s32 t;

    if (col == 0x404041) {
        col = 0x808080;
        grey = 1;
    }
    *(u8 *)&col = *(u8 *)&col * gMenuBrightness / 128;
    c = (u8 *)&col;
    c[1] = c[1] * gMenuBrightness / 128;
    c[2] = c[2] * gMenuBrightness / 128;
    while (*s != 0) {
        if ((u8)(*s - 0x21) < 0x9D || *s == 0xDB) {
            if (*s == 0xDB) {
                letter = (FontLetter *)(gMenuFont->letters[3] + (u32)gMenuFont);
            } else {
                letter = (FontLetter *)(gMenuFont->letters[*s - 0x21] + (u32)gMenuFont);
            }
            if (letter->pieces != 0) {
                menuDrawLetter(x + w, y, letter, gOt + 4, grey, col);
                t = w + 1;
                w = t + (letter->x + letter->w);
            } else {
                w += 4;
            }
        } else {
            w += 4;
        }
        if (*s >= 0xF1) {
            s++;
        }
        s++;
    }
    return w;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/draw", gMenuNoTurn);

/* Pixel width of a string, stepping over the control characters. */
s32 menuTextWidth(const u8 *str) {
    const u8 *s = str;
    FontLetter *letter;
    s32 w = 0;
    s32 g, t;

    while (*s != 0) {
        if (*s == 9) {
            s++;
            w = 0x80;
        } else {
            if (*s != 0xD && *s != 0xA) {
            g = -1;
            if (*s == 0x81 && s[1] == 0x67) {
                g = 0x5E;
                s++;
            } else if (*s == 0x81 && s[1] == 0x68) {
                g = 0x5F;
                s++;
            } else if (*s == 0x81 && s[1] == 0x9B) {
                g = 0xA0;
                s++;
            } else if ((*s == 0x81 && s[1] == 0x7E) || (*s == 0x82 && s[1] == 0x77)) {
                g = 0x96;
                s++;
            } else if ((u8)(*s - 0x30) < 10) {
                g = *s - 0x28;
            } else if ((u8)(*s - 0x41) < 26) {
                g = *s - 0x2F;
            } else if ((u8)(*s - 0x61) < 26) {
                g = *s - 0x35;
            } else {
                switch (*s) {
                case 0x3D:
                    g = 0x46;
                    break;
                case 0x21:
                    g = 0x47;
                    break;
                case 0x22:
                    g = 0x48;
                    break;
                case 0x24:
                    g = 0x49;
                    break;
                case 0x25:
                    g = 0x4A;
                    break;
                case 0x26:
                    g = 0x4B;
                    break;
                case 0x2A:
                    g = 0x4C;
                    break;
                case 0x3A:
                    g = 0x4D;
                    break;
                case 0x3F:
                    g = 0x4E;
                    break;
                case 0x5F:
                    g = 0x4F;
                    break;
                case 0x5B:
                    g = 0x50;
                    break;
                case 0x5D:
                    g = 0x51;
                    break;
                case 0xA1:
                    g = 0x52;
                    break;
                case 0x27:
                    g = 0x53;
                    break;
                case 0x28:
                    g = 1;
                    break;
                case 0x29:
                    g = 2;
                    break;
                case 0x2D:
                    g = 3;
                    break;
                case 0x2C:
                    g = 4;
                    break;
                case 0x2B:
                    g = 5;
                    break;
                case 0x2E:
                    g = 6;
                    break;
                case 0x2F:
                    g = 7;
                    break;
                }

            }
            if (g >= 0) {
                letter = (FontLetter *)(gMenuFont->letters[g - 1] + (u32)gMenuFont);
                if (letter->pieces != 0) {
                    t = w + 1;
                    w = t + (letter->x + letter->w);
                } else {
                    w += 4;
                }
            } else {
                w += 4;
            }
            }
            s++;
        }
    }
    return w;
}

/* Draw a string with the menu font (tabs, line breaks and the 0x81 xx symbols included). */
s32 menuDrawText(const u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    FontLetter *letter;
    s32 w = 0;
    s32 h = 0;
    s32 g, t;

    *(u8 *)&col = *(u8 *)&col * gMenuBrightness / 128;
    c = (u8 *)&col;
    c[1] = c[1] * gMenuBrightness / 128;
    c[2] = c[2] * gMenuBrightness / 128;
    while (*s != 0) {
        if (*s == 9) {
            s++;
            w = 0x80;
        } else if (*s == 0xD || *s == 0xA) {
            s++;
            w = 0;
            h += 0x12;
        } else {
            g = -1;
            if (*s == 0x81 && s[1] == 0x67) {
                g = 0x5E;
                s++;
            } else if (*s == 0x81 && s[1] == 0x68) {
                g = 0x5F;
                s++;
            } else if (*s == 0x81 && s[1] == 0x9B) {
                g = 0x9F;
                s++;
            } else if ((*s == 0x81 && s[1] == 0x7E) || (*s == 0x82 && s[1] == 0x77)) {
                g = 0x96;
                s++;
            } else if ((u8)(*s - 0x30) < 10) {
                g = *s - 0x28;
            } else if ((u8)(*s - 0x41) < 26) {
                g = *s - 0x2F;
            } else if ((u8)(*s - 0x61) < 26) {
                g = *s - 0x35;
            } else {
                switch (*s) {
                case 0x3D:
                    g = 0x46;
                    break;
                case 0x21:
                    g = 0x47;
                    break;
                case 0x22:
                    g = 0x48;
                    break;
                case 0x24:
                    g = 0x49;
                    break;
                case 0x25:
                    g = 0x4A;
                    break;
                case 0x26:
                    g = 0x4B;
                    break;
                case 0x2A:
                    g = 0x4C;
                    break;
                case 0x3A:
                    g = 0x4D;
                    break;
                case 0x3F:
                    g = 0x4E;
                    break;
                case 0x5F:
                    g = 0x4F;
                    break;
                case 0x5B:
                    g = 0x50;
                    break;
                case 0x5D:
                    g = 0x51;
                    break;
                case 0xA1:
                    g = 0x52;
                    break;
                case 0x27:
                    g = 0x53;
                    break;
                case 0x28:
                    g = 1;
                    break;
                case 0x29:
                    g = 2;
                    break;
                case 0x2D:
                    g = 3;
                    break;
                case 0x2C:
                    g = 4;
                    break;
                case 0x2B:
                    g = 5;
                    break;
                case 0x2E:
                    g = 6;
                    break;
                case 0x2F:
                    g = 7;
                    break;
                }
            }
            if (g >= 0) {
                letter = (FontLetter *)(gMenuFont->letters[g - 1] + (u32)gMenuFont);
                if (letter->pieces != 0) {
                    menuDrawLetter(x + w, y + h, letter, gOt + 4, 0, col);
                    t = w + 1;
                    w = t + (letter->x + letter->w);
                } else {
                    w += 4;
                }
            } else {
                w += 4;
            }
            s++;
        }
    }
    return w;
}

/* Draw a row of `n` 16x16 character tiles, dimmed by the menu fade level. */
void menuDrawTiles(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *c;
    SPRT_16 *p;
    DR_TPAGE *m;
    s32 tu, i;
    u32 page;
    s32 w = 16, h = 16;

    *(u8 *)&col = *(u8 *)&col * gMenuBrightness / 128;
    c = (u8 *)&col;
    c[1] = c[1] * gMenuBrightness / 128;
    c[2] = c[2] * gMenuBrightness / 128;
    tu = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    for (i = 0; i < n; i++) {
        p = (SPRT_16 *)gPacket;
        gPacket = (u8 *)(p + 1);
        setSprt16(p);
        p->x0 = x + i * 16;
        p->y0 = y;
        p->u0 = tu + i * w;
        p->v0 = tile * h;
        p->clut = 0x3231;
        setRGB0(p, col, col >> 8, col >> 16);
        AddPrim(gOt + 5, p);
    }
    m = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(m + 1);
    setlen(m, 1);
    m->code[0] = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim(gOt + 5, m);
}

/* Convert a game-encoded string to Shift-JIS: control bytes become a full-width space, bytes
 * from 0xF8 start a two-byte code, and every code is looked up in the 2-byte glyph table. */
void menuTextToSjis(u8 *dst, u8 *src) {
    s32 c;

    while (*src != 0) {
        c = *src++;
        if (c >= 0x20) {
            if (c >= 0xF8) {
                c = *src++ + ((c - 0xF7) << 8);
            }
            c -= 0x20;
            *dst++ = gMenuSjisCodes[c * 2];
            *dst = gMenuSjisCodes[c * 2 + 1];
        } else {
            *dst++ = 0x81;
            *dst = 0x40;
        }
        dst++;
    }
    *dst = 0;
}

/* Draw the digits of `str` 12 pixels apart (other characters leave a gap), in `col` dimmed by
 * the menu fade level. */
void menuDrawDigits(s32 x, s32 y, u8 *s, void *ot, s32 col) {
    u8 *c;
    s32 d;

    *(u8 *)&col = *(u8 *)&col * gMenuBrightness / 128;
    c = (u8 *)&col;
    c[1] = c[1] * gMenuBrightness / 128;
    c[2] = c[2] * gMenuBrightness / 128;
    for (; *s != 0; s++, x += 12) {
        if (*s >= '0' && *s <= '9') {
            d = 0;
            if (*s != '0') {
                d = *s - '0';
            }
            shapeDraw(x, y, gMenuWindowParts[0], d + 9, ot, 0, col);
        }
    }
}

/* The same in white. */
void menuDrawDigitsWhite(s32 x, s32 y, u8 *s, void *ot) {
    menuDrawDigits(x, y, s, ot, 0x808080);
}

/* The same with small digits, 8 pixels apart; also ':' and ','. */
void menuDrawSmallDigits(s32 x, s32 y, u8 *s, s32 col, void *ot) {
    u8 *p;
    s32 c;
    s32 glyph;

    *(u8 *)&col = *(u8 *)&col * gMenuBrightness / 128;
    p = (u8 *)&col;
    p[1] = p[1] * gMenuBrightness / 128;
    p[2] = p[2] * gMenuBrightness / 128;
    c = *s;
    if (c != 0) {
        do {
            if ((u32)(c - '0') < 11 || c == ',') {
                if ((u8)c == '0') {
                    glyph = 0;
                } else if ((u8)c == ':') {
                    glyph = 14;
                } else if ((u8)c == ',') {
                    glyph = 11;
                } else {
                    glyph = *s - '0';
                }
                shapeDraw(x, y, gMenuWindowParts[0], glyph + 0x15, ot, 0, col);
            }
            s++;
            c = *s;
            x += 8;
        } while (c != 0);
    }
}

/* The same in white. */
void menuDrawSmallDigitsWhite(s32 x, s32 y, u8 *s, void *ot) {
    menuDrawSmallDigits(x, y, s, 0x808080, ot);
}

/* Draw the digits of s with the font of the texts. */
void menuDrawFontDigits(s32 x, s32 y, u8 *s, s32 unused, s32 col) {
    s32 n = 0;
    FontLetter *letter;
    s32 t;

    ((CVECTOR *)&col)->r = ((CVECTOR *)&col)->r * gMenuBrightness / 128;
    ((CVECTOR *)&col)->g = ((CVECTOR *)&col)->g * gMenuBrightness / 128;
    ((CVECTOR *)&col)->b = ((CVECTOR *)&col)->b * gMenuBrightness / 128;
    while (*s != 0) {
        if (*s >= '0' && *s <= '9') {
            letter = (FontLetter *)(gMenuFont->letters[*s - 0x29] + (s32)gMenuFont);
            shapeDraw((s16)(x + n + 4), y, gMenuFont, *s - 0x28, gOt + 5, 0, col);
            t = n + 2;
            n = t + (letter->x + letter->w);
        }
        s++;
    }
}

/* Keep the texture of a portrait (0: the second, else the first) in the unused VRAM below the
 * screen, so that texts can be put there. */
void menuPortraitKeep(s32 first) {
    RECT r;
    s32 i;
    s32 k = (first == 0) << 6;

    gPortraitIsKept = 1;
    gKeptPortrait = first;
    for (i = 0; i < 4; i++) {
        r.x = k + 0x240;
        r.y = i << 5;
        r.w = 0x40;
        r.h = 0x20;
        MoveImage2(&r, i * 0x40 + 0x100, 0x1C0);
    }
    for (i = 0; i < 4; i++) {
        r.x = k + 0x240;
        r.y = i * 0x18 + 0x80;
        r.w = 0x40;
        r.h = 0x18;
        MoveImage2(&r, i << 6, 0x1C8);
    }
    if (first == 0) {
        r.x = 0x240;
        r.y = 0;
        r.w = 0x40;
        r.h = 0xE0;
        MoveImage2(&r, 0x280, 0);
    }
}

/* Bring it back. */
void menuPortraitRestore(void) {
    RECT r;
    s32 i, k, n;

    if (gPortraitIsKept != 0) {
        n = gKeptPortrait;
        gPortraitIsKept = 0;
        k = (n == 0) << 6;
        if (n == 0) {
            r.x = 0x280;
            r.y = 0;
            r.w = 0x40;
            r.h = 0xE0;
            MoveImage2(&r, 0x240, 0);
        }
        for (i = 0; i < 4; i++) {
            r.x = i << 6;
            r.y = 0x1C8;
            r.w = 0x40;
            r.h = 0x18;
            MoveImage2(&r, k + 0x240, i * 0x18 + 0x80);
        }
        for (i = 0; i < 4; i++) {
            r.x = i * 0x40 + 0x100;
            r.y = 0x1C0;
            r.w = 0x40;
            r.h = 0x20;
            MoveImage2(&r, k + 0x240, i << 5);
        }
    }
}

/* A text of a table: table 1 is the names in the save data, the others are in the archive. */
u8 *menuArchiveText(s32 table, s32 number) {
    u8 *base = gTextArchive;
    u8 *t;

    if (table == 1) {
        return gSave.names[number].b;
    }
    t = base + ((s32 *)base)[table + 1];
    return t + ((u16 *)t)[number];
}

/* Message n. */
u8 *menuMessage(void *messages, s32 n) {
    return (u8 *)messages + ((u16 *)messages)[n];
}

/* Draw window part n, dimmed by the menu's fade level. */
void menuDrawPart(s32 x, s32 y, void *parts, s32 n, void *ot, s32 blend, s32 col) {
    u8 *c;

    *(u8 *)&col = *(u8 *)&col * gMenuBrightness / 128;
    c = (u8 *)&col;
    c[1] = c[1] * gMenuBrightness / 128;
    c[2] = c[2] * gMenuBrightness / 128;
    shapeDraw(x, y, parts, n, ot, blend, col);
}

/* An arrow pointing right; its red goes up and down while it is lit. */
void menuDrawCursor(s32 x, s32 y, s32 lit, void *ot) {
    POLY_F3 *p = (POLY_F3 *)gPacket;

    gPacket = (u8 *)(p + 1);
    setPolyF3(p);
    p->x0 = x;
    p->y0 = y;
    p->x1 = x;
    p->y1 = y + 0xC;
    p->x2 = x + 0x17;
    p->y2 = y + 6;
    if (lit) {
        setRGB0(p, gCursorRed, gCursorRed - 0x80, gCursorRed - 0x80);
        if (gCursorRed > 0xF0) {
            gCursorRedStep = -1;
        } else if (gCursorRed < 0x90) {
            gCursorRedStep = 1;
        }
        gCursorRed += gCursorRedStep * 2;
    } else {
        setRGB0(p, 0x80, 0, 0);
    }
    AddPrim(ot, p);
}

/* An arrow pointing left. */
void menuDrawCursorLeft(s32 x, s32 y, s32 lit, void *ot) {
    POLY_F3 *p = (POLY_F3 *)gPacket;

    gPacket = (u8 *)(p + 1);
    setPolyF3(p);
    p->x0 = x + 0x17;
    p->x1 = x + 0x17;
    p->y0 = y;
    p->y1 = y + 0xC;
    p->x2 = x;
    p->y2 = y + 6;
    if (lit) {
        setRGB0(p, gCursorLeftRed, gCursorLeftRed - 0x80, gCursorLeftRed - 0x80);
        if (gCursorLeftRed > 0xF0) {
            gCursorLeftRedStep = -1;
        } else if (gCursorLeftRed < 0x90) {
            gCursorLeftRedStep = 1;
        }
        gCursorLeftRed += gCursorLeftRedStep * 2;
    } else {
        setRGB0(p, 0x80, 0, 0);
    }
    AddPrim(ot, p);
}

/* The same, half transparent. */
void menuDrawCursorFaint(s32 x, s32 y, s32 lit, void *ot) {
    POLY_F3 *p = (POLY_F3 *)gPacket;

    gPacket = (u8 *)(p + 1);
    setPolyF3(p);
    p->x0 = x + 0x17;
    p->y0 = y;
    p->x1 = x + 0x17;
    p->y1 = y + 0xC;
    p->x2 = x;
    p->y2 = y + 6;
    SetSemiTrans(p, 1);
    if (lit) {
        setRGB0(p, gCursorFaintRed, gCursorFaintRed - 0x80, gCursorFaintRed - 0x80);
        if (gCursorFaintRed > 0xF0) {
            gCursorFaintRedStep = -1;
        } else if (gCursorFaintRed < 0x90) {
            gCursorFaintRedStep = 1;
        }
        gCursorFaintRed += gCursorFaintRedStep * 2;
    } else {
        setRGB0(p, 0x80, 0, 0);
    }
    AddPrim(ot, p);
}

/* Draw a list of window parts: how many, then position and number of each. */
void menuDrawParts(u32 *list, void *ot, s32 col, s32 blend) {
    u32 n = *list++;
    u32 i;

    n &= 0xFFFF;
    for (i = 0; i < n; i++) {
        u32 v = *list++;
        s16 x = v;
        s16 y = v >> 16;

        v = *list++;
        menuDrawPart(x, y, gMenuWindowParts[0], (s16)v, ot, blend, col);
    }
}

/* The third byte of a color. */
static __inline__ u8 ColB(u32 color) { return color >> 16; }
static __inline__ u8 ColG(u32 color) { return color >> 8; }
/* Draw the portrait of party member i, 128 x 224 on the screen. */
void menuDrawPortrait(s32 i, s32 x, s32 y, void *ot, u32 color) {
    CVECTOR *q;
    SPRT *p, *o;
    DR_TPAGE *m;
    s32 k = i;
    u8 r, g, b;

    ((CVECTOR *)&color)->r = ((CVECTOR *)&color)->r * gMenuBrightness / 128;
    q = (CVECTOR *)&color;
    q->g = q->g * gMenuBrightness / 128;
    q->b = q->b * gMenuBrightness / 128;
    if (i >= 3) {
        k = i - 3;
        i = 1;
    }
    x += gPortraitX[i];
    y += gPortraitY[i];
    p = (SPRT *)gPacket;
    o = p + 1;
    gPacket = (u8 *)(p + 2);
    setSprt(p);
    setSprt(o);
    p->x0 = x;
    p->y0 = y;
    o->x0 = x;
    o->y0 = y + 0xE0;
    p->u0 = 0;
    p->v0 = 0;
    o->u0 = 0x40;
    o->v0 = 0;
    p->w = 0x40;
    r = ColB(color);
    g = ColG(color);
    b = color;
    p->h = 0xE0;
    o->w = 0x40;
    o->h = 0xE0;
    p->r0 = r;
    p->g0 = g;
    p->b0 = b;
    o->r0 = r;
    o->g0 = g;
    o->b0 = b;
    p->clut = (k + 0x1C0) << 6;
    o->clut = (k + 0x1C0) << 6;
    AddPrim(ot, p);
    AddPrim(ot, o);
    m = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(m + 1);
    setlen(m, 1);
    m->code[0] = (((i * 64 + 0x240) & 0x3FF) >> 6) | 0xE1000280;
    AddPrim(ot, m);
}

/* The needle, turned by angle. */
void menuDrawNeedle(s32 x, s32 y, s16 angle, void *ot) {
    menuDrawModelTurned(x, y, 0x1000, angle, 0, 0, gMenuNeedle, ot, 0x707070);
}

/* The box with name, HP, stats and element of party member n. type: which parts of it. */
void menuDrawMember(s32 x_, s32 y_, s32 n_, s32 type, void *ot) {
    u8 buf[16];
    s32 n = n_;
    s32 x = x_;
    s32 y = y_;
    s32 sum, i, col, hp, mhp, a, b, d, e, f, g, t;
    Character *character;

    sum = 0;
    if (type != 0x10) {
        if (gSave.party[n] == 0 && (gSave.chars[0].element & 0x10)) {
            menuDrawText("Lynx", x + 8, y + 8, 0x808080);
        } else {
            menuDrawName(gSave.names[gSave.party[n]].b, x + 8, y + 8, 0x808080);
        }
    }
    character = &gSave.chars[gSave.party[n]];
    if (character->hp < character->maxHp / 8) {
        col = 0x4E77;
    } else {
        col = 0x808080;
    }
    hp = character->hp;
    mhp = character->maxHp;
    a = character->strength;
    b = character->accuracy;
    d = character->magic;
    e = character->resistance;
    f = character->agility;
    g = character->magicResistance;
    t = 999;
    if (hp < 1000) {
        t = hp;
    }
    hp = t;
    t = 999;
    if (mhp < 1000) {
        t = mhp;
    }
    mhp = t;
    t = 99;
    if (a < 100) {
        t = a;
    }
    a = t;
    t = 99;
    if (b < 100) {
        t = b;
    }
    b = t;
    t = 99;
    if (d < 100) {
        t = d;
    }
    d = t;
    t = 99;
    if (e < 100) {
        t = e;
    }
    e = t;
    t = 99;
    if (f < 100) {
        t = f;
    }
    f = t;
    t = 99;
    if (g < 100) {
        t = g;
    }
    g = t;
    formatText(buf, "%3d", hp);
    menuDrawDigits(x + 0x24, y + 0x1D, buf, ot, col);
    formatText(buf, "%3d", mhp);
    menuDrawDigitsWhite(x + 0x54, y + 0x1D, buf, ot);
    col = 0;
    if (type < 3 || type == 0x10) {
        formatText(buf, "%2d", a);
        menuDrawSmallDigitsWhite(x + 0x28, y + 0x2F, buf, ot);
        formatText(buf, "%2d", b);
        menuDrawSmallDigitsWhite(x + 0x60, y + 0x2F, buf, ot);
        formatText(buf, "%2d", d);
        menuDrawSmallDigitsWhite(x + 0x98, y + 0x2F, buf, ot);
        formatText(buf, "%2d", e);
        menuDrawSmallDigitsWhite(x + 0x28, y + 0x3F, buf, ot);
        formatText(buf, "%2d", f);
        menuDrawSmallDigitsWhite(x + 0x60, y + 0x3F, buf, ot);
        formatText(buf, "%2d", g);
        menuDrawSmallDigitsWhite(x + 0x98, y + 0x3F, buf, ot);
    }
    switch (gSave.chars[gSave.party[n]].element >> 1) {
    case 2:
        col = 0xFF00;
        break;
    case 4:
        col = 0xFFFFFF;
        break;
    case 1:
    case 8:
        col = 0;
        break;
    case 16:
        col = 0xFF;
        break;
    case 32:
        col = 0xFFFF;
        break;
    case 64:
        col = 0xFF0000;
        break;
    }
    menuDrawPart(x + 0xA2, y + 0x1F, gMenuWindowParts[0], 0x59, ot, 0, col);
    menuDrawSmallGrid(x + 0x83, y + 6, n, ot);
    for (i = 0; i < 3; i++) {
        if (gSave.chars[gSave.party[n]].accessories[i] == 0xE2) {          /* Stamina Ring */
            sum += 1;
        } else if (gSave.chars[gSave.party[n]].accessories[i] == 0xE3) {   /* Stamina Belt */
            sum += 2;
        }
    }
    switch (type) {
    case 0:
        menuDrawPart(x, y, gMenuWindowParts[0], 7, ot, 0, 0x808080);
        if (gSave.chars[gSave.party[n]].status & 1) {
            menuDrawPart(x, y, gMenuWindowParts[0], 0xAF, ot, 0, 0x808080);
        }
        if (gSave.chars[gSave.party[n]].status & 0x10) {
            menuDrawPart(x, y, gMenuWindowParts[0], 0xB1, ot, 0, 0x808080);
        }
        if (gSave.chars[gSave.party[n]].status & 0x20) {
            menuDrawPart(x, y, gMenuWindowParts[0], 0xB0, ot, 0, 0x808080);
        }
        if (gSave.chars[gSave.party[n]].status & 8) {
            menuDrawPart(x, y, gMenuWindowParts[0], 0xAE, ot, 0, 0x808080);
        }
        break;
    case 1:
    case 0x10:
        menuDrawPart(x, y, gMenuWindowParts[0], 0x34, ot, 0, 0x808080);
        formatText(buf, "%2d", gSave.chars[gSave.party[n]].staminaRecovery + sum);
        menuDrawSmallDigitsWhite(x + 0x96, y + 0x4F, buf, ot);
        if (gSave.chars[gSave.party[n]].status & 1) {
            menuDrawPart(x + 0x10, y + 0x66, gMenuWindowParts[0], 0x5B, ot, 0, 0x808080);
            menuDrawPart(x + 0x10, y + 0x66, gMenuWindowParts[0], 0x5A, ot, 0, 0x3F1A);
        }
        if (gSave.chars[gSave.party[n]].status & 0x10) {
            menuDrawPart(x + 0x38, y + 0x66, gMenuWindowParts[0], 0x5C, ot, 0, 0x808080);
            menuDrawPart(x + 0x38, y + 0x66, gMenuWindowParts[0], 0x5A, ot, 0, 0x4880);
        }
        if (gSave.chars[gSave.party[n]].status & 0x20) {
            menuDrawPart(x + 0x60, y + 0x66, gMenuWindowParts[0], 0x5D, ot, 0, 0x808080);
            menuDrawPart(x + 0x60, y + 0x66, gMenuWindowParts[0], 0x5A, ot, 0, 0x905800);
        }
        if (gSave.chars[gSave.party[n]].status & 8) {
            menuDrawPart(x + 0x88, y + 0x66, gMenuWindowParts[0], 0x5E, ot, 0, 0x808080);
            menuDrawPart(x + 0x88, y + 0x66, gMenuWindowParts[0], 0x5A, ot, 0, 0x76);
        }
        break;
    case 2:
        menuDrawPart(x, y, gMenuWindowParts[0], 0x2F, ot, 0, 0x808080);
        menuDrawPart(x, y, gMenuWindowParts[0], 0x30, ot, 0, 0x808080);
        formatText(buf, "%2d", gSave.chars[gSave.party[n]].staminaRecovery + sum);
        menuDrawSmallDigitsWhite(x + 0x96, y + 0x4F, buf, ot);
        break;
    case 3:
        menuDrawPart(x, y, gMenuWindowParts[0], 0x6E, ot, 0, 0x808080);
        break;
    }
}

/* The line of the side column the needle points to. */
void menuSetLine(s32 line) {
    gNeedleLine = line;
}

/* Draw the menu's side column (page `page`, line `n`), its title and the status box, as selected by `fl`. */
void menuDrawColumn(s32 n, void *ot, s32 fl, s32 page) {
    s32 tbl[4][6] = {
        {-0x240, -0x300, -0x3C0, -0x450, -0x4E0, -0x59A},
        {-0x240, -0x3C0, 0, 0, 0, 0},
        {-0x450, -0x4E0, -0x59A, 0, 0, 0},
        {-0x300, -0x450, 0, 0, 0, 0},
    };
    u8 buf[16], b1[8], b2[8], b3[8];
    s32 i, v, c, a, base, cnt, h, m, s, lo, mid, hi;

    if (fl & 1) {
        if (page != gNeedlePage) {
            gNeedleAngle = tbl[page][0];
        }
        if (n != gNeedleLine) {
            v = (tbl[page][n] - gNeedleAngle) / 10 * gNeedleSteps + gNeedleAngle;
            gNeedleAngle = v;
            if (gNeedleSteps < 10) {
                gNeedleSteps++;
            } else {
                gNeedleSteps = 0;
                gNeedleLine = n;
            }
        } else {
            gNeedleAngle = v = tbl[page][n];
        }
        menuDrawNeedle(0x1BE, 0x16F, v, gOt + 4);
        switch (page) {
        case 0:
            a = 4;
            base = 0x5F;
            cnt = 6;
            break;
        case 1:
            a = 0x25;
            base = 0x65;
            cnt = 2;
            break;
        case 2:
            a = 0x26;
            base = 0x67;
            cnt = 3;
            break;
        case 3:
            a = 0x27;
            base = 0x7A;
            cnt = 2;
            break;
        }
        menuDrawPart(0x1BE, 0x16F, gMenuWindowParts[0], a, ot, 0, 0x808080);
        menuDrawModel(0x1BE, 0x16F, 0x800, gMenuOrnament, ot);
        for (i = 0; i < cnt; i++) {
            c = 0x808080;
            if (i == n) {
                c = 0x4E77;
            }
            menuDrawPart(0x1BE, 0x16F, gMenuWindowParts[0], base + i, ot, 0, c);
        }
        gNeedlePage = page;
    }
    if (fl & 2) {
        if (page == 0) {
            menuDrawPart(0x1EA, 0x23, gMenuWindowParts[0], n + 0x29, ot, 0, 0x808080);
        } else {
            menuDrawPart(0x1EA, 0x23, gMenuWindowParts[0], 0x2A, ot, 0, 0x808080);
        }
    }
    if (fl & 4) {
        menuDrawPart(0x1E, 0x186, gMenuWindowParts[0], 6, ot, 0, 0x808080);
        formatText(buf, "%2d", (s16)gSave.summonStars < 100 ? (s16)gSave.summonStars : 99);
        menuDrawDigitsWhite(0x2C, 0x188, buf, ot);
        menuDrawPart(0x42, 0x188, gMenuWindowParts[0], 0x13, ot, 0, 0x808080);
        formatText(buf, "%2d", (s16)gSave.stars < 100 ? (s16)gSave.stars : 99);
        menuDrawDigitsWhite(0x4E, 0x188, buf, ot);
        s = (u32)gPlayTime / 60;
        m = s / 60;
        s = s % 60;
        h = m / 60;
        m = m % 60;
        menuDrawPart(0x74, 0x17E, gMenuWindowParts[0], 0x24, ot, 0, 0x808080);
        formatText(buf, "%03d:%02d:%02d", h, m, s);
        menuDrawSmallDigitsWhite(0x94, 0x17E, buf, ot);
        formatText(buf, "%9d", gSave.money);
        lo = gSave.money % 1000;
        mid = gSave.money / 1000 % 1000;
        hi = gSave.money / 1000 / 1000 % 1000;
        __builtin_strcpy(buf, "           ");
        if (mid == 0 && hi == 0) {
            formatText(b1, "%3d", lo);
        } else {
            formatText(b1, "%03d", lo);
        }
        if (hi == 0) {
            formatText(b2, "%3d", mid);
        } else {
            formatText(b2, "%03d", mid);
        }
        formatText(b3, "%3d", hi);
        buf[8] = b1[0];
        buf[9] = b1[1];
        buf[10] = b1[2];
        if (mid > 0 || hi > 0) {
            buf[4] = b2[0];
            buf[5] = b2[1];
            buf[6] = b2[2];
            buf[7] = ',';
        }
        if (hi > 0) {
            buf[0] = b3[0];
            buf[1] = b3[1];
            buf[2] = b3[2];
            buf[3] = ',';
        }
        menuDrawSmallDigitsWhite(0x7C, 0x190, buf, ot);
        menuDrawPart(0xD4, 0x190, gMenuWindowParts[0], 0x21, ot, 0, 0x808080);
    }
}

/* The side column of the memory card screen, with the needle; its first line is grey where
 * saving is not allowed. */
void cardDrawColumn(s32 sel, void *ot, s32 fl, s32 kind) {
    s32 a[][6] = {{-640, -930, -1104, 0, 0, 0}}; /* only for kind 0 */
    s32 sv = gMenuBrightness;
    s32 bx = 0x40;
    s32 x, t, m, n, i;
    u32 col;

    if (kind != gCardNeedlePage) {
        gCardNeedleAngle = a[kind][0];
    }
    if (fl & 1) {
        if (sel != gCardNeedleLine) {
            x = (a[kind][sel] - gCardNeedleAngle) / 10 * gCardNeedleSteps + gCardNeedleAngle;
            gCardNeedleAngle = x;
            if (gCardNeedleSteps < 10) {
                gCardNeedleSteps++;
            } else {
                gCardNeedleSteps = 0;
                gCardNeedleLine = sel;
            }
        } else {
            x = a[kind][sel];
        }
        menuDrawModelTurned(bx + 0x1B4, 0x89, 0x800, 0, 0, 4, gMenuOrnament, ot, 0x808080);
        switch (kind) {
        case 0:
            t = 3;
            m = 0x6A;
            n = 2;
            break;
        case 1:
            t = 0x29;
            m = 0x6B;
            n = 2;
            break;
        case 2:
            t = 0x2A;
            m = 0x6D;
            n = 3;
            break;
        }
        if (gColumnIsActive == 0) {
            gMenuBrightness = 0x40;
        }
        menuDrawPart(bx + 0x1B4, 0x89, gMenuWindowParts[0], t, ot, 0, 0x808080);
        menuDrawNeedle(bx + 0x1B4, 0x89, (s16)x, gOt + 4);
        for (i = 0; i < n; i++) {
            col = 0x808080;
            if (i == sel) {
                col = 0x4E77;
            }
            if (i == 0 && gSaveForbidden != 0) {
                col = 0x404040;
            }
            menuDrawPart(bx + 0x1B4, 0x86, gMenuWindowParts[0], m + i, ot, 0, col);
        }
        gMenuBrightness = sv;
    }
    gCardNeedlePage = kind;
}

/* A small picture of the element grid of party member n: a dot for each slot with an element. */
void menuDrawSmallGrid(s32 x, s32 y, s32 n, void *ot) {
    u32 col = 0x808080;
    s32 k = 0;
    s32 i, j;
    u16 *slots, *elements;
    DR_TPAGE *t;

    ((u8 *)&col)[0] = ((u8 *)&col)[0] * gMenuBrightness / 128;
    ((u8 *)&col)[1] = ((u8 *)&col)[1] * gMenuBrightness / 128;
    ((u8 *)&col)[2] = ((u8 *)&col)[2] * gMenuBrightness / 128;
    elements = gSave.chars[gSave.party[n]].grid;
    slots = gSave.chars[gSave.party[n]].gridOpen;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((slots[i] >> j) & 1) {
                if (!(elements[k] & 0x4000)) {
                    SPRT *p = (SPRT *)gPacket;

                    gPacket = (u8 *)(p + 1);
                    setSprt(p);
                    p->u0 = 0xF0;
                    p->v0 = 0xB0;
                    p->x0 = x + i * 4;
                    p->y0 = y + j * 2;
                    p->w = 5;
                    p->h = 3;
                    p->clut = GetClut(0x360, 0xDB);
                    setRGB0(p, col, col >> 8, col >> 16);
                    AddPrim(ot, p);
                }
                k++;
            }
        }
    }
    t = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(t + 1);
    setlen(t, 1);
    t->code[0] = 0xE100020D;
    AddPrim(ot, t);
}

/* Put the boxes and portraits of the party back in their places. */
void menuClearOffsets(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        gMemberX[i] = 0;
        gMemberY[i] = 0;
        gPortraitX[i] = 0;
        gPortraitY[i] = 0;
    }
}

/* Tile the screen with an 8 x 7 grid of 64 x 64 sprites (the menu backdrop), tinted grey by the
 * menu fade level, then queue the texture-page setting they use. */
void menuDrawBackground(u32 *ot) {
    s32 col;
    u8 *c;
    s32 x;
    s32 y;
    SPRT *p;
    DR_TPAGE *m;

    col = 0x808080;
    *(u8 *)&col = *(u8 *)&col * gMenuBrightness / 128;
    c = (u8 *)&col;
    c[1] = c[1] * gMenuBrightness / 128;
    c[2] = c[2] * gMenuBrightness / 128;
    for (y = 0; y < 7; y++) {
        for (x = 0; x < 8; x++) {
            p = (SPRT *)gPacket;
            gPacket = (u8 *)(p + 1);
            p->y0 = y << 6;
            p->x0 = x << 6;
            p->u0 = 0;
            p->v0 = 0x80;
            p->w = 0x40;
            p->h = 0x40;
            p->clut = GetClut(0x380, 0xC0);
            *(s32 *)&p->r0 = col;
            setSprt(p);
            AddPrim(ot, p);
        }
    }
    m = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(m + 1);
    setlen(m, 1);
    m->code[0] = 0xE100020E;
    AddPrim(ot, m);
}

/* The same for a screen 640 pixels wide: tiles of 80 x 64. */
void menuDrawBackgroundWide(u32 *ot) {
    u32 col;
    s32 i, j;
    POLY_FT4 *p;

    col = 0x808080;
    ((u8 *)&col)[0] = ((u8 *)&col)[0] * gMenuBrightness / 128;
    ((u8 *)&col)[1] = ((u8 *)&col)[1] * gMenuBrightness / 128;
    ((u8 *)&col)[2] = ((u8 *)&col)[2] * gMenuBrightness / 128;
    for (j = 0; j < 7; j++) {
        for (i = 0; i < 8; i++) {
            p = (POLY_FT4 *)gPacket;
            gPacket = (u8 *)(p + 1);
            p->x0 = i * 0x50;
            p->y0 = j << 6;
            p->x1 = i * 0x50 + 0x50;
            p->y1 = j << 6;
            p->x2 = i * 0x50;
            p->y2 = (j + 1) << 6;
            p->x3 = i * 0x50 + 0x50;
            p->y3 = (j + 1) << 6;
            p->u0 = 0;
            p->v0 = 0x80;
            p->u1 = 0x40;
            p->v1 = 0x80;
            p->u2 = 0;
            p->u3 = 0x40;
            p->v2 = 0xC0;
            p->v3 = 0xC0;
            p->tpage = 0xE;
            p->clut = GetClut(0x380, 0xC0);
            *(u32 *)&p->r0 = col;
            SetPolyFT4(p);
            AddPrim(ot, p);
        }
    }
}

/* Draw a model in the menu, without turning it. */
void menuDrawModel(s32 x, s32 y, s32 size, Model *model, u32 *ot) {
    VECTOR t;
    SVECTOR rot = {0};
    VECTOR sc = {0xD99, 0x1000, 0x1000};
    CVECTOR col = {0x80, 0x80, 0x80};
    MATRIX m;

    t.vx = x - 0x140;
    t.vy = y - 0xF0;
    t.vz = 0x200;
    sc.vx = sc.vx * size >> 12;
    sc.vy = sc.vy * size >> 12;
    sc.vz = sc.vz * size >> 12;
    RotMatrix(&rot, &m);
    ScaleMatrix(&m, &sc);
    TransMatrix(&m, &t);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    modelSetFlags(model, 2);
    modelSetBlend(model, 3);
    modelSetDepth(model, 0xFE00);
    col.r = col.r * gMenuBrightness / 128;
    col.g = col.g * gMenuBrightness / 128;
    col.b = col.b * gMenuBrightness / 128;
    modelSetColor(model, &col);
    modelDraw(model, ot);
}

/* Draw a model in the menu, turned by rz. */
void menuDrawModelTurned(s32 x, s32 y, s32 size, s32 rz, s32 narrow, s32 anim, Model *model, void *unused, u32 rgb) {
    VECTOR t;
    SVECTOR rot = {0};
    VECTOR sc = {0x1000, 0x1000, 0x1000};
    CVECTOR col = *(CVECTOR *)&rgb;
    MATRIX m;

    t.vx = x - 0x140;
    t.vy = y - 0xF0;
    t.vz = 0x200;
    if (narrow) {
        sc.vx = 0xCCC;
    }
    rot.vz = rz;
    sc.vx = sc.vx * size >> 12;
    sc.vy = sc.vy * size >> 12;
    sc.vz = sc.vz * size >> 12;
    RotMatrix(&rot, &m);
    ScaleMatrix(&m, &sc);
    TransMatrix(&m, &t);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    if (anim) {
        modelSetFlags(model, 2);
    }
    modelSetBlend(model, anim - 1);
    modelSetDepth(model, 0xFE00);
    col.r = col.r * gMenuBrightness / 128;
    col.g = col.g * gMenuBrightness / 128;
    col.b = col.b * gMenuBrightness / 128;
    modelSetColor(model, &col);
    modelDraw(model, gOt + 5);
}

/* Darken the whole screen. */
void menuDarken(s32 amount, u32 *ot) {
    POLY_F4 *p = (POLY_F4 *)gPacket;
    DR_TPAGE *d;

    gPacket = (u8 *)(p + 1);
    setlen(p, 5);
    p->code = 0x28;
    p->x0 = 0;
    p->y0 = 0;
    p->x1 = 0x280;
    p->y1 = 0;
    p->x2 = 0;
    p->y2 = 0x1C0;
    p->x3 = 0x280;
    p->y3 = 0x1C0;
    setRGB0(p, amount, amount, amount);
    SetSemiTrans(p, 1);
    AddPrim(ot, p);
    d = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(d + 1);
    setlen(d, 1);
    d->code[0] = 0xE1000240;
    AddPrim(ot, d);
}

/* The character slot `i` stands for: its link field when that names a real slot (< 50),
 * otherwise `i` itself. */
s32 menuCharacterOf(s32 i) {
    s32 link;

    link = gSave.chars[i].portrait;
    if (link >= 0x32) {
        link = i;
    }
    return link;
}

/* The same, but 50 counts as a portrait too. */
s32 menuPortraitOf(s32 i) {
    s32 v = gSave.chars[i].portrait;

    if (v >= 0x33) {
        v = i;
    }
    return v;
}

/* Start loading the portraits of the party. */
void menuPortraitsLoad(void) {
    fileSetDirectory(9);
    gPortraitFile = memAlloc(0x7220, 0, 6);
    if (menuCharacterOf(gSave.party[0]) != 0 || gPortraitsLoaded != 0) {
        fileLoad(menuCharacterOf(gSave.party[0]) + 0xD, gPortraitFile, 0);
    }
    gPortraitsReady = 0;
}

/* Go on loading the portraits; returns 1 when all are there. */
s32 menuPortraitsLoaded(void) {
    if (gPortraitsReady < gPartyCount) {
        if (filesLoading() == 0) {
            if (menuCharacterOf(gSave.party[gPortraitsReady]) != 0 || gPortraitsLoaded != 0) {
                timToVram(gPortraitFile, 0, gPortraitsReady + 0x1C0, gPortraitsReady * 64 + 0x240, 0);
            }
            gPortraitsReady++;
            if (gPortraitsReady < gPartyCount) {
                if (menuCharacterOf(gSave.party[gPortraitsReady]) != 0 || gPortraitsLoaded != 0) {
                    fileLoad(menuCharacterOf(gSave.party[gPortraitsReady]) + 0xD, gPortraitFile, 0);
                }
            } else {
                memFree(gPortraitFile);
                gPortraitFile = 0;
                gPortraitsLoaded = 1;
            }
        }
    } else {
        return 1;
    }
    return 0;
}

/* A grey frame around one line of a list, two pixels thick. */
void menuDrawLineFrame(s32 x, s32 y, void *ot) {
    LINE_F4 *p;
    LINE_F2 *q;

    p = (LINE_F4 *)gPacket;
    gPacket = (u8 *)(p + 1);
    SetLineF4(p);
    p->x0 = x + 4;
    p->y0 = y;
    p->x1 = x + 0xB1;
    p->y1 = y;
    p->x2 = x + 0xB1;
    p->y2 = y + 0x18;
    p->x3 = x + 4;
    p->y3 = y + 0x18;
    setRGB0(p, 0x80, 0x80, 0x80);
    AddPrim(ot, p);
    q = (LINE_F2 *)gPacket;
    gPacket = (u8 *)(q + 1);
    SetLineF2(q);
    q->x0 = x + 4;
    q->y0 = y;
    q->x1 = x + 4;
    q->y1 = y + 0x18;
    setRGB0(q, 0x80, 0x80, 0x80);
    AddPrim(ot, q);
    p = (LINE_F4 *)gPacket;
    gPacket = (u8 *)(p + 1);
    SetLineF4(p);
    p->x0 = x + 5;
    p->y0 = y + 1;
    p->x1 = x + 0xB0;
    p->y1 = y + 1;
    p->x2 = x + 0xB0;
    p->y2 = y + 0x17;
    p->x3 = x + 5;
    p->y3 = y + 0x17;
    setRGB0(p, 0x80, 0x80, 0x80);
    AddPrim(ot, p);
    q = (LINE_F2 *)gPacket;
    gPacket = (u8 *)(q + 1);
    SetLineF2(q);
    q->x0 = x + 5;
    q->y0 = y + 1;
    q->x1 = x + 5;
    q->y1 = y + 0x17;
    setRGB0(q, 0x80, 0x80, 0x80);
    AddPrim(ot, q);
}

/* Play a sound. */
void menuPlaySound(s32 sound) {
    soundPlay(sound, 0x40, 0x80, 0x7F);
}

/* Play a sound with these voices. */
void menuPlaySoundVoices(s32 sound, s32 voices) {
    soundPlay(sound, voices, 0x80, 0x7F);
}

/* Draw the icon of file n, 32 x 32. */
void cardDrawFileIcon(s32 x, s32 y, s32 n, void *ot, s32 col) {
    s32 u;
    s32 v = 0;
    POLY_FT4 *p;

    if (n >= 8) {
        v = 0x10;
        u = (n - 8) * 16;
    } else {
        u = n * 16;
    }
    p = (POLY_FT4 *)gPacket;
    gPacket += sizeof(POLY_FT4);
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 0x20;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 0x20;
    p->x3 = x + 0x20;
    p->y3 = y + 0x20;
    p->u0 = u + 0x7C;
    p->v0 = v + 0xDF;
    p->u1 = u + 0x8B;
    p->v1 = v + 0xDF;
    p->u2 = u + 0x7C;
    p->v2 = v + 0xEE;
    p->u3 = u + 0x8B;
    p->v3 = v + 0xEE;
    p->tpage = GetTPage(0, 0, 0x340, 0);
    p->clut = GetClut(0x370, n + 0xCF);
    *(s32 *)&p->r0 = col;
    setPolyFT4(p);
    AddPrim(ot, p);
}

/* Read the icon of file num and its palette back from the VRAM. */
void cardReadFileIcon(s32 num, void *icon, void *clut) {
    RECT r;
    s32 y = 0;
    s32 x;

    num++;
    if (num >= 8) {
        y = 0x10;
        x = (num - 8) * 16;
    } else {
        x = num * 16;
    }
    r.x = (x + 0x7C) / 4 + 0x340;
    r.y = y + 0xDF;
    r.w = 4;
    r.h = 16;
    StoreImage2(&r, icon);
    r.x = 0x370;
    r.y = num + 0xCF;
    r.w = 16;
    r.h = 1;
    StoreImage2(&r, clut);
}
