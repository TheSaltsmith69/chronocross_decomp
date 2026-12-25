#include "menu.h"

/* The menu: main loops, the start screen, texts, and all pages but the memory card's. */

extern const MATRIX D_801F1B9C;   /* no rotation */
extern s32 D_801F317C;
extern s32 D_801F31C8;            /* a portrait is put aside (menuPortraitKeep) ... */
extern s32 D_801F40B0;            /* ... and which one */
extern s16 D_801F31CC, D_801F31CE;   /* red of the arrows, and its direction */
extern s16 D_801F31D0, D_801F31D2;
extern s16 D_801F31D4, D_801F31D6;
extern s32 D_801F31D8;            /* the needle of the side column: angle */
extern s32 D_801F31DC;            /* line it points to */
extern s32 D_801F31E0;            /* steps done on the way to the next line */
extern s32 D_801F31E4;            /* page */
extern s32 D_801F31E8, D_801F31EC, D_801F31F0, D_801F31F4;   /* the same for cardDrawColumn */
extern u8 D_801F3D34[];           /* Shift-JIS for each letter of the game */
extern const RECT D_801F23AC, D_801F23CC;
extern const u8 D_801F23B4[], D_801F23C0[], D_801F23C4[], D_801F23C8[], D_801F24F0[], D_801F24FC[];
extern u8 D_801F3678[][0x14], D_801F36A0[][0x14];

#define SLOT(x) __asm__("" : "=m"(x))   /* FAKE: x gets a place in the stack */

typedef struct { s32 w[8]; } Table8;
typedef struct { s32 w0, w4, w8, count, w10; s32 data[1]; } VertGroup;
extern const Table8 D_801F246C, D_801F24A0;

/* Set the menu up: screen, fonts, window parts, then the page that was asked for. */
void menuMain(s32 mode) {
    Resource *s;
    s32 i;
    DrawBuffer *d;

    D_800A1204 = 1;
    if (D_8006EBC8.h2310[0xB8]) {
        D_801F4054 = D_8006EBC8.chars[D_8006EBC8.b2DE4[0]].portrait;
        D_8006EBC8.chars[D_8006EBC8.b2DE4[0]].portrait = D_8006EBC8.h2310[0xB8];
        D_801F4056 = D_8006EBC8.chars[D_8006EBC8.b2DE4[1]].portrait;
        D_8006EBC8.chars[D_8006EBC8.b2DE4[1]].portrait = D_8006EBC8.h2310[0xB9];
        D_801F4058 = D_8006EBC8.chars[D_8006EBC8.b2DE4[2]].portrait;
        D_8006EBC8.chars[D_8006EBC8.b2DE4[2]].portrait = D_8006EBC8.h2310[0xBA];
    }
    if (mode == 3) {
        D_801F31A4 = 1;
    }
    if (mode == 0x30) {
        D_801F31A4 = 2;
    }
    if (mode == 4) {
        D_801F31A4 = 3;
    }
    D_8006B43E = 0;
    SetDefDrawEnv(&D_8007EE88[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&D_8007EE88[0].disp, 0, 0, 0x200, 0x1C0);
    d = &D_8007EE88[1];
    SetDefDrawEnv(&d->draw, 0, 0, 0x200, 0x1C0);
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
    d->draw.r0 = 0x48;
    d->draw.g0 = 0x40;
    d->draw.b0 = 0x38;
    func_8003CB78(0x9C40, 1);
    s = 0;
    while ((s = func_8004208C(s, 14, 0x6F636564))) { /* "deco" */
        D_801F4080 = func_80041F6C(s);
    }
    while ((s = func_8004208C(s, 14, 0x31636564))) { /* "dec1" */
        D_801F408C = func_80041F6C(s);
    }
    while ((s = func_8004208C(s, 14, 0x69726168))) { /* "hari" */
        D_801F4084 = func_80041F6C(s);
    }
    while ((s = func_8004208C(s, 3, 0x6E69616D))) { /* "main" */
        D_801F4000[0] = func_80041F6C(s);
    }
    while ((s = func_8004208C(s, 3, 0x65657267))) { /* "gree" */
        D_801F4000[1] = func_80041F6C(s);
    }
    while ((s = func_8004208C(s, 3, 0x74696877))) { /* "whit" */
        D_801F4000[2] = func_80041F6C(s);
    }
    while ((s = func_8004208C(s, 3, 0x6F72756B))) { /* "kuro" */
        D_801F4000[3] = func_80041F6C(s);
    }
    while ((s = func_8004208C(s, 3, 0x646572))) { /* "red" */
        D_801F4000[4] = func_80041F6C(s);
    }
    while ((s = func_8004208C(s, 3, 0x6C6C6579))) { /* "yell" */
        D_801F4000[5] = func_80041F6C(s);
    }
    while ((s = func_8004208C(s, 3, 0x65756C62))) { /* "blue" */
        D_801F4000[6] = func_80041F6C(s);
    }
    while ((s = func_8004208C(s, 3, 0x656A696E))) { /* "nije" */
        D_801F4000[8] = func_80041F6C(s);
    }
    while ((s = func_8004208C(s, 3, 0x6C6C6F72))) { /* "roll" */
        D_801F4000[7] = func_80041F6C(s);
    }
    while ((s = func_8004208C(s, 3, 0x6E6F6369))) { /* "icon" */
        D_801F4070 = func_80041F6C(s);
    }
    while ((s = func_8004208C(s, 3, 0x696A7573))) { /* "suji" */
        D_801F409C = func_80041F6C(s);
    }
    while ((s = func_8004208C(s, 3, 0x6F667375))) { /* "usfo" */
        D_800E6908 = func_80041F6C(s);
    }
    D_801F4060 = func_80041F6C(func_80041F0C(7, 0x6A696167));   /* "gaij" */
    D_801F4050 = func_80041F6C(func_80041F0C(7, 0x6C627473));   /* "stbl" */
    D_800E6968 = func_80041F6C(func_80041F0C(7, 0x7373656D));   /* "mess" */
    switch (mode) {
    case 4:
        menuSavePoint();
        break;
    case 3:
    case 0x30:
        startScreen();
        break;
    default:
        D_801F3188 = 0;
        for (i = 0; i < 3; i++) {
            if (D_8006EBC8.b2DE4[i] < 0x2C) {
                D_801F3188++;
            }
        }
        menuPortraitsLoad();
        menuLoop();
        break;
    }
    menuEmpty();
    D_800A1204 = 2;
    D_8006B43E = 1;
    if (D_801F319C == 0 && D_8006EBC8.h2310[0xB8]) {
        D_8006EBC8.chars[D_8006EBC8.b2DE4[0]].portrait = D_801F4054;
        D_8006EBC8.chars[D_8006EBC8.b2DE4[1]].portrait = D_801F4056;
        D_8006EBC8.chars[D_8006EBC8.b2DE4[2]].portrait = D_801F4058;
    }
}

/* Show the picture that is ready; run at each VSync. */
void menuShowPicture(void) {
    s32 o;

    if (D_801F3184 != 0) {
        D_801F31AC = 0;
        return;
    }
    if (DrawSync(1) != 0) {
        return;
    }
    do {
        o = GetODE();
    } while (D_801F31B0 == o);
    D_801F31B0 = o;
    PutDispEnv(&D_801F405C->disp);
    PutDrawEnv(&D_801F405C->draw);
    if (D_801F31AC != 0) {
        DrawOTag(&D_801F405C->ot[0x1FF]);
        D_801F31B8 = VSync(1);
        D_801F31AC = 0;
    } else {
        DrawOTag(D_801F405C == &D_8007EE88[0] ? &D_8007EE88[1].ot[0x1FF] : &D_8007EE88[0].ot[0x1FF]);
        D_801F31B8 = VSync(1);
    }
}

/* Call menuShowPicture at each VSync. */
void menuPictureOn(void) {
    D_801F4078[0] = (s32)menuShowPicture;
    VSync(0);
    D_801F31B0 = GetODE() == 0;
    func_8003F920(D_801F4078);
}

/* Stop calling menuShowPicture. */
void menuPictureOff(void) {
    VSync(0);
    func_8003F8C4(D_801F4078);
}

/* Measure how long a frame took. */
void menuDrawDone(void) {
    D_801F31B4 = VSync(1) - D_801F31B8;
}

/* The menu itself: runs one page after another until one returns -1. */
void menuLoop(void) {
    s32 n = 0;
    s32 unused[2]; /* FAKE: unused stack slot */
    MATRIX m = D_801F1B9C;
    RECT r;
    s32 i;
    s32 mode = 0;
    s32 k;

    if (D_80071C78 & 1) {
        D_801F4100.item = D_800641B4;
    } else {
        D_801F4100.item = 0;
    }
    menuSetLine(D_801F4100.item);
    menuLoadPalette();
    mainPageInit();
    ClearOTagR(D_8007EE88[0].ot, 0x1008);
    ClearOTagR(D_8007EE88[1].ot, 0x1008);
    D_801F405C = &D_8007EE88[0];
    DrawSync(0);
    VSync(0);
    while (1) {
        i = n & 1;
        D_801F405C = &D_8007EE88[i];
        ClearOTagR(D_801F405C->ot, 0x200);
        func_8003CC2C(i);
        D_8007EE0C = D_801F405C->ot;
        D_8007EDFC = D_801F405C->ot;
        func_800307F8(D_801F405C->ot + 2);
        func_80032FAC(&m);
        func_8003E444();
        if (D_801F3198 == 0) {
            PAD.held = 0;
            PAD.repeat = 0;
            PAD.pressed = 0;
        }
        if (D_801F3190 == 0) {
            if (mode != 6) {
                menuDrawBackground(D_8007EE0C + 0x1FF);
                menuDrawModel(0x48, 0x187, 0x1000, D_801F4080, D_8007EE0C + 9);
                menuDrawModel(0xD9, -0x10, 0xCCC, D_801F408C, D_8007EE0C + 9);
            } else {
                menuDrawBackgroundWide(D_8007EE0C + 0x1FF);
            }
            k = D_801F3238[mode](i);
            if (k == -1) {
                break;
            }
            if (D_801F3190 == 0) {
                if (k > 0) {
                    menuPortraitRestore();
                    mode = k - 1;
                    D_801F3184 = 1;
                    D_801F3218[mode]();
                    D_801F3184 = 0;
                }
            } else {
                D_801F3194 = 0x1E;
            }
        } else if (D_801F3194 == 0) {
            if (mode == 6) {
                SetDispMask(0);
                cardPageRestoreVram();
                {
                    DrawBuffer *q;

                    D_8007EE88[0].draw.clip.x = 0;
                    D_8007EE88[0].draw.clip.y = 0;
                    D_8007EE88[0].draw.clip.w = 0x200;
                    D_8007EE88[0].draw.clip.h = 0x1C0;
                    q = &D_8007EE88[1];
                    q->draw.clip.x = 0;
                    q->draw.clip.y = 0;
                    q->draw.clip.w = 0x200;
                    q->draw.clip.h = 0x1C0;
                }
                r.x = 0x280;
                r.y = 0;
                r.w = 0x40;
                r.h = 0x100;
                MoveImage2(&r, 0x200, 0);
                DrawSync(0);
                D_801F31C4 = 0;
                menuPortraitsLoad();
            } else if (mode == 2) {
                SetDispMask(0);
                itemRestoreVram();
            }
            mode = k - 1;
            D_801F3190 = 0;
            menuPortraitRestore();
            D_801F3184 = 1;
            D_801F3218[mode]();
            D_801F3184 = 0;
        } else if (D_801F3190 < 0x1C) {
            if (mode != 6) {
                {
                    DrawBuffer *q;

                    D_8007EE88[0].draw.clip.x = 0;
                    D_8007EE88[0].draw.clip.y = 0;
                    D_8007EE88[0].draw.clip.w = 0x200;
                    D_8007EE88[0].draw.clip.h = 0x1C0;
                    q = &D_8007EE88[1];
                    q->draw.clip.x = 0;
                    q->draw.clip.y = 0;
                    q->draw.clip.w = 0x200;
                    q->draw.clip.h = 0x1C0;
                }
            }
            menuDarken(0x10, D_8007EE0C);
            D_801F3194--;
        }
        if (D_801F3190 == 0 || D_801F3194 < 0x1C) {
            menuPortraitsLoaded();
        }
        func_80030680();
        if (mode != 1 || D_801F3190 != 0) {
            VSync(0);
            DrawSync(0);
            PutDispEnv(&D_801F405C->disp);
            PutDrawEnv(&D_801F405C->draw);
            DrawOTag(&D_801F405C->ot[0x1FF]);
        } else {
            D_801F31AC = mode;
            while (D_801F31AC != 0) {
            }
            VSync(1);
        }
        n++;
    }
    func_80044EE0(0);
    if (D_801F4090 != 0) {
        func_8003D504(D_801F4090);
    }
    DrawSync(0);
    ResetGraph(1);
    func_8003CCB0();
    D_800641B4 = D_801F4100.item;
}

/* Nothing; called when the menu has been left. */
void menuEmpty(void) {
}

/* Draw the picture of the start screen, 640 x 448 in ten pieces. */
void startDrawPicture(void) {
    s32 i, j;
    SPRT *p;
    DR_TPAGE *t;

    for (j = 0; j < 2; j++) {
        for (i = 0; i < 5; i++) {
            p = (SPRT *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
            if (j <= 0) {
                p->x0 = i << 7;
                p->y0 = 0;
                p->w = 0x80;
                p->h = 0x100;
                p->clut = GetClut(0x280, 0x1FE);
            } else {
                p->x0 = i << 7;
                p->y0 = 0x100;
                p->w = 0x80;
                p->h = 0xC0;
                p->clut = GetClut(0x280, 0x1FF);
            }
            setlen(p, 4);
            p->u0 = 0;
            p->v0 = 0;
            setRGB0(p, 0x80, 0x80, 0x80);
            p->code = 0x64;
            AddPrim(D_8007EE0C + 10, p);
            t = (DR_TPAGE *)D_1F800014;
            D_1F800014 = (u8 *)(t + 1);
            setlen(t, 1);
            t->code[0] = 0xE1000000 | getTPage(1, 0, (i << 6) + 0x280, j << 8);
            AddPrim(D_8007EE0C + 10, t);
        }
    }
}

/* Draw line n of the start screen's texts. */
void startDrawText(s32 x, s32 y, s32 n) {
    SPRT *p;
    DR_TPAGE *t;
    s32 hi = 0;

    if (n >= 8) {
        hi = 1;
        n -= 8;
    }
    p = (SPRT *)D_1F800014;
    D_1F800014 = (u8 *)(p + 1);
    p->w = 0x100;
    p->h = 0x20;
    p->x0 = x;
    p->y0 = y;
    p->u0 = 0;
    p->v0 = n << 5;
    p->clut = GetClut(0, 0x1F8);
    setRGB0(p, 0x80, 0x80, 0x80);
    setlen(p, 4);
    p->code = 0x64;
    AddPrim(D_8007EE0C + 9, p);
    t = (DR_TPAGE *)D_1F800014;
    D_1F800014 = (u8 *)(t + 1);
    setlen(t, 1);
    t->code[0] = 0xE1000000 | 0x200 | (getTPage(0, 0, 0x3C0, hi << 8) & 0x9FF);
    AddPrim(D_8007EE0C + 9, t);
}

/* Draw two choices; the chosen one has its own picture. */
void startDrawChoices(s32 sel, s32 group) {
    s32 i;
    s32 v;

    for (i = 0; i < 2; i++) {
        if (i == sel) {
            v = i * 2 + 1;
        } else {
            v = i * 2;
        }
        startDrawText(0, i * 0x20 + 0x10E, v + group * 4);
    }
}

/* Draw "Vibration Function", On and Off. */
void startDrawVibration(s32 sel, s32 unused) {
    startDrawText(0x13A, 0xC8, 8);
    startDrawText(0x23A, 0xC8, 9);
    startDrawChoices(sel, 1);
}

/* Upload a TIM. */
void startLoadTim(s32 *tim) {
    u8 unused[8]; /* FAKE: unused stack slot */
    u8 *p = (u8 *)(tim + 2);

    if (tim[1] & 8) {
        p += tim[2];
        LoadImage((RECT *)(tim + 3), tim + 5);
        DrawSync(0);
    }
    tim = (s32 *)p;
    LoadImage((RECT *)(tim + 1), tim + 3);
    DrawSync(0);
}

/* Load the pictures of the start screen; New Game+ and Continue+ have their own texts. */
void startLoadPictures(void) {
    void *p;

    func_8004582C(9);
    p = func_8003D8F4(func_80044924(0xB9), 0, 6);
    func_80045F14(0xB9, p, 0);
    func_80044EE0(0);
    startLoadTim(p);
    func_8003D504(p);
    p = func_8003D8F4(func_80044924(0xBA), 0, 6);
    func_80045F14(0xBA, p, 0);
    func_80044EE0(0);
    startLoadTim(p);
    func_8003D504(p);
    if (D_801F31A4 == 2) {
        p = func_8003D8F4(func_80044924(0xC4), 0, 6);
        func_80045F14(0xC4, p, 0);
    } else {
        p = func_8003D8F4(func_80044924(0xBB), 0, 6);
        func_80045F14(0xBB, p, 0);
    }
    func_80044EE0(0);
    startLoadTim(p);
    func_8003D504(p);
    DrawSync(0);
}

/* The start screen: New Game or Continue, then "Vibration Function" On or Off. The question is
 * left out if the controller is ready and has motors, which looks the wrong way round. */
void startScreen(void) {
    s32 n = 0;
    s32 mode = 0;
    s32 sel = 0;
    s32 wt = 0;
    s32 lock = 0;
    s32 unused[2]; /* FAKE: unused stack slot */
    void *cb[2]; /* set but not used */
    MATRIX m = D_801F1B9C;
    s32 del = 0;
    s32 go = 0;
    void *f;
    void *p;
    s32 i, k;
    DrawBuffer *b;

    D_800641B8 = 0;
    func_800221E0();
    func_800DC324(0);
    DrawSync(0);
    b = D_8007EE88;
    SetDefDrawEnv(&b[0].draw, 0, 0, 0x280, 0x1C0);
    SetDefDispEnv(&b[0].disp, 0, 0, 0x280, 0x1C0);
    SetDefDrawEnv(&b[1].draw, 0, 0, 0x280, 0x1C0);
    SetDefDispEnv(&b[1].disp, 0, 0, 0x280, 0x1C0);
    b[1].disp.screen.h = b[0].disp.screen.h = 0xD8;
    b[1].disp.screen.y = b[0].disp.screen.y = 0xA;
    cb[0] = menuShowPicture;
    D_801F317C = 0;
    menuLoadPalette();
    ClearOTagR(b[0].ot, 0x1008);
    ClearOTagR(b[1].ot, 0x1008);
    D_801F405C = &b[0];
    startLoadPictures();
    D_801F4100.page = 0;
    DrawSync(0);
    VSync(0);
    while (1) {
        if (n >= 3) {
            SetDispMask(1);
        }
        i = n & 1;
        D_801F405C = &D_8007EE88[i];
        ClearOTagR(D_801F405C->ot, 0x100);
        func_8003CC2C(i);
        D_8007EE0C = D_801F405C->ot;
        D_8007EDFC = D_801F405C->ot;
        func_800307F8(D_801F405C->ot + 2);
        func_80032FAC(&m);
        func_8003E444();
        if (D_801F3198 == 0) {
            PAD.held = 0;
            PAD.repeat = 0;
            PAD.pressed = 0;
        }
        if (lock != 0) {
            lock--;
        }
        if (mode == 1) {
            k = cardPage(i);
            if (k != 0) {
                if (k == -1) {
                    func_80041C0C(f);
                    func_8003D504(f);
                    break;
                }
                if (k == mode) {
                    func_80041C0C(f);
                    func_8003D504(f);
                    mode = 2;
                    wt = 4;
                    {
                        DrawBuffer *q;

                        D_8007EE88[0].draw.clip.x = 0;
                        D_8007EE88[0].draw.clip.y = 0;
                        D_8007EE88[0].draw.clip.w = 0;
                        D_8007EE88[0].draw.clip.h = 0;
                        q = &D_8007EE88[1];
                        q->draw.clip.x = 0;
                        q->draw.clip.y = 0;
                        q->draw.clip.w = 0;
                        q->draw.clip.h = 0;
                    }
                }
            }
        } else if (mode == 0) {
            if (wt != 0) {
                wt--;
            }
            if (go == 0) {
                startDrawPicture();
                if (D_801F4100.page == 0) {
                    startDrawChoices(sel, 0);
                    if ((PAD.repeat & PAD_UP) && n >= 3) {
                        sel--;
                        if (sel < 0) {
                            sel = 1;
                        }
                        menuPlaySound(1);
                        lock = 4;
                    }
                    if ((PAD.repeat & PAD_DOWN) && n >= 3) {
                        sel++;
                        if (sel >= 2) {
                            sel = 0;
                        }
                        menuPlaySound(1);
                        lock = 4;
                    }
                    if ((PAD.pressed & PAD_OK) && wt == 0 && n >= 3 && lock == 0) {
                        lock = 4;
                        menuPlaySound(8);
                        if (sel == 1) {
                            go = 1;
                            del = 3;
                        } else {
                            D_801F4100.page = 1;
                            sel = 0;
                            if (PadGetState(0) == 6 && PadInfoAct(0, -1, 1) != 0) {
                                if (D_801F31A4 == 1) {
                                    func_8001AA04(0);
                                } else {
                                    func_8001AA04(2);
                                }
                                break;
                            }
                        }
                    }
                } else {
                    startDrawVibration(sel, 0);
                    if ((PAD.repeat & PAD_UP) && n >= 3) {
                        sel--;
                        if (sel < 0) {
                            sel = 1;
                        }
                        menuPlaySound(1);
                    }
                    if ((PAD.repeat & PAD_DOWN) && n >= 3) {
                        sel++;
                        if (sel >= 2) {
                            sel = 0;
                        }
                        menuPlaySound(1);
                    }
                    if ((PAD.pressed & PAD_OK) && n >= 3 && lock == 0) {
                        menuPlaySound(8);
                        if (sel == 0) {
                            func_8002BB70(1);
                        } else {
                            func_8002BB70(0);
                        }
                        if (D_801F31A4 == 1) {
                            func_8001AA04(0);
                        } else {
                            func_8001AA04(2);
                        }
                        break;
                    }
                    if ((PAD.pressed & PAD_CANCEL) && n >= 3) {
                        menuPlaySound(6);
                        D_801F4100.page = 0;
                        sel = 0;
                    }
                }
            }
        } else if (mode == 2) {
            if (wt == 0) {
                startLoadPictures();
                mode = 0;
                wt = 2;
                D_801F4100.page = 0;
                {
                    DrawBuffer *q;

                    D_8007EE88[0].draw.clip.x = 0;
                    D_8007EE88[0].draw.clip.y = 0;
                    D_8007EE88[0].draw.clip.w = 0x280;
                    D_8007EE88[0].draw.clip.h = 0x1C0;
                    q = &D_8007EE88[1];
                    q->draw.clip.x = 0;
                    q->draw.clip.y = 0;
                    q->draw.clip.w = 0x280;
                    q->draw.clip.h = 0x1C0;
                }
            } else {
                wt--;
            }
        }
        if (go != 0) {
            if (del == 0) {
                func_8004582C(9);
                p = func_8003D8F4(func_80044924(0xC5), 0, 6);
                func_80045F14(0xC5, p, 0);
                func_80044EE0(0);
                func_80041AEC(p);
                func_80042004(p);
                func_80041C0C(p);
                func_8003D504(p);
                f = func_8003D8F4(func_80044924(0xBC), 0, 6);
                func_80045F14(0xBC, f, 0);
                func_80044EE0(0);
                func_80041AEC(f);
                func_80042004(f);
                menuLoadPalette();
                cardPageInit();
                mode = 1;
                go = 0;
            } else {
                del--;
            }
        }
        func_80030680();
        n++;
        DrawSync(0);
        VSync(0);
        PutDispEnv(&D_801F405C->disp);
        PutDrawEnv(&D_801F405C->draw);
        DrawOTag(&D_801F405C->ot[0x1FF]);
    }
    while (func_8004A33C(0x40) != 0) {
    }
    cardStop();
    func_80044EE0(0);
    DrawSync(0);
    ResetGraph(1);
    func_8003CCB0();
    DrawSync(0);
}

/* A place to save: only the memory card screen. */
void menuSavePoint(void) {
    s32 n = 0;
    s32 unused[2]; /* FAKE: unused stack slot */
    MATRIX m = D_801F1B9C;
    void *cb[2]; /* set but not used */
    s32 i;

    cb[0] = menuShowPicture;
    if (D_80071C78 & 1) {
        D_801F4100.item = D_800641B4;
    } else {
        D_801F4100.item = 0;
    }
    menuSetLine(D_801F4100.item);
    menuLoadPalette();
    SetDefDrawEnv(&D_8007EE88[0].draw, 0, 0, 0x280, 0x1C0);
    SetDefDispEnv(&D_8007EE88[0].disp, 0, 0, 0x280, 0x1C0);
    SetDefDrawEnv(&D_8007EE88[1].draw, 0, 0, 0x280, 0x1C0);
    SetDefDispEnv(&D_8007EE88[1].disp, 0, 0, 0x280, 0x1C0);
    D_8007EE88[1].disp.screen.w = D_8007EE88[0].disp.screen.w = 0x100;
    D_8007EE88[1].disp.screen.h = D_8007EE88[0].disp.screen.h = 0xD8;
    D_8007EE88[1].disp.screen.y = D_8007EE88[0].disp.screen.y = 0xA;
    D_8007EE88[1].disp.screen.x = D_8007EE88[0].disp.screen.x = 0;
    cardPageInit();
    ClearOTagR(D_8007EE88[0].ot, 0x1008);
    ClearOTagR(D_8007EE88[1].ot, 0x1008);
    D_801F405C = &D_8007EE88[0];
    DrawSync(0);
    VSync(0);
    while (1) {
        i = n & 1;
        D_801F405C = &D_8007EE88[i];
        ClearOTagR(D_801F405C->ot, 0x200);
        func_8003CC2C(i);
        D_8007EE0C = D_801F405C->ot;
        D_8007EDFC = D_801F405C->ot;
        func_800307F8(D_801F405C->ot + 2);
        func_80032FAC(&m);
        func_8003E444();
        if (D_801F3198 == 0) {
            PAD.held = 0;
            PAD.repeat = 0;
            PAD.pressed = 0;
        }
        func_800DDF50(D_8007EE88[0].draw.clip.x, D_8007EE88[0].draw.clip.y, D_801F4000[0]);
        menuDrawBackgroundWide(D_8007EE0C + 0x1FF);
        if (cardPage(i) != 0) {
            break;
        }
        func_80030680();
        n++;
        DrawSync(0);
        VSync(0);
        PutDispEnv(&D_801F405C->disp);
        PutDrawEnv(&D_801F405C->draw);
        DrawOTag(&D_801F405C->ot[0x1FF]);
    }
    func_80044EE0(0);
    DrawSync(0);
    ResetGraph(1);
    func_8003CCB0();
    D_800641B4 = D_801F4100.item;
}

/* Copies 15 rows of 8 bytes from block `blk` of the buffer at D_801F4060 (+0x40) into a 64-byte
 * stride destination, starting at column `col`. */
void menuExtraLetter(s32 col, u16 *dst, s32 blk) {
    s32 i;
    s32 *d;
    s32 *s;

    s = D_801F4060;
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
                g = func_800225A4(code);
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
void menuDrawLetter(s32 x, s32 y, FontLetter *g, void *ot, s32 cy, s32 col) {
    u32 cl = g->clut;
    POLY_FT4 *p = (POLY_FT4 *)D_1F800014;
    s32 t, h;

    D_1F800014 = (u8 *)(p + 1);
    p->x0 = g->x + x;
    p->y0 = g->y + y;
    p->x1 = g->x + x + g->w;
    p->y1 = g->y + y;
    p->x2 = g->x + x;
    p->y2 = g->y + y + g->h;
    p->x3 = g->x + x + g->w;
    p->y3 = g->y + y + g->h;
    setUVWH(p, g->u, g->v, g->w, g->h);
    *(s32 *)&p->r0 = col;
    t = D_801F31C4;
    setPolyFT4(p);
    h = ((s32)((cl & 0x3F) << 4) + t) >> 4 & 0x3F;
    p->clut = (((cl >> 6) + cy) << 6) | h;
    p->tpage = ((t + 0x200) & 0x3FF) >> 6;
    AddPrim(ot, p);
}

/* Draw a string with the variable-width font; returns its width. */
s32 menuDrawName(u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    FontLetter *g;
    s32 w = 0;
    s32 grey = 0;
    s32 t;

    if (col == 0x404041) {
        col = 0x808080;
        grey = 1;
    }
    *(u8 *)&col = *(u8 *)&col * D_801F40D4 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4 / 128;
    c[2] = c[2] * D_801F40D4 / 128;
    while (*s != 0) {
        if ((u8)(*s - 0x21) < 0x9D || *s == 0xDB) {
            if (*s == 0xDB) {
                g = (FontLetter *)(D_800E6908->letters[3] + (u32)D_800E6908);
            } else {
                g = (FontLetter *)(D_800E6908->letters[*s - 0x21] + (u32)D_800E6908);
            }
            if (g->h0 != 0) {
                menuDrawLetter(x + w, y, g, D_8007EE0C + 4, grey, col);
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

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F1B9C);

/* Pixel width of a string, stepping over the control characters. */
s32 menuTextWidth(const u8 *str) {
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

const s32 D_801F_pad59AC = 0; /* aligns the next jump table */

/* Draw a string with the menu font (tabs, line breaks and the 0x81 xx symbols included). */
s32 menuDrawText(const u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    FontLetter *p;
    s32 w = 0;
    s32 h = 0;
    s32 g, t;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4 / 128;
    c[2] = c[2] * D_801F40D4 / 128;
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
                    menuDrawLetter(x + w, y + h, p, D_8007EE0C + 4, 0, col);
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

/* Draw a row of `n` 16x16 character tiles, dimmed by the menu fade level. */
void menuDrawTiles(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *c;
    SPRT_16 *p;
    DR_TPAGE *m;
    s32 tu, i;
    u32 page;
    s32 w = 16, h = 16;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4 / 128;
    c[2] = c[2] * D_801F40D4 / 128;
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
            *dst++ = D_801F3D34[c * 2];
            *dst = D_801F3D34[c * 2 + 1];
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

    *(u8 *)&col = *(u8 *)&col * D_801F40D4 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4 / 128;
    c[2] = c[2] * D_801F40D4 / 128;
    for (; *s != 0; s++, x += 12) {
        if (*s >= '0' && *s <= '9') {
            d = 0;
            if (*s != '0') {
                d = *s - '0';
            }
            func_8004257C(x, y, D_801F4000[0], d + 9, ot, 0, col);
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

    *(u8 *)&col = *(u8 *)&col * D_801F40D4 / 128;
    p = (u8 *)&col;
    p[1] = p[1] * D_801F40D4 / 128;
    p[2] = p[2] * D_801F40D4 / 128;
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
                func_8004257C(x, y, D_801F4000[0], glyph + 0x15, ot, 0, col);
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
    FontLetter *g;
    s32 t;

    ((CVECTOR *)&col)->r = ((CVECTOR *)&col)->r * D_801F40D4 / 128;
    ((CVECTOR *)&col)->g = ((CVECTOR *)&col)->g * D_801F40D4 / 128;
    ((CVECTOR *)&col)->b = ((CVECTOR *)&col)->b * D_801F40D4 / 128;
    while (*s != 0) {
        if (*s >= '0' && *s <= '9') {
            g = (FontLetter *)(D_800E6908->letters[*s - 0x29] + (s32)D_800E6908);
            func_8004257C((s16)(x + n + 4), y, D_800E6908, *s - 0x28, D_8007EE0C + 5, 0, col);
            t = n + 2;
            n = t + (g->x + g->w);
        }
        s++;
    }
}

/* Keep the texture of a portrait (0: the second, else the first) in the unused VRAM below the
 * screen, so that texts can be put there. */
void menuPortraitKeep(s32 a) {
    RECT r;
    s32 i;
    s32 k = (a == 0) << 6;

    D_801F31C8 = 1;
    D_801F40B0 = a;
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
    if (a == 0) {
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

    if (D_801F31C8 != 0) {
        n = D_801F40B0;
        D_801F31C8 = 0;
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

/* Text b of table a: table 1 is the names in the save data, the others are in the archive. */
u8 *menuArchiveText(s32 a, s32 b) {
    u8 *base = D_8005783C;
    u8 *t;

    if (a == 1) {
        return D_8006EBC8.names[b].b;
    }
    t = base + ((s32 *)base)[a + 1];
    return t + ((u16 *)t)[b];
}

/* Message n. */
u8 *menuMessage(void *messages, s32 n) {
    return (u8 *)messages + ((u16 *)messages)[n];
}

/* Draw window part n, dimmed by the menu's fade level. */
void menuDrawPart(s32 x, s32 y, void *parts, s32 n, void *ot, s32 a5, s32 col) {
    u8 *c;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4 / 128;
    c[2] = c[2] * D_801F40D4 / 128;
    func_8004257C(x, y, parts, n, ot, a5, col);
}

/* An arrow pointing right; its red goes up and down while it is lit. */
void menuDrawCursor(s32 x, s32 y, s32 lit, void *ot) {
    POLY_F3 *p = (POLY_F3 *)D_1F800014;

    D_1F800014 = (u8 *)(p + 1);
    setPolyF3(p);
    p->x0 = x;
    p->y0 = y;
    p->x1 = x;
    p->y1 = y + 0xC;
    p->x2 = x + 0x17;
    p->y2 = y + 6;
    if (lit) {
        setRGB0(p, D_801F31CC, D_801F31CC - 0x80, D_801F31CC - 0x80);
        if (D_801F31CC > 0xF0) {
            D_801F31CE = -1;
        } else if (D_801F31CC < 0x90) {
            D_801F31CE = 1;
        }
        D_801F31CC += D_801F31CE * 2;
    } else {
        setRGB0(p, 0x80, 0, 0);
    }
    AddPrim(ot, p);
}

/* An arrow pointing left. */
void menuDrawCursorLeft(s32 x, s32 y, s32 lit, void *ot) {
    POLY_F3 *p = (POLY_F3 *)D_1F800014;

    D_1F800014 = (u8 *)(p + 1);
    setPolyF3(p);
    p->x0 = x + 0x17;
    p->x1 = x + 0x17;
    p->y0 = y;
    p->y1 = y + 0xC;
    p->x2 = x;
    p->y2 = y + 6;
    if (lit) {
        setRGB0(p, D_801F31D0, D_801F31D0 - 0x80, D_801F31D0 - 0x80);
        if (D_801F31D0 > 0xF0) {
            D_801F31D2 = -1;
        } else if (D_801F31D0 < 0x90) {
            D_801F31D2 = 1;
        }
        D_801F31D0 += D_801F31D2 * 2;
    } else {
        setRGB0(p, 0x80, 0, 0);
    }
    AddPrim(ot, p);
}

/* The same, half transparent. */
void menuDrawCursorFaint(s32 x, s32 y, s32 lit, void *ot) {
    POLY_F3 *p = (POLY_F3 *)D_1F800014;

    D_1F800014 = (u8 *)(p + 1);
    setPolyF3(p);
    p->x0 = x + 0x17;
    p->y0 = y;
    p->x1 = x + 0x17;
    p->y1 = y + 0xC;
    p->x2 = x;
    p->y2 = y + 6;
    func_80011474(p, 1);
    if (lit) {
        setRGB0(p, D_801F31D4, D_801F31D4 - 0x80, D_801F31D4 - 0x80);
        if (D_801F31D4 > 0xF0) {
            D_801F31D6 = -1;
        } else if (D_801F31D4 < 0x90) {
            D_801F31D6 = 1;
        }
        D_801F31D4 += D_801F31D6 * 2;
    } else {
        setRGB0(p, 0x80, 0, 0);
    }
    AddPrim(ot, p);
}

/* Draw a list of window parts: how many, then position and number of each. */
void menuDrawParts(u32 *p, void *ot, s32 col, s32 a3) {
    u32 n = *p++;
    u32 i;

    n &= 0xFFFF;
    for (i = 0; i < n; i++) {
        u32 v = *p++;
        s16 x = v;
        s16 y = v >> 16;

        v = *p++;
        menuDrawPart(x, y, D_801F4000[0], (s16)v, ot, a3, col);
    }
}

static __inline__ u8 ColB(u32 c) { return c >> 16; }
static __inline__ u8 ColG(u32 c) { return c >> 8; }
/* Draw the portrait of party member i, 128 x 224 on the screen. */
void menuDrawPortrait(s32 i, s32 x, s32 y, void *ot, u32 c) {
    CVECTOR *q;
    SPRT *p, *o;
    DR_TPAGE *m;
    s32 k = i;
    u8 r, g, b;

    ((CVECTOR *)&c)->r = ((CVECTOR *)&c)->r * D_801F40D4 / 128;
    q = (CVECTOR *)&c;
    q->g = q->g * D_801F40D4 / 128;
    q->b = q->b * D_801F40D4 / 128;
    if (i >= 3) {
        k = i - 3;
        i = 1;
    }
    x += D_801F40D8[i];
    y += D_801F40E8[i];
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

/* The needle, turned by angle. */
void menuDrawNeedle(s32 x, s32 y, s16 angle, void *ot) {
    menuDrawModelTurned(x, y, 0x1000, angle, 0, 0, D_801F4084, ot, 0x707070);
}

/* The box with name, HP, stats and element of party member n. type: which parts of it. */
void menuDrawMember(s32 x_, s32 y_, s32 n_, s32 type, void *ot) {
    u8 buf[16];
    s32 n = n_;
    s32 x = x_;
    s32 y = y_;
    s32 sum, i, col, hp, mhp, a, b, d, e, f, g, t;
    Character *c;

    sum = 0;
    if (type != 0x10) {
        if (D_8006EBC8.b2DE4[n] == 0 && (D_8006EBC8.chars[0].element & 0x10)) {
            menuDrawText("Lynx", x + 8, y + 8, 0x808080);
        } else {
            menuDrawName(D_8006EBC8.names[D_8006EBC8.b2DE4[n]].b, x + 8, y + 8, 0x808080);
        }
    }
    c = &D_8006EBC8.chars[D_8006EBC8.b2DE4[n]];
    if (c->hB8 < c->h16 / 8) {
        col = 0x4E77;
    } else {
        col = 0x808080;
    }
    hp = c->hB8;
    mhp = c->h16;
    a = c->b18;
    b = c->b1A;
    d = c->b1C;
    e = c->b19;
    f = c->b1B;
    g = c->b1D;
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
    func_80029684(buf, "%3d", hp);
    menuDrawDigits(x + 0x24, y + 0x1D, buf, ot, col);
    func_80029684(buf, "%3d", mhp);
    menuDrawDigitsWhite(x + 0x54, y + 0x1D, buf, ot);
    col = 0;
    if (type < 3 || type == 0x10) {
        func_80029684(buf, "%2d", a);
        menuDrawSmallDigitsWhite(x + 0x28, y + 0x2F, buf, ot);
        func_80029684(buf, "%2d", b);
        menuDrawSmallDigitsWhite(x + 0x60, y + 0x2F, buf, ot);
        func_80029684(buf, "%2d", d);
        menuDrawSmallDigitsWhite(x + 0x98, y + 0x2F, buf, ot);
        func_80029684(buf, "%2d", e);
        menuDrawSmallDigitsWhite(x + 0x28, y + 0x3F, buf, ot);
        func_80029684(buf, "%2d", f);
        menuDrawSmallDigitsWhite(x + 0x60, y + 0x3F, buf, ot);
        func_80029684(buf, "%2d", g);
        menuDrawSmallDigitsWhite(x + 0x98, y + 0x3F, buf, ot);
    }
    switch (D_8006EBC8.chars[D_8006EBC8.b2DE4[n]].element >> 1) {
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
    menuDrawPart(x + 0xA2, y + 0x1F, D_801F4000[0], 0x59, ot, 0, col);
    menuDrawSmallGrid(x + 0x83, y + 6, n, ot);
    for (i = 0; i < 3; i++) {
        if (D_8006EBC8.chars[D_8006EBC8.b2DE4[n]].h24[i] == 0xE2) {          /* Stamina Ring */
            sum += 1;
        } else if (D_8006EBC8.chars[D_8006EBC8.b2DE4[n]].h24[i] == 0xE3) {   /* Stamina Belt */
            sum += 2;
        }
    }
    switch (type) {
    case 0:
        menuDrawPart(x, y, D_801F4000[0], 7, ot, 0, 0x808080);
        if (D_8006EBC8.chars[D_8006EBC8.b2DE4[n]].wB0 & 1) {
            menuDrawPart(x, y, D_801F4000[0], 0xAF, ot, 0, 0x808080);
        }
        if (D_8006EBC8.chars[D_8006EBC8.b2DE4[n]].wB0 & 0x10) {
            menuDrawPart(x, y, D_801F4000[0], 0xB1, ot, 0, 0x808080);
        }
        if (D_8006EBC8.chars[D_8006EBC8.b2DE4[n]].wB0 & 0x20) {
            menuDrawPart(x, y, D_801F4000[0], 0xB0, ot, 0, 0x808080);
        }
        if (D_8006EBC8.chars[D_8006EBC8.b2DE4[n]].wB0 & 8) {
            menuDrawPart(x, y, D_801F4000[0], 0xAE, ot, 0, 0x808080);
        }
        break;
    case 1:
    case 0x10:
        menuDrawPart(x, y, D_801F4000[0], 0x34, ot, 0, 0x808080);
        func_80029684(buf, "%2d", D_8006EBC8.chars[D_8006EBC8.b2DE4[n]].staminaRecovery + sum);
        menuDrawSmallDigitsWhite(x + 0x96, y + 0x4F, buf, ot);
        if (D_8006EBC8.chars[D_8006EBC8.b2DE4[n]].wB0 & 1) {
            menuDrawPart(x + 0x10, y + 0x66, D_801F4000[0], 0x5B, ot, 0, 0x808080);
            menuDrawPart(x + 0x10, y + 0x66, D_801F4000[0], 0x5A, ot, 0, 0x3F1A);
        }
        if (D_8006EBC8.chars[D_8006EBC8.b2DE4[n]].wB0 & 0x10) {
            menuDrawPart(x + 0x38, y + 0x66, D_801F4000[0], 0x5C, ot, 0, 0x808080);
            menuDrawPart(x + 0x38, y + 0x66, D_801F4000[0], 0x5A, ot, 0, 0x4880);
        }
        if (D_8006EBC8.chars[D_8006EBC8.b2DE4[n]].wB0 & 0x20) {
            menuDrawPart(x + 0x60, y + 0x66, D_801F4000[0], 0x5D, ot, 0, 0x808080);
            menuDrawPart(x + 0x60, y + 0x66, D_801F4000[0], 0x5A, ot, 0, 0x905800);
        }
        if (D_8006EBC8.chars[D_8006EBC8.b2DE4[n]].wB0 & 8) {
            menuDrawPart(x + 0x88, y + 0x66, D_801F4000[0], 0x5E, ot, 0, 0x808080);
            menuDrawPart(x + 0x88, y + 0x66, D_801F4000[0], 0x5A, ot, 0, 0x76);
        }
        break;
    case 2:
        menuDrawPart(x, y, D_801F4000[0], 0x2F, ot, 0, 0x808080);
        menuDrawPart(x, y, D_801F4000[0], 0x30, ot, 0, 0x808080);
        func_80029684(buf, "%2d", D_8006EBC8.chars[D_8006EBC8.b2DE4[n]].staminaRecovery + sum);
        menuDrawSmallDigitsWhite(x + 0x96, y + 0x4F, buf, ot);
        break;
    case 3:
        menuDrawPart(x, y, D_801F4000[0], 0x6E, ot, 0, 0x808080);
        break;
    }
}

/* The line of the side column the needle points to. */
void menuSetLine(s32 arg0) {
    D_801F31DC = arg0;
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
        if (page != D_801F31E4) {
            D_801F31D8 = tbl[page][0];
        }
        if (n != D_801F31DC) {
            v = (tbl[page][n] - D_801F31D8) / 10 * D_801F31E0 + D_801F31D8;
            D_801F31D8 = v;
            if (D_801F31E0 < 10) {
                D_801F31E0++;
            } else {
                D_801F31E0 = 0;
                D_801F31DC = n;
            }
        } else {
            D_801F31D8 = v = tbl[page][n];
        }
        menuDrawNeedle(0x1BE, 0x16F, v, D_8007EE0C + 4);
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
        menuDrawPart(0x1BE, 0x16F, D_801F4000[0], a, ot, 0, 0x808080);
        menuDrawModel(0x1BE, 0x16F, 0x800, D_801F4080, ot);
        for (i = 0; i < cnt; i++) {
            c = 0x808080;
            if (i == n) {
                c = 0x4E77;
            }
            menuDrawPart(0x1BE, 0x16F, D_801F4000[0], base + i, ot, 0, c);
        }
        D_801F31E4 = page;
    }
    if (fl & 2) {
        if (page == 0) {
            menuDrawPart(0x1EA, 0x23, D_801F4000[0], n + 0x29, ot, 0, 0x808080);
        } else {
            menuDrawPart(0x1EA, 0x23, D_801F4000[0], 0x2A, ot, 0, 0x808080);
        }
    }
    if (fl & 4) {
        menuDrawPart(0x1E, 0x186, D_801F4000[0], 6, ot, 0, 0x808080);
        func_80029684(buf, "%2d", (s16)D_8006EBC8.h30AE < 100 ? (s16)D_8006EBC8.h30AE : 99);
        menuDrawDigitsWhite(0x2C, 0x188, buf, ot);
        menuDrawPart(0x42, 0x188, D_801F4000[0], 0x13, ot, 0, 0x808080);
        func_80029684(buf, "%2d", (s16)D_8006EBC8.h30AC < 100 ? (s16)D_8006EBC8.h30AC : 99);
        menuDrawDigitsWhite(0x4E, 0x188, buf, ot);
        s = (u32)D_8006B488 / 60;
        m = s / 60;
        s = s % 60;
        h = m / 60;
        m = m % 60;
        menuDrawPart(0x74, 0x17E, D_801F4000[0], 0x24, ot, 0, 0x808080);
        func_80029684(buf, "%03d:%02d:%02d", h, m, s);
        menuDrawSmallDigitsWhite(0x94, 0x17E, buf, ot);
        func_80029684(buf, "%9d", D_8006EBC8.money);
        lo = D_8006EBC8.money % 1000;
        mid = D_8006EBC8.money / 1000 % 1000;
        hi = D_8006EBC8.money / 1000 / 1000 % 1000;
        __builtin_strcpy(buf, "           ");
        if (mid == 0 && hi == 0) {
            func_80029684(b1, "%3d", lo);
        } else {
            func_80029684(b1, "%03d", lo);
        }
        if (hi == 0) {
            func_80029684(b2, "%3d", mid);
        } else {
            func_80029684(b2, "%03d", mid);
        }
        func_80029684(b3, "%3d", hi);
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
        menuDrawPart(0xD4, 0x190, D_801F4000[0], 0x21, ot, 0, 0x808080);
    }
}

/* The side column of the memory card screen, with the needle; its first line is grey where
 * saving is not allowed. */
void cardDrawColumn(s32 sel, void *ot, s32 fl, s32 kind) {
    s32 a[][6] = {{-640, -930, -1104, 0, 0, 0}}; /* only for kind 0 */
    s32 sv = D_801F40D4;
    s32 bx = 0x40;
    s32 x, t, m, n, i;
    u32 col;

    if (kind != D_801F31F4) {
        D_801F31EC = a[kind][0];
    }
    if (fl & 1) {
        if (sel != D_801F31E8) {
            x = (a[kind][sel] - D_801F31EC) / 10 * D_801F31F0 + D_801F31EC;
            D_801F31EC = x;
            if (D_801F31F0 < 10) {
                D_801F31F0++;
            } else {
                D_801F31F0 = 0;
                D_801F31E8 = sel;
            }
        } else {
            x = a[kind][sel];
        }
        menuDrawModelTurned(bx + 0x1B4, 0x89, 0x800, 0, 0, 4, D_801F4080, ot, 0x808080);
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
        if (D_800E21F4 == 0) {
            D_801F40D4 = 0x40;
        }
        menuDrawPart(bx + 0x1B4, 0x89, D_801F4000[0], t, ot, 0, 0x808080);
        menuDrawNeedle(bx + 0x1B4, 0x89, (s16)x, D_8007EE0C + 4);
        for (i = 0; i < n; i++) {
            col = 0x808080;
            if (i == sel) {
                col = 0x4E77;
            }
            if (i == 0 && D_800E21F8 != 0) {
                col = 0x404040;
            }
            menuDrawPart(bx + 0x1B4, 0x86, D_801F4000[0], m + i, ot, 0, col);
        }
        D_801F40D4 = sv;
    }
    D_801F31F4 = kind;
}

/* A small picture of the element grid of party member n: a dot for each slot with an element. */
void menuDrawSmallGrid(s32 x, s32 y, s32 n, void *ot) {
    u32 col = 0x808080;
    s32 k = 0;
    s32 i, j;
    u16 *slots, *elements;
    DR_TPAGE *t;

    ((u8 *)&col)[0] = ((u8 *)&col)[0] * D_801F40D4 / 128;
    ((u8 *)&col)[1] = ((u8 *)&col)[1] * D_801F40D4 / 128;
    ((u8 *)&col)[2] = ((u8 *)&col)[2] * D_801F40D4 / 128;
    elements = D_8006EBC8.chars[D_8006EBC8.b2DE4[n]].h40;
    slots = D_8006EBC8.chars[D_8006EBC8.b2DE4[n]].h30;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((slots[i] >> j) & 1) {
                if (!(elements[k] & 0x4000)) {
                    SPRT *p = (SPRT *)D_1F800014;

                    D_1F800014 = (u8 *)(p + 1);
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
    t = (DR_TPAGE *)D_1F800014;
    D_1F800014 = (u8 *)(t + 1);
    setlen(t, 1);
    t->code[0] = 0xE100020D;
    AddPrim(ot, t);
}

/* Put the boxes and portraits of the party back in their places. */
void menuClearOffsets(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        D_801F40B8[i] = 0;
        D_801F40C8[i] = 0;
        D_801F40D8[i] = 0;
        D_801F40E8[i] = 0;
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
    *(u8 *)&col = *(u8 *)&col * D_801F40D4 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4 / 128;
    c[2] = c[2] * D_801F40D4 / 128;
    for (y = 0; y < 7; y++) {
        for (x = 0; x < 8; x++) {
            p = (SPRT *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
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
    m = (DR_TPAGE *)D_1F800014;
    D_1F800014 = (u8 *)(m + 1);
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
    ((u8 *)&col)[0] = ((u8 *)&col)[0] * D_801F40D4 / 128;
    ((u8 *)&col)[1] = ((u8 *)&col)[1] * D_801F40D4 / 128;
    ((u8 *)&col)[2] = ((u8 *)&col)[2] * D_801F40D4 / 128;
    for (j = 0; j < 7; j++) {
        for (i = 0; i < 8; i++) {
            p = (POLY_FT4 *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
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
            func_80011574(p);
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
    func_80026404(&m, &t);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    modelSetFlags(model, 2);
    modelSetBlend(model, 3);
    modelSetDepth(model, 0xFE00);
    col.r = col.r * D_801F40D4 / 128;
    col.g = col.g * D_801F40D4 / 128;
    col.b = col.b * D_801F40D4 / 128;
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
    func_80026404(&m, &t);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    if (anim) {
        modelSetFlags(model, 2);
    }
    modelSetBlend(model, anim - 1);
    modelSetDepth(model, 0xFE00);
    col.r = col.r * D_801F40D4 / 128;
    col.g = col.g * D_801F40D4 / 128;
    col.b = col.b * D_801F40D4 / 128;
    modelSetColor(model, &col);
    modelDraw(model, D_8007EE0C + 5);
}

/* Darken the whole screen by c. */
void menuDarken(s32 c, u32 *ot) {
    POLY_F4 *p = (POLY_F4 *)D_1F800014;
    DR_TPAGE *d;

    D_1F800014 = (u8 *)(p + 1);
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
    setRGB0(p, c, c, c);
    func_80011474(p, 1);
    AddPrim(ot, p);
    d = (DR_TPAGE *)D_1F800014;
    D_1F800014 = (u8 *)(d + 1);
    setlen(d, 1);
    d->code[0] = 0xE1000240;
    AddPrim(ot, d);
}

/* The character slot `i` stands for: its link field when that names a real slot (< 50),
 * otherwise `i` itself. */
s32 menuCharacterOf(s32 i) {
    s32 link;

    link = D_8006EBC8.chars[i].portrait;
    if (link >= 0x32) {
        link = i;
    }
    return link;
}

/* The same, but 50 counts as a portrait too. */
s32 menuPortraitOf(s32 i) {
    s32 v = D_8006EBC8.chars[i].portrait;

    if (v >= 0x33) {
        v = i;
    }
    return v;
}

/* Start loading the portraits of the party. */
void menuPortraitsLoad(void) {
    func_8004582C(9);
    D_801F4090 = func_8003D8F4(0x7220, 0, 6);
    if (menuCharacterOf(D_8006EBC8.b2DE4[0]) != 0 || D_801F3180 != 0) {
        func_80045F14(menuCharacterOf(D_8006EBC8.b2DE4[0]) + 0xD, D_801F4090, 0);
    }
    D_801F31A0 = 0;
}

/* Go on loading the portraits; returns 1 when all are there. */
s32 menuPortraitsLoaded(void) {
    if (D_801F31A0 < D_801F3188) {
        if (func_80044DD4() == 0) {
            if (menuCharacterOf(D_8006EBC8.b2DE4[D_801F31A0]) != 0 || D_801F3180 != 0) {
                func_800DC7EC(D_801F4090, 0, D_801F31A0 + 0x1C0, D_801F31A0 * 64 + 0x240, 0);
            }
            D_801F31A0++;
            if (D_801F31A0 < D_801F3188) {
                if (menuCharacterOf(D_8006EBC8.b2DE4[D_801F31A0]) != 0 || D_801F3180 != 0) {
                    func_80045F14(menuCharacterOf(D_8006EBC8.b2DE4[D_801F31A0]) + 0xD, D_801F4090, 0);
                }
            } else {
                func_8003D504(D_801F4090);
                D_801F4090 = 0;
                D_801F3180 = 1;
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

    p = (LINE_F4 *)D_1F800014;
    D_1F800014 = (u8 *)(p + 1);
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
    q = (LINE_F2 *)D_1F800014;
    D_1F800014 = (u8 *)(q + 1);
    func_800116B4(q);
    q->x0 = x + 4;
    q->y0 = y;
    q->x1 = x + 4;
    q->y1 = y + 0x18;
    setRGB0(q, 0x80, 0x80, 0x80);
    AddPrim(ot, q);
    p = (LINE_F4 *)D_1F800014;
    D_1F800014 = (u8 *)(p + 1);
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
    q = (LINE_F2 *)D_1F800014;
    D_1F800014 = (u8 *)(q + 1);
    func_800116B4(q);
    q->x0 = x + 5;
    q->y0 = y + 1;
    q->x1 = x + 5;
    q->y1 = y + 0x17;
    setRGB0(q, 0x80, 0x80, 0x80);
    AddPrim(ot, q);
}

/* Play a sound. */
void menuPlaySound(s32 arg0) {
    func_8004A18C(arg0, 0x40, 0x80, 0x7F);
}

/* Play a sound with this volume. */
void menuPlaySoundVolume(s32 arg0, s32 arg1) {
    func_8004A18C(arg0, arg1, 0x80, 0x7F);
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
    p = (POLY_FT4 *)D_1F800014;
    D_1F800014 += sizeof(POLY_FT4);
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

/* Set up the menu's state and its two frame buffers. */
void mainPageInit(void) {
    s32 unused[14]; /* FAKE: unused stack slot */

    menuFirstMemberBack(1);
    menuClearOffsets();
    D_801F4100.page = D_801F4100.firstPage;
    if (D_801F4100.firstPage == 3) {
        D_801F4100.item = 6;
    }
    D_801F4100.wC = 5;
    D_801F4100.firstPage = 0;
    D_801F40D4 = 0x80;
    SetDefDrawEnv(&D_8007EE88[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&D_8007EE88[0].disp, 0, 0, 0x200, 0x1C0);
    SetDefDrawEnv(&D_8007EE88[1].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv(&D_8007EE88[1].disp, 0, 0, 0x200, 0x1C0);
    D_8007EE88[0].disp.screen.w = 0x100;
    D_8007EE88[1].disp.screen.w = 0x100;
    D_8007EE88[0].disp.screen.h = 0xD8;
    D_8007EE88[1].disp.screen.h = 0xD8;
    D_8007EE88[0].disp.screen.y = 0xA;
    D_8007EE88[1].disp.screen.y = 0xA;
    D_8007EE88[0].disp.screen.x = 0;
    D_8007EE88[1].disp.screen.x = 0;
    D_801F40FC = 0;
    D_801F4100.frames = 3;
    D_801F40FE = 0;
    ResetGraph(1);
    func_8003CCB0();
    func_8003CB78(0x6D60, 1);
    ClearOTagR(D_8007EE88[0].ot, 0x1008);
    ClearOTagR(D_8007EE88[1].ot, 0x1008);
}

/* Load the portrait of the first party member again. */
void menuLoadFirstPortrait(s32 a0) {
    void *h;
    u8 unused[0x18]; /* FAKE: unused stack slot */

    if (D_801F3258 != -1 && a0 != 0) {
        func_8004582C(9);
        h = func_8003D8F4(0x7220, 0, 6);
        func_80045F14(menuCharacterOf(D_8006EBC8.b2DE4[0]) + 0xD, h, 0);
        func_80044EE0(0);
        func_800DC7EC(h, 0, 0x1C0, 0x240, 0);
        func_8003D504(h);
    }
}

/* Who was the first party member before (D_801F3258), -1: nothing to put back. */
s32 menuFirstMember(void) {
    return D_801F3258;
}

/* Put the first party member back (D_801F3258) and, if load is set, the portrait too. */
void menuFirstMemberBack(s32 load) {
    void *h;

    if (D_801F3258 != -1) {
        D_8006EBC8.b2DE4[0] = D_801F3258;
        D_801F3258 = -1;
        if (load != 0) {
            func_8004582C(9);
            h = func_8003D8F4(0x7220, 0, 6);
            func_80045F14(menuCharacterOf(D_8006EBC8.b2DE4[0]) + 0xD, h, 0);
            func_80044EE0(0);
            func_800DC7EC(h, 0, 0x1C0, 0x240, 0);
            func_8003D504(h);
        }
    }
}

/* Open the list of all characters. */
void mainPageOpenCharacters(void) {
    func_800DC498(5, 0x11);
    func_800DC624();
    D_801F4100.w20 = 0;
}

static const u8 str_801D9700[] = "Lynx";

static const u8 fmt_801D9700[] = "%3d";

/* The list of all characters: names and HP, 17 lines at a time. */
void mainPageDrawCharacters(s32 a, s32 b) {
    u8 buf[0x10];
    s32 i, z, y;

    menuDrawPart(a, b, D_801F4000[0], 0x8D, D_8007EE0C + 5, 0, 0x808080);
    menuDrawPart((D_801F3268 >> 16) + 0xF0, b + 0xAA, D_801F4000[7], 1, D_8007EE0C + 4, 0, 0x808080);
    if (D_801F3268 > 0x40000) {
        D_801F3268 = 0;
    } else {
        D_801F3268 += 0x3000;
    }
    if (D_801F3260 + 17 < 0x2C) {
        func_800DDE50(a + 0xE5, b + 0x142, 0, 1, D_801F4000[7]);
    }
    if (D_801F3260 > 0) {
        func_800DDE50(a + 0xE5, b + 0x12, 1, 0, D_801F4000[7]);
    }
    for (i = 0; i < 17; i++) {
        if (func_800DCA30(i + D_801F3260) != 0) {
            if (i + D_801F3260 == 0 && (D_8006EBC8.chars[0].element & 0x10)) {
                s32 y = i * 20 + 8;

                menuDrawText(str_801D9700, a + 0x10, b + y, 0x808080);
            } else {
                s32 y = i * 20 + 8;

                menuDrawName((u8 *)&D_8006EBC8.names[i + D_801F3260], a + 0x10, b + y, 0x808080);
            }
            z = i * 20 + 10;
            menuDrawPart(a + 0x74, b + z, D_801F4000[0], 0x8E, D_8007EE0C + 5, 0, 0x808080);
            func_80029684(buf, fmt_801D9700, D_8006EBC8.chars[i + D_801F3260].hB8);
            menuDrawDigitsWhite(a + 0x90, b + z, buf, D_8007EE0C);
            func_80029684(buf, fmt_801D9700, D_8006EBC8.chars[i + D_801F3260].h16);
            menuDrawDigitsWhite(a + 0xC0, b + z, buf, D_8007EE0C);
        }
    }
    if (D_801F4100.w20 < 17) {
        func_800DC63C();
        func_800DC63C();
        if (func_800DC684(buf) == 0) {
            D_801F4100.w20 = 17;
        } else {
            D_801F4100.w20 = D_801F4100.w20 + 1;
        }
    }
}

/* Main menu page: slide animations, drawing, pad input and picking a sub page.
 * -1: leave, 0: stay, otherwise the page to go to. */
s32 mainPage(void) {
    s32 xa = -0xF6;
    s32 xb = 4;
    s32 dir[2] = { 1, -1 };
    s32 i, k, x, xm, ym, c, t, o;

    x = 0xFA;
    xm = 8;
    ym = 0x20;
    if (D_801F4100.frames == 1 && D_801F325C == 4) {
        D_801F4100.page = 4;
        mainPageOpenCharacters();
        {
            DrawBuffer *q;

            setRECT(&D_8007EE88[0].draw.clip, 0, 0, 0xFA, 0x1C0);
            q = &D_8007EE88[1];
            setRECT(&q->draw.clip, 0, 0, 0xFA, 0x1C0);
        }
    }
    if (D_801F4100.frames == 0) {
        SetDispMask(1);
    } else {
        D_801F4100.frames--;
    }
    switch (D_801F4100.page) {
    case 0x10:
    case 0x12:
        if (D_801F4100.w1C != 0) {
            k = 0;
            for (i = 0; i < D_801F3188; i++) {
                D_801F40B8[i] = ((30 - D_801F4100.w1C) * 256) / 30;
                if (i != D_801F4100.w0) {
                    {
                        s32 *p = &dir[k];
                        s32 a = (30 - D_801F4100.w1C) * 480;
                        s32 b = *p;

                        D_801F40E8[i] = (b * a) / 30;
                    }
                    k++;
                }
            }
            D_801F40D8[D_801F4100.w0] = (-(D_801F4100.w0 * 72) * (30 - D_801F4100.w1C)) / 30;
            t = D_801F4100.w1C - 1;
            if (t < 0) {
                t = 0;
            }
            D_801F40D4 = (t * 128) / 30;
            D_801F4100.w1C--;
            D_801F3198 = 0;
        } else {
            D_801F3198 = 1;
            return D_801F4100.item + 2;
        }
        break;
    case 0x11:
    case 0x13:
    case 0x14:
        if (D_801F4100.w1C != 0) {
            for (i = 0; i < D_801F3188; i++) {
                D_801F40B8[i] = ((30 - D_801F4100.w1C) * 256) / 30;
            }
            t = D_801F4100.w1C - 1;
            if (t < 0) {
                t = 0;
            }
            D_801F40D4 = (t * 128) / 30;
            D_801F4100.w1C--;
            D_801F3198 = 0;
        } else {
            D_801F3198 = 1;
            return D_801F4100.item + 2;
        }
        break;
    case 0x20:
        if (D_801F4100.w1C != 0) {
            xa = ((20 - D_801F4100.w1C) * 250) / 20 - 0xFA;
            D_801F4100.w1C--;
            D_801F3198 = 0;
        } else {
            D_801F3198 = 1;
            D_801F4100.page = 4;
            mainPageOpenCharacters();
        }
        break;
    case 0x21:
        if (D_801F4100.w1C != 0) {
            xb = -((20 - D_801F4100.w1C) * 250) / 20;
            D_801F4100.w1C--;
            D_801F3198 = 0;
        } else {
            D_801F3198 = 1;
            D_801F4100.page = D_801F40F8;
            menuClearOffsets();
            {
                DrawBuffer *q;

                setRECT(&D_8007EE88[0].draw.clip, 0, 0, 0x200, 0x1C0);
                q = &D_8007EE88[1];
                setRECT(&q->draw.clip, 0, 0, 0x200, 0x1C0);
            }
        }
        break;
    }
    if (D_801F4100.page != 4) {
        s32 y0 = 0x2A;

        for (i = 0; i < D_801F3188; i++) {
            menuDrawMember(x + i * 16 + D_801F40B8[i], i * 0x54 + y0 + D_801F40C8[i], i, 0, D_8007EE0C + 5);
        }
    }
    switch (D_801F4100.page) {
    case 0:
    case 0x14:
        for (i = 0; i < D_801F3188; i++) {
            if (i < D_801F31A0) {
                menuDrawPortrait(i, i * 72 + 16, 0, D_8007EE0C + 0xA, 0x404040);
            }
        }
        menuDrawColumn(D_801F4100.item, D_8007EE0C + 5, 7, 0);
        break;
    case 1:
        menuDrawPart(8 - (D_801F326C >> 16), 0xE0, D_801F4000[7], 3, D_8007EE0C + 4, 0, 0x808080);
        if (D_801F326C > 0x40000) {
            D_801F326C = 0;
        } else {
            D_801F326C += 0x3000;
        }
    case 0x10:
        for (i = 0; i < D_801F3188; i++) {
            s32 col = 0x404040;

            if (i == D_801F4100.w0 && D_801F325C != 4) {
                col = 0x808080;
            }
            if (i < D_801F31A0) {
                menuDrawPortrait(i, i * 72 + 16, 0, D_8007EE0C + 0xA, col);
            }
        }
        menuDrawColumn(D_801F4100.item, D_8007EE0C + 5, 7, 0);
        break;
    case 2:
    case 0x11:
        for (i = 0; i < D_801F3188; i++) {
            if (i < D_801F31A0) {
                menuDrawPortrait(i, i * 72 + 16, 0, D_8007EE0C + 0xA, 0x404040);
            }
        }
        menuDrawColumn(D_801F4100.w4, D_8007EE0C + 5, 7, 1);
        break;
    case 3:
        menuDrawPart(8 - (D_801F3270 >> 16), 0xE0, D_801F4000[7], 3, D_8007EE0C + 4, 0, 0x808080);
        if (D_801F3270 > 0x40000) {
            D_801F3270 = 0;
        } else {
            D_801F3270 += 0x3000;
        }
    case 0x12:
        for (i = 0; i < D_801F3188; i++) {
            s32 col = 0x404040;

            if (i == D_801F4100.w0 && D_801F325C != 4) {
                col = 0x808080;
            }
            if (i < D_801F31A0) {
                menuDrawPortrait(i, i * 72 + 16, 0, D_8007EE0C + 0xA, col);
            }
        }
        menuDrawColumn(D_801F4100.w4, D_8007EE0C + 5, 7, 1);
        break;
    case 0x13:
        for (i = 0; i < D_801F3188; i++) {
            if (i < D_801F31A0) {
                menuDrawPortrait(i, i * 72 + 16, 0, D_8007EE0C + 0xA, 0x404040);
            }
        }
        menuDrawColumn(D_801F4100.item, D_8007EE0C + 5, 7, 0);
        break;
    case 0x20:
        for (i = 0; i < D_801F3188; i++) {
            if (i < D_801F31A0) {
                menuDrawPortrait(i, i * 72 + 16, 0, D_8007EE0C + 0xA, 0x404040);
            }
        }
        menuDrawPart(xa, ym, D_801F4000[0], 0x8D, D_8007EE0C + 5, 0, 0x808080);
        break;
    case 0x21:
        for (i = 0; i < D_801F3188; i++) {
            if (i < D_801F31A0) {
                menuDrawPortrait(i, i * 72 + 16, 0, D_8007EE0C + 0xA, 0x404040);
            }
        }
        menuDrawPart(xb, ym, D_801F4000[0], 0x8D, D_8007EE0C + 5, 0, 0x808080);
        break;
    case 4:
        for (i = 0; i < D_801F3188; i++) {
            if (i < D_801F31A0) {
                menuDrawPortrait(i, i * 72 + 16, 0, D_8007EE0C + 0xA, 0x404040);
            }
        }
        mainPageDrawCharacters(xm, ym);
        if (D_801F4100.item != 0) {
            if (D_801F40FC == 0) {
                menuDrawPart(xm + 8, ym + 0x162, D_801F4000[0], func_80022238(0, 0) + 0x7C, D_8007EE0C + 5, 0, 0x808080);
                menuDrawText(menuMessage(D_800E6968, 0x81), xm + 0x20, ym + 0x164, 0x808080);
                menuDrawCursor(xm - 8, ym + D_801F3264 * 20 + 0xA, 1, D_8007EE0C + 4);
                menuDrawPart(xm + 8, ym + 0x17A, D_801F4000[0], func_80022238(0, 3) + 0x7C, D_8007EE0C + 5, 0, 0x808080);
                if (D_801F4100.item == 2) {
                    menuDrawText(menuMessage(D_800E6968, 0x83), xm + 0x20, ym + 0x17C, 0x808080);
                } else {
                    menuDrawText(menuMessage(D_800E6968, 0x82), xm + 0x20, ym + 0x17C, 0x808080);
                }
            } else {
                menuDrawCursor(xm - 8, ym + D_801F3264 * 20 + 0xA, 0, D_8007EE0C + 4);
                o = D_801F40FE * 80 + 0x30;
                menuDrawCursor(xm + o, ym + 0x17C, 1, D_8007EE0C + 4);
                menuDrawText("Alright to proceed?", xm + 0x10, ym + 0x164, 0x808080);
                menuDrawText("Yes", xm + 0x50, ym + 0x17C, 0x808080);
                menuDrawText("No", xm + 0xA0, ym + 0x17C, 0x808080);
            }
        } else {
            menuDrawCursor(xm - 8, ym + D_801F3264 * 20 + 0xA, 1, D_8007EE0C + 4);
            menuDrawPart(xm + 8, ym + 0x162, D_801F4000[0], func_80022238(0, 0) + 0x7C, D_8007EE0C + 5, 0, 0x808080);
            menuDrawText(menuMessage(D_800E6968, 0x81), xm + 0x20, ym + 0x164, 0x808080);
        }
        break;
    }
    if ((PAD.pressed & PAD_CANCEL) && D_801F31A0 > D_801F3188 - 1 && D_801F4100.w1C == 0 && D_801F4100.frames == 0) {
        menuPlaySound(6);
        if (D_801F4100.page == 4) {
            if (D_801F40FC == 0) {
                D_801F325C = 0;
                D_801F4100.page = 0x21;
                D_801F4100.w1C = 0x14;
                D_801F4100.w0 = 0;
            }
        } else if (D_801F4100.page == 1 || D_801F4100.page == 2) {
            D_801F4100.page = 0;
            D_801F4100.wC = 5;
            menuSetLine(D_801F4100.item);
        } else if (D_801F4100.page == 3) {
            D_801F4100.page = 2;
            D_801F4100.item = 1;
            D_801F4100.wC = 2;
        } else {
            return -1;
        }
    }
    switch (D_801F4100.page) {
    case 0:
        if (D_801F4100.frames == 0 && !(PAD.held & PAD_OK)) {
            if (PAD.repeat & PAD_UP) {
                D_801F4100.item--;
                menuPlaySound(1);
            }
            if (PAD.repeat & PAD_DOWN) {
                D_801F4100.item++;
                menuPlaySound(1);
            }
            if (D_801F4100.item < 0) {
                D_801F4100.item = D_801F4100.wC;
            } else if (D_801F4100.item > D_801F4100.wC) {
                D_801F4100.item = 0;
            }
        }
        break;
    case 1:
    case 3:
        if (PAD.repeat & PAD_LEFT) {
            D_801F4100.w0--;
            menuPlaySound(1);
        }
        if (PAD.repeat & PAD_RIGHT) {
            D_801F4100.w0++;
            menuPlaySound(1);
        }
        if (D_801F4100.w0 < 0) {
            if (D_801F4100.frames == 0) {
                D_801F40F8 = D_801F4100.page;
                D_801F4100.page = 0x20;
                D_801F4100.w1C = 0x14;
                {
                    DrawBuffer *q;

                    setRECT(&D_8007EE88[0].draw.clip, 0, 0, 0xFA, 0x1C0);
                    q = &D_8007EE88[1];
                    setRECT(&q->draw.clip, 0, 0, 0xFA, 0x1C0);
                }
            } else {
                D_801F4100.w0 = 0;
            }
        }
        if (D_801F4100.w0 > D_801F3188 - 1) {
            D_801F4100.w0 = 0;
        }
        break;
    case 2:
        if (PAD.repeat & PAD_UP) {
            D_801F4100.w4--;
            menuPlaySound(1);
        }
        if (PAD.repeat & PAD_DOWN) {
            D_801F4100.w4++;
            menuPlaySound(1);
        }
        if (D_801F4100.w4 < 0) {
            D_801F4100.w4 = 1;
        } else if (D_801F4100.w4 >= 2) {
            D_801F4100.w4 = 0;
        }
        break;
    case 4:
        if ((PAD.pressed & 0x10) && D_801F4100.w20 >= 0x11 && func_800DCA30(D_801F3260 + D_801F3264) != 0 && D_801F4100.item != 0) {
            menuPlaySound(1);
            D_801F40FC = 1;
        }
        if (D_801F40FC != 0) {
            if (PAD.repeat & (PAD_LEFT | PAD_RIGHT)) {
                D_801F40FE = (D_801F40FE + 1) & 1;
                menuPlaySound(1);
            }
        } else {
            if ((PAD.repeat & PAD_UP) && D_801F4100.w20 >= 0x11) {
                D_801F3264--;
                menuPlaySound(1);
            }
            if ((PAD.repeat & PAD_DOWN) && D_801F4100.w20 >= 0x11) {
                D_801F3264++;
                menuPlaySound(1);
            }
            if (D_801F3264 < 0) {
                D_801F3260--;
                if (D_801F3260 < 0) {
                    D_801F3260 = 0;
                } else {
                    D_801F4100.w20 = 0;
                    func_800DC5B0();
                }
                D_801F3264 = 0;
            }
            if (D_801F3264 >= 0x11) {
                D_801F3260++;
                if (D_801F3260 >= 0x1C) {
                    D_801F3260 = 0x1B;
                } else {
                    D_801F4100.w20 = 0;
                    func_800DC4FC();
                }
                D_801F3264 = 0x10;
            }
            if (PAD.repeat & PAD_RIGHT) {
                menuPlaySound(1);
                if (D_801F4100.page == 4) {
                    D_801F325C = 0;
                    D_801F4100.page = 0x21;
                    D_801F4100.w1C = 0x14;
                    D_801F4100.w0 = 0;
                }
            }
        }
        break;
    }
    if ((PAD.pressed & PAD_OK) && D_801F31A0 > D_801F3188 - 1 && D_801F4100.frames == 0) {
        D_801F325C = D_801F4100.page;
        menuPlaySound(8);
        switch (D_801F4100.page) {
        case 0:
            switch (D_801F4100.item) {
            case 0:
            case 2:
                D_801F4100.page = 1;
                break;
            case 1:
                D_801F4100.page = 2;
                break;
            case 3:
            case 4:
                D_801F4100.page = 0x14;
                D_801F4100.w1C = 0x1E;
                break;
            case 5:
                D_801F4100.page = 0x13;
                D_801F4100.w1C = 0x1E;
                break;
            }
            break;
        case 1:
            D_801F4100.page = 0x10;
            D_801F4100.w1C = 0x1E;
            D_801F4100.w14 = D_801F4100.w0;
            D_801F31F8[D_801F4100.item + 1]();
            break;
        case 2:
            D_801F4100.w18 = D_801F4100.w4;
            if (D_801F4100.w4 != 0) {
                D_801F4100.item = 6;
                D_801F4100.page = 3;
            } else {
                D_801F4100.page = 0x11;
                D_801F4100.w1C = 0x1E;
                D_801F31F8[D_801F4100.item + 1]();
            }
            break;
        case 3:
            D_801F4100.item = 6;
            D_801F4100.page = 0x12;
            D_801F4100.w1C = 0x1E;
            D_801F4100.w14 = D_801F4100.w0;
            D_801F31F8[D_801F4100.item + 1]();
            break;
        case 4:
            if (func_800DCA30(D_801F3260 + D_801F3264) != 0) {
                c = D_801F3260 + D_801F3264;
                if (D_801F40FC != 0) {
                    if (D_801F40FE != 0) {
                        menuPlaySound(1);
                    } else if (D_801F4100.item == 2) {
                        menuPlaySound(0x48);
                        func_800DDDA8(D_8006EBC8.chars[c].h24[0]);
                        func_800DDDA8(D_8006EBC8.chars[c].h24[1]);
                        func_800DDDA8(D_8006EBC8.chars[c].h24[2]);
                        D_8006EBC8.chars[c].h24[0] = 0;
                        D_8006EBC8.chars[c].h24[1] = 0;
                        D_8006EBC8.chars[c].h24[2] = 0;
                    } else {
                        menuPlaySound(0x17);
                        elemTakeAll(c);
                    }
                    D_801F40FC = 0;
                } else {
                    D_801F4100.w0 = 0;
                    D_801F4100.w14 = 0;
                    D_801F3190 = 1;
                    D_801F3258 = D_8006EBC8.b2DE4[0];
                    D_8006EBC8.b2DE4[0] = D_801F3260 + D_801F3264;
                    D_801F31F8[D_801F4100.item + 1]();
                    return D_801F4100.item + 2;
                }
            } else {
                menuPlaySound(0x18);
            }
            break;
        }
    }
    return 0;
}

/* Draw a character's shadow and that of the weapons. */
void shadowOfCharacter(Actor *arg0, u32 *arg1) {
    SVECTOR *sp10;
    u32 *temp_s0;

    ((void (*)(void))actorBoneMatrices)(); /* its argument is missing */
    actorWorldMatrices(arg0);
    sp10 = D_800A123C;
    actorTransformVerts(arg0, &sp10);
    SetRotMatrix(D_800A1274);
    temp_s0 = arg1 + 0x64;
    SetTransMatrix(D_800A1274);
    actorDrawMeshes(arg0, arg1);
    shadowFlatten(arg0, (s16 *)D_800A123C);
    shadowDrawActor(arg0, temp_s0);
    actorDrawWeapons(arg0, arg1);
    shadowOfWeapon(arg0, 0, temp_s0);
    shadowOfWeapon(arg0, 1, temp_s0);
}

/* Flatten the vertices onto the ground, along the light. */
void shadowFlatten(Actor *o, s16 *p) {
    s32 nw0;
    VertGroup *e;
    SVECTOR r;
    MATRIX m;
    VECTOR v;
    s32 unused[4]; /* FAKE: unused stack slot */
    s32 n, c, k, a, *q, *g;

    v = D_801F3274;
    v.vy = 0x1000 / D_801F3274.vy;
    r.vx = 0;
    r.vy = 0;
    r.vz = 0;
    RotMatrix(&r, &m);
    q = o->model->meshes;
    n = *q++;
    while (n--) {
        e = (VertGroup *)*q++;
        nw0 = e->count;
        g = e->data;
        while (nw0--) {
            k = *g++;
            k &= 0xFFFF;
            do {
                a = p[1] * v.vy;
                p[0] += (a * v.vx) >> 12;
                p[2] += (a * v.vz) >> 12;
                p[1] = 0;
                p += 4;
            } while (--k);
        }
        do { /* FAKE: these loops only steer register allocation */
            do {
                c = *g;
                do {
                    do {
                        do {
                            do {
                                g += 2;
                            } while (0);
                        } while (0);
                    } while (0);
                } while (0);
            } while (0);
        } while (0);
        while (c--) {
            do {
                do {
                    do {
                        do {
                            k = *g;
                        } while (0);
                    } while (0);
                } while (0);
            } while (0);
            do {
                do {
                    do {
                        do {
                            g += 3;
                        } while (0);
                    } while (0);
                } while (0);
            } while (0);
            do {
                a = p[1] * v.vy;
                p[0] += (a * v.vx) >> 12;
                p[2] += (a * v.vz) >> 12;
                p[1] = 0;
                p += 4;
            } while (--k);
        }
    }
}

/* Go through the actor's lists of faces. */
void shadowDrawActor(Actor *a, u32 *b) {
    PrimList *p;
    s32 *h = a->model->meshes;
    s32 i, j, n, m;

    D_801F3284 = 0;
    n = *h;
    for (i = 0; i < n; i++) {
        actorMeshPrims(a, i, &p);
        m = *(s32 *)p;
        p = (PrimList *)((s32 *)p + 1);
        for (j = 0; j < m; j++) {
            switch ((s16)p->type) {
            case 0x24:
                shadowActorTriangles((u8 *)D_800A123C, p->count, p->data, b);
                break;
            case 0x2C:
                shadowActorQuads((u8 *)D_800A123C, p->count, p->data, b);
                break;
            }
            p++;
        }
    }
}

/* Shadow of an actor's triangles. */
void shadowActorTriangles(u8 *v, s16 n, ActorFT3 *f, void *ot) {
    s32 unused[6]; /* FAKE: unused stack slot */
    u8 buf[0x100];
    s32 otz, flg, x;
    POLY_F3 *p = (POLY_F3 *)D_1F800014;
    s32 i;
    s32 k = 0;
    s32 w, t;
    s16 a, b, c;

    SetRotMatrix(D_800A1274);
    SetTransMatrix(D_800A1274);
    for (i = n; i != 0; i--, f++) {
        w = f->v01;
        a = (s16)w >> 1;
        b = w >> 17;
        c = f->v2;
        if (a < 0) {
            gte_ldv0(buf + ((k + a) & 0xF8));
        } else {
            gte_ldv0(v + a);
        }
        if (b < 0) {
            t = b + 0x8;
            gte_ldv1(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv1(v + b);
        }
        if (c < 0) {
            t = c + 0x10;
            gte_ldv2(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv2(v + c);
        }
        gte_rtpt();
        gte_stv012c(buf + (k & 0xF8));
        k += 0x20;
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0)
            continue;
        gte_stflg(&flg);
        if (flg < 0)
            continue;
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= D_800A1204;
        SLOT(x);
        gte_stsxy3(&p->x0, &p->x1, &p->x2);
        *(u32 *)&p->r0 = 0x20202020;
        {
            u32 *q = (u32 *)((otz << 2) + (u32)ot);

            *(u32 *)p = (*q & 0xFFFFFF) | 0x4000000;
            *q = (u32)p & 0xFFFFFF;
        }
        p++;
    }
    D_1F800014 = (u8 *)p;
}

/* Shadow of an actor's quads. */
void shadowActorQuads(u8 *v, s16 n, ActorFT4 *f, void *ot) {
    s32 unused[8]; /* FAKE: unused stack slot */
    DVECTOR sxy[3];
    u8 buf[0x100];
    s32 otz, flg, x;
    POLY_F4 *p = (POLY_F4 *)D_1F800014;
    s32 i;
    s32 k = 0;
    s32 w, t;
    u32 w2;
    s16 a, b, c, d;

    SetRotMatrix(D_800A1274);
    SetTransMatrix(D_800A1274);
    for (i = n; i != 0; i--, f++) {
        w = f->v01;
        w2 = f->v23;
        c = w2;
        a = (s16)w >> 1;
        b = w >> 17;
        if (a < 0) {
            gte_ldv0(buf + ((k + a) & 0xF8));
        } else {
            gte_ldv0(v + a);
        }
        if (b < 0) {
            t = b + 0x8;
            gte_ldv1(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv1(v + b);
        }
        if (c < 0) {
            t = c + 0x10;
            gte_ldv2(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv2(v + c);
        }
        gte_rtpt();
        gte_stv012c(buf + (k & 0xF8));
        d = w2 >> 16;
        gte_nclip();
        gte_stopz(&otz);
        gte_stsxy3c(sxy);
        if (d < 0) {
            t = d + 0x18;
            gte_ldv0(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv0(v + d);
        }
        gte_rtps();
        gte_stv0(buf + ((k + 0x18) & 0xF8));
        k += 0x20;
        gte_nclip();
        if (otz <= 0) {
            gte_stopz(&otz);
            if (otz > 0)
                continue;
        }
        gte_stflg(&flg);
        if (flg < 0)
            continue;
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= D_800A1204;
        SLOT(x);
        *(u32 *)&p->x0 = *(u32 *)&sxy[0];
        *(u32 *)&p->x1 = *(u32 *)&sxy[1];
        *(u32 *)&p->x2 = *(u32 *)&sxy[2];
        gte_stsxy(&p->x3);
        *(u32 *)&p->r0 = 0x28202020;
        {
            u32 *q = (u32 *)((otz << 2) + (u32)ot);

            *(u32 *)p = (*q & 0xFFFFFF) | 0x5000000;
            *q = (u32)p & 0xFFFFFF;
        }
        p++;
    }
    D_1F800014 = (u8 *)p;
}

/* The shadow of held model n: flatten its vertices, then draw. */
void shadowOfWeapon(Actor *o, s32 n, u32 *f) {
    MATRIX m, k;
    VECTOR v = D_801F3274;
    VECTOR r;
    SVECTOR *a;
    MATRIX *b;
    s32 g, i;
    SVECTOR *s, *d, *sv;
    HeldItem *e;
    Model *q;
    s32 t, p, q2;

    v.vy = 0x1000 / D_801F3274.vy;
    q = o->held[n].model;
    if (q != 0) {
        e = &o->held[n];
        d = D_800A123C;
        i = q->nverts;
        sv = s = q->verts;
        RotMatrixZYX_gte(&e->rot, &m);
        actorGetPoint(o, e->bone, (s32 *)&a, &b);
        m.t[0] = a->vx + (e->x >> 12);
        m.t[1] = a->vy + (e->y >> 12);
        m.t[2] = a->vz + (e->z >> 12);
        CompMatrix(b, &m, &k);
        SetRotMatrix(&k);
        SetTransMatrix(&k);
        while (--i != -1) {
            RotTrans(s, &r, &g);
            t = r.vy * v.vy;
            p = (t * v.vx) >> 12;
            d->vx = p + r.vx;
            q2 = (t * v.vz) >> 12;
            d->vz = r.vz + q2;
            d->vy = 0;
            s++;
            d++;
        }
        q->verts = D_800A123C;
        SetRotMatrix(D_8007ED6C);
        SetTransMatrix(D_8007ED6C);
        shadowDrawModel(q, f);
        q->verts = sv;
    }
}

/* Go through a model's lists of faces. */
void shadowDrawModel(Model *a, u32 *b) {
    PrimList *s;
    s32 n, t;
    s32 unused[2]; /* FAKE: unused stack slot */

    if (a->flags == 0) {
        s = (PrimList *)a->prims;
        t = (s32)a->verts;
        D_801F4288 = (s16)a->h26;
        n = *(s32 *)s;
        s = (PrimList *)((s32 *)s + 1);
        while (n != 0) {
            switch (s->type) {
            case 0x34:
                shadowModelTriangles((SVECTOR *)t, s->count, s->data, b);
                break;
            case 0x3C:
                shadowModelQuads((SVECTOR *)t, s->count, s->data, b);
                break;
            }
            s++;
            n--;
        }
    }
}

/* Shadow of a model's triangles. */
void shadowModelTriangles(SVECTOR *v, u16 n, ModelGT3 *f, void *ot) {
    SVECTOR a[3];
    s32 unused[0xC]; /* FAKE: unused stack slot */
    s32 flg, otz, x, i;
    POLY_F3 *p;
    s16 d = D_801F4288;

    if (D_1F800014 + n * 0x20 > D_1F80000C)
        return;
    p = (POLY_F3 *)D_1F800014;
    for (i = n; i != 0; i--, f++) {
        a[0] = v[f->i0];
        a[1] = v[f->i1];
        a[2] = v[f->i2];
        gte_ldv3(&a[0], &a[1], &a[2]);
        gte_rtpt();
        gte_stflg(&flg);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0)
            continue;
        if (flg < 0)
            continue;
        gte_stsxy3_f3(p);
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= D_800A1204;
        SLOT(x);
        setPolyF3(p);
        setRGB0(p, 0x20, 0x20, 0x20);
        AddPrim(&((s32 *)ot)[otz] + d, p);
        p++;
    }
    D_1F800014 = (u8 *)p;
}

/* Shadow of a model's quads. */
void shadowModelQuads(SVECTOR *v, u16 n, ModelGT4 *f, void *ot) {
    SVECTOR a[4];
    s32 unused[0xC]; /* FAKE: unused stack slot */
    s32 flg, otz, x, i;
    POLY_F4 *p;
    s16 d = D_801F4288;

    if (D_1F800014 + n * 0x24 > D_1F80000C)
        return;
    p = (POLY_F4 *)D_1F800014;
    for (i = n; i != 0; i--, f++) {
        a[0] = v[f->i[0]];
        a[1] = v[f->i[1]];
        a[2] = v[f->i[2]];
        a[3] = v[f->i[3]];
        gte_ldv3(&a[0], &a[1], &a[2]);
        gte_rtpt();
        gte_stflg(&flg);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0)
            continue;
        if (flg < 0)
            continue;
        gte_stsxy3_f3(p);
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= D_800A1204;
        SLOT(x);
        gte_ldv0(&a[3]);
        gte_rtps();
        gte_stsxy(&p->x3);
        setPolyF4(p);
        setRGB0(p, 0x20, 0x20, 0x20);
        AddPrim(&((s32 *)ot)[otz] + d, p);
        p++;
    }
    D_1F800014 = (u8 *)p;
}

/* The character of this page, for func_80030904. */
BattleChar *statusCharacter(void) {
    return &D_801F42C8;
}

/* Status page: start to load the equipment table and the character's model. */
void statusBeginLoad(void) {
    s32 a, b;

    menuLoadFirstPortrait(0);
    func_8004582C(9);
    a = menuPortraitOf(D_8006EBC8.b2DE4[D_801F4100.w14]);
    b = func_80044924(8);
    func_8003DB78("WAA DATA");
    D_801F4100.equipment = func_8003D8F4(b, 1, 6);
    D_801F42BC = 0x12C00;
    func_8003DB78("MODEL PACK");
    D_801F4290 = func_8003D8F4(D_801F42BC, 0, 6);
    D_801F4308[0].file = 8;
    D_801F4308[0].dst = D_801F4100.equipment;
    D_801F4308[1].file = a + 0x40;
    D_801F4308[1].dst = D_801F4290;
    D_801F4308[2].dst = 0;
    func_80046698(D_801F4308, 0);
}

/* Remove the effects of the four states ("d01", "d02", "kaze", "yake"). */
void statusRemoveEffects(void) {
    func_8003B610(func_80041F0C(0xA, 0x313064)); /* "d01" */
    func_8003B610(func_80041F0C(0xA, 0x323064)); /* "d02" */
    func_8003B610(func_80041F0C(0xA, 0x657A616B)); /* "kaze" */
    func_8003B610(func_80041F0C(0xA, 0x656B6179)); /* "yake" */
}

/* Status page: set up the model with its weapons, the light, and the text about the character. */
void statusPageInit(void) {
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 sa, sb, sc, txt;
    u8 *clut, *end;
    s32 mdl, tim, sx, kind, nn, n, m, size, i;
    u8 *anim;
    void *p;
    u8 *s;

    func_80044EE0(0);
    ResetGraph(1);
    func_8003CCB0();
    nn = menuCharacterOf(D_8006EBC8.b2DE4[D_801F4100.w14]);
    func_8004582C(9);
    kind = D_801F4100.equipment[D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h20].kind & 0xF;
    func_8003D504(D_801F4100.equipment);
    txt = D_801F4290[1];
    clut = (u8 *)D_801F4290[2];
    end = (u8 *)D_801F4290[3];
    mdl = D_801F4290[4];
    tim = D_801F4290[5];
    txt += (s32)D_801F4290;
    clut += (s32)D_801F4290;
    end += (s32)D_801F4290;
    mdl += (s32)D_801F4290;
    tim += (s32)D_801F4290;
    func_8003332C((void *)(D_801F4290[6] + (s32)D_801F4290), 1, 0x240, 0, 1, 0, 0x1C3);
    D_801F328C = strtoul(end, &D_801F4100.end, 0);
    {
        RECT r = { 0x240, 0, 0x40, 0x100 };

        MoveImage2(&r, 0x280, 0);
        func_800DC7EC((void *)tim, 0, 0x1C4, 0x2C0, 0);
        setRECT(&r, 0x2E0, 0, 0x10, 0x20);
        MoveImage2(&r, clut[0] + 0x280, clut[1]);
        setRECT(&r, 0x2F0, 0, 0x10, 0x20);
        MoveImage2(&r, clut[2] + 0x280, clut[3]);
    }
    func_8003D370(D_801F4290, 0xA000);
    func_8003B13C(0x700, 0);
    size = func_80044924(0xC1);
    func_8003DB78("ELEM RESOURCE");
    D_801F42C0 = func_8003D8F4(size, 0, 6);
    func_80045F14(0xC1, D_801F42C0, 0);
    func_80044EE0(0);
    func_80041AEC(D_801F42C0);
    func_80042004(D_801F42C0);
    func_80041FD4(D_801F42C0);
    func_8004582C(0xE);
    m = nn * 3 + 4;
    size = func_80044924(m);
    func_8003DB78("WEP PACK");
    D_801F42B8 = func_8003D8F4(size, 1, 6);
    func_80045F14(m, D_801F42B8, 0);
    func_80044EE0(0);
    sx = D_801F42B8[kind * 2 + 1];
    anim = (u8 *)D_801F42B8[kind * 2 + 2];
    sx += (s32)D_801F42B8;
    anim += (s32)D_801F42B8;
    func_800DC7EC((void *)sx, 0x300, 0xFF, 0x2C0, 0);
    if ((kind + 1) * 2 >= D_801F42B8[0]) {
        n = size - D_801F42B8[kind * 2 + 2];
    } else {
        n = D_801F42B8[kind * 2 + 3] - D_801F42B8[kind * 2 + 2];
    }
    func_8003DB78("WEP KMD DATA");
    p = func_8003D8F4(0x1400, 0, 6);
    memcpy(p, anim, n);
    func_8003D504(D_801F42B8);
    D_801F42B8 = p;
    anim = p;
    actorFileToPointers((void *)mdl);
    D_801F4298 = actorCreate((void *)mdl, 0);
    actorSetTexture(D_801F4298, 1, 0, 0x240, 0);
    actorSetClut(D_801F4298, 0, 0x1C3);
    actorSetMotionSpeed(D_801F4298, 0x40);
    actorMoveUvDown(D_801F4298);
    actorClearFlags(D_801F4298, ACTOR_SHADOW);
    if (kind == 5) {
        actorSetFlags(D_801F4298, ACTOR_COLOR_LIGHTS);
    }
    if ((D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].wB0 & 0x39) || D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].hB8 < D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h16 / 8) {
        actorStartMotion(D_801F4298, 3, 0);
    } else {
        actorStartMotion(D_801F4298, 0, 0);
    }
    actorUpdateMotion(D_801F4298);
    actorBoneMatrices(D_801F4298);
    actorWorldMatrices(D_801F4298);
    actorSetWeapon(D_801F4298, anim, 0);
    if (menuPortraitOf(D_8006EBC8.b2DE4[D_801F4100.w14]) == 0x32) {
        actorSetWeapon(D_801F4298, anim, 1);
    }
    actorMakeWeapons(D_801F4298, 0);
    D_801F4298->held[0].model->flags = 0;
    modelMoveTexture(D_801F4298->held[0].model, 0x140, -0x100);
    modelSetClut(D_801F4298->held[0].model, 0x300, 0xFF);
    if (D_8006EBC8.b2DE4[D_801F4100.w14] == 0x19 || D_8006EBC8.b2DE4[D_801F4100.w14] == 0x16 || D_8006EBC8.b2DE4[D_801F4100.w14] == 0xB || D_8006EBC8.b2DE4[D_801F4100.w14] == 0x25) {
        D_801F4298->held[0].model->flags = MODEL_HIDDEN;
    }
    D_800A1210.vx = 1000;
    D_800A1210.vy = -700;
    D_800A1210.vz = 300;
    VectorNormalSS(&D_800A1210, &D_800A1210);
    s = strtok((u8 *)txt, "\n");
    D_801F329C = 0;
    for (; s != 0; s = strtok(0, "\n")) {
        if (end < s) {
            break;
        }
        D_801F4328[D_801F329C] = s;
        D_801F329C++;
        if (D_801F329C >= 7) {
            break;
        }
    }
    D_800A1258 = 0;
    menuClearOffsets();
    D_801F40D4 = 0x80;
    D_801F3290 = 1;
    D_801F42A0 = 0;
    D_801F42A4 = 0;
    D_801F3288 = 2000;
    D_801F42B0 = 0;
    D_801F42B4 = 1;
    D_801F4298->scale.vx = 0xCCC;
    D_801F42A8.vx = 0;
    D_801F42A8.vy = 0;
    D_801F42A8.vz = 0;
    D_801F4100.frames = 0;
    D_801F4100.delay = 0;
    func_80020478();
    func_80029D70(1);
    D_801F42F8 = D_8006B1FC;
    func_8003F884(&D_801F42C8, 0x30);
    D_801F42C8.actor = D_801F4298;
    D_801F42C8.w14 &= ~0x80;
    func_80030904((BattleCharFunc)statusCharacter);
    if (!(D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].wB0 & 1)) {
        func_8003B610(func_80041F0C(0xA, 0x313064)); /* "d01" */
        func_8003B610(func_80041F0C(0xA, 0x323064)); /* "d02" */
    }
    if (!(D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].wB0 & 0x20)) {
        func_8003B610(func_80041F0C(0xA, 0x657A616B)); /* "kaze" */
    }
    if (!(D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].wB0 & 8)) {
        func_8003B610(func_80041F0C(0xA, 0x656B6179)); /* "yake" */
    }
    actorCountFaces(D_801F4298, &sa);
    modelCountFaces(D_801F4298->held[0].model, &sb);
    modelCountFaces(D_801F4298->held[0].model, &sc);
    func_8003CB78(0x9C40, 1);
    ClearOTagR(D_8007EE88[0].ot, 0x1008);
    ClearOTagR(D_8007EE88[1].ot, 0x1008);
    D_801F3294 = 1;
    D_801F3298 = 0;
    if (D_801F3288 < D_801F328C) {
        D_801F3288 = D_801F328C;
    }
    if (D_801F3288 > 0x960) {
        D_801F3288 = 0x960;
    }
    if (D_8006EBC8.b2DE4[D_801F4100.w14] == 0x29) {
        actorSetMeshFlags(D_801F4298, 3, 1);
        for (i = 0; i < 3; i++) {
            if (D_8006EBC8.chars[0x29].h24[i] == 0xC1) {
                actorClearMeshFlags(D_801F4298, 3, 1);
            }
        }
    }
    menuPictureOn();
}

/* Draw the status page of one character. */
void statusDraw(void) {
    s32 x = 0x2A;
    s32 xs[2] = { x, 0xFD };
    s32 ys[6] = { 0x2A, 0xB4, 0xE4, 0x114, 0x12C, 0x144 };
    SVECTOR r;
    MATRIX m1, m2;
    s32 i, y, dy, *p;

    menuDrawMember(0x2A, 0x2A, D_801F4100.w14, 1, D_8007EE0C + 5);
    if (menuFirstMember() == -1) {
        menuDrawPart(0xE1, 0x172, D_801F4000[0], func_80022238(0, 4) + 0x7C, D_8007EE0C + 5, 0, 0x808080);
        menuDrawPart(0x1C9, 0x172, D_801F4000[0], func_80022238(0, 5) + 0x7C, D_8007EE0C + 5, 0, 0x808080);
    }
    if (D_801F42B4) {
        menuDrawPart(0x2A, 0xB4, D_801F4000[0], 0x3F, D_8007EE0C + 5, 0, 0x808080);
        for (i = 0, y = 0xB4, p = (s32 *)D_801F4328; i < 7; p++, y += 0x18, i++) {
            menuDrawText((u8 *)*p, x + 0xC, y + 0x10, 0x808080);
        }
    } else {
        menuDrawPart(xs[0], ys[1], D_801F4000[0], 0x31, D_8007EE0C + 5, 0, 0x808080);
        menuDrawPart(xs[0], ys[2], D_801F4000[0], 0x32, D_8007EE0C + 5, 0, 0x808080);
        menuDrawPart(xs[0], ys[3], D_801F4000[0], 0x6F, D_8007EE0C + 5, 0, 0x808080);
        menuDrawName(menuArchiveText(0, D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h20), xs[0] + 0x28, ys[1] + 0x10, 0x808080);
        menuDrawName(menuArchiveText(0, D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h22), xs[0] + 0x28, ys[2] + 0x10, 0x808080);
        for (i = 0; i < 3; i++) {
            dy = i * 24 + 0x10;
            menuDrawName(menuArchiveText(0, D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h24[i]), xs[0] + 0x28, ys[3] + dy, 0x808080);
        }
    }
    if (D_801F3290 == 0) {
        menuDrawPart(0x1D6, 0x32, D_801F4000[0], 1, D_8007EE0C + 5, 0, 0x808080);
        menuDrawPart(0x1BE, 0x4A, D_801F4000[0], func_80022238(0, 6) + 0xB2, D_8007EE0C + 5, 0, 0x808080);
        menuDrawPart(0x1BE, 0x53, D_801F4000[0], func_80022238(0, 7) + 0xB2, D_8007EE0C + 5, 0, 0x808080);
    }
    r.vx = 0;
    r.vy = -(D_801F42A0 & 0xFFF);
    r.vz = 0;
    RotMatrix(&r, &m1);
    r.vx = -(D_801F42A4 & 0xFFF);
    r.vy = 0;
    r.vz = 0;
    RotMatrix(&r, &m2);
    CompMatrix(&m2, &m1, D_8007ED6C);
    D_8007ED6C->t[0] = D_801F42A8.vx + 0x64;
    D_8007ED6C->t[1] = D_801F42A8.vy + 0x1F4;
    D_8007ED6C->t[2] = D_801F3288;
    D_800A1218.vx = (func_80025044(D_801F42A0) * D_801F3288) >> 12;
    D_800A1218.vy = (func_80025114(D_801F42A0) * D_801F3288) >> 12;
    D_800A1218.vz = 0;
    D_800A1274 = D_8007ED6C;
    actorSetMotionSpeed(D_801F4298, D_1F800010 * 64);
    if (D_801F3294) {
        actorUpdateMotion(D_801F4298);
    }
    if (D_801F32A4 == 0) {
        if (D_801F32A0 == 0) {
            D_801F32A4 = 1;
            D_801F32A0 = 4;
        }
    } else if (D_801F32A0 == 0) {
        D_801F32A4 = 0;
        D_801F32A0 = rand() % 20 + 40;
    }
    D_801F32A0--;
    menuDrawColumn(0, D_8007EE0C + 5, 6, 0);
    {
        static const CVECTOR c0 = { 0x80, 0x80, 0x80 }; /* gcc must not share it: probably another source file in the original */
        CVECTOR c = c0;
        VECTOR v = { -1000, -500, 600 };
        u8 unused[8]; /* FAKE: unused stack slot */

        D_800A123C = D_801F3FFC;
        allocVertexBuffer(0x320, 1);
    }
    if (D_801F32A4 == 0) {
        actorSetTexture(D_801F4298, 1, 0, 0x240, 0);
    } else {
        actorSetTexture(D_801F4298, 1, 0, 0x280, 0);
    }
    D_801F4298->color.r = 0x80;
    D_801F4298->color.g = 0x80;
    D_801F4298->color.b = 0x80;
    shadowOfCharacter(D_801F4298, D_8007EE0C);
    freeVertexBuffer();
}

/* Run the character status page for one frame; 0 = stay, 1 = left, 2 = next character. */
s32 statusPage(s32 arg) {
    s32 unused[2]; /* FAKE: unused stack slot */
    u8 buf[0x18];
    Character *p;

    D_801F429C = arg;
    __asm__ volatile("move $8, %0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\tmove $29, $8" : : "r"(0x1F8003FC) : "$8", "memory");
    statusDraw();
    __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory");
    if (D_801F4100.frames) {
        D_801F4100.frames--;
    }
    if (D_801F4100.delay) {
        D_801F4100.delay--;
    }
    if (D_801F3290) {
        D_801F42A0 += 8;
    } else {
        if (PAD.held & 1) {
            D_801F4100.frames = 2;
            if (PAD.held & PAD_LEFT) {
                D_801F42A8.vx -= 8;
            }
            if (PAD.held & PAD_RIGHT) {
                D_801F42A8.vx += 8;
            }
            if (PAD.held & PAD_UP) {
                D_801F42A8.vy -= 8;
            }
            if (PAD.held & PAD_DOWN) {
                D_801F42A8.vy += 8;
            }
            if (D_801F42A8.vx < -170) {
                D_801F42A8.vx = -170;
            }
            if (D_801F42A8.vx > 170) {
                D_801F42A8.vx = 170;
            }
            if (D_801F42A8.vy < -170) {
                D_801F42A8.vy = -170;
            }
            if (D_801F42A8.vy > 170) {
                D_801F42A8.vy = 170;
            }
        } else if (PAD.held & 2) {
            D_801F4100.frames = 2;
            if (PAD.held & PAD_UP) {
                D_801F42A4 -= 0x10;
            }
            if (PAD.held & PAD_DOWN) {
                D_801F42A4 += 0x10;
            }
            if (D_801F42A4 < -0x200) {
                D_801F42A4 = -0x200;
            }
            if (D_801F42A4 > 0) {
                D_801F42A4 = 0;
            }
        } else {
            if (PAD.held & PAD_LEFT) {
                D_801F42A0 -= 0x10;
            }
            if (PAD.held & PAD_RIGHT) {
                D_801F42A0 += 0x10;
            }
            if (PAD.held & PAD_UP) {
                D_801F3288 -= 0x20;
            }
            if (PAD.held & PAD_DOWN) {
                D_801F3288 += 0x20;
            }
        }
        if (PAD.pressed & 0x80) {
            D_801F4100.frames = 2;
            D_801F42B0++;
            if (D_801F42B0 >= 3) {
                D_801F42B0 = 0;
            }
            p = &D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]];
            if ((((s32)p->wB0 & 0x39) || p->hB8 < p->h16 / 8) && D_801F42B0 == 0) {
                actorStartMotion(D_801F4298, 3, 0x18);
            } else {
                actorStartMotion(D_801F4298, D_801F42B0, 0x18);
            }
        }
    }
    if (D_801F3288 < D_801F328C) {
        D_801F3288 = D_801F328C;
    }
    if (D_801F3288 > 0x960) {
        D_801F3288 = 0x960;
    }
    if (PAD.pressed & 0x10) {
        statusRemoveEffects();
        D_801F4100.frames = 2;
        if (D_801F3290) {
            D_801F3290 = 0;
        } else {
            D_801F3290 = 1;
        }
    }
    if (PAD.pressed & PAD_OK) {
        D_801F4100.frames = 2;
        if (D_801F42B4) {
            D_801F42B4 = 0;
        } else {
            D_801F42B4 = 1;
        }
    }
    if (menuFirstMember() == -1) {
        if ((PAD.pressed & 4) && D_801F3298 == 0) {
            D_801F4100.delay = 4;
            D_801F3294 = 0;
            D_801F3298 = 2;
        }
        if ((PAD.pressed & 8) && D_801F3298 == 0) {
            D_801F4100.delay = 4;
            D_801F3294 = 0;
            D_801F3298 = 3;
        }
    }
    if ((PAD.pressed & PAD_CANCEL) && D_801F3298 == 0) {
        D_801F4100.delay = 4;
        D_801F3294 = 0;
        D_801F3298 = 1;
    }
    if (D_801F3298 == 1 && D_801F4100.delay == 0) {
        menuPlaySound(6);
        func_80030904(D_801F42F8);
        actorFreeWeapons(D_801F4298);
        actorFree(D_801F4298);
        func_8003D504(D_801F4290);
        func_8003D504(D_801F42B8);
        func_80041C0C(D_801F42C0);
        func_8003D504(D_801F42C0);
        func_8003B2E8();
        menuFirstMemberBack(0);
        menuPortraitsLoad();
        D_801F3190 = 1;
        D_801F4100.firstPage = 0;
        func_80020488();
        func_80029D70(1);
        menuPictureOff();
        return 1;
    }
    if (D_801F3298 == 2 && D_801F4100.delay == 0) {
        menuPlaySound(1);
        func_80030904(D_801F42F8);
        actorFreeWeapons(D_801F4298);
        actorFree(D_801F4298);
        func_8003D504(D_801F4290);
        func_8003D504(D_801F42B8);
        func_80041C0C(D_801F42C0);
        func_8003D504(D_801F42C0);
        func_8003B2E8();
        ResetGraph(1);
        func_8003CCB0();
        func_8003CB78(0x4650, 1);
        ClearOTagR(D_8007EE88[0].ot, 0x1008);
        ClearOTagR(D_8007EE88[1].ot, 0x1008);
        D_801F4100.w14--;
        if (D_801F4100.w14 < 0) {
            D_801F4100.w14 = D_801F3188 - 1;
        }
        statusBeginLoad();
        D_801F3190 = 1;
        menuPictureOff();
        return 2;
    }
    if (D_801F3298 == 3 && D_801F4100.delay == 0) {
        menuPlaySound(1);
        func_80030904(D_801F42F8);
        actorFreeWeapons(D_801F4298);
        actorFree(D_801F4298);
        func_8003D504(D_801F4290);
        func_8003D504(D_801F42B8);
        func_80041C0C(D_801F42C0);
        func_8003D504(D_801F42C0);
        func_8003B2E8();
        ResetGraph(1);
        func_8003CCB0();
        func_8003CB78(0x4650, 1);
        ClearOTagR(D_8007EE88[0].ot, 0x1008);
        ClearOTagR(D_8007EE88[1].ot, 0x1008);
        D_801F4100.w14++;
        if (D_801F4100.w14 >= D_801F3188) {
            D_801F4100.w14 = 0;
        }
        statusBeginLoad();
        D_801F3190 = 1;
        menuPictureOff();
        return 2;
    }
    if (D_8006B3F4 | D_8006B456) {
        func_80029684(buf, "%4d", D_801F3288);
        menuDrawDigitsWhite(0x10, 0x10, buf, D_8007EDFC);
    }
    return 0;
}

/* Item page: start to load the two tables about elements. */
void itemBeginLoad(void) {
    s32 temp_v0;

    func_8004582C(9);
    D_801F4350 = func_8003D8F4(func_80044924(6), 0, 6);
    temp_v0 = (s32)func_8003D8F4(func_80044924(7), 0, 6);
    D_801F4354 = (ElementUse *)temp_v0;
    D_801F4360[0].file = 6;
    D_801F4360[1].file = 7;
    D_801F4360[1].dst = (void *)temp_v0;
    D_801F4360[2].dst = 0;
    D_801F4360[0].dst = D_801F4350;
    ((void (*)(FileLoad *, s32, Element *))func_80046698)(D_801F4360, 0, D_801F4350);
}

/* Put back the part of VRAM that itemPageInit saved. */
void itemRestoreVram(void) {
    RECT r = { 0x3C0, 0, 0x20, 0xE0 };

    LoadImage(&r, D_801F435C);
    DrawSync(0);
    func_8003D504(D_801F435C);
}

/* Set up the item page. */
void itemPageInit(void) {
    s32 unused[8]; /* FAKE: unused stack slot */
    RECT r = D_801F23AC;

    D_801F4358 = func_8003D8F4(0x180, 0, 6);
    func_8004582C(9);
    func_80044EE0(0);
    menuClearOffsets();
    D_801F435C = func_8003D8F4(0x3800, 0, 6);
    setRECT(&r, 0x3C0, 0, 0x20, 0xE0);
    StoreImage(&r, D_801F435C);
    DrawSync(0);
    D_801F4100.last[0] = 0xA;
    D_801F40D4 = 0x80;
    D_801F4100.delay = 2;
    D_801F4100.last[1] = D_801F3188 - 1;
    D_801F4100.item = 0;
    D_801F4100.w28 = 0;
    D_801F4100.w2C = 0;
    D_801F4100.w20 = 0;
    D_801F4100.page = 0;
    D_801F4100.w30[1] = 0;
    D_801F4100.w30[0] = 0;
    D_801F4100.frames = 0;
    D_801F4100.w58 = 0;
    D_801F4100.w5C = 0;
    D_801F4100.count = func_800DD534(0, D_8006EBC8.b2DE4[D_801F4100.w14], D_801F4354, D_801F4350, D_801F4358);
}

/* Open the list of characters on the item page. */
void itemOpenCharacters(void) {
    func_800DC498(0xE0, 0xC);
    func_800DC624();
    D_801F4384 = 0;
    D_801F4100.w30[2] = 0;
    D_801F4380 = 0;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F23AC);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F23B4);

static const u8 fmt_801F23BC[] = "%3d";

/* The list of characters on the item page, 12 lines at a time. */
void itemDrawCharacters(s32 a, s32 b) {
    u8 buf[0x10];
    s32 i, z, y;

    menuDrawPart(a, b, D_801F4000[0], 0x8F, D_8007EE0C + 5, 0, 0x808080);
    menuDrawCursor(a - 8, b + D_801F4100.w30[2] * 20 + 10, 1, D_8007EE0C + 4);
    if (D_801F4380 + 12 < 0x2C) {
        func_800DDE50(a + 0xE5, b + 0xE3, 0, 1, D_801F4000[7]);
    }
    if (D_801F4380 > 0) {
        func_800DDE50(a + 0xE5, b + 0x12, 1, 0, D_801F4000[7]);
    }
    for (i = 0; i < 12; i++) {
        if (func_800DCA30(i + D_801F4380) != 0) {
            if (i + D_801F4380 == 0 && (D_8006EBC8.chars[0].element & 0x10)) {
                s32 y = i * 20 + 8;

                menuDrawText(D_801F23B4, a + 0x10, b + y, 0x808080);
            } else {
                s32 y = i * 20 + 8;

                menuDrawName((u8 *)&D_8006EBC8.names[i + D_801F4380], a + 0x10, b + y, 0x808080);
            }
            z = i * 20 + 10;
            menuDrawPart(a + 0x74, b + z, D_801F4000[0], 0x8E, D_8007EE0C + 5, 0, 0x808080);
            func_80029684(buf, fmt_801F23BC, D_8006EBC8.chars[i + D_801F4380].hB8);
            menuDrawDigitsWhite(a + 0x90, b + z, buf, D_8007EE0C);
            func_80029684(buf, fmt_801F23BC, D_8006EBC8.chars[i + D_801F4380].h16);
            menuDrawDigitsWhite(a + 0xC0, b + z, buf, D_8007EE0C);
        }
    }
    if (D_801F4384 < 12) {
        func_800DC63C();
        func_800DC63C();
        if (func_800DC684(buf) == 0) {
            D_801F4384 = 12;
        } else {
            D_801F4384 = D_801F4384 + 1;
        }
    }
}

/* Item page: list input, using an item on a character, drawing. */
s32 itemPage(void) {
    u8 buf[8];
    u8 num[8];
    s32 i, j, n, m, d, idx, item, who, x0, y0, x1, y1, px, py, fl, f3, v1, v2, a;

    x0 = 0xFD;
    y0 = 0x1B;
    x1 = 0xFD;
    y1 = 0x14C;
    D_801F4100.frames++;
    if (D_801F4100.delay != 0) {
        D_801F4100.delay--;
    }
    if ((D_801F4100.page == 0) & (D_801F4100.frames >= 3)) {
        DrawBuffer *q;

        setRECT(&D_8007EE88[0].draw.clip, 0xFA, 0, 0x106, 0x1C0);
        q = &D_8007EE88[1];
        setRECT(&q->draw.clip, 0xFA, 0, 0x106, 0x1C0);
    }
    switch (D_801F4100.page) {
    case 0:
        if (D_801F4100.w58 == 0) {
            n = D_801F4100.count;
            if (n < 11) {
                n = 11;
            }
            if ((PAD.repeat & PAD_UP) && D_801F4100.w20 >= 13) {
                D_801F4100.w30[D_801F4100.page]--;
                D_801F4100.w20 = 10;
                menuPlaySound(1);
            }
            if ((PAD.repeat & PAD_DOWN) && D_801F4100.w20 >= 13) {
                D_801F4100.w30[D_801F4100.page]++;
                D_801F4100.w20 = 10;
                menuPlaySound(1);
            }
            if (D_801F4100.w30[D_801F4100.page] < 0) {
                D_801F4100.w30[D_801F4100.page] = 0;
                if (D_801F4100.w20 >= 10) {
                    D_801F4100.w20 = 0;
                    D_801F4100.w28--;
                }
            } else if (D_801F4100.w30[D_801F4100.page] > D_801F4100.last[D_801F4100.page]) {
                D_801F4100.w30[D_801F4100.page] = D_801F4100.last[D_801F4100.page];
                if (D_801F4100.w20 >= 10) {
                    D_801F4100.w20 = 0;
                    D_801F4100.w28++;
                }
            }
            if (D_801F4100.w28 < 0) {
                D_801F4100.w28 = 0;
            } else if (D_801F4100.w28 > n - 11) {
                D_801F4100.w28 = n - 11;
            }
        }
        break;
    case 1:
        if (PAD.repeat & PAD_UP) {
            D_801F4100.w30[D_801F4100.page]--;
            menuPlaySound(1);
        }
        if (PAD.repeat & PAD_DOWN) {
            D_801F4100.w30[D_801F4100.page]++;
            menuPlaySound(1);
        }
        if (PAD.repeat & PAD_LEFT) {
            D_801F4100.page = 2;
            itemOpenCharacters();
            D_801F4388 = D_8006EBC8.b2DE4[0];
            menuPlaySound(1);
        }
        if (D_801F4100.w30[D_801F4100.page] < 0) {
            D_801F4100.w30[D_801F4100.page] = 0;
        } else if (D_801F4100.w30[D_801F4100.page] > D_801F4100.last[D_801F4100.page]) {
            D_801F4100.w30[D_801F4100.page] = D_801F4100.last[D_801F4100.page];
        }
        break;
    case 2:
        if (PAD.repeat & PAD_UP) {
            D_801F4100.w30[D_801F4100.page]--;
            menuPlaySound(1);
        }
        if (PAD.repeat & PAD_DOWN) {
            D_801F4100.w30[D_801F4100.page]++;
            menuPlaySound(1);
        }
        if (D_801F4100.w30[D_801F4100.page] < 0) {
            D_801F4380--;
            if (D_801F4380 < 0) {
                D_801F4380 = 0;
            } else {
                D_801F4384 = 0;
                func_800DC5B0();
            }
            D_801F4100.w30[D_801F4100.page] = 0;
        }
        if (D_801F4100.w30[D_801F4100.page] >= 12) {
            D_801F4380++;
            if (D_801F4380 > 0x20) {
                D_801F4380 = 0x20;
            } else {
                D_801F4384 = 0;
                func_800DC4FC();
            }
            D_801F4100.w30[D_801F4100.page] = 11;
        }
        D_8006EBC8.b2DE4[0] = D_801F4380 + D_801F4100.w30[D_801F4100.page];
        if (PAD.repeat & PAD_RIGHT) {
            D_801F4100.page = 1;
            D_8006EBC8.b2DE4[0] = D_801F4388;
            menuPlaySound(1);
        }
        break;
    }
    if (D_801F4100.w58 != 0) {
        if (D_801F4100.w60 == 0) {
            DrawBuffer *q;

            setRECT(&D_8007EE88[0].draw.clip, 0, 0, 0xFA, 0x1C0);
            q = &D_8007EE88[1];
            setRECT(&q->draw.clip, 0, 0, 0xFA, 0x1C0);
            a = D_801F4100.w5C;
            D_801F4100.w58 = 0;
            D_801F4100.w5C = 0;
            D_801F4100.page = a;
        } else {
            D_801F4100.w60--;
        }
    }
    if ((PAD.pressed & PAD_OK) && D_801F4100.w58 == 0 && D_801F4100.frames >= 3 && D_801F4100.w20 >= 13) {
        if (D_801F4100.page == 0) {
            if (elemUnderCursor() != 0) {
                menuPlaySound(1);
                D_801F4100.w58 = 1;
                D_801F4100.w5C = 1;
                D_801F4100.w60 = 2;
            }
        } else {
            idx = (u16)D_801F4358[D_801F4100.w28 + D_801F4100.w30[0]] & 0x3FFF;
            item = D_8006EBC8.h2B98[idx];
            if (D_801F4100.page == 1) {
                who = D_8006EBC8.b2DE4[D_801F4100.w30[1]];
            } else {
                who = D_8006EBC8.b2DE4[0];
            }
            if (func_800DCA30(who) != 0) {
                if (D_801F4354[item].bB & 0x40) {
                    if (D_8006EBC8.chars[who].hB8 < D_8006EBC8.chars[who].h16) {
                        menuPlaySoundVolume(0x12, 0x40);
                        menuPlaySoundVolume(0x13, 0x80);
                        switch (D_801F4354[item].heals & 3) {
                        case 0:
                            D_8006EBC8.chars[who].hB8 += 0x32;
                            break;
                        case 1:
                            D_8006EBC8.chars[who].hB8 += 0x64;
                            break;
                        case 2:
                            D_8006EBC8.chars[who].hB8 += 0xC8;
                            break;
                        }
                        if (D_8006EBC8.chars[who].hB8 > D_8006EBC8.chars[who].h16) {
                            D_8006EBC8.chars[who].hB8 = D_8006EBC8.chars[who].h16;
                        }
                        if (--D_8006EBC8.b2D18[idx] == 0) {
                            D_8006EBC8.h2B98[idx] = 0;
                            D_801F4100.count = func_800DD534(0, D_8006EBC8.b2DE4[D_801F4100.w14], D_801F4354, D_801F4350, D_801F4358);
                            D_801F4100.w20 = 0;
                            if (D_801F4100.page == 2) {
                                D_8006EBC8.b2DE4[0] = D_801F4388;
                            }
                        } else {
                            D_801F4100.w58 = 1;
                            D_801F4100.w60 = 5;
                            D_801F4100.w5C = D_801F4100.page;
                        }
                        D_801F4100.frames = 0;
                        D_801F4100.page = 0;
                    } else {
                        menuPlaySound(0x18);
                    }
                } else {
                    if (D_8006EBC8.chars[who].wB0 & (s32)D_801F4350[item].cures) {
                        menuPlaySoundVolume(0xBE, 0x40);
                        D_8006EBC8.chars[who].wB0 &= ~(s32)D_801F4350[item].cures;
                        if (--D_8006EBC8.b2D18[idx] == 0) {
                            D_8006EBC8.h2B98[idx] = 0;
                            D_801F4100.count = func_800DD534(0, D_8006EBC8.b2DE4[D_801F4100.w14], D_801F4354, D_801F4350, D_801F4358);
                            D_801F4100.w20 = 0;
                            if (D_801F4100.page == 2) {
                                D_8006EBC8.b2DE4[0] = D_801F4388;
                            }
                        } else {
                            D_801F4100.w58 = 1;
                            D_801F4100.w60 = 5;
                            D_801F4100.w5C = D_801F4100.page;
                        }
                        D_801F4100.frames = 0;
                        D_801F4100.page = 0;
                    } else {
                        menuPlaySound(0x18);
                    }
                }
            } else {
                menuPlaySound(0x18);
            }
        }
    }
    switch (D_801F4100.page) {
    case 0:
        if (D_801F4100.frames < 3) {
            if (D_801F4100.w5C != 2) {
                for (i = 0; i < D_801F3188; i++) {
                    menuDrawMember(0x2F, i * 0x84 + 0x1B, i, 1, D_8007EE0C + 5);
                    menuDrawPortrait(i, i * 72 + 16, 0, D_8007EE0C + 0xA, 0x404040);
                }
                if (D_801F4100.w58 != 0) {
                    menuDrawCursor(0x1E, D_801F4100.w30[1] * 0x84 + 0x25, 1, D_8007EE0C + 4);
                }
            } else {
                for (i = 0; i < D_801F3188; i++) {
                    menuDrawPortrait(i, i * 72 + 16, 0, D_8007EE0C + 0xA, 0x404040);
                }
                if (D_801F4100.w30[2] + D_801F4380 == 0 && (D_8006EBC8.chars[0].element & 0x10)) {
                    menuDrawText(D_801F23B4, 0x37, 0x23, 0x808080);
                } else {
                    menuDrawName(D_8006EBC8.names[D_801F4100.w30[2] + D_801F4380].b, 0x37, 0x23, 0x808080);
                }
                menuDrawMember(0x2F, 0x1B, 0, 0x10, D_8007EE0C + 5);
                itemDrawCharacters(8, 0xA7);
            }
        }
        menuDrawPart(x0, y0, D_801F4000[0], 0xBA, D_8007EE0C + 5, 0, 0x808080);
        for (i = 0; i < 11; i++) {
            s32 kind = 0;
            s32 col = 0x909090;
            s32 x = x0 + 0x30;
            s32 y = y0 + i * 24 + 0x14;
            s32 yo = i * 24 + 0xF;

            if (D_801F4100.w28 + i >= D_801F4100.count) {
                break;
            }
            if (D_801F4100.frames < 3) {
                break;
            }
            if (i == D_801F4100.w30[D_801F4100.page]) {
                col = 0x7A6AA5;
            }
            v1 = D_801F4358[D_801F4100.w28 + i];
            if (v1 != -1) {
                s32 id = v1 & 0x3FFF;
                s32 cnt = D_8006EBC8.b2D18[id];
                s32 it = D_8006EBC8.h2B98[id];

                if (it != 0) {
                    menuDrawName(menuArchiveText(4, it), x + (0x80 - menuNameWidth(menuArchiveText(4, it))) / 2, y, col);
                    func_80029684(buf, D_801F23C0, cnt);
                    menuDrawFontDigits(x + 0x98, y, buf, (s32)(D_8007EE0C + 5), col);
                    fl = D_801F4350[it].color;
                    for (j = 2; j < 8; j++) {
                        if ((fl >> j) & 1) {
                            kind = j - 2;
                        }
                    }
                    menuDrawPart(x0 + 0x16, y0 + yo, D_801F4000[kind + 1], 3, D_8007EE0C + 5, 0, 0x707070);
                }
            }
        }
        if (D_801F4100.frames >= 3) {
            px = x1 + 8;
            py = y1 + 8;
            if (D_801F4100.w28 + D_801F4100.w30[D_801F4100.page] < D_801F4100.count) {
                v2 = D_801F4358[D_801F4100.w28 + D_801F4100.w30[D_801F4100.page]];
                if (v2 != -1) {
                    s32 it = D_8006EBC8.h2B98[v2 & 0x3FFF];

                    menuDrawName(menuArchiveText(2, it * 3 + 1), px, py + 0x24, 0x808080);
                    menuDrawName(menuArchiveText(2, it * 3 + 2), px, py + 0x36, 0x808080);
                    if (D_801F4350[it].flags & 0x10) {
                        menuDrawText(menuMessage(D_800E6968, 0xA3), px, py + 0x12, 0x808080);
                    }
                    menuDrawText(D_801F23C4, px, py, 0x808080);
                    func_80029684(num, D_801F23C8, D_801F4350[it].level);
                    menuDrawFontDigits(px + 0x20, py, num, (s32)(D_8007EE0C + 5), 0x808080);
                    menuDrawPart(px + 0x34, py - 2, D_801F409C, 1, D_8007EE0C + 5, 0, 0x808080);
                    menuDrawPart(px + 0x34, py + 4, D_801F409C, 2, D_8007EE0C + 5, 0, 0x808080);
                    func_80029684(num, D_801F23C8, D_801F4350[it].range & 0xF);
                    menuDrawFontDigits(px + 0x3C, py, num, (s32)(D_8007EE0C + 5), 0x808080);
                    px = x1 + 0x5C;
                    f3 = D_801F4350[it].target;
                    if ((f3 & 0xC0) == 0xC0) {
                        if (f3 & 0x10) {
                            menuDrawText(menuMessage(D_800E6968, 0x9F), px, py, 0x808080);
                        } else {
                            menuDrawText(menuMessage(D_800E6968, 0xA0), px, py, 0x808080);
                        }
                    } else if (f3 & 0x80) {
                        if (f3 & 0x10) {
                            menuDrawText(menuMessage(D_800E6968, 0x9B), px, py, 0x808080);
                        } else {
                            menuDrawText(menuMessage(D_800E6968, 0x9D), px, py, 0x808080);
                        }
                    } else {
                        if (f3 & 0x10) {
                            menuDrawText(menuMessage(D_800E6968, 0x9C), px, py, 0x808080);
                        } else {
                            menuDrawText(menuMessage(D_800E6968, 0x9E), px, py, 0x808080);
                        }
                    }
                }
            }
            m = D_801F4100.count;
            if (m < 11) {
                m = 11;
            }
            d = D_801F32B0 >> 16;
            if (D_801F4100.w28 > 0) {
                s32 o = d - 8;

                menuDrawPart(x0 + 0xE8, y0 - o, D_801F4000[7], 5, D_8007EE0C + 4, 0, 0x808080);
            }
            if (D_801F4100.w28 < m - 11) {
                s32 o = d + 0x11C;

                menuDrawPart(x0 + 0xE8, y0 + o, D_801F4000[7], 7, D_8007EE0C + 4, 0, 0x808080);
            }
            if (D_801F32B0 > 0x40000) {
                D_801F32B0 = 0;
            } else {
                D_801F32B0 += 0x3000;
            }
        }
        if (D_801F4100.frames >= 5) {
            if (D_801F4100.w20 < 11) {
                D_801F4100.w20++;
            } else if (D_801F4100.w20 < 13) {
                D_801F4100.w20++;
            }
        }
        menuDrawPart(x1, y1, D_801F4000[0], 0x36, D_8007EE0C + 5, 0, 0x808080);
        menuDrawCursor(x0 - 2, y0 + D_801F4100.w30[0] * 24 + 0x14, 1, D_8007EE0C + 4);
        break;
    case 1:
        for (i = 0; i < D_801F3188; i++) {
            menuDrawMember(0x2F, i * 0x84 + 0x1B, i, 1, D_8007EE0C + 5);
            menuDrawPortrait(i, i * 72 + 16, 0, D_8007EE0C + 0xA, 0x404040);
        }
        menuDrawCursor(0x1E, D_801F4100.w30[1] * 0x84 + 0x25, 1, D_8007EE0C + 4);
        menuDrawPart(0x26 - (D_801F32B4 >> 16), 0xE0, D_801F4000[7], 3, D_8007EE0C + 4, 0, 0x808080);
        if (D_801F32B4 > 0x40000) {
            D_801F32B4 = 0;
        } else {
            D_801F32B4 += 0x3000;
        }
        break;
    case 2:
        for (i = 0; i < D_801F3188; i++) {
            menuDrawPortrait(i, i * 72 + 16, 0, D_8007EE0C + 0xA, 0x404040);
        }
        if (func_800DCA30(D_8006EBC8.b2DE4[0]) != 0) {
            if (D_8006EBC8.b2DE4[0] == 0 && (D_8006EBC8.chars[0].element & 0x10)) {
                menuDrawText(D_801F23B4, 0x37, 0x23, 0x808080);
            } else {
                menuDrawName(D_8006EBC8.names[D_8006EBC8.b2DE4[0]].b, 0x37, 0x23, 0x808080);
            }
            menuDrawMember(0x2F, 0x1B, 0, 0x10, D_8007EE0C + 5);
        } else {
            menuDrawPart(0x2F, 0x1B, D_801F4000[0], 0x34, D_8007EE0C + 5, 0, 0x808080);
        }
        itemDrawCharacters(8, 0xA7);
        menuDrawPart((D_801F32B8 >> 16) + 0xF0, 0xE0, D_801F4000[7], 1, D_8007EE0C + 4, 0, 0x808080);
        if (D_801F32B8 > 0x40000) {
            D_801F32B8 = 0;
        } else {
            D_801F32B8 += 0x3000;
        }
        break;
    }
    if ((PAD.pressed & PAD_CANCEL) && D_801F4100.delay == 0) {
        menuPlaySound(6);
        if (D_801F4100.page == 0) {
            func_8003D504(D_801F4350);
            func_8003D504(D_801F4354);
            func_8003D504(D_801F4358);
            D_801F4100.item = 1;
            menuSetLine(1);
            D_801F3190 = 1;
            D_801F4100.firstPage = 0;
            return 1;
        }
        if (D_801F4100.page == 2) {
            D_8006EBC8.b2DE4[0] = D_801F4388;
        }
        D_801F4100.page--;
        D_801F4100.frames = 0;
    }
    return 0;
}

/* Element page: start to load the tables and the pictures. */
void elemBeginLoad(void) {
    func_8004582C(9);
    D_801F4350 = func_8003D8F4(func_80044924(6), 0, 6);
    D_801F4354 = func_8003D8F4(func_80044924(7), 0, 6);
    D_801F438C = func_8003D8F4(func_80044924(2), 0, 6);
    D_801F4360[0].file = 2;
    D_801F4360[0].dst = D_801F438C;
    D_801F4360[1].file = 6;
    D_801F4360[1].dst = D_801F4350;
    D_801F4360[2].file = 7;
    D_801F4360[2].dst = D_801F4354;
    D_801F4360[3].dst = 0;
    func_80046698(D_801F4360, 0);
}

/* Lowest level of character c's grid that has an open slot. */
s32 elemLowestLevel(s32 c) {
    s32 n = 0;
    s32 i, k;
    u16 *a = D_8006EBC8.chars[c].h30;
    u16 *b = &D_8006EBC8.chars[c].h40[0];

    for (i = 0; i < 8; i++) {
        for (k = 0; k < 11; k++) {
            if ((a[i] >> k) & 1) {
                if (!(b[n] & 0x4000)) {
                    return i;
                }
                n++;
            }
        }
    }
}

/* Set up the element page. */
void elemPageInit(void) {
    s32 unused[8]; /* FAKE: unused stack slot */
    RECT a = D_801F23AC;
    RECT b;
    Resource *r;

    menuLoadFirstPortrait(1);
    menuClearOffsets();
    r = 0;
    menuPortraitKeep(D_801F4100.w14);
    b = D_801F23CC;
    D_801F43D4 = func_8003D8F4(0x8000, 1, 6);
    StoreImage2(&b, D_801F43D4);
    while (func_80044DD4() != 0) {
    }
    func_80041AEC(D_801F438C);
    func_80042004(D_801F438C);
    func_80041FD4(D_801F438C);
    while ((r = func_8004208C(r, 3, 0x69626C65)) != 0) { /* "elbi" */
        D_801F43C8 = func_80041F6C(r);
    }
    while ((r = func_8004208C(r, 3, 0x6C706C65)) != 0) { /* "elpl" */
        D_801F43CC = func_80041F6C(r);
    }
    D_801F4358 = func_8003D8F4(0x182, 0, 6);
    D_801F4100.last[0] = 10;
    D_801F40D4 = 0x80;
    D_801F4100.item = 0;
    D_801F4100.w28 = 0;
    D_801F4100.w2C = 0;
    D_801F4100.w20 = 0;
    D_801F4100.w24 = 0;
    D_801F4100.w30[1] = 0;
    D_801F4100.w30[0] = 0;
    D_801F4100.frames = 0;
    D_801F4100.count = func_800DD534(1, D_8006EBC8.b2DE4[D_801F4100.w14], D_801F4354, D_801F4350, D_801F4358);
    D_801F43D0 = elemLowestLevel(D_8006EBC8.b2DE4[D_801F4100.w14]);
    func_800DD798(D_801F4100.w14, D_801F43D0, D_801F4390);
    func_800DD798(D_801F4100.w14, D_801F43D0, D_801F43B0);
    D_801F32A8 = 1;
    D_801F32AC = 1;
    D_801F32D0 = 0;
    D_801F32CC = 0;
    D_801F32C8 = 0;
    D_801F32C4 = 0;
    D_801F32C0 = 0;
    D_801F32BC = 0;
    D_801F32E4 = 0;
    D_801F32E0 = 0;
    D_801F4100.w58 = 0;
    PAD.held = 0;
    PAD.pressed = 0;
    PAD.repeat = 0;
    func_800DC498(0x10, 0xB);
    func_800DC624();
    D_801F330C = 0;
    D_801F3308 = 0;
    D_801F4100.page = 0;
    D_801F3318 = 0;
    SetDispMask(0);
}

/* Leave the element page: put back VRAM, free the memory. */
void elemLeave(void) {
    RECT r = D_801F23CC;

    LoadImage(&r, D_801F43D4);
    DrawSync(0);
    func_8003D504(D_801F43D4);
    func_8003D504(D_801F4350);
    func_8003D504(D_801F4354);
    func_8003D504(D_801F4358);
    func_80041C0C(D_801F438C);
    func_8003D504(D_801F438C);
}

/* Element under the cursor in the stock, 0: none. */
s32 elemUnderCursor(void) {
    s32 a0 = D_801F4358[D_801F4100.w28 + D_801F4100.w30[0]];

    if (a0 != -1)
        return D_8006EBC8.h2B98[a0 & 0x3FFF];
    return 0;
}

/* Element that is being placed or moved, 0: none. */
s32 elemInHand(void) {
    if (D_801F32C4 != 0) {
        s32 a0 = D_801F4358[D_801F4100.w28 + D_801F4100.w30[0]];

        if (a0 == -1)
            return 0;
        return D_8006EBC8.h2B98[a0 & 0x3FFF];
    }
    if (D_801F32C8 != 0) {
        if (D_801F330C != 0)
            return D_801F3314;
        return D_801F4390[D_801F4100.w30[1]];
    }
    return 0;
}

/* How many there are of the element under the cursor. */
s32 elemCountUnderCursor(void) {
    s32 a0 = D_801F4358[D_801F4100.w28 + D_801F4100.w30[0]];

    if (a0 != -1)
        return D_8006EBC8.b2D18[a0 & 0x3FFF];
    return 0;
}

/* Element on line a0 of the list. */
s32 elemOnLine(s32 a0) {
    a0 = D_801F4358[a0];
    if (a0 != -1)
        return D_8006EBC8.h2B98[a0 & 0x3FFF];
    return 0;
}

/* ... and how many there are. */
s32 elemCountOnLine(s32 a0) {
    a0 = D_801F4358[a0];
    if (a0 != -1)
        return D_8006EBC8.b2D18[a0 & 0x3FFF];
    return 0;
}

/* How many levels up an element can go. */
s32 elemLevelsUp(s32 arg0) {
    return D_801F4350[arg0].range & 0xF;
}

/* Level of an element, from 0. */
s32 elemLevel(s32 arg0) {
    return D_801F4350[arg0].level - 1;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F23C0);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F23C4);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F23C8);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F23CC);

/* Take all elements out of character a's grid and put them back in stock. The ones that belong to
 * a character (0x80 and up) stay. */
void elemTakeAll(s32 a) {
    s32 k = 0;
    s32 t[6] = { 3, 6, 7, 2, 5, 4 };
    s32 i, j, n, id;
    u16 v;
    u16 *f = D_8006EBC8.chars[a].h30;
    u16 *h = D_8006EBC8.chars[a].h40;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((f[i] >> j) & 1) {
                v = h[k];
                if (!(v & 0x4000)) {
                    id = v & 0x3FFF;
                    if (id != 0 && id < 0x80) {
                        h[k] = v & 0xC000;
                        if (!((D_8006EBC8.b37A4[id >> 3] >> (id & 7)) & 1)) {
                            func_800DD6F0(id);
                        } else {
                            n = 0;
                            while (n < func_800DCA94(a, k)) {
                                func_800DD6F0(id);
                                n++;
                            }
                            func_800DCADC(a, k, 0);
                        }
                    }
                }
                k++;
            }
        }
    }
}

/* The small picture of the whole grid: a dot for each slot in the color of its element; the levels
 * where the element in hand can go are lit up. */
void elemDrawSmallGrid(s32 a, s32 b, s32 c, void *d, u32 *e) {
    s32 t[7] = { 3, 6, 7, 2, 5, 4, 9 };
    u16 *p, *q;
    s32 n = 0;
    s32 u, v, i, j, k, m, f, id, col, w;

    p = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h30;
    q = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h40;
    u = elemLevel(elemInHand());
    v = elemLevelsUp(elemInHand());
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((p[i] >> j) & 1) {
                w = q[n];
                if (!(w & 0x4000)) {
                    col = 0x303030;
                    id = w & 0x3FFF;
                    if (elemInHand() != 0 && i >= u - v && i <= u + v) {
                        col = 0x4040A0;
                    }
                    if (i == c) {
                        col = 0xA0A0A0;
                    }
                    if (id != 0) {
                        if (D_801F4350[id].flags & 0x200) {
                            m = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].element;
                        } else {
                            m = D_801F4350[id].color;
                        }
                        for (k = 2; k < 8; k++) {
                            if ((m >> k) & 1) {
                                f = k - 2;
                            }
                        }
                        if ((m & 0xFC) == 0xFC) {
                            f = 6;
                        }
                        menuDrawPart(i * 18 + a, b + j * 9, d, t[f], e, 0, col);
                    } else {
                        menuDrawPart(i * 18 + a, b + j * 9, d, 8, e, 0, col);
                    }
                }
                n++;
            }
        }
    }
}

/* Flag every element slot of character c that is no longer unlocked. */
void elemLockPlaces(s32 c) {
    s32 n = 0;
    s32 i, k;
    s32 z = c * 204;
    u16 *p = D_8006EBC8.chars[0].h30;
    u16 *b = (u16 *)(z + (s32)&D_8006EBC8.chars[0].h40[0]);
    u16 *k0, *a;

    for (i = 0, k0 = &D_8006EBC8.h30B4[c * 8], a = (u16 *)(z + (s32)p); i < 8; k0++, i++, a++) {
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

/* Highest level of character c's grid that has an open slot. */
s32 elemHighestLevel(s32 c) {
    s32 n = 0;
    s32 r = 0;
    s32 i, k;
    u16 *a = &D_8006EBC8.chars[c].h30[0];
    u16 *b = &D_8006EBC8.chars[c].h40[0];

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

/* Can character a0 use element a1? */
s32 elemCanUse(s32 a0, s32 a1) {
    s32 r = 0;

    if (a0 < 32) {
        r = (D_801F4354[a1].users[0] >> a0) & 1;
    } else if ((D_801F4354[a1].users[1] >> (a0 - 32)) & 1) {
        r = 1;
    }
    if (D_801F4350[a1].flags < 0 && D_801F4350[a1].color != D_8006EBC8.chars[a0].element)
        r = 0;
    return r;
}

/* Can element i go in a slot of level n? The range has levels up in its low half, down in its high half. */
s32 elemFitsLevel(s32 i, s32 n) {
    if (i != 0) {
        s32 m = D_801F4350[i].level;
        u8 v = D_801F4350[i].range;

        if (n + 1 < m - (v >> 4) || m + (v & 0xF) < n + 1) {
            return 0;
        }
    }
    return 1;
}

/* How many of an element there are in the grid of character c. */
s32 elemCountInGrid(s16 c, s16 id) {
    s32 n = 0;
    s32 r = 0;
    s32 i, k;
    u16 *a = &D_8006EBC8.chars[c].h30[0];
    u16 *b = &D_8006EBC8.chars[c].h40[0];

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

/* How good element b is for character a, for filling the grid: 10 more for the character's own color,
 * 10 less for the opposite one, and another value for the second one of a kind. No third one. */
s32 elemFillValue(s16 a, s16 b) {
    s32 n = 0;
    u32 r;
    s32 t;

    if (b == 0) {
        return -200;
    }
    r = elemCountInGrid(a, b);
    switch (D_8006EBC8.chars[a].element & 0xFC) {
    case 0x4:
        t = D_801F4350[b].color;
        if (t & 0x4) {
            n = 10;
        }
        if (t & 0x40) {
            n = -10;
        }
        break;
    case 0x8:
        t = D_801F4350[b].color;
        if (t & 0x8) {
            n = 10;
        }
        if (t & 0x10) {
            n = -10;
        }
        break;
    case 0x10:
        t = D_801F4350[b].color;
        if (t & 0x10) {
            n = 10;
        }
        if (t & 0x8) {
            n = -10;
        }
        break;
    case 0x20:
        t = D_801F4350[b].color;
        if (t & 0x20) {
            n = 10;
        }
        if (t & 0x80) {
            n = -10;
        }
        break;
    case 0x40:
        t = D_801F4350[b].color;
        if (t & 0x40) {
            n = 10;
        }
        if (t & 0x4) {
            n = -10;
        }
        break;
    case 0x80:
        t = D_801F4350[b].color;
        if (t & 0x80) {
            n = 10;
        }
        if (t & 0x20) {
            n = -10;
        }
        break;
    }
    if (r == 0) {
        return D_801F4354[b].value[0] + n;
    }
    if (r == 1) {
        if (D_801F4350 || r) {
            return D_801F4354[b].value[1] + n;
        } else {
            return D_801F4354[b].value[1] + n;
        }
    }
    return -100;
}

/* Sort list b by value, largest first. */
void elemFillSort(s16 a, s16 b) {
    s32 i, j;
    s16 u, v;
    s32 x, y;
    s16 t;

    for (i = 0; i < D_801F4400[b] - 1; i++) {
        for (j = i; j < D_801F4400[b]; j++) {
            u = elemOnLine(D_801F43E0[b][i]);
            v = elemOnLine(D_801F43E0[b][j]);
            x = elemFillValue(a, u);
            y = elemFillValue(a, v);
            if (x < y) {
                t = D_801F43E0[b][i];
                D_801F43E0[b][i] = D_801F43E0[b][j];
                D_801F43E0[b][j] = t;
            }
        }
    }
}

/* Sort the stock into a list for each level. */
void elemFillMakeLists(void) {
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        u16 v = elemOnLine(i);

        if ((u16)(v - 1) < 0x7F) {
            s32 k = D_801F4350[(s16)v].level - 1;

            if (k >= 0) {
                D_801F43E0[k][D_801F4400[k]] = i;
                D_801F4400[k]++;
            }
        }
    }
}

/* Find an element that fits slot level b, searching neighbouring levels if c is set. */
s16 elemFillFind(s16 a, s16 b, s16 c) {
    s32 d = 0;
    s32 n = d;
    s32 idx = b;
    s32 i, k;
    s16 v;

    do {
        for (i = 0; i < D_801F4400[idx]; i++) {
            v = elemOnLine(D_801F43E0[idx][i]);
            if (elemCanUse(a, v) != 0 && elemFitsLevel(v, b) != 0) {
                k = 5;
                if (!(D_801F4350[v].flags & 0x30)) {
                    k = 1;
                }
                if (elemCountOnLine(D_801F43E0[idx][i]) >= k && elemCountInGrid(a, v) < 2) {
                    return v;
                }
            }
        }
        if (c == 0) {
            break;
        }
        do {
            if (d == 0) {
                d = 1;
                n += d;
            } else if (d == 1) {
                d = -1;
            } else if (d == -1) {
                d = 1;
                n += d;
            }
            idx = b + d * n;
            if (idx >= 0 && idx < 8) {
                break;
            }
            if (n >= 9) {
                return 0;
            }
        } while (1);
    } while (1);
    return 0;
}

/* Fill the empty slots of level lv; f: also with elements of other levels. */
s32 elemFillLevel(s16 a, s16 lv, s16 f) {
    s32 n = 0;
    s32 i, j, k;
    s16 r;
    u16 *p, *q;

    elemLevel(r);
    elemLevelsUp(r);
    p = D_8006EBC8.chars[a].h30;
    q = D_8006EBC8.chars[a].h40;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((p[i] >> j) & 1) {
                if (!(q[n] & 0x4000) && i == lv && !(q[n] & 0x3FFF)) {
                    ((void (*)(s32, s32))elemFillSort)(a, i); /* called as if their arguments were s32 */
                    r = ((s16 (*)(s32, s32, s16))elemFillFind)(a, i, f);
                    if (r != 0) {
                        q[n] |= r;
                        if (!(D_801F4350[r].flags & 0x30)) {
                            func_800DD68C(r);
                        } else {
                            for (k = 0; k < 5; k++) {
                                if (func_800DD68C(r) == 0) {
                                    break;
                                }
                            }
                            func_800DCADC(a, n, k);
                        }
                    }
                }
                n++;
            }
        }
    }
    return 0;
}

/* Fill the grid of the character on this page; a == 0: empty it first. High levels go first, and
 * elements of other levels only get what is left. */
void elemFillCharacter(s32 a) {
    s32 i, n;

    for (i = 0; i < 8; i++) {
        D_801F43E0[i] = func_8003D8F4(0x100, 0, 6);
        D_801F4400[i] = 0;
    }
    n = D_8006EBC8.b2DE4[D_801F4100.w14];
    if (a == 0) {
        elemTakeAll(n);
        D_801F4100.count = func_800DD534(1, n, D_801F4354, D_801F4350, D_801F4358);
    }
    elemFillMakeLists();
    for (i = 7; i >= 0; i--) {
        elemFillLevel(n, i, 0);
    }
    for (i = 7; i >= 0; i--) {
        elemFillLevel(n, i, 1);
    }
    for (i = 0; i < 8; i++) {
        func_8003D504(D_801F43E0[i]);
    }
    menuPlaySound(0x17);
}

/* The same for the whole party: each level goes around all three members, so that they share. */
void elemFillParty(s32 a) {
    s32 i, j, c;

    for (i = 0; i < 8; i++) {
        D_801F43E0[i] = func_8003D8F4(0x100, 0, 6);
        D_801F4400[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        c = D_8006EBC8.b2DE4[i];
        if (a == 0 && c != 0xFF) {
            elemTakeAll(c);
        }
    }
    c = D_8006EBC8.b2DE4[0];
    D_801F4100.count = func_800DD534(1, c, D_801F4354, D_801F4350, D_801F4358);
    elemFillMakeLists();
    for (i = 7; i >= 0; i--) {
        for (j = 0; j < 3; j++) {
            c = D_8006EBC8.b2DE4[j];
            if (c != 0xFF) {
                elemFillLevel(c, i, 0);
            }
        }
    }
    for (i = 7; i >= 0; i--) {
        for (j = 0; j < 3; j++) {
            c = D_8006EBC8.b2DE4[j];
            if (c != 0xFF) {
                elemFillLevel(c, i, 1);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        func_8003D504(D_801F43E0[i]);
    }
    menuPlaySound(0x17);
}

/* Put the first three letters of Razzly's name before "-Star", "-Heart" or "-Flower", so these
 * elements follow the name that the player chose. */
void elemRazzlyName(u8 *s) {
    u8 a[8];
    u8 b[0x18];
    u8 c[0x20];

    do {
        a[0] = 0x81;
        a[1] = 0;
        strcpy(b, D_8006EBC8.names[0xD].b);
        b[3] = 0;
        strcpy(c, a);
    } while (0);
    strcat(c, b);
    strcat(c, s);
    strcpy(s, c);
}

/* Show the list on the right again: only that part is drawn for some frames. */
void elemShowList(void) {
    D_801F4100.w20 = 0xB;
    D_801F32AC = 1;
    D_801F32A8 = 0;
    setRECT(&D_8007EE88[0].draw.clip, 0xFA, 0, 0x106, 0x1C0);
    setRECT(&D_8007EE88[1].draw.clip, 0xFA, 0, 0x106, 0x1C0);
    D_801F4100.w58 = 1;
    D_801F4100.w5C = 1;
    D_801F4100.w60 = 5;
}

/* Do elemShowList after three frames. */
void elemShowListLater(void) {
    D_801F32E4 = 3;
    D_801F32E0 = 1;
}

/* ... count them. */
void elemShowListCount(void) {
    if (D_801F32E0 != 0) {
        if (D_801F32E4 == 0) {
            D_801F32E0 = 0;
            elemShowList();
        } else {
            D_801F32E4--;
        }
    }
}

/* The next level that has slots, from a0 down (a1 == 0) or up, around the end. */
s32 elemNextLevel(s32 a0, s32 a1) {
    switch (a1) {
    case 0:
        while (1) {
            if (func_800DD798(D_801F4100.w14, a0, D_801F43B0) != 0)
                return a0;
            if (--a0 < 0)
                a0 = 7;
        }
    case 1:
        while (1) {
            if (func_800DD798(D_801F4100.w14, a0, D_801F43B0) != 0)
                return a0;
            if (++a0 >= 8)
                a0 = 0;
        }
    }
    return a0;
}

/* Go to level a0 of the grid; a1: direction to turn the page. */
void elemGoToLevel(s32 a0, s32 a1) {
    s32 old = D_801F43D0;

    D_801F43D0 = a0;
    if (a0 != old) {
        D_801F32D0 = 1;
        D_801F32D4 = a1;
        menuPlaySound(0xC);
    } else {
        func_800DD798(D_801F4100.w14, a0, D_801F4390);
        menuPlaySound(1);
        D_801F32E8 = 1;
    }
    D_801F4100.w58 = 1;
    D_801F4100.w5C = 1;
    D_801F4100.w60 = 2;
    D_801F4100.w24 = 0;
}

const u8 D_801F2408[4] = "%d\0\n"; /* text goes on after the terminator */

/* Draw the element list of the open character's grid column. */
void elemDrawLevel(void) {
    u8 lv[0x10];
    u8 name[0x70];
    s32 i, j, kind, x, y, pos, x2, y2, col, id, w, diff, cx, n, tens, ones, flags, k, yo, lvl, c, r, kk;
    Menu *p;

    if (D_801F32A8 == 0) {
        return;
    }
    if (menuFirstMember() == -1) {
        menuDrawPart(0x14, 0x195, D_801F4000[0], func_80022238(0, 4) + 0x7C, D_8007EE0C + 5, 0, 0x808080);
        menuDrawPart(0xC6, 0x195, D_801F4000[0], func_80022238(0, 5) + 0x7C, D_8007EE0C + 5, 0, 0x808080);
    }
    if (D_801F4100.w14 == 0) {
        menuDrawPortrait(3, 0x10, 0, D_8007EE0C + 0xA, 0x404040);
    } else if (D_801F4100.w14 >= 0) {
        if (D_801F4100.w14 < 3) {
            menuDrawPortrait(D_801F4100.w14, 0x10, 0, D_8007EE0C + 0xA, 0x404040);
        }
    }
    func_80029684(lv, D_801F2408, D_801F43D0 + 1);
    menuDrawPart(D_801F32F4, D_801F32F8, D_801F4000[0], 0x38, D_8007EE0C + 5, 0, 0x808080);
    menuDrawDigitsWhite(D_801F32F4 + 0x5C, D_801F32F8 - 2, lv, D_8007EE0C + 5);
    elemDrawSmallGrid(D_801F32F4 + 0x28, D_801F32F8 + 0x12, D_801F43D0, D_801F43C8, D_8007EE0C + 5);
    for (i = 0; i < 11; i++) {
        kind = 0;
        yo = i * 24 + 0xF;
        x = D_801F32F4 + 0xC + D_801F32CC;
        y = D_801F32F8 + yo + 0x6E;
        y2 = D_801F32F8 + yo + 0x73;
        r = func_800DD878(D_801F4100.w14, D_801F43D0, i);
        do { /* FAKE: scheduling barrier */
        } while (0);
        kk = D_801F4100.page;
        x2 = x + 0x18;
        col = 0x909090;
        pos = r;
        if (i == D_801F4100.w30[kk] && D_801F32BC == 0) {
            col = 0x7A6AA5;
        }
        id = D_801F4390[i];
        if (id == 0) {
            menuDrawLineFrame(x, y, D_8007EE0C + 5);
        }
        if (id > 0) {
            if (D_801F32C4 && elemFitsLevel(elemUnderCursor(), D_801F43D0) == 0) {
                col = 0x404041;
            }
            if (D_801F330C && elemFitsLevel(id, D_801F3310) == 0) {
                col = 0x404041;
            }
            if (D_801F4350[D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h40[pos] & 0x3FFF].flags & 0x200) {
                col = 0x404041;
            }
            if (D_801F32D0 == 0 && D_801F4100.w24 >= i) {
                strcpy(name, menuArchiveText(4, id));
                if (id >= 0xC7 && id <= 0xC9) {
                    elemRazzlyName(name);
                }
                w = menuNameWidth(name);
                lvl = D_801F4350[id].level - 1;
                diff = D_801F43D0 - lvl;
                if (id == 0xEE) {
                    diff = 0;
                }
                if (diff) {
                    k = 1;
                    if (diff < 0) {
                        k = 2;
                    }
                    w += 0x10;
                    cx = x2 + (0x80 - w) / 2;
                    cx += w;
                    menuDrawPart(cx - 0x10, y2, D_801F409C, k, D_8007EE0C + 5, 0, col);
                    menuDrawPart(cx - 8, y2, D_801F409C, (diff >= 0) ? (diff + 2) : (-diff + 2), D_8007EE0C + 5, 0, col);
                }
                if ((D_801F4350[id].flags & 0x30) == 0x10) {
                    n = func_800DCA94(D_8006EBC8.b2DE4[D_801F4100.w14], pos);
                    tens = n / 10;
                    ones = n - tens * 10;
                    menuDrawPart(x2 + 0x80, y2, D_801F409C, 0xA, D_8007EE0C + 4, 0, col);
                    if (tens) {
                        menuDrawPart(x2 + 0x88, y2, D_801F409C, tens + 0xB, D_8007EE0C + 4, 0, col);
                    }
                    menuDrawPart(x2 + 0x90, y2, D_801F409C, ones + 0xB, D_8007EE0C + 4, 0, col);
                }
                menuDrawName(name, x2 + (0x80 - w) / 2, y2, col);
            }
            if (D_801F4350[id].flags & 0x200) {
                flags = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].element;
            } else {
                flags = D_801F4350[id].color;
            }
            for (j = 2; j < 8; j++) {
                if ((flags >> j) & 1) {
                    kind = j - 2;
                }
            }
            if ((flags & 0xFC) == 0xFC) {
                kind = 7;
            }
            c = col;
            if (c == 0x7A6AA5) { /* FAKE: both arms give the same color */
                c = 0x808080;
            } else {
                c = 0x808080;
            }
            menuDrawPart(x, y, D_801F4000[kind + 1], 3, D_8007EE0C + 5, 0, c);
        }
    }
    if (D_801F4100.w24 < 11) {
        D_801F4100.w24++;
    }
    p = &D_801F4100;
    do { /* FAKE: scheduling barrier */
    } while (0);
    if (p->page && D_801F32BC == 0 && D_801F32D0 == 0) {
        if (D_801F330C) {
            menuDrawCursorLeft(D_801F32EC - 0x2A, D_801F32F0 + p->w30[1] * 24 + 0x7C, 1, D_8007EE0C + 4);
            if (D_801F43D0 == D_801F3310) {
                menuDrawCursorFaint(D_801F32EC - 0x30, D_801F32F0 + p->w30[2] * 24 + 0x82, 1, D_8007EE0C + 4);
            }
        } else {
            menuDrawCursorLeft(D_801F32EC - 0x30, D_801F32F0 + p->w30[1] * 24 + 0x82, 1, D_8007EE0C + 4);
        }
    }
}

static __inline__ s32 wd(s32 w) {
    return w + 0x10;
}

/* Draw the element page: the grid, the stock, and the text about the element. */
void elemDraw(void) {
    u8 buf[8];
    u8 name[0x20];
    u8 num[0x20];
    u8 tmp[0x90];
    s32 j2, c2, w2, w4, lvl, f2, f3, k2, i, j, kind, x, y, col, c, idx, y2, px, py, eid, id, n, lv, flags, k, d;
    u8 *s3;

    if (D_801F36C8 > 0x40000) {
        D_801F36C8 = 0;
    } else {
        D_801F36C8 += 0x3000;
    }
    if (D_801F32AC != 0) {
        menuDrawPart(D_801F32EC, D_801F32F0, D_801F4000[0], 0x35, D_8007EE0C + 5, 0, 0x808080);
        for (i = 0; i < 11; i++) {
            kind = 0;
            x = D_801F32EC + 0x30;
            y2 = i * 24 + 0x16;
            y = D_801F32F0 + i * 24 + 0x14;
            col = 0x909090;
            if (D_801F4100.w28 + i >= D_801F4100.count) {
                break;
            }
            if (i == D_801F4100.w30[0] && D_801F32C0 == 0) {
                col = 0x7A6AA5;
            }
            if (D_801F4100.w28 + i < 2) {
                s32 ya = i * 24 + 0xF;

                idx = D_801F4100.w28 + i;
                menuDrawLineFrame(D_801F32EC + 0x16, D_801F32F0 + ya, D_8007EE0C + 5);
                if (D_801F4100.w28 + i == 0 || D_801F3318 != 0) {
                    if (D_801F32C0 != 0 || D_801F32C8 != 0) {
                        col = 0x404040;
                    }
                }
                if (D_801F3318 != 0) {
                    menuDrawText(D_801F36A0[idx], x + (0x80 - menuTextWidth(D_801F36A0[idx])) / 2, y, col);
                } else {
                    menuDrawText(D_801F3678[idx], x + (0x80 - menuTextWidth(D_801F3678[idx])) / 2, y, col);
                }
                if (D_801F32C0 == 0) {
                    s32 h = D_801F36C8 >> 16;

                    if (D_801F3318 != 0) {
                        s32 o = h - 0x22;

                        menuDrawPart(D_801F32EC - o, D_801F32F0 + y2, D_801F4000[7], 3, D_8007EE0C + 4, 0, 0x808080);
                    } else {
                        s32 o = h + 0xBE;

                        menuDrawPart(D_801F32EC + o, D_801F32F0 + y2, D_801F4000[7], 1, D_8007EE0C + 4, 0, 0x808080);
                    }
                }
            } else {
                id = elemOnLine(D_801F4100.w28 + i);
                if (id > 0) {
                    if (elemCanUse(D_8006EBC8.b2DE4[D_801F4100.w14], id) == 0) {
                        col = 0x404041;
                    }
                    if (D_801F32C8 != 0 && D_801F330C == 0 && elemFitsLevel(id, D_801F43D0) == 0) {
                        col = 0x404041;
                    }
                    if (elemHighestLevel(D_8006EBC8.b2DE4[D_801F4100.w14]) < elemLevel(id) - elemLevelsUp(id)) {
                        col = 0x404041;
                    }
                    if (elemLowestLevel(D_8006EBC8.b2DE4[D_801F4100.w14]) > elemLevel(id) + elemLevelsUp(id)) {
                        col = 0x404041;
                    }
                    func_80029684(buf, D_801F23C0, elemCountOnLine(D_801F4100.w28 + i));
                    menuDrawFontDigits(x + 0x98, y, buf, (s32)(D_8007EE0C + 5), col);
                    strcpy(name, menuArchiveText(4, id));
                    if (id >= 0xC7 && id <= 0xC9) {
                        elemRazzlyName(name);
                    }
                    w2 = menuNameWidth(name);
                    menuDrawName(name, x + (0x80 - w2) / 2, y, col);
                    flags = D_801F4350[id].color;
                    for (j = 2; j < 8; j++) {
                        if ((flags >> j) & 1) {
                            kind = j - 2;
                        }
                    }
                    if ((flags & 0xFC) == 0xFC) {
                        kind = 7;
                    }
                    c = col;
                    if (c == 0x7A6AA5) { /* FAKE: both arms give the same color */
                        c = 0x808080;
                    } else {
                        c = 0x808080;
                    }
                    {
                        s32 yb = i * 24 + 0xF;

                        menuDrawPart(D_801F32EC + 0x16, D_801F32F0 + yb, D_801F4000[kind + 1], 3, D_8007EE0C + 5, 0, c);
                    }
                }
            }
        }
        px = D_801F32FC + 8;
        py = D_801F3300 + 8;
        if (D_801F4100.page == 0) {
            eid = elemUnderCursor();
        } else {
            eid = D_801F4390[D_801F4100.w30[D_801F4100.page]];
        }
        if (D_801F3304 != 0) {
            eid = D_801F4390[D_801F4100.w30[1]];
        }
        if (D_801F4100.frames >= 0x1A && D_801F4100.w58 == 0 && D_801F4100.page == 0 && (D_801F3308 != 0 || D_801F4100.w28 + D_801F4100.w30[0] < 2)) {
            if (D_801F4100.w20 >= 0xF) {
                if (D_801F3308 == 0) {
                    k = D_801F3318 * 2 + D_801F4100.w28 + D_801F4100.w30[0];
                } else {
                    k = D_801F3308 + 3;
                }
                if (D_801F3308 == 1) {
                    menuDrawText(menuMessage(D_800E6968, 0x86), px, py, 0x808080);
                } else if (D_801F3308 == 4) {
                    menuDrawText(menuMessage(D_800E6968, 0x4D), px, py, 0x808080);
                } else if (D_801F3308 == 2 || D_801F3308 == 3) {
                    if (D_8006EBC8.b2DE4[D_801F4100.w14] == 0 && (D_8006EBC8.chars[0].element & 0x10)) {
                        menuDrawText(D_801F23B4, px + 0x14, py, 0x808080);
                        menuDrawText(menuMessage(D_800E6968, 0x4B), px + wd(menuTextWidth(D_801F23B4)), py, 0x808080);
                    } else {
                        u8 *nm = D_8006EBC8.names[D_8006EBC8.b2DE4[D_801F4100.w14]].b;

                        menuDrawName(nm, px + 0x14, py, 0x808080);
                        menuDrawText(menuMessage(D_800E6968, 0x4B), px + wd(menuNameWidth(nm)), py, 0x808080);
                    }
                    if (menuFirstMember() != -1) {
                        menuDrawText(menuMessage(D_800E6968, 0x4C), px + 0x14, py + 0x24, 0x404040);
                    } else {
                        menuDrawText(menuMessage(D_800E6968, 0x4C), px + 0x14, py + 0x24, 0x808080);
                    }
                } else {
                    menuDrawText(menuMessage(D_800E6968, k + 0x47), px, py, 0x808080);
                }
            }
        } else if (eid > 0) {
            menuDrawName(menuArchiveText(2, eid * 3 + 1), px, py + 0x24, 0x808080);
            menuDrawName(menuArchiveText(2, eid * 3 + 2), px, py + 0x36, 0x808080);
            if (D_801F4350[eid].flags < 0) {
                f2 = D_801F4350[eid].color;
                for (j2 = 2; j2 < 8; j2++) {
                    if ((f2 >> j2) & 1) {
                        lv = j2 - 2;
                    }
                }
                if ((f2 & 0xFC) == 0xFC) {
                    lv = 7;
                }
                menuDrawText(menuMessage(D_800E6968, 0xA4), px, py + 0x12, 0x808080);
                s3 = menuMessage(D_800E6968, lv + 0xA5);
                w4 = menuTextWidth(menuMessage(D_800E6968, 0xA4));
                menuDrawText(s3, px + w4, py + 0x12, 0x808080);
            } else if (D_801F4350[eid].flags & 0x10) {
                menuDrawText(menuMessage(D_800E6968, 0xA3), px, py + 0x12, 0x808080);
            }
            if (eid == 0xEE) {
                lvl = 5;
            } else {
                lvl = D_801F4350[eid].level;
            }
            menuDrawText(D_801F23C4, px, py, 0x808080);
            func_80029684(num, D_801F23C8, lvl);
            menuDrawFontDigits(px + 0x20, py, num, (s32)(D_8007EE0C + 5), 0x808080);
            menuDrawPart(px + 0x34, py - 2, D_801F409C, 1, D_8007EE0C + 5, 0, 0x808080);
            menuDrawPart(px + 0x34, py + 4, D_801F409C, 2, D_8007EE0C + 5, 0, 0x808080);
            func_80029684(num, D_801F23C8, D_801F4350[eid].range & 0xF);
            menuDrawFontDigits(px + 0x3C, py, num, (s32)(D_8007EE0C + 5), 0x808080);
            px = D_801F32FC + 0x5C;
            f3 = D_801F4350[eid].target;
            if (f3 & 4) {
                menuDrawText(menuMessage(D_800E6968, 0xA1), px, py, 0x808080);
            } else if ((f3 & 0xC0) == 0xC0) {
                if (f3 & 0x10) {
                    menuDrawText(menuMessage(D_800E6968, 0x9F), px, py, 0x808080);
                } else {
                    menuDrawText(menuMessage(D_800E6968, 0xA0), px, py, 0x808080);
                }
            } else if (f3 & 0x80) {
                if (f3 & 0x10) {
                    menuDrawText(menuMessage(D_800E6968, 0x9B), px, py, 0x808080);
                } else {
                    menuDrawText(menuMessage(D_800E6968, 0x9D), px, py, 0x808080);
                }
            } else {
                if (f3 & 0x10) {
                    menuDrawText(menuMessage(D_800E6968, 0x9C), px, py, 0x808080);
                } else {
                    menuDrawText(menuMessage(D_800E6968, 0x9E), px, py, 0x808080);
                }
            }
        }
        n = D_801F4100.count;
        if (n < 11) {
            n = 11;
        }
        d = D_801F36CC >> 16;
        if (D_801F4100.w28 > 0) {
            s32 yb = D_801F32F0;
            s32 o = d - 8;

            menuDrawPart(D_801F32EC + 0xE8, yb - o, D_801F4000[7], 5, D_8007EE0C + 4, 0, 0x808080);
        }
        if (D_801F4100.w28 < n - 11) {
            s32 yb = D_801F32F0;
            s32 o = d + 0x11C;

            menuDrawPart(D_801F32EC + 0xE8, yb + o, D_801F4000[7], 7, D_8007EE0C + 4, 0, 0x808080);
        }
        if (D_801F36CC > 0x40000) {
            D_801F36CC = 0;
        } else {
            D_801F36CC += 0x3000;
        }
        if (D_801F4100.w20 < 11) {
            k2 = D_801F4100.w20;
            if (func_800DC63C() == 1) {
                k2 = 0;
            }
            if (func_800DC63C() == 2) {
                k2 = 10;
            }
            elemOnLine(D_801F4100.w28 + k2);
            if (func_800DC684(tmp) == 0) {
                D_801F4100.w20 = 11;
            } else {
                D_801F4100.w20++;
            }
        } else if (D_801F4100.w20 < 0xF) {
            if (D_801F4100.w58 != 0 && D_801F4100.page == 0) {
            } else if (D_801F4100.frames >= 0x1A && D_801F4100.w58 == 0 && D_801F4100.page == 0 && (D_801F3308 != 0 || D_801F4100.w28 + D_801F4100.w30[0] < 2)) {
            } else if (D_801F4100.page == 0) {
                elemUnderCursor();
            }
            D_801F4100.w20++;
        }
        if (D_801F3308 != 0) {
            switch (D_801F3308) {
            case 1:
                menuDrawCursor(D_801F32FC + 0x10, D_801F3300 + D_801F4100.w30[3] * 18 + 0x1E, 1, D_8007EE0C + 4);
                menuDrawCursor(D_801F32EC - 2, D_801F32F0 + D_801F4100.w30[0] * 24 + 0x14, 0, D_8007EE0C + 4);
                break;
            case 2:
            case 3:
                menuDrawCursor(D_801F32FC + 4, D_801F3300 + D_801F4100.w30[3] * 36 + 8, 1, D_8007EE0C + 4);
                menuDrawCursor(D_801F32EC - 2, D_801F32F0 + D_801F4100.w30[0] * 24 + 0x14, 0, D_8007EE0C + 4);
                break;
            case 4:
                menuDrawCursor(D_801F32FC + 4, D_801F3300 + D_801F4100.w30[3] * 18 + 0x1E, 1, D_8007EE0C + 4);
                menuDrawCursor(D_801F32EC - 2, D_801F32F0 + D_801F4100.w30[0] * 24 + 0x14, 0, D_8007EE0C + 4);
                break;
            }
        } else if ((D_801F4100.page == 0 && D_801F32C0 == 0) || D_801F32C4 != 0) {
            menuDrawCursor(D_801F32EC - 2, D_801F32F0 + D_801F4100.w30[0] * 24 + 0x14, 1, D_8007EE0C + 4);
        }
        menuDrawPart(D_801F32FC, D_801F3300, D_801F4000[0], 0x36, D_8007EE0C + 5, 0, 0x808080);
    }
    c2 = 0x808080;
    if (D_801F4100.page != 0 || D_801F32C0 != 0 || D_801F32D0 != 0 || D_801F4100.w58 != 0) {
        c2 = 0x404040;
    }
    menuDrawPart(D_801F32EC + 0x84, D_801F32F0 + 0x11C, D_801F4000[0], func_80022238(0, 3) + 0x7C, D_8007EE0C + 5, 0, c2);
    menuDrawPart(D_801F32EC, D_801F32F0, D_801F4000[0], 0x68, D_8007EE0C + 5, 0, c2);
}

/* Draw the side column of the element page. */
void elemDrawColumn(void) {
    menuDrawColumn(0, D_8007EE0C + 5, 1, 3);
}

/* Element allocation page: grid and list cursors, page turning, placing, swapping and removing Elements. */
s32 elemPage(void) {
    s32 i, j, n, k, a, b, item, id, lo, hi, tmp, cnt;
    u16 *p;

    D_801F4100.frames++;
    elemShowListCount();
    if (D_801F32D0 != 0) {
        PAD.pressed = PAD.held = PAD.repeat = 0;
        if (D_801F4100.page != 0) {
            switch (D_801F32D4) {
            case 1:
                if (D_801F32CC < -D_801F32DC) {
                    D_801F32CC = D_801F32DC;
                    for (j = 0; j < 11; j++) {
                        D_801F4390[j] = D_801F43B0[j];
                    }
                    D_801F32D4 = 2;
                } else {
                    D_801F32CC -= D_801F32D8;
                }
                break;
            case 0:
                if (D_801F32CC > D_801F32DC) {
                    D_801F32CC = -D_801F32DC;
                    for (j = 0; j < 11; j++) {
                        D_801F4390[j] = D_801F43B0[j];
                    }
                    D_801F32D4 = 3;
                } else {
                    D_801F32CC += D_801F32D8;
                }
                break;
            case 2:
                if (D_801F32CC <= 0) {
                    D_801F32CC = 0;
                    D_801F32D0 = 0;
                    for (j = 0; j < 11; j++) {
                        D_801F4390[j] = D_801F43B0[j];
                    }
                } else {
                    D_801F32CC -= D_801F32D8;
                }
                elemShowListLater();
                break;
            case 3:
                if (D_801F32CC >= 0) {
                    D_801F32CC = 0;
                    D_801F32D0 = 0;
                    for (j = 0; j < 11; j++) {
                        D_801F4390[j] = D_801F43B0[j];
                    }
                } else {
                    D_801F32CC += D_801F32D8;
                }
                elemShowListLater();
                break;
            }
        }
    }
    if (D_801F4100.frames >= 4) {
        SetDispMask(1);
    }
    if (D_801F4100.frames == 3 || D_801F4100.frames == 26) {
        if (D_801F4100.frames == 26) {
            D_801F4100.w20 = 11;
        }
        D_801F32AC = 1;
        D_801F32A8 = 0;
        {
            DrawBuffer *r0 = &D_8007EE88[0];
            DrawBuffer *r1 = &D_8007EE88[1];

            r0->draw.clip.x = 0xFA;
            r0->draw.clip.y = 0;
            r0->draw.clip.w = 0x106;
            r0->draw.clip.h = 0x1C0;
            r1->draw.clip.x = 0xFA;
            r1->draw.clip.y = 0;
            r1->draw.clip.w = 0x106;
            r1->draw.clip.h = 0x1C0;
        }
    }
    if (D_801F4100.frames == 14) {
        D_801F32AC = 0;
        D_801F32A8 = 1;
        {
            DrawBuffer *r0 = &D_8007EE88[0];
            DrawBuffer *r1 = &D_8007EE88[1];

            r0->draw.clip.x = 0;
            r0->draw.clip.y = 0;
            r0->draw.clip.w = D_801F32EC;
            r0->draw.clip.h = 0x1C0;
            r1->draw.clip.x = 0;
            r1->draw.clip.y = 0;
            r1->draw.clip.w = D_801F32EC;
            r1->draw.clip.h = 0x1C0;
        }
    }
    if (D_801F4100.w58 != 0) {
        if (D_801F4100.w60 == 0) {
            D_801F4100.w58 = 0;
            D_801F4100.page = D_801F4100.w5C;
            D_801F3304 = 0;
            switch (D_801F4100.page) {
            case 0:
                D_801F32AC = 1;
                D_801F32A8 = 0;
                D_801F32C0 = 0;
                {
                    DrawBuffer *r0 = &D_8007EE88[0];
                    DrawBuffer *r1 = &D_8007EE88[1];

                    r0->draw.clip.x = 0xFA;
                    r0->draw.clip.y = 0;
                    r0->draw.clip.w = 0x106;
                    r0->draw.clip.h = 0x1C0;
                    r1->draw.clip.x = 0xFA;
                    r1->draw.clip.y = 0;
                    r1->draw.clip.w = 0x106;
                    r1->draw.clip.h = 0x1C0;
                }
                if (D_801F4100.w20 != 0) {
                    D_801F4100.w20 = 11;
                }
                break;
            case 1:
                D_801F32AC = 0;
                D_801F32A8 = 1;
                D_801F32BC = 0;
                {
                    DrawBuffer *r0 = &D_8007EE88[0];
                    DrawBuffer *r1 = &D_8007EE88[1];

                    r0->draw.clip.x = D_801F32F4 + 3;
                    r0->draw.clip.y = D_801F32F4 + 8;
                    r0->draw.clip.w = 0xDA;
                    r0->draw.clip.h = 0x185;
                    r1->draw.clip.x = D_801F32F4 + 3;
                    r1->draw.clip.y = D_801F32F4 + 8;
                    r1->draw.clip.w = 0xDA;
                    r1->draw.clip.h = 0x185;
                }
                if (D_801F32E8 != 0) {
                    D_801F32E8 = 0;
                    elemShowListLater();
                }
                if (D_801F32D0 != 0) {
                    while (D_801F43B0[D_801F4100.w30[D_801F4100.page]] < 0) {
                        D_801F4100.w30[D_801F4100.page]++;
                        if (D_801F4100.w30[D_801F4100.page] >= 11) {
                            D_801F4100.w30[D_801F4100.page] = 0;
                        }
                    }
                } else {
                    while (D_801F4390[D_801F4100.w30[D_801F4100.page]] < 0) {
                        D_801F4100.w30[D_801F4100.page]++;
                        if (D_801F4100.w30[D_801F4100.page] >= 11) {
                            D_801F4100.w30[D_801F4100.page] = 0;
                        }
                    }
                }
                break;
            }
        } else {
            D_801F4100.w60--;
        }
    }
    if (D_801F3320 != 0) {
        if (D_801F331C == 0) {
            if (D_801F32A8 != 0) {
                D_801F32AC = 1;
                D_801F32A8 = 0;
                {
                    DrawBuffer *r0 = &D_8007EE88[0];
                    DrawBuffer *r1 = &D_8007EE88[1];

                    r0->draw.clip.x = 0xFA;
                    r0->draw.clip.y = 0;
                    r0->draw.clip.w = 0x106;
                    r0->draw.clip.h = 0x1C0;
                    r1->draw.clip.x = 0xFA;
                    r1->draw.clip.y = 0;
                    r1->draw.clip.w = 0x106;
                    r1->draw.clip.h = 0x1C0;
                }
            } else {
                D_801F32AC = 0;
                D_801F32A8 = 1;
                {
                    DrawBuffer *r0 = &D_8007EE88[0];
                    DrawBuffer *r1 = &D_8007EE88[1];

                    r0->draw.clip.x = 0;
                    r0->draw.clip.y = 0;
                    r0->draw.clip.w = 0xFA;
                    r0->draw.clip.h = 0x1C0;
                    r1->draw.clip.x = 0;
                    r1->draw.clip.y = 0;
                    r1->draw.clip.w = 0xFA;
                    r1->draw.clip.h = 0x1C0;
                }
            }
            D_801F331C = 1;
        } else {
            D_801F331C--;
        }
    }
    switch (D_801F4100.page) {
    case 0:
        switch (D_801F3308) {
        case 1:
            if (PAD.repeat & (PAD_UP | PAD_DOWN)) {
                menuPlaySound(1);
                D_801F4100.w30[3] = (D_801F4100.w30[3] + 1) & 1;
            }
            if (PAD.pressed & PAD_OK) {
                D_801F3308 = 0;
                if (D_801F4100.w30[3] == 0) {
                    elemTakeAll(D_8006EBC8.b2DE4[D_801F4100.w14]);
                    D_801F32C8 = 0;
                    D_801F32C4 = 0;
                    func_800DC624();
                    D_801F4100.w20 = 0;
                    D_801F4100.w24 = 0;
                    D_801F4100.w28 = 0;
                    func_800DD798(D_801F4100.w14, D_801F43D0, D_801F43B0);
                    func_800DD798(D_801F4100.w14, D_801F43D0, D_801F4390);
                    D_801F4100.count = func_800DD534(1, D_8006EBC8.b2DE4[D_801F4100.w14], D_801F4354, D_801F4350, D_801F4358);
                    D_801F4100.frames = 0;
                    menuPlaySound(23);
                } else {
                    D_801F4100.w20 = 11;
                }
                goto draw;
            }
            break;
        case 2:
        case 3:
            if (PAD.repeat & PAD_UP) {
                menuPlaySound(1);
                D_801F4100.w30[3]--;
                if (D_801F4100.w30[3] < 0) {
                    D_801F4100.w30[3] = 1;
                }
            }
            if (PAD.repeat & PAD_DOWN) {
                menuPlaySound(1);
                D_801F4100.w30[3]++;
                if (D_801F4100.w30[3] >= 2) {
                    D_801F4100.w30[3] = 0;
                }
            }
            if (PAD.pressed & PAD_OK) {
                if (menuFirstMember() != -1 && D_801F4100.w30[3] == 1) {
                    menuPlaySound(24);
                    PAD.pressed = 0;
                } else {
                    menuPlaySound(1);
                    if (D_801F4100.w30[3] == 0 || D_801F4100.w30[3] == 1) {
                        if (D_801F4100.w30[3] == 0) {
                            elemFillCharacter(D_801F3308 - 2);
                        }
                        if (D_801F4100.w30[3] == 1) {
                            elemFillParty(D_801F3308 - 2);
                        }
                        D_801F32C8 = 0;
                        D_801F32C4 = 0;
                        func_800DC624();
                        D_801F4100.w20 = 0;
                        D_801F4100.w24 = 0;
                        D_801F4100.w28 = 0;
                        func_800DD798(D_801F4100.w14, D_801F43D0, D_801F43B0);
                        func_800DD798(D_801F4100.w14, D_801F43D0, D_801F4390);
                        D_801F4100.count = func_800DD534(1, D_8006EBC8.b2DE4[D_801F4100.w14], D_801F4354, D_801F4350, D_801F4358);
                        D_801F4100.frames = 0;
                    } else {
                        D_801F4100.w20 = 11;
                    }
                    D_801F3308 = 0;
                    goto draw;
                }
            }
            break;
        case 4:
            if (PAD.repeat & PAD_UP) {
                menuPlaySound(1);
                D_801F4100.w30[3]--;
                if (D_801F4100.w30[3] < 0) {
                    D_801F4100.w30[3] = 2;
                }
            }
            if (PAD.repeat & PAD_DOWN) {
                menuPlaySound(1);
                D_801F4100.w30[3]++;
                if (D_801F4100.w30[3] >= 3) {
                    D_801F4100.w30[3] = 0;
                }
            }
            if (PAD.pressed & PAD_CANCEL) {
                menuPlaySound(6);
                D_801F3308 = 0;
                PAD.pressed = 0;
                D_801F4100.w20 = 11;
                goto draw;
            } else if (PAD.pressed & PAD_OK) {
                menuPlaySound(1);
                func_800DCF40(D_801F4100.w30[3], D_8006EBC8.b2DE4[D_801F4100.w14], D_801F4350);
                D_801F32C8 = 0;
                D_801F32C4 = 0;
                func_800DC624();
                D_801F4100.w20 = 0;
                D_801F4100.w24 = 0;
                D_801F4100.w28 = 0;
                func_800DD798(D_801F4100.w14, D_801F43D0, D_801F43B0);
                func_800DD798(D_801F4100.w14, D_801F43D0, D_801F4390);
                D_801F4100.count = func_800DD534(1, D_8006EBC8.b2DE4[D_801F4100.w14], D_801F4354, D_801F4350, D_801F4358);
                D_801F4100.frames = 0;
                D_801F3308 = 0;
                menuPlaySound(8);
                goto draw;
            }
            break;
        }
        if (D_801F3308 == 0 && D_801F32D0 == 0 && D_801F4100.w58 == 0 && D_801F4100.frames >= 27) {
            n = D_801F4100.count;
            if (n < 11) {
                D_801F4100.last[D_801F4100.page] = n - 1;
                n = 11;
            } else {
                D_801F4100.last[D_801F4100.page] = 10;
            }
            if ((PAD.repeat & PAD_UP) && D_801F4100.w20 >= 13) {
                D_801F4100.w30[D_801F4100.page]--;
                D_801F4100.w20 = 11;
                menuPlaySound(1);
            }
            if ((PAD.repeat & PAD_DOWN) && D_801F4100.w20 >= 13) {
                D_801F4100.w30[D_801F4100.page]++;
                D_801F4100.w20 = 11;
                menuPlaySound(1);
            }
            if (D_801F4100.w30[D_801F4100.page] < 0) {
                D_801F4100.w30[D_801F4100.page] = 0;
                if (D_801F4100.w20 >= 10) {
                    D_801F4100.w28--;
                    if (D_801F4100.w28 >= 0) {
                        D_801F4100.w20 = 0;
                        func_800DC5B0();
                    } else {
                        D_801F4100.w28 = 0;
                    }
                }
            } else if (D_801F4100.w30[D_801F4100.page] > D_801F4100.last[D_801F4100.page]) {
                D_801F4100.w30[D_801F4100.page] = D_801F4100.last[D_801F4100.page];
                if (D_801F4100.w20 >= 10) {
                    D_801F4100.w28++;
                    if (D_801F4100.w28 <= n - 11) {
                        D_801F4100.w20 = 0;
                        func_800DC4FC();
                    } else {
                        D_801F4100.w28 = n - 11;
                    }
                }
            }
            if (D_801F4100.w28 < 0) {
                D_801F4100.w28 = 0;
            } else if (D_801F4100.w28 > n - 11) {
                D_801F4100.w28 = n - 11;
            }
            if ((PAD.repeat & PAD_LEFT) && D_801F4100.w20 >= 13) {
                if (D_801F3318 == 0) {
                    if (D_801F32C4 == 0) {
                        D_801F32C0 = 1;
                    } else {
                        D_801F32C0 = 0;
                    }
                    if (D_801F32C8 != 0) {
                        D_801F3314 = elemInHand();
                        D_801F4100.w30[2] = D_801F4100.w30[1];
                        D_801F330C = 1;
                        D_801F3310 = D_801F43D0;
                    }
                    elemGoToLevel(D_801F43D0, 0);
                } else {
                    D_801F3318 = 0;
                    D_801F4100.w20 = 11;
                    menuPlaySound(1);
                }
            }
            if ((PAD.repeat & PAD_RIGHT) && D_801F32C8 == 0 && D_801F4100.w20 >= 13) {
                if (D_801F3318 != 0) {
                    if (D_801F32C4 == 0) {
                        D_801F32C0 = 1;
                    } else {
                        D_801F32C0 = 0;
                    }
                    if (D_801F32C8 != 0) {
                        D_801F3314 = elemInHand();
                        D_801F4100.w30[2] = D_801F4100.w30[1];
                        D_801F330C = 1;
                        D_801F3310 = D_801F43D0;
                    }
                    elemGoToLevel(D_801F43D0, 0);
                    D_801F3318 = 0;
                } else {
                    D_801F3318 = 1;
                    D_801F4100.w20 = 11;
                    menuPlaySound(1);
                }
            }
        }
        break;
    case 1:
        if (D_801F4100.frames >= 27 && D_801F4100.w58 == 0) {
            if ((PAD.repeat & PAD_UP) && D_801F4100.w24 >= 11) {
                do { /* FAKE: only steers register allocation */
                    D_801F4100.w30[D_801F4100.page]--;
                    if (D_801F4100.w30[D_801F4100.page] < 0) {
                        D_801F4100.w30[D_801F4100.page] = 10;
                    }
                } while (D_801F4390[D_801F4100.w30[D_801F4100.page]] < 0);
                menuPlaySound(1);
                elemShowListLater();
            }
            if ((PAD.repeat & PAD_DOWN) && D_801F4100.w24 >= 11) {
                do { /* FAKE: only steers register allocation */
                    D_801F4100.w30[D_801F4100.page]++;
                    if (D_801F4100.w30[D_801F4100.page] >= 11) {
                        D_801F4100.w30[D_801F4100.page] = 0;
                    }
                } while (D_801F4390[D_801F4100.w30[D_801F4100.page]] < 0);
                menuPlaySound(1);
                elemShowListLater();
            }
            if ((PAD.repeat & PAD_LEFT) && D_801F32D0 == 0 && D_801F4100.w24 >= 11) {
                n = elemNextLevel(D_801F43D0 - 1, 0);
                if ((D_801F32C4 != 0 || D_801F32C8 != 0) && elemFitsLevel(elemInHand(), n) == 0) {
                    break;
                }
                if (D_801F43D0 < n && D_801F32C4 == 0) {
                    if (D_801F330C == 0) {
                        D_801F4100.w58 = 1;
                        D_801F4100.w5C = 0;
                        D_801F4100.w60 = 2;
                        D_801F4100.w20 = 11;
                        menuPlaySound(1);
                        if (D_801F32C8 == 0) {
                            D_801F32BC = 1;
                        } else {
                            D_801F32BC = 0;
                        }
                        break;
                    }
                } else {
                    D_801F43D0 = n;
                }
                func_800DD798(D_801F4100.w14, D_801F43D0, D_801F43B0);
                D_801F32D0 = 1;
                D_801F32CC = 0;
                D_801F32D4 = 0;
                D_801F4100.w24 = 0;
                D_801F4100.w30[D_801F4100.page] = 0;
                do { /* FAKE: only steers register allocation */
                    D_801F4100.w30[D_801F4100.page]++;
                    if (D_801F4100.w30[D_801F4100.page] >= 11) {
                        D_801F4100.w30[D_801F4100.page] = 0;
                    }
                } while (D_801F43B0[D_801F4100.w30[D_801F4100.page]] < 0);
                menuPlaySound(12);
            }
            if ((PAD.repeat & PAD_RIGHT) && D_801F32D0 == 0 && D_801F4100.w24 >= 11) {
                n = elemNextLevel(D_801F43D0 + 1, 1);
                if ((D_801F32C4 != 0 || D_801F32C8 != 0) && elemFitsLevel(elemInHand(), n) == 0) {
                    break;
                }
                if (D_801F43D0 > n && D_801F32C4 == 0) {
                    if (D_801F330C == 0) {
                        D_801F4100.w58 = 1;
                        D_801F4100.w5C = 0;
                        D_801F4100.w60 = 2;
                        D_801F4100.w20 = 11;
                        menuPlaySound(1);
                        if (D_801F32C8 == 0) {
                            D_801F32BC = 1;
                        } else {
                            D_801F32BC = 0;
                        }
                        break;
                    }
                } else {
                    D_801F43D0 = n;
                }
                func_800DD798(D_801F4100.w14, D_801F43D0, D_801F43B0);
                D_801F32D0 = 1;
                D_801F32CC = 0;
                D_801F32D4 = 1;
                D_801F4100.w24 = 0;
                D_801F4100.w30[D_801F4100.page] = 0;
                do { /* FAKE: only steers register allocation */
                    D_801F4100.w30[D_801F4100.page]++;
                    if (D_801F4100.w30[D_801F4100.page] >= 11) {
                        D_801F4100.w30[D_801F4100.page] = 0;
                    }
                } while (D_801F43B0[D_801F4100.w30[D_801F4100.page]] < 0);
                menuPlaySound(12);
            }
        }
        break;
    }
    if ((PAD.pressed & 0x10) && D_801F4100.page == 0 && (PAD.held & 0xFFEF) == 0 && D_801F4100.frames >= 27 && D_801F3308 == 0) {
        menuPlaySound(1);
        D_801F3308 = 4;
        D_801F4100.w30[3] = 0;
        D_801F4100.w20 = 11;
    }
    if ((PAD.pressed & PAD_OK) && D_801F4100.w58 == 0 && D_801F32E0 == 0 && D_801F32D0 == 0 && D_801F4100.frames >= 27) {
        switch (D_801F4100.page) {
        case 0:
            if (D_801F4100.w20 < 11) {
                break;
            }
            if (D_801F32C8 != 0) {
                k = D_801F4100.w28 + D_801F4100.w30[0];
                if (k == 0 || (D_801F3318 != 0 && k < 2)) {
                    goto deny;
                }
                goto put;
            }
            if (elemUnderCursor() != 0) {
                hi = elemHighestLevel(D_8006EBC8.b2DE4[D_801F4100.w14]);
                lo = elemLowestLevel(D_8006EBC8.b2DE4[D_801F4100.w14]);
                id = elemUnderCursor();
                if (elemCanUse(D_8006EBC8.b2DE4[D_801F4100.w14], id) == 0) {
                    break;
                }
                if (hi < elemLevel(id) - elemLevelsUp(id)) {
                    break;
                }
                if (elemLevel(id) + elemLevelsUp(id) < lo) {
                    break;
                }
                n = elemLevel(id);
                if (n > hi) {
                    n = hi;
                }
                if (n < lo) {
                    n = lo;
                }
                func_800DD798(D_801F4100.w14, n, D_801F43B0);
                elemGoToLevel(n, 0);
                D_801F32C4 = 1;
            } else {
                k = D_801F4100.w28 + D_801F4100.w30[0];
                if (k == 0) {
                    if (D_801F3318 != 0) {
                        D_801F3308 = 2;
                        D_801F4100.w30[3] = 0;
                        D_801F4100.w20 = 11;
                    } else {
                        D_801F3308 = 1;
                        D_801F4100.w30[3] = 1;
                        D_801F4100.w20 = 11;
                    }
                } else if (k == 1 && D_801F3318 != 0) {
                    D_801F3308 = 3;
                    D_801F4100.w30[3] = 0;
                    D_801F4100.w20 = 11;
                } else {
                    D_801F4100.w58 = 1;
                    D_801F4100.w5C = 1;
                    D_801F4100.w60 = 2;
                    D_801F32E8 = 1;
                    D_801F32C4 = 1;
                }
            }
            break;
        case 1:
            if (D_801F4100.w24 < 11) {
                break;
            }
            {
                s32 e = func_800DD878(D_801F4100.w14, D_801F43D0, D_801F4100.w30[1]);

                func_800DD878(D_801F4100.w14, D_801F3310, D_801F4100.w30[2]);
                if (D_801F4350[D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h40[e] & 0x3FFF].flags & 0x200) {
                    goto deny;
                }
            }
            if (D_801F330C == 0) {
                D_801F32C8 = 1;
                if (D_801F32C4 == 0) {
                    D_801F4100.w58 = 1;
                    D_801F4100.w5C = 0;
                    D_801F4100.w60 = 2;
                    break;
                }
            }
            goto put;
        }
        menuPlaySound(1);
        goto draw;
    put:
        menuPlaySound(23);
        a = func_800DD878(D_801F4100.w14, D_801F43D0, D_801F4100.w30[1]);
        if (D_801F330C != 0) {
            b = func_800DD878(D_801F4100.w14, D_801F3310, D_801F4100.w30[2]);
            p = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h40;
            if (elemFitsLevel(p[a] & 0x3FFF, D_801F3310) == 0) {
                goto deny;
            }
            item = p[a];
            tmp = func_800DCA94(D_8006EBC8.b2DE4[D_801F4100.w14], a);
            cnt = func_800DCA94(D_8006EBC8.b2DE4[D_801F4100.w14], b);
            p[a] = p[b];
            func_800DCADC(D_8006EBC8.b2DE4[D_801F4100.w14], a, cnt);
            p[b] = item;
            func_800DCADC(D_8006EBC8.b2DE4[D_801F4100.w14], b, tmp);
            func_800DD798(D_801F4100.w14, D_801F43D0, D_801F4390);
            D_801F4100.w24 = 0;
            D_801F330C = 0;
            D_801F32C8 = 0;
            D_801F32C4 = 0;
        } else if (D_801F4100.w28 + D_801F4100.w30[0] == 1) {
            p = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h40;
            item = p[a];
            if (D_801F4350[item & 0x3FFF].flags & 0x200) {
                D_801F32C8 = 0;
                goto deny;
            }
            p[a] = item & 0xC000;
            item &= 0x3FFF;
            if (!(D_801F4350[item].flags & 0x30)) {
                func_800DD6F0(item);
            } else {
                for (i = 0; i < func_800DCA94(D_8006EBC8.b2DE4[D_801F4100.w14], a); i++) {
                    func_800DD6F0(item);
                }
                func_800DCADC(D_8006EBC8.b2DE4[D_801F4100.w14], a, 0);
            }
            D_801F32C8 = 0;
            D_801F32C4 = 0;
            func_800DC624();
            D_801F4100.w20 = 0;
            D_801F4100.w28 = 0;
            func_800DD798(D_801F4100.w14, D_801F43D0, D_801F4390);
            D_801F4100.count = func_800DD534(1, D_8006EBC8.b2DE4[D_801F4100.w14], D_801F4354, D_801F4350, D_801F4358);
            if (D_801F4100.page != 0) {
                D_801F4100.w58 = 1;
                D_801F4100.w5C = 0;
                D_801F4100.w60 = 2;
                D_801F32BC = 1;
            } else {
                D_801F4100.w58 = 1;
                D_801F4100.w5C = 1;
                D_801F4100.w60 = 16;
                D_801F32C0 = 1;
            }
        } else {
            n = elemUnderCursor();
            if (n == 0) {
                goto draw;
            }
            if (D_801F4350[n].level - (D_801F4350[n].range >> 4) <= D_801F43D0 + 1 && D_801F4350[n].level + (D_801F4350[n].range & 0xF) >= D_801F43D0 + 1 && elemCanUse(D_8006EBC8.b2DE4[D_801F4100.w14], n) != 0) {
                p = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h40;
                item = p[a];
                if (D_801F4350[item & 0x3FFF].flags & 0x200) {
                    D_801F32C8 = 0;
                deny:
                    menuPlaySound(24);
                    goto draw;
                }
                p[a] = (item & 0xC000) | (n & 0x3FFF);
                item &= 0x3FFF;
                if (!(D_801F4350[n].flags & 0x30)) {
                    func_800DD68C(n);
                    if (!(D_801F4350[item].flags & 0x30)) {
                        if (item != 0) {
                            func_800DD6F0(item);
                        }
                    } else {
                        if (item != 0) {
                            for (i = 0; i < func_800DCA94(D_8006EBC8.b2DE4[D_801F4100.w14], a); i++) {
                                func_800DD6F0(item);
                            }
                        }
                        func_800DCADC(D_8006EBC8.b2DE4[D_801F4100.w14], a, 0);
                    }
                } else {
                    for (cnt = 0; cnt < 5; cnt++) {
                        if (func_800DD68C(n) == 0) {
                            break;
                        }
                    }
                    if (!(D_801F4350[item].flags & 0x30)) {
                        if (item != 0) {
                            func_800DD6F0(item);
                        }
                        func_800DCADC(D_8006EBC8.b2DE4[D_801F4100.w14], a, cnt);
                    } else {
                        if (item != 0) {
                            for (i = 0; i < func_800DCA94(D_8006EBC8.b2DE4[D_801F4100.w14], a); i++) {
                                func_800DD6F0(item);
                            }
                        }
                        func_800DCADC(D_8006EBC8.b2DE4[D_801F4100.w14], a, cnt);
                    }
                }
                D_801F32C8 = 0;
                D_801F32C4 = 0;
                func_800DD798(D_801F4100.w14, D_801F43D0, D_801F4390);
                D_801F4100.count = func_800DD534(1, D_8006EBC8.b2DE4[D_801F4100.w14], D_801F4354, D_801F4350, D_801F4358);
                if (D_801F4100.w28 + D_801F4100.w30[0] > D_801F4100.count) {
                    D_801F4100.w30[0]--;
                    if (D_801F4100.w30[0] < 0) {
                        D_801F4100.w28--;
                        D_801F4100.w30[0] = 0;
                    }
                    if (D_801F4100.w28 < 0) {
                        D_801F4100.w28 = 0;
                    }
                }
                if (D_801F4100.w28 + 11 > D_801F4100.count && D_801F4100.w28 != 0) {
                    D_801F4100.w28--;
                }
                func_800DC624();
                D_801F4100.w20 = 0;
                if (D_801F4100.page != 0) {
                    D_801F4100.w58 = 1;
                    D_801F4100.w5C = 0;
                    D_801F4100.w60 = 2;
                    D_801F32BC = 1;
                    D_801F3304 = 0;
                } else {
                    D_801F4100.w58 = 1;
                    D_801F4100.w5C = 1;
                    D_801F4100.w60 = 16;
                    D_801F32C0 = 1;
                    D_801F3304 = 1;
                }
            } else {
                menuPlaySound(24);
                if (D_801F4100.page != 0) {
                    D_801F32C8 = 0;
                } else {
                    D_801F32C4 = 0;
                }
            }
        }
    }
draw:
    elemDrawLevel();
    elemDraw();
    if ((PAD.pressed & PAD_CANCEL) && D_801F32D0 == 0) {
        menuPlaySound(6);
        if (D_801F32C8 != 0) {
            D_801F4100.w58 = 1;
            D_801F4100.w5C = 1;
            D_801F4100.w60 = 2;
            D_801F32C0 = 1;
            D_801F32C8 = 0;
            D_801F330C = 0;
            elemShowListLater();
        } else if (D_801F32C4 != 0 || D_801F4100.page == 1) {
            if (D_801F32C4 != 0 || D_801F4100.w24 >= 11) {
                D_801F4100.w58 = 1;
                D_801F4100.w5C = 0;
                D_801F4100.w60 = 2;
                D_801F32BC = 1;
                D_801F330C = 0;
                D_801F32C4 = 0;
                D_801F4100.w20 = 11;
            }
        } else if (D_801F3308 == 0) {
            elemLeave();
            D_801F3190 = 1;
            D_801F4100.item = 1;
            D_801F4100.firstPage = 3;
            return 1;
        } else {
            D_801F3308 = 0;
            D_801F4100.w20 = 11;
        }
    }
    if (menuFirstMember() == -1) {
        if ((PAD.pressed & 4) && D_801F4100.frames >= 27 && D_801F32D0 == 0 && D_801F32E0 == 0) {
            menuPlaySound(1);
            elemLeave();
            elemBeginLoad();
            D_801F4100.item = 1;
            D_801F3190 = 1;
            D_801F4100.w14--;
            if (D_801F4100.w14 < 0) {
                D_801F4100.w14 = D_801F3188 - 1;
            }
            return 8;
        }
        if ((PAD.pressed & 8) && D_801F4100.frames >= 27 && D_801F32D0 == 0 && D_801F32E0 == 0) {
            menuPlaySound(1);
            elemLeave();
            elemBeginLoad();
            D_801F4100.item = 1;
            D_801F3190 = 1;
            D_801F4100.w14++;
            if (D_801F4100.w14 >= D_801F3188) {
                D_801F4100.w14 = 0;
            }
            return 8;
        }
    }
    return 0;
}

/* Equip page: start to load the tables. */
void equipBeginLoad(void) {
    func_8004582C(9);
    D_801F4100.equipment = func_8003D8F4(func_80044924(8), 0, 6);
    D_801F4408 = func_8003D8F4(func_80044924(0xA), 0, 6);
    D_801F4410 = func_8003D8F4(func_80044924(0xB), 0, 6);
    D_801F4418[0].file = 8;
    D_801F4418[0].dst = D_801F4100.equipment;
    D_801F4418[1].file = 0xA;
    D_801F4418[1].dst = D_801F4408;
    D_801F4418[2].file = 0xB;
    D_801F4418[2].dst = D_801F4410;
    D_801F4418[3].dst = 0;
    func_80046698(D_801F4418, 0);
}

/* Set up the equip page. */
void equipPageInit(void) {
    s32 unused[8]; /* FAKE: unused stack slot */
    RECT r = { 0x220, 0, 0x20, 0x100 };
    s32 i;

    menuLoadFirstPortrait(1);
    D_801F440C = func_8003D8F4(0x300, 0, 6);
    func_80044EE0(0);
    menuClearOffsets();
    menuPortraitKeep(D_801F4100.w14);
    D_801F4100.w28 = 0;
    D_801F4100.w20 = 0;
    func_800DC498(0x10, 0xB);
    func_800DC624();
    D_801F4100.last[0] = 4;
    D_801F4100.last[1] = 0xA;
    D_801F4100.delay = 2;
    D_801F40D4 = 0x80;
    D_801F4100.w20 = 0;
    D_801F4100.page = 0;
    D_801F4100.w30[1] = 0;
    D_801F4100.w30[0] = 0;
    D_801F4100.frames = 0;
    D_801F4100.count = func_800DDA88(0, 0, D_8006EBC8.b2DE4[D_801F4100.w14], D_801F4408, D_801F4100.equipment, D_801F440C, 0);
    for (i = 0; i < 3; i++) {
        D_801F4100.w7C[i + 0xC] = 0;
        D_801F4100.w7C[i + 0x1C] = 0;
    }
    equipDrawAll();
    equipDrawHalfLater(2, 2);
}

/* Draw only the left half for two frames. */
void equipDrawLeft(void) {
    D_801F36DC = 1;
    D_801F4100.frames = 2;
    setRECT(&D_8007EE88[0].draw.clip, 0, 0, 0x100, 0x1C0);
    setRECT(&D_8007EE88[1].draw.clip, 0, 0, 0x100, 0x1C0);
}

/* Draw only the right half, until equipDrawRightEnd. */
void equipDrawRight(void) {
    D_801F36E0 = 1;
    D_801F4100.frames = 0;
    setRECT(&D_8007EE88[0].draw.clip, 0x100, 0, 0x100, 0x1C0);
    setRECT(&D_8007EE88[1].draw.clip, 0x100, 0, 0x100, 0x1C0);
}

/* Draw the whole screen again. */
void equipDrawAll(void) {
    D_801F36E0 = 0;
    D_801F36DC = 0;
    setRECT(&D_8007EE88[0].draw.clip, 0, 0, 0x200, 0x1C0);
    setRECT(&D_8007EE88[1].draw.clip, 0, 0, 0x200, 0x1C0);
}

/* Draw only one half (arg0 1: left, 2: right) after arg1 frames. */
void equipDrawHalfLater(s32 arg0, s32 arg1) {
    D_801F4438 = arg0;
    D_801F443C = arg1;
}

/* ... count them. */
void equipDrawHalfCount(void) {
    s32 v = D_801F4438;

    if (v != 0) {
        if (D_801F443C == 0) {
            switch (v) {
            case 1:
                equipDrawLeft();
                break;
            case 2:
                equipDrawRight();
                break;
            }
            D_801F4438 = 0;
        } else {
            D_801F443C--;
        }
    }
}

/* End of equipDrawLeft. */
void equipDrawLeftEnd(void) {
    if (D_801F36DC != 0) {
        if (D_801F4100.frames == 0) {
            D_801F36DC = 0;
            setRECT(&D_8007EE88[0].draw.clip, 0, 0, 0x200, 0x1C0);
            setRECT(&D_8007EE88[1].draw.clip, 0, 0, 0x200, 0x1C0);
        } else {
            D_801F4100.frames--;
        }
    }
}

/* End of equipDrawRight: when the list is complete. */
void equipDrawRightEnd(void) {
    if (D_801F36E0 != 0 && D_801F4100.w20 >= 0x11) {
        D_801F36E0 = 0;
        setRECT(&D_8007EE88[0].draw.clip, 0, 0, 0x200, 0x1C0);
        setRECT(&D_8007EE88[1].draw.clip, 0, 0, 0x200, 0x1C0);
    }
}

/* Glenn with the second Einlanzer (0x40): he gets another portrait and model, and his own
 * SonicSword and Dive&Drive are swapped with the versions for two swords (and back without it). */
void equipGlennSwords(s32 a0) {
    u16 *p = D_8006EBC8.chars[0x13].h40;
    s32 i;

    if (a0 != 0x13)
        return;
    if (D_8006EBC8.chars[0x13].h20 == 0x40) {
        D_8006EBC8.chars[0x13].portrait = 0x32;
        for (i = 0; i < 0x30; i++) {
            if ((p[i] & 0x3FFF) == 0xDA)
                p[i] = (p[i] & 0x4000) | 0x9A;
            if ((p[i] & 0x3FFF) == 0xDB)
                p[i] = (p[i] & 0x4000) | 0x9B;
        }
    } else {
        D_8006EBC8.chars[0x13].portrait = a0;
        for (i = 0; i < 0x30; i++) {
            if ((p[i] & 0x3FFF) == 0x9A)
                p[i] = (p[i] & 0x4000) | 0xDA;
            if ((p[i] & 0x3FFF) == 0x9B)
                p[i] = (p[i] & 0x4000) | 0xDB;
        }
    }
}

/* Put together what the character's five pieces of equipment do. */
void equipAddEffects(s32 a) {
    s32 t[3];
    s32 i;
    u32 n, m;
    s32 h, l;

    n = D_8006EBC8.chars[a].h20;
    m = D_8006EBC8.chars[a].h22;
    t[0] = D_8006EBC8.chars[a].h24[0];
    t[1] = D_8006EBC8.chars[a].h24[1];
    t[2] = D_8006EBC8.chars[a].h24[2];
    h = 0;
    l = 0;
    if (n != 0) {
        h = D_801F4100.equipment[n].w14;
        l = D_801F4100.equipment[n].w18;
    }
    if (m != 0) {
        h |= D_801F4100.equipment[m].w14;
        l |= D_801F4100.equipment[m].w18;
    }
    for (i = 0; i < 3; i++) {
        if (t[i] != 0) {
            h |= D_801F4100.equipment[t[i]].w14;
            l |= D_801F4100.equipment[t[i]].w18;
        }
    }
    D_8006EBC8.chars[a].wA8 = (D_8006EBC8.chars[a].wA8 & 0x400400) | h;
    D_8006EBC8.chars[a].wAC = l;
}

/* Equip page: stats before and after, item list, pad input. */
s32 equipPage(void) {
    s32 px[2] = { 0x2A, 0xFD };
    s32 py[6] = { 0x2A, 0xC4, 0xF4, 0x124, 0x13C, 0x154 };
    static const u8 fmt3[] = "%3d"; /* own copy: this was a separate object file */
    s32 old[3];
    s32 nw[3];
    u8 buf[0x10];
    u8 buf2[0x10];
    s32 i, a0, b0, a1, b1, os18, os19, os1C, os1D, os1A, os1B, c1, c2, ns18, ns19, ns1A, ns1B, ns1C, ns1D, k, n, d, t, it, item, y, *p, t1, t2, col, e, m, q;

    equipDrawHalfCount();
    equipDrawLeftEnd();
    equipDrawRightEnd();
    if (D_801F4100.delay != 0) {
        D_801F4100.delay--;
    }
    a0 = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h20;
    b0 = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h22;
    old[0] = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h24[0];
    old[1] = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h24[1];
    old[2] = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h24[2];
    os18 = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].b18;
    os19 = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].b19;
    os1A = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].b1A;
    os1B = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].b1B;
    os1C = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].b1C;
    os1D = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].b1D;
    for (i = 0; i < 3; i++) {
        s32 e = old[i];
        Equipment *p = (Equipment *)(e * 28 + (s32)D_801F4100.equipment);
        s32 f = p->h8;

        if (e != 0) {
            if (f & 0x20) {
                os18 += p->b4;
                os1C += p->b5;
                os1A += p->b6 / 3;
            } else if (f & 0x40) {
                os19 += p->b4;
                os1D += p->b5;
                os1B += p->b6;
            }
        }
    }
    os18 += D_801F4100.equipment[a0].b4;
    os19 += D_801F4100.equipment[b0].b4;
    os1C += D_801F4100.equipment[a0].b5;
    os1D += D_801F4100.equipment[b0].b5;
    os1A = (os1A * 2) / 3 + D_801F4100.equipment[a0].b6 / 3;
    os1B += D_801F4100.equipment[b0].b6;
    D_801F36D4 = 0;
    D_801F36D8 = 0;
    it = D_801F440C[D_801F4100.w28 + D_801F4100.w30[1]];
    item = D_8006EBC8.h2718[it & 0x3FFF];
    if (it & 0x8000) {
        D_801F36D4 = 1;
        D_801F36D8 = 1;
    } else if (it & 0x4000) {
        item = 0;
    }
    a1 = a0;
    b1 = b0;
    nw[0] = old[0];
    nw[1] = old[1];
    nw[2] = old[2];
    switch (D_801F4100.w30[0]) {
    case 0:
        a1 = item;
        break;
    case 1:
        b1 = item;
        break;
    case 2:
    case 3:
    case 4:
        nw[D_801F4100.w30[0] - 2] = item;
        if (item == 0 && old[D_801F4100.w30[0] - 2] != 0) {
            D_801F36D4 = 1;
            D_801F36D8 = 1;
        }
        break;
    }
    ns18 = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].b18;
    ns19 = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].b19;
    ns1A = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].b1A;
    ns1B = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].b1B;
    ns1C = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].b1C;
    ns1D = D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].b1D;
    for (i = 0; i < 3; i++) {
        s32 e = nw[i];
        Equipment *p = (Equipment *)(e * 28 + (s32)D_801F4100.equipment);
        s32 f = p->h8;

        if (e != 0) {
            if (f & 0x20) {
                ns18 += p->b4;
                ns1C += p->b5;
                ns1A += p->b6 / 3;
            } else if (f & 0x40) {
                ns19 += p->b4;
                ns1D += p->b5;
                ns1B += p->b6;
            }
        }
    }
    ns18 += D_801F4100.equipment[a1].b4;
    ns19 += D_801F4100.equipment[b1].b4;
    ns1C += D_801F4100.equipment[a1].b5;
    ns1D += D_801F4100.equipment[b1].b5;
    ns1A = (ns1A * 2) / 3 + D_801F4100.equipment[a1].b6 / 3;
    ns1B += D_801F4100.equipment[b1].b6;
    if ((PAD.repeat & PAD_UP) && D_801F4100.w20 >= 11) {
        D_801F4100.w30[D_801F4100.page]--;
        if (D_801F4100.page == 0) {
            D_801F36D0 = 1;
        } else {
            D_801F4100.w20 = 11;
            equipDrawHalfLater(2, 0);
        }
        menuPlaySound(1);
    }
    if ((PAD.repeat & PAD_DOWN) && D_801F4100.w20 >= 11) {
        D_801F4100.w30[D_801F4100.page]++;
        if (D_801F4100.page == 0) {
            D_801F36D0 = 1;
        } else {
            D_801F4100.w20 = 11;
            equipDrawHalfLater(2, 0);
        }
        menuPlaySound(1);
    }
    if (D_801F36D0 != 0) {
        equipDrawAll();
        equipDrawHalfLater(2, 2);
        D_801F4100.w20 = 0;
        func_800DC624();
    }
    if (D_801F4100.page != 0) {
        n = D_801F4100.count;
        if (n < 11) {
            n = 11;
        }
        if (D_801F4100.w30[D_801F4100.page] < 0) {
            D_801F4100.w30[D_801F4100.page] = 0;
            if (D_801F4100.w20 >= 11 && D_801F4100.w28 > 0) {
                D_801F4100.w28--;
                D_801F4100.w20 = 0;
                func_800DC5B0();
            }
        } else if (D_801F4100.w30[D_801F4100.page] > D_801F4100.last[D_801F4100.page]) {
            D_801F4100.w30[D_801F4100.page] = D_801F4100.last[D_801F4100.page];
            if (D_801F4100.w20 >= 11 && D_801F4100.w28 < n - 11) {
                D_801F4100.w28++;
                D_801F4100.w20 = 0;
                func_800DC4FC();
            }
        }
    } else {
        if (D_801F4100.w30[D_801F4100.page] < 0) {
            D_801F4100.w30[D_801F4100.page] = D_801F4100.last[D_801F4100.page];
        } else if (D_801F4100.w30[D_801F4100.page] > D_801F4100.last[D_801F4100.page]) {
            D_801F4100.w30[D_801F4100.page] = 0;
        }
    }
    if (D_801F36E0 == 0) {
        c1 = 99;
        if (os1A < 100) {
            c1 = os1A;
        }
        c2 = 99;
        if (os1B < 100) {
            c2 = os1B;
        }
        func_80029684(buf, fmt3, os18);
        menuDrawSmallDigitsWhite(px[0] + 0x3A, py[0] + 0x5F, buf, D_8007EE0C + 5);
        func_80029684(buf, fmt3, os19);
        menuDrawSmallDigitsWhite(px[0] + 0x3A, py[0] + 0x6F, buf, D_8007EE0C + 5);
        func_80029684(buf, fmt3, os1C);
        menuDrawSmallDigitsWhite(px[0] + 0x3A, py[0] + 0x7F, buf, D_8007EE0C + 5);
        func_80029684(buf, fmt3, os1D);
        menuDrawSmallDigitsWhite(px[0] + 0x88, py[0] + 0x7F, buf, D_8007EE0C + 5);
        func_80029684(buf, fmt3, c1);
        menuDrawSmallDigitsWhite(px[0] + 0x88, py[0] + 0x5F, buf, D_8007EE0C + 5);
        func_80029684(buf, fmt3, c2);
        menuDrawSmallDigitsWhite(px[0] + 0x88, py[0] + 0x6F, buf, D_8007EE0C + 5);
        if (D_801F4100.page != 0 && D_801F36D4 != 0) {
            s32 cl[6] = { 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080 };
            u8 unused[0x18]; /* FAKE: unused stack slot */

            if (os18 < ns18) {
                cl[0] = 0x4E77;
            } else if (ns18 < os18) {
                cl[0] = 0x9F6D00;
            }
            if (os19 < ns19) {
                cl[1] = 0x4E77;
            } else if (ns19 < os19) {
                cl[1] = 0x9F6D00;
            }
            if (os1C < ns1C) {
                cl[2] = 0x4E77;
            } else if (ns1C < os1C) {
                cl[2] = 0x9F6D00;
            }
            if (os1D < ns1D) {
                cl[3] = 0x4E77;
            } else if (ns1D < os1D) {
                cl[3] = 0x9F6D00;
            }
            if (os1A < ns1A) {
                cl[4] = 0x4E77;
            } else if (ns1A < os1A) {
                cl[4] = 0x9F6D00;
            }
            if (os1B < ns1B) {
                cl[5] = 0x4E77;
            } else if (ns1B < os1B) {
                cl[5] = 0x9F6D00;
            }
            t1 = 99;
            if (ns1A < 100) {
                t1 = ns1A;
            }
            ns1A = t1;
            t2 = 99;
            if (ns1B < 100) {
                t2 = ns1B;
            }
            ns1B = t2;
            func_80029684(buf2, fmt3, ns18);
            menuDrawSmallDigits(px[0] + 0x3A, py[0] + 0x2F, buf2, cl[0], D_8007EE0C + 5);
            func_80029684(buf2, fmt3, ns19);
            menuDrawSmallDigits(px[0] + 0x3A, py[0] + 0x3F, buf2, cl[1], D_8007EE0C + 5);
            func_80029684(buf2, fmt3, ns1C);
            menuDrawSmallDigits(px[0] + 0x3A, py[0] + 0x4F, buf2, cl[2], D_8007EE0C + 5);
            func_80029684(buf2, fmt3, ns1D);
            menuDrawSmallDigits(px[0] + 0x88, py[0] + 0x4F, buf2, cl[3], D_8007EE0C + 5);
            func_80029684(buf2, fmt3, ns1A);
            menuDrawSmallDigits(px[0] + 0x88, py[0] + 0x2F, buf2, cl[4], D_8007EE0C + 5);
            func_80029684(buf2, fmt3, ns1B);
            menuDrawSmallDigits(px[0] + 0x88, py[0] + 0x3F, buf2, cl[5], D_8007EE0C + 5);
        }
        i = 0;
        y = 0x10;
        p = old;
        menuDrawMember(px[0], py[0], D_801F4100.w14, D_801F4100.page + 2, D_8007EE0C + 5);
        menuDrawName(menuArchiveText(0, a0), px[0] + 0x28, py[1] + y, 0x808080);
        menuDrawName(menuArchiveText(0, b0), px[0] + 0x28, py[2] + y, 0x808080);
        for (; i < 3; i++) {
            menuDrawName(menuArchiveText(0, *p), px[0] + 0x28, py[3] + y, 0x808080);
            p++;
            y += 0x18;
        }
        menuDrawCursor(px[0] + 0xA, py[D_801F4100.w30[0] + 1] + 0x10, D_801F4100.page == 0, D_8007EE0C + 4);
        menuDrawPart(px[0], py[1], D_801F4000[0], 0x31, D_8007EE0C + 5, 0, 0x808080);
        menuDrawPart(px[0], py[2], D_801F4000[0], 0x32, D_8007EE0C + 5, 0, 0x808080);
        menuDrawPart(px[0], py[3], D_801F4000[0], 0x33, D_8007EE0C + 5, 0, 0x808080);
        switch (D_801F4100.w14) {
        case 0:
            menuDrawPortrait(3, 0x10, 0, D_8007EE0C + 0xA, 0x404040);
            break;
        case 1:
        case 2:
            menuDrawPortrait(D_801F4100.w14, 0x10, 0, D_8007EE0C + 0xA, 0x404040);
            break;
        }
    }
    if (D_801F4100.page == 1) {
        menuDrawCursor(px[1] + 0x14, D_801F4100.w30[1] * 24 + 0x2B, 1, D_8007EE0C + 4);
    }
    k = D_801F4100.w30[0];
    if (k >= 3) {
        k = 2;
    }
    if (D_801F36D0 != 0) {
        s32 u = D_801F4100.w30[0] - 2;

        t = D_801F4100.count = func_800DDA88(k, 0, D_8006EBC8.b2DE4[D_801F4100.w14], D_801F4408, D_801F4100.equipment, D_801F440C, u);
        D_801F36D0 = 0;
        if (D_801F4100.page != 0) {
            if (D_801F4100.w28 + D_801F4100.w30[1] > t) {
                D_801F4100.w30[1]--;
                if (D_801F4100.w30[1] < 0) {
                    D_801F4100.w28--;
                    D_801F4100.w30[1] = 0;
                }
                if (D_801F4100.w28 < 0) {
                    D_801F4100.w28 = 0;
                }
            }
        } else if (D_801F4100.w28 + D_801F4100.w30[1] > t) {
            if (t < 11) {
                D_801F4100.w28 = 0;
                D_801F4100.w30[1] = t;
            } else {
                D_801F4100.w30[1] = 10;
                D_801F4100.w28 = t - 10;
            }
        }
    }
    menuDrawPart(px[1], 0x1B, D_801F4000[0], k + 0x3A, D_8007EE0C + 5, 0, 0x808080);
    menuDrawPart(0xFD, 0x14C, D_801F4000[0], 0x36, D_8007EE0C + 5, 0, 0x808080);
    if (menuFirstMember() == -1) {
        menuDrawPart(0x32, 0x182, D_801F4000[0], func_80022238(0, 4) + 0x7C, D_8007EE0C + 5, 0, 0x808080);
        menuDrawPart(0xB9, 0x182, D_801F4000[0], func_80022238(0, 5) + 0x7C, D_8007EE0C + 5, 0, 0x808080);
    }
    menuDrawColumn(D_801F4100.item, D_8007EE0C + 5, 0, 0);
    m = D_801F4100.count;
    if (m < 11) {
        m = 11;
    }
    d = D_801F36E8 >> 16;
    if (D_801F4100.w28 > 0) {
        menuDrawPart(px[1] + 0xE8, 0x23 - d, D_801F4000[7], 5, D_8007EE0C + 4, 0, 0x808080);
    }
    if (D_801F4100.w28 + 11 < m) {
        menuDrawPart(px[1] + 0xE8, d + 0x137, D_801F4000[7], 7, D_8007EE0C + 4, 0, 0x808080);
    }
    if (D_801F36E8 > 0x40000) {
        D_801F36E8 = 0;
    } else {
        D_801F36E8 += 0x3000;
    }
    if ((PAD.pressed & PAD_OK) && D_801F4100.delay == 0) {
        switch (D_801F4100.page) {
        case 0:
            menuPlaySound(1);
            D_801F4100.page++;
            if (D_801F4100.w20 >= 12) {
                D_801F4100.w20 = 11;
            }
            equipDrawHalfLater(2, 0);
            break;
        case 1:
            if (D_801F36D8 != 0) {
                if (D_801F4100.w20 >= 17) {
                    switch (D_801F4100.w30[0]) {
                    case 0:
                        D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h20 = a1;
                        equipGlennSwords(D_8006EBC8.b2DE4[D_801F4100.w14]);
                        func_800DDD44(a1);
                        func_800DDDA8(a0);
                        menuPlaySound(0x48);
                        break;
                    case 1:
                        D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h22 = b1;
                        func_800DDD44(b1);
                        func_800DDDA8(b0);
                        menuPlaySound(0x48);
                        break;
                    case 2:
                    case 3:
                    case 4:
                        q = D_801F4100.w30[0] - 2;
                        D_8006EBC8.chars[D_8006EBC8.b2DE4[D_801F4100.w14]].h24[q] = nw[q];
                        if (nw[q] != 0) {
                            func_800DDD44(nw[q]);
                        } else {
                            D_801F4100.w68[D_801F4100.w30[0]] = 0;
                        }
                        if (old[q] != 0) {
                            func_800DDDA8(old[q]);
                        }
                        menuPlaySound(0x48);
                        break;
                    }
                    equipAddEffects(D_8006EBC8.b2DE4[D_801F4100.w14]);
                    D_801F36D0 = 1;
                    D_801F4100.page--;
                }
            } else if (D_801F4100.w20 >= 17) {
                menuPlaySound(0x18);
            }
            break;
        }
    }
    if (D_801F36DC == 0) {
        u8 buf3[0x18];
        static const u8 fmt2[] = "%2d"; /* own copy, as fmt3 */
        u8 tmp[0x70];

        for (i = 0; i < 11; i++) {
            col = 0x808080;
            if (D_801F4100.w28 + i >= D_801F4100.count) {
                break;
            }
            m = D_801F440C[D_801F4100.w28 + i];
            if (!(m & 0x4000)) {
                s32 id = m & 0x7FFF;

                if (!(m & 0x8000)) {
                    col = 0x404040;
                }
                menuDrawName(menuArchiveText(0, D_8006EBC8.h2718[id]), px[1] + 0x34, i * 24 + 0x2B, col);
                if (D_8006EBC8.h2718[id] == 0x40) {
                    func_80029684(buf3, fmt2, 2);
                } else {
                    func_80029684(buf3, fmt2, D_8006EBC8.b2A18[id]);
                }
                menuDrawFontDigits(px[1] + 0xC4, i * 24 + 0x2B, buf3, (s32)(D_8007EE0C + 5), col);
            }
        }
        e = 0;
        if (D_801F4100.page == 0) {
            switch (D_801F4100.w30[0]) {
            case 0:
                e = a0;
                break;
            case 1:
                e = b0;
                break;
            case 2:
            case 3:
            case 4:
                e = old[D_801F4100.w30[0] - 2];
                break;
            }
        } else {
            e = D_801F440C[D_801F4100.w28 + D_801F4100.w30[1]];
            if (e & 0x4000) {
                e = 0;
            } else {
                e = D_8006EBC8.h2718[e & 0x3FFF];
            }
        }
        if (e != 0) {
            menuDrawName(menuMessage(D_801F4410, e * 3), 0x120, 0x154, 0x808080);
            menuDrawName(menuMessage(D_801F4410, e * 3 + 1), 0x120, 0x164, 0x808080);
            menuDrawName(menuMessage(D_801F4410, e * 3 + 2), 0x120, 0x174, 0x808080);
        }
        if (D_801F36E0 != 0) {
            if (D_801F4100.w20 < 11) {
                func_800DC63C();
                func_800DC63C();
                tmp[0] = 0;
                if (func_800DC684(tmp) == 0) {
                    D_801F4100.w20 = 11;
                } else {
                    D_801F4100.w20++;
                }
            } else if (D_801F4100.w20 < 17) {
                D_801F4100.w20++;
            }
        }
    }
    if (D_801F4100.frames == 0 && D_801F4100.delay == 0 && D_801F4100.w20 == 17) {
        if (PAD.pressed & PAD_CANCEL) {
            menuPlaySound(6);
            if (D_801F4100.page == 0) {
                func_8003D504(D_801F4408);
                func_8003D504(D_801F4100.equipment);
                func_8003D504(D_801F440C);
                func_8003D504(D_801F4410);
                D_801F4100.item = 2;
                D_801F3190 = 1;
                D_801F4100.firstPage = 1;
                return 1;
            }
            D_801F4100.page = 0;
            D_801F4100.w20 = 11;
            equipDrawHalfLater(2, 2);
        }
        if (menuFirstMember() == -1) {
            if (PAD.pressed & 4) {
                menuPlaySound(1);
                func_8003D504(D_801F4408);
                func_8003D504(D_801F4100.equipment);
                func_8003D504(D_801F440C);
                func_8003D504(D_801F4410);
                equipBeginLoad();
                D_801F3190 = 1;
                D_801F4100.w14--;
                if (D_801F4100.w14 < 0) {
                    D_801F4100.w14 = D_801F3188 - 1;
                }
                return 4;
            }
            if (PAD.pressed & 8) {
                menuPlaySound(1);
                func_8003D504(D_801F4408);
                func_8003D504(D_801F4100.equipment);
                func_8003D504(D_801F440C);
                func_8003D504(D_801F4410);
                equipBeginLoad();
                D_801F3190 = 1;
                D_801F4100.w14++;
                if (D_801F4100.w14 >= D_801F3188) {
                    D_801F4100.w14 = 0;
                }
                return 4;
            }
        }
    }
    return 0;
}

/* Make the list of key items; at least 15 lines. */
void keyItemMakeList(void) {
    s32 i;

    D_801F4100.count = 0;
    for (i = 0x3F; i >= 0; i--)
        D_801F4444[i] = 0;
    for (i = 0; i < 0x40; i++) {
        s32 w, b;

        if (i < 32) {
            w = 0;
            b = i;
        } else {
            w = 1;
            b = i - 32;
        }
        if (D_8006EBC8.w2710[w] & (1 << b)) {
            D_801F4444[D_801F4100.count] = i + 1;
            D_801F4100.count++;
        }
    }
    if (D_801F4100.count < 0xF)
        D_801F4100.count = 0xF;
}

/* Key item on line a0, 0: none. */
s32 keyItemOnLine(s32 a0) {
    if (a0 < D_801F4100.count)
        return D_801F4444[a0];
    return 0;
}

/* Set up the key item page. */
void keyItemPageInit(void) {
    u8 unused[0x20]; /* FAKE: unused stack slot */
    static const RECT r0 = { 0x220, 0, 0x20, 0x100 }; /* gcc must not share it: probably another source file in the original */
    RECT r = r0;
    s32 b;

    D_801F4444 = func_8003D8F4(0x80, 0, 6);
    func_8004582C(9);
    b = (s32)func_8003D8F4(func_80044924(0xB5), 0, 6);
    D_801F4440 = (void *)b;
    func_80045F14(0xB5, (void *)b, 0);
    func_80044EE0(0);
    menuClearOffsets();
    D_801F4100.frames = 0;
    D_801F4100.w28 = 0;
    D_801F4100.w20 = 0;
    D_801F4448 = 1;
    D_801F444C = 0;
    D_801F4450 = 0;
    D_801F4100.delay = 4;
    keyItemMakeList();
    D_801F4100.page = 0;
    D_801F4100.w30[1] = 0;
    D_801F4100.w30[0] = 0;
    D_801F4450 = 0;
    D_801F4460 = 0;
    D_801F40D4 = 0x80;
}

/* The picture of a key item, 256 x 256. */
void keyItemDrawPicture(s32 x, s32 y, void *ot, s32 col) {
    POLY_FT4 *p = (POLY_FT4 *)D_1F800014;

    D_1F800014 = (u8 *)(p + 1);
    setXY4(p, x, y, x + 0xFF, y, x, y + 0xFF, x + 0xFF, y + 0xFF);
    setUV4(p, 0, 0, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF);
    p->tpage = 0x89;
    p->clut = 0x7000;
    *(s32 *)&p->r0 = col;
    setPolyFT4(p);
    AddPrim(ot, p);
}

/* Run the key item page for one frame. The picture of the item is loaded when the cursor stands still.
 * Time Shifter (0x3E) also shows its two buttons. */
s32 keyItemPage(void) {
    s32 ids[6] = { 13, 29, 14, 30, 15, 31 };
    s32 unused[6]; /* FAKE: unused stack slot */
    u8 name[0x90];
    s32 x1 = 0x23;
    s32 y1 = 0x1E;
    s32 x2 = 0xEE;
    s32 y2 = 0x13E;
    s32 i, n, dy, dy2;

    if (D_801F4100.frames) {
        D_801F4100.frames--;
    }
    menuDrawPart(x1, y1, D_801F4000[0], 0x3D, D_8007EE0C + 4, 0, 0x808080);
    menuDrawPart(x2, y2, D_801F4000[0], 0x3E, D_8007EE0C + 4, 0, 0x808080);
    menuDrawCursor(0x33, D_801F4100.w30[0] * 24 + 0x2E, 1, D_8007EE0C + 1);
    for (i = 0; i < 15; i++) {
        s32 no;

        if (D_801F4100.w28 + i >= D_801F4100.count) {
            break;
        }
        no = keyItemOnLine(D_801F4100.w28 + i);
        if (no) {
            dy = i * 24 + 0x10;
            menuDrawName(menuArchiveText(5, no), x1 + 0x28, y1 + dy, 0x808080);
        }
    }
    if (D_801F4100.w20 >= 21) {
        s32 id;

        id = keyItemOnLine(D_801F4100.w28 + D_801F4100.w30[0]);
        if (id) {
            for (i = 0; i < 3; i++) {
                dy2 = i * 24 + 0x10;
                menuDrawName(menuMessage(D_801F4440, id * 3 + i), x2 + 8, y2 + dy2, 0x808080);
            }
        }
        if (id == 0x3E) {
            menuDrawPart(x2 + 0x20, y2 + 0x24, D_801F4000[0], func_80022238(0, 7) + 0x7C, D_8007EE0C + 5, 0, 0x808080);
            menuDrawPart(x2 + 0x20, y2 + 0x3C, D_801F4000[0], func_80022238(0, 6) + 0x7C, D_8007EE0C + 5, 0, 0x808080);
        }
    }
    if (PAD.repeat & PAD_UP) {
        menuPlaySound(1);
        D_801F4100.w20 = 15;
        D_801F4448 = 1;
        D_801F4100.w30[0]--;
        if (D_801F4100.w30[0] < 0) {
            D_801F4100.w30[0] = 0;
            D_801F4100.w28--;
            if (D_801F4100.w28 < 0) {
                D_801F4100.w28 = 0;
            } else {
                D_801F4100.w20 = 0;
                func_800DC5B0();
            }
        }
    }
    if (PAD.repeat & PAD_DOWN) {
        menuPlaySound(1);
        D_801F4100.w20 = 15;
        D_801F4448 = 1;
        D_801F4100.w30[0]++;
        if (D_801F4100.w30[0] >= 15) {
            D_801F4100.w30[0] = 14;
            D_801F4100.w28++;
            if (D_801F4100.w28 > D_801F4100.count - 15) {
                D_801F4100.w28 = D_801F4100.count - 15;
            } else {
                D_801F4100.w20 = 0;
                func_800DC4FC();
            }
        }
    }
    if (D_801F4448) {
        s32 id;

        id = keyItemOnLine(D_801F4100.w28 + D_801F4100.w30[0]);
        if (id) {
            if (D_801F444C == 1) {
                if (D_801F4460) {
                    if (func_80044EE0(1) == 0) {
                        D_801F4460 = 0;
                        D_801F444C = 0;
                    }
                } else {
                    if (func_80044EE0(1)) {
                        func_800458F4();
                    }
                    D_801F4460 = 1;
                }
            } else {
                func_8004582C(9);
                if (D_801F4450) {
                    func_8003D504(D_801F4450);
                    D_801F4450 = 0;
                }
                D_801F445C = func_80044924(id + 0x73);
                D_801F4450 = func_8003D8F4(D_801F445C, 0, 6);
                func_80045F14(id + 0x73, D_801F4450, 0);
                D_801F444C = 1;
                D_801F4448 = 0;
            }
        }
    }
    if (D_801F4448 == 0 && D_801F444C == 2 && keyItemOnLine(D_801F4100.w28 + D_801F4100.w30[0]) && D_801F4100.frames == 0 && D_801F4100.w20 >= 21) {
        keyItemDrawPicture(0xEA, 0x24, D_8007EE0C + 4, 0x808080);
    }
    if (D_801F444C == 1 && D_801F4460 == 0 && func_80044EE0(1) == 0 && D_801F4100.w20 >= 21) {
        D_801F4100.frames = 2;
        D_801F444C = 2;
        if (D_801F445C >= 0x33) {
            func_800DC7EC(D_801F4450, 0, 0x1C0, 0x240, 0);
        }
    }
    if (D_801F4100.w20 < 15) {
        n = D_801F4100.w20;
        if (func_800DC63C() == 1) {
            n = 0;
        }
        if (func_800DC63C() == 2) {
            n = 14;
        }
        keyItemOnLine(D_801F4100.w28 + n);
        name[0] = 0;
        if (func_800DC684(name) == 0) {
            D_801F4100.w20 = 15;
        } else {
            D_801F4100.w20++;
        }
    } else if (D_801F4100.w20 < 21) {
        D_801F4100.w20++;
    }
    if (PAD.pressed & PAD_CANCEL) {
        if (D_801F4100.delay == 0) {
            menuPlaySound(6);
            if (func_80044EE0(1)) {
                func_800458F4();
            }
            func_80044EE0(0);
            func_8003D504(D_801F4444);
            func_8003D504(D_801F4440);
            if (D_801F4450) {
                func_8003D504(D_801F4450);
                D_801F4450 = 0;
            }
            menuPortraitsLoad();
            D_801F4100.item = 3;
            return D_801F3190 = 1;
        }
        goto count;
    }
    if (D_801F4100.delay) {
    count:
        D_801F4100.delay--;
    }
    return 0;
}

/* Make textures of the Japanese texts of the settings (0) or of the buttons (1). Not called: the US
 * version uses the messages in D_800E6968. */
void settingsJapanese(s32 a0) {
    s32 i;

    switch (a0) {
    case 0:
        for (i = 0; i < 0x1E; i++)
            D_801F4100.w7C[i + 5] = menuUploadText(D_801F3700[i], i + 5);
        break;
    case 1:
        for (i = 0; i < 0x1D; i++)
            D_801F4100.w7C[i + 5] = menuUploadText(D_801F391C[i], i + 5);
        break;
    }
}

/* Does the controller have motors? */
s32 settingsHasMotors(void) {
    return PadInfoAct(0, -1, 1) != 0;
}

/* Does the controller have sticks? */
s32 settingsHasSticks(void) {
    return D_8007E9FC != 0;
}

/* Is setting a0 on? */
s32 settingsGet(s32 a0) {
    Table8 t = D_801F246C;

    return D_80071C78 & t.w[a0];
}

/* Change setting a0. */
void settingsToggle(s32 a0) {
    Table8 t = D_801F246C;

    D_8006EBC8.w30B0 ^= t.w[a0];
}

/* Put a2 on place a1 of a table of buttons (a0: which one). */
void buttonsSet(s32 a0, s32 a1, s32 a2) {
    u32 *p;

    switch (a0) {
    case 0:
        p = &D_800641A4;
        break;
    case 1:
        p = &D_800641AC;
        break;
    case 2:
        p = &D_800641A8;
        break;
    case 3:
        p = &D_800641B0;
        break;
    }
    *p = (*p & ~(0xF << (a1 * 4))) | ((a2 & 0xF) << (a1 * 4));
}

/* Swap two buttons. */
void buttonsSwap(s32 a0, s32 a1, s32 a2) {
    s32 t = func_80022238(a0, a1);

    buttonsSet(a0, a1, func_80022238(a0, a2));
    buttonsSet(a0, a2, t);
}

/* Default buttons: 0 for the field, 1 for battle. */
void buttonsDefault(s32 arg0) {
    switch (arg0) {
    case 0:
        D_800641A4 = 0x76543201;
        D_800641AC = 0x3210;
        return;
    case 1:
        D_800641A8 = 0x76543201;
        D_800641B0 = 0x3210;
        return;
    }
}

/* Set up the settings page. */
void settingsPageInit(void) {
    menuClearOffsets();
    menuPortraitKeep(0);
    D_801F4100.w7C[0x24] = menuUploadText(D_801F3B28[D_8007E7A4], 0x24);
    D_801F4100.frames = 0;
    D_801F4100.w28 = 0;
    D_801F4100.w20 = 0;
    D_801F4100.w30[0] = 0;
    D_801F40D4 = 0x80;
    D_801F4100.page = 0;
    if (D_8006B43D)
        D_8006EBC8.w30B0 |= 0x400;
    else
        D_8006EBC8.w30B0 &= ~0x400;
    D_801F4100.delay = 4;
}

/* Draw a window: four corners, the edges, then the see-through middle. */
void settingsDrawWindow(s32 x, s32 y, s32 w, s32 h) {
    CVECTOR c, d;
    POLY_FT4 *p;
    POLY_F4 *q;
    s32 k, m;
    DR_TPAGE *t;
    s32 tp = 0xAE;
    s32 cl = 0x7F50;
    s32 i, dx, dy, u, v;

    for (i = 0; i < 4; i++) {
        v = u = dy = dx = 0;
        p = (POLY_FT4 *)D_1F800014;
        D_1F800014 = (u8 *)(p + 1);
        switch (i) {
        case 0:
            dx = -0x28;
            dy = -0x28;
            u = 0;
            v = 0;
            break;
        case 1:
            dx = w - 0x28;
            dy = -0x28;
            u = 0x28;
            v = 0;
            break;
        case 2:
            dx = -0x28;
            dy = h - 0x28;
            u = 0;
            v = 0x28;
            break;
        case 3:
            dx = w - 0x28;
            dy = h - 0x28;
            u = 0x28;
            v = 0x28;
            break;
        }
        setPolyFT4(p);
        setXY4(p, x + dx, y + dy, x + dx + 0x50, y + dy, x + dx, y + dy + 0x50, x + dx + 0x50, y + dy + 0x50);
        setUV4(p, u + 0x28, v, u + 0x4F, v, u + 0x28, v + 0x27, u + 0x4F, v + 0x27);
        setRGB0(p, 0x80, 0x80, 0x80);
        p->tpage = tp;
        p->clut = cl;
        AddPrim(D_8007EE0C + 7, p);
    }
    for (i = 0; i < (w - 0x40) / 32; i++) {
        p = (POLY_FT4 *)D_1F800014;
        D_1F800014 = (u8 *)(p + 1);
        setPolyFT4(p);
        setXY4(p, x + i * 0x20 + 0x28, y - 0x18, x + i * 0x20 + 0x48, y - 0x18, x + i * 0x20 + 0x28, y + 8, x + i * 0x20 + 0x48, y + 8);
        setUV4(p, 0, 0, 0xF, 0, 0, 0xF, 0xF, 0xF);
        setRGB0(p, 0x80, 0x80, 0x80);
        p->tpage = tp;
        p->clut = cl;
        AddPrim(D_8007EE0C + 7, p);
        p = (POLY_FT4 *)D_1F800014;
        D_1F800014 = (u8 *)(p + 1);
        setPolyFT4(p);
        setXY4(p, x + i * 0x20 + 0x28, y + h - 8, x + i * 0x20 + 0x48, y + h - 8, x + i * 0x20 + 0x28, y + h + 0x18, x + i * 0x20 + 0x48, y + h + 0x18);
        setUV4(p, 0, 0x10, 0xF, 0x10, 0, 0x1F, 0xF, 0x1F);
        setRGB0(p, 0x80, 0x80, 0x80);
        p->tpage = tp;
        p->clut = cl;
        AddPrim(D_8007EE0C + 7, p);
    }
    for (i = 0; i < (h - 0x40) / 32; i++) {
        p = (POLY_FT4 *)D_1F800014;
        D_1F800014 = (u8 *)(p + 1);
        setPolyFT4(p);
        setXY4(p, x - 0x18, y + i * 0x20 + 0x20, x + 8, y + i * 0x20 + 0x20, x - 0x18, y + i * 0x20 + 0x40, x + 8, y + i * 0x20 + 0x40);
        setUV4(p, 0x10, 0, 0x1F, 0, 0x10, 0xF, 0x1F, 0xF);
        setRGB0(p, 0x80, 0x80, 0x80);
        p->tpage = tp;
        p->clut = cl;
        AddPrim(D_8007EE0C + 7, p);
        p = (POLY_FT4 *)D_1F800014;
        D_1F800014 = (u8 *)(p + 1);
        setPolyFT4(p);
        setXY4(p, x + w - 8, y + i * 0x20 + 0x20, x + w + 0x18, y + i * 0x20 + 0x20, x + w - 8, y + i * 0x20 + 0x40, x + w + 0x18, y + i * 0x20 + 0x40);
        setUV4(p, 0x10, 0x10, 0x1F, 0x10, 0x10, 0x1F, 0x1F, 0x1F);
        setRGB0(p, 0x80, 0x80, 0x80);
        p->tpage = tp;
        p->clut = cl;
        AddPrim(D_8007EE0C + 7, p);
    }
    c.r = 0x80;
    c.g = 0x80;
    c.b = 0x80;
    func_8001B7D4(D_8007E7A4, &c.r, &c.g, &c.b);
    d.r = (c.r * 255) / 128;
    d.g = (c.g * 255) / 128;
    d.b = (c.b * 255) / 128;
    for (k = 0; k < h / 64; k++) {
        for (m = 0; m < w / 64;) {
            p = (POLY_FT4 *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
            setXY4(p, x + m * 0x40, y + k * 0x40, x + m * 0x40 + 0x40, y + k * 0x40, x + m * 0x40, y + k * 0x40 + 0x40, x + m * 0x40 + 0x40, y + k * 0x40 + 0x40);
            setUV4(p, 0, 0x20, 0x1F, 0x20, 0, 0x3F, 0x1F, 0x3F);
            p->tpage = tp;
            p->clut = cl;
            *(u32 *)&p->r0 = *(u32 *)&c;
            setPolyFT4(p);
            func_80011474(p, 1);
            AddPrim(D_8007EE0C + 7, p);
            q = (POLY_F4 *)D_1F800014;
            {
                register POLY_F4 *r __asm__("$4") = q; /* FAKE: the original copies the pointer to a0 before the corners */
                q->x0 = x + m * 0x40;
                q->x2 = x + m * 0x40;
                m++;
                q->y0 = y + k * 0x40;
                q->x1 = x + m * 0x40;
                q->y1 = y + k * 0x40;
                q->y2 = y + k * 0x40 + 0x40;
                q->x3 = x + m * 0x40;
                q->y3 = y + k * 0x40 + 0x40;
                D_1F800014 = (u8 *)(q + 1);
                *(u32 *)&q->r0 = *(u32 *)&d;
                setPolyF4(q);
                func_80011474(r, 1);
            }
            AddPrim(D_8007EE0C + 8, q);
        }
    }
    t = (DR_TPAGE *)D_1F800014;
    D_1F800014 = (u8 *)(t + 1);
    setlen(t, 1);
    t->code[0] = 0xE1000240;
    AddPrim(D_8007EE0C + 8, t);
}

/* The turning icon that shows loading. */
void settingsDrawLoading(s32 x, s32 y) {
    POLY_FT4 *p = (POLY_FT4 *)D_1F800014;

    D_1F800014 = (u8 *)(p + 1);
    setPolyFT4(p);
    setXY4(p, x, y, x + 0x20, y, x, y + 0x20, x + 0x20, y + 0x20);
    setUV4(p, (D_801F3C54 + 4) * 16, 0x50, (D_801F3C54 + 4) * 16 + 0xF, 0x50, (D_801F3C54 + 4) * 16, 0x5F, (D_801F3C54 + 4) * 16 + 0xF, 0x5F);
    p->tpage = 0x8E;
    p->clut = 0x7F50;
    setRGB0(p, 0x80, 0x80, 0x80);
    AddPrim(D_8007EE0C, p);
    D_801F3C58++;
    if (D_801F3C58 >= 9) {
        D_801F3C58 = 0;
        D_801F3C54 = (D_801F3C54 + 1) & 3;
    }
}

static __inline__ s32 ctr(s32 w) {
    return (0xB0 - w) / 2 + 0x36;
}

/* The preview of the chosen window frame, and its name. */
void settingsDrawPreview(s32 x) {
    s32 w;
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 q = x + 0x82;

    if (D_801F36F0 == 0) {
        w = menuTextWidth(menuMessage(D_800E6968, 0x5B));
        menuDrawText(menuMessage(D_800E6968, 0x5B), q + ctr(w), 0x14A, 0x808080);
        w = menuTextWidth(menuMessage(D_800E6968, D_8007E7A4 + 0x5C));
        menuDrawText(menuMessage(D_800E6968, D_8007E7A4 + 0x5C), q + ctr(w), 0x162, 0x808080);
    }
    settingsDrawLoading(x + 0x14A, 0x172);
    settingsDrawWindow(x + 0xB2, 0x11A, 0xC0, 0x80);
}

/* The bar behind a choice. */
void settingsDrawBar(s32 x, s32 y, void *ot) {
    POLY_F4 *p = (POLY_F4 *)D_1F800014;

    D_1F800014 = (u8 *)(p + 1);
    setPolyF4(p);
    setXY4(p, x, y, x + 0x52, y, x, y + 0x14, x + 0x52, y + 0x14);
    setRGB0(p, 0xA0, 0x60, 0);
    AddPrim(ot, p);
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F246C);

/* A line of the settings: name and two choices, with tabs between them in the text. */
void settingsDrawLine(s32 a, s32 x, s32 y, s32 w, s32 c0, s32 c1, s32 c2) {
    u8 buf[0x68];
    u8 sep[] = "\t\n";
    s32 i = 0;
    u8 *p;

    strcpy(buf, menuMessage(D_800E6968, a));
    p = strtok(buf, sep);
    while (p != 0) {
        s32 c = 0x808080;

        if (i == 0) {
            c = c0;
        }
        if (i == 1) {
            c = c1;
            x = w + 0xCE;
        }
        if (i == 2) {
            c = c2;
            x += 0x62;
        }
        menuDrawText(p, x, y, c);
        i++;
        p = strtok(0, sep);
        if (i >= 3) {
            break;
        }
    }
}

/* The list of settings. The choices for vibration and the stick are dark if the controller has none. */
void settingsDrawList(s32 x, s32 y) {
    s32 i, d, c0, c1, c2, yy, oy;
    u8 buf[0x14];

    menuDrawPart(x, y, D_801F4000[0], 0x40, D_8007EE0C + 0xC, 0, 0x808080);
    for (i = 0, oy = 0x10; i < 5; i++) {
        d = 0;
        c1 = 0x808080;
        c2 = 0x808080;
        if (settingsGet(i) != 0) {
            c1 = 0x707070;
            d = 0x62;
        } else {
            c2 = 0x707070;
        }
        {
            s32 e1 = d + 0xE5;
            s32 X1 = x + e1;

            yy = y + oy;
            settingsDrawBar(X1, yy - 2, D_8007EE0C + 0xB);
        }
        settingsDrawLine(i + 0x53, x + 0x18, yy, x + 0x18, 0x808080, c2, c1);
        oy += 24;
    }
    d = 0;
    c1 = 0x808080;
    c2 = 0x808080;
    if (settingsGet(5) != 0) {
        c1 = 0x707070;
        d = 0x62;
    } else {
        c2 = 0x707070;
    }
    {
        s32 e2 = d + 0xE5;
        s32 X2 = x + e2;

        settingsDrawBar(X2, y + 0x86, D_8007EE0C + 0xB);
    }
    menuDrawPart(x + 0x18, y + 0x84, D_801F4000[0], func_80022238(0, 1) + 0x7C, D_8007EE0C + 4, 0, 0x808080);
    settingsDrawLine(0x58, x + 0x30, y + 0x88, x + 0x18, 0x808080, c2, c1);
    d = 0;
    c0 = 0x808080;
    c1 = 0x808080;
    c2 = 0x808080;
    if (settingsGet(6) != 0) {
        c1 = 0x707070;
        d = 0x62;
    } else {
        c2 = 0x707070;
    }
    if (settingsHasMotors() == 0) {
        c1 = 0x404040;
        c2 = 0x404040;
        c0 = 0x404040;
    }
    if (c0 != 0x404040) {
        {
            s32 e3 = d + 0xE5;
            s32 X3 = x + e3;

            settingsDrawBar(X3, y + 0x9E, D_8007EE0C + 0xB);
        }
    }
    settingsDrawLine(0x59, x + 0x18, y + 0xA0, x + 0x18, c0, c2, c1);
    d = 0;
    c0 = 0x808080;
    c1 = 0x808080;
    c2 = 0x808080;
    if (settingsGet(7) != 0) {
        c1 = 0x707070;
        d = 0x62;
    } else {
        c2 = 0x707070;
    }
    if (settingsHasSticks() == 0) {
        c1 = 0x404040;
        c2 = 0x404040;
        c0 = 0x404040;
    }
    if (func_80022238(1, 0) == 0) {
        __builtin_strcpy(buf, "Left ");
    } else {
        __builtin_strcpy(buf, "Right ");
    }
    if (c0 != 0x404040) {
        {
            s32 e4 = d + 0xE5;
            s32 X4 = x + e4;

            settingsDrawBar(X4, y + 0xB6, D_8007EE0C + 0xB);
        }
    }
    menuDrawText(buf, x + 0x18, y + 0xB8, c0);
    {
        s32 e5 = menuTextWidth(buf) + 0x18;

        settingsDrawLine(0x5A, x + e5, y + 0xB8, x + 0x18, c0, c2, c1);
    }
}

/* Head of the pages for the buttons, with arrows on both sides. */
void buttonsDrawHead(s32 n, s32 x, s32 y) {
    s32 t[2] = { 0x6B, 0x76 };
    s32 k, k2;
    s32 c = 0x808080;

    menuDrawPart(x, y, D_801F4000[0], 0x43, D_8007EE0C + 4, 0, c);
    menuDrawText(menuMessage(D_800E6968, t[n]), x + 0x20, y + 0x12, 0x808080);
    y += 0x16;
    k = D_801F3C5C >> 16;
    k2 = k - 0x10;
    menuDrawPart(x - k2, y, D_801F4000[7], 3, D_8007EE0C + 4, 0, c);
    k += 0x130;
    menuDrawPart(x + k, y, D_801F4000[7], 1, D_8007EE0C + 4, 0, c);
    if (D_801F3C5C > 0x40000) {
        D_801F3C5C = 0;
    } else {
        D_801F3C5C += 0x3000;
    }
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F24A0);

static __inline__ u8 *msg(s32 n) {
    return menuMessage(D_800E6968, n);
}

/* Buttons in the field. The last two say "Slow Motion" and "Fast Forward" with the Time Shifter, else "Not used". */
void buttonsDrawField(s32 x, s32 y) {
    Table8 a = D_801F24A0;
    s32 b[8] = { 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71, 0x7E, 0x7E };
    s32 p0 = 0x10;
    s32 q0 = 0x14;
    s32 i, p, q;

    menuDrawPart(x, y, D_801F4000[0], 0x41, D_8007EE0C + 4, 0, 0x808080);
    if (D_8006EBC8.w2710[1] & 0x20000000) {
        b[6] = 0x72;
        b[7] = 0x73;
    }
    if (settingsGet(5) != 0) {
        b[1] = 0xB1;
    }
    for (i = 0; i < 8; i++) {
        q = i * 0x18 + 0x14;
        p = i * 0x18 + 0x10;
        menuDrawText(msg(b[i]), x + 0x54, y + q, 0x808080);
        menuDrawPart(x + 0x10, y + p, D_801F4000[0], a.w[func_80022238(0, i)], D_8007EE0C + 4, 0, 0x808080);
    }
}

/* Sticks and more buttons in the field. */
void buttonsDrawFieldMore(s32 x, s32 y, s32 c) {
    s32 t[4] = { 0x74, 0x75, 0x6C, 0x6D };
    s32 i, h, h2, k, id;

    menuDrawPart(x, y, D_801F4000[0], 0x42, D_8007EE0C + 4, 0, c);
    for (i = 0; i < 4; i++) {
        k = i * 0x18 + 0x10;
        h = i * 0x18 + 0x14;
        if (i >= 2) {
            id = t[i];
            h = i * 0x18 + 0x14;
            menuDrawText(menuMessage(D_800E6968, id), x + 0x64, y + h, c);
            menuDrawPart(x + 0x10, y + k, D_801F4000[0], func_80022238(1, i) + 0x4C, D_8007EE0C + 4, 0, c);
        } else {
            id = t[i];
            h2 = i * 0x18 + 0x14;
            menuDrawText(menuMessage(D_800E6968, id), x + 0x64, y + h2, c);
            if (func_80022238(1, i)) {
                menuDrawText(D_801F24F0, x + 0x10, y + h2, c);
            } else {
                menuDrawText(D_801F24FC, x + 0x10, y + h2, c);
            }
        }
    }
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F24F0);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F24FC);

/* Buttons in battle. */
void buttonsDrawBattle(s32 x, s32 y) {
    Table8 a = D_801F24A0;
    s32 b[8] = { 0x77, 0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7E, 0x7E };
    s32 p0 = 0x10;
    s32 q0 = 0x14;
    s32 i, id, p, q;

    menuDrawPart(x, y, D_801F4000[0], 0x41, D_8007EE0C + 4, 0, 0x808080);
    if (D_8006EBC8.w2710[1] & 0x20000000) {
        b[6] = 0x72;
        b[7] = 0x73;
    }
    for (i = 0; i < 8; i++) {
        q = i * 0x18 + 0x14;
        p = i * 0x18 + 0x10;
        id = b[i];
        menuDrawText(menuMessage(D_800E6968, id), x + 0x54, y + q, 0x808080);
        menuDrawPart(x + 0x10, y + p, D_801F4000[0], a.w[func_80022238(2, i)], D_8007EE0C + 4, 0, 0x808080);
    }
}

/* Sticks and more buttons in battle. */
void buttonsDrawBattleMore(s32 x, s32 y, s32 c) {
    s32 t[4] = { 0x7D, 0x7E, 0x77, 0x78 };
    s32 i, h, h2, k, id;

    menuDrawPart(x, y, D_801F4000[0], 0x42, D_8007EE0C + 4, 0, c);
    for (i = 0; i < 4; i++) {
        k = i * 0x18 + 0x10;
        h = i * 0x18 + 0x14;
        if (i >= 2) {
            id = t[i];
            h = i * 0x18 + 0x14;
            menuDrawText(menuMessage(D_800E6968, id), x + 0x64, y + h, c);
            menuDrawPart(x + 0x10, y + k, D_801F4000[0], func_80022238(3, i) + 0x4C, D_8007EE0C + 4, 0, c);
        } else {
            id = t[i];
            h2 = i * 0x18 + 0x14;
            menuDrawText(menuMessage(D_800E6968, id), x + 0x64, y + h2, c);
            if (func_80022238(3, i)) {
                menuDrawText(D_801F24F0, x + 0x10, y + h2, c);
            } else {
                menuDrawText(D_801F24FC, x + 0x10, y + h2, c);
            }
        }
    }
}

/* The window that says which buttons quit and set the defaults. */
void buttonsDrawHelp(s32 arg0, s32 arg1) {
    s32 temp_s0, temp_s6;

    menuDrawPart(arg0, arg1, D_801F4000[0], 0x50, D_8007EE0C + 4, 0, 0x808080);
    temp_s6 = arg0 + 0xC;
    menuDrawPart(temp_s6, arg1 + 8, D_801F4000[0], 0x48, D_8007EE0C + 4, 0, 0x808080);
    menuDrawText(menuMessage(D_800E6968, 0x7F), temp_s0 = arg0 + 0x18, arg1 + 0x28, 0x808080);
    menuDrawPart(temp_s6, arg1 + 0x38, D_801F4000[0], 0x49, D_8007EE0C + 4, 0, 0x808080);
    menuDrawText(menuMessage(D_800E6968, 0x80), temp_s0, arg1 + 0x58, 0x808080);
}

/* Draw page a of the buttons, with the cursor. */
void buttonsDrawPage(s32 a) {
    s32 col, x, y, n, m;

    col = (((s32 (*)(s32))settingsHasSticks)(a) == 0) ? (0x404040) : (0x808080);
    buttonsDrawHead(a, 0x20, 0x18);
    if (a == 0) {
        buttonsDrawField(0x20, 0x50);
        buttonsDrawFieldMore(0x20, 0x132, col);
    } else {
        buttonsDrawBattle(0x20, 0x50);
        buttonsDrawBattleMore(0x20, 0x132, col);
    }
    buttonsDrawHelp(0x178, 0x132);
    if (D_801F4100.w30[1] >= 8) {
        x = 0x20;
        y = 0x132;
        n = D_801F4100.w30[1] - 8;
    } else {
        x = 0x20;
        y = 0x50;
        n = D_801F4100.w30[1];
    }
    m = n * 24 + 0x14;
    y += m;
    menuDrawCursor(x - 0x10, y, 1, D_8007EE0C + 1);
}

/* Start to load window frame a0. */
void settingsFrameLoad(s32 a0) {
    s32 h;

    func_8004582C(5);
    h = (s32)func_8003D8F4(func_80044924(a0 + 0x725), 0, 6);
    D_801F4468 = (void *)h;
    func_80045F14(a0 + 0x725, (void *)h, 0);
    D_801F36EC = 1;
    D_801F4100.w7C[0x24] = menuUploadText(D_801F3B28[a0], 0x24);
}

/* If it is loaded: put it in VRAM. */
void settingsFrameLoaded(void) {
    if (func_80044EE0(1) == 0 && D_801F36EC != 0) {
        D_801F36EC = 0;
        func_800DC7EC(D_801F4468, 0x100, 0x1FD, 0x380, 0);
        D_801F36FC = 1;
        func_8003D504(D_801F4468);
    }
}

/* The window preview slides out, the next frame is loaded, and it slides in from the other side. */
void settingsFrameChange(void) {
    if (D_801F36F0 != 0) {
        switch (D_801F36F4) {
        case 0:
            if (D_801F36F8 < -0x190) {
                settingsFrameLoaded();
                if (D_801F36EC == 0) {
                    D_801F36F8 = 0x190;
                    D_801F36F4++;
                }
            } else {
                D_801F36F8 -= 0x1E;
            }
            break;
        case 1:
            if (D_801F36F8 < 0) {
                D_801F36F8 = 0;
                D_801F36F4 = 0;
                D_801F36F0 = 0;
            } else {
                D_801F36F8 -= 0x1E;
            }
            break;
        case 2:
            if (D_801F36F8 > 0x190) {
                settingsFrameLoaded();
                if (D_801F36EC == 0) {
                    D_801F36F8 = -0x190;
                    D_801F36F4++;
                }
            } else {
                D_801F36F8 += 0x1E;
            }
            break;
        case 3:
            if (D_801F36F8 > 0) {
                D_801F36F8 = 0;
                D_801F36F4 = 0;
                D_801F36F0 = 0;
            } else {
                D_801F36F8 += 0x1E;
            }
            break;
        }
    }
}

/* Run the settings page for one frame. */
s32 settingsPage(void) {
    s32 x = 0x30;
    s32 y = 0x2C;
    s32 i, k, t;

    switch (D_801F4100.page) {
    case 0:
        if (settingsGet(4)) {
            D_800641C4 = 0;
        } else {
            D_800641C4 = 1;
        }
        if (settingsGet(0)) {
            func_8004A428(1);
        } else {
            func_8004A428(0);
        }
        settingsDrawList(x, y);
        {
            s32 h = D_801F4100.w30[0] * 24 + 0x10;

            menuDrawCursor(x - 8, y + h, 1, D_8007EE0C + 1);
        }
        if (PAD.pressed & PAD_OK) {
            if (D_801F4100.w30[0] == 1 && settingsGet(1)) {
                menuPlaySound(8);
                D_801F4100.page = 1;
            }
            if (D_801F4100.w30[0] == 4 && settingsGet(4)) {
                menuPlaySound(8);
                D_801F4100.page = 2;
                D_800641C0 = 1;
            }
        }
        if (D_801F4100.w30[0] == 6 && !settingsHasMotors()) {
            D_801F4100.w30[0]++;
        }
        if (D_801F4100.w30[0] == 7 && !settingsHasSticks()) {
            D_801F4100.w30[0] = 0;
        }
        if (PAD.repeat & PAD_UP) {
            menuPlaySound(1);
            D_801F4100.w30[0]--;
            if (D_801F4100.w30[0] < 0) {
                D_801F4100.w30[0] = 7;
            }
            if (D_801F4100.w30[0] == 7 && !settingsHasSticks()) {
                D_801F4100.w30[0]--;
            }
            if (D_801F4100.w30[0] == 6 && !settingsHasMotors()) {
                D_801F4100.w30[0]--;
            }
            D_801F4100.delay = 3;
        }
        if (PAD.repeat & PAD_DOWN) {
            menuPlaySound(1);
            D_801F4100.w30[0]++;
            if (D_801F4100.w30[0] == 6 && !settingsHasMotors()) {
                D_801F4100.w30[0]++;
            }
            if (D_801F4100.w30[0] == 7 && !settingsHasSticks()) {
                D_801F4100.w30[0]++;
            }
            if (D_801F4100.w30[0] >= 8) {
                D_801F4100.w30[0] = 0;
            }
            D_801F4100.delay = 3;
        }
        if (*(s32 *)&PAD & 0xA0000000) {
            menuPlaySound(1);
            settingsToggle(D_801F4100.w30[0]);
            D_801F4100.delay = 3;
        }
        if (PAD.pressed & PAD_CANCEL) {
            if (D_801F4100.delay == 0) {
                menuPlaySound(6);
                func_800DC324(1);
                D_801F3190 = 1;
                D_801F4100.item = 4;
                D_800641C0 = 0;
                return 1;
            }
            goto dec;
        }
        break;
    case 1:
        settingsDrawList(0x30, 0x2C);
        t = D_801F3C60 >> 16;
        menuDrawPart(0x5E - t, 0x152, D_801F4000[7], 3, D_8007EE0C + 4, 0, 0x808080);
        menuDrawPart(t + 0x1AE, 0x152, D_801F4000[7], 1, D_8007EE0C + 4, 0, 0x808080);
        if (D_801F3C60 > 0x40000) {
            D_801F3C60 = 0;
        } else {
            D_801F3C60 += 0x3000;
        }
        if ((PAD.pressed & PAD_OK) && D_801F36F0 == 0) {
            D_801F4100.page = 0;
            menuPlaySound(8);
        }
        if ((PAD.repeat & PAD_LEFT) && D_801F36F0 == 0) {
            menuPlaySound(1);
            do {
                if (D_8007E7A4 == 0) {
                    D_8007E7A4 = 14;
                } else {
                    D_8007E7A4--;
                }
            } while (!((D_8006EBC8.h37C4 >> D_8007E7A4) & 1));
            settingsFrameLoad(D_8007E7A4);
            D_801F36F0 = 1;
            D_801F36F4 = 2;
        }
        if ((PAD.repeat & PAD_RIGHT) && D_801F36F0 == 0) {
            menuPlaySound(1);
            do {
                if (D_8007E7A4 == 14) {
                    D_8007E7A4 = 0;
                } else {
                    D_8007E7A4++;
                }
            } while (!((D_8006EBC8.h37C4 >> D_8007E7A4) & 1));
            settingsFrameLoad(D_8007E7A4);
            D_801F36F0 = 1;
            D_801F36F4 = 0;
        }
        if (D_801F36FC == 0) {
            settingsDrawPreview(D_801F36F8);
        }
        D_801F36FC = 0;
        settingsFrameChange();
        break;
    case 2:
    case 3:
        buttonsDrawPage(D_801F4100.page - 2);
        if (PAD.pressed & (PAD_LEFT | PAD_RIGHT)) {
            if (D_801F4100.page == 2) {
                D_801F4100.page = 3;
            } else {
                D_801F4100.page = 2;
            }
        }
        if ((PAD.pressed & 0x800) && !(PAD.held & 0xF7FF)) {
            menuPlaySound(8);
            D_801F4100.page = 0;
            D_800641C0 = 0;
            break;
        }
        if (PAD.pressed & 0x100) {
            menuPlaySound(1);
            buttonsDefault(D_801F4100.page - 2);
        }
        if (settingsHasSticks()) {
            D_801F4100.last[1] = 11;
        } else {
            D_801F4100.last[1] = 7;
        }
        if (D_801F4100.w30[1] > D_801F4100.last[1]) {
            D_801F4100.w30[1] = D_801F4100.last[1];
        }
        if (PAD.repeat & PAD_UP) {
            menuPlaySound(1);
            D_801F4100.w30[1]--;
            if (D_801F4100.w30[1] < 0) {
                D_801F4100.w30[1] = D_801F4100.last[1];
            }
        }
        if (PAD.repeat & PAD_DOWN) {
            menuPlaySound(1);
            D_801F4100.w30[1]++;
            if (D_801F4100.w30[1] > D_801F4100.last[1]) {
                D_801F4100.w30[1] = 0;
            }
        }
        if (D_801F4100.w30[1] < 8) {
            k = -1;
            if (PAD.repeat & PAD_OK) {
                k = 0;
            }
            if (PAD.repeat & PAD_CANCEL) {
                k = 1;
            }
            if (PAD.repeat & 0x80) {
                k = 2;
            }
            if (PAD.repeat & 0x10) {
                k = 3;
            }
            if (PAD.repeat & 4) {
                k = 4;
            }
            if (PAD.repeat & 8) {
                k = 5;
            }
            if (PAD.repeat & 1) {
                k = 6;
            }
            if (PAD.repeat & 2) {
                k = 7;
            }
            if (k >= 0) {
                menuPlaySound(1);
                for (i = 0; func_80022238((D_801F4100.page - 2) * 2, i) != k; i++) {
                }
                buttonsSwap((D_801F4100.page - 2) * 2, i, D_801F4100.w30[1]);
            }
        } else if (PAD.repeat & PAD_OK) {
            menuPlaySound(1);
            if (D_801F4100.w30[1] < 10) {
                buttonsSwap((D_801F4100.page - 2) * 2 | 1, 0, 1);
            } else {
                buttonsSwap((D_801F4100.page - 2) * 2 | 1, 2, 3);
            }
        }
        break;
    }
    if (D_801F4100.delay != 0) {
    dec:
        D_801F4100.delay--;
    }
    return 0;
}

/* Go from the menu to the memory card pages: save the VRAM, set up their screen. */
void cardPageInit(void) {
    u8 unused[0x20]; /* FAKE: unused stack slot */
    static const RECT r0 = { 0x220, 0, 0x20, 0x100 }; /* gcc must not share it: probably another source file in the original */
    RECT r = r0;
    DRAWENV *d;

    ResetGraph(1);
    func_8003CCB0();
    func_8003CB78(0x3E80, 1);
    ClearOTagR(D_8007EE88[0].ot, 0x1008);
    ClearOTagR(D_8007EE88[1].ot, 0x1008);
    cardStart();
    menuClearOffsets();
    menuPortraitKeep(D_801F4100.w14);
    D_801F4100.last[0] = 4;
    D_801F4100.w28 = 0;
    D_801F4100.w20 = 0;
    D_801F4100.item = 0;
    D_801F4100.page = 0;
    D_801F4100.w30[1] = 0;
    D_801F4100.w30[0] = 0;
    D_801F4100.last[1] = 10;
    D_801F40D4 = 0x80;
    if (D_801F31A4 == 0) {
        SetDispMask(0);
        D_801F44B8 = func_8003D8F4(0xE000, 0, 6);
        setRECT(&r, 0x200, 0xE0, 0x80, 0xE0);
        StoreImage2(&r, D_801F44B8);
        DrawSync(0);
        ClearImage2(&r, 0, 0, 0);
        cardSetMessages(0);
        SetDefDrawEnv(&D_8007EE88[0].draw, 0, 0, 0x280, 0x1C0);
        SetDefDispEnv(&D_8007EE88[0].disp, 0, 0, 0x280, 0x1C0);
        d = &D_8007EE88[1].draw;
        SetDefDrawEnv(d, 0, 0, 0x280, 0x1C0);
        SetDefDispEnv(&D_8007EE88[1].disp, 0, 0, 0x280, 0x1C0);
        D_8007EE88[1].disp.screen.w = D_8007EE88[0].disp.screen.w = 0x100;
        D_8007EE88[1].disp.screen.h = D_8007EE88[0].disp.screen.h = 0xD8;
        D_8007EE88[1].disp.screen.y = D_8007EE88[0].disp.screen.y = 10;
        D_8007EE88[1].disp.screen.x = D_8007EE88[0].disp.screen.x = 0;
        D_8007EE88[0].draw.isbg = D_8007EE88[1].draw.isbg = 0;
        D_8007EE88[0].draw.dfe = D_8007EE88[1].draw.dfe = 0;
        D_8007EE88[0].draw.r0 = 0;
        D_8007EE88[0].draw.g0 = 0;
        D_8007EE88[0].draw.b0 = 0;
        setRGB0(d, 0, 0, 0);
        D_801F3C8C = 0;
    } else {
        if (D_801F31A4 == 3) {
            D_801F4100.item = 0;
        } else {
            D_801F44B4 = func_80041F6C(func_80041F0C(3, 0x6C746974)); /* "titl" */
            D_801F4100.item = 1;
        }
        D_801F4100.page = 1;
        cardSetMessages(1);
        D_801F3C8C = 1;
    }
    if (D_801F31A4 != 1 && D_801F31A4 != 2) {
        r.x = 0x200;
        r.w = 0x40;
        r.y = 0;
        r.h = 0x100;
        MoveImage2(&r, 0x280, 0);
        DrawSync(0);
        D_801F31C4 = 0x80;
    } else {
        D_801F31C4 = 0x1C0;
    }
    D_801F44E4 = func_8003D8F4(0x1680, 0, 6);
    D_801F4480[0] = func_8003D8F4(0x1220, 0, 6);
    D_801F4480[1] = func_8003D8F4(0x1220, 0, 6);
    D_801F4480[2] = func_8003D8F4(0x1220, 0, 6);
    if (D_80071C78 & 1) {
        D_801F3C68 = D_800641B8;
        D_801F3CB0 = D_800641BC;
    } else {
        D_801F3C68 = 0;
        D_801F3CB0 = 0;
    }
    D_801F3C6C = 0;
    D_801F3C70 = 0;
    D_801F3C74 = 0;
    D_801F3C7C = 0;
    D_801F3C80 = 0;
    D_801F3C84 = 0;
    D_801F4474 = 0;
    D_801F3C88 = 0;
    D_801F4100.frames = 0;
    D_801F4100.delay = 10;
}

/* Put back the VRAM that cardPageInit saved. */
void cardPageRestoreVram(void) {
    RECT r;

    if (D_801F31A4 == 0) {
        setRECT(&r, 0x200, 0xE0, 0x80, 0xE0);
        LoadImage(&r, D_801F44B8);
        DrawSync(0);
        func_8003D504(D_801F44B8);
    }
}

/* Collect the buttons at each VSync too: saving and loading take long. */
void cardButtonsOn(void) {
    D_8006B458 = 1;
    D_8007E9FD = 0;
    D_8007EE08 = 0;
}

/* Stop that. */
void cardButtonsOff(void) {
    D_8006B458 = 0;
}
