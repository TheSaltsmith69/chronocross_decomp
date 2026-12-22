#include "common.h"

/* Size of the buffer needed for a text; newlines round up to 16 characters. */
s32 func_801D2804(u8 *s) {
    s32 n = 0;
    s32 m;

    while (*s != 0 && n < 0x100) {
        if (*s == 10) {
            n = (n / 16 + 1) * 16;
            s++;
        } else {
            if ((u8)(*s + 0x7F) < 0x18) {
                s += 2;
            } else {
                s++;
            }
            n++;
        }
    }
    if (n < 0x10) {
        m = n * 32;
    } else {
        m = ((n - 1) / 16 + 1) * 512;
    }
    return (m + 0x10) * 4;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D28B0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D2DB4);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D2EE4);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D3174);

extern s32 D_801F3184_hm38CC asm("D_801F3184"); extern volatile s32 D_801F31AC_hm38CC asm("D_801F31AC"); extern s32 D_801F31B0_hm38CC asm("D_801F31B0"); extern u8 *D_801F405C_hm38CC asm("D_801F405C"); extern s32 D_801F31B8_hm38CC asm("D_801F31B8"); extern u8 D_8007EE88_hm38CC[] asm("D_8007EE88");
s32 DrawSync_hm38CC(s32) asm("DrawSync"); s32 GetODE_hm38CC(void) asm("GetODE"); void PutDispEnv_hm38CC(u8 *) asm("PutDispEnv"); void PutDrawEnv_hm38CC(u8 *) asm("PutDrawEnv"); void DrawOTag_hm38CC(u8 *) asm("DrawOTag"); s32 VSync_hm38CC(s32) asm("VSync");
void func_801D38CC(void) { s32 o; if (D_801F3184_hm38CC != 0) { D_801F31AC_hm38CC = 0; return; } if (DrawSync_hm38CC(1) != 0) return; do { o = GetODE_hm38CC(); } while (D_801F31B0_hm38CC == o); D_801F31B0_hm38CC = o; PutDispEnv_hm38CC(D_801F405C_hm38CC + 0x5C); PutDrawEnv_hm38CC(D_801F405C_hm38CC); if (D_801F31AC_hm38CC != 0) { DrawOTag_hm38CC(D_801F405C_hm38CC + 0x86C); D_801F31B8_hm38CC = VSync_hm38CC(1); D_801F31AC_hm38CC = 0; } else { DrawOTag_hm38CC(D_801F405C_hm38CC == D_8007EE88_hm38CC ? D_8007EE88_hm38CC + 0x48FC : D_8007EE88_hm38CC + 0x86C); D_801F31B8_hm38CC = VSync_hm38CC(1); } }

extern s32 D_801F4078_hm39C0 asm("D_801F4078"); extern volatile s32 D_801F31B0_hm39C0 asm("D_801F31B0"); void func_801D38CC_hm39C0(void) asm("func_801D38CC");
s32 VSync_hm39C0(s32) asm("VSync"); s32 GetODE_hm39C0(void) asm("GetODE"); void func_8003F920_hm39C0(s32 *) asm("func_8003F920");
void func_801D39C0(void) { D_801F4078_hm39C0 = (s32)func_801D38CC_hm39C0; VSync_hm39C0(0); D_801F31B0_hm39C0 = GetODE_hm39C0() == 0; func_8003F920_hm39C0(&D_801F4078_hm39C0); }

s32 VSync_b15(s32) asm("VSync");
s32 func_8003F8C4_b15(s32 *) asm("func_8003F8C4");
extern s32 D_801F4078_b15 asm("D_801F4078");

void func_801D3A18(void) {
    VSync_b15(0);
    func_8003F8C4_b15(&D_801F4078_b15);
}

s32 VSync_b16(s32) asm("VSync");
extern s32 D_801F31B4_b16 asm("D_801F31B4");
extern s32 D_801F31B8_b16 asm("D_801F31B8");

void func_801D3A44(void) {
    D_801F31B4_b16 = VSync_b16(1) - D_801F31B8_b16;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D3A74);

void func_801D3F7C(void) {
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } SP_3F84;
typedef struct { u32 tag; u32 code; } DT_3F84;
extern u8 *D_1F800014_hm3F84 asm("D_1F800014"); extern u8 *D_8007EE0C_hm3F84 asm("D_8007EE0C"); void AddPrim_hm3F84(void *, void *) asm("AddPrim"); u16 GetClut_hm3F84(s32, s32) asm("GetClut");
#define GTP(tp, abr, x, y) ((((tp) & 0x3) << 7) | (((abr) & 0x3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3ff) >> 6) | (((y) & 0x200) << 2))
void func_801D3F84(void) { s32 i, j; SP_3F84 *p; DT_3F84 *t; for (j = 0; j < 2; j++) { for (i = 0; i < 5; i++) { p = (SP_3F84 *)D_1F800014_hm3F84; D_1F800014_hm3F84 = (u8 *)(p + 1); if (j <= 0) { p->x0 = i << 7; p->y0 = 0; p->w = 0x80; p->h = 0x100; p->clut = GetClut_hm3F84(0x280, 0x1FE); } else { p->x0 = i << 7; p->y0 = 0x100; p->w = 0x80; p->h = 0xC0; p->clut = GetClut_hm3F84(0x280, 0x1FF); } ((u8 *)p)[3] = 4; p->u0 = 0; p->v0 = 0; p->r0 = 0x80; p->g0 = 0x80; p->b0 = 0x80; p->code = 0x64; AddPrim_hm3F84(D_8007EE0C_hm3F84 + 0x28, p); t = (DT_3F84 *)D_1F800014_hm3F84; D_1F800014_hm3F84 = (u8 *)(t + 1); ((u8 *)t)[3] = 1; t->code = 0xE1000000 | GTP(1, 0, (i << 6) + 0x280, j << 8); AddPrim_hm3F84(D_8007EE0C_hm3F84 + 0x28, t); } } }
#undef GTP

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } SP_4108;
typedef struct { u32 tag; u32 code; } DT_4108;
typedef struct { u8 pad[0x14]; u8 *prim; } SC_4108;
extern u8 *D_8007EE0C_hm4108 asm("D_8007EE0C"); u16 GetClut_hm4108(s32, s32) asm("GetClut"); void AddPrim_hm4108(void *, void *) asm("AddPrim");
#define GTP(tp, abr, x, y) ((((tp) & 0x3) << 7) | (((abr) & 0x3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3ff) >> 6) | (((y) & 0x200) << 2))
void func_801D4108(s32 x, s32 y, s32 k) { SP_4108 *p; DT_4108 *t; s32 hi = 0; if (k >= 8) { hi = 1; k -= 8; } p = (SP_4108 *)((SC_4108 *)0x1F800000)->prim; ((SC_4108 *)0x1F800000)->prim = (u8 *)(p + 1); p->w = 0x100; p->h = 0x20; p->x0 = x; p->y0 = y; p->u0 = 0; p->v0 = k << 5; p->clut = GetClut_hm4108(0, 0x1F8); p->r0 = 0x80; p->g0 = 0x80; p->b0 = 0x80; ((u8 *)p)[3] = 4; p->code = 0x64; AddPrim_hm4108(D_8007EE0C_hm4108 + 0x24, p); t = (DT_4108 *)((SC_4108 *)0x1F800000)->prim; ((SC_4108 *)0x1F800000)->prim = (u8 *)(t + 1); ((u8 *)t)[3] = 1; t->code = 0xE1000000 | 0x200 | (GTP(0, 0, 0x3C0, hi << 8) & 0x9FF); AddPrim_hm4108(D_8007EE0C_hm4108 + 0x24, t); }
#undef GTP

void func_801D4108_hm420C(s32, s32, s32) asm("func_801D4108");
void func_801D420C(s32 a0, s32 a1) { s32 i; s32 v; for (i = 0; i < 2; i++) { if (i == a0) v = i * 2 + 1; else v = i * 2; func_801D4108_hm420C(0, i * 0x20 + 0x10E, v + a1 * 4); } }

s32 func_801D4108_b17(s32, s32, s32) asm("func_801D4108");
s32 func_801D420C_b17(s32, s32) asm("func_801D420C");

void func_801D427C(s32 arg0) {
    func_801D4108_b17(0x13A, 0xC8, 8);
    func_801D4108_b17(0x23A, 0xC8, 9);
    func_801D420C_b17(arg0, 1);
}

void LoadImage_hm42C8(void *, void *) asm("LoadImage"); s32 DrawSync_hm42C8(s32) asm("DrawSync");
void func_801D42C8(s32 *t) { u8 pad[8]; u8 *p = (u8 *)(t + 2); if (t[1] & 8) { p += t[2]; LoadImage_hm42C8(t + 3, t + 5); DrawSync_hm42C8(0); } t = (s32 *)p; LoadImage_hm42C8(t + 1, t + 3); DrawSync_hm42C8(0); }

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D4330);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D4460);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D4BE4);

/* near-twin of func_801DC3CC (0 immediates changed) */
extern s32 *D_801DFE80_801DC3CC_1F4060_b734 asm("D_801F4060");
/* Copies 15 rows of 8 bytes from block `blk` of the buffer at D_801F4060 (+0x40) into a 64-byte
 * stride destination, starting at column `col`. */
void func_801D4EC8(s32 col, u8 *dst, s32 blk) {
    s32 i;
    s32 *d;
    s32 *s;

    s = D_801DFE80_801DC3CC_1F4060_b734;
    d = (s32 *)(dst + col * 8);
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
void func_801D4F1C(s32 col, u16 *buf, u16 *src) {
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

/* near-twin of func_801D451C (0 immediates changed) */
typedef struct { s16 x, y, w, h; } Rect_c;
void LoadImage_c_b0_b703(Rect_c *, u16 *) asm("LoadImage");
s32 DrawSync_c_b0_b703(s32) asm("DrawSync");
void func_801D3C94_c_b0_1D54F8_b703(void) asm("func_801D54F8");
/* Upload a 4-colour CLUT to (0x310, 0xC8) and redraw. */
void func_801D51A4(void) {
    u16 clut[64];
    Rect_c r;

    r.x = 0x310;
    r.y = 0xC8;
    r.w = 4;
    r.h = 1;
    clut[0] = 0;
    clut[1] = 0x5694;
    clut[2] = 0x2529;
    clut[3] = 0x5694;
    LoadImage_c_b0_b703(&r, clut);
    DrawSync_c_b0_b703(0);
    func_801D3C94_c_b0_1D54F8_b703();
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D5210);

/* near-twin of func_801DC714 (0 immediates changed) */
typedef struct { u16 ofs; u8 pad2[2]; s16 w; u8 pad6[6]; u8 adv; } Glyph_801DC714;
typedef struct { u8 pad0[0xC]; u16 tbl[1]; } Font_801DC714;
extern Font_801DC714 *D_800E6908_801DC714_b736 asm("D_800E6908");
/* Pixel width of a text string: printable characters (0x21..0xBD) and 0xDB use their glyph's
 * widths plus one; anything else (or a glyph with no data) counts 4. */
s32 func_801D5440(u8 *s) {
    s32 w;
    u8 c;
    Glyph_801DC714 *g;

    w = 0;
    c = *s;
    if (c != 0) {
        do {
            if ((u8)(c - 0x21) < 0x9D || c == 0xDB) {
                if (c == 0xDB) {
                    g = (Glyph_801DC714 *)(D_800E6908_801DC714_b736->tbl[3] + (s32)D_800E6908_801DC714_b736);
                } else {
                    g = (Glyph_801DC714 *)(D_800E6908_801DC714_b736->tbl[*s - 0x21] + (s32)D_800E6908_801DC714_b736);
                }
                if (g->ofs != 0) {
                    w += g->w + g->adv + 1;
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

typedef struct { s16 x, y, w, h; } Rect_i;
extern s32 D_800E6908_i asm("D_800E6908");
u16 *func_8003D8F4_i(s32, s32, s32) asm("func_8003D8F4");
void func_8003D504_i(void *) asm("func_8003D504");
s32 StoreImage_i(Rect_i *, u16 *) asm("StoreImage");
s32 LoadImage_i(Rect_i *, u16 *) asm("LoadImage");
s32 DrawSync_i(s32) asm("DrawSync");

/* Read the current model's 16-entry CLUT back from VRAM and write a copy one line below it in
 * which every entry past the first two is flattened to grey (10, 10, 10). */
void func_801D54F8(void) {
    Rect_i rect;
    u16 clut;
    u16 *src;
    u16 *dst;
    u16 *s;
    u16 *d;
    s32 i;
    s32 r;
    s32 g;
    s32 b;

    clut = *(u16 *)(*(u16 *)(D_800E6908_i + 0xC) + D_800E6908_i + 0xA);
    rect.x = (clut & 0x3F) * 16;
    rect.y = clut >> 6;
    src = func_8003D8F4_i(0x20, 1, 6);
    dst = func_8003D8F4_i(0x20, 1, 6);
    rect.w = 16;
    rect.h = 1;
    StoreImage_i(&rect, src);
    DrawSync_i(0);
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
    LoadImage_i(&rect, dst);
    DrawSync_i(0);
    func_8003D504_i(src);
    func_8003D504_i(dst);
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D562C);

typedef struct { u8 pad[0xC]; u16 off[1]; } Font_hCA78_h57C4;
extern Font_hCA78_h57C4 *Fnt_hCA78_h57C4 asm("D_800E6908");
typedef struct { u16 h0, h2; s16 h4, h6, h8, hA; u8 bC; } Gl_hCA78_h57C4;
extern u8 *D_8007EE0C_h57C4 asm("D_8007EE0C");
extern s32 D_801F40D4_h57C4 asm("D_801F40D4");
void func_801D562C_h57C4(s32, s32, Gl_hCA78_h57C4 *, u8 *, s32, u32) asm("func_801D562C");
/* Draw a string with the variable-width font; returns its width. */
s32 func_801D57C4(u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    Gl_hCA78_h57C4 *g;
    s32 w = 0;
    s32 flag = 0;
    s32 t;

    if (col == 0x404041) {
        col = 0x808080;
        flag = 1;
    }
    *(u8 *)&col = *(u8 *)&col * D_801F40D4_h57C4 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4_h57C4 / 128;
    c[2] = c[2] * D_801F40D4_h57C4 / 128;
    while (*s != 0) {
        if ((u8)(*s - 0x21) < 0x9D || *s == 0xDB) {
            if (*s == 0xDB) {
                g = (Gl_hCA78_h57C4 *)(Fnt_hCA78_h57C4->off[3] + (u32)Fnt_hCA78_h57C4);
            } else {
                g = (Gl_hCA78_h57C4 *)(Fnt_hCA78_h57C4->off[*s - 0x21] + (u32)Fnt_hCA78_h57C4);
            }
            if (g->h0 != 0) {
                func_801D562C_h57C4(x + w, y, g, D_8007EE0C_h57C4 + 0x10, flag, col);
                t = w + 1;
                w = t + (g->h4 + g->bC);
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

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F1B9C);

typedef struct { u16 h0, h2; s16 h4; u8 pad[6]; u8 bC; } Gl_hCC60_h59AC;
typedef struct { u8 pad[0xC]; u16 off[1]; } Fnt_hCC60_h59AC;
extern Fnt_hCC60_h59AC *D_800E6908_h59AC asm("D_800E6908");
/* Pixel width of a string, stepping over the control characters. */
s32 func_801D59AC(u8 *str) {
    u8 *s = str;
    Gl_hCC60_h59AC *p;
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
                p = (Gl_hCC60_h59AC *)(D_800E6908_h59AC->off[g - 1] + (u32)D_800E6908_h59AC);
                if (p->h0 != 0) {
                    t = w + 1;
                    w = t + (p->h4 + p->bC);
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


const s32 D_801F_pad59AC = 0; /* aligns the next jump table */

typedef struct { u8 pad[0xC]; u16 off[1]; } Font_h3F40_h5C04;
extern Font_h3F40_h5C04 *Fnt_h3F40_h5C04 asm("D_800E6908");
typedef struct { u16 h0, h2; s16 h4, h6, h8, hA; u8 bC; } Gl_h3F40_h5C04;
extern u8 *D_8007EE0C_h5C04 asm("D_8007EE0C");
extern s32 D_801F40D4_h5C04 asm("D_801F40D4");
void func_801D562C_h5C04(s32, s32, Gl_h3F40_h5C04 *, u8 *, s32, u32) asm("func_801D562C");
/* Draw a string with the menu font (tabs, line breaks and the 0x81 xx symbols included). */
s32 func_801D5C04(u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    Gl_h3F40_h5C04 *p;
    s32 w = 0;
    s32 h = 0;
    s32 g, t;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4_h5C04 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4_h5C04 / 128;
    c[2] = c[2] * D_801F40D4_h5C04 / 128;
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
                p = (Gl_h3F40_h5C04 *)(Fnt_h3F40_h5C04->off[g - 1] + (u32)Fnt_h3F40_h5C04);
                if (p->h0 != 0) {
                    func_801D562C_h5C04(x + w, y + h, p, D_8007EE0C_h5C04 + 0x10, 0, col);
                    t = w + 1;
                    w = t + (p->h4 + p->bC);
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

typedef struct { u8 tag[3]; u8 len; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; } Sp16_h5F58;
typedef struct { u8 tag[3]; u8 len; u32 code; } Mode_h5F58;
extern u8 *D_1F800014_h5F58 asm("D_1F800014");
extern u8 *D_8007EE0C_h5F58 asm("D_8007EE0C");
void AddPrim_h5F58(void *, void *) asm("AddPrim");
extern s32 D_801F40D4_h5F58 asm("D_801F40D4");
/* Draw a row of `n` 16x16 character tiles, dimmed by the menu fade level. */
void func_801D5F58(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *c;
    Sp16_h5F58 *p;
    Mode_h5F58 *m;
    s32 tu, i;
    u32 page;
    s32 w = 16, h = 16;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4_h5F58 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4_h5F58 / 128;
    c[2] = c[2] * D_801F40D4_h5F58 / 128;
    tu = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    for (i = 0; i < n; i++) {
        p = (Sp16_h5F58 *)D_1F800014_h5F58;
        D_1F800014_h5F58 = (u8 *)(p + 1);
        p->len = 3;
        p->code = 0x7C;
        p->x0 = x + i * 16;
        p->y0 = y;
        p->u0 = tu + i * w;
        p->v0 = tile * h;
        p->clut = 0x3231;
        p->r0 = col;
        p->g0 = col >> 8;
        p->b0 = col >> 16;
        AddPrim_h5F58(D_8007EE0C_h5F58 + 0x14, p);
    }
    m = (Mode_h5F58 *)D_1F800014_h5F58;
    D_1F800014_h5F58 = (u8 *)(m + 1);
    m->len = 1;
    m->code = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim_h5F58(D_8007EE0C_h5F58 + 0x14, m);
}

extern u8 D_801F3D34_k[] asm("D_801F3D34");

/* Convert a game-encoded string to Shift-JIS: control bytes become a full-width space, bytes
 * from 0xF8 start a two-byte code, and every code is looked up in the 2-byte glyph table. */
void func_801D6130(u8 *dst, u8 *src) {
    s32 c;

    while (*src != 0) {
        c = *src++;
        if (c >= 0x20) {
            if (c >= 0xF8) {
                c = *src++ + ((c - 0xF7) << 8);
            }
            c -= 0x20;
            *dst++ = D_801F3D34_k[c * 2];
            *dst = D_801F3D34_k[c * 2 + 1];
        } else {
            *dst++ = 0x81;
            *dst = 0x40;
        }
        dst++;
    }
    *dst = 0;
}

extern s32 D_801F40D4_o3 asm("D_801F40D4");
extern s32 D_801F4000_o3 asm("D_801F4000");
void func_8004257C_o3(s16, s16, s32, s32, s32, s32, s32) asm("func_8004257C");

/* Draw the digits of `str` 12 pixels apart (other characters leave a gap), in `col` dimmed by
 * the menu fade level. */
void func_801D61CC(s32 x, s32 y, u8 *str, s32 a3, s32 col) {
    u8 *c;
    s32 d;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4_o3 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4_o3 / 128;
    c[2] = c[2] * D_801F40D4_o3 / 128;
    for (; *str != 0; str++, x += 12) {
        if (*str >= '0' && *str <= '9') {
            d = 0;
            if (*str != '0') {
                d = *str - '0';
            }
            func_8004257C_o3(x, y, D_801F4000_o3, d + 9, a3, 0, col);
        }
    }
}

s32 func_801D61CC_b9(s32, s32, s32, s32, s32) asm("func_801D61CC");
void func_801D6300(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_801D61CC_b9(arg0, arg1, arg2, arg3, 0x808080);
}

void func_8004257C_h6328(s16, s16, s32, s32, s32, s32, s32) asm("func_8004257C");
extern s32 D_801F40D4_h6328 asm("D_801F40D4");
extern s32 D_801F4000_h6328 asm("D_801F4000");
void func_801D6328(s32 x, s32 y, u8 *s, s32 col, s32 arg4) {
    u8 *p;
    s32 c;
    s32 glyph;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4_h6328 / 128;
    p = (u8 *)&col;
    p[1] = p[1] * D_801F40D4_h6328 / 128;
    p[2] = p[2] * D_801F40D4_h6328 / 128;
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
                func_8004257C_h6328(x, y, D_801F4000_h6328, glyph + 0x15, arg4, 0, col);
            }
            s++;
            c = *s;
            x += 8;
        } while (c != 0);
    }
}

s32 func_801D6328_b2(s32, s32, s32, s32, s32) asm("func_801D6328");

void func_801D6490(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_801D6328_b2(arg0, arg1, arg2, 0x808080, arg3);
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D64B8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D6618);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D6740);

/* near-twin of func_801D5208 (0 immediates changed) */
extern u8 D_8005783C_b4_b704[] asm("D_8005783C");
extern u8 D_800719B0_b4_b704[] asm("D_800719B0");
/* Record B of table A: table 1 is 16-byte records at D_800719B0; the others are offset tables in
 * the D_8005783C archive (offset of table A at +4 + A*4, then u16 offsets of its records). */
u8 *func_801D6860(s32 a, s32 b) {
    u8 *base = D_8005783C_b4_b704;
    u8 *t;

    if (a == 1) {
        return D_800719B0_b4_b704 + b * 16;
    }
    t = base + ((s32 *)base)[a + 1];
    return t + ((u16 *)t)[b];
}

s32 func_801D68A8(s32 arg0, s32 arg1)
{
  unsigned short new_var2;
  s32 *new_var;
  new_var = (s32 *) ((arg1 * 2) + arg0);
  new_var2 = *new_var;
  return arg0 + new_var2;
}

extern s32 D_801F40D4_h asm("D_801F40D4");
void func_8004257C_h(s16, s16, s32, s32, s32, s32, s32) asm("func_8004257C");

/* Draw with the colour (packed r, g, b bytes) dimmed by the menu fade level (D_801F40D4 / 128). */
void func_801D68BC(s16 x, s16 y, s32 a2, s32 a3, s32 a4, s32 a5, s32 col) {
    u8 *c;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4_h / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4_h / 128;
    c[2] = c[2] * D_801F40D4_h / 128;
    func_8004257C_h(x, y, a2, a3, a4, a5, col);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2; } PF3_6974;
extern PF3_6974 *D_1F800014_hm6974 asm("D_1F800014");
extern s16 D_801F31CC_hm6974 asm("D_801F31CC"); extern s16 D_801F31CE_hm6974 asm("D_801F31CE"); void AddPrim_hm6974(void *, void *) asm("AddPrim");
void func_801D6974(s32 x, s32 y, s32 flag, void *ot) { PF3_6974 *p = D_1F800014_hm6974; D_1F800014_hm6974 = p + 1; ((u8 *)p)[3] = 4; p->code = 0x20; p->x0 = x; p->y0 = y; p->x1 = x; p->y1 = y + 0xC; p->x2 = x + 0x17; p->y2 = y + 6; if (flag != 0) { p->r0 = D_801F31CC_hm6974; p->g0 = D_801F31CC_hm6974 - 0x80; p->b0 = D_801F31CC_hm6974 - 0x80; if (D_801F31CC_hm6974 > 0xF0) { D_801F31CE_hm6974 = -1; } else if (D_801F31CC_hm6974 < 0x90) { D_801F31CE_hm6974 = 1; } D_801F31CC_hm6974 += D_801F31CE_hm6974 * 2; } else { p->r0 = 0x80; p->g0 = 0; p->b0 = 0; } AddPrim_hm6974(ot, p); }

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
} PolyF3_e;
extern s16 D_801F31D0_e asm("D_801F31D0");
extern s16 D_801F31D2_e asm("D_801F31D2");
extern PolyF3_e *D_1F800014_e asm("D_1F800014");
void AddPrim_e(s32, void *) asm("AddPrim");

/* Queue a small flat triangle (a cursor arrow) at (x, y); when lit, its colour pulses between
 * 0x90 and 0xF0, bouncing the shared pulse value each frame. */
void func_801D6A70(s32 x, s32 y, s32 lit, s32 ot) {
    PolyF3_e *p;

    p = D_1F800014_e;
    D_1F800014_e = p + 1;
    ((u8 *)p)[3] = 4;
    p->code = 0x20;
    p->x0 = x + 0x17;
    p->x1 = x + 0x17;
    p->y0 = y;
    p->y1 = y + 0xC;
    p->x2 = x;
    p->y2 = y + 6;
    if (lit) {
        p->r0 = D_801F31D0_e;
        p->g0 = D_801F31D0_e - 0x80;
        p->b0 = D_801F31D0_e - 0x80;
        if (D_801F31D0_e > 0xF0) {
            D_801F31D2_e = -1;
        } else if (D_801F31D0_e < 0x90) {
            D_801F31D2_e = 1;
        }
        D_801F31D0_e += D_801F31D2_e * 2;
    } else {
        p->r0 = 0x80;
        p->g0 = 0;
        p->b0 = 0;
    }
    AddPrim_e(ot, p);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2; } PF3_6B6C;
extern PF3_6B6C *D_1F800014_hm6B6C asm("D_1F800014");
extern s16 D_801F31D4_hm6B6C asm("D_801F31D4"); extern s16 D_801F31D6_hm6B6C asm("D_801F31D6"); void AddPrim_hm6B6C(void *, void *) asm("AddPrim"); void func_80011474_hm6B6C(void *, s32) asm("func_80011474");
void func_801D6B6C(s32 x, s32 y, s32 flag, void *ot) { PF3_6B6C *p = D_1F800014_hm6B6C; D_1F800014_hm6B6C = p + 1; ((u8 *)p)[3] = 4; p->code = 0x20; p->x0 = x + 0x17; p->y0 = y; p->x1 = x + 0x17; p->y1 = y + 0xC; p->x2 = x; p->y2 = y + 6; func_80011474_hm6B6C(p, 1); if (flag != 0) { p->r0 = D_801F31D4_hm6B6C; p->g0 = D_801F31D4_hm6B6C - 0x80; p->b0 = D_801F31D4_hm6B6C - 0x80; if (D_801F31D4_hm6B6C > 0xF0) { D_801F31D6_hm6B6C = -1; } else if (D_801F31D4_hm6B6C < 0x90) { D_801F31D6_hm6B6C = 1; } D_801F31D4_hm6B6C += D_801F31D6_hm6B6C * 2; } else { p->r0 = 0x80; p->g0 = 0; p->b0 = 0; } AddPrim_hm6B6C(ot, p); }

extern s32 D_801F4000_h6C98 asm("D_801F4000");
extern void func_801D68BC_h6C98(s16, s16, s32, s16, s32, s32, s32) asm("func_801D68BC");
void func_801D6C98(u32 *p, s32 a, s32 b, s32 c) {
    u32 n = *p++;
    u32 i, v;

    n &= 0xFFFF;
    for (i = 0; i < n; i++) {
        u32 v = *p++;
        s16 x = v;
        s16 y = v >> 16;

        v = *p++;
        func_801D68BC_h6C98(x, y, D_801F4000_h6C98, v, a, c, b);
    }
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D6D60);

s32 func_801D8B14_b3(s32, s32, s32, s16, s32, s32, s32, s32, s32) asm("func_801D8B14");
extern s32 D_801F4084_b3 asm("D_801F4084");

void func_801D6F44(s32 arg0, s32 arg1, s16 arg2, s32 arg3) {
    func_801D8B14_b3(arg0, arg1, 0x1000, arg2, 0, 0, D_801F4084_b3, arg3, 0x707070);
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D6F90);

extern s32 D_801F31DC_b18 asm("D_801F31DC");

void func_801D79C4(s32 arg0) {
    D_801F31DC_b18 = arg0;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F1FD0);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F1FD4);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", jtbl_801F1FDC);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", jtbl_801F20DC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D79D0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D8044);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D836C);

extern s32 D_801F40B8_hm85A8[] asm("D_801F40B8"); extern s32 D_801F40C8_hm85A8[] asm("D_801F40C8"); extern s32 D_801F40D8_hm85A8[] asm("D_801F40D8"); extern s32 D_801F40E8_hm85A8[] asm("D_801F40E8");
void func_801D85A8(void) { s32 i; for (i = 0; i < 3; i++) { D_801F40B8_hm85A8[i] = 0; D_801F40C8_hm85A8[i] = 0; D_801F40D8_hm85A8[i] = 0; D_801F40E8_hm85A8[i] = 0; } }

typedef struct {
    u32 tag;
    s32 rgbc;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} Sprt_j;
typedef struct { u32 tag; u32 code; } Mode_j;
extern s32 D_801F40D4_j asm("D_801F40D4");
extern void *D_1F800014_j asm("D_1F800014");
s32 GetClut_j(s32, s32) asm("GetClut");
void AddPrim_j(s32, void *) asm("AddPrim");

/* Tile the screen with an 8 x 7 grid of 64 x 64 sprites (the menu backdrop), tinted grey by the
 * menu fade level, then queue the texture-page setting they use. */
void func_801D8600(s32 ot) {
    s32 col;
    u8 *c;
    s32 x;
    s32 y;
    Sprt_j *p;
    Mode_j *m;

    col = 0x808080;
    *(u8 *)&col = *(u8 *)&col * D_801F40D4_j / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4_j / 128;
    c[2] = c[2] * D_801F40D4_j / 128;
    for (y = 0; y < 7; y++) {
        for (x = 0; x < 8; x++) {
            p = D_1F800014_j;
            D_1F800014_j = p + 1;
            p->y0 = y << 6;
            p->x0 = x << 6;
            p->u0 = 0;
            p->v0 = 0x80;
            p->w = 0x40;
            p->h = 0x40;
            p->clut = GetClut_j(0x380, 0xC0);
            p->rgbc = col;
            ((u8 *)p)[3] = 4;
            ((u8 *)p)[7] = 0x64;
            AddPrim_j(ot, p);
        }
    }
    m = D_1F800014_j;
    D_1F800014_j = m + 1;
    ((u8 *)m)[3] = 1;
    m->code = 0xE100020E;
    AddPrim_j(ot, m);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } PFT4_8784;
extern PFT4_8784 *D_1F800014_hm8784 asm("D_1F800014"); extern s32 D_801F40D4_hm8784 asm("D_801F40D4"); void AddPrim_hm8784(void *, void *) asm("AddPrim"); u16 GetClut_hm8784(s32, s32) asm("GetClut"); void SetPolyFT4_hm8784(void *) asm("func_80011574");
void func_801D8784(void *ot) { u32 col; s32 i, j; PFT4_8784 *p; col = 0x808080; ((u8 *)&col)[0] = ((u8 *)&col)[0] * D_801F40D4_hm8784 / 128; ((u8 *)&col)[1] = ((u8 *)&col)[1] * D_801F40D4_hm8784 / 128; ((u8 *)&col)[2] = ((u8 *)&col)[2] * D_801F40D4_hm8784 / 128; for (j = 0; j < 7; j++) { for (i = 0; i < 8; i++) { p = D_1F800014_hm8784; D_1F800014_hm8784 = p + 1; p->x0 = i * 0x50; p->y0 = j << 6; p->x1 = i * 0x50 + 0x50; p->y1 = j << 6; p->x2 = i * 0x50; p->y2 = (j + 1) << 6; p->x3 = i * 0x50 + 0x50; p->y3 = (j + 1) << 6; p->u0 = 0; p->v0 = 0x80; p->u1 = 0x40; p->v1 = 0x80; p->u2 = 0; p->u3 = 0x40; p->v2 = 0xC0; p->v3 = 0xC0; p->tpage = 0xE; p->clut = GetClut_hm8784(0x380, 0xC0); *(u32 *)&p->r0 = col; SetPolyFT4_hm8784(p); AddPrim_hm8784(ot, p); } } }

typedef struct { s16 vx, vy, vz, pad; } SV_h597C_h8930;
typedef struct { s32 vx, vy, vz, pad; } VV_h597C_h8930;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h597C_h8930;
typedef struct { u8 r, g, b, cd; } Co_h597C_h8930;
extern s32 D_801F40D4_h8930 asm("D_801F40D4");
extern s32 D_801D6410_h8930 asm("D_801D6410");
void RotMatrix_h597C_h8930() asm("RotMatrix");
void ScaleMatrix_h597C_h8930() asm("ScaleMatrix");
void func_80026404_h8930() asm("func_80026404");
void SetRotMatrix_h597C_h8930() asm("SetRotMatrix");
void SetTransMatrix_h597C_h8930() asm("SetTransMatrix");
void func_8008EF24_h8930() asm("func_8008EF24");
void func_8008EF68_h8930() asm("func_8008EF68");
void func_8008EF78_h8930() asm("func_8008EF78");
void func_8008EF4C_h8930() asm("func_8008EF4C");
void func_80090E44_h8930() asm("func_80090E44");
void func_801D8930(s32 x, s32 y, s32 size, s32 model, void *ot) {
    VV_h597C_h8930 t;
    SV_h597C_h8930 rot = {0};
    VV_h597C_h8930 sc = {0xD99, 0x1000, 0x1000};
    Co_h597C_h8930 col = {0x80, 0x80, 0x80};
    Mx_h597C_h8930 m;

    t.vx = x - 0x140;
    t.vy = y - 0xF0;
    t.vz = 0x200;
    sc.vx = sc.vx * size >> 12;
    sc.vy = sc.vy * size >> 12;
    sc.vz = sc.vz * size >> 12;
    RotMatrix_h597C_h8930(&rot, &m);
    ScaleMatrix_h597C_h8930(&m, &sc);
    func_80026404_h8930(&m, &t);
    SetRotMatrix_h597C_h8930(&m);
    SetTransMatrix_h597C_h8930(&m);
    func_8008EF24_h8930(model, 2);
    func_8008EF68_h8930(model, 3);
    func_8008EF78_h8930(model, 0xFE00);
    col.r = col.r * D_801F40D4_h8930 / 128;
    col.g = col.g * D_801F40D4_h8930 / 128;
    col.b = col.b * D_801F40D4_h8930 / 128;
    func_8008EF4C_h8930(model, &col);
    func_80090E44_h8930(model, ot);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h5B64_h8B14;
typedef struct { s32 vx, vy, vz, pad; } VV_h5B64_h8B14;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h5B64_h8B14;
typedef struct { u8 r, g, b, cd; } Co_h5B64_h8B14;
extern u8 *D_8007EE0C_h8B14 asm("D_8007EE0C");
extern s32 D_801F40D4_h8B14 asm("D_801F40D4");
void RotMatrix_h5B64_h8B14() asm("RotMatrix");
void ScaleMatrix_h5B64_h8B14() asm("ScaleMatrix");
void func_80026404_h8B14() asm("func_80026404");
void SetRotMatrix_h5B64_h8B14() asm("SetRotMatrix");
void SetTransMatrix_h5B64_h8B14() asm("SetTransMatrix");
void func_8008EF24_h8B14() asm("func_8008EF24");
void func_8008EF68_h8B14() asm("func_8008EF68");
void func_8008EF78_h8B14() asm("func_8008EF78");
void func_8008EF4C_h8B14() asm("func_8008EF4C");
void func_80090E44_h8B14() asm("func_80090E44");
void func_801D8B14(s32 x, s32 y, s32 size, s32 rz, s32 narrow, s32 anim, s32 model, s32 unused, u32 rgb) {
    VV_h5B64_h8B14 t;
    SV_h5B64_h8B14 rot = {0};
    VV_h5B64_h8B14 sc = {0x1000, 0x1000, 0x1000};
    Co_h5B64_h8B14 col = *(Co_h5B64_h8B14 *)&rgb;
    Mx_h5B64_h8B14 m;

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
    RotMatrix_h5B64_h8B14(&rot, &m);
    ScaleMatrix_h5B64_h8B14(&m, &sc);
    func_80026404_h8B14(&m, &t);
    SetRotMatrix_h5B64_h8B14(&m);
    SetTransMatrix_h5B64_h8B14(&m);
    if (anim) {
        func_8008EF24_h8B14(model, 2);
    }
    func_8008EF68_h8B14(model, anim - 1);
    func_8008EF78_h8B14(model, 0xFE00);
    col.r = col.r * D_801F40D4_h8B14 / 128;
    col.g = col.g * D_801F40D4_h8B14 / 128;
    col.b = col.b * D_801F40D4_h8B14 / 128;
    func_8008EF4C_h8B14(model, &col);
    func_80090E44_h8B14(model, D_8007EE0C_h8B14 + 0x14);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } PF4_8D48;
typedef struct { u32 tag; u32 code; } DM_8D48;
extern u8 *D_1F800014_hm8D48 asm("D_1F800014");
void AddPrim_hm8D48(void *, void *) asm("AddPrim"); void func_80011474_hm8D48(void *, s32) asm("func_80011474");
void func_801D8D48(s32 c, void *ot) { PF4_8D48 *p = (PF4_8D48 *)D_1F800014_hm8D48; DM_8D48 *d; D_1F800014_hm8D48 = (u8 *)(p + 1); ((u8 *)p)[3] = 5; p->code = 0x28; p->x0 = 0; p->y0 = 0; p->x1 = 0x280; p->y1 = 0; p->x2 = 0; p->y2 = 0x1C0; p->x3 = 0x280; p->y3 = 0x1C0; p->r0 = c; p->g0 = c; p->b0 = c; func_80011474_hm8D48(p, 1); AddPrim_hm8D48(ot, p); d = (DM_8D48 *)D_1F800014_hm8D48; D_1F800014_hm8D48 = (u8 *)(d + 1); ((u8 *)d)[3] = 1; d->code = 0xE1000240; AddPrim_hm8D48(ot, d); }

typedef struct { u8 pad[0x2D]; u8 link; u8 pad2[0x9E]; } Char_h;
extern Char_h D_8006EBC8_h[] asm("D_8006EBC8");

/* The character slot `i` stands for: its link field when that names a real slot (< 50),
 * otherwise `i` itself. */
s32 func_801D8E10(s32 i) {
    s32 link;

    link = D_8006EBC8_h[i].link;
    if (link >= 0x32) {
        link = i;
    }
    return link;
}

extern u8 D_8006EBC8_hm8E54[] asm("D_8006EBC8");
s32 func_801D8E54(s32 a0) { s32 v = D_8006EBC8_hm8E54[a0 * 0xCC + 0x2D]; if (v >= 0x33) v = a0; return v; }

typedef struct { u8 pad[0x2DE4]; u8 v; } S8E98;
extern S8E98 D_8006EBC8_hm8E98 asm("D_8006EBC8"); extern s32 D_801F4090_hm8E98 asm("D_801F4090"); extern s32 D_801F3180_hm8E98 asm("D_801F3180"); extern s32 D_801F31A0_hm8E98 asm("D_801F31A0");
void func_8004582C_hm8E98(s32) asm("func_8004582C"); s32 func_8003D8F4_hm8E98(s32, s32, s32) asm("func_8003D8F4"); s32 func_801D8E10_hm8E98(s32) asm("func_801D8E10"); void func_80045F14_hm8E98(s32, s32, s32) asm("func_80045F14");
void func_801D8E98(void) { func_8004582C_hm8E98(9); D_801F4090_hm8E98 = func_8003D8F4_hm8E98(0x7220, 0, 6); if (func_801D8E10_hm8E98(D_8006EBC8_hm8E98.v) != 0 || D_801F3180_hm8E98 != 0) { func_80045F14_hm8E98(func_801D8E10_hm8E98(D_8006EBC8_hm8E98.v) + 0xD, D_801F4090_hm8E98, 0); } D_801F31A0_hm8E98 = 0; }

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D8F28);

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; u32 term; } LF4_9080;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1; } LF2_9080;
extern u8 *D_1F800014_hm9080 asm("D_1F800014"); void AddPrim_hm9080(void *, void *) asm("AddPrim"); void SetLineF4_hm9080(void *) asm("SetLineF4"); void SetLineF2_hm9080(void *) asm("func_800116B4");
void func_801D9080(s32 x, s32 y, void *ot) { LF4_9080 *p; LF2_9080 *q; p = (LF4_9080 *)D_1F800014_hm9080; D_1F800014_hm9080 = (u8 *)(p + 1); SetLineF4_hm9080(p); p->x0 = x + 4; p->y0 = y; p->x1 = x + 0xB1; p->y1 = y; p->x2 = x + 0xB1; p->y2 = y + 0x18; p->x3 = x + 4; p->y3 = y + 0x18; p->r0 = 0x80; p->g0 = 0x80; p->b0 = 0x80; AddPrim_hm9080(ot, p); q = (LF2_9080 *)D_1F800014_hm9080; D_1F800014_hm9080 = (u8 *)(q + 1); SetLineF2_hm9080(q); q->x0 = x + 4; q->y0 = y; q->x1 = x + 4; q->y1 = y + 0x18; q->r0 = 0x80; q->g0 = 0x80; q->b0 = 0x80; AddPrim_hm9080(ot, q); p = (LF4_9080 *)D_1F800014_hm9080; D_1F800014_hm9080 = (u8 *)(p + 1); SetLineF4_hm9080(p); p->x0 = x + 5; p->y0 = y + 1; p->x1 = x + 0xB0; p->y1 = y + 1; p->x2 = x + 0xB0; p->y2 = y + 0x17; p->x3 = x + 5; p->y3 = y + 0x17; p->r0 = 0x80; p->g0 = 0x80; p->b0 = 0x80; AddPrim_hm9080(ot, p); q = (LF2_9080 *)D_1F800014_hm9080; D_1F800014_hm9080 = (u8 *)(q + 1); SetLineF2_hm9080(q); q->x0 = x + 5; q->y0 = y + 1; q->x1 = x + 5; q->y1 = y + 0x17; q->r0 = 0x80; q->g0 = 0x80; q->b0 = 0x80; AddPrim_hm9080(ot, q); }

s32 func_8004A18C_b10(s32, s32, s32, s32) asm("func_8004A18C");
void func_801D9220(s32 arg0) {
    func_8004A18C_b10(arg0, 0x40, 0x80, 0x7F);
}

s32 func_8004A18C_b11(s32, s32, s32, s32) asm("func_8004A18C");
void func_801D9248(s32 arg0, s32 arg1) {
    func_8004A18C_b11(arg0, arg1, 0x80, 0x7F);
}

typedef struct { u8 p[3]; u8 len; s32 rgb; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } Ft4_h926C;
typedef struct { u8 p[7]; u8 code; } Pc_h926C;
extern u8 *D_1F800014_h926C asm("D_1F800014");
extern u16 GetTPage_h926C(s32, s32, s32, s32) asm("GetTPage");
extern u16 GetClut_h926C(s32, s32) asm("GetClut");
extern void AddPrim_h926C(s32, void *) asm("AddPrim");
/* Queue 32x32 icon n at x,y. */
void func_801D926C(s32 x, s32 y, s32 n, s32 ot, s32 rgb) {
    s32 u;
    s32 v = 0;
    Ft4_h926C *p;

    if (n >= 8) {
        v = 0x10;
        u = (n - 8) * 16;
    } else {
        u = n * 16;
    }
    p = (Ft4_h926C *)D_1F800014_h926C;
    D_1F800014_h926C += 0x28;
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
    p->tpage = GetTPage_h926C(0, 0, 0x340, 0);
    p->clut = GetClut_h926C(0x370, n + 0xCF);
    p->rgb = rgb;
    p->len = 9;
    ((Pc_h926C *)p)->code = 0x2C;
    AddPrim_h926C(ot, p);
}

typedef struct { s16 x, y, w, h; } R937C;
void StoreImage2_hm937C(R937C *, s32) asm("StoreImage2");
void func_801D937C(s32 a0, s32 a1, s32 a2) { R937C r; s32 y = 0; s32 x; a0++; if (a0 >= 8) { y = 0x10; x = (a0 - 8) * 16; } else { x = a0 * 16; } r.x = (x + 0x7C) / 4 + 0x340; r.y = y + 0xDF; r.w = 4; r.h = 16; StoreImage2_hm937C(&r, a1); r.x = 0x370; r.y = a0 + 0xCF; r.w = 16; r.h = 1; StoreImage2_hm937C(&r, a2); }

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D9430);

extern s32 D_801F3258_hm958C asm("D_801F3258"); extern u8 D_800719AC_hm958C asm("D_800719AC");
void func_8004582C_hm958C(s32) asm("func_8004582C"); s32 func_8003D8F4_hm958C(s32, s32, s32) asm("func_8003D8F4"); s32 func_801D8E10_hm958C(s32) asm("func_801D8E10"); void func_80045F14_hm958C(s32, s32, s32) asm("func_80045F14");
void func_80044EE0_hm958C(s32) asm("func_80044EE0"); void func_800DC7EC_hm958C(s32, s32, s32, s32, s32) asm("func_800DC7EC"); void func_8003D504_hm958C(s32) asm("func_8003D504");
void func_801D958C(s32 a0) { s32 h; u8 pad[0x18]; if (D_801F3258_hm958C != -1 && a0 != 0) { func_8004582C_hm958C(9); h = func_8003D8F4_hm958C(0x7220, 0, 6); func_80045F14_hm958C(func_801D8E10_hm958C(D_800719AC_hm958C) + 0xD, h, 0); func_80044EE0_hm958C(0); func_800DC7EC_hm958C(h, 0, 0x1C0, 0x240, 0); func_8003D504_hm958C(h); } }

extern s32 D_801F3258_b19 asm("D_801F3258");

s32 func_801D9620(void) {
    return D_801F3258_b19;
}

typedef struct { u8 pad[0x2DE4]; u8 v; } S9630;
extern S9630 D_8006EBC8_hm9630 asm("D_8006EBC8"); extern s32 D_801F3258_hm9630 asm("D_801F3258");
void func_8004582C_hm9630(s32) asm("func_8004582C"); s32 func_8003D8F4_hm9630(s32, s32, s32) asm("func_8003D8F4"); s32 func_801D8E10_hm9630(s32) asm("func_801D8E10"); void func_80045F14_hm9630(s32, s32, s32) asm("func_80045F14");
void func_80044EE0_hm9630(s32) asm("func_80044EE0"); void func_800DC7EC_hm9630(s32, s32, s32, s32, s32) asm("func_800DC7EC"); void func_8003D504_hm9630(s32) asm("func_8003D504");
void func_801D9630(s32 a0) { s32 h; if (D_801F3258_hm9630 != -1) { D_8006EBC8_hm9630.v = D_801F3258_hm9630; D_801F3258_hm9630 = -1; if (a0 != 0) { func_8004582C_hm9630(9); h = func_8003D8F4_hm9630(0x7220, 0, 6); func_80045F14_hm9630(func_801D8E10_hm9630(D_8006EBC8_hm9630.v) + 0xD, h, 0); func_80044EE0_hm9630(0); func_800DC7EC_hm9630(h, 0, 0x1C0, 0x240, 0); func_8003D504_hm9630(h); } } }

s32 func_800DC498_b20(s32, s32) asm("func_800DC498");
s32 func_800DC624_b20() asm("func_800DC624");
extern s32 D_801F4120_b20 asm("D_801F4120");

void func_801D96D0(void) {
    func_800DC498_b20(5, 0x11);
    func_800DC624_b20();
    D_801F4120_b20 = 0;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D9700);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801D9A1C);

s32 SetRotMatrix_b21(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b21(s32) asm("SetTransMatrix");
s32 func_80094140_b21() asm("func_80094140");
s32 func_80094318_b21(s32) asm("func_80094318");
s32 func_80098BFC_b21(s32, s32 *) asm("func_80098BFC");
s32 func_8009950C_b21(s32, s32) asm("func_8009950C");
s32 func_8009CDDC_b21(s32, s32) asm("func_8009CDDC");
s32 func_801DB154_b21(s32, s32) asm("func_801DB154");
s32 func_801DB34C_b21(s32, s32) asm("func_801DB34C");
s32 func_801DB9B0_b21(s32, s32, s32) asm("func_801DB9B0");
extern s32 D_800A123C_b21 asm("D_800A123C");
extern s32 D_800A1274_b21 asm("D_800A1274");

void func_801DB088(s32 arg0, s32 arg1) {
    s32 sp10;
    s32 temp_s0;

    func_80094140_b21();
    func_80094318_b21(arg0);
    sp10 = D_800A123C_b21;
    func_80098BFC_b21(arg0, &sp10);
    SetRotMatrix_b21(D_800A1274_b21);
    temp_s0 = arg1 + 0x190;
    SetTransMatrix_b21(D_800A1274_b21);
    func_8009CDDC_b21(arg0, arg1);
    func_801DB154_b21(arg0, D_800A123C_b21);
    func_801DB34C_b21(arg0, temp_s0);
    func_8009950C_b21(arg0, arg1);
    func_801DB9B0_b21(arg0, 0, temp_s0);
    func_801DB9B0_b21(arg0, 1, temp_s0);
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DB154);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DB34C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DB470);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DB6C0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DB9B0);

typedef struct { u16 h0, h2; s32 w4; } Pk_hBBD0;
typedef struct { s32 *w0; s32 w4; u8 p[0x12]; u16 h1A; u8 p1[0xA]; s16 h26; } Pt_hBBD0;
extern s32 D_801F4288_hBBD0 asm("D_801F4288");
extern void func_801DBCB4_hBBD0(s32, s32, s32, s32) asm("func_801DBCB4");
extern void func_801DBEE4_hBBD0(s32, s32, s32, s32) asm("func_801DBEE4");
void func_801DBBD0(Pt_hBBD0 *a, s32 b) {
    Pk_hBBD0 *s;
    s32 n, t;
    s32 unused[2];

    if (a->h1A == 0) {
        s = (Pk_hBBD0 *)a->w0;
        t = a->w4;
        D_801F4288_hBBD0 = a->h26;
        n = *(s32 *)s;
        s = (Pk_hBBD0 *)((s32 *)s + 1);
        while (n != 0) {
            switch (s->h0) {
            case 0x34:
                func_801DBCB4_hBBD0(t, s->h2, s->w4, b);
                break;
            case 0x3C:
                func_801DBEE4_hBBD0(t, s->h2, s->w4, b);
                break;
            }
            s++;
            n--;
        }
    }
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DBCB4);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DBEE4);

extern s32 D_801F42C8_b22 asm("D_801F42C8");

s32 *func_801DC170(void) {
    return &D_801F42C8_b22;
}

extern u8 D_8006EBC8_hmC17C[] asm("D_8006EBC8"); extern s32 D_801F4100_hmC17C[] asm("D_801F4100"); extern s32 D_801F42BC_hmC17C asm("D_801F42BC"); extern s32 D_801F4290_hmC17C asm("D_801F4290"); extern s32 D_801F4308_hmC17C[8] asm("D_801F4308");
void func_801D958C_hmC17C(s32) asm("func_801D958C"); void func_8004582C_hmC17C(s32) asm("func_8004582C"); s32 func_801D8E54_hmC17C(s32) asm("func_801D8E54"); s32 func_80044924_hmC17C(s32) asm("func_80044924"); void func_8003DB78_hmC17C(char *) asm("func_8003DB78"); s32 func_8003D8F4_hmC17C(s32, s32, s32) asm("func_8003D8F4"); void func_80046698_hmC17C(s32 *, s32) asm("func_80046698");
void func_801DC17C(void) { s32 a, b; func_801D958C_hmC17C(0); func_8004582C_hmC17C(9); a = func_801D8E54_hmC17C(D_8006EBC8_hmC17C[D_801F4100_hmC17C[5] + 0x2DE4]); b = func_80044924_hmC17C(8); func_8003DB78_hmC17C("WAA DATA"); D_801F4100_hmC17C[0x60] = func_8003D8F4_hmC17C(b, 1, 6); D_801F42BC_hmC17C = 0x12C00; func_8003DB78_hmC17C("MODEL PACK"); D_801F4290_hmC17C = func_8003D8F4_hmC17C(D_801F42BC_hmC17C, 0, 6); D_801F4308_hmC17C[0] = 8; D_801F4308_hmC17C[1] = D_801F4100_hmC17C[0x60]; D_801F4308_hmC17C[2] = a + 0x40; D_801F4308_hmC17C[3] = D_801F4290_hmC17C; D_801F4308_hmC17C[5] = 0; func_80046698_hmC17C(D_801F4308_hmC17C, 0); }

s32 func_8003B610_b23(s32) asm("func_8003B610");
s32 func_80041F0C_b23(s32, s32) asm("func_80041F0C");

void func_801DC270(void) {
    func_8003B610_b23(func_80041F0C_b23(0xA, 0x313064));
    func_8003B610_b23(func_80041F0C_b23(0xA, 0x323064));
    func_8003B610_b23(func_80041F0C_b23(0xA, 0x657A616B));
    func_8003B610_b23(func_80041F0C_b23(0xA, 0x656B6179));
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DC2E8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DCC20);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DD30C);

s32 func_8003D8F4_b24(s32, s32, s32) asm("func_8003D8F4");
s32 func_80044924_b24(s32) asm("func_80044924");
s32 func_8004582C_b24(s32) asm("func_8004582C");
s32 func_80046698_b24(s32 *, s32, s32) asm("func_80046698");
extern s32 D_801F4350_b24 asm("D_801F4350");
extern s32 D_801F4354_b24 asm("D_801F4354");
extern s32 D_801F4360_b24 asm("D_801F4360");

void func_801DDB6C(void) {
    s32 temp_v0;

    func_8004582C_b24(9);
    D_801F4350_b24 = func_8003D8F4_b24(func_80044924_b24(6), 0, 6);
    temp_v0 = func_8003D8F4_b24(func_80044924_b24(7), 0, 6);
    D_801F4354_b24 = temp_v0;
    *(s32 *)(u8 *)(&D_801F4360_b24) = 6;
    *(s32 *)((u8 *)(&D_801F4360_b24) + 8) = 7;
    *(s32 *)((u8 *)(&D_801F4360_b24) + 0xC) = temp_v0;
    *(s32 *)((u8 *)(&D_801F4360_b24) + 0x14) = 0;
    *(s32 *)((u8 *)(&D_801F4360_b24) + 4) = (s32) D_801F4350_b24;
    func_80046698_b24(&D_801F4360_b24, 0, D_801F4350_b24);
}

typedef struct { s16 x, y, w, h; } RDC00;
extern s32 D_801F435C_hmDC00 asm("D_801F435C"); void LoadImage_hmDC00(RDC00 *, s32) asm("LoadImage"); s32 DrawSync_hmDC00(s32) asm("DrawSync"); void func_8003D504_hmDC00(s32) asm("func_8003D504");
void func_801DDC00(void) { RDC00 r = { 0x3C0, 0, 0x20, 0xE0 }; LoadImage_hmDC00(&r, D_801F435C_hmDC00); DrawSync_hmDC00(0); func_8003D504_hmDC00(D_801F435C_hmDC00); }

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DDC68);

s32 func_800DC498_b25(s32, s32) asm("func_800DC498");
s32 func_800DC624_b25() asm("func_800DC624");
extern s32 D_801F4138_b25 asm("D_801F4138");
extern s32 D_801F4380_b25 asm("D_801F4380");
extern s32 D_801F4384_b25 asm("D_801F4384");

void func_801DDDBC(void) {
    func_800DC498_b25(0xE0, 0xC);
    func_800DC624_b25();
    D_801F4384_b25 = 0;
    D_801F4138_b25 = 0;
    D_801F4380_b25 = 0;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F23AC);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F23B4);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DDDFC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DE0E8);

extern s32 D_801F4350_hmF710 asm("D_801F4350"); extern s32 D_801F4354_hmF710 asm("D_801F4354"); extern s32 D_801F438C_hmF710 asm("D_801F438C"); extern s32 D_801F4360_hmF710[8] asm("D_801F4360");
void func_8004582C_hmF710(s32) asm("func_8004582C"); s32 func_80044924_hmF710(s32) asm("func_80044924"); s32 func_8003D8F4_hmF710(s32, s32, s32) asm("func_8003D8F4"); void func_80046698_hmF710(s32 *, s32) asm("func_80046698");
void func_801DF710(void) { func_8004582C_hmF710(9); D_801F4350_hmF710 = func_8003D8F4_hmF710(func_80044924_hmF710(6), 0, 6); D_801F4354_hmF710 = func_8003D8F4_hmF710(func_80044924_hmF710(7), 0, 6); D_801F438C_hmF710 = func_8003D8F4_hmF710(func_80044924_hmF710(2), 0, 6); D_801F4360_hmF710[0] = 2; D_801F4360_hmF710[1] = D_801F438C_hmF710; D_801F4360_hmF710[2] = 6; D_801F4360_hmF710[3] = D_801F4350_hmF710; D_801F4360_hmF710[4] = 7; D_801F4360_hmF710[5] = D_801F4354_hmF710; D_801F4360_hmF710[7] = 0; func_80046698_hmF710(D_801F4360_hmF710, 0); }

typedef struct { u16 a[8]; u16 b[0x5E]; } Ow_hF7DC;
typedef struct { Ow_hF7DC o[60]; u8 p[180]; u16 k[7][8]; } Al_hF7DC;
extern Al_hF7DC D_8006EBF8_hF7DC asm("D_8006EBF8");
s32 func_801DF7DC(s32 c) {
    s32 n = 0;
    s32 i, k;
    Ow_hF7DC *o = &D_8006EBF8_hF7DC.o[c];
    u16 *b = &D_8006EBF8_hF7DC.o[c].b[0];

    for (i = 0; i < 8; i++) {
        for (k = 0; k < 11; k++) {
            if ((o->a[i] >> k) & 1) {
                if (!(b[n] & 0x4000)) {
                    return i;
                }
                n++;
            }
        }
    }
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DF874);

typedef struct { s16 x, y, w, h; } RFB2C;
extern RFB2C D_801F23CC_hmFB2C asm("D_801F23CC"); extern s32 D_801F43D4_hmFB2C asm("D_801F43D4"); extern s32 D_801F4350_hmFB2C asm("D_801F4350"); extern s32 D_801F4354_hmFB2C asm("D_801F4354"); extern s32 D_801F4358_hmFB2C asm("D_801F4358"); extern s32 D_801F438C_hmFB2C asm("D_801F438C");
void LoadImage_hmFB2C(RFB2C *, s32) asm("LoadImage"); s32 DrawSync_hmFB2C(s32) asm("DrawSync"); void func_8003D504_hmFB2C(s32) asm("func_8003D504"); void func_80041C0C_hmFB2C(s32) asm("func_80041C0C");
void func_801DFB2C(void) { RFB2C r = D_801F23CC_hmFB2C; LoadImage_hmFB2C(&r, D_801F43D4_hmFB2C); DrawSync_hmFB2C(0); func_8003D504_hmFB2C(D_801F43D4_hmFB2C); func_8003D504_hmFB2C(D_801F4350_hmFB2C); func_8003D504_hmFB2C(D_801F4354_hmFB2C); func_8003D504_hmFB2C(D_801F4358_hmFB2C); func_80041C0C_hmFB2C(D_801F438C_hmFB2C); func_8003D504_hmFB2C(D_801F438C_hmFB2C); }

typedef struct { u8 pad[0x28]; s32 a; s32 p2; s32 b; } SFBDC;
typedef struct { u8 pad[0x2B98]; u16 t[1]; } SFBDC2;
extern SFBDC D_801F4100_hmFBDC asm("D_801F4100"); extern s16 *D_801F4358_hmFBDC asm("D_801F4358"); extern SFBDC2 D_8006EBC8_hmFBDC asm("D_8006EBC8");
u16 func_801DFBDC(void) { s32 a0 = D_801F4358_hmFBDC[D_801F4100_hmFBDC.a + D_801F4100_hmFBDC.b]; if (a0 != -1) return D_8006EBC8_hmFBDC.t[a0 & 0x3FFF]; return 0; }

typedef struct { u8 pad[0x28]; s32 a; s32 p2; s32 b; } SFC38;
typedef struct { u8 pad[0x2B98]; u16 t[1]; } SFC38b;
extern SFC38 D_801F4100_hmFC38 asm("D_801F4100"); extern s16 *D_801F4358_hmFC38 asm("D_801F4358"); extern SFC38b D_8006EBC8_hmFC38 asm("D_8006EBC8");
extern s32 D_801F32C4_hmFC38 asm("D_801F32C4"); extern s32 D_801F32C8_hmFC38 asm("D_801F32C8"); extern s32 D_801F330C_hmFC38 asm("D_801F330C"); extern s32 D_801F3314_hmFC38 asm("D_801F3314"); extern s32 D_801F4134_hmFC38 asm("D_801F4134"); extern s16 D_801F4390_hmFC38[] asm("D_801F4390");
s32 func_801DFC38(void) { if (D_801F32C4_hmFC38 != 0) { s32 a0 = D_801F4358_hmFC38[D_801F4100_hmFC38.a + D_801F4100_hmFC38.b]; if (a0 == -1) return 0; return D_8006EBC8_hmFC38.t[a0 & 0x3FFF]; } if (D_801F32C8_hmFC38 != 0) { if (D_801F330C_hmFC38 != 0) return D_801F3314_hmFC38; return D_801F4390_hmFC38[D_801F4134_hmFC38]; } return 0; }

typedef struct { u8 pad[0x28]; s32 a; s32 p2; s32 b; } SFD00;
extern SFD00 D_801F4100_hmFD00 asm("D_801F4100"); extern s16 *D_801F4358_hmFD00 asm("D_801F4358"); extern u8 D_8006EBC8_hmFD00[] asm("D_8006EBC8");
u8 func_801DFD00(void) { s32 a0 = D_801F4358_hmFD00[D_801F4100_hmFD00.a + D_801F4100_hmFD00.b]; if (a0 != -1) return D_8006EBC8_hmFD00[(a0 & 0x3FFF) + 0x2D18]; return 0; }

typedef struct { u8 pad[0x2B98]; u16 t[1]; } S5D58;
extern s16 *D_801F4358_hmFD58 asm("D_801F4358"); extern S5D58 D_8006EBC8_hmFD58 asm("D_8006EBC8");
u16 func_801DFD58(s32 a0) { a0 = D_801F4358_hmFD58[a0]; if (a0 != -1) return D_8006EBC8_hmFD58.t[a0 & 0x3FFF]; return 0; }

extern s16 *D_801F4358_hmFD9C asm("D_801F4358"); extern u8 D_8006EBC8_hmFD9C[] asm("D_8006EBC8");
u8 func_801DFD9C(s32 a0) { a0 = D_801F4358_hmFD9C[a0]; if (a0 != -1) return D_8006EBC8_hmFD9C[(a0 & 0x3FFF) + 0x2D18]; return 0; }

extern s32 D_801F4350_b26 asm("D_801F4350");

s32 func_801DFDDC(s32 arg0) {
    return *(u8 *)((u8 *)(((arg0 * 0x2C) + D_801F4350_b26)) + 0x12) & 0xF;
}

extern s32 D_801F4350_b27 asm("D_801F4350");

s32 func_801DFE08(s32 arg0) {
    return *(u8 *)((u8 *)(((arg0 * 0x2C) + D_801F4350_b27)) + 6) - 1;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F23C0);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F23C4);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F23C8);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F23CC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DFE34);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801DFFE0);

typedef struct { u16 a[8]; u16 b[0x5E]; } Ow_h02F4;
typedef struct { Ow_h02F4 o[60]; u8 p[180]; u16 k[7][8]; } Al_h02F4;
extern Al_h02F4 D_8006EBF8_h02F4 asm("D_8006EBF8");
/* Flag every element slot of character c that is no longer unlocked. */
void func_801E02F4(s32 c) {
    s32 n = 0;
    s32 i, k;
    s32 z = c * 204;
    Al_h02F4 *p = &D_8006EBF8_h02F4;
    u16 *b = (u16 *)(z + (s32)&D_8006EBF8_h02F4.o[0].b[0]);
    u16 *k0;
    u16 *a;

    for (i = 0, k0 = &D_8006EBF8_h02F4.k[c][0], a = (u16 *)(z + (s32)p); i < 8; k0++, i++, a++) {
        for (k = 0; k < 11; k++) {
            if ((*a >> k) & 1) {
                if (!((*k0 >> k) & 1)) {
                    b[n] |= 0x4000;
                }
                n++;
            }
        }
    }
}

typedef struct { u16 a[8]; u16 b[0x5E]; } Ow_h03B0;
typedef struct { Ow_h03B0 o[60]; u8 p[180]; u16 k[7][8]; } Al_h03B0;
extern Al_h03B0 D_8006EBF8_h03B0 asm("D_8006EBF8");
s32 func_801E03B0(s32 c) {
    s32 n = 0;
    s32 r = 0;
    s32 i, k;
    u16 *a = &D_8006EBF8_h03B0.o[c].a[0];
    u16 *b = &D_8006EBF8_h03B0.o[c].b[0];

    for (i = 0; i < 8; i++) {
        for (k = 0; k < 11; k++) {
            if ((a[i] >> k) & 1) {
                if (!(b[n] & 0x4000)) {
                    r = i;
                }
                n++;
            }
        }
    }
    return r;
}

typedef struct { u32 w[4]; } T044C;
typedef struct { s32 x0; u8 p[1]; u8 b5; u8 pad[0x2C - 6]; } U044C;
typedef struct { u8 p; u8 b1; u8 pad[0xCA]; } V044C;
extern T044C *D_801F4354_hm044C asm("D_801F4354"); extern U044C *D_801F4350_hm044C asm("D_801F4350"); extern V044C D_8006EBC8_hm044C[] asm("D_8006EBC8");
s32 func_801E044C(s32 a0, s32 a1) { s32 r = 0; U044C *p; if (a0 < 32) { r = (D_801F4354_hm044C[a1].w[0] >> a0) & 1; } else if ((D_801F4354_hm044C[a1].w[1] >> (a0 - 32)) & 1) { r = 1; } if (D_801F4350_hm044C[a1].x0 < 0 && D_801F4350_hm044C[a1].b5 != D_8006EBC8_hm044C[a0].b1) r = 0; return r; }

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E0518);

typedef struct { u16 a[8]; u16 b[0x5E]; } Ow_h057C;
typedef struct { Ow_h057C o[60]; u8 p[180]; u16 k[7][8]; } Al_h057C;
extern Al_h057C D_8006EBF8_h057C asm("D_8006EBF8");
s32 func_801E057C(s16 c, s16 id) {
    s32 n = 0;
    s32 r = 0;
    s32 i, k;
    u16 *a = &D_8006EBF8_h057C.o[c].a[0];
    u16 *b = &D_8006EBF8_h057C.o[c].b[0];

    for (i = 0; i < 8; i++) {
        for (k = 0; k < 11; k++) {
            if ((a[i] >> k) & 1) {
                if (!(b[n] & 0x4000) && (b[n] & 0x3FFF) == id) {
                    r++;
                }
                n++;
            }
        }
    }
    return r;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E0630);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E08D8);

typedef struct { u8 p[6]; u8 b6; u8 pad[0x2C - 7]; } S0A54;
extern S0A54 *D_801F4350_hm0A54 asm("D_801F4350"); extern u16 *D_801F43E0_hm0A54[] asm("D_801F43E0"); extern u8 D_801F4400_hm0A54[] asm("D_801F4400"); u16 func_801DFD58_hm0A54(s32) asm("func_801DFD58");
void func_801E0A54(void) { s32 i; for (i = 0; i < 0xC0; i++) { u16 v = func_801DFD58_hm0A54(i); if ((u16)(v - 1) < 0x7F) { s32 k = D_801F4350_hm0A54[(s16)v].b6 - 1; if (k >= 0) { D_801F43E0_hm0A54[k][D_801F4400_hm0A54[k]] = i; D_801F4400_hm0A54[k]++; } } } }

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E0B28);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E0D34);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E0F34);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E1088);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E1254);

typedef struct { s16 x, y, w, h; } R12DC;
typedef struct { R12DC r; u8 pad[0x4090 - 8]; } S12DC;
extern s32 D_801F4100_hm12DC[] asm("D_801F4100"); extern s32 D_801F32AC_hm12DC asm("D_801F32AC"); extern s32 D_801F32A8_hm12DC asm("D_801F32A8"); extern S12DC D_8007EE88_hm12DC[] asm("D_8007EE88");
#define SETR(r, a, b, c, d) (r)->x = a, (r)->y = b, (r)->w = c, (r)->h = d
void func_801E12DC(void) { D_801F4100_hm12DC[8] = 0xB; D_801F32AC_hm12DC = 1; D_801F32A8_hm12DC = 0; SETR(&D_8007EE88_hm12DC[0].r, 0xFA, 0, 0x106, 0x1C0); SETR(&D_8007EE88_hm12DC[1].r, 0xFA, 0, 0x106, 0x1C0); D_801F4100_hm12DC[0x16] = 1; D_801F4100_hm12DC[0x17] = 1; D_801F4100_hm12DC[0x18] = 5; }
#undef SETR

extern s32 D_801F32E0_b28 asm("D_801F32E0");
extern s32 D_801F32E4_b28 asm("D_801F32E4");

void func_801E134C(void) {
    D_801F32E4_b28 = 3;
    D_801F32E0_b28 = 1;
}

extern s32 D_801F32E0_hm1368 asm("D_801F32E0"); extern s32 D_801F32E4_hm1368 asm("D_801F32E4"); void func_801E12DC_hm1368(void) asm("func_801E12DC");
void func_801E1368(void) { if (D_801F32E0_hm1368 != 0) { if (D_801F32E4_hm1368 == 0) { D_801F32E0_hm1368 = 0; func_801E12DC_hm1368(); } else { D_801F32E4_hm1368--; } } }

extern s32 D_801F4100_hm13B4[] asm("D_801F4100"); extern s32 D_801F43B0_hm13B4 asm("D_801F43B0"); s32 func_800DD798_hm13B4(s32, s32, s32 *) asm("func_800DD798");
s32 func_801E13B4(s32 a0, s32 a1) { switch (a1) { case 0: while (1) { if (func_800DD798_hm13B4(D_801F4100_hm13B4[5], a0, &D_801F43B0_hm13B4) != 0) return a0; if (--a0 < 0) a0 = 7; } case 1: while (1) { if (func_800DD798_hm13B4(D_801F4100_hm13B4[5], a0, &D_801F43B0_hm13B4) != 0) return a0; if (++a0 >= 8) a0 = 0; } } return a0; }

extern s32 D_801F43D0_hm1470 asm("D_801F43D0"); extern s32 D_801F32D0_hm1470 asm("D_801F32D0"); extern s32 D_801F32D4_hm1470 asm("D_801F32D4"); extern s32 D_801F32E8_hm1470 asm("D_801F32E8"); extern s32 D_801F4114_hm1470 asm("D_801F4114"); extern s32 D_801F4390_hm1470 asm("D_801F4390"); extern s32 D_801F4100_hm1470[] asm("D_801F4100");
void func_801D9220_hm1470(s32) asm("func_801D9220"); void func_800DD798_hm1470(s32, s32, s32 *) asm("func_800DD798");
void func_801E1470(s32 a0, s32 a1) { s32 old = D_801F43D0_hm1470; D_801F43D0_hm1470 = a0; if (a0 != old) { D_801F32D0_hm1470 = 1; D_801F32D4_hm1470 = a1; func_801D9220_hm1470(0xC); } else { func_800DD798_hm1470(D_801F4114_hm1470, a0, &D_801F4390_hm1470); func_801D9220_hm1470(1); D_801F32E8_hm1470 = 1; } D_801F4100_hm1470[0x16] = 1; D_801F4100_hm1470[0x17] = 1; D_801F4100_hm1470[0x18] = 2; D_801F4100_hm1470[9] = 0; }

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E150C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E1DC8);

s32 func_801D79D0_b29(s32, s32, s32, s32) asm("func_801D79D0");
extern s32 D_8007EE0C_b29 asm("D_8007EE0C");

void func_801E2F24(void) {
    func_801D79D0_b29(0, D_8007EE0C_b29 + 0x14, 1, 3);
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E2F58);

extern s32 D_801F4100_hm5318[] asm("D_801F4100"); extern s32 D_801F4408_hm5318 asm("D_801F4408"); extern s32 D_801F4410_hm5318 asm("D_801F4410"); extern s32 D_801F4418_hm5318[8] asm("D_801F4418");
void func_8004582C_hm5318(s32) asm("func_8004582C"); s32 func_80044924_hm5318(s32) asm("func_80044924"); s32 func_8003D8F4_hm5318(s32, s32, s32) asm("func_8003D8F4"); void func_80046698_hm5318(s32 *, s32) asm("func_80046698");
void func_801E5318(void) { func_8004582C_hm5318(9); D_801F4100_hm5318[0x60] = func_8003D8F4_hm5318(func_80044924_hm5318(8), 0, 6); D_801F4408_hm5318 = func_8003D8F4_hm5318(func_80044924_hm5318(0xA), 0, 6); D_801F4410_hm5318 = func_8003D8F4_hm5318(func_80044924_hm5318(0xB), 0, 6); D_801F4418_hm5318[0] = 8; D_801F4418_hm5318[1] = D_801F4100_hm5318[0x60]; D_801F4418_hm5318[2] = 0xA; D_801F4418_hm5318[3] = D_801F4408_hm5318; D_801F4418_hm5318[4] = 0xB; D_801F4418_hm5318[5] = D_801F4410_hm5318; D_801F4418_hm5318[7] = 0; func_80046698_hm5318(D_801F4418_hm5318, 0); }

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E53E8);

typedef struct { s16 x, y, w, h; } R554C;
typedef struct { R554C r; u8 pad[0x4090 - 8]; } S554C;
extern s32 D_801F36DC_hm554C asm("D_801F36DC"); extern s32 D_801F414C_hm554C asm("D_801F414C"); extern S554C D_8007EE88_hm554C[] asm("D_8007EE88");
#define SETR(r, a, b, c, d) (r)->x = a, (r)->y = b, (r)->w = c, (r)->h = d
void func_801E554C(void) { D_801F36DC_hm554C = 1; D_801F414C_hm554C = 2; SETR(&D_8007EE88_hm554C[0].r, 0, 0, 0x100, 0x1C0); SETR(&D_8007EE88_hm554C[1].r, 0, 0, 0x100, 0x1C0); }
#undef SETR

typedef struct { s16 x, y, w, h; } R559C;
typedef struct { R559C r; u8 pad[0x4090 - 8]; } S559C;
extern s32 D_801F36E0_hm559C asm("D_801F36E0"); extern s32 D_801F414C_hm559C asm("D_801F414C"); extern S559C D_8007EE88_hm559C[] asm("D_8007EE88");
#define SETR(r, a, b, c, d) (r)->x = a, (r)->y = b, (r)->w = c, (r)->h = d
void func_801E559C(void) { D_801F36E0_hm559C = 1; D_801F414C_hm559C = 0; SETR(&D_8007EE88_hm559C[0].r, 0x100, 0, 0x100, 0x1C0); SETR(&D_8007EE88_hm559C[1].r, 0x100, 0, 0x100, 0x1C0); }
#undef SETR

typedef struct { s16 x, y, w, h; } R55E8;
typedef struct { R55E8 r; u8 pad[0x4090 - 8]; } S55E8;
extern s32 D_801F36E0_hm55E8 asm("D_801F36E0"); extern s32 D_801F36DC_hm55E8 asm("D_801F36DC"); extern S55E8 D_8007EE88_hm55E8[] asm("D_8007EE88");
#define SETR(r, a, b, c, d) (r)->x = a, (r)->y = b, (r)->w = c, (r)->h = d
void func_801E55E8(void) { D_801F36E0_hm55E8 = 0; D_801F36DC_hm55E8 = 0; SETR(&D_8007EE88_hm55E8[0].r, 0, 0, 0x200, 0x1C0); SETR(&D_8007EE88_hm55E8[1].r, 0, 0, 0x200, 0x1C0); }
#undef SETR

extern s32 D_801F4438_b30 asm("D_801F4438");
extern s32 D_801F443C_b30 asm("D_801F443C");

void func_801E5630(s32 arg0, s32 arg1) {
    D_801F4438_b30 = arg0;
    D_801F443C_b30 = arg1;
}

extern s32 D_801F4438_hm5644 asm("D_801F4438"); extern s32 D_801F443C_hm5644 asm("D_801F443C"); void func_801E554C_hm5644(void) asm("func_801E554C"); void func_801E559C_hm5644(void) asm("func_801E559C");
void func_801E5644(void) { s32 v = D_801F4438_hm5644; if (v != 0) { if (D_801F443C_hm5644 == 0) { switch (v) { case 1: func_801E554C_hm5644(); break; case 2: func_801E559C_hm5644(); break; } D_801F4438_hm5644 = 0; } else { D_801F443C_hm5644--; } } }

typedef struct { s16 x, y, w, h; } R56C0;
typedef struct { R56C0 r; u8 pad[0x4090 - 8]; } S56C0;
extern s32 D_801F4100_hm56C0[] asm("D_801F4100"); extern s32 D_801F36DC_hm56C0 asm("D_801F36DC"); extern S56C0 D_8007EE88_hm56C0[] asm("D_8007EE88");
#define SETR(r, a, b, c, d) (r)->x = a, (r)->y = b, (r)->w = c, (r)->h = d
void func_801E56C0(void) { if (D_801F36DC_hm56C0 != 0) { if (D_801F4100_hm56C0[0x13] == 0) { D_801F36DC_hm56C0 = 0; SETR(&D_8007EE88_hm56C0[0].r, 0, 0, 0x200, 0x1C0); SETR(&D_8007EE88_hm56C0[1].r, 0, 0, 0x200, 0x1C0); } else { D_801F4100_hm56C0[0x13]--; } } }
#undef SETR

typedef struct { s16 x, y, w, h; } R5730;
typedef struct { R5730 r; u8 pad[0x4090 - 8]; } S5730;
extern s32 D_801F36E0_hm5730 asm("D_801F36E0"); extern s32 D_801F4120_hm5730 asm("D_801F4120"); extern S5730 D_8007EE88_hm5730[] asm("D_8007EE88");
#define SETR(r, a, b, c, d) (r)->x = a, (r)->y = b, (r)->w = c, (r)->h = d
void func_801E5730(void) { if (D_801F36E0_hm5730 != 0 && D_801F4120_hm5730 >= 0x11) { D_801F36E0_hm5730 = 0; SETR(&D_8007EE88_hm5730[0].r, 0, 0, 0x200, 0x1C0); SETR(&D_8007EE88_hm5730[1].r, 0, 0, 0x200, 0x1C0); } }
#undef SETR

typedef struct { u8 pad[0xF44]; u16 m; u8 pad2[0xF51 - 0xF46]; u8 b; u8 pad3[0xF64 - 0xF52]; u16 a[0x30]; } S5794;
extern S5794 D_8006EBC8_hm5794 asm("D_8006EBC8");
void func_801E5794(s32 a0) { u16 *p = D_8006EBC8_hm5794.a; s32 i; if (a0 != 0x13) return; if (D_8006EBC8_hm5794.m == 0x40) { D_8006EBC8_hm5794.b = 0x32; for (i = 0; i < 0x30; i++) { if ((p[i] & 0x3FFF) == 0xDA) p[i] = (p[i] & 0x4000) | 0x9A; if ((p[i] & 0x3FFF) == 0xDB) p[i] = (p[i] & 0x4000) | 0x9B; } } else { D_8006EBC8_hm5794.b = a0; for (i = 0; i < 0x30; i++) { if ((p[i] & 0x3FFF) == 0x9A) p[i] = (p[i] & 0x4000) | 0xDA; if ((p[i] & 0x3FFF) == 0x9B) p[i] = (p[i] & 0x4000) | 0xDB; } } }

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E5888);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E59BC);

typedef struct { u8 pad[0x2710]; u32 w[2]; } S7318;
typedef struct { u8 pad[0x48]; s32 n; } T7318;
extern S7318 D_8006EBC8_hm7318 asm("D_8006EBC8"); extern T7318 D_801F4100_hm7318 asm("D_801F4100"); extern s16 *D_801F4444_hm7318 asm("D_801F4444");
void func_801E7318(void) { s32 i; D_801F4100_hm7318.n = 0; for (i = 0x3F; i >= 0; i--) D_801F4444_hm7318[i] = 0; for (i = 0; i < 0x40; i++) { s32 w, b; if (i < 32) { w = 0; b = i; } else { w = 1; b = i - 32; } if (D_8006EBC8_hm7318.w[w] & (1 << b)) { D_801F4444_hm7318[D_801F4100_hm7318.n] = i + 1; D_801F4100_hm7318.n++; } } if (D_801F4100_hm7318.n < 0xF) D_801F4100_hm7318.n = 0xF; }

extern s32 D_801F4148_hm73F4 asm("D_801F4148"); extern s16 *D_801F4444_hm73F4 asm("D_801F4444");
s32 func_801E73F4(s32 a0) { if (a0 < D_801F4148_hm73F4) return D_801F4444_hm73F4[a0]; return 0; }

typedef struct { s16 x, y, w, h; } Rc_h742C;
typedef struct { u8 p[0x10]; s32 w10, w14, w18, w1C, w20, w24, w28, w2C, w30, w34, w38, w3C, w40, w44, w48, w4C, w50; } Mn_h742C;
extern s32 func_8003D8F4_h742C(s32, s32, s32) asm("func_8003D8F4");
extern void func_8004582C_h742C(s32) asm("func_8004582C");
extern s32 func_80044924_h742C(s32) asm("func_80044924");
extern void func_80045F14_h742C(s32, s32, s32) asm("func_80045F14");
extern void func_80044EE0_h742C(s32) asm("func_80044EE0");
extern void func_801D85A8_h742C() asm("func_801D85A8");
extern void func_801E7318_h742C() asm("func_801E7318");
extern s32 D_801F4444_h742C asm("D_801F4444");
extern s32 D_801F4440_h742C asm("D_801F4440");
extern Mn_h742C D_801F4100_h742C asm("D_801F4100");
extern s32 D_801F4448_h742C asm("D_801F4448");
extern s32 D_801F444C_h742C asm("D_801F444C");
extern s32 D_801F4450_h742C asm("D_801F4450");
extern s32 D_801F4460_h742C asm("D_801F4460");
extern s32 D_801F40D4_h742C asm("D_801F40D4");
void func_801E742C(void) {
    u8 unused[0x20];
    Rc_h742C r = { 0x220, 0, 0x20, 0x100 };
    s32 b;

    D_801F4444_h742C = func_8003D8F4_h742C(0x80, 0, 6);
    func_8004582C_h742C(9);
    b = func_8003D8F4_h742C(func_80044924_h742C(0xB5), 0, 6);
    D_801F4440_h742C = b;
    func_80045F14_h742C(0xB5, b, 0);
    func_80044EE0_h742C(0);
    func_801D85A8_h742C();
    D_801F4100_h742C.w4C = 0;
    D_801F4100_h742C.w28 = 0;
    D_801F4100_h742C.w20 = 0;
    D_801F4448_h742C = 1;
    D_801F444C_h742C = 0;
    D_801F4450_h742C = 0;
    D_801F4100_h742C.w50 = 4;
    func_801E7318_h742C();
    D_801F4100_h742C.w10 = 0;
    D_801F4100_h742C.w34 = 0;
    D_801F4100_h742C.w30 = 0;
    D_801F4450_h742C = 0;
    D_801F4460_h742C = 0;
    D_801F40D4_h742C = 0x80;
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } PFT4_7534;
extern PFT4_7534 *D_1F800014_hm7534 asm("D_1F800014");
void AddPrim_hm7534(void *, void *) asm("AddPrim");
void func_801E7534(s32 x, s32 y, void *ot, s32 col) { PFT4_7534 *p = D_1F800014_hm7534; D_1F800014_hm7534 = p + 1; p->x0 = x; p->y0 = y; p->x1 = x + 0xFF; p->y1 = y; p->x2 = x; p->y2 = y + 0xFF; p->x3 = x + 0xFF; p->y3 = y + 0xFF; p->u0 = 0; p->v0 = 0; p->u1 = 0xFF; p->v1 = 0; p->u2 = 0; p->v2 = 0xFF; p->u3 = 0xFF; p->v3 = 0xFF; p->tpage = 0x89; p->clut = 0x7000; *(s32 *)&p->r0 = col; ((u8 *)p)[3] = 9; p->code = 0x2C; AddPrim_hm7534(ot, p); }

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E75D8);

typedef struct { u8 pad[0x7C]; s32 a[0x40]; } S7D00;
extern S7D00 D_801F4100_hm7D00 asm("D_801F4100"); extern u8 D_801F3700_hm7D00[][0x12] asm("D_801F3700"); extern u8 D_801F391C_hm7D00[][0x12] asm("D_801F391C"); s32 func_801D5210_hm7D00(u8 *, s32) asm("func_801D5210");
void func_801E7D00(s32 a0) { s32 i; switch (a0) { case 0: for (i = 0; i < 0x1E; i++) D_801F4100_hm7D00.a[i + 5] = func_801D5210_hm7D00(D_801F3700_hm7D00[i], i + 5); break; case 1: for (i = 0; i < 0x1D; i++) D_801F4100_hm7D00.a[i + 5] = func_801D5210_hm7D00(D_801F391C_hm7D00[i], i + 5); break; } }

s32 PadInfoAct_b31(s32, s32, s32) asm("PadInfoAct");

s32 func_801E7DD0(void) {
    return PadInfoAct_b31(0, -1, 1) != 0;
}

extern u8 D_8007E9FC_b32 asm("D_8007E9FC");

s32 func_801E7DF8(void) {
    return D_8007E9FC_b32 != 0;
}

typedef struct { s32 a[8]; } T7E08;
extern T7E08 D_801F246C_hm7E08 asm("D_801F246C"); extern s32 D_80071C78_hm7E08 asm("D_80071C78");
s32 func_801E7E08(s32 a0) { T7E08 t = D_801F246C_hm7E08; return D_80071C78_hm7E08 & t.a[a0]; }

typedef struct { s32 a[8]; } T7E78;
typedef struct { u8 pad[0x30B0]; s32 v; } S7E78;
extern T7E78 D_801F246C_hm7E78 asm("D_801F246C"); extern S7E78 D_8006EBC8_hm7E78 asm("D_8006EBC8");
void func_801E7E78(s32 a0) { T7E78 t = D_801F246C_hm7E78; D_8006EBC8_hm7E78.v ^= t.a[a0]; }

extern u32 D_800641A4_hm7EF0 asm("D_800641A4"); extern u32 D_800641A8_hm7EF0 asm("D_800641A8"); extern u32 D_800641AC_hm7EF0 asm("D_800641AC"); extern u32 D_800641B0_hm7EF0 asm("D_800641B0");
void func_801E7EF0(s32 a0, s32 a1, s32 a2) { u32 *p; switch (a0) { case 0: p = &D_800641A4_hm7EF0; break; case 1: p = &D_800641AC_hm7EF0; break; case 2: p = &D_800641A8_hm7EF0; break; case 3: p = &D_800641B0_hm7EF0; break; } *p = (*p & ~(0xF << (a1 * 4))) | ((a2 & 0xF) << (a1 * 4)); }

s32 func_80022238_hm7F84(s32, s32) asm("func_80022238"); void func_801E7EF0_hm7F84(s32, s32, s32) asm("func_801E7EF0");
void func_801E7F84(s32 a0, s32 a1, s32 a2) { s32 t = func_80022238_hm7F84(a0, a1); func_801E7EF0_hm7F84(a0, a1, func_80022238_hm7F84(a0, a2)); func_801E7EF0_hm7F84(a0, a2, t); }

extern s32 D_800641A4_b33 asm("D_800641A4");
extern s32 D_800641A8_b33 asm("D_800641A8");
extern s32 D_800641AC_b33 asm("D_800641AC");
extern s32 D_800641B0_b33 asm("D_800641B0");

void func_801E7FF8(s32 arg0) {
    switch (arg0) {                                 /* irregular */
    case 0:
        D_800641A4_b33 = 0x76543201;
        D_800641AC_b33 = 0x3210;
        return;
    case 1:
        D_800641A8_b33 = 0x76543201;
        D_800641B0_b33 = 0x3210;
        return;
    }
}

typedef struct { u8 pad[0x30B0]; s32 v; } S804C;
extern s32 D_8007E7A4_hm804C asm("D_8007E7A4"); extern u8 D_801F3B28_hm804C[][20] asm("D_801F3B28"); extern s32 D_801F4100_hm804C[] asm("D_801F4100"); extern s32 D_801F40D4_hm804C asm("D_801F40D4"); extern u8 D_8006B43D_hm804C asm("D_8006B43D"); extern S804C D_8006EBC8_hm804C asm("D_8006EBC8"); extern s32 D_801F4150_hm804C asm("D_801F4150");
void func_801D85A8_hm804C(void) asm("func_801D85A8"); void func_801D6618_hm804C(s32) asm("func_801D6618"); s32 func_801D5210_hm804C(u8 *, s32) asm("func_801D5210");
void func_801E804C(void) { func_801D85A8_hm804C(); func_801D6618_hm804C(0); D_801F4100_hm804C[0x43] = func_801D5210_hm804C(D_801F3B28_hm804C[D_8007E7A4_hm804C], 0x24); D_801F4100_hm804C[0x13] = 0; D_801F4100_hm804C[0xA] = 0; D_801F4100_hm804C[8] = 0; D_801F4100_hm804C[0xC] = 0; D_801F40D4_hm804C = 0x80; D_801F4100_hm804C[4] = 0; if (D_8006B43D_hm804C) D_8006EBC8_hm804C.v |= 0x400; else D_8006EBC8_hm804C.v &= ~0x400; D_801F4150_hm804C = 4; }

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E8110);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E8878);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E89A4);

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } PF4_8AD0;
extern PF4_8AD0 *D_1F800014_hm8AD0 asm("D_1F800014");
void AddPrim_hm8AD0(void *, void *) asm("AddPrim");
void func_801E8AD0(s32 x, s32 y, void *ot) { PF4_8AD0 *p = D_1F800014_hm8AD0; D_1F800014_hm8AD0 = p + 1; ((u8 *)p)[3] = 5; p->code = 0x28; p->x0 = x; p->y0 = y; p->x1 = x + 0x52; p->y1 = y; p->x2 = x; p->y2 = y + 0x14; p->x3 = x + 0x52; p->y3 = y + 0x14; p->r0 = 0xA0; p->g0 = 0x60; p->b0 = 0; AddPrim_hm8AD0(ot, p); }

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F246C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E8B50);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E8C84);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E904C);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F24A0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E91A8);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E9390);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F24F0);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F24FC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E9544);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E9718);

extern s32 D_8007EE0C_m2c_b2 asm("D_8007EE0C");
s32 func_801D68BC_b2(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
s32 func_801D68A8_b2(s32, s32) asm("func_801D68A8");
s32 func_801D5C04_b2(s32, s32, s32, s32) asm("func_801D5C04");
extern s32 D_800E6968_b2 asm("D_800E6968");
extern s32 D_801F4000_b2 asm("D_801F4000");
void func_801E98CC(s32 arg0, s32 arg1)
{
  s32 temp_s0;
  s32 temp_s6;
  func_801D68BC_b2(arg0, arg1, D_801F4000_b2, 0x50, D_8007EE0C_m2c_b2 + 0x10, 0, 0x808080);
  temp_s6 = arg0 + 0xC;
  func_801D68BC_b2(temp_s6, arg1 + 8, D_801F4000_b2, 0x48, D_8007EE0C_m2c_b2 + 0x10, 0, 0x808080);
  func_801D5C04_b2(func_801D68A8_b2(D_800E6968_b2, 0x7F), (temp_s0 = arg0 + 0x18), arg1 + 0x28, 0x808080);
  func_801D68BC_b2(temp_s6, arg1 + 0x38, D_801F4000_b2, 0x49, D_8007EE0C_m2c_b2 + 0x10, 0, 0x808080);
  func_801D5C04_b2(func_801D68A8_b2(D_800E6968_b2, 0x80), temp_s0, arg1 + 0x58, 0x808080);
}

extern s32 func_801E7DF8_h99F4(s32) asm("func_801E7DF8");
extern void func_801E904C_h99F4(s32, s32, s32) asm("func_801E904C");
extern void func_801E91A8_h99F4(s32, s32) asm("func_801E91A8");
extern void func_801E9390_h99F4(s32, s32, s32) asm("func_801E9390");
extern void func_801E9544_h99F4(s32, s32) asm("func_801E9544");
extern void func_801E9718_h99F4(s32, s32, s32) asm("func_801E9718");
extern void func_801E98CC_h99F4(s32, s32) asm("func_801E98CC");
extern s32 D_801F4134_h99F4 asm("D_801F4134");
extern u32 *D_8007EE0C_h99F4 asm("D_8007EE0C");
extern void func_801D6974_h99F4(s32, s32, s32, u32 *) asm("func_801D6974");
void func_801E99F4(s32 a) {
    s32 col;
    s32 x, y, n, m;

    col = func_801E7DF8_h99F4(a) == 0 ? 0x404040 : 0x808080;
    func_801E904C_h99F4(a, 0x20, 0x18);
    if (a == 0) {
        func_801E91A8_h99F4(0x20, 0x50);
        func_801E9390_h99F4(0x20, 0x132, col);
    } else {
        func_801E9544_h99F4(0x20, 0x50);
        func_801E9718_h99F4(0x20, 0x132, col);
    }
    func_801E98CC_h99F4(0x178, 0x132);
    if (D_801F4134_h99F4 >= 8) {
        x = 0x20;
        y = 0x132;
        n = D_801F4134_h99F4 - 8;
    } else {
        x = 0x20;
        y = 0x50;
        n = D_801F4134_h99F4;
    }
    m = n * 24 + 0x14;
    y += m;
    func_801D6974_h99F4(x - 0x10, y, 1, D_8007EE0C_h99F4 + 1);
}

extern s32 D_801F4468_hm9AE8 asm("D_801F4468"); extern s32 D_801F36EC_hm9AE8 asm("D_801F36EC"); extern s32 D_801F420C_hm9AE8 asm("D_801F420C"); extern u8 D_801F3B28_hm9AE8[][20] asm("D_801F3B28");
void func_8004582C_hm9AE8(s32) asm("func_8004582C"); s32 func_80044924_hm9AE8(s32) asm("func_80044924"); s32 func_8003D8F4_hm9AE8(s32, s32, s32) asm("func_8003D8F4"); void func_80045F14_hm9AE8(s32, s32, s32) asm("func_80045F14"); s32 func_801D5210_hm9AE8(u8 *, s32) asm("func_801D5210");
void func_801E9AE8(s32 a0) { s32 h; func_8004582C_hm9AE8(5); h = func_8003D8F4_hm9AE8(func_80044924_hm9AE8(a0 + 0x725), 0, 6); D_801F4468_hm9AE8 = h; func_80045F14_hm9AE8(a0 + 0x725, h, 0); D_801F36EC_hm9AE8 = 1; D_801F420C_hm9AE8 = func_801D5210_hm9AE8(D_801F3B28_hm9AE8[a0], 0x24); }

void func_8003D504_b34(s32) asm("func_8003D504");
s32 func_80044EE0_b34(s32) asm("func_80044EE0");
s32 func_800DC7EC_b34(s32, s32, s32, s32, s32) asm("func_800DC7EC");
extern s32 D_801F36EC_b34 asm("D_801F36EC");
extern s32 D_801F36FC_b34 asm("D_801F36FC");
extern s32 D_801F4468_b34 asm("D_801F4468");

void func_801E9B80(void) {
    if ((func_80044EE0_b34(1) == 0) && (D_801F36EC_b34 != 0)) {
        D_801F36EC_b34 = 0;
        func_800DC7EC_b34(D_801F4468_b34, 0x100, 0x1FD, 0x380, 0);
        D_801F36FC_b34 = 1;
        func_8003D504_b34(D_801F4468_b34);
    }
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E9BEC);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801E9D38);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EA648);

typedef struct { s16 x, y, w, h; } RAA28;
extern s32 D_801F31A4_hmAA28 asm("D_801F31A4"); extern s32 D_801F44B8_hmAA28 asm("D_801F44B8"); void LoadImage_hmAA28(RAA28 *, s32) asm("LoadImage"); s32 DrawSync_hmAA28(s32) asm("DrawSync"); void func_8003D504_hmAA28(s32) asm("func_8003D504");
void func_801EAA28(void) { RAA28 r; if (D_801F31A4_hmAA28 == 0) { r.x = 0x200; r.y = 0xE0; r.w = 0x80; r.h = 0xE0; LoadImage_hmAA28(&r, D_801F44B8_hmAA28); DrawSync_hmAA28(0); func_8003D504_hmAA28(D_801F44B8_hmAA28); } }

extern s8 D_8006B458_b35 asm("D_8006B458");
extern s8 D_8007E9FD_b35 asm("D_8007E9FD");
extern s16 D_8007EE08_b35 asm("D_8007EE08");

void func_801EAA90(void) {
    D_8006B458_b35 = 1;
    D_8007E9FD_b35 = 0;
    D_8007EE08_b35 = 0;
}

extern s8 D_8006B458_b36 asm("D_8006B458");

void func_801EAAB0(void) {
    D_8006B458_b36 = 0;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EAABC);

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; u32 term; } LF4_B080;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1; } LF2_B080;
extern u8 *D_1F800014_hmB080 asm("D_1F800014"); void AddPrim_hmB080(void *, void *) asm("AddPrim");
void func_801EB080(s32 bx, s32 by, s32 k, void *ot) { LF4_B080 *p; LF2_B080 *q; s32 x = bx + k * 34 + 8; s32 y = by + 0xE; if (k >= 8) { x = bx + (k - 8) * 34 + 8; y = by + 0x30; } p = (LF4_B080 *)D_1F800014_hmB080; D_1F800014_hmB080 = (u8 *)(p + 1); ((u8 *)p)[3] = 6; p->code = 0x4C; p->term = 0x55555555; p->x0 = x - 1; p->y0 = y - 1; p->x1 = x + 0x20; p->y1 = y - 1; p->x2 = x + 0x20; p->y2 = y + 0x20; p->x3 = x - 1; p->y3 = y + 0x20; p->r0 = 0xFF; p->g0 = 0xFF; p->b0 = 0xFF; AddPrim_hmB080(ot, p); q = (LF2_B080 *)D_1F800014_hmB080; D_1F800014_hmB080 = (u8 *)(q + 1); ((u8 *)q)[3] = 3; q->code = 0x40; q->x0 = x - 1; q->y0 = y + 0x20; q->x1 = x - 1; q->y1 = y - 1; q->r0 = 0xFF; q->g0 = 0xFF; q->b0 = 0xFF; AddPrim_hmB080(ot, q); }

extern s32 D_801F4B98_hmB1B8[][2] asm("D_801F4B98"); extern s32 D_801F3CB0_hmB1B8 asm("D_801F3CB0"); extern char D_801F46D0_hmB1B8[][2][0x28] asm("D_801F46D0"); char *strstr_hmB1B8(char *, char *) asm("strstr");
s32 func_801EB1B8(s32 a0) { return strstr_hmB1B8(D_801F46D0_hmB1B8[D_801F4B98_hmB1B8[a0][D_801F3CB0_hmB1B8]][D_801F3CB0_hmB1B8], "USCHRO") != 0; }

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EB224);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EB36C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EB530);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F2D04);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EB7C0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EBD44);

extern u8 D_801F44B0_hBE98[] asm("D_801F44B0");
extern s32 D_801F3C84_hBE98 asm("D_801F3C84");
extern s32 D_801F4474_hBE98 asm("D_801F4474");
extern s32 D_801F3C7C_hBE98 asm("D_801F3C7C");
extern s32 D_801F4480_hBE98[] asm("D_801F4480");
extern void func_801EBD44_hBE98(u8, u8, u8) asm("func_801EBD44");
extern s32 func_80044DD4_hBE98() asm("func_80044DD4");
extern void func_800DC7EC_hBE98(s32, s32, s32, s32, s32) asm("func_800DC7EC");
/* Upload one waiting page per call; 0 once none are left. */
s32 func_801EBE98(void) {
    func_801EBD44_hBE98(D_801F44B0_hBE98[0], D_801F44B0_hBE98[1], D_801F44B0_hBE98[2]);
    if (D_801F3C84_hBE98 == 0) {
        return 0;
    }
    if (D_801F4474_hBE98 == 0 && func_80044DD4_hBE98() == 0 && D_801F3C7C_hBE98 >= 2) {
        func_800DC7EC_hBE98(D_801F4480_hBE98[D_801F3C84_hBE98 - 1], 0, D_801F3C84_hBE98 + 0x1C0, 0x2C0, (D_801F3C84_hBE98 - 1) << 6);
        D_801F3C84_hBE98--;
    }
    return 1;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EBF68);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EC158);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EC2D0);

extern s32 D_801F44C0_b37 asm("D_801F44C0");
extern s32 D_801F44C4_b37 asm("D_801F44C4");
extern s32 D_801F44C8_b37 asm("D_801F44C8");

void func_801EE910(s32 arg0) {
    D_801F44C0_b37 = arg0;
    D_801F44C4_b37 = arg0 + 4;
    D_801F44C8_b37 = 0;
}

extern s32 *D_801F44C0_b38 asm("D_801F44C0");
extern s32 D_801F44C8_b38 asm("D_801F44C8");

void func_801EE930(void) {
    *D_801F44C0_b38 = D_801F44C8_b38;
    D_801F44C8_b38 = 0;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EE950);

extern u8 *D_801F44C4_hmE9EC asm("D_801F44C4"); extern u32 D_801F44C8_hmE9EC asm("D_801F44C8"); extern u8 D_801F3D28_hmE9EC[] asm("D_801F3D28");
void func_801EE9EC(s32 v, s32 n) { while (n > 0) { u8 *p = D_801F44C4_hmE9EC; u32 pos = D_801F44C8_hmE9EC; s32 sh = pos & 7; u8 *m = &D_801F3D28_hmE9EC[sh]; s32 k = 8 - sh; p += pos >> 3; n -= k; *p = (*p & *m) | (v << sh); if (n < 0) k += n; v >>= k; D_801F44C8_hmE9EC += k; } }

/* twin of func_800DC308 */
extern s32 D_801F44D0;
void func_801EEA68(void) {
    D_801F44D0 = 1;
}

/* twin of func_800DC308 */
extern s32 D_801F44D4;
void func_801EEA78(void) {
    D_801F44D4 = 1;
}

/* twin of func_800DC308 */
extern s32 D_801F44DC;
void func_801EEA88(void) {
    D_801F44DC = 1;
}

/* twin of func_800DC308 */
extern s32 D_801F44D8;
void func_801EEA98(void) {
    D_801F44D8 = 1;
}

extern s32 D_801F44D0_hmEAA8[] asm("D_801F44D0");
s32 func_801EEAA8(void) { s32 i; for (i = 0; i < 4; i++) { if (D_801F44D0_hmEAA8[i] == 1) { D_801F44D0_hmEAA8[i] = 0; return i; } } return -1; }

extern s32 D_801F3D30_hmEAE8 asm("D_801F3D30"); extern s32 D_801F44D0_hmEAE8[] asm("D_801F44D0"); s32 UnDeliverEvent_hmEAE8(u32, s32) asm("UnDeliverEvent");
void func_801EEAE8(void) { s32 i; D_801F3D30_hmEAE8 = 0; for (i = 3; i >= 0; i--) D_801F44D0_hmEAE8[i] = 0; UnDeliverEvent_hmEAE8(0xF4000001, 4); UnDeliverEvent_hmEAE8(0xF4000001, 0x8000); UnDeliverEvent_hmEAE8(0xF4000001, 0x100); UnDeliverEvent_hmEAE8(0xF4000001, 0x2000); }

extern s32 D_801F4B80_hmEB68 asm("D_801F4B80"); extern s32 D_801F4B84_hmEB68 asm("D_801F4B84"); extern s32 D_801F4B88_hmEB68 asm("D_801F4B88"); extern s32 D_801F4B8C_hmEB68 asm("D_801F4B8C"); s32 TestEvent_hmEB68(s32) asm("TestEvent");
s32 func_801EEB68(void) { while (1) { if (TestEvent_hmEB68(D_801F4B80_hmEB68) == 1) return 0; if (TestEvent_hmEB68(D_801F4B84_hmEB68) == 1) return 1; if (TestEvent_hmEB68(D_801F4B88_hmEB68) == 1) return 2; if (TestEvent_hmEB68(D_801F4B8C_hmEB68) == 1) return 3; } }

s32 TestEvent_b39(s32) asm("TestEvent");
extern s32 D_801F4B80_b39 asm("D_801F4B80");
extern s32 D_801F4B84_b39 asm("D_801F4B84");
extern s32 D_801F4B88_b39 asm("D_801F4B88");
extern s32 D_801F4B8C_b39 asm("D_801F4B8C");

void func_801EEC00(void) {
    TestEvent_b39(D_801F4B80_b39);
    TestEvent_b39(D_801F4B84_b39);
    TestEvent_b39(D_801F4B88_b39);
    TestEvent_b39(D_801F4B8C_b39);
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EEC58);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EEE38);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EEE98);

extern s32 D_801F3CA8_hmEEF8 asm("D_801F3CA8"); extern char D_801F3110_hmEEF8[] asm("D_801F3110");
s32 func_80029684_hmEEF8() asm("func_80029684"); char *strcat_hmEEF8(char *, char *) asm("strcat"); s32 firstfile_hmEEF8(char *, u8 *) asm("firstfile"); u8 *nextfile_hmEEF8(u8 *) asm("nextfile");
s32 func_801EEEF8(s32 a0, s32 a1, u8 *d, s32 *a3) { char buf[0x88]; s32 i, n; if (D_801F3CA8_hmEEF8 != 0) return -1; func_80029684_hmEEF8(buf, "bu%d%d:", (a0 >> 4) & 0xF, a0 & 0xF); strcat_hmEEF8(buf, D_801F3110_hmEEF8); n = 0; for (i = 2; i != -1; i--) { if (firstfile_hmEEF8(buf, d) == (s32)d) { do { n++; d += 0x28; } while (nextfile_hmEEF8(d) == d); break; } n = 0; } *a3 = n; return 0; }

extern s32 D_801F3CA8_o asm("D_801F3CA8");
extern s32 D_801F4668_o asm("D_801F4668");
extern char D_801F3114_o[] asm("D_801F3114");
s32 sprintf_o(char *, char *, ...) asm("func_80029684");
s32 open_o(char *, s32) asm("open");
s32 lseek_o(s32, s32, s32) asm("lseek");
s32 write_o(s32, void *, s32) asm("write");
void func_801EEAE8_o(void) asm("func_801EEAE8");
void func_801EEC00_o(void) asm("func_801EEC00");

/* Start an asynchronous memory-card write of `size` bytes at `offset` in file `name` on card
 * `port` (high nibble = port, low = slot). Returns 0 once queued, -1 if busy or on error. */
s32 func_801EEFD4(s32 port, char *name, void *buf, s32 offset, s32 size) {
    char path[32];
    s32 fd;
    s32 ret;

    if (D_801F3CA8_o != 0) {
        return -1;
    }
    sprintf_o(path, D_801F3114_o, (port >> 4) & 0xF, port & 0xF, name);
    D_801F4668_o = 0;
    fd = open_o(path, 0x8002);
    if (fd != -1) {
        lseek_o(fd, offset, 0);
        D_801F4668_o = fd;
        func_801EEAE8_o();
        func_801EEC00_o();
        ret = write_o(fd, buf, size);
        if (ret != -1) {
            ret = 0;
            D_801F3CA8_o = 4;
        }
    } else {
        ret = -1;
    }
    return ret;
}

/* near-twin of func_801EEFD4 (2 immediates changed) */
extern s32 D_801F3CA8_o_b747 asm("D_801F3CA8");
extern s32 D_801F4668_o_b747 asm("D_801F4668");
extern char D_801F3114_o_b747[] asm("D_801F3114");
s32 sprintf_o_b747(char *, char *, ...) asm("func_80029684");
s32 open_o_b747(char *, s32) asm("open");
s32 lseek_o_b747(s32, s32, s32) asm("lseek");
s32 write_o_read_b747(s32, void *, s32) asm("read");
void func_801EEAE8_o_b747(void) asm("func_801EEAE8");
void func_801EEC00_o_b747(void) asm("func_801EEC00");
/* Start an asynchronous memory-card read of `size` bytes at `offset` in file `name` on card
 * `port` (high nibble = port, low = slot). Returns 0 once queued, -1 if busy or on error. */
s32 func_801EF0CC(s32 port, char *name, void *buf, s32 offset, s32 size) {
    char path[32];
    s32 fd;
    s32 ret;

    if (D_801F3CA8_o_b747 != 0) {
        return -1;
    }
    sprintf_o_b747(path, D_801F3114_o_b747, (port >> 4) & 0xF, port & 0xF, name);
    D_801F4668_o_b747 = 0;
    fd = open_o_b747(path, 0x8001);
    if (fd != -1) {
        lseek_o_b747(fd, offset, 0);
        D_801F4668_o_b747 = fd;
        func_801EEAE8_o_b747();
        func_801EEC00_o_b747();
        ret = write_o_read_b747(fd, buf, size);
        if (ret != -1) {
            ret = 0;
            D_801F3CA8_o_b747 = 3;
        }
    } else {
        ret = -1;
    }
    return ret;
}

s32 close_b40(s32) asm("close");
extern s32 D_801F4668_b40 asm("D_801F4668");

void func_801EF1C4(void) {
    if (D_801F4668_b40 != 0) {
        close_b40(D_801F4668_b40);
    }
    D_801F4668_b40 = 0;
}

extern char D_801F3114_hmF1FC[] asm("D_801F3114"); s32 func_80029684_hmF1FC() asm("func_80029684"); s32 open_hmF1FC(char *, s32) asm("open"); s32 close_hmF1FC(s32) asm("close");
s32 func_801EF1FC(s32 a0, s32 a1, s32 a2) { char buf[0x20]; s32 fd; func_80029684_hmF1FC(buf, D_801F3114_hmF1FC, (a0 >> 4) & 0xF, a0 & 0xF, a1); fd = open_hmF1FC(buf, (a2 << 16) | 0x200); if (fd == -1) return -1; close_hmF1FC(fd); return 0; }

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F3110);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D2804", D_801F3114);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EF26C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EF820);

s32 CloseEvent_b41(s32) asm("CloseEvent");
s32 func_80022964_b41() asm("func_80022964");
s32 func_80022974_b41() asm("func_80022974");
extern s8 D_8006B43F_b41 asm("D_8006B43F");
extern s32 D_801F468C_b41 asm("D_801F468C");
extern s32 D_801F4690_b41 asm("D_801F4690");
extern s32 D_801F4694_b41 asm("D_801F4694");
extern s32 D_801F4698_b41 asm("D_801F4698");
extern s32 D_801F4B80_b41 asm("D_801F4B80");
extern s32 D_801F4B84_b41 asm("D_801F4B84");
extern s32 D_801F4B88_b41 asm("D_801F4B88");
extern s32 D_801F4B8C_b41 asm("D_801F4B8C");

void func_801EFA44(void) {
    func_80022964_b41();
    CloseEvent_b41(D_801F468C_b41);
    CloseEvent_b41(D_801F4690_b41);
    CloseEvent_b41(D_801F4694_b41);
    CloseEvent_b41(D_801F4698_b41);
    CloseEvent_b41(D_801F4B80_b41);
    CloseEvent_b41(D_801F4B84_b41);
    CloseEvent_b41(D_801F4B88_b41);
    CloseEvent_b41(D_801F4B8C_b41);
    func_80022974_b41();
    D_8006B43F_b41 = 1;
}

s32 func_801EEE38_b42(s32) asm("func_801EEE38");
extern s32 D_801F3CA4_b42 asm("D_801F3CA4");
extern s32 D_801F3CB0_b42 asm("D_801F3CB0");

void func_801EFAF4(void) {
    if ((D_801F3CA4_b42 == 0) && (func_801EEE38_b42(D_801F3CB0_b42 * 0x10) != 0)) {
        D_801F3CA4_b42 = 7;
    }
}

extern s32 D_801F3CA4_hmFB3C asm("D_801F3CA4"); extern s32 D_801F3CB0_hmFB3C asm("D_801F3CB0"); extern s32 D_801F3CBC_hmFB3C[] asm("D_801F3CBC"); s32 func_801EEE98_hmFB3C(s32) asm("func_801EEE98");
void func_801EFB3C(void) { if (D_801F3CA4_hmFB3C == 0 && (D_801F3CBC_hmFB3C[D_801F3CB0_hmFB3C] & 1) && !(D_801F3CBC_hmFB3C[D_801F3CB0_hmFB3C] & 4) && func_801EEE98_hmFB3C(D_801F3CB0_hmFB3C << 4)) D_801F3CA4_hmFB3C = 1; }

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EFBB0);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EFE24);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801EFF3C);

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801F0058);

s32 func_801F057C(u8 *arg0, s32 arg1)
{
  s32 var_v1;
  s32 var_a2;
  u8 *var_v0;
  var_v1 = 0;
  var_a2 = 0;
  if (arg1 > 0)
  {
    var_v0 = arg0;
    do
    {
      var_v0 = arg0 + var_v1;
      var_v1 += 1;
      var_a2 += *var_v0;
    }
    while (var_v1 < arg1);
  }
  return var_a2;
}

s32 func_801F057C_b3(s32, s32) asm("func_801F057C");
extern s32 D_801F3CD0_m2c_b3 asm("D_801F3CD0");
extern s32 D_801F44E8_b3 asm("D_801F44E8");
void func_801F05AC(void)
{
  s32 temp_s0;
  s32 temp_s1;
  temp_s1 = D_801F3CD0_m2c_b3;
  temp_s0 = func_801F057C_b3(temp_s1, 0x1E78);
 do { } while (0);
  *((s32 *) (temp_s1 + 0x1E7C)) = (s32) (temp_s0 + func_801F057C_b3((s32) (&D_801F44E8_b3), 0x180));
  *((s32 *) (temp_s1 + 0x1E78)) = 0x106;
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801F0608);

typedef struct { u8 pad[0x30]; u16 a[8]; u8 pad2[0xB0 - 0x40]; } SB0_10D4;
typedef struct { u8 pad[0x30]; u16 a[8]; u8 pad2[0xCC - 0x40]; } SCC_10D4;
extern SCC_10D4 D_8006EBC8_hm10D4[] asm("D_8006EBC8");
void func_8004582C_hm10D4(s32) asm("func_8004582C"); s32 func_80044924_hm10D4(s32) asm("func_80044924"); s32 func_8003D8F4_hm10D4(s32, s32, s32) asm("func_8003D8F4"); void func_80045F14_hm10D4(s32, s32, s32) asm("func_80045F14"); void func_80044EE0_hm10D4(s32) asm("func_80044EE0"); void func_8003D504_hm10D4(s32) asm("func_8003D504");
void func_801F10D4(void) { s32 h; s32 i, j; func_8004582C_hm10D4(6); h = func_8003D8F4_hm10D4(func_80044924_hm10D4(0x7D), 0, 6); func_80045F14_hm10D4(0x7D, h, 0); func_80044EE0_hm10D4(0); for (i = 0; i < 0x2C; i++) { for (j = 0; j < 8; j++) { D_8006EBC8_hm10D4[i].a[j] = ((SB0_10D4 *)h)[i].a[j]; } } func_8003D504_hm10D4(h); }

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801D2804", func_801F1188);

/* twin of func_800AA1CC */
extern s32 D_801F3CD0;
void func_8003D504(s32);
void func_801F1B44(void) {
    if (D_801F3CD0) {
        func_8003D504(D_801F3CD0);
        D_801F3CD0 = 0;
    }
}
