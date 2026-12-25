#include "field.h"
#include "game.h"

/* Changing the song: the old one fades out, the new one is loaded and started. */

#define FILE_SONG(n)   ((n) * 2 + 2)
extern s32 gSongFadeWait; /* frames that are left until the song has its volume */
extern void *gSongSounds;         /* sounds of the next song */
extern Song *gSongNext;         /* the next song */
extern s32 gSongIsOld;           /* there is an old song */
void soundPause(u32);
void songFade(s32, s32 frames, s32 volume);
s32 songChangeStart(s32 song, s32, s32);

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
    u8 *sector;

    while (1) {
        busy = filesLoading();
        sector = sectorNext();
        if (sector == NULL) {
            break;
        }
        instrumentsPartsNext(sector, 0x800, 1);
        sectorFree(sector);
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
s32 songChangeStep(s32 fast) {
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
                if (fast != 0) {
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
            if (fast != 0) {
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
