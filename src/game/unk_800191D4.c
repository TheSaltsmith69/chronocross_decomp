#include "game.h"

/* The start of a battle, random numbers, the texts of the archive, the data of a new game, the
 * main loop that runs one program after the other, and what has to be set up first. */

#define ENCT_ADDR   ((void *)0x801EE000)     /* ov_enct, start of a battle */
#define RESULT_ADDR ((void *)0x801EA000)     /* ov_result, its end */
#define CD_FILES    ((void *)0x80780000)     /* in the memory of a developer's machine */

/* Files. */
#define FILE_BATTLE       11
#define FILE_ENCT         12
#define FILE_BATTLE_SONG  13
#define FILE_BATTLE_SOUND 14
#define FILE_SOUND        19
#define FILE_EFFECTS      20
#define FILE_START        0x79       /* the characters, "lv99 data", which places the stars open */
#define FILE_NEW_GAME     0x7D       /* the same for a new game */
#define FILE_STAR_PLACES  0x7F
#define FILE_ELEMENT_USE  0x8F

/* D_8006CE2C.now, but the main loop reads it as a byte. */
#define RUNNING (*(u8 *)&D_8006CE2C >> 4)

typedef struct { u8 b[0x4000]; } Song;
typedef struct { s32 n; s32 offsets[1]; } TextArchive;

extern TextArchive D_8005783C;
extern u16 D_80064020[8];            /* places of a grid that are open at the start */
extern u8 D_80064030[0x100];         /* random numbers */
extern u16 D_80064130[0x18];         /* variables of the monsters' scripts at the start */
extern DiscLayout D_80064160;
extern void *D_8006EA88;             /* the battle program */
extern FileLoad D_8006EA98[];
extern FileLoad D_8006EB20[];
extern NewCharacter *D_8006EB48;
extern MostStats *D_8006EB4C;
extern u8 *D_8006EB50;               /* for each star 8 bytes, one for each kind of grid: row * 10 + column */
extern ElementUse *D_8006EB54;
extern u32 D_8006EB58;               /* stars that are left to grow */
extern u16 D_8006EBB6;               /* place in D_80064030 */
extern void *D_80072398;             /* sounds of the battle song */
extern Song *D_8007240C;             /* the battle song, ... */
extern Song D_80072680;              /* ... where it is played from */

/* ov_battle, ov_enct, ov_result */
void func_800AA1CC(void);
void func_800C4500(void);
void func_801EE364(void);
void func_801F2B40(void);
void func_801F2D90(void);
s32 func_801F2E44(void);
void func_801F2F34(void);
void func_801F23F0(void);

/* Start to load a battle: the program, its start and, unless the song goes on, the battle song. */
void func_800191D4(void) {
    s32 n;

    func_8004582C(6);
    func_8003D070(func_80044924(FILE_ENCT), ENCT_ADDR);
    D_8006EA88 = func_8003D8F4(func_80044924(FILE_BATTLE), 1, 3);
    D_8006EA98[0].file = FILE_BATTLE;
    D_8006EA98[0].dst = D_8006EA88;
    D_8006EA98[1].file = FILE_ENCT;
    D_8006EA98[1].dst = ENCT_ADDR;
    n = 0;
    if (D_8006401C != 0xFF) {
        D_8007240C = func_8003D8F4(func_80044924(FILE_BATTLE_SONG), 1, 3);
        D_8006EA98[2].file = FILE_BATTLE_SONG;
        D_8006EA98[2].dst = D_8007240C;
        D_80072398 = func_8003D8F4(func_80044924(FILE_BATTLE_SOUND), 1, 3);
        D_8006EA98[3].file = FILE_BATTLE_SOUND;
        D_8006EA98[3].dst = D_80072398;
        n = 2;
    }
    D_8006EA98[n + 2].file = 0;
    D_8006EA98[n + 2].dst = 0;
    func_80046698(D_8006EA98, 0x80);
}

/* A battle from the start to the results. */
void func_800192E8(void) {
    RECT r;
    s32 n;
    s32 k;

    D_8006B479 = 1;
    if (D_8006EBC0 != 0) {
        func_801F2F34();
    }
    if (D_8006401C != 0xFF) {
        func_8003D504(D_8007240C);
    }
    /* the battle program takes the place of the field */
    func_8004582C(6);
    n = func_80044924(FILE_BATTLE) + 3;
    n = n & ~3;
    func_8003DB84((u8 *)func_80042AE0 + n);
    memmove(func_80042AE0, D_8006EA88, n);
    func_8003D504(D_8006EA88);
    /* some battles need more memory for packets, ... */
    k = 0x1020;
    if (D_8006EBBE == 0x3CE) {
        k = 0x11A0;
    }
    if (D_8006EBBE == 0x4F) {
        k = 0x11A0;
    }
    n = k * 40;
    func_8003CB78(n, 0);
    D_80064004 = 0;
    /* ... some for tasks */
    k = 0xC000;
    if (D_8006EBBE == 0x3D8) {
        k = 0x13000;
    }
    if (D_8006EBBE == 0x2F1) {
        k = 0x13000;
    }
    if (D_8006EBBE == 0x359) {
        k = 0x13000;
    }
    func_8003B13C(k, 0);
    VSync(0);
    func_8003FA64();
    if (D_8006EBC0 != 0) {
        func_801F2E44();
    }
    func_801F2B40();
    func_801EE364();
    func_801F2D90();
    if (D_8006EBC0 != 0) {
        func_800AA1CC();
    }
    func_8003D504(ENCT_ADDR);
    func_800C4500();   /* the battle itself */
    VSync(0);
    func_8003FA64();
    func_801F23F0();
    r.x = 0;
    r.y = 0;
    r.w = 640;
    r.h = 240;
    ClearImage(&r, 0, 0, 0);
    VSync(0);
    func_8003FA64();
    D_8006EBC0 = 0;
    func_8003D504(RESULT_ADDR);
    VSync(0);
    func_8003FA64();
    VSync(0);
}

/* PROGRAM_BATTLE: back to the field after it. */
void func_80019510(void) {
    func_800192E8();
    D_8006CE2C.now = PROGRAM_FIELD_AGAIN;
    D_8006CE2C.last = 11;
}

/* PROGRAM_BATTLE_TEST: a battle by itself, with its own song; back to the title after it. */
void func_80019550(void) {
    D_8006401C = 0;
    func_800191D4();
    while (func_80044DD4() != 0) {
    }
    D_80072680 = *D_8007240C;
    func_8004AC00(D_80072398, 1);
    VSync(2);
    D_80076684 = func_8004A030(&D_80072680);
    func_8003D504(D_80072398);
    func_800192E8();
    func_8004A058(D_80076684);
    D_8006CE2C.now = PROGRAM_TITLE;
    D_8006CE2C.last = 11;
}

/* A random number from lo to hi. Small ones come from a table, one after the other. */
u16 func_80019690(u16 lo, u16 hi) {
    s32 range;

    if (lo == 0xFFFF) {
        return 0xFFFF;
    }
    if (hi == 0) {
        return 0;
    }
    if (lo == hi) {
        return lo;
    }
    if (hi >= 0x100) {
        range = hi - lo;
        if (range > 0xFFFE) {
            return rand();
        }
        return lo + (u16)rand() % (range + 1);
    }
    if (++D_8006EBB6 >= 0x100) {
        D_8006EBB6 = 0;
    }
    return lo + D_80064030[D_8006EBB6] % (hi - lo + 1);
}

/* Text n of a kind; 1 is the names of the characters. */
u8 *func_80019794(s32 kind, s32 n) {
    u8 *p = (u8 *)&D_8005783C + D_8005783C.offsets[kind];

    return p + ((u16 *)p)[n];
}

/* Open the places in the grids that the stars so far have brought. load: get the table first,
 * 0: it is there (a new game), then every element can be used 5 times. */
void func_800197C0(u8 load) {
    s32 i, j, b, k;
    u8 v;
    Character *c;
    u16 *open;

    if (load) {
        func_8004582C(6);
        D_8006EB50 = func_8003D8F4(func_80044924(FILE_STAR_PLACES), 1, 3);
        D_8006EB20[0].file = FILE_STAR_PLACES;
        D_8006EB20[0].dst = D_8006EB50;
        D_8006EB20[1].file = 0;
        D_8006EB20[1].dst = 0;
        func_80046698(D_8006EB20, 0x80);
        func_80044EE0(0);
    }
    for (i = 0; i < 44; i++) {
        c = &D_8006EBC8.chars[i];
        open = &D_8006EBC8.h30B4[i * 8];
        for (j = 0; j < D_8006EBC8.h30AC; j++) {
            v = D_8006EB50[c->b3 + j * 8];
            if (v != 0xFF) {
                open[(u8)(v / 10)] |= 1 << (v % 10);
            }
        }
        for (j = 0; j < 0x30; j++) {
            c->h40[j] |= 0x4000;
        }
        for (j = 0, k = 0; j < 8; j++) {
            for (b = 0; b < 10; b++) {
                if ((c->h30[j] >> b) & 1) {
                    if ((open[j] >> b) & 1) {
                        c->h40[k] &= 0xBFFF;   /* 0x4000: still closed */
                    } else {
                        c->h40[k] |= 0x4000;
                    }
                    k++;
                }
            }
        }
    }
    if (!load) {
        for (i = 0; i < 44 * 24; i++) {
            D_8006EBC8.b3374[i] = 0x55;
        }
    } else {
        func_8003D504(D_8006EB50);
    }
}

/* The save data at the start of a game. names: the characters get their names, too. */
void func_80019A00(u8 names) {
    s32 i, j;
    Character *c;
    u8 *s;
    ElementUse *e;
    NewCharacter *src = D_8006EB48;

    for (i = 0; i < 44; i++, src++) {
        c = &D_8006EBC8.chars[i];
        bzero(c, sizeof(Character));
        memmove(c, src, sizeof(NewCharacter));
        c->b2F = 1;
        c->hB8 = c->h16;
        if (names) {
            for (j = 0; j < 16; j++) {
                D_8006EBC8.names[i].b[j] = 0;
            }
            s = func_80019794(1, i);
            for (j = 0; j < 12; j++) {
                D_8006EBC8.names[i].b[j] = *s;
                if (*s == 0) {
                    break;
                }
                s++;
            }
        }
        for (j = 0; j < 8; j++) {
            D_8006EBC8.h30B4[i * 8 + j] = D_80064020[j];
        }
    }
    func_8003D504(D_8006EB48);
    for (i = 0; i < 0x180; i++) {
        D_8006EBC8.b2A18[i] = 0;
        D_8006EBC8.h2718[i] = 0;
    }
    for (i = 0; i < 0xC0; i++) {
        D_8006EBC8.b2D18[i] = 0;
        D_8006EBC8.h2B98[i] = 0;
    }
    for (i = 0; i < 44 * 24; i++) {
        D_8006EBC8.b3374[i] = 0;
    }
    e = D_8006EB54;
    D_8006EBC8.money = 100;
    D_8006EBC0 = 0;
    D_8006EB5D = 0;
    D_80072410 = 0;
    D_8006EBC8.w30A8 = 0;
    D_8006EB5C = 0;
    for (i = 0; i < 0x18; i++) {
        D_8006EBC8.b37A4[i] = 0;
    }
    for (i = 0; i < 0xC0; i++) {
        if (e->heals & 0x40) {
            D_8006EBC8.b37A4[i / 8] |= 1 << (i % 8);
        }
        e++;
    }
    for (i = 0; i < 0x18; i++) {
        D_8006EBC8.h2310[i + 0x1E8] = D_80064130[i];
    }
    D_8006EBC8.h2310[0x1E9] = 0x3F;
}

/* How much a stat grows with the next star: by chance up to twice the part that would bring it to
 * its end with the last one, rounded. */
u32 func_80019CD4(s32 missing) {
    u32 t = (u16)func_80019690(1, 999);
    u32 m = missing * 1000;

    t *= m;
    t /= D_8006EB58;
    t *= 2;
    if (t % 1000000 > 499999) {
        t += 1000000;
    }
    return t / 1000000;
}

/* Keep the stats of all characters at this star and choose what the next one adds. */
void func_80019DA0(void) {
    s32 i;
    Character *c;
    MostStats *most;

    D_8006EB58 = 101 - D_8006EBC8.h30AC;
    for (i = 0; i < 44; i++) {
        c = &D_8006EBC8.chars[i];
        most = &D_8006EB4C[i];
        c->hBC = c->h16;
        c->bC0 = c->b18;
        c->bC2 = c->b1A;
        c->bC4 = c->b19;
        c->bC6 = c->b1B;
        c->bC8 = c->b1C;
        c->bCA = c->b1D;
        c->hBE = func_80019CD4(most->hp - c->h16) + 2;
        c->bC1 = func_80019CD4(most->strength - c->b18);
        c->bC3 = func_80019CD4(most->accuracy - c->b1A);
        c->bC5 = func_80019CD4(most->resistance - c->b19);
        c->bC7 = func_80019CD4(most->agility - c->b1B);
        c->bC9 = func_80019CD4(most->magic - c->b1C);
        c->bCB = func_80019CD4(most->magicResistance - c->b1D);
    }
}

/* Load the tables for the start of a game, three files from this one on and FILE_ELEMENT_USE. */
void func_80019ED8(u16 file) {
    func_8004582C(6);
    D_8006EB48 = func_8003D8F4(func_80044924(file), 1, 3);
    D_8006EB20[0].file = file;
    D_8006EB20[0].dst = D_8006EB48;
    D_8006EB4C = func_8003D8F4(func_80044924(file + 1), 1, 3);
    D_8006EB20[1].file = file + 1;
    D_8006EB20[1].dst = D_8006EB4C;
    D_8006EB50 = func_8003D8F4(func_80044924(file + 2), 1, 3);
    D_8006EB20[2].file = file + 2;
    D_8006EB20[2].dst = D_8006EB50;
    D_8006EB54 = func_8003D8F4(func_80044924(FILE_ELEMENT_USE), 1, 3);
    D_8006EB20[3].file = FILE_ELEMENT_USE;
    D_8006EB20[3].dst = D_8006EB54;
    D_8006EB20[4].file = 0;
    D_8006EB20[4].dst = 0;
    func_80046698(D_8006EB20, 0x80);
    func_80044EE0(0);
}

/* Set the save data when the machine starts: with 20 stars. */
void func_80019FE4(void) {
    func_80019ED8(FILE_START);
    func_80019A00(1);
    D_8006EBC8.w30B0 = 2;
    D_8006EBC8.h30AE = 20;
    D_8006EBC8.h30AC = 20;
    D_8006EBC8.b2DE4[3] = 0xFF;
    func_80019DA0();
    func_800197C0(0);
    func_8003D504(D_8006EB4C);
    func_8003D504(D_8006EB50);
    func_8003D504(D_8006EB54);
}

/* A new game begins: no stars, the names stay. */
void func_8001A06C(void) {
    func_80019ED8(FILE_NEW_GAME);
    func_80019A00(0);
    D_8006EBC8.h30AE = 0;
    D_8006EBC8.h30AC = 0;
    func_80019DA0();
    func_800197C0(0);
    func_8003D504(D_8006EB4C);
    func_8003D504(D_8006EB50);
    func_8003D504(D_8006EB54);
}

/* Enter a program into the list. */
void func_8001A0E0(char *name, void *run, u32 number) {
    Program *p;

    if (number >= 16) {
        func_80029D9C();
    }
    p = &D_80072418[number];
    p->name = name;
    p->run = run;
    p->number = number;
}

/* The texts of battles and menus. */
INCLUDE_RODATA("asm/nonmatchings/game/unk_800191D4", D_8005783C);

/* When this was built: "at100-4-18" is 18 April 2000. */
INCLUDE_RODATA("asm/nonmatchings/game/unk_800191D4", D_800622E8);

/* Load the sounds that are always there, then run one program after the other: each chooses the next. */
void func_8001A14C(void) {
    s32 unused[2];   /* FAKE: for the size of the stack */
    char name[64];
    void *p;
    s32 n;
    s32 size;
    s32 file;

    func_8004582C(8);
    p = func_8003D8F4(func_80044924(FILE_SOUND), 0, 1);
    func_80045F14(FILE_SOUND, p, 0);
    func_80044EE0(0);
    func_8004AC00(p, 1);
    func_8003D504(p);
    func_8004582C(8);
    n = func_80044924(FILE_EFFECTS);
    func_8003DB78("koukaon");   /* "sound effects" */
    p = func_8003D8F4(n, 1, 1);
    func_80045F14(FILE_EFFECTS, p, 0);
    func_80044EE0(0);
    func_80049FD0(p);
    SpuSetReverb(1);
next:   /* FAKE: with a real loop the compiler takes constants out of it */
    {
        Program *program = &D_80072418[RUNNING];

        func_8003F7D4();
        func_8009C60C();
        func_8004582C(8);
        file = RUNNING;
        if (file != 0 && file < 8) {
            size = func_80044924(file);
            size += 3;
            size &= ~3;
            func_8003DB84((u8 *)func_80042AE0 + size);
            if (D_8006B3F6 != 0) {
                s32 fd;

                strcpy(name, func_80044A88(RUNNING));
                fd = PCopen(name, 0, 0);
                PCread(fd, func_80042AE0, func_8033C948(fd));
                func_80028614(fd);
            } else {
                size = RUNNING;
                func_80045F14(size, func_80042AE0, 0);
                func_80044EE0(0);
            }
        }
        func_8003FA64();
        program->run();
    }
    if (RUNNING != 0) {
        goto next;
    }
}

/* Set up the screen, sound, controllers and memory. */
void func_8001A350(void) {
    RECT r;
    RECT screen;

    ResetGraph(0);
    VSync(0);
    r.x = 0;
    r.y = 0;
    r.w = 1024;
    r.h = 512;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    VSync(0);
    SetDispMask(0);
    VSync(0);
    if (D_80042AE4 == 0) {
        SsUtReverbOff();
    }
    func_80049F90();
    InitGeom();
    func_8001C12C();
    func_8002B5C0();
    screen = (RECT){ 0, 0, 320, 220 };
    func_80029C3C(&screen);
    func_8001C164();
    func_8003D92C((void *)0x80120000, 0xDF000);
}

/* Find the files: in the memory of a developer's machine, or on the disc. Sector 23 says which of
 * the two discs it is. */
void func_8001A448(void) {
    DiscSetup disc;
    u8 header[0x38];
    s32 fd;
    s32 n;

    if (D_8006B3F5 == 0) {
        func_8003DB78("cd mde");
        if (D_8006B47A == 2) {
            disc.fat = func_80048C00("C:\\work\\cdrom2.mde", 0);
        } else {
            disc.fat = func_80048C00("C:\\work\\cdrom.mde", 0);
        }
        func_8003DB78("cd fid");
        if (D_8006B47A == 2) {
            disc.fid = func_80048C00("C:\\work\\cdrom2.fid", 0);
        } else {
            disc.fid = func_80048C00("C:\\work\\cdrom.fid", 0);
        }
        disc.files = CD_FILES;
        if (D_8006B47A == 2) {
            fd = PCopen("C:\\work\\cdrom2.fnd", 0, 0);
        } else {
            fd = PCopen("C:\\work\\cdrom.fnd", 0, 0);
        }
        PCread(fd, CD_FILES, func_8033C948(fd));
        func_80028614(fd);
    } else {
        func_8003DB78("fat");
        disc.fat = func_8003D8F4(0x60E0, 1, 1);
        func_8003DB78("fid");
        disc.fid = func_8003D8F4(0x22, 1, 1);
        disc.files = 0;
    }
    disc.layout.w0 = D_80064160.w0;
    disc.layout.w4 = D_80064160.w4;
    disc.layout.w8 = D_80064160.w8;
    disc.layout.wC = D_80064160.wC;
    disc.layout.fatSize = D_80064160.fatSize;
    disc.layout.fidSize = D_80064160.fidSize;
    disc.layout.h18 = D_80064160.h18;
    func_80043F90(&disc);
    if (D_8006B3F5 != 0) {
        func_80045E78(23, header, 0x2C, 0);
        func_80044EE0(0);
        if (*(s32 *)(header + 0x20) == 0x4F524843 && *(s32 *)(header + 0x24) == 0x52434F4E) {   /* "CHRONOCR" */
            n = header[0];
            if (n == 1) {
                D_8006B47A = n;
            }
            if (n == 2) {
                D_8006B47A = n;
            }
        }
    }
}

/* Start to call func_8003F414 with every vertical blank. */
void func_8001A654(void) {
    RECT unused;   /* FAKE: for the size of the stack */

    func_8003F7D4();
    func_800306AC(960, 503);
    func_8003073C(16, 16, 320, 240, 0, 512);
    VSyncCallback(func_8003F414);
    D_8006B394 = 0;
}
