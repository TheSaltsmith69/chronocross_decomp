/* The results screen after a battle: money, elements and items found, how much the characters
 * grow, a new level star after a boss, and healing with the elements that are left. */
#include "battle.h"

/* What a level star brings, by the number of stars (table "grow data"). */
typedef struct {
    u8 battles;       /* how many battles count until the next star */
    u8 tenths;        /* how much of the next star's growth they bring on top of it */
    s16 points;       /* for each of those battles */
} GrowthStep;

/* The stats a character is heading for (table "lv99 data"). */
typedef struct { u16 hp; u8 b2, b3, b4, b5, b6, b7; } MostStats;

/* How a member of the party has grown. */
typedef struct {
    double d[7];
    u16 learned[8];   /* 0x38, new places in the grid, a row for each level */
} Growth;

typedef struct { u8 pad0[10]; u8 icon, bB; } ItemInfo;

/* the main EXE */
extern u8 *D_80042AE0;
extern u8 D_8005783C[];                       /* archive of texts */
extern u8 D_8006401D;
extern Resource *D_8006EB18, *D_8006EB1C;
extern void *D_8006EBA0, *D_8006EBA4, *D_8006EBA8, *D_8006EBAC;
extern u8 D_8006EBC0;
extern u32 D_80071C70;                        /* D_8006EBC8.w30A8 */
extern s16 D_80071C74;                        /* D_8006EBC8.h30AC, the stars */
extern Actor *D_800723CC, *D_800723D4, *D_800723DC, *D_800723E8, *D_800723EC, *D_800723F0;
double func_80018694(double);                 /* sqrt */
double func_800188B4(double, double);
void func_8001B13C(void);
void func_8002BC2C(void *);
void func_800308A4(void);
void func_8003B13C(s32, s32);
void func_8003B2E8(void);
void func_8003DB84(void *);
void func_8003FA64(void);

/* the battle */
extern u8 D_800DDCCC;
extern void *D_800DDF44;
void actorTaskEndAll(void);

/* own data */
extern s32 D_801F2714;                        /* money found */
extern u8 D_801F2718;
extern u32 D_801F271C;                        /* frames */
extern s16 D_801F2722;                        /* line of the menu for healing */
extern u8 D_801F2724, D_801F2725;             /* kinds of elements for healing: from the grids, from the stock */
extern u8 D_801F2726, D_801F2727;
extern u8 D_801F2728;                         /* 1: a new star, 2: the last one */
extern u8 D_801F2729;                         /* there is a new star */
extern u8 D_801F272A, D_801F272C[];
extern u16 D_801F2730[];                      /* 1 << n */
extern u8 D_801F2750[];
extern u8 D_801F279C[];
extern u8 D_801F27D8, D_801F27E0, D_801F27E1;
extern s16 D_801F27E2, D_801F27E4;
extern u8 D_801F27E6;
extern u8 D_801F27E7;                         /* page: 1: growth, 3: heal?, 4: elements used, 5: things found, 6: done */
extern u8 D_801F27E8, D_801F27E9;
extern s16 D_801F27EA, D_801F27EC;
extern u16 D_801F27F0[], D_801F27FC[], D_801F2808[], D_801F2818[], D_801F2828[], D_801F2838[], D_801F2848[];
extern s16 D_801F2858[];
extern s16 D_801F285E;
extern u8 D_801F2860;
extern u16 D_801F2864[];                      /* 1 << n */
extern u16 D_801F2884[];                      /* what a monster leaves that went down by an element of each color */
extern u8 D_801F2890;                         /* how many are hurt */
extern u16 D_801F2894[];                      /* HP that an element brings back */
extern s16 D_801F289A;
extern u8 D_801F289C, D_801F289D asm("D_801F289C + 1");
extern s32 D_801F28A0, D_801F28A4;
extern u8 D_801F28A8[3][8 * 10];
extern u8 D_801F2998[2];                      /* what was pressed, 5: OK */
extern s32 D_801F299C;                        /* which frame buffer */
extern Fighter D_801F29A8[9];                 /* the fighters at the end of the battle */
extern FileLoad D_801F4FA8[];
extern u8 D_801F4FD0[];                       /* the characters of the party, 0xFF: none */
extern u8 D_801F4FD8[9];                      /* digits, 0xFF: not shown */
extern s16 D_801F4FE8[3 * 7];                 /* what each one gains: HP and six stats */
extern u8 D_801F5014[];                       /* who has gained something, in turn */
extern u8 D_801F5018[], D_801F501C[];
extern GrowthStep *D_801F5020;
extern u8 *D_801F5024;                        /* place in the grid that each star opens, for 8 kinds of grids, 0xFF: none */
extern u16 *D_801F5028;                       /* what monsters leave: 4 numbers each: often, seldom, ... */
extern u8 *D_801F502C;                        /* texts */
extern ElementUse *D_801F5030;
extern ItemInfo *D_801F5034;
extern MostStats *D_801F5038;
extern u16 D_801F5048[], D_801F5058[];        /* things found, 0x8000: an element */
extern u8 D_801F5068[], D_801F5078[];
extern u16 D_801F5118[];
extern u16 *D_801F5248[], *D_801F52E8[], *D_801F5388[], *D_801F5428[], *D_801F54C8[];   /* letters on the way to the video memory */
extern u16 D_801F5568[], D_801F5698[];
extern u16 D_801F57C8[], D_801F58F8[], D_801F5A28[];   /* elements from the stock: which, line, how many */
extern u16 D_801F5B58[], D_801F5C88[];        /* elements from the grids: which, how many */
extern Growth D_801F5DB8[];
extern u8 D_801F5E90[];
extern u8 D_801F5E93, D_801F5E94;
extern s32 D_801F5E98;
extern u16 D_801F5E9C;
extern s8 D_801F5E9E;                         /* GrowthStep.tenths */
extern s16 D_801F5EA0;                        /* points for all battles until the next star */
extern s32 D_801F5EA4;

/* the compiler's double routines, this overlay has its own copies */
double func_801EA070(s32);
double func_801EA190(double, double);
double func_801EA590(double, double);
double func_801EA7A0(double, double);
s32 func_801EAAD0(double, double);
s32 __gedf2(double, double);

void resultFontSelect(u8 ofs);
void resultFontDraw(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4);
void resultFontDrawPlain(s16 arg0, s16 arg1, s32 arg2);
u16 resultHasBit(u16 bits, u8 n);
void resultSplitDigits(u32 a0);
u32 resultArchiveToPointers(u32 *p);
void resultSound(u16 a0);
void resultReadButtons(s32 unused);
u8 *resultArchiveText(s32 arg0, s32 arg1);
void resultSmallLetter(s32 a0, s32 a1, u16 *a2);
u8 resultTextToVram(s32 a, u16 *p0, u16 *p1, s32 slot, u8 flag, u16 *p2, u8 mode, u16 *p3, u16 *p4);
s32 resultTextToVram2(s32 a, u16 *p0, u16 *p1, s32 slot, u8 flag, u16 *p2, u8 kind);
s32 resultTextToVram3(s32 a, u16 *p0, u16 *p1, s32 slot, u8 flag, u16 *p2, u8 kind, u16 *p3, u16 *p4);
u16 resultDrawText(s16 x, s16 y, u8 a, u8 b, u8 c);
void resultMakeTexts(void);
void resultFrameBegin(void);
void resultFrameEnd(void);
void resultWaitForYes(void);
s32 resultKeepBattle(void);
void resultLeaveBattle(void);
void resultLoadTables(void);
void resultLoadNext(void);
void resultNextLoaded(void);
void resultDrawBackground(void);
void resultDrawPortraits(void);
void resultDrawCornerSign(void);
void resultDrawParty(void);
void resultDrawMoney(void);
void resultDrawGains(void);
void resultDrawHealMenu(void);
void resultDrawFound(void);
void resultDrawStar(void);
void resultDrawHealUsed(void);
void resultDrawPage(void);
void resultMoveWindows(void);
void resultDrawPause(void);
void resultDrops(void);
void resultNameDrops(void);
void resultNameHealElements(void);
void gridOpenPlaces(u8 a);
void gridRebuildAll(void);
u32 growthRandom(s32 a);
void growthNextStar(s32 id);
double growthOfBattles(s16 a);
u16 growthOfBattle(s16 a, double b, s16 c);
void growthLimit(s32 a);
void growthWorkOut(void);
void resultWorkOut(void);
u8 healNobodyHurt(void);
void healSortElements(u16 *a, u16 *b);
void healCountEqual(void);
u16 healStockLine(u16 a0);
s32 healFindElements(void);
u8 healOne(s32 a0, u8 a1);
void healUseElement(u16 a0);
void healParty(u8 a);
void growthAdd(u8 a);
void growthShowNext(void);
void resultPageGrowth(void);
s32 resultFadeOut(void);
void healMenu(void);
u8 resultPages(void);
u8 resultFrame(void);
u8 itemTake(u16 id, s16 n);
s32 resultSave(void);

/* Read a little-endian word from the table at byte offset `ofs`, open it with mode 3,
 * remember the handle and start it. */
void resultFontSelect(u8 ofs) {
    Resource *h;

    h = func_80041F0C(3, D_801F279C[ofs] + (D_801F279C[ofs + 1] << 8) + (D_801F279C[ofs + 2] << 16) + (D_801F279C[ofs + 3] << 24));
    D_8006EB1C = h;
    func_80041F6C(h);
}

/* Draw sprite arg2 of the font that is set. */
void resultFontDraw(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_80042928(arg0, arg1, D_8006EB1C, arg2, D_80086FB4->ot, arg3, arg4);
}

/* The same with the usual color. */
void resultFontDrawPlain(s16 arg0, s16 arg1, s32 arg2) {
    func_80042928(arg0, arg1, D_8006EB1C, arg2, D_80086FB4->ot, 0, 0x80808080);
}

/* Is bit n set? */
u16 resultHasBit(u16 bits, u8 n) {
    return bits & D_801F2730[n];
}

/* Digits of a number for D_801F4FD8, 0xFF for those in front that are not shown. */
void resultSplitDigits(u32 a0) {
    u32 d = 100000000;
    s32 i;

    for (i = 0; i < 9; i++) {
        D_801F4FD8[i] = a0 / d;
        a0 %= d;
        d /= 10;
    }
    for (i = 1; i < 9; i++) {
        if (D_801F4FD8[i] != 0) {
            if (D_801F4FD8[i - 1] == 0)
                D_801F4FD8[i - 1] = 0xFF;
            return;
        }
        D_801F4FD8[i - 1] = 0xFF;
    }
}

/* Turn the offsets of an archive into addresses. */
u32 resultArchiveToPointers(u32 *p) {
    u32 n = p[0];
    u32 i;

    for (i = 0; i < n; i++) {
        p[i + 1] = (u32)p + p[i + 1];
    }
    return n;
}

/* Play a sound, unless the screen is not to be seen. */
void resultSound(u16 a0) {
    u8 r = 1;

    if (!(D_8006EB5D & 1) && D_801F2726 != 0) {
        if (D_8006EBBE == 0x1D8) {
            r = D_8006EBC1 == 2;
        }
        if (D_8006EBBE == 0x1DD) {
            r = 0;
        }
        if (r) {
            func_8004A18C(a0, 1, 0x80, 0x7F);
        }
    }
}

/* Read the buttons; one that is held repeats every 16 frames. */
void resultReadButtons(s32 unused) {
    s32 i;
    s32 pad = D_8007E9EA;

    if (D_8006EBC1 == 1 || D_8006EBC1 == 3 || D_8006EBC1 == 4 || D_8006EBBE == 0x1DD) {
        D_801F2998[0] = 5;
        return;
    }
    if (PadChkVsync() != 0) {
        for (i = 0; i < 2; i++) {
            D_801F2998[i] = 0;
            if (pad & PAD_UP) {
                D_801F2998[i] = 4;
            } else if (pad & PAD_DOWN) {
                D_801F2998[i] = 2;
            } else if (pad & PAD_OK) {
                D_801F2998[i] = 5;
            } else if (pad & PAD_CANCEL) {
                D_801F2998[i] = 6;
            } else if (pad & 0x10) {
                D_801F2998[i] = 8;
            } else if (pad & 0x80) {
                D_801F2998[i] = 7;
            } else if (pad & 0x800) {
                D_801F2998[i] = 0xF;
            } else if (pad & 0x100) {
                D_801F2998[i] = 0x10;
            } else if (pad & 0x200) {
                if (D_8006B3F4 != 0) {
                    D_801F2998[i] = 0xE;
                } else {
                    D_801F2998[i] = 5;
                }
            } else if (pad & 0x400) {
                if (D_8006B3F4 != 0) {
                    D_801F2998[i] = 0xD;
                } else {
                    D_801F2998[i] = 6;
                }
            }
        }
    } else {
        u8 *p;

        i = 1;
        p = D_801F2998 + i;
        for (; i >= 0; i--) {
            *p-- = 0;
        }
    }
    if (D_801F27D8 == D_801F2998[0]) {
        if (--D_801F27E0 == 0) {
            D_801F27E0 = 0x10;
            D_801F27D8 = 0;
        } else {
            D_801F2998[0] = 0;
        }
    } else {
        D_801F27D8 = D_801F2998[0];
        D_801F27E0 = 0x10;
    }
}

/* A text from the archive: kind, number. */
u8 *resultArchiveText(s32 arg0, s32 arg1) {
    u8 *base = D_8005783C;
    u8 *t = base + ((s32 *)base)[arg0 + 1];

    return t + ((u16 *)t)[arg1];
}

/* One letter of the small font, from bits to 4 bits per dot. */
void resultSmallLetter(s32 a0, s32 a1, u16 *a2) {
    u8 *buf;
    u8 *p;
    u16 *s;
    s32 i;
    s32 j;
    s32 k;

    k = a0 * 11;
    buf = (u8 *)func_8003D8F4(0x100, 0, 3);
    p = buf;
    s = (u16 *)(D_800723E0 + k * 2);
    for (i = 0; i < 16; i++, s++) {
        for (j = 15; j >= 8; j--) {
            *p++ = (*s >> j) & 1;
        }
        for (j = 7; j >= 0; j--) {
            *p++ = (*s >> j) & 1;
        }
    }
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 16; j++) {
            a2[i * 4 + j / 4] |= buf[i * 16 + j] << ((j % 4) * 4 + a1);
        }
    }
    func_8003D504(buf);
}

/* Put a text in the video memory, line slot; returns its width. mode: 0: own texts, 1, 4: elements, 2: items, 3: names. */
u8 resultTextToVram(s32 a, u16 *p0, u16 *p1, s32 slot, u8 flag, u16 *p2, u8 mode, u16 *p3, u16 *p4) {
    RECT r;
    u8 buf[0x18];
    s32 i, j, n, m, c;
    s32 w = 0;
    u8 *s;
    u8 ok, f, k;
    u8 *q;

    switch (mode) {
    case 0:
        n = 5;
        s = D_801F502C + a * 8;
        s = D_801F502C + *(u16 *)s;
        k = 0;
        break;
    case 1:
    case 4:
        n = 3;
        s = resultArchiveText(4, a);
        k = 1;
        if (mode == 4) {
            k = 3;
        }
        break;
    case 2:
        n = 5;
        s = resultArchiveText(0, a);
        k = 1;
        break;
    case 3:
        n = 2;
        s = D_800719B0[D_801F4FD0[a]];
        for (m = 0, q = s; m < 12; q++) {
            buf[m++] = *q;
        }
        if (D_801F29A8[a].c.portrait == 0x31 || D_801F29A8[a].c.portrait == 0x33) {
            s = resultArchiveText(1, 0x31);
        }
        if (D_8006EBBE == 0x186 && D_801F4FD0[a] == 1) {
            for (j = 0; j < 12; j++) {
                buf[j] = D_8006400C[j];
            }
            s = buf;
        }
        k = 2;
        break;
    }
    f = flag ^ 1;
    for (i = 0; i < n; i++) {
        j = 0;
        ok = 1;
        while (ok && j < 4) {
            if (*s >= 0x20) {
                c = *s - 0x20;
                w += D_80072580[c];
                s++;
                switch (i) {
                case 0:
                    resultSmallLetter(c, j, p0);
                    break;
                case 1:
                    resultSmallLetter(c, j, p1);
                    break;
                case 2:
                    resultSmallLetter(c, j, p2);
                    break;
                case 3:
                    resultSmallLetter(c, j, p3);
                    break;
                case 4:
                    resultSmallLetter(c, j, p4);
                    break;
                }
                j++;
            } else {
                ok = 0;
            }
        }
        r.w = 4;
        r.h = 12;
        r.x = k * 64 + (s32)((u32)(i * 4) + 0x200u) + f * 32 + slot / 20 * 32; /* FAKE: the unsigned cast fixes the order of the adds */
        r.y = slot % 20 * 12 + 0x100;
        switch (i) {
        case 0:
            LoadImage(&r, p0);
            break;
        case 1:
            LoadImage(&r, p1);
            break;
        case 2:
            LoadImage(&r, p2);
            break;
        case 3:
            LoadImage(&r, p3);
            break;
        case 4:
            LoadImage(&r, p4);
            break;
        }
    }
    return w;
}

/* The same for one that is not an item, ... */
s32 resultTextToVram2(s32 a, u16 *p0, u16 *p1, s32 slot, u8 flag, u16 *p2, u8 kind) {
    return ((s32 (*)(s32, u16 *, u16 *, s32, u8, u16 *, u8, u16 *, u16 *))resultTextToVram)(a, p0, p1, slot, flag, p2, kind, 0, 0); /* FAKE: without the cast the result is cut to a byte once more */
}

/* ... and with two more places for it. */
s32 resultTextToVram3(s32 a, u16 *p0, u16 *p1, s32 slot, u8 flag, u16 *p2, u8 kind, u16 *p3, u16 *p4) {
    return ((s32 (*)(s32, u16 *, u16 *, s32, u8, u16 *, u8, u16 *, u16 *))resultTextToVram)(a, p0, p1, slot, flag, p2, kind, p3, p4); /* FAKE: as above */
}

/* Draw line a, with a shadow. b: which kind, c: which text, for the width of the letters. */
u16 resultDrawText(s16 x, s16 y, u8 a, u8 b, u8 c) {
    u8 *s;
    s32 n, i, w;
    s32 t = a;
    SPRT *p, *q;
    DR_TPAGE *d;

    switch (b) {
    case 0:
        n = 20;
        s = D_801F502C + a * 8;
        s = D_801F502C + *(u16 *)s;
        break;
    case 3:
        n = 12;
        s = resultArchiveText(4, c);
        break;
    case 1:
        n = 20;
        s = resultArchiveText(0, c);
        break;
    case 4:
        n = 12;
        s = resultArchiveText(4, c);
        b = 1;
        break;
    case 2:
        n = 6;
        if (D_801F29A8[c].c.portrait == 0x31 || D_801F29A8[a].c.portrait == 0x33) {
            s = resultArchiveText(1, 0x31);
        } else {
            s = D_800719B0[D_801F4FD0[c]];
        }
        break;
    }
    for (i = 0, w = 0; i < n; i++, s++) {
        p = (SPRT *)D_1F800014;
        D_1F800014 += sizeof(SPRT);
        setSprt(p);
        setRGB0(p, 0x80, 0x80, 0x80);
        p->x0 = x + w;
        p->y0 = y;
        p->w = 12;
        p->h = 12;
        p->u0 = i / 4 * 16 + t / 20 * 0x80;
        p->v0 = t % 20 * 12;
        p->clut = GetClut(i % 4 * 16 + 0x100, 0xFF);
        AddPrim(D_80086FB4->ot, p);
        q = (SPRT *)D_1F800014;
        D_1F800014 += sizeof(SPRT);
        memmove(q, p, sizeof(SPRT));
        q->x0 = x + w + 1;
        q->y0 = y + 1;
        q->clut = GetClut(i % 4 * 16 + 0x140, 0xFF);
        AddPrim(D_80086FB4->ot, q);
        if (*s != 0) {
            w += D_80072580[*s - 0x20];
        }
    }
    d = (DR_TPAGE *)D_1F800014;
    D_1F800014 += sizeof(DR_TPAGE);
    setDrawTPage(d, 0, 0, GetTPage(0, 0, b * 64 + 0x200, 0x100));
    AddPrim(D_80086FB4->ot, d);
    return w;
}

/* All own texts and the names. */
void resultMakeTexts(void) {
    s32 i;

    for (i = 0; i < 38; i++) {
        D_801F5248[i] = func_8003D8F4(0x100, 0, 3);
        D_801F52E8[i] = func_8003D8F4(0x100, 0, 3);
        D_801F5388[i] = func_8003D8F4(0x100, 0, 3);
        D_801F5428[i] = func_8003D8F4(0x100, 0, 3);
        D_801F54C8[i] = func_8003D8F4(0x100, 0, 3);
        bzero(D_801F5248[i], 0x100);
        bzero(D_801F52E8[i], 0x100);
        bzero(D_801F5388[i], 0x100);
        bzero(D_801F5428[i], 0x100);
        bzero(D_801F54C8[i], 0x100);
        resultTextToVram3(i, D_801F5248[i], D_801F52E8[i], i, 1, D_801F5388[i], 0, D_801F5428[i], D_801F54C8[i]);
    }
    DrawSync(0);
    for (i = 0; i < 38; i++) {
        func_8003D504(D_801F5248[i]);
        func_8003D504(D_801F52E8[i]);
        func_8003D504(D_801F5388[i]);
        func_8003D504(D_801F5428[i]);
        func_8003D504(D_801F54C8[i]);
    }
    for (i = 0; i < 3; i++) {
        D_801F5248[i] = func_8003D8F4(0x100, 0, 3);
        D_801F52E8[i] = func_8003D8F4(0x100, 0, 3);
        bzero(D_801F5248[i], 0x100);
        bzero(D_801F52E8[i], 0x100);
        D_801F5E90[i] = resultTextToVram2(i, D_801F5248[i], D_801F52E8[i], i, 1, D_801F5388[i], 3);
    }
    DrawSync(0);
    for (i = 0; i < 3; i++) {
        func_8003D504(D_801F5248[i]);
        func_8003D504(D_801F52E8[i]);
    }
}

/* Start a frame. */
void resultFrameBegin(void) {
    D_80086FB4 = (D_80086FB4 == &D_8007EE88[0]) ? &D_8007EE88[1] : &D_8007EE88[0];
    ClearOTagR(D_80086FB4->ot, 0x1000);
    ClearOTagR(D_80086FB4->ot2, 8);
    D_801F299C = D_801F299C == 0;
    func_8003CC2C(D_801F299C);
    func_80032FAC(D_8006EB78);
    D_8007EE0C = D_80086FB4->ot;
    D_8007EDFC = D_80086FB4->ot;
    func_800307F8(&D_80086FB4->ot[2]);
    D_8007EDFC = D_80086FB4->ot2;
    func_800307F8(&D_80086FB4->ot2[2]);
    func_8003E444();
    resultReadButtons(0);
}

/* End a frame. */
void resultFrameEnd(void) {
    s16 temp_s0;
    s16 temp_v0;

    temp_s0 = VSync(1);
    DrawSync(0);
    temp_v0 = VSync(1);
    D_8007EDF8 = temp_s0;
    D_8007EDFA = temp_v0;
    VSync(0);
    PutDispEnv(&D_80086FB4->disp);
    PutDrawEnv(&D_80086FB4->draw);
    DrawOTag(&D_80086FB4->ot[0xFFF]);
    DrawOTag(&D_80086FB4->ot2[7]);
}

/* Paint a red area, 128 x 256, and wait until the button for yes is pressed. Nothing here calls it. */
void resultWaitForYes(void) {
    RECT r;

    setRECT(&r, 0, 0, 0x80, 0x100);
    ClearImage(&r, 0xFF, 0, 0);
    D_801F2998[0] = 0;
    do {
        resultFrameBegin();
        SetRotMatrix(D_8007ED6C);
        SetTransMatrix(D_8007ED6C);
        resultFrameEnd();
    } while (D_801F2998[0] != 5);
}

/* Keep what is needed of the battle and free the rest. */
s32 resultKeepBattle(void) {
    s32 i, j;
    Actor *t;
    s32 n;

    if (!((*(struct { u8 v; } *)&D_8006EB5D).v & 1)) {
        for (i = 0; i < 8; i++) {
            D_8006EBC8.h2310[i + 0x1E8] = D_800DDB30->vars[i];
        }
        for (i = 0; i < 16; i++) {
            D_8006EBC8.h2310[i + 0x1F0] = D_800DDB30->vars[i + 0x30];
        }
    }
    if (D_800DA612[0] != 0xFF) {
        actorFreeResources(D_800723B4);
    }
    if (D_800DB078[0].s.weaponDrawn) {
        func_80040928(D_800DA6D8[0]);
    }
    func_8003D504((void *)D_800DA6D8[0]);
    if (D_8006EBBE != 0x1DD) {
        if (D_800DA612[1] != 0xFF) {
            actorFreeResources(D_800723BC);
        }
        if (D_800DB078[1].s.weaponDrawn) {
            func_80040928(D_800DA6D8[1]);
        }
        func_8003D504((void *)D_800DA6D8[1]);
        if (D_800DA612[2] != 0xFF) {
            actorFreeResources(D_800723C4);
        }
        if (D_800DB078[2].s.weaponDrawn) {
            func_80040928(D_800DA6D8[2]);
        }
        func_8003D504((void *)D_800DA6D8[2]);
        func_8003D504(D_8006EBA4);
        func_8003D504(D_8006EBA8);
    }
    func_8003D504(D_8006EBA0);
    if (D_800DA980.kept) {
        D_801F5E98 = D_800DB078[D_800DA980.keptSlot].c.hB8;
        if (D_801F5E98 >= 0) {
            n = 0; /* FAKE: overwritten below, only steers register allocation */
        }
        do { /* FAKE: only steers register allocation */
            n = D_800DA980.keptSlot;
        } while (0);
        memmove(&D_800DB078[n], &D_800DB078[9], sizeof(Fighter));
        n = D_800DA980.keptSlot;
        D_800DB078[n].c.hB8 = D_801F5E98;
    }
    for (D_801F5E98 = 0; D_801F5E98 < 9; D_801F5E98++) {
        memmove(&D_801F29A8[D_801F5E98], &D_800DB078[D_801F5E98], sizeof(Fighter));
    }
    memmove(D_801F28A8, D_800DAD08, 0xF0);
    for (i = 0; i < 3; i++) {
        D_801F4FD0[i] = D_800DA612[i];
        D_801F5018[i] = 0;
        D_801F501C[i] = 0;
        D_801F5014[i] = 0xFF;
        for (j = 0; j < 7; j++) {
            D_801F4FE8[i * 7 + j] = 0;
        }
        for (j = 0; j < 0x30; j++) {
            D_801F5568[i * 0x30 + j] = D_801F57C8[i * 0x30 + j] = D_801F5A28[i * 0x30 + j] = D_801F5B58[i * 0x30 + j] = D_801F5C88[i * 0x30 + j] = 0;
        }
        for (j = 0; j < 8; j++) {
            D_801F5DB8[i].learned[j] = 0;
        }
    }
    for (i = 0; i < 6; i++) {
        D_801F5058[i] = 0;
        D_801F5048[i] = 0;
    }
    D_801F5E93 = D_800DDCCC;
    D_801F5E94 = D_8006EAC0;
    func_8003D504(D_800DA6D0);
    func_8003D504(D_800DAA58[0].buffers[0]);
    func_8003D504(D_800DAA58[0].buffers[1]);
    func_8003D504(D_800DAA58[1].buffers[0]);
    func_8003D504(D_800DAA58[1].buffers[1]);
    for (i = 0; i < D_800DDB5C->n; i++) {
        func_8003D504(D_800DDB30->scripts[i]);
    }
    func_8003D504(D_800DDB30);
    func_8003D504(D_800DDF44);
    for (i = 0; i < 3; i++) {
        if (D_800DA612[i] != 0xFF) {
            D_800DA718[i] = i;
        }
    }
    D_800DA718[3] = 0xFF;
    i = 7;
    while (i) {
        i--;
        frameBegin();
        SetRotMatrix(D_8007ED6C);
        SetTransMatrix(D_8007ED6C);
        frameEnd();
    }
    for (i = 3; i < 9; i++) {
        if (resultHasBit(D_800DDBC4, i)) {
            switch (i) {
            case 3:
                t = D_800723CC;
                break;
            case 4:
                t = D_800723D4;
                break;
            case 5:
                t = D_800723DC;
                break;
            case 6:
                t = D_800723E8;
                break;
            case 7:
                t = D_800723EC;
                break;
            case 8:
                t = D_800723F0;
                break;
            }
            actorFreeResources(t);
            actorFree(t);
        }
    }
    func_8003D504(D_8006EBAC);
    func_80041C0C(D_800DDF38);
    frameBegin();
    frameEnd();
    frameBegin();
    frameEnd();
    func_8003D504(D_800DDF38);
    func_8003D504(D_800DDEF0);
    func_8003D504((void *)D_800DA6F4);
    func_80041C0C(D_800DDEE8);
    func_8003D504(D_800DDEE8);
    func_8003D504((void *)D_8006EBB8);
    freeVertexBuffer();
    func_8003B2E8();
    func_8003CCB0();
}

/* The battle goes on drawing. */
#define FRAME()               \
    frameBegin();          \
    SetRotMatrix(D_8007ED6C); \
    SetTransMatrix(D_8007ED6C)
/* Load the portraits while the battle can still be seen, then end it. */
void resultLeaveBattle(void) {
    void *h[3];
    u16 id[3];
    s32 i;
    u8 r;

    frameBegin();
    frameEnd();
    frameBegin();
    frameEnd();
    id[0] = id[1] = id[2] = 0;
    for (i = 0; i < 3; i++) {
        if (D_800DA612[i] != 0xFF) {
            id[i] = D_8006EBB0[i];
        }
    }
    func_8004582C(0x10);
    if ((D_8006EB5D & 3) == 0) {
        for (i = 0; i < 3; i++) {
            h[i] = func_8003D8F4(func_80044924(id[i] + 2), 0, 3);
            D_801F4FA8[i].file = id[i] + 2;
            D_801F4FA8[i].dst = h[i];
        }
        D_801F4FA8[3].file = 0;
        D_801F4FA8[3].dst = 0;
        func_80046698(D_801F4FA8, 0x80);
    }
    r = 1;
    do {
        FRAME();
        if (func_80044DD4() == 0) {
            for (i = 0; i < 3; i++) {
                if ((D_8006EB5D & 3) == 0) {
                    func_80033588(h[i], 0x100, i + 0xED, 0x1C0 + i * 0x10, 0x100);
                }
            }
            r = 0;
        }
        frameEnd();
    } while (r);
    FRAME();
    frameEnd();
    if ((D_8006EB5D & 3) == 0) {
        for (i = 0; i < 3; i++) {
            func_8003D504(h[i]);
        }
    }
    while (func_8002A040(0) != 0) {
        FRAME();
        frameEnd();
    }
    actorTaskEndAll();
    func_800308A4();
    FRAME();
    frameEnd();
    DrawSync(0);
    VSync(0);
    resultKeepBattle();
    DrawSync(0);
    VSync(0);
}

/* Load the tables. */
void resultLoadTables(void) {
    s32 n;
    s32 unused[2];

    func_8003DB84(D_80042AE0);
    if (D_8006EBC0 != 0) {
        func_8004582C(8);
        n = func_80044924(2) + 3;
        n &= ~3;
        func_8003DB84(D_80042AE0 + n);
    }
    func_8003CB78(0x9C40, 0);
    func_8003B13C(0x100, 0);
    func_8004582C(8);
    n = func_80044924(9) + 3;
    n &= ~3;
    if ((D_8006EB5D & 3) == 0) {
        func_8003DB78("ovs resource");
        D_8006EB18 = func_8003D8F4(n, 0, 3);
        memmove(D_8006EB18, (void *)D_8006EB0C, n);
        func_8003D504((void *)D_8006EB0C);
        func_80041AEC(D_8006EB18);
        func_80042004(D_8006EB18);
        func_80041FD4(D_8006EB18);
        func_80042214(D_8006EB18);
        resultArchiveToPointers((u32 *)D_8006EB08);
        func_8003DB78("pg data");
        D_801F5030 = (void *)func_80033974((void *)((u32 *)D_8006EB08)[5], 0);
        func_8003DB78("exit mes");
        D_801F502C = (void *)func_80033974((void *)((u32 *)D_8006EB08)[4], 0);
        func_8003DB78("grow data");
        D_801F5020 = (void *)func_80033974((void *)((u32 *)D_8006EB08)[1], 0);
        func_8003DB78("elm mask");
        D_801F5024 = (void *)func_80033974((void *)((u32 *)D_8006EB08)[2], 0);
        func_8003DB78("ditem data");
        D_801F5028 = (void *)func_80033974((void *)((u32 *)D_8006EB08)[3], 0);
        func_8003DB78("item data");
        D_801F5034 = (void *)func_80033974((void *)((u32 *)D_8006EB08)[6], 0);
        func_8003DB78("lv99 data");
        D_801F5038 = (void *)func_80033974((void *)((u32 *)D_8006EB08)[7], 0);
        func_8003D504((void *)D_8006EB08);
        resultMakeTexts();
    }
    D_801F27E1 = 0;
    while (func_80044DD4() != 0) {
    }
}

/* Begin to load the program that comes after this one (file 2), ... */
void resultLoadNext(void) {
    if (D_8006EBC0 != 0) {
        func_8004582C(8);
        func_80045F14(2, D_80042AE0, 0);
        do {
        } while (func_80044DD4() != 0);
        D_801F27E1 += 1;
    }
}

/* ... and when it is there, start to load the area. */
void resultNextLoaded(void) {
    if (D_8006EBC0 != 0) {
        switch (D_801F27E1) {
        case 1:
            if (func_80044DD4() == 0) {
                D_801F27E1++;
            }
            break;
        case 2:
            VSync(0);
            func_8003FA64();
            VSync(0);
            func_8001B13C();
            D_801F27E1++;
            break;
        }
    }
}

/* The pattern behind everything: 10 x 8 pieces. */
void resultDrawBackground(void) {
    s32 i, j;

    for (i = 0; i < 8; i++) {
        s32 ya, xb;

        j = 0;
        ya = i << 5;
        xb = 0x20;
        for (; j < 10; j++) {
            POLY_FT4 *p = (POLY_FT4 *)D_1F800014;

            D_1F800014 = (u8 *)(p + 1);
            setPolyFT4(p);
            setRGB0(p, 0x80, 0x80, 0x80);
            p->clut = GetClut(0x1D0, 0xF1);
            p->tpage = GetTPage(0, 0, 0x380, 0x110);
            p->x1 = xb;
            p->x3 = xb;
            p->v2 = 0x30;
            p->v3 = 0x30;
            p->u0 = 0;
            p->v0 = 0x10;
            p->u1 = 0x20;
            p->v1 = 0x10;
            p->u2 = 0;
            p->u3 = 0x20;
            p->x0 = j << 5;
            p->y0 = ya;
            p->y1 = ya;
            p->x2 = j << 5;
            p->y2 = (i + 1) << 5;
            p->y3 = (i + 1) << 5;
            AddPrim(D_80086FB4->ot, p);
            xb += 0x20;
        }
    }
}

/* The portraits of the party, half transparent. */
void resultDrawPortraits(void) {
    s32 i;
    POLY_FT4 *p;

    for (i = 0; i < 3; i++) {
        if (D_801F4FD0[i] != 0xFF) {
            s32 h = 0xE0;

            p = (POLY_FT4 *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
            setPolyFT4(p);
            setRGB0(p, 0x80, 0x80, 0x80);
            func_80011474(p, 1);
            p->clut = GetClut(0x100, i + 0xED);
            p->tpage = GetTPage(1, 0, 0x1C0, 0x100) | 0x10;
            p->x0 = i * 40 + 0x10;
            p->y0 = 0;
            p->x1 = i * 40 + 0x30;
            p->y1 = 0;
            p->x2 = i * 40 + 0x10;
            p->y2 = h;
            p->x3 = i * 40 + 0x30;
            p->y3 = h;
            p->u0 = i * 32;
            p->v0 = 0;
            p->u1 = i * 32 + 0x20;
            p->v1 = 0;
            p->u2 = i * 32;
            p->v2 = h;
            p->u3 = i * 32 + 0x20;
            p->v3 = h;
            AddPrim(D_80086FB4->ot, p);
        }
    }
}

/* The sign in the corner at the top right. */
void resultDrawCornerSign(void) {
    if (D_801F27E9 == 0) {
        resultFontSelect(0x24);
        resultFontDraw(0x134, 0x10, D_801F27E6, 2, 0x60606060);
    }
}

/* Draw the party's status columns on the result screen. */
void resultDrawParty(void) {
    s32 k, i, j, m, c, w, f;
    s32 xa, ya, yb, xc, xd, wx;
    u8 *p;

    /* FAKE: the ({ }) sums below keep each offset apart from D_801F27E2 */
    for (k = 0; k < 3; k++) {
        if (D_801F4FD0[k] == 0xFF)
            continue;
        if (D_801F5018[k]) {
            resultFontSelect(0x2C);
            for (i = 0; i < 7; i++) {
                if (D_801F4FE8[k * 7 + i]) {
                    resultFontDraw(D_801F27E2 + ({ D_801F2818[i] - 8; }), k * 0x3C + ({ D_801F2828[i] + 0x20; }), 1, 4, 0x808080);
                }
            }
            resultFontSelect(0x18);
            c = 3;
            if ((D_801F271C & 0x1F) >= 0x11) {
                c = 2;
            }
            for (i = 0; i < 8; i++) {
                xa = i * 4 + 0x66;
                for (j = 0; j < 10; j++) {
                    ya = j * 2 + 0x26;
                    if ((D_801F5DB8[k].learned[i] >> j) & 1) {
                        resultFontDraw(D_801F27E2 + xa, k * 0x3C + ya, (u16)c, 1, -1);
                    }
                }
            }
        }
        resultFontSelect(0x18);
        for (i = 0; i < 8; i++) {
            c = 2;
            if (D_801F29A8[k].s.h2 >= i) {
                c = 3;
            }
            for (j = 0; j < 10; j++) {
                yb = j * 2 + 0x26;
                if (D_801F29A8[k].grid[i * 10 + j]) {
                    resultFontDraw(D_801F27E2 + ({ i * 4 + 0x66; }), k * 0x3C + yb, (u16)c, 1, -1);
                }
            }
        }
        resultFontSelect(0x20);
        w = 0;
        for (i = 0; i < 6; i++) {
            wx = w + 0xC;
            resultFontDrawPlain(D_801F27E2 + wx, k * 0x3C + 0x28, D_801F29A8[k].nameGlyphs[i]);
            w += D_80072580[D_801F29A8[k].name[i] - 0x20];
        }
        resultSplitDigits(D_801F29A8[k].c.hB8);
        for (i = 0, f = 0; i < 3; i++) {
            xc = i * 8 + 0x20;
            if (D_801F4FD8[i + 6] != 0 || f != 0 || i == 2) {
                resultFontDrawPlain(D_801F27E2 + xc, k * 0x3C + 0x34, D_801F4FD8[i + 6] + 0x65);
                f++;
            }
        }
        resultSplitDigits(D_801F29A8[k].c.h16);
        for (i = 0, f = 0; i < 3; i++) {
            xd = i * 8 + 0x40;
            if (D_801F4FD8[i + 6] != 0xFF || f != 0) {
                resultFontDrawPlain(D_801F27E2 + xd, k * 0x3C + 0x34, D_801F4FD8[i + 6] + 0x65);
                f++;
            }
        }
        p = &D_801F29A8[k].c.b18;
        for (m = 0; m < 6; m++) {
            resultSplitDigits(p[m]);
            for (i = 0, f = 0; i < 2; i++) {
                if (D_801F4FD8[i + 7] != 0 || f != 0 || i == 1) {
                    resultFontDrawPlain(D_801F27E2 + ({ D_801F27F0[m] - 8; }) + i * 8 + 2, k * 0x3C + (D_801F27FC[m] + 0x20), D_801F4FD8[i + 7] + 0x65);
                    f++;
                }
            }
        }
        resultFontSelect(0x2C);
        resultFontDrawPlain(D_801F27E2, k * 0x3C + 0x20, 2);
    }
}

/* Money. */
void resultDrawMoney(void) {
    s32 i, n;

    resultFontSelect(0x20);
    resultSplitDigits(D_801F2714);
    for (i = 0, n = 0; i < 7; i++) {
        if (D_801F4FD8[i + 2] != 0 || n != 0 || i == 6) {
            n++;
            resultFontDrawPlain(D_801F2808[i] + 0xD4, D_801F27E4 + 0x90, D_801F4FD8[i + 2] + 0x65);
        }
    }
    if (D_801F4FD8[2] != 0xFF) {
        resultFontDrawPlain(0xDC, D_801F27E4 + 0x90, 0x8A);
    }
    if (D_801F4FD8[5] != 0xFF) {
        resultFontDrawPlain(0xFC, D_801F27E4 + 0x90, 0x8A);
    }
}

/* What a character has gained. */
void resultDrawGains(void) {
    s32 i, j, k;
    s32 x, y;

    for (i = 0; i < 3; i++) {
        if (D_801F5018[i] != 0 && D_801F501C[i] != 0) {
            resultDrawText(0xB4, 0x42, i, 2, (u8)i);
            y = 0;
            for (j = 0; j < 7; j++) {
                if (D_801F4FE8[i * 7 + j] != 0) {
                    resultDrawText(0xC0, y * 14 + 0x52, j + 0xB, 0, 0);
                    resultSplitDigits(D_801F4FE8[i * 7 + j]);
                    x = 0;
                    for (k = 0; k < 3; k++) {
                        if (D_801F4FD8[k + 6] != 0xFF) {
                            resultDrawText(x * 12 + 0xF0, y * 14 + 0x52, D_801F4FD8[k + 6] + 1, 0, 0);
                            x++;
                        }
                    }
                    y++;
                }
            }
        }
    }
}

/* The menu for healing. */
void resultDrawHealMenu(void) {
    s32 i;
    s32 f = (D_801F271C >> 4) & 1;

    for (i = 0; i < 8; i++) {
        resultDrawText(D_801F2838[i] + 0xA8, D_801F2848[i] + 0x32, i + 0x12, 0, 0);
    }
    resultFontSelect(0x1C);
    resultFontDrawPlain(0xA8, D_801F2858[D_801F2722] * 16 + 0x72, f + 1);
}

/* What was found. */
void resultDrawFound(void) {
    s32 i, n;

    resultDrawText(0xBA, 0x3E, 0x23, 0, 0);
    for (i = 0, n = 0; i < 6; i++) {
        if (D_801F5048[i] != 0) {
            if (D_801F5058[i] & 0x8000) {
                resultDrawText(D_801F5068[i] + 0xB8, n * 18 + 0x51, n, 4, (u8)D_801F5048[i]);
                ((void (*)(s32))resultFontSelect)((D_801F5058[i] << 2) & 0xFC); /* FAKE: the argument is a byte */
                resultFontDrawPlain(0xAC, n * 18 + 0x4F, 3);
            } else {
                resultDrawText(0xC2, n * 18 + 0x50, n, 1, (u8)D_801F5048[i]);
                resultFontSelect(0x28);
                resultFontDrawPlain(0xB0, n * 18 + 0x4E, D_801F5058[i] + 1);
            }
            n++;
        }
    }
}

/* A new star: "reached a new growth level", with the stars that are left and all of them. */
void resultDrawStar(void) {
    s32 i;
    s32 x;

    if (D_801F2860 != 0) {
        D_801F285E -= 4;
        if (D_801F285E < 0x40) {
            D_801F285E = 0x40;
            D_801F2860 = 0;
        }
    } else {
        D_801F285E += 4;
        if (D_801F285E > 0x80) {
            D_801F285E = 0x80;
            D_801F2860 = 1;
        }
    }
    resultFontSelect(0x2C);
    resultFontDraw(0xEC, 0x3C, 4, 4, (D_801F285E << 24) | (D_801F285E << 16) | (D_801F285E << 8) | D_801F285E);
    resultDrawText(0xB4, 0x42, 0x1A, 0, 0);
    resultDrawText(0xD8, 0x52, 0x1B, 0, 0);
    resultDrawText(0x100, 0x52, 0x1C, 0, 0);
    resultSplitDigits(D_8006EBC8.h30AE);
    if (D_801F4FD8[7] != 0xFF) {
        resultDrawText(0xE8, 0x52, D_801F4FD8[7] + 1, 0, 0);
    }
    resultDrawText(0xF4, 0x52, D_801F4FD8[8] + 1, 0, 0);
    resultSplitDigits(D_8006EBC8.h30AC);
    i = 0;
    if (D_801F4FD8[7] != 0xFF) {
        resultDrawText(0x108, 0x52, D_801F4FD8[7] + 1, 0, 0);
        i = 1;
    }
    resultDrawText(i * 12 + 0x108, 0x52, D_801F4FD8[8] + 1, 0, 0);
    x = ((s32 (*)(s16, s16, u8, s32, s32))resultDrawText)(0xAC, 0x82, 0, 2, 0);
    if (D_8006EBC8.b2DE4[1] != 0xFF) {
        resultDrawText(x + 0xAC, 0x82, 0x1D, 0, 0);
    } else {
        resultDrawText(x + 0xAC, 0x82, 0x24, 0, 0);
    }
    if (D_80071C74 != 99) {
        for (i = 0; i < 2; i++) {
            resultDrawText(0xAC, i * 16 + 0x92, i + 0x1E, 0, 0);
        }
    } else {
        for (i = 0; i < 2; i++) {
            resultDrawText(0xAC, i * 16 + 0x92, i + 0x20, 0, 0);
        }
    }
}

/* The elements that were used for healing. */
void resultDrawHealUsed(void) {
    s32 i;
    s32 n;
    s32 k;
    s32 o;
    u16 *q;
    u8 *d;

    resultDrawText(0xC0, 0x3E, 0x22, 0, 0);
    n = (i = 0);
    for (; i < 0x90; i++) {
        if (D_801F5B58[i] == 0) {
            continue;
        }
        o = i * 2;
        q = (u16 *)(((u8 *)D_801F5C88) + o);
        if ((*q) != 0) {
            resultDrawText(D_801F5078[n] + 0xB8, (n * 0x12) + 0x50, n, 3, (u8)D_801F5B58[i]);
            resultFontSelect(0x38);
            resultFontDrawPlain(0x118, (n * 0x12) + 0x52, 0xA);
            k = 0;
            resultSplitDigits(*q);
            if (D_801F4FD8[7] != 0xFF) {
                resultFontDrawPlain(0x11E, (n * 0x12) + 0x52, D_801F4FD8[7] + 0xB);
                if (1) {
                    k = 1;
                }
            }
            resultFontDrawPlain(0x11E + (k * 6), (n * 0x12) + 0x52, D_801F4FD8[8] + 0xB);
            ((void (*)(s32))resultFontSelect)((D_801F5118[n] << 2) & 0xFC); /* FAKE: the argument is a byte */
            resultFontDrawPlain(0xAC, (n * 0x12) + 0x4E, 3);
            n++;
        }
    }
    if (D_801F272C[D_801F2722] == 0) {
        for (i = 0; i < 0x90; i++) {
            if (D_801F57C8[i] == 0) {
                continue;
            }
            o = 2;
            o = i * o;
            q = (u16 *)(((u8 *)D_801F5A28) + o);
            if ((*q) != 0) {
                resultDrawText(D_801F5078[n] + 0xB8, (n * 0x12) + 0x50, n, 3, (u8)D_801F57C8[i]);
                resultFontSelect(0x38);
                resultFontDrawPlain(0x118, (n * 0x12) + 0x52, 0xA);
                k = 0;
                resultSplitDigits(*q);
                if (D_801F4FD8[7] != 0xFF) {
                    resultFontDrawPlain(0x11E, (n * 0x12) + 0x52, D_801F4FD8[7] + 0xB);
                    k = 1;
                }
                resultFontDrawPlain(0x11E + (k * 6), (n * 0x12) + 0x52, D_801F4FD8[8] + 0xB);
                ((void (*)(s32))resultFontSelect)((D_801F5118[n] << 2) & 0xFC); /* FAKE: the argument is a byte */
                resultFontDrawPlain(0xAC, (n * 0x12) + 0x4E, 3);
                n++;
            }
        }
    }
}

/* The windows of the page that is shown. */
void resultDrawPage(void) {
    if (D_801F27E7 != 0) {
        resultDrawMoney();
    }
    switch (D_801F27E7) {
    case 1:
    case 2:
        if (D_801F2728 == 0) {
            resultDrawGains();
        } else {
            resultDrawStar();
        }
        break;
    case 3:
        resultDrawHealMenu();
        break;
    case 4:
        resultDrawHealUsed();
        break;
    case 5:
        resultDrawFound();
        break;
    }
    resultFontSelect(0x2C);
    resultFontDrawPlain(0xB0, D_801F27E4, 3);
}

/* The windows come in or go out. */
void resultMoveWindows(void) {
    if (D_801F27E9 != 0) {
        if (D_801F27E8 != 0) {
            D_801F27E2 = D_801F27EA + 8;
            D_801F27E4 = D_801F27EC + 0x32;
            if (D_801F27EA / 8 != 0) {
                D_801F27EA -= D_801F27EA / 8;
                D_801F27EC -= D_801F27EC / 8;
            } else {
                D_801F27EA--;
                D_801F27EC++;
            }
            if (D_801F27EA == 0) {
                D_801F27E2 = 8;
                D_801F27E4 = 0x32;
                D_801F27EA = 0x18;
                D_801F27EC = -0x18;
                D_801F27E9 = 0;
                D_801F27E8 = 0;
                D_801F27E7 = 1;
            }
        } else {
            D_801F27E2 = D_801F27EA + 8;
            D_801F27E4 = D_801F27EC + 0x32;
            D_801F27EA += D_801F27EA / 8;
            D_801F27EC += D_801F27EC / 8;
        }
    }
}

/* FAKE: D_1F800014, seen from the start of the scratchpad */
#define SCRATCH_PRIM (((struct { u8 pad[0x14]; u8 *prim; } *)0x1F800000)->prim)
/* The screen gets darker behind a sign, probably "PAUSE". Nothing sets D_801F2727, so it is never seen. */
void resultDrawPause(void) {
    POLY_F4 *p;
    DR_TPAGE *t;

    resultFontSelect(0x34);
    resultFontDrawPlain(0xA0, 0x70, 1);
    p = (POLY_F4 *)SCRATCH_PRIM;
    SCRATCH_PRIM = (u8 *)(p + 1);
    func_80011554(p);
    p->x0 = 0;
    p->y0 = 0;
    p->x1 = 0x140;
    p->y1 = 0;
    p->x2 = 0;
    p->y2 = 0xE0;
    p->x3 = 0x140;
    p->y3 = 0xE0;
    p->r0 = 0x50;
    p->g0 = 0x50;
    p->b0 = 0x50;
    func_80011474(p, 1);
    AddPrim(D_80086FB4->ot, p);
    t = (DR_TPAGE *)SCRATCH_PRIM;
    SCRATCH_PRIM = (u8 *)(t + 1);
    SetDrawTPage(t, 0, 0, 0x40);
    AddPrim(D_80086FB4->ot, t);
}

/* What the monsters leave. In a battle without a star, one that went down by an element leaves an element of that color.
 * Otherwise by chance: c.b2C / 20 percent for the seldom thing, c.b2C / 2 for either.
 * The test for 0x25 is never true: the number would have to have bit 15. */
void resultDrops(void) {
    u16 m = 0;
    s32 i, j, n;
    u8 f;
    s32 g;

    i = 0;
    g = D_8006EAC0;
    g &= 0x80;
    f = g == 0;
    for (; i < 6; i++) {
        m |= D_800723F8[i];
    }
    for (i = 3, n = 0; i < 9; i++) {
        if ((u16)resultHasBit(D_8006EBB4, (u8)i) != 0) {
            if (D_8006EBBC == 0) {
                u16 a = D_801F2864[i];
                u8 r = 1;
                u16 it;

                if (f && (m & a)) {
                    for (j = 0; j < 6; j++) {
                        if (D_800723F8[j] & a) {
                            break;
                        }
                    }
                    it = D_801F2884[j];
                    r = 0;
                }
                if (r) {
                    u16 q = func_80019690(0, 0x63);
                    s32 l = D_801F29A8[i].c.b2C;
                    u16 w = D_801F29A8[i].c.hA0 * 4;

                    it = 0;
                    if (q < l / 20) {
                        it = D_801F5028[w + 1];
                    } else if (q < l / 2) {
                        it = D_801F5028[w];
                    }
                }
                if (it != 0) {
                    if ((it & 0x8000) && it == 0x25) {
                        D_8006EBC8.h2310[0x1E9] &= 0xFFDF;
                    }
                    D_801F5048[n] = it & 0x7FFF;
                    D_801F5058[n] = it & 0x8000;
                    n++;
                }
            }
            D_801F2714 += D_801F29A8[i].c.hA2;
        }
    }
}

/* The names of what was found, into the video memory. */
void resultNameDrops(void) {
    s32 i, n, md, v, k;
    ElementUse *pa;
    ItemInfo *pb;

    i = 0;
    n = i;
    for (; i < 6; i++) {
        if (D_801F5048[i] != 0) {
            k = D_801F5058[i];
            if (k & 0x8000) {
                md = 1;
                pa = &D_801F5030[D_801F5048[i]];
                D_801F5058[i] = (D_801F2750[pa->bB & 0x3F] - 1) | k;
            } else {
                md = 2;
                pb = &D_801F5034[D_801F5048[i]];
                D_801F5058[i] = (pb->icon & 0xF) | k;
            }
            D_801F5248[n] = func_8003D8F4(0x100, 0, 3);
            D_801F52E8[n] = func_8003D8F4(0x100, 0, 3);
            D_801F5388[n] = func_8003D8F4(0x100, 0, 3);
            D_801F5428[n] = func_8003D8F4(0x100, 0, 3);
            D_801F54C8[n] = func_8003D8F4(0x100, 0, 3);
            bzero(D_801F5248[n], 0x100);
            bzero(D_801F52E8[n], 0x100);
            bzero(D_801F5388[n], 0x100);
            bzero(D_801F5428[n], 0x100);
            bzero(D_801F54C8[n], 0x100);
            D_801F5068[i] = resultTextToVram3(D_801F5048[i], D_801F5248[n], D_801F52E8[n], n, 1, D_801F5388[n], md, D_801F5428[i], D_801F54C8[i]);
            D_801F5068[i] = (0x60 - D_801F5068[i]) / 2;
            n++;
        }
    }
    DrawSync(0);
    for (i = 0; i < n; i++) {
        func_8003D504(D_801F5248[i]);
        func_8003D504(D_801F52E8[i]);
        func_8003D504(D_801F5388[i]);
        func_8003D504(D_801F5428[i]);
        func_8003D504(D_801F54C8[i]);
    }
}

/* The names of the elements for healing: first those of the grids, then those of the stock. */
void resultNameHealElements(void) {
    s32 i, n, m;

    for (i = 0, n = 0; i < 0x90; i++) {
        if (D_801F5B58[i] != 0) {
            ElementUse *t = D_801F5030;

            t += D_801F5B58[i];
            D_801F5118[n] |= D_801F2750[t->bB & 0x3F] - 1;
            D_801F5248[n] = func_8003D8F4(0x100, 0, 3);
            D_801F52E8[n] = func_8003D8F4(0x100, 0, 3);
            D_801F5388[n] = func_8003D8F4(0x100, 0, 3);
            bzero(D_801F5248[n], 0x100);
            bzero(D_801F52E8[n], 0x100);
            bzero(D_801F5388[n], 0x100);
            D_801F5078[n] = resultTextToVram2(D_801F5B58[i], D_801F5248[n], D_801F52E8[n], n, 1, D_801F5388[n], 4);
            D_801F5078[n] = (0x60 - D_801F5078[n]) / 2;
            n++;
        }
    }
    DrawSync(0);
    for (i = 0; i < n; i++) {
        func_8003D504(D_801F5248[i]);
        func_8003D504(D_801F52E8[i]);
        func_8003D504(D_801F5388[i]);
    }
    m = n;
    for (i = 0; i < 0x90; i++) {
        if (D_801F57C8[i] != 0) {
            ElementUse *t = D_801F5030;

            t += D_801F57C8[i];
            D_801F5118[n] |= D_801F2750[t->bB & 0x3F] - 1;
            D_801F5248[n] = func_8003D8F4(0x100, 0, 3);
            D_801F52E8[n] = func_8003D8F4(0x100, 0, 3);
            D_801F5388[n] = func_8003D8F4(0x100, 0, 3);
            bzero(D_801F5248[n], 0x100);
            bzero(D_801F52E8[n], 0x100);
            bzero(D_801F5388[n], 0x100);
            D_801F5078[n] = resultTextToVram2(D_801F57C8[i], D_801F5248[n], D_801F52E8[n], n, 1, D_801F5388[n], 4);
            D_801F5078[n] = (0x60 - D_801F5078[n]) / 2;
            n++;
        }
    }
    DrawSync(0);
    for (i = m; i < n; i++) {
        func_8003D504(D_801F5248[i]);
        func_8003D504(D_801F52E8[i]);
        func_8003D504(D_801F5388[i]);
    }
}

/* Open the places in the grid of one character for the stars so far. Nothing here calls it. */
void gridOpenPlaces(u8 a) {
    s32 i, j, k;
    u32 v;
    u8 r;
    Character *c = &D_8006EBC8.chars[a];
    u16 *q = &D_8006EBC8.h30B4[a * 8];

    for (i = 0; i < D_8006EBC8.h30AC; i++) {
        v = D_801F5024[i * 8 + c->b3];
        if (v != 0xFF) {
            r = v / 10;
            q[r] |= 1 << (v % 10);
        }
    }
    for (i = 0; i < 0x30; i++) {
        c->h40[i] |= 0x4000;
    }
    for (i = 0, k = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            if ((c->h30[i] >> j) & 1) {
                if ((q[i] >> j) & 1) {
                    c->h40[k] &= 0xBFFF;
                } else {
                    c->h40[k] |= 0x4000;
                }
                k++;
            }
        }
    }
}

/* Rebuild the learned-element bits, first for the party of three, then for everyone else. */
void gridRebuildAll(void) {
    s32 i, j, k, n;
    u8 v;
    Character *c;
    u16 *q;
    Fighter *e;

    for (i = 0; i < 3; i++) {
        if (D_801F4FD0[i] != 0xFF) {
            c = &D_8006EBC8.chars[D_801F4FD0[i]];
            q = &D_8006EBC8.h30B4[D_801F4FD0[i] * 8];
            e = &D_801F29A8[i];
            memmove(D_801F5DB8[i].learned, q, 0x10);
            for (j = 0; j < D_8006EBC8.h30AC + 1; j++) {
                v = D_801F5024[j * 8 + c->b3];
                if (v != 0xFF) {
                    if ((c->h30[(u8)(v / 10U)] >> (u8)(v % 10U)) & 1) {
                        q[(u8)(v / 10U)] |= 1 << (u8)(v % 10U);
                    }
                }
            }
            for (j = 0; j < 8; j++) {
                D_801F5DB8[i].learned[j] = ~D_801F5DB8[i].learned[j];
                D_801F5DB8[i].learned[j] &= q[j];
            }
            for (j = 0; j < 0x30; j++) {
                c->h40[j] |= 0x4000;
                e->c.h40[j] |= 0x4000;
            }
            for (j = 0, k = 0; j < 8; j++) {
                for (n = 0; n < 10; n++) {
                    if ((c->h30[j] >> n) & 1) {
                        if ((q[j] >> n) & 1) {
                            c->h40[k] &= 0xBFFF;
                            e->c.h40[k] &= 0xBFFF;
                        } else {
                            c->h40[k] |= 0x4000;
                            e->c.h40[k] |= 0x4000;
                        }
                        k++;
                    }
                }
            }
        }
    }
    for (i = 0; i < 0x2C; i++) {
        if (D_801F4FD0[0] != i && D_801F4FD0[1] != i && D_801F4FD0[2] != i) {
            c = &D_8006EBC8.chars[i];
            q = &D_8006EBC8.h30B4[i * 8];
            for (j = 0; j < D_8006EBC8.h30AC + 1; j++) {
                v = D_801F5024[j * 8 + c->b3];
                if (v != 0xFF) {
                    if ((c->h30[(u8)(v / 10U)] >> (u8)(v % 10U)) & 1) {
                        q[(u8)(v / 10U)] |= 1 << (u8)(v % 10U);
                    }
                }
            }
            for (j = 0; j < 0x30; j++) {
                c->h40[j] |= 0x4000;
            }
            for (j = 0, k = 0; j < 8; j++) {
                for (n = 0; n < 10; n++) {
                    if ((c->h30[j] >> n) & 1) {
                        if ((q[j] >> n) & 1) {
                            c->h40[k] &= 0xBFFF;
                        } else {
                            c->h40[k] |= 0x4000;
                        }
                        k++;
                    }
                }
            }
        }
    }
}

/* What a stat gains at the next star, a is how far it is from its value at 99 stars: a / (101 - stars), times 0 to 2 by chance. */
u32 growthRandom(s32 a) {
    u32 x;
    s32 k;

    x = (u16)func_80019690(1, 999);
    k = a * 1000;
    x *= k;
    x = x / D_801F5E9C;
    x *= 2;
    if (x % 1000000 >= 500000) {
        x += 1000000;
    }
    return x / 1000000;
}

/* After a new star: whoever was not in the battle gets the growth of this star now (the others have it),
 * then the growth for the next star is chosen, for everybody. So it is known, and saved, one star ahead. */
void growthNextStar(s32 id) {
    Character *p = &D_8006EBC8.chars[id];
    MostStats *q = &D_801F5038[id];

    if (D_801F4FD0[0] != id && D_801F4FD0[1] != id && D_801F4FD0[2] != id) {
        p->h16 += p->hBE;
        p->hB8 += p->hBE;
        p->b18 += p->bC1;
        p->b19 += p->bC5;
        p->b1A += p->bC3;
        p->b1B += p->bC7;
        p->b1C += p->bC9;
        p->b1D += p->bCB;
    }
    D_801F5E9C = 0x65 - D_80071C74;
    p->bC1 = p->bC3 = p->bC5 = p->bC7 = p->bC9 = p->bCB = p->hBE = 0;
    p->hBC = p->h16;
    p->bC0 = p->b18;
    p->bC2 = p->b1A;
    p->bC4 = p->b19;
    p->bC6 = p->b1B;
    p->bC8 = p->b1C;
    p->bCA = p->b1D;
    if (q->hp > p->h16) {
        p->hBE = growthRandom(q->hp - p->h16) + 2;
        if (q->hp < p->h16 + p->hBE) {
            p->hBE = q->hp - p->h16;
        }
    }
    if (q->b2 > p->b18) {
        p->bC1 = growthRandom(q->b2 - p->b18);
        if (q->b2 < p->b18 + p->bC1) {
            p->bC1 = q->b2 - p->b18;
        }
    }
    if (q->b4 > p->b1A) {
        p->bC3 = growthRandom(q->b4 - p->b1A);
        if (q->b4 < p->b1A + p->bC3) {
            p->bC3 = q->b4 - p->b1A;
        }
    }
    if (q->b3 > p->b19) {
        p->bC5 = growthRandom(q->b3 - p->b19);
        if (q->b3 < p->b19 + p->bC5) {
            p->bC5 = q->b3 - p->b19;
        }
    }
    if (q->b5 > p->b1B) {
        p->bC7 = growthRandom(q->b5 - p->b1B);
        if (q->b5 < p->b1B + p->bC7) {
            p->bC7 = q->b5 - p->b1B;
        }
    }
    if (q->b6 > p->b1C) {
        p->bC9 = growthRandom(q->b6 - p->b1C);
        if (q->b6 < p->b1C + p->bC9) {
            p->bC9 = q->b6 - p->b1C;
        }
    }
    if (q->b7 > p->b1D) {
        p->bCB = growthRandom(q->b7 - p->b1D);
        if (q->b7 < p->b1D + p->bCB) {
            p->bCB = q->b7 - p->b1D;
        }
    }
}

/* What the battles until the next star bring on top of the growth a of that star: a * D_801F5E9E / 10, rounded. */
double growthOfBattles(s16 a) {
    u8 b[8];

    double v;
    double r;
    double w;
    double d;
    s32 i;

    short s;
    v = func_801EA070(a);
    s = D_801F5E9E;
    w = 1.0;
    d = func_801EA070(s);
    if (s < 0) {
        d = func_800188B4(d, 256.0);
    }
    r = func_801EA190(v, func_801EA7A0(d, 10.0));
    for (i = 0; i < 6; i++) {
        b[i] = 0;
        if (__gedf2(r, w) >= 0) {
            do {
                r = func_801EA590(r, w);
                b[i]++;
            } while (func_801EAAD0(func_801EA590(r, w), w) > 0);
        }
        w = func_801EA7A0(w, 10.0);
    }
    for (i = 5; i > 0; i--) {
        if (b[i] >= 5) {
            b[i - 1]++;
        }
    }
    s = (s8)b[0];
    d = func_801EA070(s);
    if (s < 0) {
        d = func_800188B4(d, 256.0);
    }
    return d;
}

/* the double operators call this build's own copies of the libgcc routines */
__asm__(".set __floatsidf, func_801EA070");
__asm__(".set __adddf3, func_800188B4");
__asm__(".set __subdf3, func_801EA590");
__asm__(".set __divdf3, func_801EA7A0");
__asm__(".set __muldf3, func_801EA190");
__asm__(".set __gtdf2, func_801EAAD0");
__asm__(".set __fixunsdfsi, func_8002872C");
/* What a battle without a star brings: a: the stat at the last star, b: what the battles can add until the next one, c: the stat now.
 * Half of what is missing, times the square root of points / all points, rounded. */
u16 growthOfBattle(s16 a, double b, s16 c) {
    double da, dc, du, de, d, r, x;
    da = a;
    dc = c;
    du = D_80071C70;
    de = D_801F5EA0;
    d = (da + b) - dc;
    r = d * func_80018694(du / de) * 0.5;
    x = r;
    if (x >= 1.0) {
        do {
            x -= 1.0;
        } while (x - 1.0 > 1.0);
    }
    if (x >= 0.5) {
        r += 1.0;
    }
    return (u32)r;
}

/* Not over the value for 99 stars. */
void growthLimit(s32 a) {
    Fighter *p = &D_801F29A8[a];
    MostStats *e = &D_801F5038[D_801F4FD0[a]];

    if (D_801F4FE8[a * 7] != 0 && e->hp < p->c.h16 + D_801F4FE8[a * 7]) {
        D_801F4FE8[a * 7] = e->hp - (u16)p->c.h16;
    }
    if (D_801F4FE8[a * 7 + 1] != 0 && e->b2 < p->c.b18 + D_801F4FE8[a * 7 + 1]) {
        D_801F4FE8[a * 7 + 1] = e->b2 - p->c.b18;
    }
    if (D_801F4FE8[a * 7 + 2] != 0 && e->b3 < p->c.b19 + D_801F4FE8[a * 7 + 2]) {
        D_801F4FE8[a * 7 + 2] = e->b3 - p->c.b19;
    }
    if (D_801F4FE8[a * 7 + 3] != 0 && e->b4 < p->c.b1A + D_801F4FE8[a * 7 + 3]) {
        D_801F4FE8[a * 7 + 3] = e->b4 - p->c.b1A;
    }
    if (D_801F4FE8[a * 7 + 4] != 0 && e->b5 < p->c.b1B + D_801F4FE8[a * 7 + 4]) {
        D_801F4FE8[a * 7 + 4] = e->b5 - p->c.b1B;
    }
    if (D_801F4FE8[a * 7 + 5] != 0 && e->b6 < p->c.b1C + D_801F4FE8[a * 7 + 5]) {
        D_801F4FE8[a * 7 + 5] = e->b6 - p->c.b1C;
    }
    if (D_801F4FE8[a * 7 + 6] != 0 && e->b7 < p->c.b1D + D_801F4FE8[a * 7 + 6]) {
        D_801F4FE8[a * 7 + 6] = e->b7 - p->c.b1D;
    }
}

__asm__(".set __ltdf2, func_801EA610");
/* Work out how much each party member's stats grow after the battle. */
void growthWorkOut(void) {
    s32 i, j, n;
    s16 gain, sum;

    double min;
    Fighter *p;

    if (!(D_8006EAC0 & 0x80)) {
        if (D_80071C74 < 99) {
            GrowthStep *e = &D_801F5020[D_80071C74];

            D_801F5EA0 = e->points * e->battles;
            gain = e->points;
            D_801F5E9E = e->tenths;
            for (i = 0, min = 0.0; i < 3; i++) {
                if (D_801F4FD0[i] != 0xFF) {
                    p = &D_801F29A8[i];
                    D_801F5DB8[i].d[0] = growthOfBattles(p->c.hBE);
                    if (D_801F5DB8[i].d[0] < min) {
                        D_801F5DB8[i].d[0] = min;
                    }
                    D_801F5DB8[i].d[1] = growthOfBattles(p->c.bC1);
                    if (D_801F5DB8[i].d[1] < min) {
                        D_801F5DB8[i].d[1] = min;
                    }
                    D_801F5DB8[i].d[2] = growthOfBattles(p->c.bC3);
                    if (D_801F5DB8[i].d[2] < min) {
                        D_801F5DB8[i].d[2] = min;
                    }
                    D_801F5DB8[i].d[3] = growthOfBattles(p->c.bC5);
                    if (D_801F5DB8[i].d[3] < min) {
                        D_801F5DB8[i].d[3] = min;
                    }
                    D_801F5DB8[i].d[4] = growthOfBattles(p->c.bC7);
                    if (D_801F5DB8[i].d[4] < min) {
                        D_801F5DB8[i].d[4] = min;
                    }
                    D_801F5DB8[i].d[5] = growthOfBattles(p->c.bC9);
                    if (D_801F5DB8[i].d[5] < min) {
                        D_801F5DB8[i].d[5] = min;
                    }
                    D_801F5DB8[i].d[6] = growthOfBattles(p->c.bCB);
                    if (D_801F5DB8[i].d[6] < min) {
                        D_801F5DB8[i].d[6] = min;
                    }
                }
            }
            D_8006EBC8.w30A8 += gain;
            if (D_8006EBC8.w30A8 > D_801F5EA0) {
                D_8006EBC8.w30A8 = D_801F5EA0;
            }
            for (i = 0; i < 3; i++) {
                if (D_801F4FD0[i] != 0xFF) {
                    p = &D_801F29A8[i];
                    if (!(p->c.wB0 & 0x80)) {
                        D_801F4FE8[i * 7] = growthOfBattle(p->c.hBC, D_801F5DB8[i].d[0], p->c.h16);
                        if (D_801F4FE8[i * 7] < 0) {
                            D_801F4FE8[i * 7] = 0;
                        }
                        D_801F4FE8[i * 7 + 1] = growthOfBattle(p->c.bC0, D_801F5DB8[i].d[1], p->c.b18);
                        if (D_801F4FE8[i * 7 + 1] < 0) {
                            D_801F4FE8[i * 7 + 1] = 0;
                        }
                        D_801F4FE8[i * 7 + 2] = growthOfBattle(p->c.bC4, D_801F5DB8[i].d[3], p->c.b19);
                        if (D_801F4FE8[i * 7 + 2] < 0) {
                            D_801F4FE8[i * 7 + 2] = 0;
                        }
                        D_801F4FE8[i * 7 + 3] = growthOfBattle(p->c.bC2, D_801F5DB8[i].d[2], p->c.b1A);
                        if (D_801F4FE8[i * 7 + 3] < 0) {
                            D_801F4FE8[i * 7 + 3] = 0;
                        }
                        D_801F4FE8[i * 7 + 4] = growthOfBattle(p->c.bC6, D_801F5DB8[i].d[4], p->c.b1B);
                        if (D_801F4FE8[i * 7 + 4] < 0) {
                            D_801F4FE8[i * 7 + 4] = 0;
                        }
                        D_801F4FE8[i * 7 + 5] = growthOfBattle(p->c.bC8, D_801F5DB8[i].d[5], p->c.b1C);
                        if (D_801F4FE8[i * 7 + 5] < 0) {
                            D_801F4FE8[i * 7 + 5] = 0;
                        }
                        D_801F4FE8[i * 7 + 6] = growthOfBattle(p->c.bCA, D_801F5DB8[i].d[6], p->c.b1D);
                        if (D_801F4FE8[i * 7 + 6] < 0) {
                            D_801F4FE8[i * 7 + 6] = 0;
                        }
                        growthLimit(i);
                    }
                }
            }
        }
    } else if (D_80071C74 < 99) {
        resultSound(0x14);
        D_801F2729 = 1;
        D_801F2728 = 1;
        for (i = 0; i < 3; i++) {
            if (D_801F4FD0[i] != 0xFF && !(D_801F29A8[i].c.wB0 & 0x80)) {
                D_801F4FE8[i * 7] = D_801F29A8[i].c.hBE;
                D_801F4FE8[i * 7 + 1] = D_801F29A8[i].c.bC1;
                D_801F4FE8[i * 7 + 2] = D_801F29A8[i].c.bC5;
                D_801F4FE8[i * 7 + 3] = D_801F29A8[i].c.bC3;
                D_801F4FE8[i * 7 + 4] = D_801F29A8[i].c.bC7;
                D_801F4FE8[i * 7 + 5] = D_801F29A8[i].c.bC9;
                D_801F4FE8[i * 7 + 6] = D_801F29A8[i].c.bCB;
                growthLimit(i);
            }
        }
        D_8006EBC8.w30A8 = 0;
        D_8006EBC8.h30AC++;
        D_8006EBC8.h30AE++;
        if (D_8006EBC8.h30AC < 99) {
            gridRebuildAll();
        } else {
            D_801F2728 = 2;
        }
    }
    for (n = i = 0; i < 3; i++) {
        sum = 0;
        for (j = 0; j < 7; j++) {
            sum |= D_801F4FE8[i * 7 + j];
        }
        if (sum) {
            D_801F5014[n++] = i;
        }
    }
}

/* Work everything out, if the battle was won. */
void resultWorkOut(void) {
    if (D_8006EBC1 == 0) {
        growthWorkOut();
        resultDrops();
        if (D_801F5E93 != 0) {
            D_801F2714 = (D_801F2714 * 0x7D) / 100;
        }
        resultNameDrops();
    }
    func_8003D504(D_801F5020);
    func_8003D504(D_801F5028);
    func_8003D504(D_801F5024);
    func_8003D504(D_801F5034);
    func_8003D504(D_801F5038);
    D_801F27E1 += 1;
}

/* Is nobody hurt? */
u8 healNobodyHurt(void) {
    u8 r = 1;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_801F4FD0[i] != 0xFF && !(D_801F29A8[i].c.wB0 & 0x80) && D_801F29A8[i].c.hB8 < D_801F29A8[i].c.h16) {
            r = 0;
            D_801F2890++;
        }
    }
    return r;
}

/* Put the elements in order: for more than one who is hurt first those that heal all, the strongest first. */
void healSortElements(u16 *a, u16 *b) {
    s32 cnt[6];
    s32 i, j, k, n;

    for (i = 0; i < 0x90; i++)
        D_801F5568[i] = D_801F5698[i] = 0;
    for (i = 5; i >= 0; i--)
        cnt[i] = 0;
    for (i = 0; i < D_801F2724; i++) {
        u16 v = a[i];
        ElementUse *g = &D_801F5030[v];
        u8 f = g->heals;

        k = f & 3;
        if ((f & 0x80) != 0) {
            D_801F5568[k * 0x30 + cnt[k * 2]] = v;
            D_801F5698[k * 0x30 + cnt[k * 2]] = b[i];
            cnt[k * 2]++;
        } else {
            {
                s32 o = k * 2;
                s32 m = (o + k) * 0x10;
                s32 h = cnt[o + 1] + 0x18;

                D_801F5568[m + h] = v;
            }
            {
                s32 h = cnt[k * 2 + 1] + 0x18;

                D_801F5698[k * 0x30 + h] = b[i];
            }
            cnt[k * 2 + 1]++;
        }
    }
    if (D_801F2890 >= 2) {
        n = 0;
        for (i = 2; i >= 0; i--) {
            for (j = 0; j < cnt[i * 2]; j++) {
                a[n] = D_801F5568[i * 0x30 + j];
                b[n] = D_801F5698[i * 0x30 + j];
                n++;
            }
        }
        for (i = 2; i >= 0; i--) {
            for (j = 0; j < cnt[i * 2 + 1]; j++) {
                s32 h = j + 0x18;

                a[n] = D_801F5568[i * 0x30 + h];
                b[n] = D_801F5698[i * 0x30 + h];
                n++;
            }
        }
    } else {
        n = 0;
        for (i = 2; i >= 0; i--) {
            for (j = 0; j < cnt[i * 2 + 1]; j++) {
                s32 h = j + 0x18;

                a[n] = D_801F5568[i * 0x30 + h];
                b[n] = D_801F5698[i * 0x30 + h];
                n++;
            }
        }
        for (i = 2; i >= 0; i--) {
            for (j = 0; j < cnt[i * 2]; j++) {
                a[n] = D_801F5568[i * 0x30 + j];
                b[n] = D_801F5698[i * 0x30 + j];
                n++;
            }
        }
    }
}

/* Count equal ones. */
void healCountEqual(void) {
    u8 pad[0x18];
    s32 i, j, n = 0;

    for (i = 0; i < D_801F2724; i++) {
        for (j = 0; j < 0x90; j++) {
            if (D_801F5B58[j] == D_801F5568[i]) {
                D_801F5C88[j]++;
                break;
            }
            if (D_801F5B58[j] == 0) {
                n++;
                D_801F5B58[j] = D_801F5568[i];
                D_801F5C88[j] = 1;
                break;
            }
        }
    }
    D_801F2724 = n;
    healSortElements(D_801F5B58, D_801F5C88);
}

/* Line of an element in the stock, a new one if there is none. */
u16 healStockLine(u16 a0) {
    u8 r = 1;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8.h2B98[i] == a0) {
            r = 0;
            break;
        }
    }
    if (r) {
        for (i = 0; i < 0xC0; i++) {
            if (D_8006EBC8.h2B98[i] == 0) {
                D_8006EBC8.h2B98[i] = a0;
                break;
            }
        }
    }
    return i;
}

/* Which elements can heal: those in the grids up to the level that is left, and those in the stock. */
s32 healFindElements(void) {
    s32 i, j;
    u8 r;

    if (D_8006EB5D & 3) {
        return 1;
    }
    r = healNobodyHurt();
    if (r == 0) {
        for (i = 0; i < 3; i++) {
            Fighter *p = &D_801F29A8[i];
            s32 o = i * sizeof(Fighter);

            if (D_801F4FD0[i] != 0xFF && (p->c.wB0 & 0x80) == 0 && p->s.h2 >= 0) {
                j = (p->s.h2 + 1) * 10 - 1;
                if (j >= 0) {
                    do {
                        if ((((Fighter *)((u8 *)D_801F29A8 + (j * 2 + o)))->gridState[0] & 0xC1) == 0 && p->grid[j] < 0x80) {
                            s32 h = p->grid[j];
                            ElementUse *e = D_801F5030;

                            e += h;
                            if (e->bB & 0x40) {
                                if ((e->heals & 0x40) == 0) {
                                    D_801F5568[D_801F2724] = h;
                                    D_801F2724++;
                                } else {
                                    u32 m = ((Fighter *)((u8 *)D_801F29A8 + (j * 2 + o)))->gridSave[0];

                                    if (m != 0xFFFF) {
                                        if ((m & 1) == 0) {
                                            s32 z = healStockLine(h);

                                            D_8006EBC8.b2D18[z] += D_8006EBC8.b3374[m >> 1] & 7;
                                            D_8006EBC8.b3374[(u16)(m >> 1)] &= 0xF0;
                                        } else {
                                            s32 z = healStockLine(h);
                                            s32 q = m >> 1;

                                            D_8006EBC8.b2D18[z] += (D_8006EBC8.b3374[q] & 0x70) >> 4;
                                            D_8006EBC8.b3374[(u16)q] &= 0xF;
                                        }
                                    }
                                }
                            }
                        }
                    } while (--j >= 0);
                }
            }
        }
        for (i = 0; i < 0xC0; i++) {
            if (D_8006EBC8.h2B98[i] != 0 && D_8006EBC8.b2D18[i] != 0) {
                s32 h = D_8006EBC8.h2B98[i];
                ElementUse *e = &D_801F5030[h];

                if (e->bB & 0x40) {
                    if (e->heals & 0x40) {
                        D_801F57C8[D_801F2725] = h;
                        D_801F58F8[D_801F2725] = i;
                        D_801F2725++;
                    }
                }
            }
        }
        if (D_801F2724 != 0) {
            healCountEqual();
        }
        if (D_801F2724 == 0 && D_801F2725 == 0) {
            r = 1;
        }
    }
    return r;
}

/* Heal one by a0. */
u8 healOne(s32 a0, u8 a1) {
    u8 r = 0;
    Fighter *p;

    if (D_801F4FD0[a1] != 0xFF) {
        p = &D_801F29A8[a1];
        if (!(p->c.wB0 & 0x80) && p->c.hB8 < p->c.h16) {
            p->c.hB8 += a0;
            r = 1;
            if (p->c.hB8 >= p->c.h16) {
                p->c.hB8 = p->c.h16;
            }
        }
    }
    return r;
}

/* Use one element. */
void healUseElement(u16 a0) {
    ElementUse *p;
    u8 b;
    s16 v;
    s32 i;

    p = &D_801F5030[a0];
    b = p->heals;
    v = D_801F2894[b & 3];
    if (b & 0x80) {
        for (i = 0; i < 3; i++)
            healOne(v, i);
    } else {
        for (i = 0; i < 3; i++) {
            if (healOne(v, i))
                break;
        }
    }
}

/* Heal; a: not with those from the stock. */
void healParty(u8 a) {
    u8 r = 0;
    s32 i;
    u8 n;
    u8 m;

    if (((D_8006EBC1 != 1) && (D_8006EBC1 != 3)) && (D_8006EBC1 != 4)) {
        D_8006401D = 1;
        for (i = 0; i < D_801F2724; i++) {
            if (D_801F5B58[i] != 0) {
                m = D_801F5C88[i];
                while (m != 0) {
                    healUseElement(D_801F5B58[i]);
                    m--;
                    if (1) {
                        r = healNobodyHurt();
                        if (r) {
                            break;
                        }
                    }
                }
                D_801F5C88[i] -= m;
                r = healNobodyHurt();
                if (r) {
                    break;
                }
            }
        }
        for (i++; i < D_801F2724; i++) {
            D_801F5C88[i] = 0;
        }
        if ((r == 0) && (a == 0)) {
            for (i = 0; i < D_801F2725; i++) {
                if (D_801F57C8[i] != 0) {
                    n = D_8006EBC8.b2D18[D_801F58F8[i]];
                    m = n;
                    while (n != 0) {
                        healUseElement(D_801F57C8[i]);
                        n--;
                        if ((--D_8006EBC8.b2D18[D_801F58F8[i]]) == 0) {
                            D_8006EBC8.h2B98[D_801F58F8[i]] = 0;
                        }
                        if (healNobodyHurt()) {
                            break;
                        }
                    }
                    D_801F5A28[i] = m - n;
                    if (healNobodyHurt()) {
                        break;
                    }
                }
            }
        }
    }
}

/* Add what a character has gained. */
void growthAdd(u8 a) {
    Fighter *p = &D_801F29A8[a];

    p->c.h16 += D_801F4FE8[a * 7];
    if (p->c.h16 >= 1000) {
        p->c.h16 = 999;
    }
    p->c.hB8 += D_801F4FE8[a * 7];
    if (p->c.hB8 >= 1000) {
        p->c.hB8 = 999;
    }
    p->c.b18 += D_801F4FE8[a * 7 + 1];
    p->c.b19 += D_801F4FE8[a * 7 + 2];
    p->c.b1A += D_801F4FE8[a * 7 + 3];
    p->c.b1B += D_801F4FE8[a * 7 + 4];
    p->c.b1C += D_801F4FE8[a * 7 + 5];
    p->c.b1D += D_801F4FE8[a * 7 + 6];
}

/* 30 frames without buttons. */
static __inline__ void waitFrames(void) {
    while (--D_801F289A != 0) {
        func_8003E444();
        D_801F2998[0] = 0;
        DrawSync(0);
        VSync(0);
    }
    D_801F289A = 0x1E;
}

/* One character after the other shows what it has gained; yes goes on. */
void growthShowNext(void) {
    if (D_801F2728 == 0) {
        if (D_801F2718 != 0) {
            if (D_801F5014[0] != 0xFF) {
                growthAdd(D_801F5014[0]);
            }
            D_801F2718 = 0;
            D_801F2998[0] = 0;
            waitFrames();
        }
        if (D_801F2998[0] == 5) {
            func_8002BC2C(D_8007E9E8);
            D_801F2998[0] = 0;
            D_801F5014[0] = D_801F5014[1];
            D_801F5014[1] = D_801F5014[2];
            D_801F5014[2] = 0xFF;
            resultSound(8);
            if (D_801F5014[0] != 0xFF) {
                growthAdd(D_801F5014[0]);
            }
            if (D_801F5014[0] == 0xFF) {
                D_801F27E7 = 2;
            }
            waitFrames();
        }
        D_801F501C[2] = 0;
        D_801F501C[1] = 0;
        D_801F501C[0] = 0;
        if (D_801F5014[0] != 0xFF) {
            D_801F5018[D_801F5014[0]] = 1;
            D_801F501C[D_801F5014[0]] = 1;
            D_801F2998[0] = 0;
        }
    } else if (D_801F2998[0] == 5) {
        func_8002BC2C(D_8007E9E8);
        D_801F2998[0] = 0;
        D_801F2728 = 0;
    }
}

/* The first page: work everything out, then show it. */
void resultPageGrowth(void) {
    if (D_8006EB5D & 3) {
        D_801F27E7 = 2;
        return;
    }
    if (D_801F2718 == 1) {
        resultWorkOut();
        D_801F2998[0] = 0;
        D_801F2718 = 2;
        return;
    }
    growthShowNext();
}

/* Fade out. */
s32 resultFadeOut(void) {
    s32 r = 1;

    while (func_80044DD4() != 0) {
    }
    if (D_801F289C != 0) {
        func_8002E430(0xFF, 0xFF, 0xFF, -1, 0x1E);
        resultSound(0x41);
        D_801F27E9 = 1;
        D_801F289C = 0;
    } else {
        D_801F289D++;
        if (D_801F289D >= 0x1E) {
            r = 0;
        }
    }
    return r;
}

/* The buttons in the menu for healing. */
void healMenu(void) {
    switch (D_801F2998[0]) {
    case 2:
        D_801F2722++;
        if (D_801F2722 >= 3) {
            D_801F2722 = 0;
        }
        resultSound(1);
        break;
    case 4:
        D_801F2722--;
        if (D_801F2722 < 0) {
            D_801F2722 = 2;
        }
        resultSound(1);
        break;
    case 5:
        func_8002BC2C(D_8007E9E8);
        D_801F2998[0] = 0;
        if (D_801F2722 != 2) {
            if (D_8006EBC8.w30B0 & 1) {
                D_8006EBC8.h2310[0x1E8] = D_801F2722;
            }
            resultNameHealElements();
            healParty(D_801F272C[D_801F2722]);
            resultSound(8);
            D_801F27E7 = 4;
            D_801F2998[0] = 0;
        } else {
            resultSound(8);
            D_801F27E7 = 5;
            D_801F2998[0] = 0;
            while (--D_801F289A != 0) {
                func_8003E444();
                D_801F2998[0] = 0;
                DrawSync(0);
                VSync(0);
            }
            D_801F289A = 0x1E;
        }
        break;
    case 6:
        resultSound(6);
        D_801F27E7 = 5;
        D_801F2998[0] = 0;
        break;
    }
}

static __inline__ s32 chk(u8 x) {
    s32 r = 1;

    if (x == 0) {
        r = 1;
    }
    if (x == 1) {
        r = 1;
    }
    return r;
}
/* The pages one after the other. */
u8 resultPages(void) {
    u8 r = 1;
    u8 k = 0;
    unsigned char new_var;

    new_var = chk(r);
    switch (D_801F27E7) {
    case 1:
        if ((++D_801F28A0) >= 4) {
            resultPageGrowth();
        }
        break;
    case 2:
        if (new_var) {
            k = healFindElements();
            if (D_8006EBC8.w30B0 & 1) {
                D_801F2722 = D_8006EBC8.h2310[0x1E8];
            }
        }
        D_801F27E7 = (k * 2) + 3;
        break;
    case 3:
        healMenu();
        break;
    case 4:
        if (D_8006EB5D & 3) {
            D_801F27E7 = 6;
        } else if (D_801F2998[0] == 5) {
            func_8002BC2C(D_8007E9E8);
            D_801F2998[0] = 0;
            resultSound(8);
            D_801F27E7 = 5;
        }
        break;
    case 5:
        if (D_8006EB5D & 3) {
            D_801F27E7 = 6;
        } else {
            D_801F27E6 = 6;
            if (D_801F2998[0] == 5) {
                func_8002BC2C(D_8007E9E8);
                D_801F2998[0] = 0;
                D_801F27E7 = 6;
                resultSound(8);
                while ((--D_801F289A) != 0) {
                    func_8003E444();
                    D_801F2998[0] = 0;
                    DrawSync(0);
                    VSync(0);
                }
                D_801F289A = 0x1E;
            }
        }
        break;
    case 6:
        D_801F2998[0] = 0;
        D_801F272A = 1;
        r = resultFadeOut();
        break;
    }
    return r;
}

/* One frame of the screen; 0: it is over. */
u8 resultFrame(void) {
    s32 r = 1;

    if (D_801F2727 != 0) {
        if (D_8006EB5D & 3)
            goto end;
        resultDrawPause();
    } else {
        r = ((s32 (*)(void))resultPages)(); /* FAKE: its result is a byte */
        if (!(D_8006EB5D & 3)) {
            resultMoveWindows();
        } else if (D_801F28A4 != 0) {
            D_801F27E7 = 1;
            D_801F28A4 = 0;
        }
    }
    if (!(D_8006EB5D & 3)) {
        resultDrawCornerSign();
        resultDrawParty();
        resultDrawPage();
        resultDrawPortraits();
        resultDrawBackground();
    }
end:
    return r;
}

/* Take up to n of item id from the inventory; returns how many were taken. */
u8 itemTake(u16 id, s16 n) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8.h2B98[i] == id) {
            s16 c = D_8006EBC8.b2D18[i];

            r = c;
            if (r - n <= 0) {
                D_8006EBC8.b2D18[i] = 0;
                D_8006EBC8.h2B98[i] = 0;
                /* FAKE: leaves no code; the nesting raises the weight of r, so it gets its register first */
                do {
                    do {
                        do {
                            do {
                                do {
                                    do {
                                        do {
                                            do {
                                                if (r)
                                                    c = 1;
                                            } while (0);
                                        } while (0);
                                    } while (0);
                                } while (0);
                            } while (0);
                        } while (0);
                    } while (0);
                } while (0);
            } else {
                r = n;
                D_8006EBC8.b2D18[i] = c - n;
            }
        }
    }
    return r;
}

/* Write everything to the save data. */
s32 resultSave(void) {
    u8 ok[8];
    s32 i, j;
    u32 v;
    u32 n;
    u8 f;
    s32 o, r;
    SaveData *g, *s;
    Fighter *e, *row;
    u32 m;

    DrawSync(0);
    VSync(0);
    for (i = 0, g = &D_8006EBC8; i < 3; i++) {
        row = &D_801F29A8[i];
        o = i * sizeof(Fighter);
        if ((D_8006EB5D & 1) == 0 && D_801F4FD0[i] != 0xFF) {
            ok[i] = 1;
            row->c.wB4 = 0;
            row->c.wB0 &= 0x39;
            if (D_8006EBBE == 0x1D8 && D_8006EBC1 != 2) {
                row->c.wB0 = 0;
                e = row;
            } else {
                e = row;
            }
            if (e->c.hB8 > e->c.h16) {
                e->c.hB8 = e->c.h16;
            }
            if (e->c.wB0 & 0x80) {
                ok[i] = 0;
            }
            if (e->c.hB8 == 0) {
                e->c.hB8 = 1;
            }
            for (j = 0; j < 0x50; j++) {
                ElementUse *q = &D_801F5030[e->grid[j]];

                if (q->heals & 0x40) {
                    v = ((Fighter *)((u8 *)D_801F29A8 + (j * 2 + o)))->gridSave[0];
                    if (v != 0xFFFF) {
                        /* top up the stack from the inventory, to at most 5 */
                        if ((v & 1) == 0) {
                            s = (SaveData *)((v >> 1) + (s32)g);
                            m = s->b3374[0] & 7;
                            n = (u8)m;
                            if (m)
                                m = 1; /* FAKE: leaves no code, keeps m alive */
                            if (n < 5) {
                                r = 5;
                                r -= n;
                                r = ((s32 (*)(u16, s16))itemTake)(e->grid[j], r); /* FAKE: its result is a byte */
                                s->b3374[0] = (s->b3374[0] & 0x70) | (n + r);
                            }
                        } else {
                            s = (SaveData *)((v >> 1) + (s32)g);
                            m = s->b3374[0] & 0x70;
                            n = (u8)m >> 4;
                            if (n < 5) {
                                r = 5;
                                r -= n;
                                r = ((s32 (*)(u16, s16))itemTake)(e->grid[j], r); /* FAKE: its result is a byte */
                                s->b3374[0] = (s->b3374[0] & 7) | ((n + r) << 4);
                            }
                        }
                    }
                }
            }
            memmove((u8 *)(D_801F4FD0[i] * sizeof(Character) + (s32)g), e, sizeof(Character));
        }
    }
    if (D_801F2729 != 0 && D_80071C74 < 99) {
        for (i = 0; i < 0x2C; i++) {
            growthNextStar(i);
        }
    }
    D_8006EBC8.money += D_801F2714;
    if (D_8006EBC8.money > 9999999) {
        D_8006EBC8.money = 9999999;
    }
    for (i = 0; i < 6; i++) {
        if (D_801F5058[i] & 0x8000) {
            f = 1;
            for (j = 0; j < 0xC0; j++) {
                if (D_801F5048[i] != 0 && D_801F5048[i] == D_8006EBC8.h2B98[j]) {
                    D_8006EBC8.b2D18[j]++;
                    if (D_8006EBC8.b2D18[j] >= 100) {
                        D_8006EBC8.b2D18[j] = 99;
                    }
                    f = 0;
                    break;
                }
            }
            if (f) {
                for (j = 0; j < 0xC0; j++) {
                    if (D_801F5048[i] != 0 && D_8006EBC8.h2B98[j] == 0) {
                        D_8006EBC8.h2B98[j] = D_801F5048[i];
                        D_8006EBC8.b2D18[j] = 1;
                        break;
                    }
                }
            }
        } else {
            f = 1;
            for (j = 0; j < 0x180; j++) {
                if (D_801F5048[i] != 0 && D_801F5048[i] == D_8006EBC8.h2718[j]) {
                    D_8006EBC8.b2A18[j]++;
                    if (D_8006EBC8.b2A18[j] >= 100) {
                        D_8006EBC8.b2A18[j] = 99;
                    }
                    f = 0;
                    break;
                }
            }
            if (f) {
                for (j = 0; j < 0x180; j++) {
                    if (D_801F5048[i] != 0 && D_8006EBC8.h2718[j] == 0) {
                        D_8006EBC8.h2718[j] = D_801F5048[i];
                        D_8006EBC8.b2A18[j] = 1;
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8.h2B98[i] == 0) {
            D_8006EBC8.b2D18[i] = 0;
        }
        if (D_8006EBC8.b2D18[i] == 0) {
            D_8006EBC8.h2B98[i] = 0;
        }
        if (D_8006EBC8.b2D18[i] >= 100) {
            D_8006EBC8.b2D18[i] = 99;
        }
    }
    DrawSync(0);
    VSync(0);
    func_8003CCB0();
    func_8003B2E8();
    if ((D_8006EB5D & 3) == 0) {
        func_8003D504(D_801F5030);
        func_8003D504(D_801F502C);
        func_80041C0C(D_8006EB18);
        func_8003D504(D_8006EB18);
    }
    DrawSync(0);
    VSync(0);
    DrawSync(0);
    VSync(0);
    SetDispMask(1);
}

/* The whole screen; called from the battle. */
void resultMain(void) {
    RECT r;
    u8 k = 1;

    setRECT(&r, 0x200, 0x100, 0xC0, 0x100);
    ClearImage(&r, 0, 0, 0);
    D_801F5EA4 = D_8006B3E8;
    D_8006B3E8 = 0x3F;
    ((struct { u8 pad[0xC]; s32 wC; } *)D_8007E9E8)->wC = 0;
    func_8002BC2C(D_8007E9E8);
    resultLeaveBattle();
    D_8006B43E = 0;
    resultLoadTables();
    D_801F2998[0] = 0;
    if (D_8006EBC1 == 1 || D_8006EBC1 == 3 || D_8006EBC1 == 4 || D_8006EBBE == 0x1DD) {
        D_801F2726 = 0;
        SetDispMask(0);
    }
    func_8002E430(0x40, 0x40, 0x40, 3, 0);
    func_8002E430(0, 0, 0, -1, 0x3C);
    func_8002E2EC(0, 0, 0, -1, 0);
    resultLoadNext();
    resultSound(0x47);
    resultFrameBegin();
    resultFrameEnd();
    resultFrameBegin();
    resultFrameEnd();
    resultFrameBegin();
    resultFrameEnd();
    D_801F272A = 0;
    while (k) {
        resultFrameBegin();
        SetRotMatrix(D_8007ED6C);
        SetTransMatrix(D_8007ED6C);
        resultNextLoaded();
        k = resultFrame();
        resultFrameEnd();
        D_801F271C++;
    }
    while (func_80044DD4() != 0) {
    }
    resultSave();
    D_8006B3E8 = D_801F5EA4;
}

INCLUDE_RODATA("asm/ov_result/nonmatchings/result_801EA000", D_801F2704);
