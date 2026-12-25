#include "field.h"
#include "game.h"

/* When the machine starts, and changing the song for a scene. */

extern u8 gTitleText[];          /* "title"; the compiler has put short strings of this file elsewhere */
extern u8 titleMain[];           /* the programs */
extern u8 miyatestMain[];
extern s32 gSongInPiecesBefore; /* gSongInPieces while a song for a scene is loaded */
void soundResume(u32);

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
