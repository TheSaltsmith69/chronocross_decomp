#include "game.h"

/* The start of a battle, random numbers, the texts of the archive, the data of a new game, the
 * main loop that runs one program after the other, and what has to be set up first. */

#define ENCT_ADDR   ((void *)0x801EE000)     /* ov_enct, start of a battle */
#define RESULT_ADDR ((void *)0x801EA000)     /* ov_result, its end */
#define FILE_NAMES  ((void *)0x80780000)     /* in the memory of a developer's machine */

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

/* ov_battle, ov_enct, ov_result */
void battleOpeningFree(void);
void battleMain(void);
void enctLoadFonts(void);
void enctBegin(void);
void enctLoadAll(void);
s32 enctOpening(void);
void enctCopyScreen(void);
void resultMain(void);

/* Start to load a battle: the program, its start and, unless the song goes on, the battle song. */
void battleLoad(void) {
    s32 n;

    fileSetDirectory(6);
    memAllocAt(fileSize(FILE_ENCT), ENCT_ADDR);
    D_8006EA88 = memAlloc(fileSize(FILE_BATTLE), 1, 3);
    D_8006EA98[0].file = FILE_BATTLE;
    D_8006EA98[0].dst = D_8006EA88;
    D_8006EA98[1].file = FILE_ENCT;
    D_8006EA98[1].dst = ENCT_ADDR;
    n = 0;
    if (D_8006401C != 0xFF) {
        D_8007240C = memAlloc(fileSize(FILE_BATTLE_SONG), 1, 3);
        D_8006EA98[2].file = FILE_BATTLE_SONG;
        D_8006EA98[2].dst = D_8007240C;
        D_80072398 = memAlloc(fileSize(FILE_BATTLE_SOUND), 1, 3);
        D_8006EA98[3].file = FILE_BATTLE_SOUND;
        D_8006EA98[3].dst = D_80072398;
        n = 2;
    }
    D_8006EA98[n + 2].file = 0;
    D_8006EA98[n + 2].dst = 0;
    fileListLoad(D_8006EA98, 0x80);
}

/* A battle from the start to the results. */
void battleRun(void) {
    RECT r;
    s32 n;
    s32 k;

    D_8006B479 = 1;
    if (D_8006EBC0 != 0) {
        enctCopyScreen();
    }
    if (D_8006401C != 0xFF) {
        memFree(D_8007240C);
    }
    /* the battle program takes the place of the field */
    fileSetDirectory(6);
    n = fileSize(FILE_BATTLE) + 3;
    n = n & ~3;
    memSetStart((u8 *)func_80042AE0 + n);
    memmove(func_80042AE0, D_8006EA88, n);
    memFree(D_8006EA88);
    /* some battles need more memory for packets, ... */
    k = 0x1020;
    if (D_8006EBBE == 0x3CE) {
        k = 0x11A0;
    }
    if (D_8006EBBE == 0x4F) {
        k = 0x11A0;
    }
    n = k * 40;
    packetBuffersMake(n, 0);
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
    taskMemoryMake(k, 0);
    VSync(0);
    instructionCacheClear();
    if (D_8006EBC0 != 0) {
        enctOpening();
    }
    enctBegin();
    enctLoadFonts();
    enctLoadAll();
    if (D_8006EBC0 != 0) {
        battleOpeningFree();
    }
    memFree(ENCT_ADDR);
    battleMain();      /* the battle itself */
    VSync(0);
    instructionCacheClear();
    resultMain();
    r.x = 0;
    r.y = 0;
    r.w = 640;
    r.h = 240;
    ClearImage(&r, 0, 0, 0);
    VSync(0);
    instructionCacheClear();
    D_8006EBC0 = 0;
    memFree(RESULT_ADDR);
    VSync(0);
    instructionCacheClear();
    VSync(0);
}

/* PROGRAM_BATTLE: back to the field after it. */
void battleProgram(void) {
    battleRun();
    D_8006CE2C.now = PROGRAM_FIELD_AGAIN;
    D_8006CE2C.last = 11;
}

/* PROGRAM_BATTLE_TEST: a battle by itself, with its own song; back to the title after it. */
void battleTestProgram(void) {
    D_8006401C = 0;
    battleLoad();
    while (filesLoading() != 0) {
    }
    D_80072680 = *D_8007240C;
    instrumentsLoad(D_80072398, 1);
    VSync(2);
    D_80076684 = songPlay(&D_80072680);
    memFree(D_80072398);
    battleRun();
    songStop(D_80076684);
    D_8006CE2C.now = PROGRAM_TITLE;
    D_8006CE2C.last = 11;
}

/* A random number from lo to hi. Small ones come from a table, one after the other. */
u16 randomRange(u16 lo, u16 hi) {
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
u8 *textGet(s32 kind, s32 n) {
    u8 *p = (u8 *)&D_8005783C + D_8005783C.offsets[kind];

    return p + ((u16 *)p)[n];
}

/* Open the places in the grids that the stars so far have brought. load: get the table first,
 * 0: it is there (a new game), then every element can be used 5 times. */
void gridOpenStarPlaces(u8 load) {
    s32 i, j, b, k;
    u8 v;
    Character *c;
    u16 *open;

    if (load) {
        fileSetDirectory(6);
        D_8006EB50 = memAlloc(fileSize(FILE_STAR_PLACES), 1, 3);
        D_8006EB20[0].file = FILE_STAR_PLACES;
        D_8006EB20[0].dst = D_8006EB50;
        D_8006EB20[1].file = 0;
        D_8006EB20[1].dst = 0;
        fileListLoad(D_8006EB20, 0x80);
        filesWait(0);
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
        memFree(D_8006EB50);
    }
}

/* The save data at the start of a game. names: the characters get their names, too. */
void saveDataInit(u8 names) {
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
            s = textGet(1, i);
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
    memFree(D_8006EB48);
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
u32 statGrowth(s32 missing) {
    u32 t = (u16)randomRange(1, 999);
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
void statsChooseGrowth(void) {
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
        c->hBE = statGrowth(most->hp - c->h16) + 2;
        c->bC1 = statGrowth(most->strength - c->b18);
        c->bC3 = statGrowth(most->accuracy - c->b1A);
        c->bC5 = statGrowth(most->resistance - c->b19);
        c->bC7 = statGrowth(most->agility - c->b1B);
        c->bC9 = statGrowth(most->magic - c->b1C);
        c->bCB = statGrowth(most->magicResistance - c->b1D);
    }
}

/* Load the tables for the start of a game, three files from this one on and FILE_ELEMENT_USE. */
void startTablesLoad(u16 file) {
    fileSetDirectory(6);
    D_8006EB48 = memAlloc(fileSize(file), 1, 3);
    D_8006EB20[0].file = file;
    D_8006EB20[0].dst = D_8006EB48;
    D_8006EB4C = memAlloc(fileSize(file + 1), 1, 3);
    D_8006EB20[1].file = file + 1;
    D_8006EB20[1].dst = D_8006EB4C;
    D_8006EB50 = memAlloc(fileSize(file + 2), 1, 3);
    D_8006EB20[2].file = file + 2;
    D_8006EB20[2].dst = D_8006EB50;
    D_8006EB54 = memAlloc(fileSize(FILE_ELEMENT_USE), 1, 3);
    D_8006EB20[3].file = FILE_ELEMENT_USE;
    D_8006EB20[3].dst = D_8006EB54;
    D_8006EB20[4].file = 0;
    D_8006EB20[4].dst = 0;
    fileListLoad(D_8006EB20, 0x80);
    filesWait(0);
}

/* Set the save data when the machine starts: with 20 stars. */
void saveDataInitAtStart(void) {
    startTablesLoad(FILE_START);
    saveDataInit(1);
    D_8006EBC8.w30B0 = 2;
    D_8006EBC8.h30AE = 20;
    D_8006EBC8.h30AC = 20;
    D_8006EBC8.b2DE4[3] = 0xFF;
    statsChooseGrowth();
    gridOpenStarPlaces(0);
    memFree(D_8006EB4C);
    memFree(D_8006EB50);
    memFree(D_8006EB54);
}

/* A new game begins: no stars, the names stay. */
void saveDataInitNewGame(void) {
    startTablesLoad(FILE_NEW_GAME);
    saveDataInit(0);
    D_8006EBC8.h30AE = 0;
    D_8006EBC8.h30AC = 0;
    statsChooseGrowth();
    gridOpenStarPlaces(0);
    memFree(D_8006EB4C);
    memFree(D_8006EB50);
    memFree(D_8006EB54);
}

/* Enter a program into the list. */
void programAdd(char *name, void *run, u32 number) {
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
void programsRun(void) {
    s32 unused[2];   /* FAKE: for the size of the stack */
    char name[64];
    void *p;
    s32 n;
    s32 size;
    s32 file;

    fileSetDirectory(8);
    p = memAlloc(fileSize(FILE_SOUND), 0, 1);
    fileLoad(FILE_SOUND, p, 0);
    filesWait(0);
    instrumentsLoad(p, 1);
    memFree(p);
    fileSetDirectory(8);
    n = fileSize(FILE_EFFECTS);
    memNameNext("koukaon");     /* "sound effects" */
    p = memAlloc(n, 1, 1);
    fileLoad(FILE_EFFECTS, p, 0);
    filesWait(0);
    soundSetFile(p);
    SpuSetReverb(1);
next:   /* FAKE: with a real loop the compiler takes constants out of it */
    {
        Program *program = &D_80072418[RUNNING];

        gameSetUp();
        initActors();
        fileSetDirectory(8);
        file = RUNNING;
        if (file != 0 && file < 8) {
            size = fileSize(file);
            size += 3;
            size &= ~3;
            memSetStart((u8 *)func_80042AE0 + size);
            if (D_8006B3F6 != 0) {
                s32 fd;

                strcpy(name, fileNameOnPc(RUNNING));
                fd = PCopen(name, 0, 0);
                PCread(fd, func_80042AE0, func_8033C948(fd));
                func_80028614(fd);
            } else {
                size = RUNNING;
                fileLoad(size, func_80042AE0, 0);
                filesWait(0);
            }
        }
        instructionCacheClear();
        program->run();
    }
    if (RUNNING != 0) {
        goto next;
    }
}

/* Set up the screen, sound, controllers and memory. */
void machineInit(void) {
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
    soundInit();
    InitGeom();
    memcardStart();
    controllersInit();
    screen = (RECT){ 0, 0, 320, 220 };
    func_80029C3C(&screen);
    memcardKeepPad();
    memInit((void *)0x80120000, 0xDF000);
}

/* Find the files: on the developers' PC (their names go to the extra memory), or on the disc. Sector 23 says which of
 * the two discs it is. */
void filesInit(void) {
    DiscSetup disc;
    s32 unused[2];   /* FAKE: for the size of the stack */
    u8 header[0x38];
    s32 fd;
    s32 n;

    if (D_8006B3F5 == 0) {
        memNameNext("cd mde");
        if (D_8006B47A == 2) {
            disc.fat = pcFileRead("C:\\work\\cdrom2.mde", 0);
        } else {
            disc.fat = pcFileRead("C:\\work\\cdrom.mde", 0);
        }
        memNameNext("cd fid");
        if (D_8006B47A == 2) {
            disc.fid = pcFileRead("C:\\work\\cdrom2.fid", 0);
        } else {
            disc.fid = pcFileRead("C:\\work\\cdrom.fid", 0);
        }
        disc.names = FILE_NAMES;
        if (D_8006B47A == 2) {
            fd = PCopen("C:\\work\\cdrom2.fnd", 0, 0);
        } else {
            fd = PCopen("C:\\work\\cdrom.fnd", 0, 0);
        }
        PCread(fd, FILE_NAMES, func_8033C948(fd));
        func_80028614(fd);
    } else {
        memNameNext("fat");
        disc.fat = memAlloc(0x60E0, 1, 1);
        memNameNext("fid");
        disc.fid = memAlloc(0x22, 1, 1);
        disc.names = 0;
    }
    disc.layout.headerSector = D_80064160.headerSector;
    disc.layout.fatSector = D_80064160.fatSector;
    disc.layout.fidSector = D_80064160.fidSector;
    disc.layout.wC = D_80064160.wC;
    disc.layout.fatSize = D_80064160.fatSize;
    disc.layout.fidSize = D_80064160.fidSize;
    disc.layout.format = D_80064160.format;
    discInit(&disc);
    if (D_8006B3F5 != 0) {
        sectorsLoad(23, header, 0x2C, 0);
        filesWait(0);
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

/* Start to call vblankCallback with every vertical blank. */
void vblankInit(void) {
    RECT unused;   /* FAKE: for the size of the stack */

    gameSetUp();
    dbgFontLoad(960, 503);
    dbgTextWindow(16, 16, 320, 240, 0, 512);
    VSyncCallback(vblankCallback);
    D_8006B394 = 0;
}
