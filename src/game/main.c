#include "field.h"
#include "game.h"

/* Loading what the field needs, changing the song, drawing models, light, and the buttons as the
 * player has set them. */

/* Files. Each area has three, each character two (texture, model), each song two (notes, sounds). */
#define FILE_AREA(n)   ((n) * 3 + 0x83)
#define FILE_CHAR(n)   ((n) * 2 + 2)
#define FILE_SONG(n)   ((n) * 2 + 2)
#define FILE_FIELD     0x715
#define FILE_WINDOW(n) ((n) + 0x725)   /* pictures for the windows */
#define FILE_WIDTHS    0x71E           /* width of each letter */

/* Vertices of a model that move with the same bones. */
typedef struct { s8 vx, vy, vz, pad; } ByteVector;
typedef struct {
    s32 prims, verts;
    ByteVector *normals;
    s32 nruns;
    SVECTOR *corners;
    s32 runs[1];      /* bone << 16 | how many; then the vertices between two bones */
} SkinPart;

extern u8 gTitleText[];          /* "title"; the compiler has put short strings of this file elsewhere */
extern u8 titleMain[];           /* the programs */
extern u8 miyatestMain[];
extern u8 fieldMain[];
extern s32 gModelDrawFlags;           /* DRAW_* */
extern s32 gModelFace;           /* number of the polygon in its model */
extern s32 gActorsPlain; /* draw actors without their tasks */
extern s32 gActorTextureOn; /* use the texture from actorTextureSet */
extern s32 gWaterAngle; /* grows with every frame */
extern s32 gButtonBits[8];        /* the buttons that can be changed */
extern u8 gFirstAreaChosen; /* on a developer's machine the game begins in area 8 */
extern u8 gSongStartsPaused;
extern s32 gSongInPiecesBefore; /* gSongInPieces while a song for a scene is loaded */
extern s32 gSongFadeWait; /* frames that are left until the song has its volume */
extern void *gSongSounds;         /* sounds of the next song */
extern s32 gSongFadeFrames;           /* frames until the old song has faded out */
extern Song *gSongNext;         /* the next song */
extern s32 gSongIsOld;           /* there is an old song */
extern FileLoad gAreaLoads[];
extern FileLoad gBattleSongLoads[];
extern FileLoad gAreaCommonLoads[];
extern SVECTOR *gMixFaceNormals, *gMixNormals; /* normals of model b: of the faces, the corners */
extern s32 gUnusedMixColor; /* only set */
extern s32 gMixPartA, gMixPartB;       /* how much of a, b */
extern s32 gUnusedMixMasked, gUnusedMixDv;
extern s32 gModelDepth;           /* added to the depth */
extern MATRIX *gReflectMatrix;       /* turns normals for DRAW_REFLECT */
extern SVECTOR *gModelVerts, *gMixVerts; /* vertices of a, b */
extern SVECTOR *gModelFaceNormals, *gModelNormals; /* normals of a: of the faces, the corners */
extern CVECTOR gDrawColor, gDrawColorDry, gDrawColorWater;  /* for the drawing in assembly: flags in .cd, colors */
extern s32 gActorClut, gDrawClut;
extern s32 gActorTPage, gDrawWater, gDrawTPage;
extern DR_TWIN gWindowReset;
extern s32 gNormalShift;
void fighterDraw(Actor *actor, u32 *ot);   /* a function of ov_battle */

void _bu_init(void);
void StartCARD(void);
void battleProgram(void);
void battleTestProgram(void);
void soundPause(u32);
void soundResume(u32);
void songFade(s32, s32 frames, s32 volume);
void modelMakeVertNormals(Model *, s32); /* compute the normals of the corners */
void Kz_modelGetNormalPolygon(Model *, s32); /* of the faces */

/* the same for ov_field and ov_battle: draw FT3 and FT4 of a character, in assembly */
void fieldDrawLitGT3(s32 count, void *prims, u32 *ot);
void fieldDrawLitGT4(s32 count, void *prims, u32 *ot);
void fighterDrawLitGT3(s32 count, void *prims, u32 *ot);
void fighterDrawLitGT4(s32 count, void *prims, u32 *ot);

void areaBitsClear(void);
s32 songChangeStart(s32 song, s32, s32);
void modelMix(s32 nverts, s32 nnormals, s32 t, s32 flags);
void modelDrawFT3(u16 n, ModelFT3 *f, u32 *ot, u8 du, u8 dv, RECT *window, s32 blend, s32 color, s16 t);
void modelDrawFT4(u16 n, ModelFT4 *f, u32 *ot, u8 du, u8 dv, RECT *window, s32 blend, s32 color, s16 t);
void modelDrawGT3(u16 n, ModelGT3 *f, ModelGT3 *g, u32 *ot, u8 du, u8 dv, RECT *window, s32 blend, s32 color, s16 t);
void modelDrawGT4(u16 n, ModelGT4 *f, ModelGT4 *g, u32 *ot, u8 du, u8 dv, RECT *window, s32 blend, s32 color, s16 t);
void modelDrawF3(u16 n, ModelF3 *f, u32 *ot, s32 blend, s32 color, s16 t);
void modelDrawF4(u16 n, ModelF4 *f, u32 *ot, s32 blend, s32 color, s16 t);
void modelDrawLines(u16 n, ModelG4 *f, u32 *ot, s32 blend, u32 color, s16 t);
void modelDrawG3(u16 n, ModelG3 *f, ModelG3 *g, u32 *ot, s32 blend, s32 color, s16 t);
void modelDrawG4(u16 n, ModelG4 *f, ModelG4 *g, u32 *ot, s32 blend, s32 color, s16 t);
void actorSkinBattle(Actor *actor, SVECTOR *dst, ByteVector *normals);
void actorSkinField(Actor *actor, SVECTOR *dst, ByteVector *normals);
void actorDrawParts(Actor *actor, u32 *ot);

/* When the machine starts. */
void mainInit(void) {
    saveDataInitAtStart();
    settingsReset();
}

/* The test program and the title screen: programs that can be started. */
void programsAddTest(void) {
    programAdd("miyatest", miyatestMain, PROGRAM_TEST);
    programAdd(gTitleText, titleMain, PROGRAM_TITLE);
}

/* What comes next: 0: New Game, 1: Continue, 2: New Game+, 3: Continue+. */
void startModeSet(s32 mode) {
    gStartMode = mode + 1;
}

/* Change to this song with its sounds loaded in pieces; the setting for that is kept for later. */
void songChangeInPieces(s32 song) {
    gPauseAllowed = 0;
    gSongInPiecesBefore = gSongInPieces;
    gSongInPieces = 1;
    songChange(song, 0, 0);
    gSongStartsPaused = 1;
}

/* The effect lasdes2 calls this at its end: go on with area 0x216. */
void effectLasdes2End(void) {
    soundResume(1);
    gPauseAllowed = 1;
    gSongStartsPaused = 0;
    gArea = 0x216;
    gFieldStateSaved = 0;
    gSave.story[1] = 0;
    gBattleFlags = 0;
}

/* Go on with changing the song; 1: done. */
s32 songChangeInPiecesStep(void) {
    if (songChangeStep(0) == 0) {
        gPauseAllowed = 0;
        gSongInPieces = gSongInPiecesBefore;
        return 1;
    }
    gPauseAllowed = 0;
    return 0;
}

/* The song when a battle is won; there are two. */
void songChangeVictory(s32 second) {
    s32 song;

    if (!(gBattleFlags & 0x10)) {
        song = 0x17;
        if (second == 0) {
            song = 0x16;
        }
        songChangeInPieces(song);
        gSongStartsPaused = 0;
    }
}

/* Go on with changing to it; 1: done, or the field wants no such song. */
s32 songChangeVictoryStep(void) {
    if (gBattleFlags & 0x10) {
        return 1;
    }
    if (songChangeStep(0) != 0) {
        return 0;
    }
    gSongInPieces = gSongInPiecesBefore;
    return 1;
}

/* The field; the second one goes back to it (its name has a slip of the pen). */
void programsAddField(void) {
    programAdd("FIELD", fieldMain, PROGRAM_FIELD);
    programAdd("FILED", fieldMain, PROGRAM_FIELD_AGAIN);
}

/* Start to load the area gArea, if that has not been done ahead. */
void areaLoad(void) {
    if (gAreaLoaded == 0) {
        fileSetDirectory(5);
        gAreaAheadState = -1;
        gAreaAhead = gArea;
        gAreaTextureFile = memAlloc(fileSize(FILE_AREA(gArea) + 2), 1, 2);
        gAreaFile0 = memAlloc(fileSize(FILE_AREA(gArea)), 1, 2);
        gAreaFile1 = memAlloc(fileSize(FILE_AREA(gArea) + 1), 1, 2);
        gAreaLoads[1].dst = gAreaFile1;
        gAreaLoads[3].file = 0;
        gAreaLoads[3].dst = 0;
        gAreaLoads[0].file = FILE_AREA(gArea);
        gAreaLoads[0].dst = gAreaFile0;
        gAreaLoads[1].file = FILE_AREA(gArea) + 1;
        gAreaLoads[2].file = FILE_AREA(gArea) + 2;
        gAreaLoads[2].dst = gAreaTextureFile;
        fileListLoad(gAreaLoads, 0);
        gAreaLoaded = 1;
    }
}

/* Start to load what every area needs: pictures, and the characters of the party. */
void areaLoadCommon(void) {
    RECT r;
    s32 i;
    s32 size;

    if (gAreaCommonLoaded != 0) {
        return;
    }
    if (gFirstAreaChosen == 0) {
        DrawSync(0);
        VSync(0);
        SetDispMask(0);
        r.x = 0;
        r.y = 0;
        r.w = 640;
        r.h = 512;
        ClearImage(&r, 0, 0, 0);
        DrawSync(0);
    }
    if (gDevMachine == 0 && gFirstAreaChosen == 0) {
        gFirstAreaChosen = 1;
        gArea = 8;
        for (i = 0; i < 3; i++) {
            gSave.party[i] = gParty[i] = gPartyObjects[i] = 0xFF;
        }
    }
    for (i = 0; i < 3; i++) {
        gParty[i] = gSave.party[i];
    }
    fileSetDirectory(5);
    gAreaCommonLoads[0].file = FILE_FIELD;
    gAreaCommonLoads[0].dst = gFieldCommonFile = memAlloc(fileSize(FILE_FIELD), 1, 2);
    gAreaCommonLoads[1].file = FILE_WINDOW(gWindowFrame);
    gAreaCommonLoads[1].dst = gWindowPictureFile = memAlloc(fileSize(FILE_WINDOW(gWindowFrame)), 1, 2);
    for (i = 0; i < 3; i++) {
        if (gParty[i] == 0xFF) {
            break;
        }
        gAreaCommonLoads[2 + i * 2].file = FILE_CHAR(gSave.chars[gParty[i]].portrait);
        gAreaCommonLoads[2 + i * 2].dst = gPartyModelFiles[i] = memAlloc(sizeof(CharModel), 1, 2);
        size = fileSize(FILE_CHAR(gSave.chars[gParty[i]].portrait) + 1);
        gAreaCommonLoads[3 + i * 2].file = FILE_CHAR(gSave.chars[gParty[i]].portrait) + 1;
        gAreaCommonLoads[3 + i * 2].dst = gPartyMotionFiles[i] = memAlloc(size, 1, 2);
    }
    gAreaCommonLoads[2 + i * 2].dst = 0;
    gAreaCommonLoads[2 + i * 2].file = 0;
    fileListLoad(gAreaCommonLoads, 0);
    gAreaCommonLoaded = 1;
}

/* Start to load the battle song. */
void battleSongLoad(s32 unused) {
    fileSetDirectory(6);
    gBattleSongLoads[0].dst = gBattleSongSounds = memAlloc(fileSize(14), 0, 2);
    gBattleSongLoads[0].file = 14;
    gBattleSongLoads[1].dst = gBattleSong = memAlloc(fileSize(13), 0, 2);
    gBattleSongLoads[1].file = 13;
    gBattleSongLoads[2].dst = 0;
    gBattleSongLoads[2].file = 0;
    fileListLoad(gBattleSongLoads, 0);
    fileSetDirectory(5);
}

/* Something is being loaded (a bit for each kind of thing). */
void loadingSet(s32 what) {
    gPauseAllowed = 0;
    gLoadingBits |= 1 << what;
}

/* It is done. */
void loadingClear(s32 what) {
    gLoadingBits &= ~(1 << what);
}

/* After a battle: start to load the area and all it needs at once. A lost one leads to area 9 unless the field
 * has said otherwise. */
void areaLoadAfterBattle(void) {
    s32 i, n;

    fileSetDirectory(5);
    if (gBattleResult == 1 && !(gBattleFlags & 2)) {
        gArea = 9;
        gFieldStateSaved = 0;
        gSave.story[1] = 0;
        gBattleFlags = 0;
    }
    gAreaAheadState = -1;
    gAreaAhead = gArea;
    gAreaTextureFile = memAlloc(fileSize(FILE_AREA(gArea) + 2), 1, 2);
    gAreaFile0 = memAlloc(fileSize(FILE_AREA(gArea)), 1, 2);
    gAreaFile1 = memAlloc(fileSize(FILE_AREA(gArea) + 1), 1, 2);
    gAreaLoads[0].file = FILE_AREA(gArea);
    gAreaLoads[0].dst = gAreaFile0;
    gAreaLoads[1].file = FILE_AREA(gArea) + 1;
    gAreaLoads[1].dst = gAreaFile1;
    gAreaLoads[2].file = FILE_AREA(gArea) + 2;
    gAreaLoads[2].dst = gAreaTextureFile;
    gAreaLoads[3].file = FILE_FIELD;
    gAreaLoads[3].dst = gFieldCommonFile = memAlloc(fileSize(FILE_FIELD), 1, 2);
    gAreaLoads[4].file = FILE_WINDOW(gWindowFrame);
    gAreaLoads[4].dst = gWindowPictureFile = memAlloc(fileSize(FILE_WINDOW(gWindowFrame)), 1, 2);
    for (i = 0; i < 3; i++) {
        gParty[i] = gSave.party[i];
    }
    for (i = 0; i < 3; i++) {
        if (gParty[i] == 0xFF) {
            break;
        }
        if ((gBattleFlags & 4) && gSave.party[i] != 0xC && gSave.party[i] != 0x1B) {
            gSave.chars[gParty[i]].portrait = 0x3B;
        }
        gAreaLoads[i * 2 + 5].file = FILE_CHAR(gSave.chars[gParty[i]].portrait);
        gAreaLoads[i * 2 + 5].dst = gPartyModelFiles[i] = memAlloc(sizeof(CharModel), 1, 2);
        n = fileSize(FILE_CHAR(gSave.chars[gParty[i]].portrait) + 1);
        gAreaLoads[i * 2 + 6].file = FILE_CHAR(gSave.chars[gParty[i]].portrait) + 1;
        gAreaLoads[i * 2 + 6].dst = gPartyMotionFiles[i] = memAlloc(n, 1, 2);
    }
    gAreaLoads[i * 2 + 5].dst = 0;
    gAreaLoads[i * 2 + 5].file = 0;
    fileListLoad(gAreaLoads, 0);
    gAreaLoaded = 1;
    gAreaCommonLoaded = 1;
}

/* Not used. */
void mainNothing1(void) {
}

/* Not used. */
void mainNothing2(void) {
}

/* Forget what was remembered about the last three areas. */
void areaBitsClear(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        gAreaSwitches[i].area = -1;
        gAreaSwitches[i].bits = 0;
    }
}

/* The party of a new game: only the first character. */
void newGameParty(void) {
    areaBitsClear();
    gSave.party[1] = 0xFF;
    gSave.party[2] = 0xFF;
    gSave.keyItems[1] = 0;
    gSave.keyItems[0] = 0;
    gSave.party[0] = 0;
    gSave.recruited[0] = 1;
    gSave.recruited[1] = 0;
    gSave.pinned[0] = 1;
    gSave.pinned[1] = 0;
    gSave.gone[1] = 0;
    gSave.gone[0] = 0;
    gSave.oldFriends[0] = 0;
    gSave.oldFriends[1] = 0;
}

/* The story of a new game. */
void newGameStory(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        gPartyObjects[i] = 0xFF;
        gParty[i] = 0xFF;
    }
    newGameParty();
    gSave.windowPictures = 0x203;
    gFieldInScene = 0;
    for (i = 0x1E7; i >= 0; i--) {
        gSave.story[i] = 0;
    }
    gAilmentRandom = rand() & 0x1FF;
}

/* When the machine starts: a new game, nothing loaded. */
void newGameInit(void) {
    newGameStory();
    fileSetDirectory(5);
    fileLoad(FILE_WIDTHS, gLetterWidths, 0);
    filesWait(0);
    gFirstFieldStart = 1;
    gAreaAhead = -1;
    gFieldStateSaved = 0;
    gArea = 0;
    gFirstAreaChosen = 0;
    gAreaCommonLoaded = 0;
    gAreaLoaded = 0;
    gStartMode = 0;
    gRunSettings = 0;
    gBattleFlags = 0;
    gBurnFrames = 0;
    gAilmentFrames = 0;
    gPoisonSteps = 0;
    gWindowFrame = 0;
    gSongFadeFrames = 0;
    gSave.lastGame[1] = 0;
    gSave.lastGame[0] = 0;
    gSave.story[0x21] = gDiscNumber - 1;
    gSongStartsPaused = 0;
    gMonsterChoiceRow = 0;
    gSongFadesIn = 0;
    gScreenLeaveStep = 0;
    gVoicesToStop = 0;
    gSongInPieces = 0;
    gAreaAheadState = 0;
    gSongBefore = 0xFF;
    gSongNumber = -1;
    gSongSoundsNumber = -1;
    gSongWanted = -1;
    gSongChangeStep = -1;
    gSongHandle = 0;
}

/* Is there too little memory to load the sounds of a song at once? */
s32 songNeedsPieces(s32 song) {
    s32 room;

    fileSetDirectory(10);
    room = memLargest();
    return fileSize(FILE_SONG(song) + 1) + 0xE100 >= room;
}

/* A step of a color to black (8 of them). */
void colorDarken(s32 step, u8 *r, u8 *g, u8 *b) {
    if (step < 8) {
        *r = (u32)(*r * 55) >> 6;
        *g = (u32)(*g * 55) >> 6;
        *b = (u32)(*b * 55) >> 6;
    }
}

/* Give the pieces of a file that have been loaded to the sound processor; 0: that was all. */
s32 songSoundsGive(void) {
    s32 busy;
    u8 *p;

    while (1) {
        busy = filesLoading();
        p = sectorNext();
        if (p == NULL) {
            break;
        }
        instrumentsPartsNext(p, 0x800, 1);
        sectorFree(p);
    }
    if (busy != 0) {
        return -1;
    }
    return 0;
}

/* The volume that the song has now. */
#define SONG_VOLUME (*(s16 *)(gSong + 0x56))

/* Go on with changing the song (gSongChangeStep is the step), once per frame; 0: done.
 * With gSongInPieces the sounds go to the sound processor piece by piece while they are loaded. */
s32 songChangeStep(s32 a) {
    fileSetDirectory(10);
    if (gSongChangeStep != -1) {
        loadingSet(0);
    }
    if (gSongInPieces != 0) {
        switch (gSongChangeStep) {
        case 0:
            gSongNext = memAlloc(sizeof(Song), 1, 2);
            fileLoad(FILE_SONG(gSongNumber), gSongNext, 0);
            if (gSongIsOld != 0) {
                if (a != 0) {
                    gSongFadeFrames = 8;
                }
                songFade(0, gSongFadeFrames, 0);
                gSongChangeStep++;
            } else {
                gSongChangeStep = 2;
            }
            return -1;
        case 1:
            gSongFadeFrames -= gFrames;
            if (gSongFadeFrames < 0) {
                songStop(gSongHandle);
                gSongChangeStep++;
            }
            return -1;
        case 2:
            if (filesWait(1) != 0) {
                return -1;
            }
            instrumentsPartsBegin();
            gSongSounds = sectorBufferAlloc(0x10, 1);
            fileLoad(FILE_SONG(gSongSoundsNumber) + 1, gSongSounds, 0x100);
            gSongChangeStep++;
            return -1;
        case 3:
            if (songSoundsGive() == -1) {
                return -1;
            }
            gSongChangeStep++;
            return -1;
        case 4:
            if (filesWait(1) != 0) {
                return -1;
            }
            if (instrumentsBusy() != 0) {
                return -1;
            }
            memFree(gSongSounds);
            gSongData = *gSongNext;
            memFree(gSongNext);
            gSongHandle = songPlay(&gSongData);
            songFadeFrom(0, gSongFadesIn << 5, 0, gSongVolume);
            if (gSongStartsPaused != 0) {
                soundPause(1);
            }
            gSongChangeStep = 5;
            gSongFadeWait = gSongFadesIn << 5;
            if (a != 0) {
                return 0;
            }
            return -1;
        case 5:
            if (gSongFadeWait > 0 && SONG_VOLUME < gSongVolume) {
                gSongFadeWait--;
            } else {
                gSongFadesIn = 0;
                gSongInPieces = 0;
                gSongChangeStep = -1;
            }
            return -1;
        case -1:
            loadingClear(0);
            break;
        }
    } else {
        __asm__(".section .rodata\n.word 0\n.section .text"); /* FAKE: alignment word between the jump tables */
        switch (gSongChangeStep) {
        case 0:
            gSongSounds = memAlloc(fileSize(FILE_SONG(gSongSoundsNumber) + 1), 1, 2);
            fileLoad(FILE_SONG(gSongSoundsNumber) + 1, gSongSounds, 0);
            gSongChangeStep++;
            return -1;
        case 1:
            if (filesWait(1) != 0) {
                return -1;
            }
            gSongNext = memAlloc(sizeof(Song), 1, 2);
            fileLoad(FILE_SONG(gSongNumber), gSongNext, 0);
            gSongChangeStep++;
            return -1;
        case 2:
            if (filesWait(1) != 0) {
                return -1;
            }
            if (gSongIsOld != 0) {
                songFade(0, 0x20, 0);
                gSongChangeStep++;
            } else {
                instrumentsLoad(gSongSounds, 0);
                gSongChangeStep = 4;
            }
            return -1;
        case 3:
            gSongFadeFrames -= gFrames;
            if (gSongFadeFrames < 0) {
                songStop(gSongHandle);
                instrumentsLoad(gSongSounds, 0);
                gSongChangeStep++;
            }
            return -1;
        case 4:
            if (instrumentsBusy() != 0) {
                return -1;
            }
            memFree(gSongSounds);
            gSongData = *gSongNext;
            memFree(gSongNext);
            gSongHandle = songPlay(&gSongData);
            songFadeFrom(0, gSongFadesIn << 5, 0, gSongVolume);
            gSongChangeStep = 5;
            gSongFadeWait = gSongFadesIn << 5;
            return -1;
        case 5:
            if (gSongFadeWait > 0 && SONG_VOLUME < gSongVolume) {
                gSongFadeWait--;
            } else {
                gSongFadesIn = 0;
                gSongInPieces = 0;
                gSongChangeStep = -1;
            }
            return -1;
        case -1:
            loadingClear(0);
            break;
        }
    }
    return 0;
}

/* Change the song; -1: not now, the last change is not over. The two numbers are not used. */
s32 songChangeVolume(s32 song, s32 unused1, s32 unused2, s32 volume) {
    gSongVolume = volume;
    return songChangeStart(song, unused1, unused2);
}

/* At full volume. */
s32 songChange(s32 song, s32 unused1, s32 unused2) {
    gSongVolume = 0x7F;
    return songChangeStart(song, unused1, unused2);
}

/* 0xFF: only end the old one. */
s32 songChangeStart(s32 song, s32 unused1, s32 unused2) {
    s32 id;

    if (song == 0xFF) {
        if (gSongNumber != -1) {
            songStop(gSongHandle);
        }
        gSongSoundsNumber = -1;
        gSongChangeStep = -1;
        gSongNumber = -1;
        gSongWanted = -1;
        return 0;
    }
    id = song;
    if (gSongChangeStep != -1) {
        return -1;
    }
    if (gSongWanted == song) {
        songVolume(0, gSongVolume);
        return 0;
    }
    gSongWanted = song;
    if (gSongNumber != -1) {
        gSongIsOld = 1;
    } else {
        gSongIsOld = 0;
    }
    gSongNumber = id;
    gSongSoundsNumber = song;
    gSongChangeStep = 0;
    gSongFadeFrames = 0x10;
    gSongStartsPaused = 0;
    return 0;
}

/* 0: this character has joined, -1: not. */
s32 charHasJoined(s32 character) {
    if (character < 44) {
        SaveData *save = &gSave;
        s32 *w = &save->recruited[character >> 5];
        s32 m = 1 << (character & 0x1F);

        if (*w & m) {
            return 0;
        }
    }
    return -1;
}

/* The battle. */
void programsAddBattle(void) {
    programAdd("battle(now construction) 1999/3/3", battleTestProgram, PROGRAM_BATTLE_TEST);
    programAdd("do not select!!!!!", battleProgram, PROGRAM_BATTLE);
}

/* Start the memory card. */
void memcardStart(void) {
    InitCARD(0);
    StartCARD();
    _bu_init();
    ChangeClearPAD(0);
}

/* The memory card must not take the controllers away. */
void memcardKeepPad(void) {
    ChangeClearPAD(0);
}

/* a times b, 0x80 is 1; with a mix of b and c. */
void colorMixMul(CVECTOR *dst, CVECTOR *a, CVECTOR *b, CVECTOR *c, s32 partB, s32 partC) {
    dst->r = (a->r * ((b->r * partB + c->r * partC) >> 12)) >> 7;
    dst->g = (a->g * ((b->g * partB + c->g * partC) >> 12)) >> 7;
    dst->b = (a->b * ((b->b * partB + c->b * partC) >> 12)) >> 7;
}

/* a times b, 0x80 is 1. */
void colorMul(CVECTOR *dst, CVECTOR *a, CVECTOR *b) {
    dst->r = (a->r * b->r) >> 7;
    dst->g = (a->g * b->g) >> 7;
    dst->b = (a->b * b->b) >> 7;
}

/* The same, but at most 0xFF. */
void colorMulClamp(CVECTOR *dst, CVECTOR *a, CVECTOR *b) {
    s32 red = (a->r * b->r) >> 7;
    s32 green = (a->g * b->g) >> 7;
    s32 blue = (a->b * b->b) >> 7;

    if (red >= 0x100) {
        red = 0xFF;
    }
    if (green >= 0x100) {
        green = 0xFF;
    }
    if (blue >= 0x100) {
        blue = 0xFF;
    }
    dst->r = red;
    dst->g = green;
    dst->b = blue;
}

/* For DRAW_REFLECT: the place in the picture (64 x 64, round (64, 192)) that a corner reflects. */
void reflectUv(u16 *uv, SVECTOR *normal) {
    VECTOR v;

    ApplyRotMatrix(normal, &v);
    VectorNormal(&v, &v);
    v.vy >>= 6;
    v.vx >>= 6;
    *uv = ((*(u16 *)&v.vy + 0xC0) << 8) | (*(u16 *)&v.vx + 0x40);
}

/* For DRAW_MIX: vertices and normals between the two models. */
void modelMix(s32 nverts, s32 nnormals, s32 t, s32 flags) {
    s32 i;
    SVECTOR *a, *b, *dst;
    s32 partA, partB;
    s32 unused[2];   /* FAKE: for the size of the stack */

    a = gModelVerts;
    b = gMixVerts;
    dst = gVertBuffer;
    gModelVerts = dst;
    partA = 0x1000 - t;
    partB = t;
    for (i = 0; i < nverts; i++) {
        LoadAverageShort12(a, b, partA, partB, dst);
        a++;
        b++;
        dst++;
    }
    dst = gDepthBuffer;
    if (flags & (DRAW_REFLECT | DRAW_LIGHT)) {
        a = gModelNormals;
        b = gMixNormals;
        gModelNormals = dst;
        for (i = 0; i < nverts; i++) {
            LoadAverageShort12(a, b, partA, partB, dst);
            a++;
            b++;
            dst++;
        }
    }
}

/* Draw a model. flags: DRAW_*. b, t: for DRAW_MIX. du, dv, window: for DRAW_SCROLL.
 * blend: 0: none, else 1 + the way to blend. Callers give a color, but the model's own is used. */
void modelDrawFlags(flags, a, b, t, ot, du, dv, window, blend, color)
    s32 flags;
    Model *a, *b;
    s16 t;
    u32 *ot;
    u16 du;
    s16 dv;
    s32 window, blend, color;
{
    s32 *la;
    s32 *lb;
    u16 u;
    s32 col;
    u32 masked;
    u32 tmp;
    s32 n;

    la = a->prims;
    gModelDrawFlags = flags;
    lb = la;
    if (flags & DRAW_MIX) {
        lb = b->prims;
    }
    masked = du & 0x7F;
    u = masked;
    dv &= 0x7F;
    if (t > 0x1000) {
        t = 0x1000;
    }
    gMixPartA = 0x1000 - t;
    gMixPartB = t;
    gUnusedMixMasked = masked;
    gUnusedMixDv = dv;
    gModelDepth = a->depth;
    tmp = a->color.r | (a->color.g << 8) | (a->color.b << 16);
    gModelVerts = a->verts;
    gMixVerts = b->verts;
    gNormalShift = 6;
    gUnusedMixColor = tmp;
    col = tmp;
    if (flags & (DRAW_REFLECT | DRAW_LIGHT)) {
        if (a->faceNormals == 0) {
            Kz_modelGetNormalPolygon(a, 0);
        }
        if (a->normals == 0) {
            modelMakeVertNormals(a, 0);
        }
    }
    if ((gModelDrawFlags & DRAW_MIX) && b != NULL && (gModelDrawFlags & (DRAW_REFLECT | DRAW_LIGHT))) {
        if (b->faceNormals == 0) {
            Kz_modelGetNormalPolygon(b, 0);
        }
        if (b->normals == 0) {
            modelMakeVertNormals(b, 0);
        }
        gMixFaceNormals = b->faceNormals;
        gMixNormals = b->normals;
    }
    gModelFaceNormals = a->faceNormals;
    gModelNormals = a->normals;
    gMixFaceNormals = b->faceNormals;
    gMixNormals = b->normals;
    if (gModelDrawFlags & DRAW_MIX) {
        modelMix(a->nverts, a->nfaces, t, gModelDrawFlags);
    }
    gModelFace = 0;
    n = *la++;
    lb++;
#define A ((PrimList *)la)
#define B ((PrimList *)lb)
    for (; n != 0; la += 2, n--, lb += 2) {
        switch (A->type) {
        case 0x24:
            modelDrawFT3(A->count, A->data, ot, u, dv, (RECT *)window, blend, col, t);
            break;
        case 0x2C:
            modelDrawFT4(A->count, A->data, ot, u, dv, (RECT *)window, blend, col, t);
            break;
        case 0x20:
            modelDrawF3(A->count, A->data, ot, blend, col, t);
            break;
        case 0x28:
            modelDrawF4(A->count, A->data, ot, blend, col, t);
            break;
        case 0x30:
            modelDrawG3(A->count, A->data, B->data, ot, blend, col, t);
            break;
        case 0x38:
            if (gModelDrawFlags & DRAW_LINES) {
                modelDrawLines(A->count, A->data, ot, blend, col, t);
            } else {
                modelDrawG4(A->count, A->data, B->data, ot, blend, col, t);
            }
            break;
        case 0x34:
            modelDrawGT3(A->count, A->data, B->data, ot, u, dv, (RECT *)window, blend, col, t);
            break;
        case 0x3C:
            modelDrawGT4(A->count, A->data, B->data, ot, u, dv, (RECT *)window, blend, col, t);
            break;
        }
    }
#undef A
#undef B
}

/* Parts of the functions for the kinds of polygons, which follow. */

/* Put three corners on the screen; leave the polygon out if it faces the wrong way or is too near. */
#define PROJECT(v0, v1, v2) \
    gte_ldv3(v0, v1, v2); \
    gte_rtpt(); \
    gte_stflg(&flag); \
    gte_nclip(); \
    gte_stopz(&z); \
    if (!(flags & DRAW_ALL)) { \
        if (flags & DRAW_BACKS) { \
            if (z > 0) { \
                goto next; \
            } \
        } else if (z <= 0) { \
            goto next; \
        } \
    } \
    if (flag < 0) { \
        goto next; \
    }

/* Its place in the ordering table. */
#define FIND_DEPTH() \
    gte_avsz3(); \
    gte_stotz(&z); \
    z = (z >> gDepthShift) + depth; \
    if (z < 0) { \
        z = 0; \
    } \
    if (z >= 0x1000) { \
        z = 0xFFF; \
    }

/* The fourth corner. */
#define PROJECT4(v, sxy) \
    gte_ldv0(v); \
    gte_rtps(); \
    gte_stsxy(sxy);

/* DRAW_REFLECT: the picture is at (320, 256) in the VRAM. */
#define USE_PICTURE(p) \
    (p)->tpage = (((blend - 1) & 3) << 5) | 0x95; \
    (p)->clut = 0x3BC0;

#define COPY_COLOR(to, from) *(u32 *)(to) = *(u32 *)(from)

/* FAKE: takes a place on the stack. */
#define UNUSED_SLOT() { s32 y; __asm__ ("" : : "g"(y)); }

/* FT3 */
void modelDrawFT3(u16 n, ModelFT3 *f, u32 *ot, u8 du, u8 dv, RECT *window, s32 blend, s32 color, s16 t) {
    CVECTOR c;
    RECT r;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    s32 depth;
    SVECTOR *normals;
    u32 flags;
    POLY_FT3 *p;
    POLY_FT3 *q;
    DR_TWIN *d;
    DR_TWIN *d2;
    SVECTOR *v;
    u32 i;

    depth = gModelDepth;
    normals = gModelNormals;
    flags = gModelDrawFlags;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (gPacket + n * (sizeof(POLY_FT3) + 2 * sizeof(DR_TWIN)) > gPacketEnd) {
        return;
    }
    blend <<= 5;
    p = (POLY_FT3 *)gPacket;
    i = n;
    while (i != 0) {
        v = gModelVerts;
        PROJECT(&v[f->i0], &v[f->i1], &v[f->i2]);
        gte_stsxy3_ft3(p);
        if (flags & DRAW_CLIP) {
            if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0) {
                goto next;
            }
            if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0) {
                goto next;
            }
        }
        *(u32 *)&p->u1 = *(u32 *)f->uv1;
        *(u32 *)&p->u0 = *(u32 *)f->uv0;
        *(u16 *)&p->u2 = *(u16 *)f->uv2;
        FIND_DEPTH();
        if (flags & DRAW_REFLECT) {
            PushMatrix();
            SetRotMatrix(gReflectMatrix);
            reflectUv((u16 *)&p->u0, &normals[f->i0]);
            reflectUv((u16 *)&p->u1, &normals[f->i1]);
            reflectUv((u16 *)&p->u2, &normals[f->i2]);
            USE_PICTURE(p);
            PopMatrix();
        }
        p->tpage = (p->tpage & 0xFF9F) | blend;
        colorMul(&c, (CVECTOR *)&color, &f->c);
        if (flags & DRAW_FOG) {
            gte_stdp(&fog);
            DpqColor(&c, fog, &c);
        }
        if (flags & DRAW_LIGHT) {
            if (flags & DRAW_SHINE) {
                ColorMatCol(&gModelFaceNormals[gModelFace], &c, (CVECTOR *)&p->r0, 4);
            } else {
                NormalColorCol(&gModelFaceNormals[gModelFace], &c, (CVECTOR *)&p->r0);
            }
        } else {
            COPY_COLOR(&p->r0, &c);
        }
        setPolyFT3(p);
        if (semi) {
            SetSemiTrans(p, 1);
        }
        if (flags & DRAW_SCROLL) {
            p->v0 += dv;
            p->v1 += dv;
            p->v2 += dv;
            p->u0 += du;
            p->u1 += du;
            p->u2 += du;
            q = p++;
            d = (DR_TWIN *)p;
            p = (POLY_FT3 *)(d + 1);
            memset(&r, 0, sizeof(RECT));
            setTexWindow(d, &r);
            AddPrim(ot + z, d);
            AddPrim(ot + z, q);
            d2 = (DR_TWIN *)p;
            p = (POLY_FT3 *)(d2 + 1);
            setTexWindow(d2, window);
            AddPrim(ot + z, d2);
        } else {
            AddPrim(ot + z, p);
            p++;
        }
    next:
        i--;
        gModelFace++;
        f++;
    }
    gPacket = (u8 *)p;
}

/* FT4 */
void modelDrawFT4(u16 n, ModelFT4 *f, u32 *ot, u8 du, u8 dv, RECT *window, s32 blend, s32 color, s16 t) {
    CVECTOR c;
    RECT r;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    u32 i;
    s32 depth;
    SVECTOR *normals;
    u32 flags;
    POLY_FT4 *p;
    POLY_FT4 *q;
    DR_TWIN *d;
    DR_TWIN *d2;

    depth = gModelDepth;
    normals = gModelNormals;
    flags = gModelDrawFlags;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (gPacket + n * (sizeof(POLY_FT4) + 2 * sizeof(DR_TWIN)) > gPacketEnd) {
        return;
    }
    blend <<= 5;
    p = (POLY_FT4 *)gPacket;
    i = n;
    while (i != 0) {
        PROJECT(&gModelVerts[f->i[0]], &gModelVerts[f->i[1]], &gModelVerts[f->i[2]]);
        gte_stsxy3_ft3(p);
        if (flags & DRAW_CLIP) {
            if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3) {   /* a mistake: x3 is still from an old packet, y3 is not looked at */
                goto next;
            }
            if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->x3) {
                goto next;
            }
        }
        *(u32 *)&p->u1 = *(u32 *)f->uv1;
        *(u32 *)&p->u0 = *(u32 *)f->uv0;
        *(u16 *)&p->u2 = *(u16 *)f->uv2;
        *(u16 *)&p->u3 = *(u16 *)f->uv3;
        FIND_DEPTH();
        PROJECT4(&gModelVerts[f->i[3]], &p->x3);
        if (flags & DRAW_REFLECT) {
            PushMatrix();
            SetRotMatrix(gReflectMatrix);
            reflectUv((u16 *)&p->u0, &normals[f->i[0]]);
            reflectUv((u16 *)&p->u1, &normals[f->i[1]]);
            reflectUv((u16 *)&p->u2, &normals[f->i[2]]);
            reflectUv((u16 *)&p->u3, &normals[f->i[3]]);
            USE_PICTURE(p);
            PopMatrix();
        }
        p->tpage = (p->tpage & 0xFF9F) | blend;
        colorMul(&c, (CVECTOR *)&color, &f->c);
        if (flags & DRAW_FOG) {
            gte_stdp(&fog);
            DpqColor(&c, fog, &c);
        }
        if (flags & DRAW_LIGHT) {
            if (flags & DRAW_SHINE) {
                ColorMatCol(&gModelFaceNormals[gModelFace], &c, (CVECTOR *)&p->r0, 4);
            } else {
                NormalColorCol(&gModelFaceNormals[gModelFace], &c, (CVECTOR *)&p->r0);
            }
        } else {
            COPY_COLOR(&p->r0, &c);
        }
        setPolyFT4(p);
        if (semi) {
            SetSemiTrans(p, 1);
        }
        if (flags & DRAW_SCROLL) {
            p->v0 += dv;
            p->v1 += dv;
            p->v2 += dv;
            p->v3 += dv;
            p->u0 += du;
            p->u1 += du;
            p->u2 += du;
            p->u3 += du;
            q = p++;
            d = (DR_TWIN *)p;
            p = (POLY_FT4 *)(d + 1);
            memset(&r, 0, sizeof(RECT));
            SetTexWindow(d, &r);
            addPrim(ot + z, d);
            addPrim(ot + z, q);
            d2 = (DR_TWIN *)p;
            p = (POLY_FT4 *)(d2 + 1);
            SetTexWindow(d2, window);
            addPrim(ot + z, d2);
        } else {
            AddPrim(ot + z, p);
            p++;
        }
    next:
        i--;
        UNUSED_SLOT();
        gModelFace++;
        f++;
    }
    gPacket = (u8 *)p;
}

/* GT3 */
void modelDrawGT3(u16 n, ModelGT3 *f, ModelGT3 *g, u32 *ot, u8 du, u8 dv, RECT *window, s32 blend, s32 color, s16 t) {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    RECT r;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    u32 i;
    s32 depth;
    s32 partF;
    s32 partG;
    SVECTOR *normals;
    u32 flags;
    POLY_GT3 *p;
    SVECTOR *v;
    POLY_GT3 *q;
    DR_TWIN *d;
    DR_TWIN *d2;

    depth = gModelDepth;
    normals = gModelNormals;
    flags = gModelDrawFlags;
    partF = 0x1000 - t;
    partG = t;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    blend <<= 5;
    if (gPacket + n * (sizeof(POLY_GT3) + 2 * sizeof(DR_TWIN)) > gPacketEnd) {
        return;
    }
    p = (POLY_GT3 *)gPacket;
    i = n;
    while (i != 0) {
        v = gModelVerts;
        PROJECT(&v[f->i0], &v[f->i1], &v[f->i2]);
        gte_stsxy3_gt3(p);
        if (flags & DRAW_CLIP) {
            if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0) {
                goto next;
            }
            if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0) {
                goto next;
            }
        }
        *(u32 *)&p->u1 = *(u32 *)f->uv1;
        *(u32 *)&p->u0 = *(u32 *)f->uv0;
        *(u16 *)&p->u2 = *(u16 *)f->uv2;
        FIND_DEPTH();
        if (flags & DRAW_REFLECT) {
            UNUSED_SLOT();
            PushMatrix();
            SetRotMatrix(gReflectMatrix);
            reflectUv((u16 *)&p->u0, &normals[f->i0]);
            reflectUv((u16 *)&p->u1, &normals[f->i1]);
            reflectUv((u16 *)&p->u2, &normals[f->i2]);
            USE_PICTURE(p);
            PopMatrix();
        }
        p->tpage = (p->tpage & 0xFF9F) | blend;
        if ((flags & (DRAW_MIX | DRAW_MIXCOLORS)) == (DRAW_MIX | DRAW_MIXCOLORS)) {
            colorMixMul(&c0, (CVECTOR *)&color, &f->c[0], &g->c[0], partF, partG);
            colorMixMul(&c1, (CVECTOR *)&color, &f->c[1], &g->c[1], partF, partG);
            colorMixMul(&c2, (CVECTOR *)&color, &f->c[2], &g->c[2], partF, partG);
        } else {
            colorMul(&c0, (CVECTOR *)&color, &f->c[0]);
            colorMul(&c1, (CVECTOR *)&color, &f->c[1]);
            colorMul(&c2, (CVECTOR *)&color, &f->c[2]);
        }
        if (flags & DRAW_FOG) {
            gte_stdp(&fog);
            DpqColor3(&c0, &c1, &c2, fog, &c0, &c1, &c2);
        }
        if (flags & DRAW_LIGHT) {
            if (flags & DRAW_SHINE) {
                ColorMatCol(&normals[f->i0], &c0, (CVECTOR *)&p->r0, 4);
                ColorMatCol(&normals[f->i1], &c1, (CVECTOR *)&p->r1, 4);
                ColorMatCol(&normals[f->i2], &c2, (CVECTOR *)&p->r2, 4);
            } else {
                NormalColorCol(&normals[f->i0], &c0, (CVECTOR *)&p->r0);
                NormalColorCol(&normals[f->i1], &c1, (CVECTOR *)&p->r1);
                NormalColorCol(&normals[f->i2], &c2, (CVECTOR *)&p->r2);
            }
        } else {
            COPY_COLOR(&p->r0, &c0);
            COPY_COLOR(&p->r1, &c1);
            COPY_COLOR(&p->r2, &c2);
        }
        setPolyGT3(p);
        if (semi) {
            SetSemiTrans(p, 1);
        }
        if (flags & DRAW_SCROLL) {
            p->v0 += dv;
            p->v1 += dv;
            p->v2 += dv;
            p->u0 += du;
            p->u1 += du;
            p->u2 += du;
            q = p++;
            d = (DR_TWIN *)p;
            p = (POLY_GT3 *)(d + 1);
            memset(&r, 0, sizeof(RECT));
            setTexWindow(d, &r);
            AddPrim(ot + z, d);
            AddPrim(ot + z, q);
            d2 = (DR_TWIN *)p;
            p = (POLY_GT3 *)(d2 + 1);
            setTexWindow(d2, window);
            AddPrim(ot + z, d2);
        } else {
            AddPrim(ot + z, p);
            p++;
        }
    next:
        i--;
        gModelFace++;
        f++;
        g++;
    }
    gPacket = (u8 *)p;
}

/* GT4 */
void modelDrawGT4(u16 n, ModelGT4 *f, ModelGT4 *g, u32 *ot, u8 du, u8 dv, RECT *window, s32 blend, s32 color, s16 t) {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR c3;
    RECT r;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    u32 i;
    s32 depth;
    s32 partF;
    s32 partG;
    SVECTOR *normals;
    u32 flags;
    POLY_GT4 *p;
    SVECTOR *v;
    POLY_GT4 *q;
    DR_TWIN *d;
    DR_TWIN *d2;

    depth = gModelDepth;
    normals = gModelNormals;
    flags = gModelDrawFlags;
    partF = 0x1000 - t;
    partG = t;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    blend <<= 5;
    if (gPacket + n * (sizeof(POLY_GT4) + 2 * sizeof(DR_TWIN)) > gPacketEnd) {
        return;
    }
    p = (POLY_GT4 *)gPacket;
    i = n;
    while (i != 0) {
        v = gModelVerts;
        PROJECT(&v[f->i[0]], &v[f->i[1]], &v[f->i[2]]);
        gte_stsxy3_gt3(p);
        if (flags & DRAW_CLIP) {
            if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3) {   /* the same mistake */
                goto next;
            }
            if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->x3) {
                goto next;
            }
        }
        *(u32 *)&p->u1 = *(u32 *)f->uv1;
        *(u32 *)&p->u0 = *(u32 *)f->uv0;
        *(u16 *)&p->u2 = *(u16 *)f->uv2;
        *(u16 *)&p->u3 = *(u16 *)f->uv3;
        FIND_DEPTH();
        PROJECT4(&gModelVerts[f->i[3]], &p->x3);
        if (flags & DRAW_REFLECT) {
            PushMatrix();
            SetRotMatrix(gReflectMatrix);
            reflectUv((u16 *)&p->u0, &normals[f->i[0]]);
            reflectUv((u16 *)&p->u1, &normals[f->i[1]]);
            reflectUv((u16 *)&p->u2, &normals[f->i[2]]);
            reflectUv((u16 *)&p->u3, &normals[f->i[3]]);
            USE_PICTURE(p);
            PopMatrix();
        }
        p->tpage = (p->tpage & 0xFF9F) | blend;
        if ((flags & (DRAW_MIX | DRAW_MIXCOLORS)) == (DRAW_MIX | DRAW_MIXCOLORS)) {
            colorMixMul(&c0, (CVECTOR *)&color, &f->c[0], &g->c[0], partF, partG);
            colorMixMul(&c1, (CVECTOR *)&color, &f->c[1], &g->c[1], partF, partG);
            colorMixMul(&c2, (CVECTOR *)&color, &f->c[2], &g->c[2], partF, partG);
            colorMixMul(&c3, (CVECTOR *)&color, &f->c[3], &g->c[3], partF, partG);
        } else {
            colorMul(&c0, (CVECTOR *)&color, &f->c[0]);
            colorMul(&c1, (CVECTOR *)&color, &f->c[1]);
            colorMul(&c2, (CVECTOR *)&color, &f->c[2]);
            colorMul(&c3, (CVECTOR *)&color, &f->c[3]);
        }
        if (flags & DRAW_FOG) {
            gte_stdp(&fog);
            DpqColor3(&c0, &c1, &c2, fog, &c0, &c1, &c2);
            DpqColor(&c3, fog, &c3);
        }
        if (flags & DRAW_LIGHT) {
            if (flags & DRAW_SHINE) {
                ColorMatCol(&normals[f->i[0]], &c0, (CVECTOR *)&p->r0, 4);
                ColorMatCol(&normals[f->i[1]], &c1, (CVECTOR *)&p->r1, 4);
                ColorMatCol(&normals[f->i[2]], &c2, (CVECTOR *)&p->r2, 4);
                ColorMatCol(&normals[f->i[3]], &c3, (CVECTOR *)&p->r3, 4);
            } else {
                NormalColorCol(&normals[f->i[0]], &c0, (CVECTOR *)&p->r0);
                NormalColorCol(&normals[f->i[1]], &c1, (CVECTOR *)&p->r1);
                NormalColorCol(&normals[f->i[2]], &c2, (CVECTOR *)&p->r2);
                NormalColorCol(&normals[f->i[3]], &c3, (CVECTOR *)&p->r3);
            }
        } else {
            COPY_COLOR(&p->r0, &c0);
            COPY_COLOR(&p->r1, &c1);
            COPY_COLOR(&p->r2, &c2);
            COPY_COLOR(&p->r3, &c3);
        }
        setPolyGT4(p);
        if (semi) {
            SetSemiTrans(p, 1);
        }
        if (flags & DRAW_SCROLL) {
            p->v0 += dv;
            p->v1 += dv;
            p->v2 += dv;
            p->v3 += dv;
            p->u0 += du;
            p->u1 += du;
            p->u2 += du;
            p->u3 += du;
            q = p++;
            d = (DR_TWIN *)p;
            p = (POLY_GT4 *)(d + 1);
            memset(&r, 0, sizeof(RECT));
            SetTexWindow(d, &r);
            addPrim(ot + z, d);
            addPrim(ot + z, q);
            d2 = (DR_TWIN *)p;
            p = (POLY_GT4 *)(d2 + 1);
            SetTexWindow(d2, window);
            addPrim(ot + z, d2);
        } else {
            AddPrim(ot + z, p);
            p++;
        }
    next:
        i--;
        gModelFace++;
        f++;
        g++;
    }
    UNUSED_SLOT();
    gPacket = (u8 *)p;
}

/* What follows a polygon without a texture: the packet that says how to blend it. */
#define ADD_BLEND_MODE() \
    if (blend && !(flags & DRAW_REFLECT)) { \
        d = (DR_TPAGE *)p; \
        p += sizeof(DR_TPAGE); \
        setDrawTPage(d, 0, 1, getTPage(0, blend, 0, 0)); \
        AddPrim(ot + z, d); \
    }

extern CVECTOR gPlainColor;

/* F3; with DRAW_REFLECT it becomes an FT3. */
void modelDrawF3(u16 n, ModelF3 *f, u32 *ot, s32 blend, s32 color, s16 t) {
    CVECTOR c;
    CVECTOR tint;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    s32 depth;
    SVECTOR *normals;
    u32 flags;
    u8 *p;
    SVECTOR *v;
    u32 i;
    DR_TPAGE *d;

    depth = gModelDepth;
    normals = gModelNormals;
    flags = gModelDrawFlags;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (gPacket + n * sizeof(POLY_FT3) > gPacketEnd) {
        return;
    }
    p = gPacket;
    i = n;
    while (i != 0) {
        v = gModelVerts;
        PROJECT(&v[f->i[0]], &v[f->i[1]], &v[f->i[2]]);
        FIND_DEPTH();
        colorMul(&c, (CVECTOR *)&color, &f->c);
        if (flags & DRAW_FOG) {
            tint = gPlainColor;
            gte_stdp(&fog);
            DpqColor(&tint, fog, &tint);
            colorMulClamp(&c, &c, &tint);
        }
        if (flags & DRAW_REFLECT) {
#define P ((POLY_FT3 *)p)
            gte_stsxy3_ft3(p);
            PushMatrix();
            SetRotMatrix(gReflectMatrix);
            reflectUv((u16 *)&P->u0, &normals[f->i[0]]);
            reflectUv((u16 *)&P->u1, &normals[f->i[1]]);
            reflectUv((u16 *)&P->u2, &normals[f->i[2]]);
            USE_PICTURE(P);
            PopMatrix();
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&gModelFaceNormals[gModelFace], &c, (CVECTOR *)&P->r0, 4);
                } else {
                    NormalColorCol(&gModelFaceNormals[gModelFace], &c, (CVECTOR *)&P->r0);
                }
            } else {
                COPY_COLOR(&P->r0, &c);
            }
            setPolyFT3(P);
            if (semi) {
                SetSemiTrans(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_FT3);
#undef P
        } else {
#define P ((POLY_F3 *)p)
            gte_stsxy3_f3(p);
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&gModelFaceNormals[gModelFace], &c, (CVECTOR *)&P->r0, 4);
                } else {
                    NormalColorCol(&gModelFaceNormals[gModelFace], &c, (CVECTOR *)&P->r0);
                }
            } else {
                COPY_COLOR(&P->r0, &c);
            }
            setPolyF3(P);
            if (semi) {
                SetSemiTrans(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_F3);
            ADD_BLEND_MODE();
#undef P
        }
    next:
        i--;
        gModelFace++;
        f++;
    }
    gPacket = p;
}

/* F4 */
void modelDrawF4(u16 n, ModelF4 *f, u32 *ot, s32 blend, s32 color, s16 t) {
    CVECTOR c;
    CVECTOR tint;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    s32 depth;
    SVECTOR *normals;
    u32 flags;
    u8 *p;
    SVECTOR *v;
    u32 i;
    DR_TPAGE *d;

    depth = gModelDepth;
    normals = gModelNormals;
    flags = gModelDrawFlags;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (gPacket + n * sizeof(POLY_FT4) > gPacketEnd) {
        return;
    }
    p = gPacket;
    i = n;
    while (i != 0) {
        v = gModelVerts;
        PROJECT(&v[f->i[0]], &v[f->i[1]], &v[f->i[2]]);
        FIND_DEPTH();
        colorMul(&c, (CVECTOR *)&color, &f->c);
        if (flags & DRAW_FOG) {
            tint = gPlainColor;
            gte_stdp(&fog);
            DpqColor(&tint, fog, &tint);
            colorMulClamp(&c, &c, &tint);
        }
        if (flags & DRAW_REFLECT) {
#define P ((POLY_FT4 *)p)
            UNUSED_SLOT();
            gte_stsxy3_ft3(p);
            PROJECT4(&gModelVerts[f->i[3]], &P->x3);
            PushMatrix();
            SetRotMatrix(gReflectMatrix);
            reflectUv((u16 *)&P->u0, &normals[f->i[0]]);
            reflectUv((u16 *)&P->u1, &normals[f->i[1]]);
            reflectUv((u16 *)&P->u2, &normals[f->i[2]]);
            reflectUv((u16 *)&P->u3, &normals[f->i[3]]);
            USE_PICTURE(P);
            PopMatrix();
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&gModelFaceNormals[gModelFace], &c, (CVECTOR *)&P->r0, 4);
                } else {
                    NormalColorCol(&gModelFaceNormals[gModelFace], &c, (CVECTOR *)&P->r0);
                }
            } else {
                COPY_COLOR(&P->r0, &c);
            }
            setPolyFT4(P);
            if (semi) {
                SetSemiTrans(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_FT4);
#undef P
        } else {
#define P ((POLY_F4 *)p)
            gte_stsxy3_f3(p);
            PROJECT4(&gModelVerts[f->i[3]], &P->x3);
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&gModelFaceNormals[gModelFace], &c, (CVECTOR *)&P->r0, 4);
                } else {
                    NormalColorCol(&gModelFaceNormals[gModelFace], &c, (CVECTOR *)&P->r0);
                }
            } else {
                COPY_COLOR(&P->r0, &c);
            }
            setPolyF4(P);
            if (semi) {
                SetSemiTrans(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_F4);
            ADD_BLEND_MODE();
#undef P
        }
    next:
        i--;
        gModelFace++;
        f++;
    }
    gPacket = p;
}

/* The color that fog changes for polygons without a texture. */
RODATA CVECTOR gPlainColor = { 0x80, 0x80, 0x80 };

/* DRAW_LINES: a G4 is a line between the first two of its corners whose color is not black. */
void modelDrawLines(u16 n, ModelG4 *f, u32 *ot, s32 blend, u32 color, s16 t) {
    s32 ends[4];
    CVECTOR white = { 0xFF, 0xFF, 0xFF, 0 };
    CVECTOR c = { 0x80, 0x80, 0x80, 0 };
    s32 dp, flag;
    s32 semi;
    s32 depth = gModelDepth;
    LINE_G4 *p;
    s32 unused;
    s32 i, z;
    s32 *first;

    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    p = (LINE_G4 *)gPacket;
    i = n;
    if (i != 0) {
        first = ends;
        do {
            s32 *end = first;
            s32 m = 0;

            if (f->c[0].r != 0) {
                ends[0] = f->i[0];
                end++;
                m++;
            }
            if (f->c[1].r != 0) {
                *end = f->i[1];
                end++;
                m++;
            }
            if (f->c[2].r != 0) {
                *end = f->i[2];
                end++;
                m++;
            }
            if (f->c[3].r != 0) {
                *end = f->i[3];
                end++;
                m++;
            }
            if (m >= 2) {
                z = (RotTransPers(&gModelVerts[ends[0]], (s32 *)&p->x0, &dp, &flag) + RotTransPers(&gModelVerts[ends[1]], (s32 *)&p->x1, &dp, &flag)) >> 1;
                z >>= gDepthShift;
                colorMul(&c, (CVECTOR *)&color, &white);
                z += depth;
                p->r0 = c.r;
                p->g0 = c.g;
                p->b0 = c.b;
                p->r1 = c.r;
                p->g1 = c.g;
                p->b1 = c.b;
                setLineG2(p);
                AddPrim(ot + z, p);
                if (semi != 0) {
                    SetSemiTrans(p, 1);
                }
                p++;
                if (blend != 0) {
                    DR_TPAGE *d = (DR_TPAGE *)p;

                    p = (LINE_G4 *)(d + 1);
                    setDrawTPage(d, 0, 1, getTPage(0, blend, 0, 0));
                    AddPrim(ot + z, d);
                }
            }
            __asm__ ("" : : "g"(unused)); /* FAKE: unused stack slot */
            i--;
            f++;
            gModelFace++;
        } while (i != 0);
    }
    gPacket = (u8 *)p;
}

/* G3; with DRAW_REFLECT it becomes a GT3. */
void modelDrawG3(u16 n, ModelG3 *f, ModelG3 *g, u32 *ot, s32 blend, s32 color, s16 t) {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR tint;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    u32 i;
    s32 depth;
    s32 partF;
    s32 partG;
    SVECTOR *normals;
    u32 flags;
    u8 *p;
    SVECTOR *v;
    DR_TPAGE *d;

    depth = gModelDepth;
    normals = gModelNormals;
    flags = gModelDrawFlags;
    partF = 0x1000 - t;
    partG = t;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (gPacket + n * (sizeof(POLY_G3) + sizeof(DR_TPAGE)) > gPacketEnd) {
        return;
    }
    p = gPacket;
    i = n;
    while (i != 0) {
        UNUSED_SLOT();
        v = gModelVerts;
        PROJECT(&v[f->i[0]], &v[f->i[1]], &v[f->i[2]]);
        FIND_DEPTH();
        if ((flags & (DRAW_MIX | DRAW_MIXCOLORS)) == (DRAW_MIX | DRAW_MIXCOLORS)) {
            colorMixMul(&c0, (CVECTOR *)&color, &f->c[0], &g->c[0], partF, partG);
            colorMixMul(&c1, (CVECTOR *)&color, &f->c[1], &g->c[1], partF, partG);
            colorMixMul(&c2, (CVECTOR *)&color, &f->c[2], &g->c[2], partF, partG);
        } else {
            colorMul(&c0, (CVECTOR *)&color, &f->c[0]);
            colorMul(&c1, (CVECTOR *)&color, &f->c[1]);
            colorMul(&c2, (CVECTOR *)&color, &f->c[2]);
        }
        if (flags & DRAW_FOG) {
            tint = gPlainColor;
            gte_stdp(&fog);
            DpqColor(&tint, fog, &tint);
            colorMulClamp(&c0, &c0, &tint);
            colorMulClamp(&c1, &c1, &tint);
            colorMulClamp(&c2, &c2, &tint);
        }
        if (flags & DRAW_REFLECT) {
#define P ((POLY_GT3 *)p)
            gte_stsxy3_gt3(p);
            PushMatrix();
            SetRotMatrix(gReflectMatrix);
            reflectUv((u16 *)&P->u0, &normals[f->i[0]]);
            reflectUv((u16 *)&P->u1, &normals[f->i[1]]);
            reflectUv((u16 *)&P->u2, &normals[f->i[2]]);
            USE_PICTURE(P);
            PopMatrix();
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&normals[f->i[0]], &c0, (CVECTOR *)&P->r0, 4);
                    ColorMatCol(&normals[f->i[1]], &c1, (CVECTOR *)&P->r1, 4);
                    ColorMatCol(&normals[f->i[2]], &c2, (CVECTOR *)&P->r2, 4);
                } else {
                    NormalColorCol(&normals[f->i[0]], &c0, (CVECTOR *)&P->r0);
                    NormalColorCol(&normals[f->i[1]], &c1, (CVECTOR *)&P->r1);
                    NormalColorCol(&normals[f->i[2]], &c2, (CVECTOR *)&P->r2);
                }
            } else {
                COPY_COLOR(&P->r0, &c0);
                COPY_COLOR(&P->r1, &c1);
                COPY_COLOR(&P->r2, &c2);
            }
            setPolyGT3(P);
            if (semi) {
                SetSemiTrans(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_GT3);
#undef P
        } else {
#define P ((POLY_G3 *)p)
            gte_stsxy3_ft3(p);
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&normals[f->i[0]], &c0, (CVECTOR *)&P->r0, 4);
                    ColorMatCol(&normals[f->i[1]], &c1, (CVECTOR *)&P->r1, 4);
                    ColorMatCol(&normals[f->i[2]], &c2, (CVECTOR *)&P->r2, 4);
                } else {
                    NormalColorCol(&normals[f->i[0]], &c0, (CVECTOR *)&P->r0);
                    NormalColorCol(&normals[f->i[1]], &c1, (CVECTOR *)&P->r1);
                    NormalColorCol(&normals[f->i[2]], &c2, (CVECTOR *)&P->r2);
                }
            } else {
                COPY_COLOR(&P->r0, &c0);
                COPY_COLOR(&P->r1, &c1);
                COPY_COLOR(&P->r2, &c2);
            }
            setPolyG3(P);
            if (semi) {
                SetSemiTrans(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_G3);
            ADD_BLEND_MODE();
#undef P
        }
    next:
        i--;
        gModelFace++;
        f++;
        g++;
    }
    gPacket = p;
}

/* G4 */
void modelDrawG4(u16 n, ModelG4 *f, ModelG4 *g, u32 *ot, s32 blend, s32 color, s16 t) {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR c3;
    CVECTOR tint;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    u32 i;
    s32 depth;
    s32 partF;
    s32 partG;
    SVECTOR *normals;
    u32 flags;
    u8 *p;
    SVECTOR *v;
    DR_TPAGE *d;

    depth = gModelDepth;
    normals = gModelNormals;
    flags = gModelDrawFlags;
    partF = 0x1000 - t;
    partG = t;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (gPacket + n * (sizeof(POLY_G4) + sizeof(DR_TPAGE)) > gPacketEnd) {
        return;
    }
    p = gPacket;
    i = n;
    while (i != 0) {
        UNUSED_SLOT();
        v = gModelVerts;
        PROJECT(&v[f->i[0]], &v[f->i[1]], &v[f->i[2]]);
        FIND_DEPTH();
        if ((flags & (DRAW_MIX | DRAW_MIXCOLORS)) == (DRAW_MIX | DRAW_MIXCOLORS)) {
            colorMixMul(&c0, (CVECTOR *)&color, &f->c[0], &g->c[0], partF, partG);
            colorMixMul(&c1, (CVECTOR *)&color, &f->c[1], &g->c[1], partF, partG);
            colorMixMul(&c2, (CVECTOR *)&color, &f->c[2], &g->c[2], partF, partG);
            colorMixMul(&c3, (CVECTOR *)&color, &f->c[3], &g->c[3], partF, partG);
        } else {
            colorMul(&c0, (CVECTOR *)&color, &f->c[0]);
            colorMul(&c1, (CVECTOR *)&color, &f->c[1]);
            colorMul(&c2, (CVECTOR *)&color, &f->c[2]);
            colorMul(&c3, (CVECTOR *)&color, &f->c[3]);
        }
        if (flags & DRAW_FOG) {
            tint = gPlainColor;
            gte_stdp(&fog);
            DpqColor(&tint, fog, &tint);
            colorMulClamp(&c0, &c0, &tint);
            colorMulClamp(&c1, &c1, &tint);
            colorMulClamp(&c2, &c2, &tint);
            colorMulClamp(&c3, &c3, &tint);
        }
        if (flags & DRAW_REFLECT) {
#define P ((POLY_GT4 *)p)
            gte_stsxy3_gt3(p);
            PROJECT4(&gModelVerts[f->i[3]], &P->x3);
            PushMatrix();
            SetRotMatrix(gReflectMatrix);
            reflectUv((u16 *)&P->u0, &normals[f->i[0]]);
            reflectUv((u16 *)&P->u1, &normals[f->i[1]]);
            reflectUv((u16 *)&P->u2, &normals[f->i[2]]);
            reflectUv((u16 *)&P->u3, &normals[f->i[3]]);
            USE_PICTURE(P);
            PopMatrix();
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&normals[f->i[0]], &c0, (CVECTOR *)&P->r0, 4);
                    ColorMatCol(&normals[f->i[1]], &c1, (CVECTOR *)&P->r1, 4);
                    ColorMatCol(&normals[f->i[2]], &c2, (CVECTOR *)&P->r2, 4);
                    ColorMatCol(&normals[f->i[3]], &c3, (CVECTOR *)&P->r3, 4);
                } else {
                    NormalColorCol(&normals[f->i[0]], &c0, (CVECTOR *)&P->r0);
                    NormalColorCol(&normals[f->i[1]], &c1, (CVECTOR *)&P->r1);
                    NormalColorCol(&normals[f->i[2]], &c2, (CVECTOR *)&P->r2);
                    NormalColorCol(&normals[f->i[3]], &c3, (CVECTOR *)&P->r3);
                }
            } else {
                COPY_COLOR(&P->r0, &c0);
                COPY_COLOR(&P->r1, &c1);
                COPY_COLOR(&P->r2, &c2);
                COPY_COLOR(&P->r3, &c3);
            }
            setPolyGT4(P);
            if (semi) {
                SetSemiTrans(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_GT4);
#undef P
        } else {
#define P ((POLY_G4 *)p)
            gte_stsxy3_ft3(p);
            PROJECT4(&gModelVerts[f->i[3]], &P->x3);
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&normals[f->i[0]], &c0, (CVECTOR *)&P->r0, 4);
                    ColorMatCol(&normals[f->i[1]], &c1, (CVECTOR *)&P->r1, 4);
                    ColorMatCol(&normals[f->i[2]], &c2, (CVECTOR *)&P->r2, 4);
                    ColorMatCol(&normals[f->i[3]], &c3, (CVECTOR *)&P->r3, 4);
                } else {
                    NormalColorCol(&normals[f->i[0]], &c0, (CVECTOR *)&P->r0);
                    NormalColorCol(&normals[f->i[1]], &c1, (CVECTOR *)&P->r1);
                    NormalColorCol(&normals[f->i[2]], &c2, (CVECTOR *)&P->r2);
                    NormalColorCol(&normals[f->i[3]], &c3, (CVECTOR *)&P->r3);
                }
            } else {
                COPY_COLOR(&P->r0, &c0);
                COPY_COLOR(&P->r1, &c1);
                COPY_COLOR(&P->r2, &c2);
                COPY_COLOR(&P->r3, &c3);
            }
            setPolyG4(P);
            if (semi) {
                SetSemiTrans(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_G4);
            ADD_BLEND_MODE();
#undef P
        }
    next:
        i--;
        gModelFace++;
        f++;
        g++;
    }
    gPacket = p;
}

/* Lens flare: count images on the line from a light through the middle of the screen, and light all
 * over it, the more the nearer the light is to the middle. */
void lensFlareDraw(u16 *images, SVECTOR *pos, u32 *ot, u32 color) {
    s32 sxy, dp, flag;
    s32 n, x, y, dx, dy, stepX, stepY, i;
    s32 r, g, b, d, rest, max;
    POLY_F4 *p;
    DR_TPAGE *q;

    n = images[1];
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    RotTransPers(pos, &sxy, &dp, &flag);
    y = sxy >> 16;
    x = sxy & 0xFFFF;
    if (x >= 0 && y >= 0 && x <= 320 && y <= 224) {
        dx = 320 - x - x;
        dy = 224 - y - y;
        stepX = (dx << 12) / n;
        x <<= 12;
        stepY = (dy << 12) / n;
        y <<= 12;
        for (i = 0; i < n; i++) {
            SetRotMatrix(gCameraMatrix);
            SetTransMatrix(gCameraMatrix);
            shapeDraw((s16)(x >> 12), (s16)(y >> 12), images, i + 1, ot + 1, 2, 0x808080);
            x += stepX;
            y += stepY;
        }
        color &= 0xFFFFFF;
        if (color != 0) {
            d = dx * dx + dy * dy;
            max = 320 * 320 + 224 * 224;
            {
                u8 *next = gPacket;

                p = (POLY_F4 *)next;
                gPacket = next + sizeof(POLY_F4);
            }
            b = color >> 16;
            g = (color >> 8) & 0xFF;
            r = color & 0xFF;
            rest = max - d;
            if (r != 0) {
                r = max / r;
                r = rest / r;
            }
            if (g != 0) {
                g = max / g;
                g = rest / g;
            }
            if (b != 0) {
                b = max / b;
                b = rest / b;
            }
            setPolyF4(p);
            setRGB0(p, r, g, b);
            setXY4(p, 0, 0, 320, 0, 0, 224, 320, 224);
            SetSemiTrans(p, 1);
            AddPrim(ot, p);
            q = (DR_TPAGE *)gPacket;
            gPacket = (u8 *)(q + 1);
            setDrawTPage(q, 0, 1, getTPage(0, 1, 0, 0));
            AddPrim(ot, q);
        }
    }
}

/* Draw characters without the changes that bits 0x20 and 0x40 of their flags stand for, ... */
void actorPlainOn(void) {
    gActorsPlain = 1;
}

/* ... with them. */
void actorPlainOff(void) {
    gActorsPlain = 0;
}

/* Another texture for the parts of characters whose color has bit 0x80, or their own. */
void actorTextureSet(s32 tpage, s32 clut) {
    gActorTPage = tpage;
    gActorClut = clut;
    gActorTextureOn = 1;
}

/* ... their own again. */
void actorTextureReset(void) {
    gActorTextureOn = 0;
}

/* Draw a character and print how long each half took. */
void actorDrawTimed(Actor *actor, u32 *ot) {
    s32 t, u;

    gWaterAngle = (gWaterAngle + 0x32) & 0xFFF;
    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    t = VSync(1);
    actorSkin(actor, gVertBuffer, gDepthBuffer);
    t = VSync(1) - t;
    u = VSync(1);
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    actorDrawParts(actor, ot);
    u = VSync(1) - u;
    dbgPrintf("vertex tras = %d\n", t);
    dbgPrintf("draw = %d\n", u);
}

/* Set the colors, texture and flags for the drawing in assembly. */
#define SET_MATERIAL(a) \
    gDrawColor = gModelColor; \
    gDrawColorDry.r = gDrawColor.r * a->color.r / 128; \
    gDrawColorDry.g = gDrawColor.g * a->color.g / 128; \
    gDrawColorDry.b = gDrawColor.b * a->color.b / 128; \
    gDrawColorWater.r = gDrawColor.r * a->waterColor.r / 128; \
    gDrawColorWater.g = gDrawColor.g * a->waterColor.g / 128; \
    gDrawColorWater.b = gDrawColor.b * a->waterColor.b / 128; \
    gDrawColor.r = gDrawColorWater.r; \
    gDrawColor.g = gDrawColorWater.g; \
    gDrawColor.b = gDrawColorWater.b; \
    gDrawWater = (a->water << 16) | (u16)a->waterDepth; \
    if ((gDrawColor.cd & 0x80) && gActorTextureOn != 0) { \
        gDrawTPage = gActorTPage; \
        gDrawClut = gActorClut << 16; \
    } else { \
        gDrawClut = a->clut << 16; \
        gDrawTPage = a->tpage; \
    } \
    if (!(a->flags & 2)) { \
        gDrawTPage &= ~0x60; \
        gDrawTPage |= (gDrawColor.cd & 0xC) << 3;   /* the way to blend */ \
    } \
    gDrawColor.cd &= 0xF2; \
    gDrawTPage <<= 16; \
    if (a->flags & 2) { \
        gDrawColor.cd |= 2; \
    } \
    if (a->flags & 0x100) { \
        gDrawColor.cd |= 1; \
    } \
    if (a->flags & 0x20) { \
        gDrawColor.cd |= 0x20; \
    } \
    if (a->flags & 0x40) { \
        gDrawColor.cd |= 0x40; \
    } \
    if (a->flags & 0x80) { \
        gDrawColor.cd |= 0x80; \
    } \
    if ((void *)a->draw == (void *)fighterDraw) { \
        gDrawColor.cd |= 4; \
    } \
    if (gActorsPlain != 0) { \
        gDrawColor.cd &= 0x9F; \
    }

/* The FT3 of a character. */
void actorDrawFT3(Actor *actor, void *prims, s16 count, u32 *ot) {
    s32 n, k;

    if (gModelColor.cd & 1) {
        return;
    }
    SET_MATERIAL(actor);
    n = 1;
    gDrawColorWater.cd = gDrawColorDry.cd = (gDrawColor.cd & 2) | 0x34;
    if (gDrawColor.cd & 0x40) {
        n = 2;
    }
    {
        s32 size;

        k = count;
        size = n * sizeof(POLY_GT3);
        if (gPacket + k * size <= gPacketEnd) {
            if (gProgramKind == 0 || gProgramKind == 2) {
                fieldDrawLitGT3(count, prims, ot);
            } else {
                fighterDrawLitGT3(count, prims, ot);
            }
        }
    }
}

/* The FT4. */
void actorDrawFT4(Actor *actor, void *prims, s16 count, u32 *ot) {
    s32 n, k;

    if (gModelColor.cd & 1) {
        return;
    }
    SET_MATERIAL(actor);
    n = 1;
    gDrawColorWater.cd = gDrawColorDry.cd = (gDrawColor.cd & 2) | 0x3C;
    if (gDrawColor.cd & 0x40) {
        n = 2;
    }
    {
        s32 size;

        k = count;
        size = n * sizeof(POLY_GT4);
        if (gPacket + k * size <= gPacketEnd) {
            if (gProgramKind == 0 || gProgramKind == 2) {
                fieldDrawLitGT4(count, prims, ot);
            } else {
                fighterDrawLitGT4(count, prims, ot);
            }
        }
    }
}

/* Draw all parts of a character. */
void actorDrawParts(Actor *actor, u32 *ot) {
    PrimList *prims;
    s32 i, j, m;
    s32 n = *actor->model->meshes;

    actor->flags |= 0x100;
    for (i = 0; i < n; i++) {
        actor->colors[i].r = 0x80;
        actor->colors[i].g = 0x80;
        actor->colors[i].b = 0x80;
        actor->colors[i].cd = (actor->colors[i].cd & 0x10) | 4;
        gModelColor = actor->colors[i];
        actorMeshPrims(actor, i, &prims);
        m = *(s32 *)prims;
        prims = (PrimList *)((s32 *)prims + 1);
        for (j = 0; j < m; j++) {
            switch ((s16)prims->type) {
            case 0x24:
                actorDrawFT3(actor, prims->data, prims->count, ot);
                break;
            case 0x2C:
                actorDrawFT4(actor, prims->data, prims->count, ot);
                break;
            }
            prims++;
        }
    }
}

/* Move the vertices of a character with its bones. */
void actorSkin(void) {
    if (gProgramKind == 0 || gProgramKind == 2) {
        ((void (*)(void))actorSkinField)();
    } else {
        ((void (*)(void))actorSkinBattle)();
    }
}

/* Turn a normal; it stays between min and max, and is stored without the low bits. */
#define TURN_NORMAL(step, min, max, shift) \
    c = *normal; \
    s.vx = c.vx << 5; \
    s.vy = c.vy << 5; \
    s.vz = c.vz << 5; \
    gte_ldv0(&s); \
    gte_rtv0(); \
    gte_stsv(&s); \
    if (s.vx > max) s.vx = max; \
    if (s.vx < min) s.vx = min; \
    if (s.vy > max) s.vy = max; \
    if (s.vy < min) s.vy = min; \
    if (s.vz > max) s.vz = max; \
    if (s.vz < min) s.vz = min; \
    normal += step; \
    c.vx = s.vx >> shift; \
    c.vy = s.vy >> shift; \
    c.vz = s.vz >> shift; \
    *normals++ = c;

/* For each part of the model first the vertices that belong to one bone, then those between two. */
#define TURN_MODEL(min, max, shift) \
    SVECTOR pad;   /* FAKE: for the size of the stack, pad2 too */ \
    ByteVector c; \
    SVECTOR s, a, b, pad2[2]; \
    MATRIX m0, m1; \
    s32 *p = actor->model->meshes; \
    s32 n = *p++; \
    Bone *bones = actor->bones; \
    s32 *q; \
    SkinPart *part; \
    ByteVector *normal; \
    SVECTOR *vert; \
    MATRIX *m; \
    s32 cnt, k, j, first, second, partFirst, partSecond; \
    \
    for (n = n - 1; n != -1; n--) { \
        part = (SkinPart *)*p++; \
        normal = part->normals; \
        cnt = part->nruns; \
        vert = part->corners; \
        q = part->runs; \
        for (cnt--; cnt != -1; cnt--) { \
            k = *q++; \
            m = &bones[k >> 16].world; \
            k &= 0xFFFF; \
            SetRotMatrix(m); \
            SetTransMatrix(m); \
            do { \
                TURN_NORMAL(1, min, max, shift); \
                gte_ldv0(vert); \
                gte_rt(); \
                vert++; \
                gte_stsv(dst); \
                dst++; \
            } while (--k != 0); \
        } \
        cnt = *q++; \
        vert = (SVECTOR *)*q++; \
        for (cnt--; cnt != -1; cnt--) { \
            j = *q++; \
            first = *q++; \
            second = *q++; \
            partFirst = first >> 16; \
            first &= 0xFFFF; \
            partSecond = second >> 16; \
            second &= 0xFFFF; \
            m0 = bones[second].world; \
            m1 = bones[first].world; \
            do { \
                gte_SetRotMatrix(&m0); \
                gte_SetTransMatrix(&m0); \
                TURN_NORMAL(2, min, max, shift); \
                gte_ldv0(vert); \
                gte_rt(); \
                vert++; \
                gte_stsv(&a); \
                gte_SetRotMatrix(&m1); \
                gte_SetTransMatrix(&m1); \
                gte_ldv0(vert); \
                gte_rt(); \
                vert++; \
                gte_stsv(&b); \
                LoadAverageShort12(&a, &b, partSecond, partFirst, dst); \
                dst++; \
            } while (--j != 0); \
        } \
    }

/* In battle; the normals are as long as those in the file. */
void actorSkinBattle(Actor *actor, SVECTOR *dst, ByteVector *normals) {
    TURN_MODEL(-0xFFF, 0xFFF, 5);
}

/* In the field and the menu: they are eight times as long, but each part is at most what 1/8 was. */
void actorSkinField(Actor *actor, SVECTOR *dst, ByteVector *normals) {
    TURN_MODEL(-0x200, 0x1FF, 2);
}

/* Set a light. (A mistake: without pos it is turned off, but then read from address 0 all the same.) */
void lightSet(s32 i, VECTOR *pos, CVECTOR *color, s32 brightness, s32 falloff) {
    if (i < 3) {
        if (pos == NULL) {
            lightOff(i);
        }
        gLights[i].pos = *pos;
        gLights[i].color = *color;
        gLights[i].brightness = brightness;
        gLights[i].falloff = falloff;
    }
}

/* Turn one off. */
void lightOff(s32 i) {
    if (i < 3) {
        gLights[i].brightness = 0;
    }
}

/* Row i of the light matrix: from p to light i, as long as it is bright there. */
#define LIGHT_ROW() \
    s32 n, unused, v; \
    \
    d.vx = gLights[i].pos.vx - p->vx; \
    d.vy = gLights[i].pos.vy - p->vy; \
    d.vz = gLights[i].pos.vz - p->vz; \
    n = SquareRoot0(d.vx * d.vx + d.vy * d.vy + d.vz * d.vz); \
    VectorNormalSS(&d, &d); \
    if (gProgramKind == 0) { \
        v = gLights[i].brightness - (n * (gLights[i].falloff << 3) >> 12); \
    } else { \
        v = gLights[i].brightness - (n * gLights[i].falloff >> 12); \
    } \
    if (v < 0) { \
        v = 0; \
    } \
    if (v > 0x7FFF) { \
        v = 0x7FFF; \
    } \
    d.vx = d.vx * v >> 12; \
    d.vy = d.vy * v >> 12; \
    d.vz = d.vz * v >> 12; \
    if (reverse != 0) { \
        light.m[i][0] = -d.vx; \
        light.m[i][1] = -d.vy; \
        light.m[i][2] = -d.vz; \
    } else { \
        light.m[i][0] = d.vx; \
        light.m[i][1] = d.vy; \
        light.m[i][2] = d.vz; \
    }

/* Light something at p with the three lights. */
void lightsApply(SVECTOR *p, s32 reverse) {
    MATRIX light, color;
    SVECTOR d;
    s32 i;

    memset(&light, 0, sizeof(MATRIX));
    memset(&color, 0, sizeof(MATRIX));
    for (i = 0; i < 3; i++) {
        LIGHT_ROW();
        color.m[0][i] = gLights[i].color.r << 4;
        color.m[1][i] = gLights[i].color.g << 4;
        color.m[2][i] = gLights[i].color.b << 4;
    }
    SetLightMatrix(&light);
    SetColorMatrix(&color);
}

/* The same for something that matrix turns. (A mistake: the first rows are turned more than once.) */
void lightsApplyTurned(SVECTOR *p, MATRIX *matrix, s32 reverse) {
    MATRIX light, color;
    SVECTOR d;
    s32 i;

    memset(&light, 0, sizeof(MATRIX));
    memset(&color, 0, sizeof(MATRIX));
    for (i = 0; i < 3; i++) {
        LIGHT_ROW();
        PushMatrix();
        MulMatrix(&light, matrix);
        PopMatrix();
        color.m[0][i] = gLights[i].color.r << 4;
        color.m[1][i] = gLights[i].color.g << 4;
        color.m[2][i] = gLights[i].color.b << 4;
    }
    SetLightMatrix(&light);
    SetColorMatrix(&color);
}

/* Drawing was stopped at p and goes on in ot. If p is a polygon with a texture window (DRAW_SCROLL),
 * the window has to be set again: its packet is the second one behind the polygon. */
void drawContinueWindow(u32 *ot, s32 rest) {
    u32 *p = (u32 *)rest;

    if ((p[0] & 0xFFFFFF) != 0xFFFFFF && p != 0) {
        DR_TWIN *window;
        u8 *q;
        RECT r;
        u32 *poly;

        r.x = 0;
        r.y = 0;
        r.w = 256;
        r.h = 256;
        poly = (u32 *)((u32)p | 0x80000000);
        q = (u8 *)poly + (((P_TAG *)poly)->len * 4 + 4);
        window = (DR_TWIN *)(q + sizeof(DR_TWIN));
        if ((window->code[0] & 0xFF000000) == 0xE2000000 && (u32 *)((*(u32 *)window & 0xFFFFFF) | 0x80000000) == poly) {
            setlen(&gWindowReset, 2);
            gWindowReset.code[0] = 0xE2000000;
            gWindowReset.code[1] = 0;
            gWindowReset.code[0] = window->code[0];
            AddPrim(ot, &gWindowReset);
        }
    }
}

/* The settings of a new game. The buttons are 4 bits each: action 0 (OK) is button 1 (X),
 * action 1 (cancel) button 0 (circle): the other way round than PAD_OK and PAD_CANCEL. */
#define BUTTONS   0x76543201
#define BUTTONS2  0x3210

/* The settings. */
void settingsReset(void) {
    gSaveSettings = 2;
    gWindowFrame = 0;
    gButtonsField = BUTTONS;
    gButtonsFieldMore = BUTTONS;
    gButtonsBattle = BUTTONS2;
    gButtonsBattleMore = BUTTONS2;
    gButtonsStandard = 1;
    gPlayTime = 0;
}

/* The button for an action. list: 0: in the field, 2: in battle; 1, 3: there for the sticks
 * (action 0: swapped?) and pressing them (action 2). */
s32 buttonForAction(s32 list, s32 action) {
    u32 map;

    if (gButtonsStandard == 0) {
        switch (list) {
        case 0:
            map = gButtonsField;
            break;
        case 1:
            map = gButtonsBattle;
            break;
        case 2:
            map = gButtonsFieldMore;
            break;
        case 3:
            map = gButtonsBattleMore;
            break;
        }
    } else {
        switch (list) {
        case 0:
        case 2:
            map = BUTTONS;
            break;
        case 1:
        case 3:
            map = BUTTONS2;
            break;
        }
    }
    return (map >> (action * 4)) & 0xF;
}

/* Change buttons to the actions they are set to. */
void buttonsMap(u16 *pad) {
    s32 list;
    u16 out;
    s32 i;

    if (gProgramKind == 0 || gProgramKind == 2) {
        list = 0;
    } else {
        list = 2;
    }
    out = *pad & 0xF000;
    if (*pad & 0x800) {
        out = (*pad & 0xF000) | 0x800;
    }
    if (*pad & 0x100) {
        out |= 0x100;
    }
    /* L3 and R3 */
    if (buttonForAction(list | 1, 2) == 2) {
        if (*pad & 0x200) {
            out |= 0x200;
        }
        if (*pad & 0x400) {
            out |= 0x400;
        }
    } else {
        if (*pad & 0x200) {
            out |= 0x400;
        }
        if (*pad & 0x400) {
            out |= 0x200;
        }
    }
    for (i = 0; i < 8; i++) {
        if (*pad & gButtonBits[buttonForAction(list, i)]) {
            out |= (u16)gButtonBits[i];
        }
    }
    *pad = out;
}

/* The same; in the menu L3 is OK and R3 cancels. */
u16 buttonsToActions(u16 buttons) {
    u16 pad;

    pad = buttons;
    if (gButtonsUnmapped == 0) {
        buttonsMap(&pad);
    }
    if (gProgramKind == 2 && gButtonsUnmapped == 0) {
        if (pad & 0x200) {
            pad = (pad | PAD_OK) & ~0x200;
        }
        if (pad & 0x400) {
            pad = (pad | PAD_CANCEL) & ~0x400;
        }
    }
    return pad;
}

/* Called when the controllers have been read. */
void mainNothing3(void) {
}

/* Swap the two sticks if they are set that way. */
void sticksSwap(Controller *controller) {
    s32 list;
    u8 t;

    if (gProgramKind == 0 || gProgramKind == 2) {
        list = 1;
    } else {
        list = 3;
    }
    if (gButtonsStandard == 0 && gButtonsUnmapped == 0 && buttonForAction(list, 0) == 1) {
        t = controller->stickX;
        controller->stickX = controller->rightX;
        controller->rightX = t;
        t = controller->stickY;
        controller->stickY = controller->rightY;
        controller->rightY = t;
    }
}

/* A call to the BIOS (B0, 0x51: Krom2RawAdd). */
INCLUDE_ASM("asm/nonmatchings/game/main", biosFontGet);

/* The inverse of a matrix, without its translation. */
void matrixInverse(MATRIX *matrix, MATRIX *out) {
    s32 a[3][3];
    s32 b[3][3];
    s32 i, j, d;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            a[i][j] = matrix->m[i][j];
        }
    }
    d = ((a[0][0] * a[1][1] >> 12) * a[2][2] >> 12) + ((a[1][0] * a[2][1] >> 12) * a[0][2] >> 12) + ((a[2][0] * a[0][1] >> 12) * a[1][2] >> 12) - ((a[0][0] * a[2][1] >> 12) * a[1][2] >> 12) - ((a[1][0] * a[0][1] >> 12) * a[2][2] >> 12) - ((a[2][0] * a[1][1] >> 12) * a[0][2] >> 12);
    if (d != 0) {
        b[0][0] = a[1][1] * a[2][2] - a[1][2] * a[2][1];
        b[0][1] = a[0][2] * a[2][1] - a[0][1] * a[2][2];
        b[0][2] = a[0][1] * a[1][2] - a[0][2] * a[1][1];
        b[1][0] = a[1][2] * a[2][0] - a[1][0] * a[2][2];
        b[1][1] = a[0][0] * a[2][2] - a[0][2] * a[2][0];
        b[1][2] = a[0][2] * a[1][0] - a[0][0] * a[1][2];
        b[2][0] = a[1][0] * a[2][1] - a[2][0] * a[1][1];
        b[2][1] = a[2][0] * a[0][1] - a[0][0] * a[2][1];
        b[2][2] = a[0][0] * a[1][1] - a[1][0] * a[0][1];
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                out->m[i][j] = b[i][j] / d;
            }
        }
        out->t[0] = 0;
        out->t[1] = 0;
        out->t[2] = 0;
    }
}
