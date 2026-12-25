#include "field.h"
#include "game.h"

/* Loading what an area needs, and what a new game starts with. */

/* Files. Each area has three, each character two (texture, model), each song two (notes, sounds). */
#define FILE_AREA(n)   ((n) * 3 + 0x83)
#define FILE_CHAR(n)   ((n) * 2 + 2)
#define FILE_FIELD     0x715
#define FILE_WINDOW(n) ((n) + 0x725)   /* pictures for the windows */
#define FILE_WIDTHS    0x71E           /* width of each letter */
extern u8 fieldMain[];
extern u8 gFirstAreaChosen; /* on a developer's machine the game begins in area 8 */
extern FileLoad gAreaLoads[];
extern FileLoad gBattleSongLoads[];
extern FileLoad gAreaCommonLoads[];

void areaBitsClear(void);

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
