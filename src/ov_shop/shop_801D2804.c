#include "shop.h"

/* The element shop, the trader who gives things for elements, and the smith. Each has its own
 * copies of the main loop and of the small functions (three source files once), then come the
 * functions for drawing that all three use. */

typedef struct { s32 w[3]; } NumText;
typedef struct { s32 w[6]; } Angles;
extern const u8 D_801DF458[], D_801DF498[], D_801DF49C[], D_801DF790[];
extern const u8 D_801DFCAC[], D_801DFCB0[], D_801DFCC0[], D_801DFCD0[], D_801DFCD4[];
extern const Angles D_801DFC94;   /* of the needle, for each line */
extern const NumText D_801DFCC4;

/* FAKE: loads the pointer before the index */
#define TRADE(i) ({ Trade *t = D_801E00A4; t + (i); })

/* The element shop: set up the frame buffers, find the resources and run it. */
void func_801D2804(s32 mode) {
    Resource *p;
    DRAWENV *d1;

    D_800E21EC = mode;
    D_8006B43E = 0;
    SetDefDrawEnv(&D_8007EE88[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&D_8007EE88[0].disp, 0, 0, 0x200, 0x1C0);
    d1 = &D_8007EE88[1].draw;
    SetDefDrawEnv(d1, 0, 0, 0x200, 0x1C0);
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
    d1->r0 = 0x48;
    d1->g0 = 0x40;
    d1->b0 = 0x38;
    func_8003CB78(0xBB80, 0);
    p = 0;
    while ((p = func_8004208C(p, 0xE, 0x6F636564)) != 0) { /* "deco" */
        D_801DFE88 = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 0xE, 0x69726168)) != 0) { /* "hari" */
        D_801DFE8C = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x6E69616D)) != 0) { /* "main" */
        D_801DFE30[0] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x65657267)) != 0) { /* "gree" */
        D_801DFE30[1] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x74696877)) != 0) { /* "whit" */
        D_801DFE30[2] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x6F72756B)) != 0) { /* "kuro" */
        D_801DFE30[3] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x646572)) != 0) { /* "red" */
        D_801DFE30[4] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x6C6C6579)) != 0) { /* "yell" */
        D_801DFE30[5] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x65756C62)) != 0) { /* "blue" */
        D_801DFE30[6] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x6C6C6F72)) != 0) { /* "roll" */
        D_801DFE30[7] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x696A7573)) != 0) { /* "suji" */
        D_801DFE90 = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 7, 0x6A696167)) != 0) { /* "gaij" */
        D_801DFE80 = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x6F667375)) != 0) { /* "usfo" */
        D_800E6908 = func_80041F6C(p);
    }
    D_800E6968 = func_80041F6C(func_80041F0C(7, 0x7373656D)); /* "mess" */
    func_801D37F0(mode);
    func_801D3570(mode);
    D_8006B43E = 1;
}

/* The trader, as func_801D2804. */
void func_801D2C1C(s32 mode) {
    Resource *p;
    DRAWENV *d1;

    D_800E21EC = mode;
    D_8006B43E = 0;
    SetDefDrawEnv(&D_8007EE88[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&D_8007EE88[0].disp, 0, 0, 0x200, 0x1C0);
    d1 = &D_8007EE88[1].draw;
    SetDefDrawEnv(d1, 0, 0, 0x200, 0x1C0);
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
    d1->r0 = 0x48;
    d1->g0 = 0x40;
    d1->b0 = 0x38;
    func_8003CB78(0xBB80, 0);
    p = 0;
    while ((p = func_8004208C(p, 0xE, 0x6F636564)) != 0) { /* "deco" */
        D_801DFE88 = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 0xE, 0x69726168)) != 0) { /* "hari" */
        D_801DFE8C = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x6E69616D)) != 0) { /* "main" */
        D_801DFE30[0] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x65657267)) != 0) { /* "gree" */
        D_801DFE30[1] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x74696877)) != 0) { /* "whit" */
        D_801DFE30[2] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x6F72756B)) != 0) { /* "kuro" */
        D_801DFE30[3] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x646572)) != 0) { /* "red" */
        D_801DFE30[4] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x6C6C6579)) != 0) { /* "yell" */
        D_801DFE30[5] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x65756C62)) != 0) { /* "blue" */
        D_801DFE30[6] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x6C6C6F72)) != 0) { /* "roll" */
        D_801DFE30[7] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x696A7573)) != 0) { /* "suji" */
        D_801DFE90 = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 7, 0x6A696167)) != 0) { /* "gaij" */
        D_801DFE80 = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x6F667375)) != 0) { /* "usfo" */
        D_800E6908 = func_80041F6C(p);
    }
    D_800E6968 = func_80041F6C(func_80041F0C(7, 0x7373656D)); /* "mess" */
    func_801D69A8(mode);
    func_801D66E8(mode);
    D_8006B43E = 1;
}

/* The smith, as func_801D2804. */
void func_801D3034(s32 mode) {
    Resource *p;
    DRAWENV *d1;

    D_800E21EC = mode;
    D_8006B43E = 0;
    SetDefDrawEnv(&D_8007EE88[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&D_8007EE88[0].disp, 0, 0, 0x200, 0x1C0);
    d1 = &D_8007EE88[1].draw;
    SetDefDrawEnv(d1, 0, 0, 0x200, 0x1C0);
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
    d1->r0 = 0x48;
    d1->g0 = 0x40;
    d1->b0 = 0x38;
    func_8003CB78(0xBB80, 0);
    p = 0;
    while ((p = func_8004208C(p, 0xE, 0x6F636564)) != 0) { /* "deco" */
        D_801DFE88 = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 0xE, 0x69726168)) != 0) { /* "hari" */
        D_801DFE8C = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x6E69616D)) != 0) { /* "main" */
        D_801DFE30[0] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x65657267)) != 0) { /* "gree" */
        D_801DFE30[1] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x74696877)) != 0) { /* "whit" */
        D_801DFE30[2] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x6F72756B)) != 0) { /* "kuro" */
        D_801DFE30[3] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x646572)) != 0) { /* "red" */
        D_801DFE30[4] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x6C6C6579)) != 0) { /* "yell" */
        D_801DFE30[5] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x65756C62)) != 0) { /* "blue" */
        D_801DFE30[6] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x6C6C6F72)) != 0) { /* "roll" */
        D_801DFE30[7] = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x696A7573)) != 0) { /* "suji" */
        D_801DFE90 = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 7, 0x6A696167)) != 0) { /* "gaij" */
        D_801DFE80 = func_80041F6C(p);
    }
    while ((p = func_8004208C(p, 3, 0x6F667375)) != 0) { /* "usfo" */
        D_800E6908 = func_80041F6C(p);
    }
    D_800E6968 = func_80041F6C(func_80041F0C(7, 0x7373656D)); /* "mess" */
    func_801D8F48(mode);
    func_801D8844(mode);
    D_8006B43E = 1;
}

/* Show the picture that is ready; run at each VSync. */
void func_801D344C(void) {
    s32 field;

    if (D_801DFD04 != 0 || DrawSync(1) != 0) {
        D_801DFD0C = 0;
        return;
    }
    do {
        field = GetODE();
    } while (D_801DFD10 == field);
    D_801DFD10 = field;
    PutDispEnv(&D_801DFE98->disp);
    PutDrawEnv(&D_801DFE98->draw);
    if (D_801DFD0C != 0) {
        DrawOTag(&D_801DFE98->ot[0xFF]);
        D_801DFD18 = VSync(1);
        D_801DFD0C = 0;
        return;
    }
    if (D_801DFE98 == &D_8007EE88[0]) {
        DrawOTag(&D_8007EE88[1].ot[0xFF]);
    } else {
        DrawOTag(&D_8007EE88[0].ot[0xFF]);
    }
    D_801DFD18 = VSync(1);
}

/* Drawing is done: measure the time it took. */
void func_801D3540(void) {
    D_801DFD14 = VSync(1) - D_801DFD18;
}

/* The element shop's main loop. */
void func_801D3570(s32 mode) {
    s32 unused[2]; /* FAKE: unused stack slot */
    MATRIX m = { { { 0x1000, 0, 0 }, { 0, 0x1000, 0 }, { 0, 0, 0x1000 } }, { 0, 0x1F4, 0x200 } };

    void (*cb)(void);
    s32 n = 0;
    s32 k = 0;
    s32 old, i;

    cb = func_801D344C;
    D_801DFD08 = 0;
    func_801DC6A8();
    ClearOTagR(D_8007EE88[0].ot, 0x1008);
    ClearOTagR(D_8007EE88[1].ot, 0x1008);
    D_801DFE98 = &D_8007EE88[0];
    DrawSync(0);
    D_801DFD04 = 0;
    old = (s32)DrawSyncCallback(func_801D3540);
    VSync(0);
    D_801DFD10 = GetODE() == 0;
    func_8003F920((s32 *)&cb);
    while (1) {
        if (n >= 3) {
            SetDispMask(1);
        }
        i = n & 1;
        D_801DFE98 = &D_8007EE88[i];
        ClearOTagR(D_801DFE98->ot, 0x100);
        func_8003CC2C(i);
        D_8007EE0C = D_801DFE98->ot;
        D_8007EDFC = D_801DFE98->ot;
        func_800307F8(D_801DFE98->ot + 2);
        func_80032FAC(&m);
        func_8003E444();
        func_801DED8C(D_8007EE0C + 0xFF);
        if (k != 6) {
            func_801DEF10(0x48, 0x187, 0x1000, D_8007EE0C + 9);
            func_801DEF10(0xD9, -0x10, 0xCCC, D_8007EE0C + 9);
        }
        if (func_801D6230(0) != 0) {
            break;
        }
        func_800DDF50(D_8007EE88[0].draw.clip.x, D_8007EE88[0].draw.clip.y, D_801DFE30[0]);
        func_80030680();
        D_801DFD0C = 1;
        while (D_801DFD0C != 0) {
        }
        VSync(1);
        n++;
    }
    DrawSync(0);
    func_8003F8C4((s32 *)&cb);
    DrawSyncCallback((void *)old);
    DrawSync(0);
    ResetGraph(1);
    func_8003CCB0();
}

/* Load the tables of the element shop. */
void func_801D37F0(s32 mode) {
    D_801DFFB8 = func_8003D8F4(0x180, 0, 6);
    func_8004582C(9);
    D_801DFFBC = func_8003D8F4(func_80044924(6), 0, 6);
    func_80045F14(6, D_801DFFBC, 0);
    D_801DFFC0 = func_8003D8F4(func_80044924(7), 0, 6);
    func_80045F14(7, D_801DFFC0, 0);
    D_801DFE9C = func_8003D8F4(func_80044924(0xBE), 0, 6);
    func_80045F14(0xBE, D_801DFE9C, 0);
    func_80044EE0(0);
    D_801DFD1C = 0;
    D_801DFEA4 = 0;
    D_801DFEAC = 0;
    D_801E0088 = 0;
    D_801E008C = 0;
    D_801DFEA0 = D_801DFE9C + D_800E21EC * 0x20;
    func_800DC498(0x20, 0xB);
    func_800DC624();
}

/* How many of an element a character has in the grid. One of those that get used up counts with its number. */
s32 func_801D391C(s32 ch, s32 item, Element *tab) {
    s32 k = 0;
    s32 n = 0;
    s32 i, j, v;
    u16 *mask = D_8006EBC8.chars[ch].h30;
    u16 *list = D_8006EBC8.chars[ch].h40;

    if (item == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((mask[i] >> j) & 1) {
                v = list[k];
                if (!(v & 0x4000)) {
                    v &= 0x3FFF;
                    if (v == item) {
                        if ((tab[v].flags & 0x30) == 0x10) {
                            n += func_800DCA94(ch, k);
                        } else {
                            n++;
                        }
                    }
                }
                k++;
            }
        }
    }
    return n;
}

/* How many of an element are in use by all characters. */
s32 func_801D3A78(s32 item, Element *elements) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 0x2C; i++) {
        if (func_800DCA30(i) != 0) {
            n += func_801D391C(i, item, elements);
        }
    }
    return n;
}

/* How many of an element are not in use. */
s32 func_801D3AEC(s32 id) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8.h2B98[i] == id) {
            r = D_8006EBC8.b2D18[i];
        }
    }
    return r;
}

/* The element the cursor is on, 0: none. */
s32 func_801D3B2C(void) {
    s32 v = D_801DFFB8[D_801DFEAC + D_801DFD28];

    if (v == -1) {
        v = 0;
    }
    return v;
}

/* Element n of the list, 0: none. */
s32 func_801D3B70(s32 i) {
    s32 v = D_801DFFB8[i];

    if (v == -1) {
        v = 0;
    }
    return v;
}

/* Price of n of the chosen element. */
s32 func_801D3B9C(s32 n) {
    return D_801DFFC0[func_801D3B2C()].price * n;
}

/* Fill D_801DFFD8: how many of an element each character uses. */
void func_801D3BE0(s32 a, Element *b) {
    s32 i, *p;

    i = 0;
    p = D_801DFFD8;
    do {
        *p++ = func_801D391C(i, a, b);
        i++;
    } while (i < 0x2C);
}

/* Add them up. */
s32 func_801D3C4C(void) {
    s32 i, sum, *p;

    sum = 0;
    i = 0;
    p = D_801DFFD8;
    do {
        if (func_800DCA30(i) != 0) {
            sum += *p;
        }
        i++;
        p++;
    } while (i < 0x2C);
    D_801DFFCC = sum;
    return sum;
}

/* Take cnt of an element out of a character's grid. */
void func_801D3CC0(s32 a, s32 item, Element *tbl, s32 cnt) {
    s32 n = 0;
    s32 i, j, c;
    u16 *p = D_8006EBC8.chars[a].h30;
    u16 *q = D_8006EBC8.chars[a].h40;

    if (item != 0) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 11; j++) {
                if (cnt > 0 && ((p[i] >> j) & 1)) {
                    if (!(q[n] & 0x4000) && (q[n] & 0x3FFF) == item) {
                        if ((tbl[q[n] & 0x3FFF].flags & 0x30) == 0x10) {
                            c = func_800DCA94(a, n);
                            if (c >= cnt) {
                                c -= cnt;
                                cnt = 0;
                            } else {
                                cnt -= c;
                                c = 0;
                            }
                            func_800DCADC(a, n, c);
                        } else {
                            c = 0;
                            cnt--;
                        }
                        if (c <= 0) {
                            q[n] &= 0xC000;
                        }
                    }
                    n++;
                }
            }
        }
    }
}

/* Take out what was chosen on the page of the characters: the difference to D_801DFFD8. */
void func_801D3E6C(void) {
    s32 i, d;

    for (i = 0; i < 0x2C; i++) {
        d = func_801D391C(i, func_801D3B2C(), D_801DFFBC) - D_801DFFD8[i];
        func_801D3CC0(i, func_801D3B2C(), D_801DFFBC, d);
    }
}

/* Make the list of what this shop sells. */
void func_801D3EFC(s16 *a0, s16 *a1) {
    s32 i, m;

    D_801DFFC4 = 0;
    m = -1;
    for (i = 0xBF; i >= 0; i--)
        a1[i] = m;
    for (i = 0; i < 0x20; i++) {
        if (*a0 == 0)
            break;
        *a1++ = *a0;
        D_801DFFC4++;
        a0++;
    }
    if (D_801DFFC4 < 0xB)
        D_801DFFC4 = 0xB;
}

/* Make the list of what can be sold: all elements not in use, then those only in grids. It does not return
 * a value though declared so. */
s32 func_801D3F80(s16 *o) {
    s32 i, j, b, n, q, k, m;
    u16 v;

    D_801DFFC4 = 0;
    for (m = -1, i = 0xBF; i >= 0; i--) {
        o[i] = m;
    }
    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8.h2B98[i] != 0) {
            k = D_8006EBC8.h2B98[i];
            if (!(D_801DFFC0[k].heals & 0x20)) {
                o[D_801DFFC4] = k;
                D_801DFFC4++;
            }
        }
    }
    for (i = 0; i < 0x2C; i++) {
        n = 0;
        if (func_800DCA30(i)) {
            u16 *a = D_8006EBC8.chars[i].h30;
            u16 *h = D_8006EBC8.chars[i].h40;

            for (j = 0; j < 8; j++) {
                for (b = 0; b < 11; b++) {
                    if ((a[j] >> b) & 1) {
                        v = h[n];
                        if (!(v & 0x4000)) {
                            k = v & 0x3FFF;
                            if (!(D_801DFFC0[k].heals & 0x20) && !(D_801DFFBC[k].flags & 0x200) && k != 0) {
                                for (q = 0; q < D_801DFFC4; q++) {
                                    if (o[q] == k) {
                                        break;
                                    }
                                }
                                if (q >= D_801DFFC4) {
                                    o[D_801DFFC4] = k;
                                    D_801DFFC4++;
                                }
                            }
                        }
                        n++;
                    }
                }
            }
        }
    }
    if (D_801DFFC4 < 11) {
        D_801DFFC4 = 11;
    }
}

/* Draw an amount of money: up to nine digits with commas, then the sign for it. */
void func_801D4200(s32 x, s32 y, s32 n) {
    u8 s0[8];
    u8 s1[8];
    u8 s2[8];
    NumText u = { 0x20202020, 0x20202020, 0x202020 };
    s32 lo, mid, hi;
    s32 unused[2]; /* FAKE: unused stack slot */

    lo = n % 1000;
    n /= 1000;
    mid = n % 1000;
    n /= 1000;
    hi = n % 1000;
    if (mid == 0 && hi == 0) {
        func_80029684(s0, "%3d", lo);
    } else {
        func_80029684(s0, "%03d", lo);
    }
    if (hi == 0) {
        func_80029684(s1, "%3d", mid);
    } else {
        func_80029684(s1, "%03d", mid);
    }
    func_80029684(s2, "%3d", hi);
    ((u8 *)&u)[8] = s0[0];
    ((u8 *)&u)[9] = s0[1];
    ((u8 *)&u)[10] = s0[2];
    if (mid > 0 || hi > 0) {
        ((u8 *)&u)[7] = ',';
        ((u8 *)&u)[4] = s1[0];
        ((u8 *)&u)[5] = s1[1];
        ((u8 *)&u)[6] = s1[2];
    }
    if (hi > 0) {
        ((u8 *)&u)[3] = ',';
        ((u8 *)&u)[0] = s2[0];
        ((u8 *)&u)[1] = s2[1];
        ((u8 *)&u)[2] = s2[2];
    }
    func_801DDCC8(x, y, (u8 *)&u, D_8007EE0C + 4);
    func_801DDEA4(x + 0x58, y, D_801DFE30[0], 0x21, D_8007EE0C + 4, 0, 0x808080);
}

const u8 D_801DF448[] = "%4d";

/* The window about the chosen element: how many there are, what it does, color, level, target. */
void func_801D4408(void) {
    u8 a[8];
    u8 b[8];
    s32 id, i, k, x, y;
    u8 *s;

    func_801DDEA4(0x126, 0x46, D_801DFE30[0], 0x85, D_8007EE0C + 5, 0, 0x808080);
    func_801DCEB8(func_801DDE90(D_800E6968, 0x95), 0x12E, 0x9E, 0x808080);
    y = 0x4E;
    x = 0x12A;
    func_801DCEB8(func_801DDE90(D_800E6968, 0x96), 0x12E, 0xB0, 0x808080);
    func_801D3B2C();
    func_80029684(a, D_801DF448, D_801DFFCC);
    func_801DDCC8(0x1A2, 0xA0, a, D_8007EE0C + 5);
    func_80029684(a, D_801DF448, D_801DFFC8);
    func_801DDCC8(0x1A2, 0xB2, a, D_8007EE0C + 5);
    id = func_801D3B2C();
    if (id > 0) {
        func_801DCA78(func_801DDE48(2, id * 3 + 1), x, 0x72, 0x808080);
        func_801DCA78(func_801DDE48(2, id * 3 + 2), x, 0x84, 0x808080);
        if (D_801DFFBC[id].flags < 0) {
            s32 f = D_801DFFBC[id].color;

            for (i = 2; i < 8; i++) {
                if ((f >> i) & 1) {
                    k = i - 2;
                }
            }
            if ((f & 0xFC) == 0xFC) {
                k = 7;
            }
            func_801DCEB8(func_801DDE90(D_800E6968, 0xA4), x, y + 0x12, 0x808080);
            func_801DCEB8(func_801DDE90(D_800E6968, k + 0xA5), x + func_801DCC60(func_801DDE90(D_800E6968, 0xA4)), y + 0x12, 0x808080);
        } else if (D_801DFFBC[id].flags & 0x10) {
            func_801DCEB8(func_801DDE90(D_800E6968, 0xA3), 0x12A, 0x60, 0x808080);
        }
        func_801DCEB8("Lv", x, y, 0x808080);
        func_80029684(b, "%1d", D_801DFFBC[id].level);
        func_801DDCF0(x + 0x20, y, b, D_8007EE0C + 5, 0x808080);
        func_801DDEA4(x + 0x34, y - 2, D_801DFE90, 1, D_8007EE0C + 5, 0, 0x808080);
        func_801DDEA4(x + 0x34, y + 4, D_801DFE90, 2, D_8007EE0C + 5, 0, 0x808080);
        func_80029684(b, "%1d", D_801DFFBC[id].range & 0xF);
        func_801DDCF0(x + 0x3C, y, b, D_8007EE0C + 5, 0x808080);
        x = 0x17A;
        if (D_801DFFBC[id].target & 4) {
            s = func_801DDE90(D_800E6968, 0xA1);
        } else if ((D_801DFFBC[id].target & 0xC0) == 0xC0) {
            if (D_801DFFBC[id].target & 0x10) {
                s = func_801DDE90(D_800E6968, 0x9F);
            } else {
                s = func_801DDE90(D_800E6968, 0xA0);
            }
        } else if (D_801DFFBC[id].target & 0x80) {
            if (D_801DFFBC[id].target & 0x10) {
                s = func_801DDE90(D_800E6968, 0x9B);
            } else {
                s = func_801DDE90(D_800E6968, 0x9D);
            }
        } else if (D_801DFFBC[id].target & 0x10) {
            s = func_801DDE90(D_800E6968, 0x9C);
        } else {
            s = func_801DDE90(D_800E6968, 0x9E);
        }
        func_801DCEB8(s, x, y, 0x808080);
    }
}

/* The list of elements with prices; md: 0: to buy, 1: to sell (a quarter). Two names are drawn each frame until
 * all 11 are there. It does not return a value though declared so. */
s32 func_801D4884(s32 sel, s32 md) {
    s32 unused[2]; /* FAKE: unused stack slot */
    u8 s[0x28];
    u8 w[0x70];
    s32 x = 0x14;
    s32 y = 0x20;
    s32 i, j, k, c, n;
    u8 *q;
    s32 x2, y2, z, m;

    func_801DDEA4(x, y, D_801DFE30[0], 0x84, D_8007EE0C + 5, 0, 0x808080);
    func_801D4408();
    if (D_801DFEAC + 0xB < D_801DFFC4)
        func_800DDE50(0x11D, 0x133, 0, 1, D_801DFE30[7]);
    if (D_801DFEAC > 0)
        func_800DDE50(0x11D, 0x32, 1, 0, D_801DFE30[7]);
    if (D_801E0088 == 0) {
        for (i = 0; i < 0xB; i++) {
            x2 = x + 0x30;
            y2 = y + i * 0x18 + 0x14;
            k = 0;
            c = 0x909090;
            if (D_801DFEAC + i >= D_801DFFC4)
                break;
            if (i == sel)
                c = 0x7A6AA5;
            n = func_801D3B70(D_801DFEAC + i);
            if (n > 0) {
                q = func_801DDE48(4, n);
                func_801DCA78(q, x2 + (0x80 - func_801DC714(func_801DDE48(4, n))) / 2, y2, c);
                if (md == 0)
                    func_80029684(s, "%5d", D_801DFFC0[n].price);
                else
                    func_80029684(s, "%5d", D_801DFFC0[n].price / 4);
                func_801DDB38(x2 + 0x98, y2, s, D_8007EE0C + 5);
                m = D_801DFFBC[n].color;
                for (j = 2; j < 8; j++) {
                    if ((m >> j) & 1)
                        k = j - 2;
                }
                z = i * 0x18 + 0xF;
                func_801DDEA4(x + 0x16, y + z, D_801DFE30[k + 1], 3, D_8007EE0C + 5, 0, 0x707070);
            }
        }
    }
    if (D_801DFEA8 < 0xB) {
        func_800DC63C();
        func_800DC63C();
        w[0] = 0;
        if (func_800DC738(w) == 0)
            D_801DFEA8 = 0xB;
        else
            D_801DFEA8++;
    } else if (D_801DFEA8 < 0xF)
        D_801DFEA8++;
}

/* Draw sign 10 and a number of two digits. */
void func_801D4BEC(s32 x, s32 y, s32 n, s32 col) {
    s32 tens, ones;

    tens = n / 10;
    ones = n - tens * 10;
    func_801DDEA4(x, y, D_801DFE90, 10, D_8007EE0C + 5, 0, col);
    if (tens != 0) {
        func_801DDEA4(x + 8, y, D_801DFE90, tens + 11, D_8007EE0C + 5, 0, col);
    }
    func_801DDEA4(x + 0x10, y, D_801DFE90, ones + 11, D_8007EE0C + 5, 0, col);
}

/* Buying: 0: choose an element, 1: how many. */
void func_801D4CF0(void) {
    u8 buf[8];

    switch (D_801DFEA4) {
    case 0:
        func_801DDF5C(0x14, D_801DFD28 * 24 + 0x34, 1, D_8007EE0C + 4);
        func_801DCEB8(func_801DDE90(D_800E6968, 1), D_801DFD20, D_801DFD24, 0x808080);
        if ((PAD.repeat & PAD_UP) && D_801DFEA8 >= 11 && D_801DFEAC + D_801DFD28 > 0) {
            func_801DF3C4(1);
            D_801DFEA8 = 11;
            D_801DFD28--;
            if (D_801DFD28 < 0) {
                D_801DFEAC--;
                if (D_801DFEAC >= 0) {
                    D_801DFEA8 = 0;
                    func_800DC5B0();
                } else {
                    D_801DFEAC = 0;
                }
                D_801DFD28 = 0;
            }
            D_801DFFC8 = func_801D3AEC(func_801D3B2C());
            D_801DFFCC = func_801D3A78(func_801D3B2C(), D_801DFFBC);
        }
        if ((PAD.repeat & PAD_DOWN) && D_801DFEA8 >= 11 && D_801DFEAC + D_801DFD28 < D_801DFFC4 - 1) {
            D_801DFD28++;
            if (func_801D3B2C()) {
                func_801DF3C4(1);
                D_801DFEA8 = 11;
            }
            if (D_801DFD28 >= 11) {
                D_801DFEAC++;
                if (D_801DFEAC <= D_801DFFC4 - 11) {
                    D_801DFEA8 = 0;
                    func_800DC4FC();
                } else {
                    D_801DFEAC = D_801DFFC4 - 11;
                }
                D_801DFD28 = 10;
            } else if (func_801D3B2C() == 0) {
                D_801DFD28--;
            }
            D_801DFFC8 = func_801D3AEC(func_801D3B2C());
            D_801DFFCC = func_801D3A78(func_801D3B2C(), D_801DFFBC);
        }
        if ((PAD.pressed & PAD_OK) && D_801DFEA8 >= 13) {
            if (func_801D3B9C(1) > D_8006EBC8.money) {
                func_801DF3C4(0x18);
            } else {
                func_801DF3C4(8);
                D_801DFEA4++;
            }
        }
        if ((PAD.pressed & PAD_CANCEL) && D_801DFEA8 >= 13) {
            func_801DF3C4(6);
            D_801DFD1C = 0;
            D_801DFEA4 = 0;
        }
        func_801D4884(D_801DFD28, 0);
        break;
    case 1:
        func_801D4884(D_801DFD28, 0);
        func_801DDF5C(0x14, D_801DFD28 * 24 + 0x34, 0, D_8007EE0C + 4);
        func_801DDEA4(0x156, 0xC8, D_801DFE30[0], 0x86, D_8007EE0C + 5, 0, 0x808080);
        func_801DCEB8(func_801DDE90(D_800E6968, 0x9A), 0x15E, 0xD4, 0x808080);
        func_801DCEB8(func_801DDE90(D_800E6968, 0x97), 0x15E, 0xE8, 0x808080);
        func_80029684(buf, D_801DF458, D_801DFD34);
        func_801DDB38(0x19E, 0xD6, buf, D_8007EE0C + 5);
        func_801D4200(0x16E, 0xED, func_801D3B9C(D_801DFD34));
        func_801DCEB8(func_801DDE90(D_800E6968, 3), D_801DFD20, D_801DFD24, 0x808080);
        if (PAD.pressed & PAD_OK) {
            D_8006EBC8.money -= func_801D3B9C(D_801DFD34);
            while (--D_801DFD34 != -1) {
                func_800DD6F0(func_801D3B2C());
            }
            D_801DFEA4 = 0;
            D_801DFFC8 = func_801D3AEC(func_801D3B2C());
            D_801DFFCC = func_801D3A78(func_801D3B2C(), D_801DFFBC);
            func_801DF3C4(5);
        }
        if (PAD.pressed & PAD_CANCEL) {
            D_801DFEA4 = 0;
            D_801DFFC8 = func_801D3AEC(func_801D3B2C());
            D_801DFFCC = func_801D3A78(func_801D3B2C(), D_801DFFBC);
            func_801DF3C4(6);
        }
        if (PAD.repeat & PAD_UP) {
            D_801DFD34 += 10;
            func_801DF3C4(1);
        }
        if (PAD.repeat & PAD_DOWN) {
            D_801DFD34 -= 10;
            func_801DF3C4(1);
        }
        if (PAD.repeat & PAD_LEFT) {
            D_801DFD34 -= 1;
            func_801DF3C4(1);
        }
        if (PAD.repeat & PAD_RIGHT) {
            D_801DFD34 += 1;
            func_801DF3C4(1);
        }
        if (D_801DFD34 <= 0) {
            D_801DFD34 = 1;
        }
        if (func_801D3AEC(func_801D3B2C()) + D_801DFD34 >= 100) {
            D_801DFD34 = 99 - func_801D3AEC(func_801D3B2C());
        }
        while (D_8006EBC8.money < func_801D3B9C(D_801DFD34)) {
            D_801DFD34--;
        }
        break;
    }
}

const u8 D_801DF458[] = "%2d";

/* Selling: 0: choose an element, 1: how many; if more are wanted than are free, 2: message, 3, 4: take them
 * from the characters. */
void func_801D53DC(void) {
    u8 buf[8];
    u8 buf2[8];
    s32 i, x, y, col;
    s32 x0 = 0x14;
    s32 y0 = 0x10;
    s32 x1 = 0xC8;
    s32 y1 = 0x188;
    s32 x2 = 0x156;
    s32 y2 = 0xC8;

    switch (D_801DFEA4) {
    case 0:
        func_801DDF5C(0x14, D_801DFD28 * 24 + 0x34, 1, D_8007EE0C + 4);
        func_801DCEB8(func_801DDE90(D_800E6968, 2), D_801DFD20, D_801DFD24, 0x808080);
        if ((PAD.repeat & PAD_UP) && D_801DFEA8 >= 11 && D_801DFEAC + D_801DFD28 > 0) {
            D_801DFD28--;
            D_801DFEA8 = 11;
            if (D_801DFD28 < 0) {
                D_801DFEAC--;
                if (D_801DFEAC >= 0) {
                    D_801DFEA8 = 0;
                    func_800DC5B0();
                } else {
                    D_801DFEAC = 0;
                }
                D_801DFD28 = 0;
            }
            D_801DFFC8 = func_801D3AEC(func_801D3B2C());
            D_801DFFCC = func_801D3A78(func_801D3B2C(), D_801DFFBC);
            func_801DF3C4(1);
        }
        if ((PAD.repeat & PAD_DOWN) && D_801DFEA8 >= 11) {
            D_801DFD28++;
            if (func_801D3B2C()) {
                func_801DF3C4(1);
                D_801DFEA8 = 11;
            }
            if (D_801DFD28 >= 11) {
                D_801DFEAC++;
                if (D_801DFEAC <= D_801DFFC4 - 11) {
                    D_801DFEA8 = 0;
                    func_800DC4FC();
                } else {
                    D_801DFEAC = D_801DFFC4 - 11;
                }
                D_801DFD28 = 10;
            } else if (func_801D3B2C() == 0) {
                D_801DFD28--;
            }
            D_801DFFC8 = func_801D3AEC(func_801D3B2C());
            D_801DFFCC = func_801D3A78(func_801D3B2C(), D_801DFFBC);
        }
        if ((PAD.pressed & PAD_OK) && D_801DFEA8 >= 13) {
            D_801DFD3C = 0;
            D_801DFD38 = 0;
            D_801DFEA4++;
            func_801DF3C4(8);
        }
        if ((PAD.pressed & PAD_CANCEL) && D_801DFEA8 >= 13) {
            D_801DFD1C = 0;
            func_801DF3C4(6);
            D_801DFEA4 = 0;
        }
        func_801D4884(D_801DFD28, 1);
        break;
    case 1:
        D_801DFFC8 = func_801D3AEC(func_801D3B2C()) - D_801DFD38;
        func_801D4884(D_801DFD28, 1);
        func_801DDF5C(0x14, D_801DFD28 * 24 + 0x34, 0, D_8007EE0C + 4);
        func_801DDEA4(0x156, 0xC8, D_801DFE30[0], 0x86, D_8007EE0C + 5, 0, 0x808080);
        func_801DCEB8(func_801DDE90(D_800E6968, 0x9A), 0x15E, 0xD4, 0x808080);
        func_801DCEB8(func_801DDE90(D_800E6968, 0x97), 0x15E, 0xE8, 0x808080);
        func_80029684(buf, D_801DF458, D_801DFD38);
        func_801DDB38(0x19E, 0xD6, buf, D_8007EE0C + 5);
        func_801D4200(0x16E, 0xED, func_801D3B9C(D_801DFD38) / 4);
        func_801DCEB8(func_801DDE90(D_800E6968, 4), D_801DFD20, D_801DFD24, 0x808080);
        if (PAD.pressed & PAD_OK) {
            D_8006EBC8.money += func_801D3B9C(D_801DFD38) / 4;
            while (--D_801DFD38 != -1) {
                func_800DD68C(func_801D3B2C());
            }
            func_801D3F80(D_801DFFB8);
            func_800DC498(0x20, 0xB);
            func_800DC624();
            D_801DFEA8 = 0;
            D_801DFEAC = 0;
            D_801DFD28 = 0;
            D_801DFD38 = 0;
            D_801DFEA4 = 0;
            D_801DFFC8 = func_801D3AEC(func_801D3B2C());
            D_801DFFCC = func_801D3A78(func_801D3B2C(), D_801DFFBC);
            func_801DF3C4(5);
        }
        if (PAD.pressed & PAD_CANCEL) {
            D_801DFEA4 = 0;
            D_801DFFC8 = func_801D3AEC(func_801D3B2C());
            D_801DFFCC = func_801D3A78(func_801D3B2C(), D_801DFFBC);
            func_801DF3C4(6);
        }
        if (PAD.repeat & PAD_UP) {
            D_801DFD38 += 10;
            func_801DF3C4(1);
        }
        if (PAD.repeat & PAD_DOWN) {
            D_801DFD38 -= 10;
            func_801DF3C4(1);
        }
        if (PAD.repeat & PAD_LEFT) {
            D_801DFD38 -= 1;
            func_801DF3C4(1);
        }
        if (PAD.repeat & PAD_RIGHT) {
            D_801DFD38 += 1;
            func_801DF3C4(1);
        }
        if (D_801DFD38 <= 0) {
            D_801DFD38 = 1;
        }
        if (func_801D3AEC(func_801D3B2C()) < D_801DFD38) {
            D_801DFD38 = func_801D3AEC(func_801D3B2C());
            if (func_801D3A78(func_801D3B2C(), D_801DFFBC) > 0) {
                func_801D3BE0(func_801D3B2C(), D_801DFFBC);
                D_801DFD3C = 0;
                D_801DFD40 = 0;
                D_801DFD30 = 0;
                D_801DFD2C = 0;
                D_801DFEA4++;
            }
        }
        break;
    case 2:
    case 3:
    case 4:
        D_801DFFC8 = func_801D3AEC(func_801D3B2C()) - D_801DFD38;
        func_801D3C4C();
        func_801D4408();
        func_801DDEA4(x0, y0, D_801DFE30[0], 0x87, D_8007EE0C + 5, 0, 0x808080);
        func_801DDEA4(x1, y1, D_801DFE30[0], 0x8C, D_8007EE0C + 5, 0, 0x808080);
        func_801DCEB8(func_801DDE90(D_800E6968, 0x98), x1 + 0x18, y1 + 0xC, 0x808080);
        func_801DDEA4(x2, y2, D_801DFE30[0], 0x86, D_8007EE0C + 5, 0, 0x808080);
        func_801DCEB8(func_801DDE90(D_800E6968, 0x9A), x2 + 8, y2 + 0xC, 0x808080);
        func_801DCEB8(func_801DDE90(D_800E6968, 0x97), x2 + 8, y2 + 0x20, 0x808080);
        func_80029684(buf2, D_801DF448, D_801DFD38 + D_801DFD3C);
        func_801DDB38(x2 + 0x30, y2 + 0xE, buf2, D_8007EE0C + 5);
        func_801D4200(x2 + 0x18, y2 + 0x25, func_801D3B9C(D_801DFD38 + D_801DFD3C) / 4);
        for (i = 0; i < 44; i++) {
            col = 0x808080;
            if (func_800DCA30(i)) {
                x = x0 + 0x14;
                y = y0 + i * 16 + 0xC;
                if (i >= 22) {
                    x = x0 + 0x94;
                    y = y0 + (i - 22) * 16 + 0xC;
                }
                if (D_801DFFD8[i] != 0) {
                    col = 0x4E77;
                    func_801D4BEC(x + 0x60, y, D_801DFFD8[i], 0x808080);
                }
                if (i == 0 && (D_8006EBC8.chars[0].element & 0x10)) {
                    func_801DCEB8("Lynx", x, y, col);
                } else {
                    func_801DCA78(D_8006EBC8.names[i].b, x, y, col);
                }
            }
        }
        if (D_801DFEA4 == 3) {
            if (D_801DFD30 == 0) {
                if (D_801DFD2C < 22) {
                    func_801DDF5C(x0 - 4, y0 + D_801DFD2C * 16 + 0xD, 1, D_8007EE0C + 4);
                } else {
                    func_801DDF5C(x0 + 0x7C, y0 + (D_801DFD2C - 22) * 16 + 0xD, 1, D_8007EE0C + 4);
                }
            } else {
                func_801DDF5C(x1 + 2, y1 + 0xD, 1, D_8007EE0C + 4);
            }
            func_801DCEB8(func_801DDE90(D_800E6968, 6), D_801DFD20, D_801DFD24, 0x808080);
            if (D_801DFD30 == 0) {
                if ((PAD.repeat & PAD_OK) && func_800DCA30(D_801DFD2C) && D_801DFFD8[D_801DFD2C] > 0) {
                    D_801DFFD8[D_801DFD2C]--;
                    D_801DFD3C++;
                    func_801DF3C4(1);
                }
                if (PAD.repeat & PAD_UP) {
                    D_801DFD2C--;
                    if (D_801DFD2C < 0)
                        D_801DFD30 = 1;
                    if (D_801DFD2C == 21)
                        D_801DFD30 = 1;
                    func_801DF3C4(1);
                }
                if (PAD.repeat & PAD_DOWN) {
                    D_801DFD2C++;
                    if (D_801DFD2C >= 44)
                        D_801DFD30 = 1;
                    if (D_801DFD2C == 22)
                        D_801DFD30 = 1;
                    func_801DF3C4(1);
                }
                if (PAD.repeat & (PAD_LEFT | PAD_RIGHT)) {
                    if (D_801DFD2C < 22)
                        D_801DFD2C += 22;
                    else
                        D_801DFD2C -= 22;
                    func_801DF3C4(1);
                }
            } else {
                if (PAD.pressed & PAD_OK) {
                    func_801D3E6C();
                    D_801DFD38 += D_801DFD3C;
                    D_8006EBC8.money += func_801D3B9C(D_801DFD38) / 4;
                    while (--D_801DFD38 != -1) {
                        func_800DD68C(func_801D3B2C());
                    }
                    func_801D3F80(D_801DFFB8);
                    func_800DC498(0x20, 0xB);
                    func_800DC624();
                    D_801DFEA8 = 0;
                    D_801DFEAC = 0;
                    D_801DFD28 = 0;
                    D_801DFD38 = 0;
                    D_801DFEA4 = 0;
                    func_801DF3C4(5);
                }
                if (PAD.repeat & PAD_UP) {
                    D_801DFD2C = 43;
                    D_801DFD30 = 0;
                    func_801DF3C4(1);
                }
                if (PAD.repeat & PAD_DOWN) {
                    D_801DFD2C = 0;
                    D_801DFD30 = 0;
                    func_801DF3C4(1);
                }
            }
        } else {
            func_801DCEB8(func_801DDE90(D_800E6968, 5), D_801DFD20, D_801DFD24, 0x808080);
            if (++D_801DFD40 > 120) {
                D_801DFEA4++;
            }
        }
        if (PAD.pressed & PAD_CANCEL) {
            D_801DFEA4 = 0;
            D_801DFFC8 = func_801D3AEC(func_801D3B2C());
            D_801DFFCC = func_801D3A78(func_801D3B2C(), D_801DFFBC);
            func_801DF3C4(6);
        }
        break;
    }
}

static const u8 ttl[0x10] = "ELEMENT SHOP\0\314\320h";

/* One frame of the element shop; 1: leave it. */
s32 func_801D6230(s32 a) {
    s32 k;

    switch (D_801DFD1C) {
    case 1:
        func_801D4CF0();
        break;
    case 2:
        func_801D53DC();
        break;
    case 0:
        func_801DDEA4(0x114, 0x84, D_801DFE30[0], 0x77, D_8007EE0C + 5, 0, 0x808080);
        func_801DCEB8(ttl, (0xB8 - func_801DCC60(ttl)) / 2 + 0x114, 0x92, 0x808080);
        func_801DCEB8(func_801DDE90(D_800E6968, 0), D_801DFD20, D_801DFD24, 0x808080);
        if (PAD.repeat & PAD_UP) {
            if (--D_801DFD08 < 0) {
                D_801DFD08 = 1;
            }
            func_801DF3C4(1);
        }
        if (PAD.repeat & PAD_DOWN) {
            if (++D_801DFD08 >= 2) {
                D_801DFD08 = 0;
            }
            func_801DF3C4(1);
        }
        if (PAD.pressed & PAD_OK) {
            func_801DF3C4(8);
            switch (D_801DFD08) {
            case 0:
                func_801D3EFC(D_801DFEA0, D_801DFFB8);
                func_800DC498(0x20, 0xB);
                func_800DC624();
                D_801DFEA8 = 0;
                D_801DFD1C = 1;
                D_801DFD28 = 0;
                D_801DFEAC = 0;
                D_801DFD34 = 0;
                D_801DFFC8 = func_801D3AEC(func_801D3B2C());
                D_801DFFCC = func_801D3A78(func_801D3B2C(), D_801DFFBC);
                break;
            case 1:
                func_801D3F80(D_801DFFB8);
                func_800DC498(0x20, 0xB);
                func_800DC624();
                D_801DFEA8 = 0;
                D_801DFD28 = 0;
                D_801DFEAC = 0;
                D_801DFD38 = 0;
                D_801DFD1C = 2;
                D_801DFFC8 = func_801D3AEC(func_801D3B2C());
                D_801DFFCC = func_801D3A78(func_801D3B2C(), D_801DFFBC);
                break;
            }
        }
        if (PAD.pressed & PAD_CANCEL) {
            func_8003D504(D_801DFFB8);
            func_8003D504(D_801DFFBC);
            func_8003D504(D_801DFFC0);
            func_8003D504(D_801DFE9C);
            return 1;
        }
        break;
    }
    if (D_801DFD1C > 0) {
        func_800DC318();
    } else {
        func_800DC308();
    }
    if (D_801DFD1C == 2) {
        k = 5;
        if (D_801DFEA4 >= 2) {
            k = 1;
        }
    } else {
        k = 5;
    }
    func_801DE288(D_801DFD08, D_8007EE0C + 6, k);
    return 0;
}

/* Show the picture that is ready; run at each VSync. */
void func_801D65C4(void) {
    s32 field;

    if (D_801DFD04 != 0 || DrawSync(1) != 0) {
        D_801DFD48 = 0;
        return;
    }
    do {
        field = GetODE();
    } while (D_801DFD4C == field);
    D_801DFD4C = field;
    PutDispEnv(&D_801E0098->disp);
    PutDrawEnv(&D_801E0098->draw);
    if (D_801DFD48 != 0) {
        DrawOTag(&D_801E0098->ot[0xFF]);
        D_801DFD54 = VSync(1);
        D_801DFD48 = 0;
        return;
    }
    if (D_801E0098 == &D_8007EE88[0]) {
        DrawOTag(&D_8007EE88[1].ot[0xFF]);
    } else {
        DrawOTag(&D_8007EE88[0].ot[0xFF]);
    }
    D_801DFD54 = VSync(1);
}

/* Drawing is done: measure the time it took. */
void func_801D66B8(void) {
    D_801DFD50 = VSync(1) - D_801DFD54;
}

/* The trader's main loop. */
void func_801D66E8(s32 mode) {
    s32 unused[2]; /* FAKE: unused stack slot */
    static const MATRIX m0 = { { { 0x1000, 0, 0 }, { 0, 0x1000, 0 }, { 0, 0, 0x1000 } }, { 0, 0x1F4, 0x200 } }; /* own copy: this was a separate source file */
    MATRIX m = m0;

    void (*cb)(void);
    s32 n = 0;
    s32 k = 0;
    s32 old, i;

    func_8004582C(9);
    D_801E009C = func_8003D8F4(func_80044924(0xB), 0, 6);
    func_80045F14(0xB, D_801E009C, 0);
    func_80044EE0(0);
    cb = func_801D65C4;
    D_801DFD44 = 0;
    func_801DC6A8();
    ClearOTagR(D_8007EE88[0].ot, 0x1008);
    ClearOTagR(D_8007EE88[1].ot, 0x1008);
    D_801E0098 = &D_8007EE88[0];
    DrawSync(0);
    D_801DFD04 = 0;
    old = (s32)DrawSyncCallback(func_801D66B8);
    VSync(0);
    D_801DFD4C = GetODE() == 0;
    func_8003F920((s32 *)&cb);
    while (1) {
        if (n >= 3) {
            SetDispMask(1);
        }
        i = n & 1;
        D_801E0098 = &D_8007EE88[i];
        ClearOTagR(D_801E0098->ot, 0x100);
        func_8003CC2C(i);
        D_8007EE0C = D_801E0098->ot;
        D_8007EDFC = D_801E0098->ot;
        func_800307F8(D_801E0098->ot + 2);
        func_80032FAC(&m);
        func_8003E444();
        func_801DED8C(D_8007EE0C + 0xFF);
        if (k != 6) {
            func_801DEF10(0x48, 0x187, 0x1000, D_8007EE0C + 9);
            func_801DEF10(0xD9, -0x10, 0xCCC, D_8007EE0C + 9);
        }
        if (func_801D84CC(0) != 0) {
            break;
        }
        func_800DDF50(D_8007EE88[0].draw.clip.x, D_8007EE88[0].draw.clip.y, D_801DFE30[0]);
        func_80030680();
        D_801DFD48 = 1;
        while (D_801DFD48 != 0) {
        }
        VSync(1);
        n++;
    }
    DrawSync(0);
    func_8003F8C4((s32 *)&cb);
    DrawSyncCallback((void *)old);
    DrawSync(0);
    ResetGraph(1);
    func_8003CCB0();
}

/* Load the tables of the trader. */
void func_801D69A8(s32 mode) {
    void *elements, *uses, *trades;

    D_801E01C4 = func_8003D8F4(0x180, 0, 6);
    D_801E01C0 = func_8003D8F4(0x180, 0, 6);
    D_801E01BC = func_8003D8F4(0xC0, 0, 6);
    func_8004582C(9);
    elements = func_8003D8F4(func_80044924(6), 0, 6);
    D_801E01C8 = elements;
    func_80045F14(6, elements, 0);
    uses = func_8003D8F4(func_80044924(7), 0, 6);
    D_801E01CC = uses;
    func_80045F14(7, uses, 0);
    trades = func_8003D8F4(func_80044924(0xC2), 0, 6);
    D_801E00A0 = trades;
    func_80045F14(0xC2, trades, 0);
    func_80044EE0(0);
    D_801DFD70 = 0;
    D_801E00A8 = 0;
    D_801E00B0 = 0;
    D_801E00A4 = D_801E00A0 + D_800E21EC * 0x10;
}

/* As func_801D391C. */
s32 func_801D6AE0(s32 ch, s32 item, Element *tab) {
    s32 k = 0;
    s32 n = 0;
    s32 i, j, v;
    u16 *mask = D_8006EBC8.chars[ch].h30;
    u16 *list = D_8006EBC8.chars[ch].h40;

    if (item == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((mask[i] >> j) & 1) {
                v = list[k];
                if (!(v & 0x4000)) {
                    v &= 0x3FFF;
                    if (v == item) {
                        if ((tab[v].flags & 0x30) == 0x10) {
                            n += func_800DCA94(ch, k);
                        } else {
                            n++;
                        }
                    }
                }
                k++;
            }
        }
    }
    return n;
}

/* As func_801D3A78; not used. */
s32 func_801D6C3C(s32 item, Element *elements) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 0x2C; i++) {
        if (func_800DCA30(i) != 0) {
            n += func_801D6AE0(i, item, elements);
        }
    }
    return n;
}

/* How many of an element are not in use. */
s32 func_801D6CB0(s32 id) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8.h2B98[i] == id) {
            r = D_8006EBC8.b2D18[i];
        }
    }
    return r;
}

/* How many of an item there are. */
s32 func_801D6CF0(s32 id) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0x180; i++) {
        if (D_8006EBC8.h2718[i] == id) {
            r = D_8006EBC8.b2A18[i];
        }
    }
    return r;
}

/* The element the cursor is on, 0: none. */
s32 func_801D6D30(void) {
    s32 v = D_801E01C0[D_801E00B0 + D_801DFD80];

    if (v == -1) {
        v = 0;
    }
    return v;
}

/* The item chosen, 0: none. */
s32 func_801D6D74(void) {
    s32 v = D_801E01C4[D_801DFD7C];

    if (v == -1) {
        v = 0;
    }
    return v;
}

/* Element n of the list, 0: none. */
s32 func_801D6DA8(s32 i) {
    s32 v = D_801E01C0[i];

    if (v == -1) {
        v = 0;
    }
    return v;
}

/* Price of n of the chosen element; not used. */
s32 func_801D6DD4(s32 n) {
    return D_801E01CC[func_801D6D30()].price * n;
}

/* As func_801D3BE0; not used. */
void func_801D6E18(s32 a, Element *b) {
    s32 i, *p;

    i = 0;
    p = D_801E01E8;
    do {
        *p++ = func_801D6AE0(i, a, b);
        i++;
    } while (i < 0x2C);
}

/* Number of a color (Element.color), 1 to 6, 0: none. */
s32 func_801D6E84(u8 a0) {
    s32 r = 0;
    s32 i;

    for (i = 2; i < 8; i++) {
        if ((a0 >> i) & 1)
            r = i - 1;
    }
    return r;
}

/* As func_801D3C4C; not used. */
s32 func_801D6EBC(void) {
    s32 i, sum, *p;

    sum = 0;
    i = 0;
    p = D_801E01E8;
    do {
        if (func_800DCA30(i) != 0) {
            sum += *p;
        }
        i++;
        p++;
    } while (i < 0x2C);
    D_801E01D8 = sum;
    return sum;
}

/* Take away the elements given. */
void func_801D6F30(u8 *a0) {
    s32 i, j, h;

    for (i = 0; i < 0xC0; i++) {
        h = func_801D6DA8(i);
        if (h != 0) {
            for (j = 0; j < a0[i]; j++)
                func_800DD68C(h);
        }
    }
}

/* Make the list of what this trader has. */
void func_801D6FC8(Trade *a0, s16 *a1) {
    s32 i, m;

    D_801E01D0 = 0;
    m = -1;
    for (i = 0xBF; i >= 0; i--)
        a1[i] = m;
    for (i = 0; i < 0x10; i++) {
        if (a0->item == 0)
            return;
        if (a0->levels != 0) {
            u16 n = D_801E01D0;

            *a1 = a0->item;
            D_801E01D0 = n + 1;
        }
        a1++;
        a0++;
    }
}

/* Make the list of the elements that can be given. */
void func_801D7044(s16 *a0) {
    s32 i, m;

    D_801E01D0 = 0;
    m = -1;
    for (i = 0xBF; i >= 0; i--)
        a0[i] = m;
    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8.h2B98[i] != 0) {
            s32 v = D_8006EBC8.h2B98[i];

            if (!(D_801E01CC[v].heals & 0x20)) {
                a0[D_801E01D0] = v;
                D_801E01D0++;
            }
        }
    }
    if (D_801E01D0 < 0xB)
        D_801E01D0 = 0xB;
}

/* No elements given. */
void func_801D70FC(u8 *counts) {
    s32 i = 0xBF;
    u8 *p = counts + i;

    do {
        *p = 0;
        i--;
        p--;
    } while (i >= 0);
}

/* Sum of the levels of the elements given. */
s32 func_801D711C(u8 *counts) {
    s32 sum = 0;
    s32 i, item;

    for (i = 0; i < 0xC0; i++) {
        item = func_801D6DA8(i);
        if (item != 0 && counts[i] != 0) {
            sum += D_801E01C8[item].level * counts[i];
        }
    }
    return sum;
}

/* Draw sign 10 and a number of two digits. */
void func_801D71C4(s32 x, s32 y, s32 n, s32 col) {
    s32 tens, ones;

    tens = n / 10;
    ones = n - tens * 10;
    func_801DDEA4(x, y, D_801DFE90, 10, D_8007EE0C + 5, 0, col);
    if (tens != 0) {
        func_801DDEA4(x + 8, y, D_801DFE90, tens + 11, D_8007EE0C + 5, 0, col);
    }
    func_801DDEA4(x + 0x10, y, D_801DFE90, ones + 11, D_8007EE0C + 5, 0, col);
}

/* Draw sign 2 and a number of two digits. */
void func_801D72C8(s32 x, s32 y, s32 n, s32 col) {
    s32 tens, ones;

    tens = n / 10;
    ones = n - tens * 10;
    func_801DDEA4(x, y, D_801DFE90, 2, D_8007EE0C + 5, 0, col);
    if (tens != 0) {
        func_801DDEA4(x + 8, y, D_801DFE90, tens + 11, D_8007EE0C + 5, 0, col);
    }
    func_801DDEA4(x + 0x10, y, D_801DFE90, ones + 11, D_8007EE0C + 5, 0, col);
}

/* The window about the chosen item: how many there are, what the trader wants for it, what it is. */
void func_801D73CC(void) {
    u8 num[0x10];
    u8 num2[8];
    s32 x1, y1, x2, y2, r, k;
    u8 *a;
    Trade *p;

    x1 = 0x12C;
    y1 = 0x46;
    x2 = 0x146;
    y2 = 0xC8;
    func_801DDEA4(0x12C, 0x46, D_801DFE30[0], 0x85, D_8007EE0C + 5, 0, 0x808080);
    func_801DDEA4(0x146, 0xC8, D_801DFE30[0], 0x91, D_8007EE0C + 5, 0, 0x808080);
    func_801DCEB8(func_801DDE90(D_800E6968, 0x88), 0x134, 0xA6, 0x808080);
    func_80029684(num, "%9d", func_801D6CF0(func_801D6D74()));
    func_801DDCF0(0x17C, 0xA7, num, D_8007EE0C + 5, 0x808080);
    p = D_801E00A4;
    p += D_801DFD7C;
    r = func_801D6E84(p->color);
    if (r != 0) {
        func_801DCEB8(func_801DDE90(D_800E6968, r + 0xAA), 0x14E, 0xD2, 0x808080);
        a = func_801DDE90(D_800E6968, 0x89);
        func_801DCEB8(a, func_801DCC60(func_801DDE90(D_800E6968, r + 0xAA)) + 0x14E, 0xD2, 0x808080);
    } else {
        func_801DCEB8(func_801DDE90(D_800E6968, 0x8A), 0x14E, 0xD2, 0x808080);
    }
    func_801DCEB8(func_801DDE90(D_800E6968, 0x8B), x2 + 0x30, y2 + 0x1C, 0x808080);
    p = D_801E00A4;
    p += D_801DFD7C;
    func_80029684(num2, D_801DF498, p->levels);
    func_801DDCF0(x2, y2 + 0x1C, num2, D_8007EE0C + 5, 0x808080);
    k = func_801D6D74() * 3;
    func_801DCA78(func_801DDE90(D_801E009C, k), x1 + 8, y1 + 0x18, 0x808080);
    func_801DCA78(func_801DDE90(D_801E009C, k + 1), x1 + 8, y1 + 0x28, 0x808080);
    func_801DCA78(func_801DDE90(D_801E009C, k + 2), x1 + 8, y1 + 0x38, 0x808080);
}

/* The list of elements to give; those of a wrong color are dark. It does not return a value though declared so. */
s32 func_801D7678(s32 sel, s32 a) {
    u8 unused[0x18]; /* FAKE: unused stack slot */
    u8 buf[0x20];
    u8 s[0x38];
    s32 i, k2, j, k, y, t, id, col;
    u16 x = 0xA;
    u16 x2 = 0x5A;
    u16 y0 = 0x20;

    func_801DDEA4(x, 0x20, D_801DFE30[0], 0x93, D_8007EE0C + 5, 0, 0x808080);
    if (D_801E00B0 + 0xB < D_801E01D0) {
        func_800DDE50(0x128, 0x133, 0, 1, D_801DFE30[7]);
    }
    if (D_801E00B0 > 0) {
        func_800DDE50(0x128, 0x32, 1, 0, D_801DFE30[7]);
    }
    for (i = 0; i < 0xB; i++) {
        y = y0 + i * 0x18;
        k2 = i * 0x18 + 0xF;
        t = y + 0x18;
        k = 0;
        if (D_801E00B0 + i >= D_801E01D0) {
            break;
        }
        id = func_801D6DA8(D_801E00B0 + i);
        if (id > 0) {
            if (TRADE(D_801DFD7C)[0].color == 0 || (TRADE(D_801DFD7C)[0].color & D_801E01C8[id].color)) {
                col = 0x808080;
            } else {
                col = 0x404040;
            }
            func_801DDEA4(x + 0x1E, t, D_801DFE30[0], 0x92, D_8007EE0C + 5, 0, col);
            func_80029684(buf, D_801DF49C, D_801E01C8[id].level);
            func_801DDB60(x + 0x2E, t, buf, col, D_8007EE0C + 5);
            func_801D71C4(x2 + 0x9C, t, func_801D6CB0(id) - D_801E01BC[D_801E00B0 + i], col);
            if (D_801E01BC[D_801E00B0 + i] != 0) {
                func_801D72C8(x2 + 0xB4, t, D_801E01BC[D_801E00B0 + i], 0x7A6AA5);
            }
            func_801DCA78(func_801DDE48(4, id), x2 + (0x80 - func_801DC714(func_801DDE48(4, id))) / 2, t, col);
            for (j = 2; j < 8; j++) {
                if ((D_801E01C8[id].color >> j) & 1) {
                    k = j - 2;
                }
            }
            func_801DDEA4(x + 0x36, y0 + k2 + 4, D_801DFE30[k + 1], 3, D_8007EE0C + 5, 0, col);
        }
    }
    if (D_801E00AC < 0xB) {
        func_800DC63C();
        func_800DC63C();
        s[0] = 0;
        if (func_800DC738(s) == 0) {
            D_801E00AC = 0xB;
        } else {
            D_801E00AC = D_801E00AC + 1;
        }
    }
}

const u8 D_801DF498[] = "%5d";

const u8 D_801DF49C[] = "%d";

const u8 D_801DF4A0[4] = ":\0\xAD\xD9";

/* The list of items and what they cost. It does not return a value though declared so. */
s32 func_801D7A64(s32 sel, s32 a) {
    u8 num[0x10];
    u8 buf[0x38];
    u8 s[0x70];
    s32 x;
    s32 y0 = 0x20;
    s32 y, t, i, id, r, w, col;
    s16 k;

    x = 0x14;
    k = x + 0x20;
    func_801DDEA4(x, 0x20, D_801DFE30[0], 0x90, D_8007EE0C + 5, 0, 0x808080);
    func_801DCEB8(func_801DDE90(D_800E6968, 0x87), 0x24, 0x2C, 0x808080);
    i = 0;
    col = 0x808080;
    for (; i < 0x10; i++) {
        y = y0 + i * 0x12;
        t = y + 0x24;
        if (i >= D_801E01D0) {
            break;
        }
        id = D_801E01C4[i];
        if (id == -1) {
            id = 0;
        }
        strcpy(buf, func_801DDE48(0, id) + 1);
        w = func_801DC714(buf) - 0x5C;
        func_801DCA78(buf, k - w, t, 0x808080);
        func_801DCEB8(D_801DF4A0, x + 0x7C, t, 0x808080);
        r = func_801D6E84(TRADE(i)[0].color);
        if (r != 0) {
            func_801DDEA4(x + 0x80, t, D_801DFE30[0], 0x5A, D_8007EE0C + 5, 0, D_801DFD58[r - 1]);
        }
        func_80029684(num, D_801DF49C, TRADE(i)[0].levels);
        func_801DDCF0(x + 0x90, t, num, D_8007EE0C + 5, col);
    }
    if (D_801E00AC < 0x10) {
        s[0] = 0;
        if (func_800DC738(s) == 0) {
            D_801E00AC = 0x10;
        } else {
            D_801E00AC = D_801E00AC + 1;
        }
    } else if (D_801E00AC < 0x13) {
        D_801E00AC = D_801E00AC + 1;
    }
}

/* Giving elements: 0: choose them until their levels are enough, 1: sure? */
void func_801D7CD8(void) {
    u8 buf[8];
    s32 n, id, v;
    u8 *p;
    s32 x = 0x14;
    s32 y = 0x20;

    func_801D7678(D_801DFD80, 0);
    func_801D73CC();
    n = func_801D711C(D_801E01BC);
    if (n < TRADE(D_801DFD7C)[0].levels) {
        func_801DCEB8(func_801DDE90(D_800E6968, 0x8C), 0x53, 0x14E, 0x808080);
        func_80029684(buf, D_801DF498, TRADE(D_801DFD7C)[0].levels - n);
        func_801DDCF0(0x26, 0x14E, buf, D_8007EE0C + 5, 0x808080);
    } else {
        func_801DCEB8(func_801DDE90(D_800E6968, 0x8D), 0x26, 0x14E, 0x808080);
    }
    switch (D_801E00A8) {
    case 0:
        func_801DDF5C(x, y + D_801DFD80 * 24 + 0x18, 1, D_8007EE0C + 4);
        func_801DCEB8(func_801DDE90(D_800E6968, 0xA), D_801DFD74, D_801DFD78, 0x808080);
        if ((PAD.repeat & PAD_UP) && D_801E00AC >= 0xB) {
            func_801DF3C4(1);
            D_801E00AC = 0xB;
            if (--D_801DFD80 < 0) {
                if (--D_801E00B0 >= 0) {
                    D_801E00AC = 0;
                    func_800DC5B0();
                } else {
                    D_801E00B0 = 0;
                }
                D_801DFD80 = 0;
            }
        }
        if ((PAD.repeat & PAD_DOWN) && D_801E00AC >= 0xB) {
            func_801DF3C4(1);
            D_801E00AC = 0xB;
            if (++D_801DFD80 >= 0xB) {
                D_801E00B0++;
                v = D_801E01D0 - 0xB;
                if (D_801E00B0 <= v) {
                    D_801E00AC = 0;
                    func_800DC4FC();
                } else {
                    D_801E00B0 = v;
                }
                D_801DFD80 = 0xA;
            } else if (func_801D6D30() == 0) {
                D_801DFD80--;
            }
        }
        if ((PAD.repeat & PAD_OK) && D_801E00AC >= 0xB) {
            func_801DF3C4(8);
            if (TRADE(D_801DFD7C)[0].color == 0 || (TRADE(D_801DFD7C)[0].color & D_801E01C8[func_801D6D30()].color)) {
                if (n < TRADE(D_801DFD7C)[0].levels) {
                    id = func_801D6CB0(func_801D6D30());
                    p = &D_801E01BC[D_801E00B0 + D_801DFD80];
                    if (id != *p) {
                        (*p)++;
                    }
                    if (func_801D711C(D_801E01BC) >= TRADE(D_801DFD7C)[0].levels) {
                        D_801DFD98 = 0;
                        D_801E00A8 = 1;
                        D_801E01B8 = 0;
                    }
                }
            }
        }
        if (PAD.pressed & PAD_CANCEL) {
            func_801DF3C4(6);
            func_801D6FC8(D_801E00A4, D_801E01C4);
            func_800DC498(0x20, 0x10);
            func_800DC624();
            D_801E00AC = 0;
            D_801DFD70 = 1;
        }
        break;
    case 1:
        D_801DFD98++;
        func_801DDF5C(D_801DFD74, D_801DFD78 + ({ s32 t = D_801E01B8 * 16; t + 0x16; }) /* FAKE: load order */, 1, D_8007EE0C + 4);
        func_801DCEB8(func_801DDE90(D_800E6968, 0xB), D_801DFD74, D_801DFD78, 0x808080);
        if (PAD.repeat & (PAD_UP | PAD_DOWN)) {
            func_801DF3C4(1);
            D_801E01B8 = (D_801E01B8 + 1) & 1;
        }
        if ((PAD.pressed & PAD_OK) && D_801DFD98 >= 0x1F) {
            if (D_801E01B8 == 0) {
                func_801D6F30(D_801E01BC);
                func_800DDDA8(func_801D6D74());
                func_801DF3C4(0x1B);
            } else {
                func_801DF3C4(8);
            }
            func_801D70FC(D_801E01BC);
            D_801E00A8 = 0;
        }
        if (PAD.pressed & PAD_CANCEL) {
            func_801D70FC(D_801E01BC);
            func_801DF3C4(6);
            D_801E00A8 = 0;
        }
        break;
    }
}

/* Choosing an item. */
void func_801D82D8(void) {
    func_801D7A64(D_801DFD7C, 0);
    func_801D73CC();
    func_801DCEB8(func_801DDE90(D_800E6968, 9), D_801DFD74, D_801DFD78, 0x808080);
    func_801DDF5C(0x1E, D_801DFD7C * 18 + 0x46, 1, D_8007EE0C + 4);
    if ((PAD.repeat & PAD_UP) && D_801E00AC >= 0x10) {
        D_801DFD7C--;
        if (D_801DFD7C < 0) {
            D_801DFD7C = 0;
        }
        D_801E00AC = 0x10;
        func_801DF3C4(1);
    }
    if ((PAD.repeat & PAD_DOWN) && D_801E00AC >= 0x10) {
        D_801DFD7C++;
        if (D_801E01D0 - 1 < D_801DFD7C) {
            D_801DFD7C = D_801E01D0 - 1;
        }
        D_801E00AC = 0x10;
        func_801DF3C4(1);
    }
    if ((PAD.pressed & PAD_OK) && D_801E00AC >= 0x10) {
        func_801DF3C4(8);
        func_801D7044(D_801E01C0);
        func_800DC498(0x20, 0xB);
        func_800DC624();
        D_801DFD70 = 2;
        D_801E00A8 = 0;
        D_801E00AC = 0;
        D_801E00B0 = 0;
        func_801D70FC(D_801E01BC);
    }
    if (PAD.pressed & PAD_CANCEL) {
        D_801DFD70 = 0;
        func_801DF3C4(6);
    }
}

/* One frame of the trader; 1: leave. */
s32 func_801D84CC(s32 a) {
    u8 *s;

    switch (D_801DFD70) {
    case 2:
        func_801D7CD8();
        break;
    case 1:
        func_801D82D8();
        break;
    case 0:
        func_801DDEA4(0x114, 0x84, D_801DFE30[0], 0x77, D_8007EE0C + 5, 0, 0x808080);
        s = func_801DDE90(D_800E6968, 0x99);
        func_801DCEB8(s, (0xB8 - func_801DCC60(func_801DDE90(D_800E6968, 0x92))) / 2 + 0x114, 0x92, 0x808080);
        func_801DCEB8(func_801DDE90(D_800E6968, 8), D_801DFD74, D_801DFD78, 0x808080);
        if (PAD.pressed & PAD_OK) {
            func_801DF3C4(8);
            func_801D6FC8(D_801E00A4, D_801E01C4);
            func_800DC498(0x20, 0x10);
            func_800DC624();
            D_801E00AC = 0;
            D_801DFD70 = 1;
            D_801DFD7C = 0;
        }
        if (PAD.pressed & PAD_CANCEL) {
            func_801DF3C4(6);
            func_8003D504(D_801E009C);
            func_8003D504(D_801E01BC);
            func_8003D504(D_801E01C4);
            func_8003D504(D_801E01C0);
            func_8003D504(D_801E01C8);
            func_8003D504(D_801E01CC);
            func_8003D504(D_801E00A0);
            return 1;
        }
        break;
    }
    func_801DE288(D_801DFD44, D_8007EE0C + 6, 4);
    return 0;
}

/* Show the picture that is ready; run at each VSync. */
void func_801D8720(void) {
    s32 field;

    if (D_801DFD04 != 0 || DrawSync(1) != 0) {
        D_801DFDA0 = 0;
        return;
    }
    do {
        field = GetODE();
    } while (D_801DFDA4 == field);
    D_801DFDA4 = field;
    PutDispEnv(&D_801E0298->disp);
    PutDrawEnv(&D_801E0298->draw);
    if (D_801DFDA0 != 0) {
        DrawOTag(&D_801E0298->ot[0xFF]);
        D_801DFDAC = VSync(1);
        D_801DFDA0 = 0;
        return;
    }
    if (D_801E0298 == &D_8007EE88[0]) {
        DrawOTag(&D_8007EE88[1].ot[0xFF]);
    } else {
        DrawOTag(&D_8007EE88[0].ot[0xFF]);
    }
    D_801DFDAC = VSync(1);
}

/* Drawing is done: measure the time it took. */
void func_801D8814(void) {
    D_801DFDA8 = VSync(1) - D_801DFDAC;
}

/* The smith's main loop. */
void func_801D8844(s32 mode) {
    s32 unused[2]; /* FAKE: unused stack slot */
    static const MATRIX m0 = { { { 0x1000, 0, 0 }, { 0, 0x1000, 0 }, { 0, 0, 0x1000 } }, { 0, 0x1F4, 0x200 } }; /* own copy: this was a separate source file */
    MATRIX m = m0;
    void *cb;
    s32 n, i, md;
    Resource *p;
    s32 old;

    func_8004582C(9);
    D_801E029C = func_8003D8F4(func_80044924(0xB), 0, 6);
    func_80045F14(0xB, D_801E029C, 0);
    func_80044EE0(0);
    D_801E02A0 = func_8003D8F4(func_80044924(0xC3), 0, 6);
    func_80045F14(0xC3, D_801E02A0, 0);
    func_80044EE0(0);
    func_80041AEC(D_801E02A0);
    func_80042004(D_801E02A0);
    func_80041FD4(D_801E02A0);
    n = 0;
    md = 0;
    p = func_80041F0C(3, 0x65636166); /* "face" */
    if (p)
        D_801E02A4 = func_80041F6C(p);
    cb = func_801D8720;
    D_801DFD9C = 0;
    func_801DC6A8();
    ClearOTagR(D_8007EE88[0].ot, 0x1008);
    ClearOTagR(D_8007EE88[1].ot, 0x1008);
    D_801E0298 = &D_8007EE88[0];
    DrawSync(0);
    D_801DFD04 = 0;
    old = (s32)DrawSyncCallback(func_801D8814);
    VSync(0);
    D_801DFDA4 = GetODE() == 0;
    func_8003F920((s32 *)&cb);
    while (1) {
        if (n >= 3)
            SetDispMask(1);
        i = n & 1;
        D_801E0298 = &D_8007EE88[i];
        ClearOTagR(D_801E0298->ot, 0x100);
        func_8003CC2C(i);
        D_8007EE0C = D_801E0298->ot;
        D_8007EDFC = D_801E0298->ot;
        func_800307F8(&D_801E0298->ot[2]);
        func_80032FAC(&m);
        func_8003E444();
        func_801DED8C(D_8007EE0C + 0xFF);
        if (md != 6) {
            func_801DEF10(0x48, 0x187, 0x1000, D_8007EE0C + 9);
            func_801DEF10(0xD9, -0x10, 0xCCC, D_8007EE0C + 9);
        }
        if (func_801DBDE4(0))
            break;
        func_800DDF50(D_8007EE88[0].draw.clip.x, D_8007EE88[0].draw.clip.y, D_801DFE30[0]);
        func_80030680();
        D_801DFDA0 = 1;
        while (D_801DFDA0)
            ;
        VSync(1);
        n++;
    }
    DrawSync(0);
    func_8003F8C4((s32 *)&cb);
    DrawSyncCallback((void *)old);
    DrawSync(0);
    ResetGraph(1);
    func_8003CCB0();
}

/* The smith's messages in Japanese, for func_800DC8E8, which throws them away in this version. */
void func_801D8B80(s32 a) {
    func_800DC8C8();
    switch (a) {
    case 0:
        func_800DC8E8("\x82\xC7\x82\xF1\x82\xC8\x82\xB2\x97\x70\x8C\x8F\x82\xC5\x82\xB7\x82\xA9\x81\x48", 0x40); /* What can I do for you? */
        break;
    case 1:
        func_800DC8E8("\x89\xBD\x82\xF0", 0x40); /* What */
        func_800DC8E8("\x92\x62\x91\xA2\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41); /* will you have forged? */
        break;
    case 2:
        func_800DC8E8("\x89\xBD\x82\xF0", 0x40); /* What */
        func_800DC8E8("\x95\xAA\x89\xF0\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41); /* will you have taken apart? */
        break;
    case 3:
        func_800DC8E8("\x89\xBD\x82\xF0", 0x40); /* What */
        func_800DC8E8("\x94\x84\x82\xE8\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41); /* will you sell? */
        break;
    case 16:
        switch (D_801DFDCC) {
        case 0:
            func_800DC8E8("\x82\xC7\x82\xCC\x95\x90\x8A\xED\x82\xF0", 0x40); /* Which weapon */
            break;
        case 1:
            func_800DC8E8("\x82\xC7\x82\xCC\x96\x68\x8B\xEF\x82\xF0", 0x40); /* Which armor */
            break;
        case 2:
            func_800DC8E8("\x82\xC7\x82\xCC\x83\x41\x83\x4E\x83\x5A\x83\x54\x83\x8A\x81\x5B\x82\xF0", 0x40); /* Which accessory */
            break;
        }
        func_800DC8E8("\x8D\xEC\x82\xE8\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41); /* shall I make? */
        break;
    case 17:
        func_800DC8E8("\x92\x62\x91\xA2\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x40); /* will you have forged? */
        func_800DC8E8("\x81\x40\x81\x40\x82\xCD\x82\xA2", 0x41); /* Yes */
        func_800DC8E8("\x81\x40\x81\x40\x82\xA2\x82\xA2\x82\xA6", 0x42); /* No */
        break;
    case 18:
        switch (D_801DFDCC) {
        case 0:
            func_800DC8E8("\x82\xBB\x82\xCC\x95\x90\x8A\xED\x82\xF0\x8D\xEC\x82\xE9\x82\xC9\x82\xCD\x81\x41", 0x40); /* To make that weapon, */
            break;
        case 1:
            func_800DC8E8("\x82\xBB\x82\xCC\x96\x68\x8B\xEF\x82\xF0\x8D\xEC\x82\xE9\x82\xC9\x82\xCD\x81\x41", 0x40); /* To make that armor, */
            break;
        case 2:
            func_800DC8E8("\x82\xBB\x82\xEA\x82\xF0\x8D\xEC\x82\xE9\x82\xC9\x82\xCD\x81\x41", 0x40); /* To make that, */
            break;
        }
        func_800DC8E8("\x91\x66\x8D\xDE\x82\xAA\x91\xAB\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x82\xE6\x81\x42", 0x41); /* there is not enough material. */
        break;
    case 19:
        func_800DC8E8("\x82\xA8\x8B\xE0\x82\xAA\x91\xAB\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x82\xE6\x81\x49", 0x40); /* There is not enough money! */
        break;
    case 20:
        func_800DC8E8("\x82\xCD\x82\xA2\x81\x41\x82\x50\x92\x9A\x82\xA0\x82\xAA\x82\xE8\x81\x49", 0x40); /* There, all done! */
        func_800DC8E8("\x82\xA0\x82\xE8\x82\xAA\x82\xC6\x82\xA4\x82\xB2\x82\xB4\x82\xA2\x82\xDC\x82\xB5\x82\xBD\x81\x42", 0x41); /* Thank you. */
        break;
    case 32:
        switch (D_801DFDCC) {
        case 0:
            func_800DC8E8("\x82\xC7\x82\xCC\x95\x90\x8A\xED\x82\xF0", 0x40); /* Which weapon */
            break;
        case 1:
            func_800DC8E8("\x82\xC7\x82\xCC\x96\x68\x8B\xEF\x82\xF0", 0x40); /* Which armor */
            break;
        case 2:
            func_800DC8E8("\x82\xC7\x82\xCC\x83\x41\x83\x4E\x83\x5A\x83\x54\x83\x8A\x81\x5B\x82\xF0", 0x40); /* Which accessory */
            break;
        }
        func_800DC8E8("\x95\xAA\x89\xF0\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41); /* will you have taken apart? */
        break;
    case 33:
        func_800DC8E8("\x95\xAA\x89\xF0\x82\xB5\x82\xC4\x82\xE0\x82\xA2\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81\x48", 0x40); /* Is it all right to take it apart? */
        func_800DC8E8("\x81\x40\x81\x40\x82\xCD\x82\xA2", 0x41); /* Yes */
        func_800DC8E8("\x81\x40\x81\x40\x82\xA2\x82\xA2\x82\xA6", 0x42); /* No */
        break;
    case 34:
        func_800DC8E8("\x91\x95\x94\xF5\x92\x86\x82\xCC\x82\xE0\x82\xCC\x82\xCD", 0x40); /* Things in use */
        func_800DC8E8("\x95\xAA\x89\xF0\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x82\xE6", 0x41); /* cannot be taken apart. */
        break;
    case 35:
        func_800DC8E8("\x82\xA8\x8B\xE0\x82\xAA\x91\xAB\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x82\xE6\x81\x49", 0x40); /* There is not enough money! */
        break;
    case 36:
        func_800DC8E8("\x82\xCD\x82\xA2\x81\x41\x82\x50\x92\x9A\x82\xA0\x82\xAA\x82\xE8\x81\x49", 0x40); /* There, all done! */
        func_800DC8E8("\x82\xA0\x82\xE8\x82\xAA\x82\xC6\x82\xA4\x82\xB2\x82\xB4\x82\xA2\x82\xDC\x82\xB5\x82\xBD\x81\x42", 0x41); /* Thank you. */
        func_800DC8E8("", 0x42);
        func_800DC8E8("\x82\x58\x82\x58\x8C\xC2\x88\xC8\x8F\xE3\x82\xCC", 0x43); /* Material you cannot carry, */
        func_800DC8E8("\x8E\x9D\x82\xBF\x82\xAB\x82\xEA\x82\xC8\x82\xA2\x91\x66\x8D\xDE\x82\xCD", 0x44); /* beyond 99, */
        func_800DC8E8("\x89\xBA\x8E\xE6\x82\xE8\x82\xB5\x82\xC4\x82\xA8\x82\xAB\x82\xDC\x82\xB5\x82\xBD\x82\xE6\x81\x42", 0x45); /* I have bought from you. */
        break;
    case 48:
        switch (D_801DFDCC) {
        case 0:
            func_800DC8E8("\x82\xC7\x82\xCC\x95\x90\x8A\xED\x82\xF0", 0x40); /* Which weapon */
            break;
        case 1:
            func_800DC8E8("\x82\xC7\x82\xCC\x96\x68\x8B\xEF\x82\xF0", 0x40); /* Which armor */
            break;
        case 2:
            func_800DC8E8("\x82\xC7\x82\xCC\x83\x41\x83\x4E\x83\x5A\x83\x54\x83\x8A\x81\x5B\x82\xF0", 0x40); /* Which accessory */
            break;
        }
        func_800DC8E8("\x94\x84\x82\xE8\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41); /* will you sell? */
        break;
    case 49:
        func_800DC8E8("\x82\xA2\x82\xAD\x82\xC2", 0x40); /* How many */
        func_800DC8E8("\x94\x84\x82\xE8\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41); /* will you sell? */
        break;
    case 50:
        func_800DC8E8("\x91\x95\x94\xF5\x92\x86\x82\xCC\x82\xE0\x82\xCC\x82\xCD", 0x40); /* Things in use */
        func_800DC8E8("\x89\xBA\x8E\xE6\x82\xE8\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81\x42\0\0\0", 0x41); /* cannot be sold.; FAKE: the zeros move the next jump table, a source file ended here */
        break;
    }
}

/* Load the tables of the smith. */
void func_801D8F48(s32 mode) {
    D_801E045C = func_8003D8F4(0x300, 0, 6);
    func_8004582C(9);
    D_801E02AC = func_8003D8F4(func_80044924(0xBF), 0, 6);
    func_80045F14(0xBF, D_801E02AC, 0);
    D_801E02B4 = func_8003D8F4(func_80044924(0xC0), 0, 6);
    func_80045F14(0xC0, D_801E02B4, 0);
    D_801E02B8 = func_8003D8F4(func_80044924(0xA), 0, 6);
    func_80045F14(0xA, D_801E02B8, 0);
    D_801E02A8 = func_8003D8F4(func_80044924(8), 0, 6);
    func_80045F14(8, D_801E02A8, 0);
    func_80044EE0(0);
    D_801DFDC8 = 0;
    D_801E0348 = 0;
    D_801E0350 = 0;
    D_801E02B0 = D_801E02AC + D_800E21EC * 0x40;
    func_801D8B80(0);
}

const NumText D_801DF778 = { 0x20202020, 0x20202020, 0x202020 };

const u8 D_801DF784[] = "%3d";

const u8 D_801DF788[] = "%03d";

/* As func_801D4200. */
void func_801D9088(s32 x, s32 y, s32 n) {
    u8 s0[8];
    u8 s1[8];
    u8 s2[8];
    NumText u = D_801DF778;
    s32 lo, mid, hi;
    s32 unused[2]; /* FAKE: unused stack slot */

    lo = n % 1000;
    n /= 1000;
    mid = n % 1000;
    n /= 1000;
    hi = n % 1000;
    if (mid == 0 && hi == 0) {
        func_80029684(s0, D_801DF784, lo);
    } else {
        func_80029684(s0, D_801DF788, lo);
    }
    if (hi == 0) {
        func_80029684(s1, D_801DF784, mid);
    } else {
        func_80029684(s1, D_801DF788, mid);
    }
    func_80029684(s2, D_801DF784, hi);
    ((u8 *)&u)[8] = s0[0];
    ((u8 *)&u)[9] = s0[1];
    ((u8 *)&u)[10] = s0[2];
    if (mid > 0 || hi > 0) {
        ((u8 *)&u)[7] = ',';
        ((u8 *)&u)[4] = s1[0];
        ((u8 *)&u)[5] = s1[1];
        ((u8 *)&u)[6] = s1[2];
    }
    if (hi > 0) {
        ((u8 *)&u)[3] = ',';
        ((u8 *)&u)[0] = s2[0];
        ((u8 *)&u)[1] = s2[1];
        ((u8 *)&u)[2] = s2[2];
    }
    func_801DDCC8(x, y, (u8 *)&u, D_8007EE0C + 4);
    func_801DDEA4(x + 0x58, y, D_801DFE30[0], 0x21, D_8007EE0C + 4, 0, 0x808080);
}

/* How many of a character's five equipment slots hold this item. */
s32 func_801D9290(s32 who, s32 id) {
    s32 n = 0;

    if (D_8006EBC8.chars[who].h20 == id) {
        n++;
    }
    if (D_8006EBC8.chars[who].h22 == id) {
        n++;
    }
    if (D_8006EBC8.chars[who].h24[0] == id) {
        n++;
    }
    if (D_8006EBC8.chars[who].h24[1] == id) {
        n++;
    }
    if (D_8006EBC8.chars[who].h24[2] == id) {
        n++;
    }
    return n;
}

/* How many of an item are in use by all characters. */
s32 func_801D9310(s32 item) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 0x2C; i++) {
        if (func_800DCA30(i) != 0) {
            n += func_801D9290(i, item);
        }
    }
    return n;
}

/* How many of an item are not in use. */
s32 func_801D9374(s32 a0) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0x180; i++) {
        if (D_8006EBC8.h2718[i] == a0) {
            r = D_8006EBC8.b2A18[i];
            break;
        }
    }
    return r;
}

/* The item the cursor is on, 0: none. */
s32 func_801D93C0(void) {
    s32 v = D_801E045C[D_801E0350 + D_801DFDD8];

    if (v == -1) {
        v = 0;
    }
    return v;
}

/* What it costs to forge the chosen item: for each piece of material a fifth of the price of the last
 * of the first seven kinds in it, 200 if there is none of them but kind 0. */
s32 func_801D9404(void) {
    s32 tot = 0;
    s32 last = 0;
    s32 i, x;

    for (i = 0; i < 0x20; i++) {
        u8 *p = D_801E02B4;
        s32 k = func_801D93C0() << 5;
        s32 v = p[i + k];

        if (v != 0) {
            if (i < 7)
                last = i;
            tot += v;
        }
    }
    if (last == 0) {
        x = 1000;
    } else {
        x = D_801E02B8[last].price * 10;
    }
    x /= 5;
    return x * tot;
}

/* Item n of the list, 0: none. */
s32 func_801D94F4(s32 i) {
    s32 v = D_801E045C[i];

    if (v == -1) {
        v = 0;
    }
    return v;
}

/* Make the list of what this smith can make, of one kind. */
void func_801D9520(s16 *a0, s16 *a1, s32 a2) {
    s32 i, m;

    D_801E0460 = 0;
    m = -1;
    for (i = 0x17F; i >= 0; i--)
        a1[i] = m;
    for (i = 0; i < 0x40; i++, a0++) {
        s32 v = *a0;

        if (v == 0)
            break;
        if ((D_801E02B8[v].kind & 0xF) == a2) {
            a1[D_801E0460] = *a0;
            D_801E0460++;
        }
    }
    if (D_801E0460 < 0xB)
        D_801E0460 = 0xB;
}

/* Make the list of the items of one kind that can be taken apart or sold, also those in use. It does not
 * return a value though declared so. */
s32 func_801D95D4(s16 *o, s32 m) {
    s32 v[4];
    s32 i, j, k, n, e;

    D_801E0460 = 0;
    e = -1;
    for (i = 0x17F; i >= 0; i--) {
        o[i] = e;
    }
    for (i = 0; i < 0x180; i++) {
        if (D_8006EBC8.h2718[i] != 0 && (D_801E02B8[D_8006EBC8.h2718[i]].kind & 0xF) == m) {
            if (D_801DFDC8 == 0x20) {
                if (D_801E02B8[D_8006EBC8.h2718[i]].flags & 0x20) {
                    continue;
                }
            } else if (D_801DFDC8 == 0x30) {
                if (D_801E02B8[D_8006EBC8.h2718[i]].flags & 0x80) {
                    continue;
                }
            }
            o[D_801E0460] = D_8006EBC8.h2718[i];
            D_801E0460++;
        }
    }
    for (i = 0; i < 0x2C; i++) {
        if (func_800DCA30(i) != 0) {
            switch (m) {
            case 0:
                v[0] = D_8006EBC8.chars[i].h20;
                n = 1;
                break;
            case 1:
                v[0] = D_8006EBC8.chars[i].h22;
                n = 1;
                break;
            case 2:
                v[0] = D_8006EBC8.chars[i].h24[0];
                v[1] = D_8006EBC8.chars[i].h24[1];
                v[2] = D_8006EBC8.chars[i].h24[2];
                n = 3;
                break;
            }
            for (j = 0; j < n; j++) {
                if (v[j] != 0 && !(D_801E02B8[v[j]].flags & 0x20)) {
                    for (k = 0; k < D_801E0460; k++) {
                        if (o[k] == v[j]) {
                            break;
                        }
                    }
                    if (k == D_801E0460) {
                        D_801E0460++;
                        o[k] = v[j];
                    }
                }
            }
        }
    }
    if (D_801E0460 < 11) {
        D_801E0460 = 11;
    }
}

/* Draw sign 10 and a number of two digits; not used. */
void func_801D9884(s32 x, s32 y, s32 n, s32 col) {
    s32 tens, ones;

    tens = n / 10;
    ones = n - tens * 10;
    func_801DDEA4(x, y, D_801DFE90, 10, D_8007EE0C + 5, 0, col);
    if (tens != 0) {
        func_801DDEA4(x + 8, y, D_801DFE90, tens + 11, D_8007EE0C + 5, 0, col);
    }
    func_801DDEA4(x + 0x10, y, D_801DFE90, ones + 11, D_8007EE0C + 5, 0, col);
}

/* Draw sign 2 and a number of two digits; not used. */
void func_801D9988(s32 x, s32 y, s32 n, s32 col) {
    s32 tens, ones;

    tens = n / 10;
    ones = n - tens * 10;
    func_801DDEA4(x, y, D_801DFE90, 2, D_8007EE0C + 5, 0, col);
    if (tens != 0) {
        func_801DDEA4(x + 8, y, D_801DFE90, tens + 11, D_8007EE0C + 5, 0, col);
    }
    func_801DDEA4(x + 0x10, y, D_801DFE90, ones + 11, D_8007EE0C + 5, 0, col);
}

/* Draw "needed / there"; needed = -1: a sign. */
void func_801D9A8C(s32 x, s32 y, s32 a, s32 b, s32 c) {
    u8 buf[0x10];

    if (a != -1) {
        func_80029684(buf, D_801DF790, a);
        func_801DDB60(x, y + 2, buf, c, D_8007EE0C + 5);
    } else {
        func_801DDEA4(x + 2, y, D_801DFE30[0], 0x9E, D_8007EE0C + 5, 0, c);
    }
    func_801DDEA4(x + 0x10, y, D_801DFE30[0], 0x13, D_8007EE0C + 5, 0, c);
    func_80029684(buf, D_801DF790, b);
    func_801DDB60(x + 0x18, y + 2, buf, c, D_8007EE0C + 5);
}

/* The list of items to forge or take apart. */
void func_801D9BB0(s32 a0) {
    u8 buf[0x38];
    u8 s[0x38];
    s32 i, x, y, r, t;

    func_801DDEA4(0x14, 0x20, D_801DFE30[0], a0 + 0x9A, D_8007EE0C + 5, 0, 0x808080);
    func_801DCEB8(func_801DDE90(D_800E6968, 0x8E), 0x1E, 0x144, 0x808080);
    func_801DCEB8(func_801DDE90(D_800E6968, 0x8F), 0x1E, 0x154, 0x808080);
    func_80029684(buf, D_801DF790, func_801D9310(func_801D93C0()));
    func_801DDB60(0xA0, 0x148, buf, 0x808080, D_8007EE0C + 5);
    x = 0x14;
    func_80029684(buf, D_801DF790, func_801D9374(func_801D93C0()));
    func_801DDB60(0xA0, 0x158, buf, 0x808080, D_8007EE0C + 5);
    if (D_801E0350 + 0xB < D_801E0460) {
        func_800DDE50(0xD2, 0x12E, 0, 1, D_801DFE30[7]);
    }
    if (D_801E0350 > 0) {
        func_800DDE50(0xD2, 0x32, 1, 0, D_801DFE30[7]);
    }
    i = 0;
    y = 0x20;
loop: /* FAKE: a for loop gives other registers */
    t = y + 0x10;
    if (D_801E0350 + i < D_801E0460) {
        r = func_801D94F4(D_801E0350 + i);
        if (r > 0) {
            func_801DCA78(func_801DDE48(0, r), x + 0x30, t, 0x808080);
        }
        i++;
        y += 0x18;
        if (i < 0xB) {
            goto loop;
        }
    }
    if (func_800DC930() != 0 && D_801E034C < 0xB) {
        func_800DC63C();
        func_800DC63C();
        s[0] = 0;
        if (func_800DC738(s) == 0) {
            D_801E034C = 0xB;
        } else {
            D_801E034C = D_801E034C + 1;
        }
    }
}

/* The window with the materials of the chosen item; f: 0: just done, without the numbers needed. */
void func_801D9E18(s32 f) {
    s32 i, n;
    s32 bx = 0xDC;
    s32 by = 0x20;

    if (D_801DFDC8 == 0x10) {
        func_801DDEA4(0xDC, 0x20, D_801DFE30[0], 0x9D, D_8007EE0C + 5, 0, 0x808080);
        func_801DCEB8(func_801DDE90(D_800E6968, 0x91), 0x174, 0x1C, 0x808080);
        func_801D9088(0x174, 0xD8, func_801D9404());
        func_801DCEB8(func_801DDE90(D_800E6968, 0x90), 0x154, 0xD4, 0x808080);
    } else {
        func_801DDEA4(0xDC, 0x20, D_801DFE30[0], 0x9F, D_8007EE0C + 5, 0, 0x808080);
        func_801DCEB8(func_801DDE90(D_800E6968, 0x93), 0x134, 0x1C, 0x808080);
    }
    for (i = 0, n = 0; i < 0x20; i++) {
        u8 *q = D_801E02B4;
        s32 c;

        q += i + func_801D93C0() * 32;
        c = *q;
        if (c != 0) {
            s32 col = 0x808080;
            s32 x = (n & 1) * 0x90;
            s32 y = (n >> 1) * 0x18;
            s32 m = D_801E02C8[i];

            if (m < c && D_801DFDC8 == 0x10) {
                col = 0x303080;
            }
            func_801DCA78(func_801DDE48(0, i) + 1, bx + x + 4, by + y + 0x10, 0x808080);
            if (f == 0) {
                c = -1;
            }
            func_801D9A8C(bx + x + 0x60, by + y + 0x10, c, m, col);
            n++;
        }
    }
}

/* Weapon of a character. */
s32 func_801DA074(s32 c) {
    return D_8006EBC8.chars[c].h20;
}

/* Armor of a character. */
s32 func_801DA0A0(s32 c) {
    return D_8006EBC8.chars[c].h22;
}

/* Accessory n of a character. */
s32 func_801DA0CC(s32 c, s32 n) {
    return D_8006EBC8.chars[c].h24[n];
}

static __inline__ s32 bit(s32 id, s32 n) {
    if (n < 32) {
        return (D_801E02B8[id].users[0] >> n) & 1;
    }
    return (D_801E02B8[id].users[1] >> (n - 32)) & 1;
}

/* All characters: those who cannot use the item are dark, the others get a sign if it is better or worse
 * than theirs, or the same. */
void func_801DA100(s32 x, s32 y) {
    s32 i, j, n, m, k, id, col, a;

    func_801DDEA4(x, y, D_801DFE30[0], 0xAD, D_8007EE0C + 5, 0, 0x808080);
    n = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 11; j++, n++) {
            s32 sx = x + j * 24;

            col = 0x707070;
            k = D_8006EBC8.chars[n].portrait + 1;
            id = func_801D93C0();
            if (func_800DCA30(n) != 0) {
                if (bit(id, n) == 0) {
                    col = 0x303030;
                }
            } else {
                col = 0;
            }
            func_801DDEA4(sx, y + i * 24, D_801E02A4, k, D_8007EE0C + 5, 0, col);
            k = 0;
            id = func_801D93C0();
            if (id != 0 && col == 0x707070) {
                switch (D_801E02B8[id].kind & 0xF) {
                case 0:
                    a = (s16)func_801DA074(n);
                    if (a == id) {
                        k = 3;
                    } else if (D_801E02A8[a].b4 > D_801E02A8[id].b4) {
                        k = 2;
                    } else if (D_801E02A8[a].b4 < D_801E02A8[id].b4) {
                        k = 1;
                    }
                    break;
                case 1:
                    a = (s16)func_801DA0A0(n);
                    if (a == id) {
                        k = 3;
                    } else if (D_801E02A8[a].b4 > D_801E02A8[id].b4) {
                        k = 2;
                    } else if (D_801E02A8[a].b4 < D_801E02A8[id].b4) {
                        k = 1;
                    }
                    break;
                case 2:
                    for (m = 0; m < 3; m++) {
                        if ((s16)func_801DA0CC(n, m) == id) {
                            k = 3;
                        }
                    }
                    break;
                }
                if (k != 0) {
                    func_801DDEA4(sx, y + i * 24, D_801E02A4, k + 0x33, D_8007EE0C + 4, 0, 0x808080);
                }
            }
        }
    }
}

/* Count the materials. */
void func_801DA46C(void) {
    s32 i;

    for (i = 0; i < 0x20; i++)
        D_801E02C8[i] = func_801D9374(i);
}

/* Can the chosen item be forged? 0: yes, 1: not enough material, 2: not enough money. */
s32 func_801DA4B8(void) {
    s32 ok = 1;
    s32 i;

    for (i = 0; i < 0x20; i++) {
        u8 *p = D_801E02B4;
        s32 k = func_801D93C0() << 5;
        s32 v = p[i + k];

        if (v != 0 && func_801D9374(i) < v)
            ok = 0;
    }
    if (ok)
        return (D_8006EBC8.money < func_801D9404()) * 2;
    return 1;
}

/* Forge it. */
s32 func_801DA570(void) {
    s32 i, j, n;

    for (i = 0; i < 0x20; i++) {
        u8 *p = D_801E02B4;
        s32 k = func_801D93C0() << 5;

        n = p[i + k];
        if (n != 0) {
            for (j = 0; j < n; j++)
                func_800DDD44(i);
        }
    }
    func_800DDDA8(func_801D93C0());
    func_801DA46C();
    D_8006EBC8.money -= func_801D9404();
    return 1;
}

const u8 D_801DF790[] = "%2d";

/* Forging: 0: choose an item, 1: sure?, 2, 3: not enough material or money, 4: done. */
void func_801DA640(void) {
    u8 *s;
    s32 x, y;

    func_801D9BB0(D_801DFDCC);
    D_801DFD04 = 1;
    func_800DC9D0();
    DrawSync(0);
    D_801DFD04 = 0;
    x = 0x14;
    y = 0x20;
    switch (D_801E0348) {
    case 0:
        s = func_801DDE90(D_800E6968, D_801DFDCC + 0x11);
        func_801DCEB8(s, D_801DFDD0, D_801DFDD4, 0x808080);
        func_801DA100(0xE6, 0x13A);
        func_801D9E18(1);
        func_801DDF5C(x + 10, y + D_801DFDD8 * 24 + 0x10, 1, D_8007EE0C + 4);
        if (PAD.repeat & PAD_UP) {
            if (D_801E034C == 0xB) {
                func_801DF3C4(1);
                D_801E034C = 0xB;
                if (--D_801DFDD8 < 0) {
                    if (--D_801E0350 >= 0) {
                        D_801E034C = 0;
                        func_800DC5B0();
                    } else {
                        D_801E0350 = 0;
                    }
                    D_801DFDD8 = 0;
                }
            }
        }
        if (PAD.repeat & PAD_DOWN) {
            if (D_801E034C == 0xB) {
                func_801DF3C4(1);
                D_801E034C = 0xB;
                if (++D_801DFDD8 >= 0xB) {
                    if (++D_801E0350 <= D_801E0460 - 0xB) {
                        D_801E034C = 0;
                        func_800DC4FC();
                    } else {
                        D_801E0350 = D_801E0460 - 0xB;
                    }
                    D_801DFDD8 = 0xA;
                } else if (func_801D93C0() == 0) {
                    D_801DFDD8--;
                }
            }
        }
        if (PAD.pressed & PAD_OK) {
            if (D_801E034C == 0xB) {
                func_801DF3C4(8);
                switch (func_801DA4B8()) {
                case 0:
                    D_801E0458 = 1;
                    D_801E0348 = 1;
                    break;
                case 1:
                    D_801DFDF4 = 0x78;
                    D_801E0348 = 2;
                    break;
                case 2:
                    D_801DFDF4 = 0x78;
                    D_801E0348 = 3;
                    break;
                }
                func_801D8B80(D_801E0348 + 0x10);
            }
        }
        if (PAD.pressed & PAD_CANCEL) {
            D_801DFDC8 = 1;
            func_801DF3C4(6);
            func_801D8B80(0);
        }
        break;
    case 1:
        s = func_801DDE90(D_800E6968, 0x14);
        func_801DCEB8(s, D_801DFDD0, D_801DFDD4, 0x808080);
        func_801D9E18(1);
        func_801DDF5C(x + 10, y + D_801DFDD8 * 24 + 0x10, 0, D_8007EE0C + 4);
        func_801DDF5C(D_801DFDD0, D_801DFDD4 + D_801E0458 * 16 + 0x16, 1, D_8007EE0C + 4);
        if (PAD.pressed & (PAD_UP | PAD_DOWN)) {
            D_801E0458 = (D_801E0458 + 1) & 1;
        }
        if (PAD.pressed & PAD_OK) {
            if (D_801E0458 == 0) {
                func_801DF3C4(0xBF);
                func_801DA570();
                D_801DFDF4 = 0x78;
                D_801E0348 = 4;
            } else {
                func_801DF3C4(6);
                D_801E0348 = 0;
            }
            func_801D8B80(D_801E0348 + 0x10);
        }
        break;
    case 2:
    case 3:
        if (D_801E0348 == 2) {
            s = func_801DDE90(D_800E6968, D_801DFDCC + 0x15);
            func_801DCEB8(s, D_801DFDD0, D_801DFDD4, 0x808080);
        } else {
            s = func_801DDE90(D_800E6968, 0x18);
            func_801DCEB8(s, D_801DFDD0, D_801DFDD4, 0x808080);
        }
        func_801D9E18(1);
        func_801DDF5C(x + 10, y + D_801DFDD8 * 24 + 0x10, 1, D_8007EE0C + 4);
        D_801DFDF4 -= D_1F800010;
        if (D_801DFDF4 <= 0) {
            D_801E0348 = 0;
            func_801D8B80(0x10);
        }
        break;
    case 4:
        s = func_801DDE90(D_800E6968, 0x19);
        func_801DCEB8(s, D_801DFDD0, D_801DFDD4, 0x808080);
        func_801D9E18(0);
        func_801DDF5C(x + 10, y + D_801DFDD8 * 24 + 0x10, 1, D_8007EE0C + 4);
        D_801DFDF4 -= D_1F800010;
        if (D_801DFDF4 <= 0) {
            D_801E0348 = 0;
            func_801D8B80(0x10);
        }
        break;
    }
}

const s32 jtbl_801DF794_pad = 0; /* aligns the next jump table */

/* Can the chosen item be taken apart? 0: yes, 1: no, all are in use. */
s32 func_801DABB0(void) {
    return func_801D9374(func_801D93C0()) < 1;
}

/* Take it apart: all its materials come back. What goes beyond 99 is sold for a quarter. */
s32 func_801DABD8(void) {
    s32 i, j, n, x;
    u8 *p;

    D_801DFDF8 = 0;
    for (i = 0; i < 0x20; i++) {
        p = D_801E02B4;
        p += i + func_801D93C0() * 32;
        n = *p;
        if (n != 0) {
            x = n + func_801D9374(i) - 0x63;
            if (x > 0) {
                x = x * D_801E02B8[i].price * 10;
                D_8006EBC8.money += x / 4;
                D_801DFDF8 = 1;
            }
            for (j = 0; j < n; j++) {
                func_800DDDA8(i);
            }
        }
    }
    func_800DDD44(func_801D93C0());
    func_801DA46C();
    return 1;
}

/* Taking apart: 0: choose an item, 1: sure?, 2, 3: not possible, 4: done. */
void func_801DAD08(void) {
    s32 x, y;
    u8 *s;

    func_801D9BB0(D_801DFDCC);
    D_801DFD04 = 1;
    func_800DC9D0();
    DrawSync(0);
    D_801DFD04 = 0;
    x = 0x14;
    y = 0x20;
    switch (D_801E0348) {
    case 0:
        func_801DCEB8(func_801DDE90(D_800E6968, D_801DFDCC + 0x1A), D_801DFDD0, D_801DFDD4, 0x808080);
        func_801D9E18(1);
        func_801DDF5C(x | 0xA, y + D_801DFDD8 * 24 + 0x10, 1, D_8007EE0C + 4);
        if ((PAD.repeat & PAD_UP) && D_801E034C == 11) {
            func_801DF3C4(1);
            D_801E034C = 11;
            D_801DFDD8--;
            if (D_801DFDD8 < 0) {
                D_801E0350--;
                if (D_801E0350 >= 0) {
                    D_801E034C = 0;
                    func_800DC5B0();
                } else {
                    D_801E0350 = 0;
                }
                D_801DFDD8 = 0;
            }
        }
        if ((PAD.repeat & PAD_DOWN) && D_801E034C == 11) {
            func_801DF3C4(1);
            D_801E034C = 11;
            D_801DFDD8++;
            if (D_801DFDD8 >= 11) {
                D_801E0350++;
                if (D_801E0350 <= D_801E0460 - 11) {
                    D_801E034C = 0;
                    func_800DC4FC();
                } else {
                    D_801E0350 = D_801E0460 - 11;
                }
                D_801DFDD8 = 10;
            } else if (func_801D93C0() == 0) {
                D_801DFDD8--;
            }
        }
        if ((PAD.pressed & PAD_OK) && D_801E034C == 11) {
            func_801DF3C4(8);
            switch (func_801DABB0()) {
            case 0:
                D_801E0458 = 1;
                D_801E0348 = 1;
                break;
            case 1:
                D_801DFDF4 = 0x78;
                D_801E0348 = 2;
                break;
            case 2:
                D_801DFDF4 = 0x78;
                D_801E0348 = 3;
                break;
            }
            func_801D8B80(D_801E0348 + 0x20);
        }
        if (PAD.pressed & PAD_CANCEL) {
            D_801DFDC8 = 2;
            func_801DF3C4(6);
            func_801D8B80(0);
        }
        break;
    case 1:
        func_801DCEB8(func_801DDE90(D_800E6968, 0x1D), D_801DFDD0, D_801DFDD4, 0x808080);
        func_801D9E18(1);
        func_801DDF5C(x | 0xA, y + D_801DFDD8 * 24 + 0x10, 0, D_8007EE0C + 4);
        func_801DDF5C(D_801DFDD0, D_801DFDD4 + D_801E0458 * 16 + 0x16, 1, D_8007EE0C + 4);
        if (PAD.pressed & (PAD_UP | PAD_DOWN)) {
            D_801E0458 = (D_801E0458 + 1) & 1;
        }
        if (PAD.pressed & PAD_OK) {
            if (D_801E0458 == 0) {
                func_801DF3C4(0xBF);
                func_801DABD8();
                func_801D95D4(D_801E045C, D_801DFDCC);
                func_800DC624();
                D_801E034C = 0;
                D_801DFDF4 = 0x78;
                D_801E0348 = 4;
            } else {
                func_801DF3C4(6);
                D_801E0348 = 0;
            }
            func_801D8B80(D_801E0348 + 0x20);
        }
        break;
    case 2:
    case 3:
        if (D_801E0348 == 2) {
            s = func_801DDE90(D_800E6968, 0x1E);
        } else {
            s = func_801DDE90(D_800E6968, 0x18);
        }
        func_801DCEB8(s, D_801DFDD0, D_801DFDD4, 0x808080);
        func_801D9E18(1);
        func_801DDF5C(x | 0xA, y + D_801DFDD8 * 24 + 0x10, 1, D_8007EE0C + 4);
        D_801DFDF4 -= D_1F800010;
        if (D_801DFDF4 <= 0) {
            D_801E0348 = 0;
            func_801D8B80(0x20);
        }
        break;
    case 4:
        func_801DCEB8(func_801DDE90(D_800E6968, 0x1F), D_801DFDD0, D_801DFDD4, 0x808080);
        func_801D9E18(0);
        func_801DDF5C(x | 0xA, y + D_801DFDD8 * 24 + 0x10, 1, D_8007EE0C + 4);
        D_801DFDF4 -= D_1F800010;
        if (D_801DFDF4 <= 0) {
            D_801E0348 = 0;
            func_801D8B80(0x20);
        }
        if (D_801DFDF8) {
            func_801DCEB8(func_801DDE90(D_800E6968, 0x20), D_801DFDD0, D_801DFDD4 + 0x40, 0x808080);
        }
        break;
    }
}

/* Price of n of the chosen item. */
s32 func_801DB340(s32 n) {
    s32 v = D_801E02B8[((s32 (*)(s32))func_801D93C0)(n)].price;
    s32 m = n * 10;

    return v * m;
}

/* The list of items to sell. It does not return a value though declared so. */
s32 func_801DB394(s32 a0) {
    u8 buf[0x28];
    u8 s[0x70];
    s32 i, x, y, r, t;
    u8 *fmt;

    func_801DDEA4(0x14, 0x20, D_801DFE30[0], a0 + 0xA0, D_8007EE0C + 5, 0, 0x808080);
    x = 0x14;
    if (D_801E0350 + 0xB < D_801E0460) {
        func_800DDE50(0x11C, 0x138, 0, 1, D_801DFE30[7]);
    }
    if (D_801E0350 > 0) {
        func_800DDE50(0x11C, 0x32, 1, 0, D_801DFE30[7]);
    }
    for (i = 0, fmt = "%6d", y = 0x20; i < 0xB; i++, y += 0x18) {
        t = y + 0x10;
        if (D_801E0350 + i >= D_801E0460) {
            break;
        }
        r = func_801D94F4(D_801E0350 + i);
        if (r > 0) {
            func_801DCA78(func_801DDE48(0, r), x + 0x30, t, 0x808080);
            func_80029684(buf, fmt, (D_801E02B8[r].price * 10) / 4);
            func_801DDB38(x + 0xB0, y + 0x12, buf, D_8007EE0C + 4);
        }
    }
    if (func_800DC930() != 0) {
        if (D_801E034C < 0xB) {
            func_800DC63C();
            func_800DC63C();
            s[0] = 0;
            if (func_800DC738(s) == 0) {
                D_801E034C = 0xB;
            } else {
                D_801E034C = D_801E034C + 1;
            }
        } else if (D_801E034C < 0xE) {
            D_801E034C = D_801E034C + 1;
        }
    }
}

/* The window about the chosen item: how many there are, what it is. */
void func_801DB5B8(void) {
    u8 buf[0x10];
    s32 n;

    func_801DDEA4(0x126, 0x46, D_801DFE30[0], 0x85, D_8007EE0C + 5, 0, 0x808080);
    func_801DCEB8(func_801DDE90(D_800E6968, 0x8E), 0x12E, 0x9D, 0x808080);
    func_801DCEB8(func_801DDE90(D_800E6968, 0x8F), 0x12E, 0xAF, 0x808080);
    func_80029684(buf, D_801DF790, func_801D9310(func_801D93C0()));
    func_801DDB60(0x1AE, 0xA1, buf, 0x808080, D_8007EE0C + 5);
    func_80029684(buf, D_801DF790, func_801D9374(func_801D93C0()));
    func_801DDB60(0x1AE, 0xB3, buf, 0x808080, D_8007EE0C + 5);
    n = func_801D93C0() * 3;
    func_801DCA78(func_801DDE90(D_801E029C, n), 0x12E, 0x5E, 0x808080);
    func_801DCA78(func_801DDE90(D_801E029C, n + 1), 0x12E, 0x6E, 0x808080);
    func_801DCA78(func_801DDE90(D_801E029C, n + 2), 0x12E, 0x7E, 0x808080);
}

/* Selling: 0: choose an item, 1: how many, 2: all are in use. */
void func_801DB768(void) {
    u8 buf[8];

    func_801DB394(D_801DFDCC);
    func_801DB5B8();
    D_801DFD04 = 1;
    func_800DC9D0();
    DrawSync(0);
    D_801DFD04 = 0;
    switch (D_801E0348) {
    case 0:
        func_801DCEB8(func_801DDE90(D_800E6968, D_801DFDCC + 0x21), D_801DFDD0, D_801DFDD4, 0x808080);
        func_801DDF5C(0x1E, D_801DFDD8 * 24 + 0x30, 1, D_8007EE0C + 4);
        if ((PAD.repeat & PAD_UP) && D_801E034C >= 11) {
            func_801DF3C4(1);
            D_801E034C = 11;
            D_801DFDD8--;
            if (D_801DFDD8 < 0) {
                D_801E0350--;
                if (D_801E0350 >= 0) {
                    D_801E034C = 0;
                    func_800DC5B0();
                } else {
                    D_801E0350 = 0;
                }
                D_801DFDD8 = 0;
            }
        }
        if ((PAD.repeat & PAD_DOWN) && D_801E034C >= 11) {
            func_801DF3C4(1);
            D_801E034C = 11;
            D_801DFDD8++;
            if (D_801DFDD8 >= 11) {
                D_801E0350++;
                if (D_801E0350 <= D_801E0460 - 11) {
                    D_801E034C = 0;
                    func_800DC4FC();
                } else {
                    D_801E0350 = D_801E0460 - 11;
                }
                D_801DFDD8 = 10;
            } else if (func_801D93C0() == 0) {
                D_801DFDD8--;
            }
        }
        if ((PAD.pressed & PAD_OK) && D_801E034C >= 11) {
            if (func_801D9374(func_801D93C0())) {
                func_801DF3C4(8);
                D_801E0348 = 1;
                D_801DFDEC = 0;
            } else {
                func_801DF3C4(0x18);
                D_801E0348 = 2;
                D_801DFDF4 = 0x78;
            }
            func_801D8B80(D_801E0348 + 0x30);
        }
        if (PAD.pressed & PAD_CANCEL) {
            D_801DFDC8 = 3;
            func_801DF3C4(6);
            func_801D8B80(0);
        }
        break;
    case 1:
        func_801DCEB8(func_801DDE90(D_800E6968, 0x24), D_801DFDD0, D_801DFDD4, 0x808080);
        func_801DDF5C(0x1E, D_801DFDD8 * 24 + 0x30, 0, D_8007EE0C + 4);
        func_801DDEA4(0x156, 0xC8, D_801DFE30[0], 0x86, D_8007EE0C + 5, 0, 0x808080);
        func_801DCEB8(func_801DDE90(D_800E6968, 0x9A), 0x15E, 0xD4, 0x808080);
        func_801DCEB8(func_801DDE90(D_800E6968, 0x97), 0x15E, 0xE8, 0x808080);
        func_80029684(buf, D_801DF790, D_801DFDEC);
        func_801DDB38(0x19E, 0xD6, buf, D_8007EE0C + 5);
        func_801D9088(0x16E, 0xED, func_801DB340(D_801DFDEC) / 4);
        if (PAD.pressed & PAD_OK) {
            func_801DF3C4(5);
            D_8006EBC8.money += func_801DB340(D_801DFDEC) / 4;
            while (--D_801DFDEC != -1) {
                func_800DDD44(func_801D93C0());
            }
            func_801D95D4(D_801E045C, D_801DFDCC);
            func_800DC498(0x10, 0xB);
            func_800DC624();
            D_801E034C = 0;
            D_801DFDEC = 0;
            D_801E0348 = 0;
            func_801D8B80(0x30);
        }
        if (PAD.pressed & PAD_CANCEL) {
            D_801E0348 = 0;
            func_801DF3C4(6);
        }
        if (PAD.repeat & PAD_UP) {
            D_801DFDEC += 10;
            func_801DF3C4(1);
        }
        if (PAD.repeat & PAD_DOWN) {
            D_801DFDEC -= 10;
            func_801DF3C4(1);
        }
        if (PAD.repeat & PAD_LEFT) {
            D_801DFDEC -= 1;
            func_801DF3C4(1);
        }
        if (PAD.repeat & PAD_RIGHT) {
            D_801DFDEC += 1;
            func_801DF3C4(1);
        }
        if (D_801DFDEC <= 0) {
            D_801DFDEC = 1;
        }
        if (D_801DFDEC > func_801D9374(func_801D93C0())) {
            D_801DFDEC = func_801D9374(func_801D93C0());
        }
        break;
    case 2:
        func_801DCEB8(func_801DDE90(D_800E6968, 0x25), D_801DFDD0, D_801DFDD4, 0x808080);
        D_801DFDF4 -= D_1F800010;
        if (D_801DFDF4 <= 0) {
            D_801E0348 = 0;
            func_801D8B80(0x30);
        }
        break;
    }
}

/* One frame of the smith; 1: leave. */
s32 func_801DBDE4(s32 a) {
    s32 x = 0x114;
    s32 y = 0x84;

    switch (D_801DFDC8) {
    case 0x30:
        func_801DB768();
        goto draw;
    case 0x20:
        func_801DAD08();
        goto draw;
    case 0x10:
        func_801DA640();
    draw:
        func_800DC318();
        func_801DE804(D_801DFDCC, 1, D_8007EE0C + 6, 5);
        break;
    case 1:
    case 2:
    case 3:
        func_801DDEA4(x, y, D_801DFE30[0], 0x77, D_8007EE0C + 5, 0, 0x808080);
        func_801DCEB8(func_801DDE90(D_800E6968, 0x92), x + (0xB8 - func_801DCC60(func_801DDE90(D_800E6968, 0x92))) / 2, y + 0xE, 0x808080);
        func_800DC9D0();
        switch (D_801DFDC8) {
        case 1:
            func_801DCEB8(func_801DDE90(D_800E6968, 0xE), D_801DFDD0, D_801DFDD4, 0x808080);
            break;
        case 2:
            func_801DCEB8(func_801DDE90(D_800E6968, 0xF), D_801DFDD0, D_801DFDD4, 0x808080);
            break;
        case 3:
            func_801DCEB8(func_801DDE90(D_800E6968, 0x10), D_801DFDD0, D_801DFDD4, 0x808080);
            break;
        }
        func_800DC308();
        func_801DE804(D_801DFDCC, 1, D_8007EE0C + 6, 5);
        if (PAD.repeat & PAD_UP) {
            func_801DF3C4(1);
            if (--D_801DFDCC < 0) {
                D_801DFDCC = 2;
            }
        }
        if (PAD.repeat & PAD_DOWN) {
            func_801DF3C4(1);
            if (++D_801DFDCC >= 3) {
                D_801DFDCC = 0;
            }
        }
        if (PAD.pressed & PAD_OK) {
            func_801DF3C4(8);
            func_800DC498(0x10, 0xB);
            func_800DC624();
            D_801E034C = 0;
            D_801E0348 = 0;
            D_801DFDD8 = 0;
            D_801E0350 = 0;
            D_801DFDEC = 0;
            D_801DFDC8 = D_801DFD9C * 0x10 + 0x10;
            if (D_801DFD9C == 0) {
                func_801D9520(D_801E02B0, D_801E045C, D_801DFDCC);
            } else {
                func_801D95D4(D_801E045C, D_801DFDCC);
            }
            func_801D8B80(D_801DFDC8);
            func_801DA46C();
        }
        if (PAD.pressed & PAD_CANCEL) {
            func_801DF3C4(6);
            D_801DFDC8 = 0;
            func_801D8B80(0);
        }
        break;
    case 0:
        func_801DDEA4(x, y, D_801DFE30[0], 0x77, D_8007EE0C + 5, 0, 0x808080);
        func_801DCEB8(func_801DDE90(D_800E6968, 0x92), x + (0xB8 - func_801DC714(func_801DDE90(D_800E6968, 0x92))) / 2, y + 0xE, 0x808080);
        func_800DC9D0();
        func_801DCEB8(func_801DDE90(D_800E6968, 0xD), D_801DFDD0, D_801DFDD4, 0x808080);
        func_800DC308();
        func_801DE804(D_801DFD9C, 0, D_8007EE0C + 6, 5);
        if (PAD.repeat & PAD_UP) {
            func_801DF3C4(1);
            if (--D_801DFD9C < 0) {
                D_801DFD9C = 2;
            }
        }
        if (PAD.repeat & PAD_DOWN) {
            func_801DF3C4(1);
            if (++D_801DFD9C >= 3) {
                D_801DFD9C = 0;
            }
        }
        if (PAD.pressed & PAD_OK) {
            func_801DF3C4(8);
            D_801DFDC8 = D_801DFD9C + 1;
            func_801D8B80(D_801DFDC8);
            D_801DFDCC = 0;
        }
        if (PAD.pressed & PAD_CANCEL) {
            func_801DF3C4(6);
            func_8003D504(D_801E029C);
            func_8003D504(D_801E045C);
            func_8003D504(D_801E02B8);
            func_8003D504(D_801E02B4);
            func_8003D504(D_801E02AC);
            func_8003D504(D_801E02A8);
            func_80041C0C(D_801E02A0);
            func_8003D504(D_801E02A0);
            return 1;
        }
        break;
    }
    func_801DE288(D_801DFD9C, D_8007EE0C + 6, 4);
    return 0;
}

/* Copy one of the four extra letters into the picture of a text. */
void func_801DC3CC(s32 col, u8 *dst, s32 blk) {
    s32 i, *d, *s;

    s = D_801DFE80;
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

/* Draw a letter of the BIOS font (16 x 15) into the picture of a text, with a shadow. */
void func_801DC420(s32 col, u16 *buf, u16 *src) {
    u16 *d, *s;
    s32 i, j, k;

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
            *d |= (((*src >> k) & 1) * 2) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 3; j >= 0; j--) {
            k = j + 1;
            *d |= (((*src >> k) & 1) * 2) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 15; j >= 12; j--) {
            k = j + 1;
            if (j == 15) {
                k = 0;
            }
            *d |= (((*src >> k) & 1) * 2) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 11; j >= 8; j--) {
            k = j + 1;
            *d |= (((*src >> k) & 1) * 2) << ((3 - (j & 3)) * 4);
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

/* Upload the colors of the Japanese texts and make those of the grey font. */
void func_801DC6A8(void) {
    u16 clut[0x40];
    RECT r;

    setRECT(&r, 0x310, 0xC8, 4, 1);
    clut[0] = 0;
    clut[1] = 0x5694;
    clut[2] = 0x2529;
    clut[3] = 0x5694;
    LoadImage(&r, clut);
    DrawSync(0);
    func_801DC7CC();
}

/* Width of a name. */
s32 func_801DC714(u8 *s) {
    s32 w;
    u8 c;
    FontLetter *g;

    w = 0;
    c = *s;
    if (c != 0) {
        do {
            if ((u8)(c - 0x21) < 0x9D || c == 0xDB) {
                if (c == 0xDB) {
                    g = (FontLetter *)(D_800E6908->letters[3] + (s32)D_800E6908);
                } else {
                    g = (FontLetter *)(D_800E6908->letters[*s - 0x21] + (s32)D_800E6908);
                }
                if (g->h0 != 0) {
                    w += g->x + g->w + 1;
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

/* Copy the font's colors one line down, all grey but the first two. */
void func_801DC7CC(void) {
    RECT rect;
    u16 clut, *src, *dst, *s, *d;
    s32 i, r, g, b;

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

/* Draw a letter. */
void func_801DC900(s32 x, s32 y, FontLetter *e, void *ot, s32 cy, s32 col) {
    u32 cl = e->clut;
    POLY_FT4 *p = (POLY_FT4 *)D_1F800014;

    D_1F800014 = (u8 *)(p + 1);
    setXY4(p, e->x + x, e->y + y, e->w + (e->x + x), e->y + y, e->x + x, e->h + (e->y + y), e->w + (e->x + x), e->h + (e->y + y));
    setUV4(p, e->u, e->v, e->u + e->w, e->v, e->u, e->v + e->h, e->u + e->w, e->v + e->h);
    *(s32 *)&p->r0 = col;
    p->clut = (((cl >> 6) + cy) << 6) | (cl & 0x3F);
    p->tpage = e->tpage;
    setPolyFT4(p);
    AddPrim(ot, p);
}

/* Draw a name (in the game's own letters); returns its width. */
s32 func_801DCA78(u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    FontLetter *g;
    s32 w = 0;
    s32 flag = 0;
    s32 t;

    if (col == 0x404041) {
        col = 0x808080;
        flag = 1;
    }
    *(u8 *)&col = (*(u8 *)&col * D_801DFDFC) / 128;
    c = (u8 *)&col;
    c[1] = (c[1] * D_801DFDFC) / 128;
    c[2] = (c[2] * D_801DFDFC) / 128;
    while (*s != 0) {
        if ((u8)(*s - 0x21) < 0x9D || *s == 0xDB) {
            if (*s == 0xDB) {
                g = (FontLetter *)(D_800E6908->letters[3] + (u32)D_800E6908);
            } else {
                g = (FontLetter *)(D_800E6908->letters[*s - 0x21] + (u32)D_800E6908);
            }
            if (g->h0 != 0) {
                func_801DC900(x + w, y, g, D_8007EE0C + 4, flag, col);
                t = w + 1;
                w = t + (g->x + g->w);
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

/* Width of a text. */
s32 func_801DCC60(const u8 *str) {
    const u8 *s = str;
    FontLetter *p;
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
                    p = (FontLetter *)(D_800E6908->letters[g - 1] + (u32)D_800E6908);
                    if (p->h0 != 0) {
                        t = w + 1;
                        w = t + (p->x + p->w);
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

const s32 D_801DFA8C = 0; /* aligns the next jump table */

/* Draw a text (ASCII with tabs, line breaks and some signs); returns its width. */
s32 func_801DCEB8(const u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    FontLetter *p;
    s32 w = 0;
    s32 h = 0;
    s32 g, t;

    *(u8 *)&col = (*(u8 *)&col * D_801DFDFC) / 128;
    c = (u8 *)&col;
    c[1] = (c[1] * D_801DFDFC) / 128;
    c[2] = (c[2] * D_801DFDFC) / 128;
    while (*s != 0) {
        if (*s == 0x20) {
            s++;
            w += 4;
        } else if (*s == 9) {
            s++;
            w += 0x80;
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
                    func_801DC900(x + w, y + h, p, D_8007EE0C + 4, 0, col);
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

/* Upload a Japanese text as a picture; not used, nor are the next four. */
s32 func_801DD220(u8 *s, s32 pos) {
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
            case 0x83BF:
            case 0x83C0:
            case 0x83C1:
            case 0x83C2:
                func_801DC3CC(n & 7, (u8 *)buf, code - 0x83BF);
                break;
            default:
                g = func_800225A4(code);
                func_801DC420((u8)(n & 7), buf, (u16 *)g);
                break;
            }
            n++;
            if (n == 8 || n == 16) {
                setRECT(&r, (n - 8) * 4 + (s32)((u32)x + 0x200), pos * 16, 0x20, 0x10);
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
        setRECT(&r, (i - 8) * 4 + (s32)((u32)x + 0x200), pos * 16, 0x20, 0x10);
        LoadImage(&r, buf);
        DrawSync(0);
    }
    DrawSync(0);
    return n;
}

/* Draw n letters of such a picture; not used. */
void func_801DD450(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *c;
    SPRT_16 *p;
    DR_TPAGE *m;
    s32 tu, i;
    u32 page;
    s32 w = 16;
    s32 h = 16;

    *(u8 *)&col = (*(u8 *)&col * D_801DFDFC) / 128;
    c = (u8 *)&col;
    c[1] = (c[1] * D_801DFDFC) / 128;
    c[2] = (c[2] * D_801DFDFC) / 128;
    tu = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    for (i = 0; i < n; i++) {
        p = (SPRT_16 *)D_1F800014;
        D_1F800014 = (u8 *)(p + 1);
        setlen(p, 3);
        p->code = 0x7C;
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

/* Draw n letters of the first one, number sel in another color; not used. */
void func_801DD628(s32 x, s32 y, s32 n, s32 sel) {
    SPRT_16 *p;
    DR_TPAGE *m;
    s32 i, tu, tile;
    u32 page, col;
    s32 w = 16;
    s32 h = 16;

    i = 0;
    tu = (i >> 4) << 7;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    tile = 0;
    for (; i < n; i++) {
        col = 0x808080;
        if (i == sel) {
            col = 0x4E77;
        }
        *(u8 *)&col = (*(u8 *)&col * D_801DFDFC) / 128;
        ((u8 *)&col)[1] = (((u8 *)&col)[1] * D_801DFDFC) / 128;
        ((u8 *)&col)[2] = (((u8 *)&col)[2] * D_801DFDFC) / 128;
        p = (SPRT_16 *)D_1F800014;
        D_1F800014 = (u8 *)(p + 1);
        setlen(p, 3);
        p->code = 0x7C;
        p->x0 = x + i * 16;
        p->y0 = y;
        p->u0 = tu + i * w;
        p->v0 = tu * h;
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

/* Draw one letter of it; not used. */
void func_801DD7FC(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *c;
    SPRT_16 *p;
    DR_TPAGE *m;
    s32 tu;
    u32 page;

    *(u8 *)&col = (*(u8 *)&col * D_801DFDFC) / 128;
    c = (u8 *)&col;
    c[1] = (c[1] * D_801DFDFC) / 128;
    c[2] = (c[2] * D_801DFDFC) / 128;
    tu = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    p = (SPRT_16 *)D_1F800014;
    D_1F800014 = (u8 *)(p + 1);
    setlen(p, 3);
    p->code = 0x7C;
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

/* From the game's own letters to Shift-JIS; not used. */
void func_801DD968(u8 *dst, u8 *src) {
    s32 c;

    while (*src != 0) {
        c = *src++;
        if (c >= 0x20) {
            if (c >= 0xF8) {
                c = *src++ + ((c - 0xF7) << 8);
            }
            c -= 0x20;
            *dst++ = D_801DFE24[c * 2];
            *dst = D_801DFE24[c * 2 + 1];
        } else {
            *dst++ = 0x81;
            *dst = 0x40;
        }
        dst++;
    }
    *dst = 0;
}

/* Draw digits, 12 pixels each. */
void func_801DDA04(s32 x, s32 y, u8 *s, void *ot, s32 col) {
    u8 *c;
    s32 d;

    *(u8 *)&col = (*(u8 *)&col * D_801DFDFC) / 128;
    c = (u8 *)&col;
    c[1] = (c[1] * D_801DFDFC) / 128;
    c[2] = (c[2] * D_801DFDFC) / 128;
    for (; *s != 0; s++, x += 12) {
        if (*s >= '0' && *s <= '9') {
            d = 0;
            if (*s != '0') {
                d = *s - '0';
            }
            func_8004257C((s16)x, (s16)y, D_801DFE30[0], d + 9, (s32)ot, 0, col);
        }
    }
}

/* The same in white. */
void func_801DDB38(s32 x, s32 y, u8 *s, void *ot) {
    func_801DDA04(x, y, s, ot, 0x808080);
}

/* Draw small digits, commas and colons, 8 pixels each. */
void func_801DDB60(s32 x, s32 y, u8 *s, s32 col, void *ot) {
    u8 *p;
    s32 c, glyph;

    *(u8 *)&col = (*(u8 *)&col * D_801DFDFC) / 128;
    p = (u8 *)&col;
    p[1] = (p[1] * D_801DFDFC) / 128;
    p[2] = (p[2] * D_801DFDFC) / 128;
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
                func_8004257C((s16)x, (s16)y, D_801DFE30[0], glyph + 0x15, (s32)ot, 0, col);
            }
            s++;
            c = *s;
            x += 8;
        } while (c != 0);
    }
}

/* The same in white. */
void func_801DDCC8(s32 x, s32 y, u8 *s, void *ot) {
    func_801DDB60(x, y, s, 0x808080, ot);
}

/* Draw digits with the font's letters. */
void func_801DDCF0(s32 x, s32 y, u8 *s, void *w, s32 c) {
    s32 n = 0;
    FontLetter *g;
    CVECTOR *p;
    s32 t;

    *(u8 *)&c = (*(u8 *)&c * D_801DFDFC) / 128;
    p = (CVECTOR *)&c;
    p->g = (p->g * D_801DFDFC) / 128;
    p->b = (p->b * D_801DFDFC) / 128;
    while (*s != 0) {
        if (*s >= '0' && *s <= '9') {
            g = (FontLetter *)(D_800E6908->letters[*s - 0x29] + (s32)D_800E6908);
            func_801DC900(x + n + 4, y, g, D_8007EE0C + 5, 0, c);
            t = n + 2;
            n = t + (g->x + g->w);
        } else {
            n += 9;
        }
        s++;
    }
}

/* Text b of group a in the archive, group 1: name of a character. */
u8 *func_801DDE48(s32 a, s32 b) {
    u8 *base = D_8005783C;
    u8 *t;

    if (a == 1) {
        return D_8006EBC8.names[0].b + b * 16;
    }
    t = base + ((s32 *)base)[a + 1];
    return t + ((u16 *)t)[b];
}

/* Message n. */
u8 *func_801DDE90(void *messages, s32 n) {
    return (u8 *)messages + ((u16 *)messages)[n];
}

/* Draw a window part. */
void func_801DDEA4(s32 x, s32 y, void *parts, s32 n, void *ot, s32 a5, s32 col) {
    u8 *c;

    *(u8 *)&col = (*(u8 *)&col * D_801DFDFC) / 128;
    c = (u8 *)&col;
    c[1] = (c[1] * D_801DFDFC) / 128;
    c[2] = (c[2] * D_801DFDFC) / 128;
    func_8004257C((s16)x, (s16)y, parts, n, (s32)ot, a5, col);
}

/* Draw the cursor; lit: it glows. */
void func_801DDF5C(s32 x, s32 y, s32 flag, void *ot) {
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
        setRGB0(p, D_801DFE00, D_801DFE00 - 0x80, D_801DFE00 - 0x80);
        if (D_801DFE00 > 0xF0) {
            D_801DFE02 = -1;
        } else if (D_801DFE00 < 0x90) {
            D_801DFE02 = 1;
        }
        D_801DFE00 += D_801DFE02 * 2;
    } else {
        setRGB0(p, 0x80, 0, 0);
    }
    AddPrim(ot, p);
}

static __inline__ u8 ColG(u32 c) {
    return c >> 8;
}

static __inline__ u8 ColB(u32 c) {
    return c >> 16;
}

/* Draw a large portrait (0x80 x 0xE0 pixels), in the order b, g, r; not used. */
void func_801DE058(s32 i, s32 x, s32 y, void *ot, u32 c) {
    CVECTOR *q;
    SPRT *p, *o;
    DR_TPAGE *m;
    s32 k = i;
    u8 r, g, b;

    ((CVECTOR *)&c)->r = (((CVECTOR *)&c)->r * D_801DFDFC) / 128;
    q = (CVECTOR *)&c;
    q->g = (q->g * D_801DFDFC) / 128;
    q->b = (q->b * D_801DFDFC) / 128;
    if (i >= 3) {
        k = i - 3;
        i = 1;
    }
    x += D_801E0538[i];
    y += D_801E0548[i];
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
    setRGB0(p, r, g, b);
    setRGB0(o, r, g, b);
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

/* Draw the needle. */
void func_801DE23C(s32 x, s32 y, s16 angle, void *ot) {
    func_801DF0F8(x, y, 0x1000, angle, 0, 0, D_801DFE8C, ot, 0x707070);
}

/* The column on the right: fl & 1: buy or sell with the needle on line a, fl & 4: two numbers, time and money. */
void func_801DE288(s32 a, void *pri, s32 fl) {
    Angles tb = D_801DFC94;
    u8 buf[0x10];
    u8 b1[8];
    u8 b2[8];
    u8 b3[8];
    s32 sv = D_801DFDFC;
    s32 i, y, base, cnt, col, sec, min, hr, lo, mid, hi;

    if (fl & 1) {
        if (a != D_801DFE04) {
            y = ((tb.w[a] - D_801DFE08) / 10) * D_801DFE0C + D_801DFE08;
            D_801DFE08 = y;
            if (D_801DFE0C < 10) {
                D_801DFE0C++;
            } else {
                D_801DFE0C = 0;
                D_801DFE04 = a;
            }
        } else {
            y = tb.w[a];
        }
        func_801DEF10(0x1BE, 0x16F, 0x800, pri);
        if (D_800E21F4 == 0) {
            D_801DFDFC = 0x40;
        }
        base = 0x89;
        cnt = 2;
        func_801DDEA4(0x1BE, 0x16F, D_801DFE30[0], 0x88, pri, 0, 0x808080);
        func_801DE23C(0x1BE, 0x16F, (s16)y, D_8007EE0C + 4);
        for (i = 0; i < cnt; i++) {
            col = 0x808080;
            if (i == a) {
                col = 0x4E77;
            }
            func_801DDEA4(0x1BE, 0x16F, D_801DFE30[0], base + i, pri, 0, col);
        }
        D_801DFDFC = sv;
    }
    if (fl & 4) {
        func_801DDEA4(0x1E, 0x186, D_801DFE30[0], 6, pri, 0, 0x808080);
        func_80029684(buf, D_801DFCAC, ((s16)D_8006EBC8.h30AE < 100) ? ((s16)D_8006EBC8.h30AE) : (99));
        func_801DDB38(0x2C, 0x188, buf, pri);
        func_801DDEA4(0x42, 0x188, D_801DFE30[0], 0x13, pri, 0, 0x808080);
        func_80029684(buf, D_801DFCAC, ((s16)D_8006EBC8.h30AC < 100) ? ((s16)D_8006EBC8.h30AC) : (99));
        func_801DDB38(0x4E, 0x188, buf, pri);
        sec = (u32)D_8006B488 / 60;
        min = sec / 60;
        sec = sec % 60;
        hr = min / 60;
        min = min % 60;
        func_801DDEA4(0x74, 0x17E, D_801DFE30[0], 0x24, pri, 0, 0x808080);
        func_80029684(buf, D_801DFCB0, hr, min, sec);
        func_801DDCC8(0x94, 0x17E, buf, pri);
        func_80029684(buf, D_801DFCC0, D_8006EBC8.money);
        lo = D_8006EBC8.money % 1000;
        mid = (D_8006EBC8.money / 1000) % 1000;
        hi = (D_8006EBC8.money / 1000 / 1000) % 1000;
        *(NumText *)buf = D_801DFCC4;
        if (mid == 0 && hi == 0) {
            func_80029684(b1, D_801DFCD0, lo);
        } else {
            func_80029684(b1, D_801DFCD4, lo);
        }
        if (hi == 0) {
            func_80029684(b2, D_801DFCD0, mid);
        } else {
            func_80029684(b2, D_801DFCD4, mid);
        }
        func_80029684(b3, D_801DFCD0, hi);
        buf[8] = b1[0];
        buf[9] = b1[1];
        buf[0xA] = b1[2];
        if (mid > 0 || hi > 0) {
            buf[4] = b2[0];
            buf[5] = b2[1];
            buf[6] = b2[2];
            buf[7] = ',';
            if (hi > 0) {
                buf[0] = b3[0];
                buf[1] = b3[1];
                buf[2] = b3[2];
                buf[3] = ',';
            }
        }
        func_801DDCC8(0x7C, 0x190, buf, pri);
        func_801DDEA4(0xD4, 0x190, D_801DFE30[0], 0x21, pri, 0, 0x808080);
    }
}

/* The same with the three lines of the smith; b: 0: what to do, 1: the kinds of item. */
void func_801DE804(s32 a, s32 b, void *pri, s32 fl) {
    Angles tb = D_801DFC94;
    u8 buf[0x10];
    u8 b1[8];
    u8 b2[8];
    u8 b3[8];
    s32 sv = D_801DFDFC;
    s32 i, y, col, base, cnt, hr, min, sec, lo, mid, hi, n;

    if (fl & 1) {
        if (a != D_801DFE14) {
            n = (tb.w[a] - D_801DFE18) / 10;
            y = n * D_801DFE1C + D_801DFE18;
            D_801DFE18 = y;
            if (D_801DFE1C < 10) {
                D_801DFE1C++;
            } else {
                D_801DFE1C = 0;
                D_801DFE14 = a;
            }
        } else {
            y = tb.w[a];
        }
        func_801DEF10(0x1BE, 0x16F, 0x800, pri);
        if (D_800E21F4 == 0) {
            D_801DFDFC = 0x40;
        }
        base = 0x97;
        cnt = 3;
        if (b == 0) {
            base = 0x94;
        }
        func_801DDEA4(0x1BE, 0x16F, D_801DFE30[0], 0x8B, pri, 0, 0x808080);
        func_801DE23C(0x1BE, 0x16F, (s16)y, D_8007EE0C + 4);
        for (i = 0; i < cnt; i++) {
            col = 0x808080;
            if (i == a) {
                col = 0x4E77;
            }
            func_801DDEA4(0x1BE, 0x16F, D_801DFE30[0], base + i, pri, 0, col);
        }
        D_801DFDFC = sv;
    }
    if (fl & 4) {
        func_801DDEA4(0x1E, 0x186, D_801DFE30[0], 6, pri, 0, 0x808080);
        func_80029684(buf, D_801DFCAC, ((s16)D_8006EBC8.h30AE < 100) ? ((s16)D_8006EBC8.h30AE) : (99));
        func_801DDB38(0x2C, 0x188, buf, pri);
        func_801DDEA4(0x42, 0x188, D_801DFE30[0], 0x13, pri, 0, 0x808080);
        func_80029684(buf, D_801DFCAC, ((s16)D_8006EBC8.h30AC < 100) ? ((s16)D_8006EBC8.h30AC) : (99));
        func_801DDB38(0x4E, 0x188, buf, pri);
        sec = (u32)D_8006B488 / 60;
        min = sec / 60;
        sec = sec % 60;
        hr = min / 60;
        min = min % 60;
        func_801DDEA4(0x74, 0x17E, D_801DFE30[0], 0x24, pri, 0, 0x808080);
        func_80029684(buf, D_801DFCB0, hr, min, sec);
        func_801DDCC8(0x94, 0x17E, buf, pri);
        func_80029684(buf, D_801DFCC0, D_8006EBC8.money);
        lo = D_8006EBC8.money % 1000;
        mid = (D_8006EBC8.money / 1000) % 1000;
        hi = (D_8006EBC8.money / 1000 / 1000) % 1000;
        *(NumText *)buf = D_801DFCC4;
        if (mid == 0 && hi == 0) {
            func_80029684(b1, D_801DFCD0, lo);
        } else {
            func_80029684(b1, D_801DFCD4, lo);
        }
        if (hi == 0) {
            func_80029684(b2, D_801DFCD0, mid);
        } else {
            func_80029684(b2, D_801DFCD4, mid);
        }
        func_80029684(b3, D_801DFCD0, hi);
        buf[8] = b1[0];
        buf[9] = b1[1];
        buf[0xA] = b1[2];
        if (mid > 0 || hi > 0) {
            buf[4] = b2[0];
            buf[5] = b2[1];
            buf[6] = b2[2];
            buf[7] = ',';
            if (hi > 0) {
                buf[0] = b3[0];
                buf[1] = b3[1];
                buf[2] = b3[2];
                buf[3] = ',';
            }
        }
        func_801DDCC8(0x7C, 0x190, buf, pri);
        func_801DDEA4(0xD4, 0x190, D_801DFE30[0], 0x21, pri, 0, 0x808080);
    }
}

/* Draw the background. */
void func_801DED8C(void *ot) {
    u32 col;
    s32 i, j;
    SPRT *p;
    DR_TPAGE *t;

    col = 0x808080;
    ((u8 *)&col)[0] = (((u8 *)&col)[0] * D_801DFDFC) / 128;
    ((u8 *)&col)[1] = (((u8 *)&col)[1] * D_801DFDFC) / 128;
    ((u8 *)&col)[2] = (((u8 *)&col)[2] * D_801DFDFC) / 128;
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

const Angles D_801DFC94 = { -0x3C0, -0x44C, -0x4E0 };

const u8 D_801DFCAC[] = "%2d";

const u8 D_801DFCB0[] = "%03d:%02d:%02d";

const u8 D_801DFCC0[] = "%9d";

const NumText D_801DFCC4 = { 0x20202020, 0x20202020, 0x202020 };

const u8 D_801DFCD0[] = "%3d";

const u8 D_801DFCD4[] = "%03d";

/* Draw the ornament. */
void func_801DEF10(s32 x, s32 y, s32 size, void *ot) {
    VECTOR t;
    SVECTOR rot = { 0 };
    VECTOR sc = { 0xD99, 0x1000, 0x1000 };
    CVECTOR col = { 0x80, 0x80, 0x80 };
    MATRIX m;

    t.vx = x - 0x140;
    t.vy = y - 0xF0;
    t.vz = 0x200;
    sc.vx = (sc.vx * size) >> 12;
    sc.vy = (sc.vy * size) >> 12;
    sc.vz = (sc.vz * size) >> 12;
    RotMatrix(&rot, &m);
    ScaleMatrix(&m, &sc);
    func_80026404(&m, &t);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    func_8008EF24(D_801DFE88, 2);
    func_8008EF68(D_801DFE88, 3);
    func_8008EF78(D_801DFE88, 0xFE00);
    col.r = (col.r * D_801DFDFC) / 128;
    col.g = (col.g * D_801DFDFC) / 128;
    col.b = (col.b * D_801DFDFC) / 128;
    func_8008EF4C(D_801DFE88, &col);
    func_80090E44(D_801DFE88, ot);
}

/* Draw a model at a place of the screen. */
void func_801DF0F8(s32 x, s32 y, s32 size, s32 rz, s32 narrow, s32 anim, Model *model, void *unused, u32 rgb) {
    VECTOR t;
    SVECTOR rot = { 0 };
    VECTOR sc = { 0x1000, 0x1000, 0x1000 };
    CVECTOR col = *(CVECTOR *)&rgb;
    MATRIX m;

    t.vx = x - 0x140;
    t.vy = y - 0xF0;
    t.vz = 0x200;
    if (narrow) {
        sc.vx = 0xCCC;
    }
    rot.vz = rz;
    sc.vx = (sc.vx * size) >> 12;
    sc.vy = (sc.vy * size) >> 12;
    sc.vz = (sc.vz * size) >> 12;
    RotMatrix(&rot, &m);
    ScaleMatrix(&m, &sc);
    func_80026404(&m, &t);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    if (anim) {
        func_8008EF24(model, 2);
    }
    func_8008EF68(model, anim - 1);
    func_8008EF78(model, 0xFE00);
    col.r = (col.r * D_801DFDFC) / 128;
    col.g = (col.g * D_801DFDFC) / 128;
    col.b = (col.b * D_801DFDFC) / 128;
    func_8008EF4C(model, &col);
    func_80090E44(model, D_8007EE0C + 5);
}

const s32 D_801DFpadF0F8 = 0;

/* Upload a large picture (file n + 0xD); not used. */
void func_801DF32C(s32 n) {
    void *buf;

    func_8004582C(9);
    buf = func_8003D8F4(0x7220, 0, 6);
    func_80045F14(n + 0xD, buf, 0);
    func_80044EE0(0);
    D_801DFD04 = 1;
    func_800DC7EC(buf, 0, 0x1C2, 0x2C0, 0);
    DrawSync(0);
    D_801DFD04 = 0;
    func_8003D504(buf);
}

/* Play a sound. */
void func_801DF3C4(s32 sound) {
    func_8004A18C(sound, 0x40, 0x80, 0x7F);
}

/* Play a sound with this volume; not used. */
void func_801DF3EC(s32 sound, s32 volume) {
    func_8004A18C(sound, volume, 0x80, 0x7F);
}
