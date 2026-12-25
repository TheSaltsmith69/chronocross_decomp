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

/* gProgramState.now, but the main loop reads it as a byte. */
#define RUNNING (*(u8 *)&gProgramState >> 4)

typedef struct { s32 n; s32 offsets[1]; } TextArchive;

extern TextArchive gTextArchive;
extern u16 gGridPlacesAtStart[8];            /* places of a grid that are open at the start */
extern u8 gRandomTable[0x100];         /* random numbers */
extern u16 gAiVarsAtStart[0x18];         /* variables of the monsters' scripts at the start */
extern DiscLayout gDiscLayout;
extern void *gBattleProgram;             /* the battle program */
extern FileLoad gBattleLoads[];
extern FileLoad gStartLoads[];
extern NewCharacter *gNewCharacters;
extern MostStats *gMostStatsAtStart;
extern u8 *gStarGridPlaces;               /* for each star 8 bytes, one for each kind of grid: row * 10 + column */
extern ElementUse *gElementUseAtStart;
extern u32 gStarsToGrow;               /* stars that are left to grow */
extern u16 gRandomPlace;               /* place in gRandomTable */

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
    gBattleProgram = memAlloc(fileSize(FILE_BATTLE), 1, 3);
    gBattleLoads[0].file = FILE_BATTLE;
    gBattleLoads[0].dst = gBattleProgram;
    gBattleLoads[1].file = FILE_ENCT;
    gBattleLoads[1].dst = ENCT_ADDR;
    n = 0;
    if (gBattleKeepsSong != 0xFF) {
        gBattleSong = memAlloc(fileSize(FILE_BATTLE_SONG), 1, 3);
        gBattleLoads[2].file = FILE_BATTLE_SONG;
        gBattleLoads[2].dst = gBattleSong;
        gBattleSongSounds = memAlloc(fileSize(FILE_BATTLE_SOUND), 1, 3);
        gBattleLoads[3].file = FILE_BATTLE_SOUND;
        gBattleLoads[3].dst = gBattleSongSounds;
        n = 2;
    }
    gBattleLoads[n + 2].file = 0;
    gBattleLoads[n + 2].dst = 0;
    fileListLoad(gBattleLoads, 0x80);
}

/* A battle from the start to the results. */
void battleRun(void) {
    RECT r;
    s32 n;
    s32 k;

    gProgramKind = 1;
    if (gFieldBattle != 0) {
        enctCopyScreen();
    }
    if (gBattleKeepsSong != 0xFF) {
        memFree(gBattleSong);
    }
    /* the battle program takes the place of the field */
    fileSetDirectory(6);
    n = fileSize(FILE_BATTLE) + 3;
    n = n & ~3;
    memSetStart((u8 *)programPlace + n);
    memmove(programPlace, gBattleProgram, n);
    memFree(gBattleProgram);
    /* some battles need more memory for packets, ... */
    k = 0x1020;
    if (gEncounter == 0x3CE) {
        k = 0x11A0;
    }
    if (gEncounter == 0x4F) {
        k = 0x11A0;
    }
    n = k * 40;
    packetBuffersMake(n, 0);
    gUnused64004 = 0;
    /* ... some for tasks */
    k = 0xC000;
    if (gEncounter == 0x3D8) {
        k = 0x13000;
    }
    if (gEncounter == 0x2F1) {
        k = 0x13000;
    }
    if (gEncounter == 0x359) {
        k = 0x13000;
    }
    taskMemoryMake(k, 0);
    VSync(0);
    instructionCacheClear();
    if (gFieldBattle != 0) {
        enctOpening();
    }
    enctBegin();
    enctLoadFonts();
    enctLoadAll();
    if (gFieldBattle != 0) {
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
    gFieldBattle = 0;
    memFree(RESULT_ADDR);
    VSync(0);
    instructionCacheClear();
    VSync(0);
}

/* PROGRAM_BATTLE: back to the field after it. */
void battleProgram(void) {
    battleRun();
    gProgramState.now = PROGRAM_FIELD_AGAIN;
    gProgramState.last = 11;
}

/* PROGRAM_BATTLE_TEST: a battle by itself, with its own song; back to the title after it. */
void battleTestProgram(void) {
    gBattleKeepsSong = 0;
    battleLoad();
    while (filesLoading() != 0) {
    }
    gSongData = *gBattleSong;
    instrumentsLoad(gBattleSongSounds, 1);
    VSync(2);
    gSongHandle = songPlay(&gSongData);
    memFree(gBattleSongSounds);
    battleRun();
    songStop(gSongHandle);
    gProgramState.now = PROGRAM_TITLE;
    gProgramState.last = 11;
}

/* A random number from low to high. Small ones come from a table, one after the other. */
u16 randomRange(u16 low, u16 high) {
    s32 range;

    if (low == 0xFFFF) {
        return 0xFFFF;
    }
    if (high == 0) {
        return 0;
    }
    if (low == high) {
        return low;
    }
    if (high >= 0x100) {
        range = high - low;
        if (range > 0xFFFE) {
            return rand();
        }
        return low + (u16)rand() % (range + 1);
    }
    if (++gRandomPlace >= 0x100) {
        gRandomPlace = 0;
    }
    return low + gRandomTable[gRandomPlace] % (high - low + 1);
}

/* Text n of a kind; 1 is the names of the characters. */
u8 *textGet(s32 kind, s32 n) {
    u8 *texts = (u8 *)&gTextArchive + gTextArchive.offsets[kind];

    return texts + ((u16 *)texts)[n];
}

/* Open the places in the grids that the stars so far have brought. load: get the table first,
 * 0: it is there (a new game), then every element can be used 5 times. */
void gridOpenStarPlaces(u8 load) {
    s32 i, j, b, k;
    u8 v;
    Character *character;
    u16 *open;

    if (load) {
        fileSetDirectory(6);
        gStarGridPlaces = memAlloc(fileSize(FILE_STAR_PLACES), 1, 3);
        gStartLoads[0].file = FILE_STAR_PLACES;
        gStartLoads[0].dst = gStarGridPlaces;
        gStartLoads[1].file = 0;
        gStartLoads[1].dst = 0;
        fileListLoad(gStartLoads, 0x80);
        filesWait(0);
    }
    for (i = 0; i < 44; i++) {
        character = &gSave.chars[i];
        open = &gSave.gridOpen[i * 8];
        for (j = 0; j < gSave.stars; j++) {
            v = gStarGridPlaces[character->gridKind + j * 8];
            if (v != 0xFF) {
                open[(u8)(v / 10)] |= 1 << (v % 10);
            }
        }
        for (j = 0; j < 0x30; j++) {
            character->grid[j] |= 0x4000;
        }
        for (j = 0, k = 0; j < 8; j++) {
            for (b = 0; b < 10; b++) {
                if ((character->gridOpen[j] >> b) & 1) {
                    if ((open[j] >> b) & 1) {
                        character->grid[k] &= 0xBFFF;   /* 0x4000: still closed */
                    } else {
                        character->grid[k] |= 0x4000;
                    }
                    k++;
                }
            }
        }
    }
    if (!load) {
        for (i = 0; i < 44 * 24; i++) {
            gSave.gridUses[i] = 0x55;
        }
    } else {
        memFree(gStarGridPlaces);
    }
}

/* The save data at the start of a game. names: the characters get their names, too. */
void saveDataInit(u8 names) {
    s32 i, j;
    Character *character;
    u8 *letter;
    ElementUse *use;
    NewCharacter *src = gNewCharacters;

    for (i = 0; i < 44; i++, src++) {
        character = &gSave.chars[i];
        bzero(character, sizeof(Character));
        memmove(character, src, sizeof(NewCharacter));
        character->hasWeapon = 1;
        character->hp = character->maxHp;
        if (names) {
            for (j = 0; j < 16; j++) {
                gSave.names[i].b[j] = 0;
            }
            letter = textGet(1, i);
            for (j = 0; j < 12; j++) {
                gSave.names[i].b[j] = *letter;
                if (*letter == 0) {
                    break;
                }
                letter++;
            }
        }
        for (j = 0; j < 8; j++) {
            gSave.gridOpen[i * 8 + j] = gGridPlacesAtStart[j];
        }
    }
    memFree(gNewCharacters);
    for (i = 0; i < 0x180; i++) {
        gSave.itemCounts[i] = 0;
        gSave.items[i] = 0;
    }
    for (i = 0; i < 0xC0; i++) {
        gSave.elementCounts[i] = 0;
        gSave.elements[i] = 0;
    }
    for (i = 0; i < 44 * 24; i++) {
        gSave.gridUses[i] = 0;
    }
    use = gElementUseAtStart;
    gSave.money = 100;
    gFieldBattle = 0;
    gPartyKind = 0;
    gUnused72410 = 0;
    gSave.growthPoints = 0;
    gMiddleView = 0;
    for (i = 0; i < 0x18; i++) {
        gSave.elementsSeen[i] = 0;
    }
    for (i = 0; i < 0xC0; i++) {
        if (use->heals & 0x40) {
            gSave.elementsSeen[i / 8] |= 1 << (i % 8);
        }
        use++;
    }
    for (i = 0; i < 0x18; i++) {
        gSave.story[i + 0x1E8] = gAiVarsAtStart[i];
    }
    gSave.story[0x1E9] = 0x3F;
}

/* How much a stat grows with the next star: by chance up to twice the part that would bring it to
 * its end with the last one, rounded. */
u32 statGrowth(s32 missing) {
    u32 t = (u16)randomRange(1, 999);
    u32 thousandfold = missing * 1000;

    t *= thousandfold;
    t /= gStarsToGrow;
    t *= 2;
    if (t % 1000000 > 499999) {
        t += 1000000;
    }
    return t / 1000000;
}

/* Keep the stats of all characters at this star and choose what the next one adds. */
void statsChooseGrowth(void) {
    s32 i;
    Character *character;
    MostStats *most;

    gStarsToGrow = 101 - gSave.stars;
    for (i = 0; i < 44; i++) {
        character = &gSave.chars[i];
        most = &gMostStatsAtStart[i];
        character->hpBefore = character->maxHp;
        character->strengthBefore = character->strength;
        character->accuracyBefore = character->accuracy;
        character->resistanceBefore = character->resistance;
        character->agilityBefore = character->agility;
        character->magicBefore = character->magic;
        character->magicResistanceBefore = character->magicResistance;
        character->hpGrowth = statGrowth(most->hp - character->maxHp) + 2;
        character->strengthGrowth = statGrowth(most->strength - character->strength);
        character->accuracyGrowth = statGrowth(most->accuracy - character->accuracy);
        character->resistanceGrowth = statGrowth(most->resistance - character->resistance);
        character->agilityGrowth = statGrowth(most->agility - character->agility);
        character->magicGrowth = statGrowth(most->magic - character->magic);
        character->magicResistanceGrowth = statGrowth(most->magicResistance - character->magicResistance);
    }
}

/* Load the tables for the start of a game, three files from this one on and FILE_ELEMENT_USE. */
void startTablesLoad(u16 file) {
    fileSetDirectory(6);
    gNewCharacters = memAlloc(fileSize(file), 1, 3);
    gStartLoads[0].file = file;
    gStartLoads[0].dst = gNewCharacters;
    gMostStatsAtStart = memAlloc(fileSize(file + 1), 1, 3);
    gStartLoads[1].file = file + 1;
    gStartLoads[1].dst = gMostStatsAtStart;
    gStarGridPlaces = memAlloc(fileSize(file + 2), 1, 3);
    gStartLoads[2].file = file + 2;
    gStartLoads[2].dst = gStarGridPlaces;
    gElementUseAtStart = memAlloc(fileSize(FILE_ELEMENT_USE), 1, 3);
    gStartLoads[3].file = FILE_ELEMENT_USE;
    gStartLoads[3].dst = gElementUseAtStart;
    gStartLoads[4].file = 0;
    gStartLoads[4].dst = 0;
    fileListLoad(gStartLoads, 0x80);
    filesWait(0);
}

/* Set the save data when the machine starts: with 20 stars. */
void saveDataInitAtStart(void) {
    startTablesLoad(FILE_START);
    saveDataInit(1);
    gSave.settings = 2;
    gSave.summonStars = 20;
    gSave.stars = 20;
    gSave.party[3] = 0xFF;
    statsChooseGrowth();
    gridOpenStarPlaces(0);
    memFree(gMostStatsAtStart);
    memFree(gStarGridPlaces);
    memFree(gElementUseAtStart);
}

/* A new game begins: no stars, the names stay. */
void saveDataInitNewGame(void) {
    startTablesLoad(FILE_NEW_GAME);
    saveDataInit(0);
    gSave.summonStars = 0;
    gSave.stars = 0;
    statsChooseGrowth();
    gridOpenStarPlaces(0);
    memFree(gMostStatsAtStart);
    memFree(gStarGridPlaces);
    memFree(gElementUseAtStart);
}

/* Enter a program into the list. */
void programAdd(char *name, void *run, u32 number) {
    Program *program;

    if (number >= 16) {
        errorStop();
    }
    program = &gPrograms[number];
    program->name = name;
    program->run = run;
    program->number = number;
}

/* The texts of battles and menus. */
INCLUDE_RODATA("asm/nonmatchings/game/program", gTextArchive);

/* When this was built: "at100-4-18" is 18 April 2000. */
INCLUDE_RODATA("asm/nonmatchings/game/program", gBuildText);

/* Load the sounds that are always there, then run one program after the other: each chooses the next. */
void programsRun(void) {
    s32 unused[2];   /* FAKE: for the size of the stack */
    char name[64];
    void *soundFile;
    s32 n;
    s32 size;
    s32 file;

    fileSetDirectory(8);
    soundFile = memAlloc(fileSize(FILE_SOUND), 0, 1);
    fileLoad(FILE_SOUND, soundFile, 0);
    filesWait(0);
    instrumentsLoad(soundFile, 1);
    memFree(soundFile);
    fileSetDirectory(8);
    n = fileSize(FILE_EFFECTS);
    memNameNext("koukaon");     /* "sound effects" */
    soundFile = memAlloc(n, 1, 1);
    fileLoad(FILE_EFFECTS, soundFile, 0);
    filesWait(0);
    soundSetFile(soundFile);
    SpuSetReverb(1);
next:   /* FAKE: with a real loop the compiler takes constants out of it */
    {
        Program *program = &gPrograms[RUNNING];

        gameSetUp();
        initActors();
        fileSetDirectory(8);
        file = RUNNING;
        if (file != 0 && file < 8) {
            size = fileSize(file);
            size += 3;
            size &= ~3;
            memSetStart((u8 *)programPlace + size);
            if (gProgramsFromPc != 0) {
                s32 pcFile;

                strcpy(name, fileNameOnPc(RUNNING));
                pcFile = PCopen(name, 0, 0);
                PCread(pcFile, programPlace, func_8033C948(pcFile));
                PCclose(pcFile);
            } else {
                size = RUNNING;
                fileLoad(size, programPlace, 0);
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
    if (gProgramRestarted == 0) {
        SsUtReverbOff();
    }
    soundInit();
    InitGeom();
    memcardStart();
    controllersInit();
    screen = (RECT){ 0, 0, 320, 220 };
    toolsSetArea(&screen);
    memcardKeepPad();
    memInit((void *)0x80120000, 0xDF000);
}

/* Find the files: on the developers' PC (their names go to the extra memory), or on the disc. Sector 23 says which of
 * the two discs it is. */
void filesInit(void) {
    DiscSetup disc;
    s32 unused[2];   /* FAKE: for the size of the stack */
    u8 header[0x38];
    s32 pcFile;
    s32 n;

    if (gFromDisc == 0) {
        memNameNext("cd mde");
        if (gDiscNumber == 2) {
            disc.fat = pcFileRead("C:\\work\\cdrom2.mde", 0);
        } else {
            disc.fat = pcFileRead("C:\\work\\cdrom.mde", 0);
        }
        memNameNext("cd fid");
        if (gDiscNumber == 2) {
            disc.fid = pcFileRead("C:\\work\\cdrom2.fid", 0);
        } else {
            disc.fid = pcFileRead("C:\\work\\cdrom.fid", 0);
        }
        disc.names = FILE_NAMES;
        if (gDiscNumber == 2) {
            pcFile = PCopen("C:\\work\\cdrom2.fnd", 0, 0);
        } else {
            pcFile = PCopen("C:\\work\\cdrom.fnd", 0, 0);
        }
        PCread(pcFile, FILE_NAMES, func_8033C948(pcFile));
        PCclose(pcFile);
    } else {
        memNameNext("fat");
        disc.fat = memAlloc(0x60E0, 1, 1);
        memNameNext("fid");
        disc.fid = memAlloc(0x22, 1, 1);
        disc.names = 0;
    }
    disc.layout.headerSector = gDiscLayout.headerSector;
    disc.layout.fatSector = gDiscLayout.fatSector;
    disc.layout.fidSector = gDiscLayout.fidSector;
    disc.layout.unusedC = gDiscLayout.unusedC;
    disc.layout.fatSize = gDiscLayout.fatSize;
    disc.layout.fidSize = gDiscLayout.fidSize;
    disc.layout.format = gDiscLayout.format;
    discInit(&disc);
    if (gFromDisc != 0) {
        sectorsLoad(23, header, 0x2C, 0);
        filesWait(0);
        if (*(s32 *)(header + 0x20) == 0x4F524843 && *(s32 *)(header + 0x24) == 0x52434F4E) {   /* "CHRONOCR" */
            n = header[0];
            if (n == 1) {
                gDiscNumber = n;
            }
            if (n == 2) {
                gDiscNumber = n;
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
    gFramesStop = 0;
}
