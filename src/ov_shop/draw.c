#include "shop.h"
#include "ov_shop/shop_parts.h"

/* Texts and pictures of the shops. */

typedef struct { s32 w[6]; } Angles;
extern const u8 gFormatStars[], gFormatPlayTime[], gFormatMoney[], gShopFormat3[], gShopFormat3Zeros[];
extern const Angles gShopNeedleAngles;   /* of the needle, for each line */
extern const NumText gShopBlankNumber;

/* Copy one of the four extra letters into the picture of a text. */
void shopExtraLetter(s32 col, u8 *dst, s32 blk) {
    s32 i, *dstWord, *srcWord;

    srcWord = gShopExtraLetters;
    dstWord = (s32 *)(dst + col * 8);
    i = 0;
    srcWord += 0x10;
    srcWord = (s32 *)((u8 *)srcWord + (blk << 7));
    do {
        *dstWord++ = *srcWord++;
        i++;
        *dstWord = *srcWord++;
        dstWord += 15;
    } while (i < 15);
}

/* Draw a letter of the BIOS font (16 x 15) into the picture of a text, with a shadow. */
void shopMakeGlyph(s32 col, u16 *buf, u16 *src) {
    u16 *out, *line;
    s32 i, j, k;

    line = src;
    out = buf + col * 4;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            *out++ = 0;
        }
        out += 28;
    }
    out = buf + col * 4;
    out += 32;
    for (i = 0; i < 15; i++) {
        for (j = 7; j >= 4; j--) {
            k = j + 1;
            *out |= (((*src >> k) & 1) * 2) << ((3 - (j & 3)) * 4);
        }
        out++;
        for (j = 3; j >= 0; j--) {
            k = j + 1;
            *out |= (((*src >> k) & 1) * 2) << ((3 - (j & 3)) * 4);
        }
        out++;
        for (j = 15; j >= 12; j--) {
            k = j + 1;
            if (j == 15) {
                k = 0;
            }
            *out |= (((*src >> k) & 1) * 2) << ((3 - (j & 3)) * 4);
        }
        out++;
        for (j = 11; j >= 8; j--) {
            k = j + 1;
            *out |= (((*src >> k) & 1) * 2) << ((3 - (j & 3)) * 4);
        }
        out += 29;
        src++;
    }
    src = line;
    out = buf + col * 4;
    for (i = 0; i < 15; i++) {
        for (j = 7; j >= 4; j--) {
            *out |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        out++;
        for (j = 3; j >= 0; j--) {
            *out |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        out++;
        for (j = 15; j >= 12; j--) {
            *out |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        out++;
        for (j = 11; j >= 8; j--) {
            *out |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        out += 29;
        src++;
    }
}

/* Upload the colors of the Japanese texts and make those of the grey font. */
void shopLoadPalette(void) {
    u16 clut[0x40];
    RECT r;

    setRECT(&r, 0x310, 0xC8, 4, 1);
    clut[0] = 0;
    clut[1] = 0x5694;
    clut[2] = 0x2529;
    clut[3] = 0x5694;
    LoadImage(&r, clut);
    DrawSync(0);
    shopGreyPalette();
}

/* Width of a name. */
s32 shopNameWidth(u8 *text) {
    s32 w;
    u8 code;
    FontLetter *letter;

    w = 0;
    code = *text;
    if (code != 0) {
        do {
            if ((u8)(code - 0x21) < 0x9D || code == 0xDB) {
                if (code == 0xDB) {
                    letter = (FontLetter *)(gMenuFont->letters[3] + (s32)gMenuFont);
                } else {
                    letter = (FontLetter *)(gMenuFont->letters[*text - 0x21] + (s32)gMenuFont);
                }
                if (letter->pieces != 0) {
                    w += letter->x + letter->w + 1;
                } else {
                    w += 4;
                }
            } else {
                w += 4;
            }
            text++;
            code = *text;
        } while (code != 0);
    }
    return w;
}

/* Copy the font's colors one line down, all grey but the first two. */
void shopGreyPalette(void) {
    RECT rect;
    u16 clut, *src, *dst, *from, *to;
    s32 i, r, g, b;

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
    to = dst;
    from = src;
    for (; i < 16; i++) {
        b = (*from >> 10) & 0x1F;
        g = (*from >> 5) & 0x1F;
        r = *from & 0x1F;
        if (i >= 2) {
            b = 10;
            g = 10;
            r = 10;
        }
        *to = (b << 10) | (g << 5) | r;
        to++;
        from++;
    }
    rect.y++;
    LoadImage(&rect, dst);
    DrawSync(0);
    memFree(src);
    memFree(dst);
}

/* Draw a letter. */
void shopDrawLetter(s32 x, s32 y, FontLetter *letter, void *ot, s32 paletteRow, s32 col) {
    u32 clut = letter->clut;
    POLY_FT4 *poly = (POLY_FT4 *)gPacket;

    gPacket = (u8 *)(poly + 1);
    setXY4(poly, letter->x + x, letter->y + y, letter->w + (letter->x + x), letter->y + y, letter->x + x, letter->h + (letter->y + y), letter->w + (letter->x + x), letter->h + (letter->y + y));
    setUV4(poly, letter->u, letter->v, letter->u + letter->w, letter->v, letter->u, letter->v + letter->h, letter->u + letter->w, letter->v + letter->h);
    *(s32 *)&poly->r0 = col;
    poly->clut = (((clut >> 6) + paletteRow) << 6) | (clut & 0x3F);
    poly->tpage = letter->tpage;
    setPolyFT4(poly);
    AddPrim(ot, poly);
}

/* Draw a name (in the game's own letters); returns its width. */
s32 shopDrawName(u8 *text, s32 x, s32 y, u32 col) {
    u8 *rgb;
    FontLetter *letter;
    s32 w = 0;
    s32 flag = 0;
    s32 t;

    if (col == 0x404041) {
        col = 0x808080;
        flag = 1;
    }
    *(u8 *)&col = (*(u8 *)&col * gShopBrightness) / 128;
    rgb = (u8 *)&col;
    rgb[1] = (rgb[1] * gShopBrightness) / 128;
    rgb[2] = (rgb[2] * gShopBrightness) / 128;
    while (*text != 0) {
        if ((u8)(*text - 0x21) < 0x9D || *text == 0xDB) {
            if (*text == 0xDB) {
                letter = (FontLetter *)(gMenuFont->letters[3] + (u32)gMenuFont);
            } else {
                letter = (FontLetter *)(gMenuFont->letters[*text - 0x21] + (u32)gMenuFont);
            }
            if (letter->pieces != 0) {
                shopDrawLetter(x + w, y, letter, gOt + 4, flag, col);
                t = w + 1;
                w = t + (letter->x + letter->w);
            } else {
                w += 4;
            }
        } else {
            w += 4;
        }
        if (*text >= 0xF1) {
            text++;
        }
        text++;
    }
    return w;
}

/* Width of a text. */
s32 shopTextWidth(const u8 *str) {
    const u8 *next = str;
    FontLetter *letter;
    s32 w = 0;
    s32 g, t;

    while (*next != 0) {
        if (*next == 9) {
            next++;
            w = 0x80;
        } else {
            if (*next != 0xD && *next != 0xA) {
                g = -1;
                if (*next == 0x81 && next[1] == 0x67) {
                    g = 0x5E;
                    next++;
                } else if (*next == 0x81 && next[1] == 0x68) {
                    g = 0x5F;
                    next++;
                } else if (*next == 0x81 && next[1] == 0x9B) {
                    g = 0xA0;
                    next++;
                } else if ((*next == 0x81 && next[1] == 0x7E) || (*next == 0x82 && next[1] == 0x77)) {
                    g = 0x96;
                    next++;
                } else if ((u8)(*next - 0x30) < 10) {
                    g = *next - 0x28;
                } else if ((u8)(*next - 0x41) < 26) {
                    g = *next - 0x2F;
                } else if ((u8)(*next - 0x61) < 26) {
                    g = *next - 0x35;
                } else {
                    switch (*next) {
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
            next++;
        }
    }
    return w;
}

/* Draw a text (ASCII with tabs, line breaks and some signs); returns its width. */
s32 shopDrawText(const u8 *text, s32 x, s32 y, u32 col) {
    u8 *rgb;
    FontLetter *letter;
    s32 w = 0;
    s32 h = 0;
    s32 g, t;

    *(u8 *)&col = (*(u8 *)&col * gShopBrightness) / 128;
    rgb = (u8 *)&col;
    rgb[1] = (rgb[1] * gShopBrightness) / 128;
    rgb[2] = (rgb[2] * gShopBrightness) / 128;
    while (*text != 0) {
        if (*text == 0x20) {
            text++;
            w += 4;
        } else if (*text == 9) {
            text++;
            w += 0x80;
        } else if (*text == 0xD || *text == 0xA) {
            text++;
            w = 0;
            h += 0x12;
        } else {
            g = -1;
            if (*text == 0x81 && text[1] == 0x67) {
                g = 0x5E;
                text++;
            } else if (*text == 0x81 && text[1] == 0x68) {
                g = 0x5F;
                text++;
            } else if (*text == 0x81 && text[1] == 0x9B) {
                g = 0x9F;
                text++;
            } else if ((*text == 0x81 && text[1] == 0x7E) || (*text == 0x82 && text[1] == 0x77)) {
                g = 0x96;
                text++;
            } else if ((u8)(*text - 0x30) < 10) {
                g = *text - 0x28;
            } else if ((u8)(*text - 0x41) < 26) {
                g = *text - 0x2F;
            } else if ((u8)(*text - 0x61) < 26) {
                g = *text - 0x35;
            } else {
                switch (*text) {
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
                    shopDrawLetter(x + w, y + h, letter, gOt + 4, 0, col);
                    t = w + 1;
                    w = t + (letter->x + letter->w);
                } else {
                    w += 4;
                }
            } else {
                w += 4;
            }
            text++;
        }
    }
    return w;
}

/* Upload a Japanese text as a picture; not used, nor are the next four. */
s32 shopUploadText(u8 *text, s32 pos) {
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
    while (*text != 0) {
        if ((s8)*text < 0 || *text == ' ' || (*text >= '0' && *text <= '9')) {
            if (*text == ' ') {
                code = 0x4081;
                text++;
            } else if (*text >= '0' && *text <= '9') {
                code = ((*text++ + 0x1F) << 8) | 0x82;
            } else {
                code = text[0] | (text[1] << 8);
                text += 2;
            }
            code = (code >> 8) | ((code & 0xFF) << 8);
            switch (code) {
            case 0x83BF:
            case 0x83C0:
            case 0x83C1:
            case 0x83C2:
                shopExtraLetter(n & 7, (u8 *)buf, code - 0x83BF);
                break;
            default:
                g = biosFontGet(code);
                shopMakeGlyph((u8)(n & 7), buf, (u16 *)g);
                break;
            }
            n++;
            if (n == 8 || n == 16) {
                setRECT(&r, (n - 8) * 4 + (s32)((u32)x + 0x200), pos * 16, 0x20, 0x10);
                LoadImage(&r, buf);
                DrawSync(0);
            }
        } else {
            text++;
        }
    }
    if (n & 7) {
        i = 8;
        if (n > 8) {
            i = 0x10;
        }
        setRECT(&r, (i - 8) * 4 + (s32)((u32)x + 0x200), pos * 16, 0x20, 0x10);
        LoadImage(&r, buf);
        DrawSync(0);
    }
    DrawSync(0);
    return n;
}

/* Draw n letters of such a picture; not used. */
void shopDrawTiles(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *rgb;
    SPRT_16 *sprite;
    DR_TPAGE *tpage;
    s32 tileU, i;
    u32 page;
    s32 w = 16;
    s32 h = 16;

    *(u8 *)&col = (*(u8 *)&col * gShopBrightness) / 128;
    rgb = (u8 *)&col;
    rgb[1] = (rgb[1] * gShopBrightness) / 128;
    rgb[2] = (rgb[2] * gShopBrightness) / 128;
    tileU = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tileU >> 8) << 6;
    tileU &= 0xFF;
    for (i = 0; i < n; i++) {
        sprite = (SPRT_16 *)gPacket;
        gPacket = (u8 *)(sprite + 1);
        setlen(sprite, 3);
        sprite->code = 0x7C;
        sprite->x0 = x + i * 16;
        sprite->y0 = y;
        sprite->u0 = tileU + i * w;
        sprite->v0 = tile * h;
        sprite->clut = 0x3231;
        setRGB0(sprite, col, col >> 8, col >> 16);
        AddPrim(gOt + 5, sprite);
    }
    tpage = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(tpage + 1);
    setlen(tpage, 1);
    tpage->code[0] = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim(gOt + 5, tpage);
}

/* Draw n letters of the first one, number sel in another color; not used. */
void shopDrawTilesSel(s32 x, s32 y, s32 n, s32 sel) {
    SPRT_16 *sprite;
    DR_TPAGE *tpage;
    s32 i, tileU, tile;
    u32 page, col;
    s32 w = 16;
    s32 h = 16;

    i = 0;
    tileU = (i >> 4) << 7;
    page = (tileU >> 8) << 6;
    tileU &= 0xFF;
    tile = 0;
    for (; i < n; i++) {
        col = 0x808080;
        if (i == sel) {
            col = 0x4E77;
        }
        *(u8 *)&col = (*(u8 *)&col * gShopBrightness) / 128;
        ((u8 *)&col)[1] = (((u8 *)&col)[1] * gShopBrightness) / 128;
        ((u8 *)&col)[2] = (((u8 *)&col)[2] * gShopBrightness) / 128;
        sprite = (SPRT_16 *)gPacket;
        gPacket = (u8 *)(sprite + 1);
        setlen(sprite, 3);
        sprite->code = 0x7C;
        sprite->x0 = x + i * 16;
        sprite->y0 = y;
        sprite->u0 = tileU + i * w;
        sprite->v0 = tileU * h;
        sprite->clut = 0x3231;
        setRGB0(sprite, col, col >> 8, col >> 16);
        AddPrim(gOt + 5, sprite);
    }
    tpage = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(tpage + 1);
    setlen(tpage, 1);
    tpage->code[0] = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim(gOt + 5, tpage);
}

/* Draw one letter of it; not used. */
void shopDrawTile(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *rgb;
    SPRT_16 *sprite;
    DR_TPAGE *tpage;
    s32 tileU;
    u32 page;

    *(u8 *)&col = (*(u8 *)&col * gShopBrightness) / 128;
    rgb = (u8 *)&col;
    rgb[1] = (rgb[1] * gShopBrightness) / 128;
    rgb[2] = (rgb[2] * gShopBrightness) / 128;
    tileU = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tileU >> 8) << 6;
    tileU &= 0xFF;
    sprite = (SPRT_16 *)gPacket;
    gPacket = (u8 *)(sprite + 1);
    setlen(sprite, 3);
    sprite->code = 0x7C;
    sprite->x0 = x;
    sprite->y0 = y;
    sprite->u0 = n * 16 + tileU;
    sprite->v0 = tile * 16;
    sprite->clut = 0x3231;
    setRGB0(sprite, col, col >> 8, col >> 16);
    AddPrim(gOt + 5, sprite);
    tpage = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(tpage + 1);
    setlen(tpage, 1);
    tpage->code[0] = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim(gOt + 5, tpage);
}

/* From the game's own letters to Shift-JIS; not used. */
void shopTextToSjis(u8 *dst, u8 *src) {
    s32 letter;

    while (*src != 0) {
        letter = *src++;
        if (letter >= 0x20) {
            if (letter >= 0xF8) {
                letter = *src++ + ((letter - 0xF7) << 8);
            }
            letter -= 0x20;
            *dst++ = gShopSjisCodes[letter * 2];
            *dst = gShopSjisCodes[letter * 2 + 1];
        } else {
            *dst++ = 0x81;
            *dst = 0x40;
        }
        dst++;
    }
    *dst = 0;
}

/* Draw digits, 12 pixels each. */
void shopDrawDigits(s32 x, s32 y, u8 *text, void *ot, s32 col) {
    u8 *rgb;
    s32 digit;

    *(u8 *)&col = (*(u8 *)&col * gShopBrightness) / 128;
    rgb = (u8 *)&col;
    rgb[1] = (rgb[1] * gShopBrightness) / 128;
    rgb[2] = (rgb[2] * gShopBrightness) / 128;
    for (; *text != 0; text++, x += 12) {
        if (*text >= '0' && *text <= '9') {
            digit = 0;
            if (*text != '0') {
                digit = *text - '0';
            }
            shapeDraw(x, y, gShopWindowParts[0], digit + 9, ot, 0, col);
        }
    }
}

/* The same in white. */
void shopDrawDigitsWhite(s32 x, s32 y, u8 *text, void *ot) {
    shopDrawDigits(x, y, text, ot, 0x808080);
}

/* Draw small digits, commas and colons, 8 pixels each. */
void shopDrawSmallDigits(s32 x, s32 y, u8 *text, s32 col, void *ot) {
    u8 *rgb;
    s32 letter, glyph;

    *(u8 *)&col = (*(u8 *)&col * gShopBrightness) / 128;
    rgb = (u8 *)&col;
    rgb[1] = (rgb[1] * gShopBrightness) / 128;
    rgb[2] = (rgb[2] * gShopBrightness) / 128;
    letter = *text;
    if (letter != 0) {
        do {
            if ((u32)(letter - '0') < 11 || letter == ',') {
                if ((u8)letter == '0') {
                    glyph = 0;
                } else if ((u8)letter == ':') {
                    glyph = 14;
                } else if ((u8)letter == ',') {
                    glyph = 11;
                } else {
                    glyph = *text - '0';
                }
                shapeDraw(x, y, gShopWindowParts[0], glyph + 0x15, ot, 0, col);
            }
            text++;
            letter = *text;
            x += 8;
        } while (letter != 0);
    }
}

/* The same in white. */
void shopDrawSmallDigitsWhite(s32 x, s32 y, u8 *text, void *ot) {
    shopDrawSmallDigits(x, y, text, 0x808080, ot);
}

/* Draw digits with the font's letters. */
void shopDrawFontDigits(s32 x, s32 y, u8 *text, void *w, s32 color) {
    s32 n = 0;
    FontLetter *letter;
    CVECTOR *rgb;
    s32 t;

    *(u8 *)&color = (*(u8 *)&color * gShopBrightness) / 128;
    rgb = (CVECTOR *)&color;
    rgb->g = (rgb->g * gShopBrightness) / 128;
    rgb->b = (rgb->b * gShopBrightness) / 128;
    while (*text != 0) {
        if (*text >= '0' && *text <= '9') {
            letter = (FontLetter *)(gMenuFont->letters[*text - 0x29] + (s32)gMenuFont);
            shopDrawLetter(x + n + 4, y, letter, gOt + 5, 0, color);
            t = n + 2;
            n = t + (letter->x + letter->w);
        } else {
            n += 9;
        }
        text++;
    }
}

/* A text of a table in the archive, table 1: name of a character. */
u8 *shopArchiveText(s32 table, s32 number) {
    u8 *base = gTextArchive;
    u8 *t;

    if (table == 1) {
        return gSave.names[0].b + number * 16;
    }
    t = base + ((s32 *)base)[table + 1];
    return t + ((u16 *)t)[number];
}

/* Message n. */
u8 *shopMessage(void *messages, s32 n) {
    return (u8 *)messages + ((u16 *)messages)[n];
}

/* Draw a window part. */
void shopDrawPart(s32 x, s32 y, void *parts, s32 n, void *ot, s32 blend, s32 col) {
    u8 *rgb;

    *(u8 *)&col = (*(u8 *)&col * gShopBrightness) / 128;
    rgb = (u8 *)&col;
    rgb[1] = (rgb[1] * gShopBrightness) / 128;
    rgb[2] = (rgb[2] * gShopBrightness) / 128;
    shapeDraw(x, y, parts, n, ot, blend, col);
}

/* Draw the cursor; lit: it glows. */
void shopDrawCursor(s32 x, s32 y, s32 flag, void *ot) {
    POLY_F3 *poly = (POLY_F3 *)gPacket;

    gPacket = (u8 *)(poly + 1);
    setPolyF3(poly);
    poly->x0 = x;
    poly->y0 = y;
    poly->x1 = x;
    poly->y1 = y + 0xC;
    poly->x2 = x + 0x17;
    poly->y2 = y + 6;
    if (flag != 0) {
        setRGB0(poly, gShopCursorRed, gShopCursorRed - 0x80, gShopCursorRed - 0x80);
        if (gShopCursorRed > 0xF0) {
            gShopCursorRedStep = -1;
        } else if (gShopCursorRed < 0x90) {
            gShopCursorRedStep = 1;
        }
        gShopCursorRed += gShopCursorRedStep * 2;
    } else {
        setRGB0(poly, 0x80, 0, 0);
    }
    AddPrim(ot, poly);
}

/* The second byte of a color. */
static __inline__ u8 ColG(u32 color) {
    return color >> 8;
}

/* The third byte of a color. */
static __inline__ u8 ColB(u32 color) {
    return color >> 16;
}

/* Draw a large portrait (0x80 x 0xE0 pixels), in the order b, g, r; not used. */
void shopDrawPortrait(s32 i, s32 x, s32 y, void *ot, u32 color) {
    CVECTOR *rgb;
    SPRT *left, *right;
    DR_TPAGE *tpage;
    s32 k = i;
    u8 r, g, b;

    ((CVECTOR *)&color)->r = (((CVECTOR *)&color)->r * gShopBrightness) / 128;
    rgb = (CVECTOR *)&color;
    rgb->g = (rgb->g * gShopBrightness) / 128;
    rgb->b = (rgb->b * gShopBrightness) / 128;
    if (i >= 3) {
        k = i - 3;
        i = 1;
    }
    x += gShopPortraitX[i];
    y += gShopPortraitY[i];
    left = (SPRT *)gPacket;
    right = left + 1;
    gPacket = (u8 *)(left + 2);
    setSprt(left);
    setSprt(right);
    left->x0 = x;
    left->y0 = y;
    right->x0 = x;
    right->y0 = y + 0xE0;
    left->u0 = 0;
    left->v0 = 0;
    right->u0 = 0x40;
    right->v0 = 0;
    left->w = 0x40;
    r = ColB(color);
    g = ColG(color);
    b = color;
    left->h = 0xE0;
    right->w = 0x40;
    right->h = 0xE0;
    setRGB0(left, r, g, b);
    setRGB0(right, r, g, b);
    left->clut = (k + 0x1C0) << 6;
    right->clut = (k + 0x1C0) << 6;
    AddPrim(ot, left);
    AddPrim(ot, right);
    tpage = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(tpage + 1);
    setlen(tpage, 1);
    tpage->code[0] = (((i * 64 + 0x240) & 0x3FF) >> 6) | 0xE1000280;
    AddPrim(ot, tpage);
}

/* Draw the needle. */
void shopDrawNeedle(s32 x, s32 y, s16 angle, void *ot) {
    shopDrawModel(x, y, 0x1000, angle, 0, 0, gShopNeedle, ot, 0x707070);
}

/* The column on the right: parts & 1: buy or sell with the needle on a line, parts & 4: two numbers, time and money. */
void shopDrawColumn(s32 line, void *pri, s32 parts) {
    Angles angles = gShopNeedleAngles;
    u8 buf[0x10];
    u8 textLow[8];
    u8 textMid[8];
    u8 textHigh[8];
    s32 shopBrightness = gShopBrightness;
    s32 i, y, base, cnt, col, sec, min, hours, low, mid, high;

    if (parts & 1) {
        if (line != gShopNeedleLine) {
            y = ((angles.w[line] - gShopNeedleAngle) / 10) * gShopNeedleSteps + gShopNeedleAngle;
            gShopNeedleAngle = y;
            if (gShopNeedleSteps < 10) {
                gShopNeedleSteps++;
            } else {
                gShopNeedleSteps = 0;
                gShopNeedleLine = line;
            }
        } else {
            y = angles.w[line];
        }
        shopDrawOrnament(0x1BE, 0x16F, 0x800, pri);
        if (gColumnIsActive == 0) {
            gShopBrightness = 0x40;
        }
        base = 0x89;
        cnt = 2;
        shopDrawPart(0x1BE, 0x16F, gShopWindowParts[0], 0x88, pri, 0, 0x808080);
        shopDrawNeedle(0x1BE, 0x16F, (s16)y, gOt + 4);
        for (i = 0; i < cnt; i++) {
            col = 0x808080;
            if (i == line) {
                col = 0x4E77;
            }
            shopDrawPart(0x1BE, 0x16F, gShopWindowParts[0], base + i, pri, 0, col);
        }
        gShopBrightness = shopBrightness;
    }
    if (parts & 4) {
        shopDrawPart(0x1E, 0x186, gShopWindowParts[0], 6, pri, 0, 0x808080);
        formatText(buf, gFormatStars, ((s16)gSave.summonStars < 100) ? ((s16)gSave.summonStars) : (99));
        shopDrawDigitsWhite(0x2C, 0x188, buf, pri);
        shopDrawPart(0x42, 0x188, gShopWindowParts[0], 0x13, pri, 0, 0x808080);
        formatText(buf, gFormatStars, ((s16)gSave.stars < 100) ? ((s16)gSave.stars) : (99));
        shopDrawDigitsWhite(0x4E, 0x188, buf, pri);
        sec = (u32)gPlayTime / 60;
        min = sec / 60;
        sec = sec % 60;
        hours = min / 60;
        min = min % 60;
        shopDrawPart(0x74, 0x17E, gShopWindowParts[0], 0x24, pri, 0, 0x808080);
        formatText(buf, gFormatPlayTime, hours, min, sec);
        shopDrawSmallDigitsWhite(0x94, 0x17E, buf, pri);
        formatText(buf, gFormatMoney, gSave.money);
        low = gSave.money % 1000;
        mid = (gSave.money / 1000) % 1000;
        high = (gSave.money / 1000 / 1000) % 1000;
        *(NumText *)buf = gShopBlankNumber;
        if (mid == 0 && high == 0) {
            formatText(textLow, gShopFormat3, low);
        } else {
            formatText(textLow, gShopFormat3Zeros, low);
        }
        if (high == 0) {
            formatText(textMid, gShopFormat3, mid);
        } else {
            formatText(textMid, gShopFormat3Zeros, mid);
        }
        formatText(textHigh, gShopFormat3, high);
        buf[8] = textLow[0];
        buf[9] = textLow[1];
        buf[0xA] = textLow[2];
        if (mid > 0 || high > 0) {
            buf[4] = textMid[0];
            buf[5] = textMid[1];
            buf[6] = textMid[2];
            buf[7] = ',';
            if (high > 0) {
                buf[0] = textHigh[0];
                buf[1] = textHigh[1];
                buf[2] = textHigh[2];
                buf[3] = ',';
            }
        }
        shopDrawSmallDigitsWhite(0x7C, 0x190, buf, pri);
        shopDrawPart(0xD4, 0x190, gShopWindowParts[0], 0x21, pri, 0, 0x808080);
    }
}

/* The same with the three lines of the smith; page 0: what to do, 1: the kinds of item. */
void smithDrawColumn(s32 line, s32 page, void *pri, s32 parts) {
    Angles angles = gShopNeedleAngles;
    u8 buf[0x10];
    u8 textLow[8];
    u8 textMid[8];
    u8 textHigh[8];
    s32 shopBrightness = gShopBrightness;
    s32 i, y, col, base, cnt, hours, min, sec, low, mid, high, n;

    if (parts & 1) {
        if (line != gSmithNeedleLine) {
            n = (angles.w[line] - gSmithNeedleAngle) / 10;
            y = n * gSmithNeedleSteps + gSmithNeedleAngle;
            gSmithNeedleAngle = y;
            if (gSmithNeedleSteps < 10) {
                gSmithNeedleSteps++;
            } else {
                gSmithNeedleSteps = 0;
                gSmithNeedleLine = line;
            }
        } else {
            y = angles.w[line];
        }
        shopDrawOrnament(0x1BE, 0x16F, 0x800, pri);
        if (gColumnIsActive == 0) {
            gShopBrightness = 0x40;
        }
        base = 0x97;
        cnt = 3;
        if (page == 0) {
            base = 0x94;
        }
        shopDrawPart(0x1BE, 0x16F, gShopWindowParts[0], 0x8B, pri, 0, 0x808080);
        shopDrawNeedle(0x1BE, 0x16F, (s16)y, gOt + 4);
        for (i = 0; i < cnt; i++) {
            col = 0x808080;
            if (i == line) {
                col = 0x4E77;
            }
            shopDrawPart(0x1BE, 0x16F, gShopWindowParts[0], base + i, pri, 0, col);
        }
        gShopBrightness = shopBrightness;
    }
    if (parts & 4) {
        shopDrawPart(0x1E, 0x186, gShopWindowParts[0], 6, pri, 0, 0x808080);
        formatText(buf, gFormatStars, ((s16)gSave.summonStars < 100) ? ((s16)gSave.summonStars) : (99));
        shopDrawDigitsWhite(0x2C, 0x188, buf, pri);
        shopDrawPart(0x42, 0x188, gShopWindowParts[0], 0x13, pri, 0, 0x808080);
        formatText(buf, gFormatStars, ((s16)gSave.stars < 100) ? ((s16)gSave.stars) : (99));
        shopDrawDigitsWhite(0x4E, 0x188, buf, pri);
        sec = (u32)gPlayTime / 60;
        min = sec / 60;
        sec = sec % 60;
        hours = min / 60;
        min = min % 60;
        shopDrawPart(0x74, 0x17E, gShopWindowParts[0], 0x24, pri, 0, 0x808080);
        formatText(buf, gFormatPlayTime, hours, min, sec);
        shopDrawSmallDigitsWhite(0x94, 0x17E, buf, pri);
        formatText(buf, gFormatMoney, gSave.money);
        low = gSave.money % 1000;
        mid = (gSave.money / 1000) % 1000;
        high = (gSave.money / 1000 / 1000) % 1000;
        *(NumText *)buf = gShopBlankNumber;
        if (mid == 0 && high == 0) {
            formatText(textLow, gShopFormat3, low);
        } else {
            formatText(textLow, gShopFormat3Zeros, low);
        }
        if (high == 0) {
            formatText(textMid, gShopFormat3, mid);
        } else {
            formatText(textMid, gShopFormat3Zeros, mid);
        }
        formatText(textHigh, gShopFormat3, high);
        buf[8] = textLow[0];
        buf[9] = textLow[1];
        buf[0xA] = textLow[2];
        if (mid > 0 || high > 0) {
            buf[4] = textMid[0];
            buf[5] = textMid[1];
            buf[6] = textMid[2];
            buf[7] = ',';
            if (high > 0) {
                buf[0] = textHigh[0];
                buf[1] = textHigh[1];
                buf[2] = textHigh[2];
                buf[3] = ',';
            }
        }
        shopDrawSmallDigitsWhite(0x7C, 0x190, buf, pri);
        shopDrawPart(0xD4, 0x190, gShopWindowParts[0], 0x21, pri, 0, 0x808080);
    }
}

/* Draw the background. */
void shopDrawBackground(void *ot) {
    u32 col;
    s32 i, j;
    SPRT *sprite;
    DR_TPAGE *t;

    col = 0x808080;
    ((u8 *)&col)[0] = (((u8 *)&col)[0] * gShopBrightness) / 128;
    ((u8 *)&col)[1] = (((u8 *)&col)[1] * gShopBrightness) / 128;
    ((u8 *)&col)[2] = (((u8 *)&col)[2] * gShopBrightness) / 128;
    for (j = 0; j < 7; j++) {
        for (i = 0; i < 8; i++) {
            sprite = (SPRT *)gPacket;
            gPacket = (u8 *)(sprite + 1);
            sprite->y0 = j << 6;
            sprite->x0 = i << 6;
            sprite->u0 = 0;
            sprite->v0 = 0x80;
            sprite->w = 0x40;
            sprite->h = 0x40;
            sprite->clut = GetClut(0x380, 0xC0);
            *(u32 *)&sprite->r0 = col;
            setSprt(sprite);
            AddPrim(ot, sprite);
        }
    }
    t = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(t + 1);
    setlen(t, 1);
    t->code[0] = 0xE100020E;
    AddPrim(ot, t);
}

const Angles gShopNeedleAngles = { -0x3C0, -0x44C, -0x4E0 };

const u8 gFormatStars[] = "%2d";

const u8 gFormatPlayTime[] = "%03d:%02d:%02d";

const u8 gFormatMoney[] = "%9d";

const NumText gShopBlankNumber = { "           " };

const u8 gShopFormat3[] = "%3d";

const u8 gShopFormat3Zeros[] = "%03d";

/* Draw the ornament. */
void shopDrawOrnament(s32 x, s32 y, s32 size, void *ot) {
    VECTOR t;
    SVECTOR rot = { 0 };
    VECTOR scale = { 0xD99, 0x1000, 0x1000 };
    CVECTOR col = { 0x80, 0x80, 0x80 };
    MATRIX matrix;

    t.vx = x - 0x140;
    t.vy = y - 0xF0;
    t.vz = 0x200;
    scale.vx = (scale.vx * size) >> 12;
    scale.vy = (scale.vy * size) >> 12;
    scale.vz = (scale.vz * size) >> 12;
    RotMatrix(&rot, &matrix);
    ScaleMatrix(&matrix, &scale);
    TransMatrix(&matrix, &t);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    modelSetFlags(gShopOrnament, 2);
    modelSetBlend(gShopOrnament, 3);
    modelSetDepth(gShopOrnament, 0xFE00);
    col.r = (col.r * gShopBrightness) / 128;
    col.g = (col.g * gShopBrightness) / 128;
    col.b = (col.b * gShopBrightness) / 128;
    modelSetColor(gShopOrnament, &col);
    modelDraw(gShopOrnament, ot);
}

/* Draw a model at a place of the screen. */
void shopDrawModel(s32 x, s32 y, s32 size, s32 turn, s32 narrow, s32 anim, Model *model, void *unused, u32 rgb) {
    VECTOR t;
    SVECTOR rot = { 0 };
    VECTOR scale = { 0x1000, 0x1000, 0x1000 };
    CVECTOR col = *(CVECTOR *)&rgb;
    MATRIX matrix;

    t.vx = x - 0x140;
    t.vy = y - 0xF0;
    t.vz = 0x200;
    if (narrow) {
        scale.vx = 0xCCC;
    }
    rot.vz = turn;
    scale.vx = (scale.vx * size) >> 12;
    scale.vy = (scale.vy * size) >> 12;
    scale.vz = (scale.vz * size) >> 12;
    RotMatrix(&rot, &matrix);
    ScaleMatrix(&matrix, &scale);
    TransMatrix(&matrix, &t);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    if (anim) {
        modelSetFlags(model, 2);
    }
    modelSetBlend(model, anim - 1);
    modelSetDepth(model, 0xFE00);
    col.r = (col.r * gShopBrightness) / 128;
    col.g = (col.g * gShopBrightness) / 128;
    col.b = (col.b * gShopBrightness) / 128;
    modelSetColor(model, &col);
    modelDraw(model, gOt + 5);
}

const s32 D_801DFpadF0F8 = 0;

/* Upload a large picture (file n + 0xD); not used. */
void shopLoadPicture(s32 n) {
    void *buf;

    fileSetDirectory(9);
    buf = memAlloc(0x7220, 0, 6);
    fileLoad(n + 0xD, buf, 0);
    filesWait(0);
    gShopUploading = 1;
    timToVram(buf, 0, 0x1C2, 0x2C0, 0);
    DrawSync(0);
    gShopUploading = 0;
    memFree(buf);
}

/* Play a sound. */
void shopSound(s32 sound) {
    soundPlay(sound, 0x40, 0x80, 0x7F);
}

/* Play a sound with these voices; not used. */
void shopSoundVoices(s32 sound, s32 voices) {
    soundPlay(sound, voices, 0x80, 0x7F);
}
