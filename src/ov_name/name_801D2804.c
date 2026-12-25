#include "field.h"

/* The screen for entering a name. Letters are kept as the game's own codes (0x32: A, 0x4C: a,
 * 0x28: 0, 0x20: space) and drawn with the Shift-JIS font of the BIOS. */

extern s32 D_801D61AC;            /* button: 0: back, 1: done, 2: the old name */
extern volatile s32 D_801D61B0;   /* no drawing while textures are uploaded */
extern u8 D_801D61B4[];           /* game code of each ASCII letter, from 0x20 */
extern volatile s32 D_801D6208;   /* a new picture is ready */
extern volatile s32 D_801D620C;   /* field (odd or even) of the last picture */
extern s32 D_801D6210;            /* time it took to draw */
extern s32 D_801D6214;
extern s32 D_801D621C;            /* 0: choosing a letter, 1: a button */
extern s32 D_801D6220;            /* cursor column */
extern s32 D_801D6224;            /* cursor row */
extern s32 D_801D6228;            /* length of a name */
extern s32 D_801D622C;            /* place in the name */
extern s32 D_801D6230;            /* letters to draw */
extern u8 D_801D6238[];           /* Shift-JIS code of each letter, two bytes */
extern s32 D_801D63B4;            /* brightness, 128: full */
extern s16 D_801D63B8;            /* red of the arrow */
extern s16 D_801D63BA;            /* and its direction */
extern s32 D_801D63BC;            /* button the needle points to */
extern s32 D_801D63C0;            /* its angle */
extern s32 D_801D63C4;            /* its step */
extern DrawBuffer *D_801D63D4;    /* buffer being filled */
extern s32 D_801D63E0[];          /* the name, a letter in each */
extern u8 D_801D6400[];           /* the name as text */
extern Model *D_801D6410;         /* "deco" */
extern Model *D_801D6414;         /* "hari", the needle */
extern void *D_801D6418;          /* "main", the textures */
extern s32 D_801D6478[];          /* place of each portrait */
extern s32 D_801D6488[];

void nameShowPicture(void);
void nameDrawDone(void);
void nameLoop(s32 a0);
s32 nameGet(s32 a);
s32 nameStore(s32 a);
void nameCutSpaces(void);
void nameMakeText(void);
void nameDrawLines(s32 x, s32 y, s32 n, u32 *ot);
s32 nameFrame(s32 a);
void nameGreyPalette(void);
void nameDrawLetter(s32 x, s32 y, FontLetter *e, u32 *ot, s32 cy, s32 col);
s32 nameDrawText(u8 *s, s32 x, s32 y, u32 col);
void nameLoadPalette(void);
s32 nameUploadText(u8 *s, s32 pos);
void nameDrawTilesSel(s32 x, s32 y, s32 n, s32 sel, s32 tile);
void nameDrawTile(s32 x, s32 y, s32 n, s32 tile, u32 col);
void nameDrawPart(s32 x, s32 y, void *a2, s32 a3, u32 *ot, s32 a5, s32 col);
void nameDrawPortrait(s32 i, s32 x, s32 y, u32 *ot, u32 c);
void nameDrawButtons(s32 sel, u32 *ot, s32 f);
void nameDrawBackground(u32 *ot);
void nameDrawOrnament(s32 x, s32 y, s32 size, u32 *ot);
void nameDrawModel(s32 x, s32 y, s32 size, s32 rz, s32 narrow, s32 anim, Model *model, u32 *unused, u32 rgb);
void nameLoadPortrait(s32 arg0);
void nameSound(s32 arg0);
s32 func_801D6328(s32, s32, s32, s32, s32);   /* not in this program: that is where the menu has it. The function that calls it is not used. */

/* ASCII to game text. */
void nameFromAscii(u8 *dst, u8 *src) {
    while (*src != 0) {
        *dst++ = D_801D61B4[*src++ - 0x20];
    }
    *dst = 0;
}

/* Game text to Shift-JIS. */
void nameToSjis(u8 *dst, u8 *src) {
    while (*src != 0) {
        u8 c = *src;

        if (c == 0x20) {
            *dst++ = 0x81;
            *dst = 0x40;
        } else if (c >= 0x28 && c < 0x32) {
            *dst++ = 0x82;
            *dst = *src + 0x27;
        } else if (c >= 0x32 && c < 0x4C) {
            *dst++ = 0x82;
            *dst = *src + 0x2E;
        } else if (c >= 0x4C && c < 0x66) {
            *dst++ = 0x82;
            *dst = *src + 0x35;
        }
        src++;
        dst++;
    }
    *dst = 0;
}

/* Let the player enter the name of character a. */
void nameEntry(s32 a) {
    Resource *p;
    DrawBuffer *q;

    D_8006B43E = 0;
    SetDefDrawEnv(&D_8007EE88[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&D_8007EE88[0].disp, 0, 0, 0x200, 0x1C0);
    q = &D_8007EE88[1];
    SetDefDrawEnv(&q->draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&D_8007EE88[1].disp, 0, 0, 0x200, 0x1C0);
    D_8007EE88[1].disp.screen.w = D_8007EE88[0].disp.screen.w = 0x100;
    D_8007EE88[1].disp.screen.h = D_8007EE88[0].disp.screen.h = 0xD8;
    D_8007EE88[1].disp.screen.y = D_8007EE88[0].disp.screen.y = 0xA;
    D_8007EE88[1].disp.screen.x = D_8007EE88[0].disp.screen.x = 0;
    func_80026784(0x140, 0xF0);
    func_800267A4(0x200);
    D_8007EE88[0].draw.isbg = D_8007EE88[1].draw.isbg = 0;
    D_8007EE88[0].draw.dfe = D_8007EE88[1].draw.dfe = 0;
    D_8007EE88[0].draw.r0 = 0x48;
    D_8007EE88[0].draw.g0 = 0x40;
    D_8007EE88[0].draw.b0 = 0x38;
    q->draw.r0 = 0x48;
    q->draw.g0 = 0x40;
    q->draw.b0 = 0x38;
    func_8003CB78(0xBB80, 0);
    nameLoadPortrait(a);
    p = 0;
    while ((p = func_8004208C(p, 0xE, 0x6F636564 /* deco */)) != 0) {
        D_801D6410 = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 0xE, 0x69726168 /* hari */)) != 0) {
        D_801D6414 = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x6E69616D /* main */)) != 0) {
        D_801D6418 = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x6F667375 /* usfo */)) != 0) {
        D_800E6908 = func_80041F6C(p);
    }
    D_801D61B0 = 1;
    nameUploadText("\x82\x60\x82\x61\x82\x62\x82\x63\x82\x64", 0x2D);
    nameUploadText("\x82\x6A\x82\x6B\x82\x6C\x82\x6D\x82\x6E", 0x2E);
    nameUploadText("\x82\x74\x82\x75\x82\x76\x82\x77\x82\x78", 0x2F);
    nameUploadText("\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85", 0x30);
    nameUploadText("\x82\x8B\x82\x8C\x82\x8D\x82\x8E\x82\x8F", 0x31);
    nameUploadText("\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99", 0x32);
    nameUploadText("\x82\x4F\x82\x50\x82\x51\x82\x52\x82\x53", 0x33);
    nameUploadText("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x34);
    nameUploadText("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x35);
    nameUploadText("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x36);
    nameUploadText("\x82\x65\x82\x66\x82\x67\x82\x68\x82\x69", 0x37);
    nameUploadText("\x82\x6F\x82\x70\x82\x71\x82\x72\x82\x73", 0x38);
    nameUploadText("\x82\x79\x81\x40\x81\x40\x81\x40\x81\x40", 0x39);
    nameUploadText("\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8A", 0x3A);
    nameUploadText("\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94", 0x3B);
    nameUploadText("\x82\x9A\x81\x40\x81\x40\x81\x40\x81\x40", 0x3C);
    nameUploadText("\x82\x54\x82\x55\x82\x56\x82\x57\x82\x58", 0x3D);
    nameUploadText("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x3E);
    nameUploadText("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x3F);
    nameUploadText("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x40);
    DrawSync(0);
    D_801D61B0 = 0;
    nameGet(a);
    nameMakeText();
    nameLoop(a);
    D_8006B43E = 1;
}

/* Frame flip: unless blocked or the GPU is busy, waits for the field to change, puts the current
 * buffer's display/draw environments and draws an ordering table, then records the VSync count. */
void nameShowPicture(void) {
    s32 field;

    if (D_801D61B0 != 0 || DrawSync(1) != 0) {
        D_801D6208 = 0;
        return;
    }
    do {
        field = GetODE();
    } while (D_801D620C == field);
    D_801D620C = field;
    PutDispEnv(&D_801D63D4->disp);
    PutDrawEnv(&D_801D63D4->draw);
    if (D_801D6208 != 0) {
        DrawOTag(&D_801D63D4->ot[0xFF]);
        D_801D6214 = VSync(1);
        D_801D6208 = 0;
        return;
    }
    if (D_801D63D4 == D_8007EE88) {
        DrawOTag(&D_8007EE88[1].ot[0xFF]);
    } else {
        DrawOTag(&D_8007EE88[0].ot[0xFF]);
    }
    D_801D6214 = VSync(1);
}

/* Drawing is done: measure the time it took. */
void nameDrawDone(void) {
    D_801D6210 = VSync(1) - D_801D6214;
}

/* The main loop, until the name is accepted. */
void nameLoop(s32 a0) {
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 e[8] = {0x1000, 0, 0x1000, 0, 0x1000, 0, 0x1F4, 0x200};
    s32 cb[2];
    void *old;
    s32 n, i, m;

    n = 0;
    m = 0;
    cb[0] = (s32)nameShowPicture;
    D_801D61AC = 0;
    nameLoadPalette();
    ClearOTagR(D_8007EE88[0].ot, 0x1008);
    ClearOTagR(D_8007EE88[1].ot, 0x1008);
    D_801D63D4 = D_8007EE88;
    DrawSync(0);
    D_801D61B0 = 0;
    old = DrawSyncCallback(nameDrawDone);
    VSync(0);
    D_801D620C = GetODE() == 0;
    func_8003F920(cb);
    while (1) {
        if (n >= 3) {
            SetDispMask(1);
        }
        i = n & 1;
        D_801D63D4 = &D_8007EE88[i];
        ClearOTagR(D_801D63D4->ot, 0x100);
        func_8003CC2C(i);
        D_8007EE0C = D_801D63D4->ot;
        D_8007EDFC = D_801D63D4->ot;
        func_800307F8(&D_801D63D4->ot[2]);
        func_80032FAC(e);
        func_8003E444();
        nameDrawBackground(D_8007EE0C + 0xFF);
        if (m != 6) {
            nameDrawOrnament(0x48, 0x187, 0x1000, D_8007EE0C + 9);
            nameDrawOrnament(0xD9, -0x10, 0xCCC, D_8007EE0C + 9);
        }
        if (nameFrame(a0) != 0) {
            break;
        }
        func_800DDF50(D_8007EE88[0].draw.clip.x, D_8007EE88[0].draw.clip.y, D_801D6418);
        func_80030680();
        D_801D6208 = 1;
        while (D_801D6208 != 0) {
        }
        VSync(1);
        n++;
    }
    DrawSync(0);
    func_8003F8C4(cb);
    DrawSyncCallback(old);
    DrawSync(0);
    ResetGraph(1);
    func_8003CCB0();
}

/* Take the name character a has now, filled up with spaces. It does not return a value though declared so. */
s32 nameGet(s32 a) {
    s32 i, n;
    u8 *p;
    s32 v;
    s32 unused[6]; /* FAKE: unused stack slot */

    for (i = 0; i < 14; i++) {
        D_801D6400[i] = D_8006EBC8.names[a].b[i];
    }
    for (i = 0; i < 6; i++) {
        D_801D63E0[i] = 0;
    }
    n = 0;
    p = D_8006EBC8.names[a].b;
    while (*p != 0) {
        if (*p < 0xF8) {
            D_801D63E0[n++] = *p++;
        } else {
            v = *p++ << 8;
            D_801D63E0[n++] = v | *p++;
        }
    }
    for (; n < 6; n++) {
        D_801D63E0[n] = 0x20;
    }
}

/* Reject the two reserved names, else store the entered name for character a. */
s32 nameStore(s32 a) {
    u8 n1[5] = "4]ZYZ";       /* Crono */
    u8 n2[6] = "4S]ZYZ";      /* Chrono */
    u8 unused[0x18]; /* FAKE: unused stack slot */
    s32 i;
    s32 same = 1;

    if (D_801D6400[0] == 0) {
        return 1;
    }
    for (i = 0; i < 5; i++) {
        if (D_801D6400[i] != n1[i]) {
            same = 0;
            break;
        }
    }
    if (same) {
        return 1;
    }
    same = 1;
    for (i = 0; i < 6; i++) {
        if (D_801D6400[i] != n2[i]) {
            same = 0;
            break;
        }
    }
    if (same) {
        return 1;
    }
    for (i = 0; i < 0xE; i++) {
        D_8006EBC8.names[a].b[i] = D_801D6400[i];
    }
    return 0;
}

/* Take away the spaces at the end. */
void nameCutSpaces(void) {
    s32 i;
    for (i = 5; i >= 0; i--) {
        if (D_801D63E0[i] != 0) {
            if (D_801D63E0[i] != 0x20) {
                break;
            }
            D_801D63E0[i] = 0;
        }
    }
}

/* Make the text of the name and its picture. */
void nameMakeText(void) {
    u8 buf[0x18];
    s32 i;
    u8 *p = D_801D6400;

    for (i = 0; i < 6; i++) {
        if (D_801D63E0[i] < 0xF800) {
            *p++ = D_801D63E0[i];
        } else {
            *p++ = (u32)D_801D63E0[i] >> 8;
            *p++ = D_801D63E0[i];
        }
    }
    *p = 0;
    nameToSjis(buf, D_801D6400);
    D_801D61B0 = 1;
    D_801D6230 = nameUploadText(buf, 0);
    DrawSync(0);
    D_801D61B0 = 0;
}

/* The lines below the letters of the name, that of letter n in another color. */
void nameDrawLines(s32 x, s32 y, s32 n, u32 *ot) {
    s32 i, j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < D_801D6228; j++) {
            LINE_F2 *p = (LINE_F2 *)D_1F800014;

            D_1F800014 = (u8 *)(p + 1);
            p->x0 = x + j * 16 + 1;
            p->y0 = y + 0x10;
            p->x1 = x + j * 16 + 0xE;
            p->y1 = y + 0x10;
            setLineF2(p);
            if (j != n) {
                p->r0 = 0x80;
                p->g0 = 0x80;
                p->b0 = 0x80;
            } else {
                p->r0 = 0xEE;
                p->g0 = 0x9C;
                p->b0 = 0;
            }
            AddPrim(ot, p);
        }
        y++;
    }
}

/* Empty the name. */
void nameClear(void) {
    s32 i;

    for (i = 5; i >= 0; i--) {
        D_801D63E0[i] = 0;
    }
    D_801D622C = 0;
    D_801D6230 = 0;
}

/* Buttons and drawing for one picture; returns 1 when the name is accepted. */
s32 nameFrame(s32 a) {
    s32 x = 0x38, y = 0x168;
    s32 x1 = 0x78, y1 = 0x130;
    s32 x0 = 0x96, y0 = 0x32;
    s32 i, j, n;

    if (D_801D621C == 1) {
        if (D_8007E9EE & 0x1000) {
            if (--D_801D61AC < 0) {
                D_801D61AC = 2;
            }
            nameSound(1);
        }
        if (D_8007E9EE & 0x4000) {
            if (++D_801D61AC >= 3) {
                D_801D61AC = 0;
            }
            nameSound(1);
        }
        if (D_8007E9EA & 0x20) {
            if (D_801D61AC == 1) {
                nameCutSpaces();
                nameMakeText();
                if (nameStore(a) == 0) {
                    nameSound(8);
                    return 1;
                }
                nameSound(0x18);
                if (D_801D63E0[0] == 0) {
                    s32 k;

                    for (k = 0; k < D_801D6228; k++) {
                        D_801D63E0[k] = 0x20;
                    }
                }
            } else if (D_801D61AC == 2) {
                nameGet(a);
                nameMakeText();
            } else {
                D_801D621C = 0;
            }
        }
    } else {
        if (D_8007E9EE & 0x1000) {
            if (--D_801D6224 < 0) {
                D_801D621C = 1;
                D_801D6224 = 0;
            }
            nameSound(1);
        }
        if (D_8007E9EE & 0x4000) {
            if (++D_801D6224 >= 10) {
                D_801D621C = 1;
                D_801D6224 = 9;
            }
            nameSound(1);
        }
        if (D_8007E9EE & 0x8000) {
            if (--D_801D6220 < 0) {
                D_801D621C = 1;
                D_801D6220 = 0;
            }
            nameSound(1);
        }
        if (D_8007E9EE & 0x2000) {
            if (++D_801D6220 >= 10) {
                D_801D621C = 1;
                D_801D6220 = 9;
            }
            nameSound(1);
        }
        nameDrawPart(D_801D6220 % 5 * 0x20 + x0 + D_801D6220 / 5 * 0xA0, D_801D6224 * 0x18 + y0, D_801D6418, 0x78, D_8007EE0C + 5, 0, 0x808080);
        if (D_8007E9EA & 0x20) {
            nameSound(1);
            if (D_801D6224 < 3) {
                n = D_801D6224 * 10 + D_801D6220;
                if (n < 0x1A) {
                    D_801D63E0[D_801D622C] = n + 0x32;
                } else {
                    D_801D63E0[D_801D622C] = 0x20;
                }
            } else if (D_801D6224 < 6) {
                n = (D_801D6224 - 3) * 10 + D_801D6220;
                if (n < 0x1A) {
                    D_801D63E0[D_801D622C] = n + 0x4C;
                } else {
                    D_801D63E0[D_801D622C] = 0x20;
                }
            } else if (D_801D6224 == 6) {
                D_801D63E0[D_801D622C] = D_801D6220 + 0x28;
            } else {
                D_801D63E0[D_801D622C] = 0x20;
            }
            if (D_801D622C < D_801D6228 - 1) {
                D_801D622C++;
            }
            nameMakeText();
        }
    }
    if (D_8007E9EA & 4) {
        if (--D_801D622C < 0) {
            D_801D622C = 0;
        }
        nameSound(1);
    }
    if (D_8007E9EA & 8) {
        if (++D_801D622C >= D_801D6228) {
            D_801D622C = D_801D6228 - 1;
        }
        nameSound(1);
    }
    if ((D_8007E9E8 & 0x400020) == 0x400000 && D_801D61AC <= 0) {
        D_801D63E0[D_801D622C] = 0x20;
        if (--D_801D622C < 0) {
            D_801D622C = 0;
        }
        nameMakeText();
        nameSound(1);
    }
    nameDrawPortrait(2, 0x10, 0, D_8007EE0C + 10, 0x404040);
    nameDrawPart(0x82, 0x20, D_801D6418, 0x79, D_8007EE0C + 5, 0, 0x808080);
    nameDrawPart(x1, y1, D_801D6418, 0x76, D_8007EE0C + 5, 0, 0x808080);
    nameDrawPart(x, y, D_801D6418, 0x77, D_8007EE0C + 5, 0, 0x808080);
    nameDrawText("Please select a name...", x + 0xC, y + 0x10, 0x808080);
    nameDrawTilesSel(x1 + 0xC, y1 + 0x10, D_801D6230, D_801D622C, 0);
    nameDrawLines(x1 + 0xC, y1 + 0x10, D_801D622C, D_8007EE0C + 5);
    nameDrawButtons(D_801D61AC, D_8007EE0C + 4, 1);
    for (i = 0; i < 10; i++) {
        s32 k;

        k = i + 0x2D;
        for (j = 0; j < 5; j++) {
            s32 c = 0x808080;

            if (j == D_801D6220 && i == D_801D6224 && D_801D621C == 0) {
                c = 0x4E77;
            }
            nameDrawTile(j * 0x20 + x0, i * 0x18 + y0, j, k, c);
        }
        k = i + 0x37;
        for (j = 0; j < 5; j++) {
            s32 c = 0x808080;

            if (j == D_801D6220 - 5 && i == D_801D6224 && D_801D621C == 0) {
                c = 0x4E77;
            }
            nameDrawTile(j * 0x20 + x0 + 0xA0, i * 0x18 + y0, j, k, c);
        }
    }
    return 0;
}

/* Read the current model's 16-entry CLUT back from VRAM and write a copy one line below it in
 * which every entry past the first two is flattened to grey (10, 10, 10). */
void nameGreyPalette(void) {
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

    clut = ((FontLetter *)(D_800E6908->letters[0] + (u32)D_800E6908))->clut;
    rect.x = (clut & 0x3F) * 16;
    rect.y = clut >> 6;
    src = func_8003D8F4(0x20, 1, 6);
    dst = func_8003D8F4(0x20, 1, 6);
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
    func_8003D504(src);
    func_8003D504(dst);
}

/* Draw a letter of the font, with the palette cy lines below its own. */
void nameDrawLetter(s32 x, s32 y, FontLetter *e, u32 *ot, s32 cy, s32 col) {
    u32 cl = e->clut;
    POLY_FT4 *p = (POLY_FT4 *)D_1F800014;

    D_1F800014 = (u8 *)(p + 1);
    p->x0 = e->x + x;
    p->y0 = e->y + y;
    p->x1 = e->w + (e->x + x);
    p->y1 = e->y + y;
    p->x2 = e->x + x;
    p->y2 = e->h + (e->y + y);
    p->x3 = e->w + (e->x + x);
    p->y3 = e->h + (e->y + y);
    setUVWH(p, e->u, e->v, e->w, e->h);
    *(s32 *)&p->r0 = col;
    p->clut = (((cl >> 6) + cy) << 6) | (cl & 0x3F);
    p->tpage = e->tpage;
    setPolyFT4(p);
    AddPrim(ot, p);
}

/* Draw a string with the menu font (tabs, line breaks and the 0x81 xx symbols included). */
s32 nameDrawText(u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    FontLetter *p;
    s32 w = 0;
    s32 h = 0;
    s32 g, t;

    *(u8 *)&col = *(u8 *)&col * D_801D63B4 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801D63B4 / 128;
    c[2] = c[2] * D_801D63B4 / 128;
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
                p = (FontLetter *)(D_800E6908->letters[g - 1] + (u32)D_800E6908);
                if (p->h0 != 0) {
                    nameDrawLetter(x + w, y + h, p, D_8007EE0C + 4, 0, col);
                    t = w + 1;
                    w = t + (p->x + p->w);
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

/* Expand a 16 x 15 1-bit glyph (big-endian rows in `src`) into a 4-bit texture with 64-byte
 * rows at column `col`: first a colour-2 shadow one pixel right and one row down, then the glyph
 * itself in colour 1. */
void nameMakeGlyph(s32 col, u16 *buf, u16 *src) {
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
void nameLoadPalette(void) {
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
    nameGreyPalette();
}

/* Draw a Shift-JIS text with the BIOS font into place pos of the video memory; returns the number of letters. */
s32 nameUploadText(u8 *s, s32 pos) {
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
            g = func_800225A4((code >> 8) | ((code & 0xFF) << 8));
            if (g != -1) {
                nameMakeGlyph(n & 7, buf, (u16 *)g);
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

/* Draw a row of `n` 16x16 character tiles, dimmed by the menu fade level. */
void nameDrawTiles(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *c;
    SPRT_16 *p;
    DR_TPAGE *m;
    s32 tu, i;
    u32 page;
    s32 w = 16, h = 16;

    *(u8 *)&col = *(u8 *)&col * D_801D63B4 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801D63B4 / 128;
    c[2] = c[2] * D_801D63B4 / 128;
    tu = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    for (i = 0; i < n; i++) {
        p = (SPRT_16 *)D_1F800014;
        D_1F800014 = (u8 *)(p + 1);
        setSprt16(p);
        p->x0 = x + i * 16;
        p->y0 = y;
        p->u0 = tu + i * w;
        p->v0 = tile * h;
        p->clut = 0x3231;
        setRGB0(p, col, col >> 8, col >> 16);
        AddPrim(D_8007EE0C + 5, p);
    }
    m = (DR_TPAGE *)D_1F800014;
    D_1F800014 = (u8 *)(m + 1);
    setlen(m, 1);
    m->code[0] = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim(D_8007EE0C + 5, m);
}

/* Draw a row of n letters, number sel in another color. */
void nameDrawTilesSel(s32 x, s32 y, s32 n, s32 sel, s32 tile) {
    SPRT_16 *p;
    DR_TPAGE *m;
    s32 tu, i;
    u32 page;
    u32 col;

    s32 w = 16, h = 16;

    tu = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    for (i = 0; i < n; i++) {
        col = 0x808080;
        if (i == sel) {
            col = 0x4E77;
        }
        *(u8 *)&col = *(u8 *)&col * D_801D63B4 / 128;
        *((u8 *)&col + 1) = *((u8 *)&col + 1) * D_801D63B4 / 128;
        *((u8 *)&col + 2) = *((u8 *)&col + 2) * D_801D63B4 / 128;
        p = (SPRT_16 *)D_1F800014;
        D_1F800014 = (u8 *)(p + 1);
        setSprt16(p);
        p->x0 = x + i * 16;
        p->y0 = y;
        p->u0 = tu + i * w;
        p->v0 = tile * h;
        p->clut = 0x3231;
        setRGB0(p, col, col >> 8, col >> 16);
        AddPrim(D_8007EE0C + 5, p);
    }
    m = (DR_TPAGE *)D_1F800014;
    D_1F800014 = (u8 *)(m + 1);
    setlen(m, 1);
    m->code[0] = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim(D_8007EE0C + 5, m);
}

/* Draw one 16x16 character tile, dimmed by the menu fade level. */
void nameDrawTile(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *c;
    SPRT_16 *p;
    DR_TPAGE *m;
    s32 tu;
    u32 page;

    *(u8 *)&col = *(u8 *)&col * D_801D63B4 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801D63B4 / 128;
    c[2] = c[2] * D_801D63B4 / 128;
    tu = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    p = (SPRT_16 *)D_1F800014;
    D_1F800014 = (u8 *)(p + 1);
    setSprt16(p);
    p->x0 = x;
    p->y0 = y;
    p->u0 = n * 16 + tu;
    p->v0 = tile * 16;
    p->clut = 0x3231;
    setRGB0(p, col, col >> 8, col >> 16);
    AddPrim(D_8007EE0C + 5, p);
    m = (DR_TPAGE *)D_1F800014;
    D_1F800014 = (u8 *)(m + 1);
    setlen(m, 1);
    m->code[0] = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim(D_8007EE0C + 5, m);
}

/* Convert game text to Shift-JIS. */
void nameTextToSjis(u8 *dst, u8 *src) {
    s32 c, k;

    while (*src != 0) {
        c = *src++;
        if (c >= 0x20) {
            if (c >= 0xF8) {
                c = *src++ + ((c - 0xF7) << 8);
            }
            c -= 0x20;
            k = c * 2;
            if (k < 0xDA2) {
                *dst++ = D_801D6238[k];
                *dst = D_801D6238[k + 1];
            } else {
                *dst++ = 0x81;
                *dst = 0x40;
            }
        } else {
            *dst++ = 0x81;
            *dst = 0x40;
        }
        dst++;
    }
    *dst = 0;
}

/* Draw digits, 12 pixels each. */
void nameDrawDigits(s32 x, s32 y, u8 *s, u32 *ot) {
    s32 n;
    s32 col;

    col = 0x808080;
    ((u8 *)&col)[0] = ((u8 *)&col)[0] * D_801D63B4 / 128;
    ((u8 *)&col)[1] = ((u8 *)&col)[1] * D_801D63B4 / 128;
    ((u8 *)&col)[2] = ((u8 *)&col)[2] * D_801D63B4 / 128;
    while (*s != 0) {
        if (*s >= '0' && *s <= '9') {
            n = 0;
            if (*s != '0') {
                n = *s - '0';
            }
            func_8004257C(x, y, D_801D6418, n + 9, ot, 0, col);
        }
        s++;
        x += 0xC;
    }
}

/* Draw small digits, commas and colons, 8 pixels each. */
void nameDrawSmallDigits(s32 x, s32 y, u8 *s, s32 col, u32 *ot) {
    u8 *p;
    s32 c;
    s32 glyph;

    *(u8 *)&col = *(u8 *)&col * D_801D63B4 / 128;
    p = (u8 *)&col;
    p[1] = p[1] * D_801D63B4 / 128;
    p[2] = p[2] * D_801D63B4 / 128;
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
                func_8004257C(x, y, D_801D6418, glyph + 0x15, ot, 0, col);
            }
            s++;
            c = *s;
            x += 8;
        } while (c != 0);
    }
}

void nameDrawSmallDigitsWhite(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_801D6328(arg0, arg1, arg2, 0x808080, arg3);
}

/* Draw digits with the letters in the video memory. */
void nameDrawFontDigits(s32 x, s32 y, u8 *s, u32 *ot, u32 c) {
    s32 w = 0x10;
    s32 h = 0x10;
    s32 n, row, i;
    CVECTOR *q;
    SPRT_16 *p;
    DR_TPAGE *t;

    ((CVECTOR *)&c)->r = ((CVECTOR *)&c)->r * D_801D63B4 / 128;
    q = (CVECTOR *)&c;
    q->g = q->g * D_801D63B4 / 128;
    q->b = q->b * D_801D63B4 / 128;
    for (i = 0; *s != 0; i++) {
        row = 3;
        if (*s >= '0' && *s <= '9') {
            n = *s - '0';
            if (n >= 5) {
                n = *s - '5';
                row = 4;
            }
            p = (SPRT_16 *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
            setSprt16(p);
            p->u0 = n * w;
            p->v0 = row * h;
            p->r0 = c;
            p->g0 = c >> 8;
            p->b0 = c >> 16;
            p->x0 = x + i * w;
            p->y0 = y;
            p->clut = 0x3231;
            AddPrim(ot, p);
        }
        s++;
    }
    t = (DR_TPAGE *)D_1F800014;
    D_1F800014 = (u8 *)(t + 1);
    setlen(t, 1);
    t->code[0] = 0xE1000208;
    AddPrim(ot, t);
}

/* Text b of table a: table 1 is the names in the save data, the others are in the archive. */
u8 *nameArchiveText(s32 a, s32 b) {
    u8 *base = D_8005783C;
    u8 *t;

    if (a == 1) {
        return D_8006EBC8.names[b].b;
    }
    t = base + ((s32 *)base)[a + 1];
    return t + ((u16 *)t)[b];
}

/* Message arg1 of a list. */
s32 nameMessage(s32 arg0, s32 arg1) {
    return arg0 + *(u16 *)(arg1 * 2 + arg0);
}

/* Draw with the colour (packed r, g, b bytes) dimmed by the menu fade level (D_801D63B4 / 128). */
void nameDrawPart(s32 x, s32 y, void *a2, s32 a3, u32 *ot, s32 a5, s32 col) {
    u8 *c;

    *(u8 *)&col = *(u8 *)&col * D_801D63B4 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801D63B4 / 128;
    c[2] = c[2] * D_801D63B4 / 128;
    func_8004257C(x, y, a2, a3, ot, a5, col);
}

/* An arrow; its red goes up and down while it is active. */
void nameDrawCursor(s32 x, s32 y, s32 flag, u32 *ot) {
    POLY_F3 *p = (POLY_F3 *)D_1F800014;

    D_1F800014 = (u8 *)(p + 1);
    setPolyF3(p);
    p->x0 = x;
    p->y0 = y;
    p->x1 = x;
    p->y1 = y + 0xC;
    p->x2 = x + 0x17;
    p->y2 = y + 6;
    if (flag != 0) {
        setRGB0(p, D_801D63B8, D_801D63B8 - 0x80, D_801D63B8 - 0x80);
        if (D_801D63B8 > 0xF0) {
            D_801D63BA = -1;
        } else if (D_801D63B8 < 0x90) {
            D_801D63BA = 1;
        }
        D_801D63B8 += D_801D63BA * 2;
    } else {
        setRGB0(p, 0x80, 0, 0);
    }
    AddPrim(ot, p);
}

static __inline__ u8 ColG(u32 c) { return c >> 8; }
static __inline__ u8 ColB(u32 c) { return c >> 16; }
/* Draw a large portrait (0x80 x 0xE0 pixels) in two halves. */
void nameDrawPortrait(s32 i, s32 x, s32 y, u32 *ot, u32 c) {
    CVECTOR *q;
    SPRT *p, *o;
    DR_TPAGE *m;
    s32 k = i;
    u8 r, g, b;

    ((CVECTOR *)&c)->r = ((CVECTOR *)&c)->r * D_801D63B4 / 128;
    q = (CVECTOR *)&c;
    q->g = q->g * D_801D63B4 / 128;
    q->b = q->b * D_801D63B4 / 128;
    if (i >= 3) {
        k = i - 3;
        i = 1;
    }
    x += D_801D6478[i];
    y += D_801D6488[i];
    p = (SPRT *)D_1F800014;
    o = p + 1;
    D_1F800014 = (u8 *)(p + 2);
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
    r = ColB(c);
    g = ColG(c);
    b = c;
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
    m = (DR_TPAGE *)D_1F800014;
    D_1F800014 = (u8 *)(m + 1);
    setlen(m, 1);
    m->code[0] = (((i * 64 + 0x240) & 0x3FF) >> 6) | 0xE1000280;
    AddPrim(ot, m);
}

/* Draw the needle, arg2: its angle. */
void nameDrawNeedle(s32 arg0, s32 arg1, s16 arg2, u32 *arg3) {
    nameDrawModel(arg0, arg1, 0x1000, arg2, 0, 0, D_801D6414, arg3, 0x707070);
}

/* The needle turning to the chosen button, and the buttons. */
void nameDrawButtons(s32 sel, u32 *ot, s32 f) {
    s32 t[3] = {-0x3E8, -0x4E0, -0x578};
    s32 i;
    s32 y;
    s32 b;
    s32 n;
    s32 c;

    if (f & 1) {
        if (sel != D_801D63BC) {
            y = (((t[sel] - D_801D63C0) / 10) * D_801D63C4) + D_801D63C0;
            D_801D63C0 = y;
            if (D_801D63C4 < 10) {
                D_801D63C4++;
            } else {
                D_801D63C4 = 0;
                D_801D63BC = sel;
            }
        } else {
            y = t[sel];
        }
        nameDrawNeedle(0x1BE, 0x16F, y, D_8007EE0C + 4);
        b = 0x73;
        n = 3;
        nameDrawPart(0x1BE, 0x16F, D_801D6418, 0x70, ot, 0, 0x808080);
        nameDrawOrnament(0x1BE, 0x16F, 0x800, ot);
        for (i = 0; i < n; i++) {
            c = 0x808080;
            if (i == sel) {
                c = 0x4E77;
            }
            nameDrawPart(0x1BE, 0x16F, D_801D6418, b + i, ot, 0, c);
        }
    }
}

/* The background, 8 x 7 tiles. */
void nameDrawBackground(u32 *ot) {
    u32 col;
    s32 i, j;
    SPRT *p;
    DR_TPAGE *t;

    col = 0x808080;
    ((u8 *)&col)[0] = ((u8 *)&col)[0] * D_801D63B4 / 128;
    ((u8 *)&col)[1] = ((u8 *)&col)[1] * D_801D63B4 / 128;
    ((u8 *)&col)[2] = ((u8 *)&col)[2] * D_801D63B4 / 128;
    for (j = 0; j < 7; j++) {
        for (i = 0; i < 8; i++) {
            p = (SPRT *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
            p->y0 = j << 6;
            p->x0 = i << 6;
            p->u0 = 0;
            p->v0 = 0x80;
            p->w = 0x40;
            p->h = 0x40;
            p->clut = GetClut(0x380, 0xC0);
            *(u32 *)&p->r0 = col;
            setSprt(p);
            AddPrim(ot, p);
        }
    }
    t = (DR_TPAGE *)D_1F800014;
    D_1F800014 = (u8 *)(t + 1);
    setlen(t, 1);
    t->code[0] = 0xE100020E;
    AddPrim(ot, t);
}

/* Draw the ornament. */
void nameDrawOrnament(s32 x, s32 y, s32 size, u32 *ot) {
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
    func_80026404(&m, &t);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    modelSetFlags(D_801D6410, 2);
    modelSetBlend(D_801D6410, 3);
    modelSetDepth(D_801D6410, 0xFE00);
    col.r = col.r * D_801D63B4 / 128;
    col.g = col.g * D_801D63B4 / 128;
    col.b = col.b * D_801D63B4 / 128;
    modelSetColor(D_801D6410, &col);
    modelDraw(D_801D6410, ot);
}

/* Draw a model at a place of the screen. */
void nameDrawModel(s32 x, s32 y, s32 size, s32 rz, s32 narrow, s32 anim, Model *model, u32 *unused, u32 rgb) {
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
    func_80026404(&m, &t);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    if (anim) {
        modelSetFlags(model, 2);
    }
    modelSetBlend(model, anim - 1);
    modelSetDepth(model, 0xFE00);
    col.r = col.r * D_801D63B4 / 128;
    col.g = col.g * D_801D63B4 / 128;
    col.b = col.b * D_801D63B4 / 128;
    modelSetColor(model, &col);
    modelDraw(model, D_8007EE0C + 5);
}

/* Allocates a 0x7220-byte buffer, fills it from `arg0 + 0xD`, uploads it (with D_801D61B0 set
 * while the transfer runs), then frees it. */
void nameLoadPortrait(s32 arg0) {
    void *buf;

    func_8004582C(9);
    buf = func_8003D8F4(0x7220, 0, 6);
    func_80045F14(arg0 + 0xD, buf, 0);
    func_80044EE0(0);
    D_801D61B0 = 1;
    func_800DC7EC(buf, 0, 0x1C2, 0x2C0, 0);
    DrawSync(0);
    D_801D61B0 = 0;
    func_8003D504(buf);
}

/* Play a sound. */
void nameSound(s32 arg0) {
    func_8004A18C(arg0, 0x40, 0x80, 0x7F);
}

/* Play a sound with this volume. */
void nameSoundVolume(s32 arg0, s32 arg1) {
    func_8004A18C(arg0, arg1, 0x80, 0x7F);
}
